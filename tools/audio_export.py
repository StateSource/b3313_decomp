"""B3313 audio exporter.

The stock sm64 `disassemble_sound.py` assumes one sample bank per sound bank
(CTL entry i -> TBL entry i) and that a sample offset maps to a single
book/loop record. B3313 breaks both assumptions: all 38 TBL entries alias one
shared sample region, and the same sample offset is referenced with different
book/loop records (even within one bank). So we drive the stock low-level
parsers ourselves and emit a faithful, offset-based dump.

Outputs (under out/audio/):
  sequences/NNN_name.m64     raw sequence payload (headerless m65 bytes)
  sequences/NNN_name.seq     pseudo-asm from seq_decoder.py
  midi/NNN_name.mid          MIDI from m642mid_cli.exe (wraps m642mid.exe)
  banks/NN.json              sound bank definition (instruments/drums/envelopes)
  samples/NN/<off>_<n>.aiff  decoded AIFF per unique sample record used by bank NN
  sampledata.bin             the shared TBL sample region
  banksets.bin / banksets.json  per-sequence bank-set blob (0x7F0000)
  audio.json                 manifest tying it all together
"""
import json
import os
import struct
import subprocess
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "sm64"))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import disassemble_sound as ds  # noqa: E402
import midi_convert  # noqa: E402
import vadpcm  # noqa: E402
from rom import Rom  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "out", "audio")

# B3313 blob bases (file offsets), confirmed against audio_init + runtime fixup.
SEQ_BASE = 0x01210000
CTL_BASE = 0x0057B720
TBL_BASE = 0x00593560
CTL_SIZE = 97248
TBL_SIZE = 2336528
BANKSETS_BASE = 0x007F0000
BANKSETS_SIZE = 0x200


def seqfile(data, filetype):
    magic, cnt = struct.unpack_from(">HH", data, 0)
    assert magic == filetype, (magic, filetype)
    prev = (4 + cnt * 8 + 15) // 16 * 16
    ents = []
    for i in range(cnt):
        o, l = struct.unpack_from(">II", data, 4 + i * 8)
        ents.append((o, l))
        prev = max(prev, o + l)
    return ents, prev


def parse_sample_rec(data, sa):
    """Parse a 20-byte sample record -> dict (offsets relative to sample region)."""
    zero, addr, loop, book, size = struct.unpack_from(">IIIII", data, sa)
    assert zero == 0, (sa, zero)
    lp = ds.parse_loop(loop, data)
    bk = ds.parse_book(book, data)
    return {
        "rec": sa,
        "addr": addr,
        "size": size,
        "loopAddr": loop,
        "bookAddr": book,
        "loop": {"start": lp.start, "end": lp.end, "count": lp.count,
                 "state": list(lp.state) if lp.state is not None else None},
        "book": {"order": bk.order, "npredictors": bk.npredictors,
                 "table": list(bk.table)},
    }


def parse_sound(data, o):
    sample_addr, tuning = struct.unpack_from(">If", data, o)
    if sample_addr == 0:
        return None
    return {"sampleOff": sample_addr, "tuning": ds.round_f32(tuning)}


def parse_bank(rom, ctl_ents, tbl_ents, index):
    o, l = ctl_ents[index]
    entry = rom.read(CTL_BASE + o, l)
    ni, nd, shared, date = struct.unpack_from(">IIII", entry[:16])
    assert shared in (0, 1), (index, shared)
    data = entry[16:]
    (drum_base,) = struct.unpack_from(">I", data, 0)

    inst_ptrs = [struct.unpack_from(">I", data, 4 + i * 4)[0] for i in range(ni)]

    insts = []
    for i, a in enumerate(inst_ptrs):
        if a == 0:
            insts.append(None)
            continue
        # Record layout (see stock parse_inst): u8 loaded(0), u8 normal_range_lo,
        # u8 normal_range_hi, u8 release_rate, u32 envelope_addr.
        _loaded, rlo, rhi, rr, env = struct.unpack_from(">BBBBI", data, a)
        insts.append({
            "addr": a, "releaseRate": rr, "rangeLo": rlo, "rangeHi": rhi,
            "envelope": env,
            "soundLo": parse_sound(data, a + 8),
            "sound": parse_sound(data, a + 16),
            "soundHi": parse_sound(data, a + 24),
        })

    drums = []
    if drum_base:
        for i in range(nd):
            a = struct.unpack_from(">I", data, drum_base + i * 4)[0]
            rr, pan, _ld, _pd = struct.unpack_from(">BBBB", data, a)
            drums.append({
                "addr": a, "releaseRate": rr, "pan": pan,
                "envelope": struct.unpack_from(">I", data, a + 12)[0],
                "sound": parse_sound(data, a + 4),
            })

    # Sample records referenced by this bank (offset-keyed; may alias).
    sample_offs = set()
    for ins in insts:
        if not ins:
            continue
        for k in ("soundLo", "sound", "soundHi"):
            if ins[k]:
                sample_offs.add(ins[k]["sampleOff"])
    for d in drums:
        if d["sound"]:
            sample_offs.add(d["sound"]["sampleOff"])
    samples = {}
    for so in sorted(sample_offs):
        samples["%X" % so] = parse_sample_rec(data, so)

    # Envelopes: every env addr referenced by insts/drums.  Stock's
    # parse_envelope only stops on a negative delay, so a mid-envelope delay of
    # 0 (legal for B3313) makes it run past the end of the envelope.  Clip each
    # envelope to the next structural address in the bank.
    env_addrs = set()
    for ins in insts:
        if ins:
            env_addrs.add(ins["envelope"])
    for d in drums:
        env_addrs.add(d["envelope"])
    marks = {0, len(data)}
    if drum_base:
        marks.add(drum_base)
        marks.add(drum_base + 4 * nd)
    marks.update(a for a in inst_ptrs if a)
    marks.update(d["addr"] for d in drums)
    marks.update(sample_offs)
    marks.update(s["bookAddr"] for s in samples.values() if s["bookAddr"])
    marks.update(s["loopAddr"] for s in samples.values() if s["loopAddr"])
    marks.update(env_addrs)
    marks = sorted(m for m in marks if 0 <= m <= len(data))
    envelopes = {}
    for a in sorted(env_addrs):
        env = ds.parse_envelope(a, data)
        end = next((m for m in marks if m > a), len(data))
        env = env[:(end - a) // 4]
        envelopes["%X" % a] = [[dl, ar] for dl, ar in env]

    return {
        "index": index,
        "name": "%02X" % index,
        "date": date,
        "numInstruments": ni,
        "numDrums": nd,
        "shared": shared,
        # Byte length of the CTL payload (entry minus its 16-byte header);
        # the reassembler needs it to clip envelopes at the payload end.
        "payloadLen": len(data),
        # Drum-table offset inside the CTL payload (0 = no drums).  The payload
        # begins with this word, so the reassembler must emit it verbatim.
        "drumBase": drum_base,
        "ctl": {"file": CTL_BASE + o, "offset": o, "length": l},
        "tbl": {"file": TBL_BASE + tbl_ents[index][0],
                "offset": tbl_ents[index][0], "length": tbl_ents[index][1]},
        "instrumentList": inst_ptrs,
        "instruments": insts,
        "drums": drums,
        "envelopes": envelopes,
        "samples": samples,
    }


def sample_rate_for(tunings):
    tunings = tunings or [1.0]
    if len(set(tunings)) == 1:
        return int(32000 * tunings[0])
    if min(tunings) <= 0.5 <= max(tunings):
        return 16000
    if min(tunings) <= 1.0 <= max(tunings):
        return 32000
    if min(tunings) <= 1.5 <= max(tunings):
        return 48000
    if min(tunings) <= 2.5 <= max(tunings):
        return 80000
    return int(16000 * (min(tunings) + max(tunings)))


def main():
    rom = Rom()
    os.makedirs(OUT, exist_ok=True)

    seq_data = rom.read(SEQ_BASE, 0x5FCB0 + 0x40)
    ctl_data = rom.read(CTL_BASE, CTL_SIZE)
    tbl_data = rom.read(TBL_BASE, TBL_SIZE)

    seq_ents, seq_end = seqfile(seq_data, 3)
    ctl_ents, _ = seqfile(ctl_data, 1)
    tbl_ents, _ = seqfile(tbl_data, 2)
    assert len(ctl_ents) == len(tbl_ents) == 38, (len(ctl_ents), len(tbl_ents))

    # ---- sequence names from silved.config ------------------------------
    names = []
    cfgp = os.path.join(ROOT, "ref", "silved.config")
    if os.path.exists(cfgp):
        cfg = json.load(open(cfgp, encoding="utf-8-sig"))
        names = cfg.get("MusicConfig", {}).get("SqeuenceNames", [])

    def safe(s):
        s = s.strip()
        keep = "".join(c if (c.isalnum() or c in " -_") else "_" for c in s)
        return keep.strip().replace(" ", "_")[:48] or "unnamed"

    # ---- sequences ------------------------------------------------------
    seqdir = os.path.join(OUT, "sequences")
    os.makedirs(seqdir, exist_ok=True)
    seq_manifest = []
    for i, (o, l) in enumerate(seq_ents):
        payload = rom.read(SEQ_BASE + o, l)
        nm = names[i] if i < len(names) else ""
        label = "%03d_%s" % (i, safe(nm) if nm else "seq")
        m64 = os.path.join(seqdir, label + ".m64")
        with open(m64, "wb") as f:
            f.write(payload)
        seq_manifest.append({
            "index": i, "name": nm, "file": SEQ_BASE + o, "offset": o,
            "length": l, "m64": os.path.relpath(m64, ROOT).replace("\\", "/"),
            "_m64abs": m64,
        })

    # ---- pseudo-asm via seq_decoder.py ----------------------------------
    dec = os.path.join(ROOT, "tools", "sm64", "seq_decoder.py")
    for m in seq_manifest:
        outp = m["_m64abs"][:-4] + ".seq"
        try:
            with open(outp, "w") as f:
                subprocess.run([sys.executable, dec, m["_m64abs"]],
                               stdout=f, stderr=subprocess.DEVNULL, check=True)
            m["asm"] = os.path.relpath(outp, ROOT).replace("\\", "/")
        except Exception as e:  # noqa: BLE001
            m["asmError"] = str(e)

    # ---- MIDI via m642mid_cli.exe (wrapper around m642mid.exe) ----------
    # m642mid.exe is Skelux's "M64 to MIDI" GUI app; tools/m642mid_cli.cs
    # drives its converter methods headlessly. See that file for details.
    middir = os.path.join(OUT, "midi")
    os.makedirs(middir, exist_ok=True)
    for m in seq_manifest:
        rel, err = midi_convert.convert_one(m["_m64abs"], middir)
        if rel:
            m["midi"] = rel
        else:
            m["midiError"] = err
        m.pop("_midabs", None)

    for m in seq_manifest:
        m.pop("_m64abs", None)

    # ---- banks ----------------------------------------------------------
    bankdir = os.path.join(OUT, "banks")
    os.makedirs(bankdir, exist_ok=True)
    banks = []
    for i in range(38):
        b = parse_bank(rom, ctl_ents, tbl_ents, i)
        banks.append(b)
        with open(os.path.join(bankdir, b["name"] + ".json"), "w",
                  encoding="utf-8") as f:
            json.dump(b, f, indent=1)

    # ---- shared sample data + AIFFs ------------------------------------
    # TBL: all 38 entries alias one region; dump it whole.
    toff, tlen = tbl_ents[0]
    assert all((o, l) == (toff, tlen) for o, l in tbl_ents), "TBL not uniform"
    with open(os.path.join(OUT, "sampledata.bin"), "wb") as f:
        f.write(rom.read(TBL_BASE + toff, tlen))

    # AIFFs: one per unique (bank, sampleOff) record. Sample offsets in a bank
    # record are relative to the shared TBL region, but the *record* (addr/
    # loop/book) lives in the bank payload; the actual compressed bytes live at
    # record.addr within the shared sample region.
    sdir = os.path.join(OUT, "samples")
    os.makedirs(sdir, exist_ok=True)
    shared = rom.read(TBL_BASE + toff, tlen)
    aiff_count = 0
    for b in banks:
        bd = os.path.join(sdir, b["name"])
        os.makedirs(bd, exist_ok=True)
        # tunings per sample offset
        tuning = {}
        for ins in b["instruments"]:
            if not ins:
                continue
            for k in ("soundLo", "sound", "soundHi"):
                if ins[k]:
                    tuning.setdefault(ins[k]["sampleOff"], []).append(ins[k]["tuning"])
        for d in b["drums"]:
            if d["sound"]:
                tuning.setdefault(d["sound"]["sampleOff"], []).append(d["sound"]["tuning"])
        for offkey, rec in b["samples"].items():
            addr = rec["addr"]
            size = rec["size"]
            if size % 9 != 0:
                if size % 9 != 1:
                    b.setdefault("aiffErrors", {})[offkey] = (
                        "size %d not a multiple of 9" % size)
                    continue
                size -= 1
            raw = shared[addr:addr + size]
            fn = os.path.join(bd, "%s_%s.aiff" % (offkey, b["name"]))
            try:
                bk = rec["book"]
                samples = vadpcm.decode(raw, bk["order"], bk["npredictors"],
                                        bk["table"])
                vadpcm.write_aiff(samples, sample_rate_for(
                    tuning.get(int(offkey, 16))), fn, loop=rec["loop"])
                aiff_count += 1
            except Exception as e:  # noqa: BLE001
                b.setdefault("aiffErrors", {})[offkey] = str(e)

    # ---- bank sets ------------------------------------------------------
    bs_raw = rom.read(BANKSETS_BASE, BANKSETS_SIZE)
    with open(os.path.join(OUT, "banksets.bin"), "wb") as f:
        f.write(bs_raw)
    offs = [struct.unpack_from(">H", bs_raw, k * 2)[0] for k in range(125)]
    sets = []
    for s in range(125):
        p = offs[s]
        n = bs_raw[p]
        ids = [bs_raw[p + 1 + k] for k in range(n)]
        sets.append({"seq": s, "numBanks": n, "banks": ids})
    with open(os.path.join(OUT, "banksets.json"), "w", encoding="utf-8") as f:
        json.dump({"base": BANKSETS_BASE, "count": 125, "sets": sets}, f, indent=1)

    # ---- manifest -------------------------------------------------------
    manifest = {
        "rom": os.path.basename(rom.path),
        "blobs": {
            "sequences": {"base": SEQ_BASE, "count": len(seq_ents),
                          "chainEnd": SEQ_BASE + seq_end},
            "ctl": {"base": CTL_BASE, "count": len(ctl_ents), "size": CTL_SIZE},
            "tbl": {"base": TBL_BASE, "count": len(tbl_ents), "size": TBL_SIZE,
                    "sharedOffset": toff, "sharedLength": tlen},
            "banksets": {"base": BANKSETS_BASE, "size": BANKSETS_SIZE},
        },
        "sequences": seq_manifest,
        "banks": [{"index": b["index"], "name": b["name"], "date": b["date"],
                   "numInstruments": b["numInstruments"],
                   "numDrums": b["numDrums"],
                   "json": "banks/%s.json" % b["name"]} for b in banks],
        "aiffWritten": aiff_count,
        "midiWritten": sum(1 for m in seq_manifest if "midi" in m),
    }
    with open(os.path.join(OUT, "audio.json"), "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=1)

    # Merge an "audio" summary into out/index.json (created by export.py).
    idxp = os.path.join(ROOT, "out", "index.json")
    idx = {}
    if os.path.exists(idxp):
        idx = json.load(open(idxp, encoding="utf-8"))
    idx["audio"] = {
        "blobs": manifest["blobs"],
        "numSequences": len(seq_manifest),
        "numBanks": len(banks),
        "numSamples": aiff_count,
        "numMidi": manifest["midiWritten"],
        "manifest": "audio/audio.json",
    }
    with open(idxp, "w", encoding="utf-8") as f:
        json.dump(idx, f, indent=1)

    print("sequences:", len(seq_ents))
    print("banks:", len(banks), "aiff:", aiff_count)
    print("banksets:", len(sets))
    print("wrote", OUT)


if __name__ == "__main__":
    main()
