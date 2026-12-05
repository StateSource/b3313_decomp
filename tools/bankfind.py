"""Whole-ROM scan for script-bank entry structures.

Looks for:
  * `0x0C` course-select records: 0c 0c 02 00 00 00 00 <cid> <seg> <u24 off>
  * per-course stubs: 00 10 00 <seg> |u32|u32| <seg> <u24> then 07 04 00 00
and groups the hits into contiguous runs, which is how the main bank at
0x002ABCA0 is laid out.  Any second run elsewhere is a second script bank.
"""
import re
import sys

from rom import Rom

COURSE_RE = re.compile(rb"\x0c\x0c\x02\x00\x00\x00\x00(.)((?:[\s\S]){4})")
STUB_RE = re.compile(rb"\x00\x10\x00(.)((?:[\s\S]){4})((?:[\s\S]){4})\1((?:[\s\S]){3})\x07\x04\x00\x00")


def runs(hits, stride):
    if not hits:
        return []
    out, cur = [], [hits[0]]
    for a, b in zip(hits, hits[1:]):
        if b - a == stride:
            cur.append(b)
        else:
            out.append(cur)
            cur = [b]
    out.append(cur)
    return out


def main():
    r = Rom()
    lo, hi = 0x1000, r.size

    print("=== course-select record runs (>=3 contiguous) ===")
    ch = [m.start() for m in COURSE_RE.finditer(r.data, lo, hi)]
    print("total hits:", len(ch))
    for run in runs(ch, 12):
        if len(run) < 3:
            continue
        ids = [r.u8(h + 7) for h in run]
        segs = {}
        for h in run:
            segs.setdefault(r.u8(h + 8), 0)
            segs[r.u8(h + 8)] += 1
        print("  %08X..%08X  n=%3d  segs %s  ids %s"
              % (run[0], run[-1] + 12, len(run),
                 {f"{k:02X}": v for k, v in segs.items()},
                 ",".join(str(i) for i in ids)))

    print("\n=== stub runs (>=2 contiguous) ===")
    sh = [m.start() for m in STUB_RE.finditer(r.data, lo, hi)]
    print("total stub hits:", len(sh))
    for run in runs(sh, 20):
        if len(run) < 2:
            continue
        print("  %08X..%08X  n=%3d" % (run[0], run[-1] + 20, len(run)))
        for h in run[:3] + run[-1:]:
            b = r.read(h, 20)
            print("     %08X seg %02X %08X..%08X jump %02X+%X  %s"
                  % (h, b[3], int.from_bytes(b[4:8], "big"),
                     int.from_bytes(b[8:12], "big"), b[12],
                     int.from_bytes(b[13:16], "big"), b.hex(" ")))

    print("\n=== lone stubs (not in a run) ===")
    n = 0
    for run in runs(sh, 20):
        if len(run) == 1:
            n += 1
            if n <= 25:
                h = run[0]
                b = r.read(h, 20)
                print("  %08X seg %02X %08X..%08X jump %02X+%X"
                      % (h, b[3], int.from_bytes(b[4:8], "big"),
                         int.from_bytes(b[8:12], "big"), b[12],
                         int.from_bytes(b[13:16], "big")))
    print("  ... total lone stubs:", n)


main()
