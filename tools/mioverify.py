"""Verify the container records that walk.py reported, and compare against the
exhaustive (start,end) pair scan from mioconf.py.

Prints the raw bytes at each walk-reported script offset so we can confirm the
record really is `1A 0C 00 <seg> u32 start u32 end`, and cross-checks the
container start against the MIO0 header fields.
"""
import json
import struct

from rom import Rom

WALK = "build/walk.json"


def main():
    r = Rom()
    w = json.load(open(WALK, encoding="utf-8"))
    conts = w.get("containers", [])
    print("walk containers:", len(conts))
    for d in conts:
        p = d["script"]
        raw = r.read(p, 12)
        hdr = r.read(d["start"], 16)
        magic, size, A, B = struct.unpack(">4sIII", hdr)
        ok = raw[0] == 0x1A and raw[1] == 0x0C
        print("  script %08X raw=%s  ok=%s  seg %02X  start %08X end %08X"
              % (p, raw.hex(" "), ok, d["segment"], d["start"], d["end"]))
        print("      header %s size=%06X A=%05X B=%05X  B+size=%06X  "
              "declared_end-start=%06X"
              % (magic.decode("latin1"), size, A, B, B + size,
                 d["end"] - d["start"]))

    # Exhaustive scan for the record anywhere in the ROM.
    print("\n--- exhaustive 1A 0C 00 <seg> (start,end) scan ---")
    all_recs = []
    for p in range(0, r.size - 12):
        if r.data[p] != 0x1A or r.data[p + 1] != 0x0C or r.data[p + 2] != 0x00:
            continue
        a, b = struct.unpack_from(">II", r.data, p + 4)
        if r.read(a, 4) != b"MIO0":
            continue
        size, A, B = struct.unpack_from(">III", r.data, a + 4)
        all_recs.append((p, r.data[p + 3], a, b, size, A, B))
    print("total:", len(all_recs))
    for p, seg, a, b, size, A, B in all_recs:
        print("  script %08X seg %02X data %08X..%08X  size %06X A %05X B %05X "
              "hdr_end %08X  delta %+d"
              % (p, seg, a, b, size, A, B, a + B + size, b - (a + B + size)))


main()
