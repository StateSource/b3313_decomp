"""Probe: walk every uncompressed F3DEX2 display list in the ROM and histogram
its commands, so we can find the texture/material commands for real."""
import sys, os, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, VA_DELTA

MAGIC = bytes.fromhex("e700000000000000")


def walk_dl(rom, a, limit=20000):
    n = 0
    while n < limit:
        if a + 8 > rom.size:
            return None
        op = rom.u8(a)
        n += 1
        a += 8
        if op == 0xB8:
            return a
    return None


def main():
    rom = Rom()
    d = rom.data
    starts = []
    i = -1
    while True:
        i = d.find(MAGIC, i + 1)
        if i < 0:
            break
        starts.append(i)
    print("magic hits:", len(starts))

    hist = collections.Counter()
    ends = collections.Counter()
    ok = 0
    ranges = []
    for s in starts:
        e = walk_dl(rom, s)
        if e is None:
            ends["unterminated"] += 1
            continue
        ok += 1
        ranges.append((s, e))
        a = s
        while a < e:
            hist[rom.u8(a)] += 1
            a += 8
    print("walked OK:", ok, " bad:", len(starts) - ok)
    print("histogram (op: count):")
    for op in sorted(hist):
        print("  %02X : %d" % (op, hist[op]))
    if ranges:
        lo = min(r[0] for r in ranges)
        hi = max(r[1] for r in ranges)
        print("address range: %08X .. %08X" % (lo, hi))
        # bucket by 1MB
        b = collections.Counter(r[0] >> 20 for r in ranges)
        print("by 1MB bucket:", {hex(k): v for k, v in sorted(b.items())})
    # overlapping starts: keep only maximal lists
    keep = []
    for s, e in sorted(ranges):
        if keep and s < keep[-1][1]:
            continue
        keep.append((s, e))
    print("non-overlapping display lists:", len(keep))
    with open(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                           "build", "dls.txt"), "w") as f:
        for s, e in keep:
            f.write("%08X %08X %d\n" % (s, e, e - s))


if __name__ == "__main__":
    main()
