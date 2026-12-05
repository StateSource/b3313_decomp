"""Solve the per-area light-table layout at the start of each area's seg-0x0E blob.

The display lists only ever issue two G_MOVEMEM light loads per list:
  G_MV_L1 (index 0x88) <- blob+0x00, 16 bytes
  G_MV_L0 (index 0x86) <- blob+0x08, 16 bytes
So the light table is a 0x18-byte record (the SM64 Lights1 struct) whose
ambient sits at +0x00 and whose single directional light sits at +0x08.
This script dumps the record columns for every area to confirm that.
"""
import json
import collections

from rom import Rom


def main():
    rom = Rom()
    dm = json.load(open("build/dlmap.json", encoding="utf-8"))
    amb = collections.Counter()
    lit = collections.Counter()
    tail = collections.Counter()
    n = 0
    for a in dm["areas"]:
        lo = a["row"][0]
        if not lo:
            continue
        b = rom.read(lo, 0x18)
        n += 1
        amb[bytes(b[0:8]).hex()] += 1
        lit[bytes(b[8:0x10]).hex()] += 1
        tail[bytes(b[0x10:0x18]).hex()] += 1
    print("areas with blobs:", n)
    print("distinct ambient(+0x00):", len(amb))
    for k, v in amb.most_common(5):
        print("   %s x%d" % (k, v))
    print("distinct light(+0x08):", len(lit))
    for k, v in lit.most_common(5):
        print("   %s x%d" % (k, v))
    print("tail(+0x10..0x18):", len(tail))
    for k, v in tail.most_common(5):
        print("   %s x%d" % (k, v))

    # Do any areas carry more than one light set?  Look for the same record
    # signature repeating at +0x18, +0x30 ...
    rep = collections.Counter()
    for a in dm["areas"]:
        lo = a["row"][0]
        if not lo:
            continue
        b = rom.read(lo, 0x18 * 4)
        k = 0
        while k + 0x18 <= len(b):
            rec = b[k:k + 0x18]
            if rec[3] or rec[7] or rec[0x0B] or rec[0x0F] or rec[0x13]:
                break
            k += 0x18
        rep[(k // 0x18) if k else 0] += 1
    print("apparent light-set count per area:", dict(rep))


main()
