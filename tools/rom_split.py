"""Split the B3313 ROM into an editable, make-driven tree.

Layout produced under rom/:
  header.bin                 0x000000..0x001000  (N64 boot header + CIC bootcode)
  blobs/<name>.bin           every region we've decoded (segments, audio, ...)
  gaps/<n>.bin               everything else, frozen verbatim
  manifest.json              ordered chunk list: how to stitch them back

`make rom` (tools/rom_build.py) concatenates the chunks in manifest order and
recomputes the 6102 header checksums, so an edited blob still boots.
"""
import json
import os
import struct
import sys

from rom import Rom  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROMDIR = os.path.join(ROOT, "rom")

# Regions we have decoded and therefore want as separate, editable blobs.
# (start, end, name) -- file offsets, end exclusive.
def named_regions(rom):
    idx = json.load(open(os.path.join(ROOT, "out", "index.json")))
    regs = []
    for seg, v in sorted(idx["segments"].items()):
        regs.append((v["start"], v["end"], "seg" + seg))
    seq = idx.get("audio", {}).get("blobs", {})
    # Audio blobs: fall back to the constants in audio_export if index.json
    # doesn't carry them yet (first run ordering).
    import audio_export as ae
    regs.append((ae.SEQ_BASE, SEQ_END(rom, ae), "audio_sequences"))
    regs.append((ae.CTL_BASE, ae.CTL_BASE + ae.CTL_SIZE, "audio_ctl"))
    regs.append((ae.TBL_BASE, ae.TBL_BASE + ae.TBL_SIZE, "audio_tbl"))
    regs.append((ae.BANKSETS_BASE, ae.BANKSETS_BASE + ae.BANKSETS_SIZE,
                 "audio_banksets"))
    return regs


def SEQ_END(rom, ae):
    d = rom.read(ae.SEQ_BASE, 0x60000)
    magic, cnt = struct.unpack_from(">HH", d, 0)
    prev = (4 + cnt * 8 + 15) // 16 * 16
    for i in range(cnt):
        o, l = struct.unpack_from(">II", d, 4 + i * 8)
        prev = max(prev, o + l)
    return ae.SEQ_BASE + prev


def build_chunks(rom):
    """Full coverage of the ROM as an ordered list of chunks."""
    regs = sorted(named_regions(rom))
    # sanity: no overlaps
    for i in range(1, len(regs)):
        assert regs[i][0] >= regs[i - 1][1], \
            "overlap %s / %s" % (regs[i - 1][2], regs[i][2])

    chunks = []
    pos = 0
    gap = 0
    for s, e, name in regs:
        if s > pos:
            chunks.append({"kind": "gap", "file": "gaps/%03d.bin" % gap,
                           "offset": pos, "length": s - pos})
            gap += 1
        chunks.append({"kind": "blob", "name": name, "file": "blobs/%s.bin" % name,
                       "offset": s, "length": e - s})
        pos = e
    if pos < rom.size:
        chunks.append({"kind": "gap", "file": "gaps/%03d.bin" % gap,
                       "offset": pos, "length": rom.size - pos})
        pos = rom.size
    assert pos == rom.size
    return chunks


def main():
    rom = Rom()
    os.makedirs(os.path.join(ROMDIR, "blobs"), exist_ok=True)
    os.makedirs(os.path.join(ROMDIR, "gaps"), exist_ok=True)

    # The boot header is its own chunk so the CIC/CI words stay editable.
    chunks = build_chunks(rom)
    assert chunks[0]["offset"] == 0 and chunks[0]["kind"] == "gap"
    head_tail = chunks[0]["length"] - 0x1000
    chunks[0] = {"kind": "header", "file": "header.bin", "offset": 0,
                 "length": 0x1000}
    if head_tail > 0:
        chunks.insert(1, {"kind": "gap", "file": "gaps/000_head.bin",
                          "offset": 0x1000, "length": head_tail})

    for c in chunks:
        p = os.path.join(ROMDIR, c["file"].replace("/", os.sep))
        with open(p, "wb") as f:
            f.write(rom.read(c["offset"], c["length"]))

    manifest = {
        "rom": os.path.basename(rom.path),
        "size": rom.size,
        "checksum": "n64-6102",
        "chunks": chunks,
    }
    with open(os.path.join(ROMDIR, "manifest.json"), "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=1)

    nblobs = sum(1 for c in chunks if c["kind"] == "blob")
    print("chunks:", len(chunks), "blobs:", nblobs,
          "gaps:", sum(1 for c in chunks if c["kind"] == "gap"))
    print("wrote", ROMDIR)


if __name__ == "__main__":
    main()
