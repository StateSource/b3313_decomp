"""Rebuild the four B3313 audio blobs from the exported JSON/AIFF data.

The stock sm64 assembler (tools/sm64/assemble_sound.py) cannot represent this
ROM: all 38 TBL entries alias a single shared sample region, 55 sample blocks
carry more than one book/loop combination (its SampleBank dedup assert is
unsatisfiable), and 68 loop records have an explicit `end` that differs from
the value stock would recompute.  So this module re-serialises the blobs
directly, using the address-scheduled CTL algorithm that was proven byte-exact
for all 38 banks.

Layout rules recovered from the ROM (see checkpoints 15-23):
  * every blob is a "seqfile": u16 magic, u16 count, count x (u32 offset,
    u32 length), then the payload at align16(4 + count*8).  Offsets are
    absolute within the blob.
  * CTL (magic 1, 38 entries, contiguous from 0x140): each entry is a 16-byte
    header (numInstruments, numDrums, shared, BCD date) followed by the bank
    payload.  Structures inside a payload are emitted in ascending address
    order, so an output address always equals the ROM address and every
    pointer keeps its original value.
  * TBL (magic 2, 38 identical entries -> one shared region): the payload is
    tiled by the 218 sample blocks referenced by the banks, in address order.
  * sequences (magic 3, 125 entries): payload entries are 16-byte aligned and
    separated by 0xFF fill.
  * bank sets: 125 u16 offsets, then 125 records laid out back to back from
    align16(2*125).

Padding that carries no derivable pattern (293 nonzero CTL pad bytes, a 4-byte
SEQ header slot, one 0xAB in the TBL payload, one 0xFF tail byte) is recorded
verbatim in out/audio/audio_meta.json by `python tools/bank_build.py --capture`.

Writes rom/blobs/audio_{ctl,tbl,sequences,banksets}.bin, which rom_build.py
splices back in via rom/manifest.json.
"""
import argparse
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "sm64"))
import audio_export as ae  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "out", "audio")
BLOBS = os.path.join(ROOT, "rom", "blobs")
META = os.path.join(OUT, "audio_meta.json")

CTL_MAGIC, TBL_MAGIC, SEQ_MAGIC = 1, 2, 3
SEQ_READ = 0x5FCA8  # the SEQ blob's true length (chain end == blob end)
BANKSETS_COUNT = 125


def load_banks():
    banks = []
    for i in range(0x26):
        p = os.path.join(OUT, "banks", "%02X.json" % i)
        if os.path.exists(p):
            banks.append(json.load(open(p, encoding="utf-8")))
    assert len(banks) == 38, len(banks)
    assert [b["index"] for b in banks] == list(range(38))
    return banks


def seqfile_bytes(magic, entries, header_pad=b""):
    """Emit a blob header; `entries` are (offset, length) payload pairs."""
    cnt = len(entries)
    data_start = (4 + cnt * 8 + 15) // 16 * 16
    hdr = struct.pack(">HH", magic, cnt)
    for o, l in entries:
        hdr += struct.pack(">II", o, l)
    hdr += header_pad
    hdr += b"\0" * (data_start - len(hdr))
    assert len(hdr) == data_start, (len(hdr), data_start)
    return hdr


# ---------------------------------------------------------------------------
# CTL
# ---------------------------------------------------------------------------

class Ser:
    """Serializer whose padding comes either from a source image (capture) or
    from a recorded pad table (rebuild)."""

    def __init__(self, src=None, pads=None):
        self.src = src
        self.pads = pads or {}
        self.buf = bytearray()
        self.mask = bytearray()  # 1 where we wrote a derived byte

    @property
    def size(self):
        return len(self.buf)

    def _grow(self, n):
        self.buf += b"\0" * n
        self.mask += b"\0" * n

    def add(self, b):
        self.buf += b
        self.mask += b"\1" * len(b)

    def reserve(self, n):
        off = self.size
        self._grow(n)
        return off

    def patch(self, off, val):
        self.buf[off:off + len(val)] = val
        self.mask[off:off + len(val)] = b"\1" * len(val)

    def pad_to(self, addr):
        if addr < self.size:
            raise Exception("out of order: want %X, at %X" % (addr, self.size))
        while self.size < addr:
            i = self.size
            if self.src is not None:
                b = self.src[i]
            else:
                b = self.pads.get(i, 0)
            self.buf.append(b)
            self.mask.append(0)

    def align(self, a):
        self.pad_to((self.size + a - 1) // a * a)

    def pads_found(self):
        return {i: self.buf[i] for i in range(self.size) if not self.mask[i]}


def book_len(book):
    return 8 + 16 * book["order"] * book["npredictors"]


def loop_len(loop):
    return 16 + (32 if loop["count"] else 0)


def pack_book(book):
    out = struct.pack(">ii", book["order"], book["npredictors"])
    for v in book["table"]:
        out += struct.pack(">h", v)
    assert len(out) == book_len(book), (len(out), book)
    return out


def pack_loop(loop):
    out = struct.pack(">IIiI", loop["start"], loop["end"], loop["count"], 0)
    if loop["count"]:
        state = loop["state"]
        assert len(state) == 16, len(state)
        out += struct.pack(">16h", *state)
    return out


def pack_sound(snd):
    if snd is None:
        return struct.pack(">If", 0, 0.0)
    return struct.pack(">If", snd["sampleOff"], snd["tuning"])


def rebuild_ctl(bank, src=None, pads=None):
    """Re-serialise one bank payload (the CTL entry minus its 16-byte header)."""
    ser = Ser(src, pads)
    ni = bank["numInstruments"]
    nd = bank["numDrums"]
    inst_list = bank["instrumentList"]
    insts = bank["instruments"]
    drums = bank["drums"]
    samples = {int(k, 16): v for k, v in bank["samples"].items()}
    drum_base = bank["drumBase"]

    inst_addrs = [a for a in inst_list if a]
    if inst_addrs != sorted(inst_addrs):
        raise Exception("instrumentList not in address order")

    # Sample records in first-use order (order only matters for dedup).
    used = []
    for ins in insts:
        if not ins:
            continue
        for k in ("soundLo", "sound", "soundHi"):
            snd = ins[k]
            if snd and snd["sampleOff"] and snd["sampleOff"] not in used:
                used.append(snd["sampleOff"])
    for d in drums:
        if d["sound"] and d["sound"]["sampleOff"] not in used:
            used.append(d["sound"]["sampleOff"])

    # Payload begins with the drum-table pointer (0 when the bank has no drums).
    drum_pos = ser.reserve(4)
    inst_pos = ser.reserve(4 * ni)
    ser.align(16)

    # Records and books share one ascending address schedule: B3313 banks 11
    # and 25 have book records that overlap a neighbouring sample record, so
    # stock's per-sample grouping cannot lay them out.
    items = {}
    for sa in used:
        items[sa] = "rec"
        ba = samples[sa]["bookAddr"]
        if ba:
            items.setdefault(ba, "book")
    emitted_books = set()
    for addr in sorted(items):
        rec = samples.get(addr)
        if items[addr] == "rec":
            if addr < ser.size:
                raise Exception("record %X already covered" % addr)
            ser.pad_to(addr)
            ser.add(b"\0" * 4)
            ser.add(struct.pack(">I", rec["addr"]))
            lp_slot = ser.reserve(4)
            bk_slot = ser.reserve(4)
            ser.add(struct.pack(">I", rec["size"]))
            ser.patch(lp_slot, struct.pack(">I", rec["loopAddr"]))
            ser.patch(bk_slot, struct.pack(">I", rec["bookAddr"]))
            ser.align(16)
        else:
            n = book_len(samples_by_addr(bank, addr))
            if addr < ser.size:
                # Overlapped by an earlier structure: its pointer still points
                # here, and the bytes were already emitted as part of that run.
                emitted_books.add(addr)
                continue
            ser.pad_to(addr)
            ser.add(pack_book(samples_by_addr(bank, addr)))
            emitted_books.add(addr)
            ser.align(16)

    # Loops are scheduled after the books they may overlap.
    for addr in sorted({samples[sa]["loopAddr"] for sa in used
                        if samples[sa]["loopAddr"]}):
        loop = samples_by_loop(bank, addr)
        n = loop_len(loop)
        if addr < ser.size:
            continue
        ser.pad_to(addr)
        ser.add(pack_loop(loop))
        ser.align(16)

    # Envelopes: an envelope must not run past the next structural address.
    marks = {0, bank["payloadLen"]}
    if drum_base:
        marks.add(drum_base)
        marks.add(drum_base + 4 * nd)
    marks.update(inst_addrs)
    marks.update(d["addr"] for d in drums)
    marks.update(used)
    marks.update(samples[sa]["bookAddr"] for sa in used)
    marks.update(samples[sa]["loopAddr"] for sa in used)
    env_addrs = sorted(int(k, 16) for k in bank["envelopes"])
    marks.update(env_addrs)
    marks = sorted(m for m in marks if 0 <= m <= bank["payloadLen"])

    for a in env_addrs:
        if a < ser.size:
            continue
        ser.pad_to(a)
        end = next((m for m in marks if m > a), bank["payloadLen"])
        entries = bank["envelopes"]["%X" % a]
        for dly, arg in entries[:(end - a) // 4]:
            ser.add(struct.pack(">HH", dly, arg))
        ser.align(16)

    # Instrument records, then the instrument pointer table is patched.
    inst_offs = {}
    for i, a in enumerate(inst_list):
        if not a:
            continue
        ins = insts[i]
        ser.pad_to(a)
        inst_offs[a] = ser.size
        ser.add(struct.pack(">BBBBI", 0, ins["rangeLo"], ins["rangeHi"],
                            ins["releaseRate"], ins["envelope"]))
        for k in ("soundLo", "sound", "soundHi"):
            ser.add(pack_sound(ins[k]))
    ser.align(16)
    for i, a in enumerate(inst_list):
        ser.patch(inst_pos + 4 * i, struct.pack(">I", inst_offs.get(a, 0) if a else 0))

    if nd:
        for d in drums:
            ser.pad_to(d["addr"])
            ser.add(struct.pack(">BBBB", d["releaseRate"], d["pan"], 0, 0))
            ser.add(pack_sound(d["sound"]))
            ser.add(struct.pack(">I", d["envelope"]))
        ser.align(16)
        if drum_base > ser.size:
            ser.pad_to(drum_base)
        ser.patch(drum_pos, struct.pack(">I", ser.size))
        for d in drums:
            ser.add(struct.pack(">I", d["addr"]))
        ser.align(16)

    return ser


_BOOKS = {}
_LOOPS = {}


def index_bank(bank):
    """Address-keyed lookups for book/loop records shared across records."""
    books, loops = {}, {}
    for rec in bank["samples"].values():
        if rec["bookAddr"]:
            books.setdefault(rec["bookAddr"], rec["book"])
        if rec["loopAddr"]:
            loops.setdefault(rec["loopAddr"], rec["loop"])
    _BOOKS[bank["name"]] = books
    _LOOPS[bank["name"]] = loops


def samples_by_addr(bank, addr):
    return _BOOKS[bank["name"]][addr]


def samples_by_loop(bank, addr):
    return _LOOPS[bank["name"]][addr]


def build_ctl_blob(banks, pads_by_bank=None, src=None):
    """(blob bytes, per-bank pad map) for the CTL blob."""
    payloads = []
    pads = {}
    for bi, b in enumerate(banks):
        index_bank(b)
        s = None if src is None else src[bi]
        ser = rebuild_ctl(b, src=s,
                          pads=None if pads_by_bank is None else pads_by_bank[bi])
        payloads.append(ser)
        pads[b["name"]] = ser.pads_found()

    entries = []
    off = (4 + len(banks) * 8 + 15) // 16 * 16
    for b, ser in zip(banks, payloads):
        entries.append((off, 16 + ser.size))
        off += 16 + ser.size
    blob = bytearray(seqfile_bytes(CTL_MAGIC, entries))
    for b, ser in zip(banks, payloads):
        blob += struct.pack(">IIII", b["numInstruments"], b["numDrums"],
                            b["shared"], b["date"])
        blob += ser.buf
    return bytes(blob), pads


# ---------------------------------------------------------------------------
# TBL
# ---------------------------------------------------------------------------

def sample_blocks(banks):
    """(addr, byte length) for every sample block referenced by any bank."""
    blocks = {}
    for b in banks:
        for rec in b["samples"].values():
            n = rec["size"] - 1 if rec["size"] % 9 == 1 else rec["size"]
            prev = blocks.get(rec["addr"])
            assert prev in (None, n), (b["name"], hex(rec["addr"]), prev, n)
            blocks[rec["addr"]] = n
    return sorted(blocks.items())


def build_tbl_blob(banks, sample_data, tbl_pad=None, src=None):
    blocks = sample_blocks(banks)
    payload = bytearray()
    mask = bytearray()
    for addr, n in blocks:
        while len(payload) < addr:
            payload.append(0)
            mask.append(0)
        payload += sample_data[addr:addr + n]
        mask += b"\1" * n
    # The region is 2-byte aligned; the trailing bytes are unclaimed.
    while len(payload) < len(sample_data):
        payload.append(0)
        mask.append(0)
    if tbl_pad:
        for off, val in tbl_pad.items():
            payload[int(off)] = val
    elif src is not None:
        for i in range(len(payload)):
            if not mask[i] and src[i]:
                payload[i] = src[i]

    entries = [((4 + len(banks) * 8 + 15) // 16 * 16, len(payload))] * len(banks)
    blob = bytearray(seqfile_bytes(TBL_MAGIC, entries))
    blob += payload
    return bytes(blob), {str(i): payload[i] for i in range(len(payload))
                         if not mask[i] and payload[i]}


# ---------------------------------------------------------------------------
# sequences
# ---------------------------------------------------------------------------

def build_seq_blob(seq_manifest, seq_header_pad=None, seq_fill=0xFF,
                   src=None):
    payloads = []
    for m in seq_manifest:
        with open(os.path.join(ROOT, m["m64"]), "rb") as f:
            payloads.append(f.read())
        assert len(payloads[-1]) == m["length"], (m["index"], m["length"])

    data_start = (4 + len(payloads) * 8 + 15) // 16 * 16
    entries = []
    off = data_start
    for p in payloads:
        entries.append((off, len(p)))
        off = (off + len(p) + 15) // 16 * 16

    if src is not None:
        hdr_pad = src[4 + len(payloads) * 8:data_start]
    else:
        hdr_pad = bytes.fromhex(seq_header_pad)
    blob = bytearray(seqfile_bytes(SEQ_MAGIC, entries, hdr_pad))
    mask = bytearray(blob)
    for i, p in enumerate(payloads):
        o, _ = entries[i]
        assert len(blob) == o
        blob += p
        mask += b"\1" * len(p)
        if i + 1 < len(payloads):
            # Entries are 16-byte aligned; the blob itself ends at the last
            # entry's end with no trailing fill.
            while len(blob) < (o + len(p) + 15) // 16 * 16:
                blob.append(seq_fill)
                mask.append(0)
    return bytes(blob), {str(i): blob[i] for i in range(len(blob))
                         if not mask[i] and blob[i]}


# ---------------------------------------------------------------------------
# bank sets
# ---------------------------------------------------------------------------

def build_banksets_blob(sets, pad=None, src=None):
    cnt = len(sets)
    # No alignment: the offset table runs straight into the records.
    data_start = cnt * 2
    offs = []
    off = data_start
    for s in sets:
        offs.append(off)
        off += 1 + len(s["banks"])
    blob = bytearray()
    for o in offs:
        blob += struct.pack(">H", o)
    for s in sets:
        blob.append(len(s["banks"]))
        blob += bytes(s["banks"])
    mask = bytearray(b"\1" * len(blob))
    while len(blob) < ae.BANKSETS_SIZE:
        blob.append(0)
        mask.append(0)
    if pad:
        for k, v in pad.items():
            blob[int(k)] = v
    elif src is not None:
        for i in range(len(blob)):
            if not mask[i] and src[i]:
                blob[i] = src[i]
    return bytes(blob), {str(i): blob[i] for i in range(len(blob))
                         if not mask[i] and blob[i]}


# ---------------------------------------------------------------------------
# drivers
# ---------------------------------------------------------------------------

def read_rom_blobs():
    """The four blobs exactly as they sit in the ROM (capture mode input)."""
    rom = ae.Rom()
    return {
        "ctl": rom.read(ae.CTL_BASE, ae.CTL_SIZE),
        "tbl": rom.read(ae.TBL_BASE, ae.TBL_SIZE),
        "seq": rom.read(ae.SEQ_BASE, SEQ_READ),
        "banksets": rom.read(ae.BANKSETS_BASE, ae.BANKSETS_SIZE),
    }


def ctl_payloads(rom_blobs):
    ents, _ = ae.seqfile(rom_blobs["ctl"], CTL_MAGIC)
    return [rom_blobs["ctl"][o + 16:o + l] for o, l in ents]


def capture(banks, seq_manifest, sets, rom_blobs):
    for b, src in zip(banks, ctl_payloads(rom_blobs)):
        assert b["payloadLen"] == len(src), (b["name"], b["payloadLen"], len(src))
    _, ctl_pads = build_ctl_blob(banks, pads_by_bank=None,
                                 src=ctl_payloads(rom_blobs))
    tbl_src = rom_blobs["tbl"][(4 + 38 * 8 + 15) // 16 * 16:]
    with open(os.path.join(OUT, "sampledata.bin"), "rb") as f:
        sample_data = f.read()
    _, tbl_pad = build_tbl_blob(banks, sample_data, src=tbl_src)
    _, seq_pad = build_seq_blob(seq_manifest, src=rom_blobs["seq"])
    _, bs_pad = build_banksets_blob(sets, src=rom_blobs["banksets"])

    data_start = (4 + len(seq_manifest) * 8 + 15) // 16 * 16
    meta = {
        "ctl_pads": {k: {str(a): v for a, v in sorted(p.items()) if v}
                     for k, p in ctl_pads.items()},
        "tbl_pad": tbl_pad,
        "seq_pad": seq_pad,
        "seq_header_pad": rom_blobs["seq"][4 + len(seq_manifest) * 8:
                                          data_start].hex(),
        "seq_fill": 0xFF,
        "banksets_pad": bs_pad,
        "note": "bytes the reassembler cannot derive from the exported data; "
                "see tools/bank_build.py",
    }
    with open(META, "w", encoding="utf-8") as f:
        json.dump(meta, f, indent=1)
    print("captured pads: ctl",
          sum(len(v) for v in meta["ctl_pads"].values()),
          "tbl", len(meta["tbl_pad"]), "seq", len(meta["seq_pad"]),
          "banksets", len(meta["banksets_pad"]))
    print("wrote", META)


def rebuild(banks, seq_manifest, sets, meta):
    os.makedirs(BLOBS, exist_ok=True)
    pads_by_bank = [{int(k): v for k, v in meta["ctl_pads"][b["name"]].items()}
                    for b in banks]

    blob, _ = build_ctl_blob(banks, pads_by_bank=pads_by_bank)
    with open(os.path.join(BLOBS, "audio_ctl.bin"), "wb") as f:
        f.write(blob)

    with open(os.path.join(OUT, "sampledata.bin"), "rb") as f:
        sample_data = f.read()
    blob, _ = build_tbl_blob(banks, sample_data,
                             tbl_pad={k: v for k, v in meta["tbl_pad"].items()})
    with open(os.path.join(BLOBS, "audio_tbl.bin"), "wb") as f:
        f.write(blob)

    blob, _ = build_seq_blob(seq_manifest,
                             seq_header_pad=meta["seq_header_pad"],
                             seq_fill=meta["seq_fill"])
    with open(os.path.join(BLOBS, "audio_sequences.bin"), "wb") as f:
        f.write(blob)

    blob, _ = build_banksets_blob(sets, pad=meta["banksets_pad"])
    with open(os.path.join(BLOBS, "audio_banksets.bin"), "wb") as f:
        f.write(blob)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--capture", action="store_true",
                    help="record the un-derivable pad bytes into audio_meta.json")
    args = ap.parse_args()

    banks = load_banks()
    audio = json.load(open(os.path.join(OUT, "audio.json"), encoding="utf-8"))
    seq_manifest = audio["sequences"]
    sets = json.load(open(os.path.join(OUT, "banksets.json"),
                          encoding="utf-8"))["sets"]
    assert len(sets) == BANKSETS_COUNT, len(sets)

    if args.capture:
        capture(banks, seq_manifest, sets, read_rom_blobs())
        return

    if not os.path.exists(META):
        raise SystemExit("missing %s - run: python tools/bank_build.py --capture"
                         % META)
    meta = json.load(open(META, encoding="utf-8"))
    rebuild(banks, seq_manifest, sets, meta)
    print("rebuilt 4 audio blobs into", BLOBS)


if __name__ == "__main__":
    main()
