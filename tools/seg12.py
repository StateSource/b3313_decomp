"""Segment 0x12 looks like a *secondary script bank* per course (like 0x15).

Enumerate every 0x17 definition of segment 0x12, dump the first records of each
range, and find every call site (0x00/0x01/0x06/0x11/0x0C) whose target lands
inside one of those ranges.
"""
import sys, os, re

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom

ANY = rb"(?:[\s\S])"
SEG_RE = re.compile(rb"\x17\x0c\x00((?:[\s\S]))([\s\S]{4})([\s\S]{4})")
CALL_RE = re.compile(rb"([\x00\x01\x06\x11])((?:[\s\S]){2,3})\x12([\s\S]{3})")


def b2n(b):
    return int.from_bytes(b, "big")


def dump(r, a, n):
    for i in range(n):
        if not (0 <= a < r.size - 16):
            break
        ln = r.u8(a + 1)
        if ln == 0 or ln > 0x40:
            break
        print("    %08X  %s" % (a, r.read(a, ln).hex(" ")))
        a += ln


def main():
    r = Rom()
    ranges = []
    for m in SEG_RE.finditer(r.data):
        if m.group(1)[0] == 0x12:
            ranges.append((m.start(), b2n(m.group(2)), b2n(m.group(3))))
    print("0x17 definitions of seg 0x12: %d" % len(ranges))
    for site, s, e in ranges:
        print("  site %08X -> %08X..%08X (len %X)" % (site, s, e, e - s))

    uniq = sorted({(s, e) for _, s, e in ranges})
    print("\ndistinct ranges: %d" % len(uniq))
    for s, e in uniq:
        print("  %08X..%08X" % (s, e))

    print("\ncall sites targeting seg 0x12:")
    hits = 0
    for m in CALL_RE.finditer(r.data):
        op = m.group(1)[0]
        off = b2n(m.group(3))
        for s, e in uniq:
            if s <= s + off < e:
                print("  %08X op %02X off %06X -> %08X  raw %s" %
                      (m.start(), op, off, s + off,
                       r.read(m.start(), 16).hex(" ")))
                hits += 1
                break
    print("  total %d" % hits)


if __name__ == "__main__":
    main()
