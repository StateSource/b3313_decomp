"""What is the relationship between a 0x1A MIO0 container record and the
0x17 seg-09 / seg-0A definitions that sit next to it?

For every 0x1A container in the ROM, dump the surrounding script records and
compare the container's payload bytes against the seg-09/seg-0A ranges defined
nearby (and against every other 0x17 range of those segments).
"""
import sys, os, re, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom

CONT_RE = re.compile(rb"\x1a\x0c\x00((?:[\s\S]))([\s\S]{4})([\s\S]{4})")
SEG_RE = re.compile(rb"\x17\x0c\x00((?:[\s\S]))([\s\S]{4})([\s\S]{4})")


def b2n(b):
    return int.from_bytes(b, "big")


def main():
    r = Rom()
    segs = collections.defaultdict(list)
    for m in SEG_RE.finditer(r.data):
        segs[m.group(1)[0]].append((m.start(), b2n(m.group(2)), b2n(m.group(3))))

    seen = set()
    for m in CONT_RE.finditer(r.data):
        seg = m.group(1)[0]
        s, e = b2n(m.group(2)), b2n(m.group(3))
        if (seg, s, e) in seen or not (0 <= s < r.size):
            continue
        seen.add((seg, s, e))
        if r.read(s, 4) != b"MIO0":
            continue
        size = r.u32(s + 4)
        A = r.u32(s + 8)
        B = r.u32(s + 12)
        pay = s + B
        print("== container seg %02X @%08X  %08X..%08X  size=%X A=%X B=%X payload@%08X"
              % (seg, m.start(), s, e, size, A, B, pay))
        # nearby 0x17 defs of seg 09/0A within +-0x200
        for st, a, b in segs.get(0x09, []) + segs.get(0x0A, []):
            if abs(st - m.start()) < 0x400:
                same = None
                if 0 <= a < r.size and b > a:
                    ln = min(b - a, size)
                    same = (r.read(a, ln) == r.read(pay, ln))
                print("   near 0x17 @%08X seg %02X %08X..%08X len=%X payload-equal=%s"
                      % (st, 0x09 if (st, a, b) in segs.get(0x09, []) else 0x0A,
                         a, b, b - a, same))
        # does the payload match ANY 0x17 range of seg 09/0A?
        for sg in (0x09, 0x0A):
            for st, a, b in segs.get(sg, []):
                if not (0 <= a < r.size and b > a):
                    continue
                ln = min(b - a, 64)
                if r.read(a, ln) == r.read(pay, ln):
                    print("   MATCH seg %02X @%08X %08X..%08X (first 64B)" %
                          (sg, st, a, b))
        print()


if __name__ == "__main__":
    main()
