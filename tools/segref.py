"""Which segments do the area geo (0x1F) / collision (0x2E) / macro (0x39)
records actually reference, and what offset ranges?

Also censuses every 0x17 definition and 0x1A container by segment, so we can
see whether a container upload is meant to *redefine* a segment (payload base)
or merely fill an already-defined one.
"""
import sys, os, re, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom

SEG_RE = re.compile(rb"\x17\x0c\x00((?:[\s\S]))([\s\S]{4})([\s\S]{4})")
CONT_RE = re.compile(rb"\x1a\x0c\x00((?:[\s\S]))([\s\S]{4})([\s\S]{4})")
GEO_RE = re.compile(rb"\x1f\x08\x00((?:[\s\S]))([\s\S]{3})")
COLL_RE = re.compile(rb"\x2e\x08\x00((?:[\s\S]))([\s\S]{3})")
MAC_RE = re.compile(rb"\x39\x08\x00((?:[\s\S]))([\s\S]{3})")


def b2n(b):
    return int.from_bytes(b, "big")


def main():
    rom = Rom()
    segs = collections.defaultdict(list)
    for m in SEG_RE.finditer(rom.data):
        segs[m.group(1)[0]].append((b2n(m.group(2)), b2n(m.group(3))))
    conts = collections.defaultdict(list)
    for m in CONT_RE.finditer(rom.data):
        conts[m.group(1)[0]].append((b2n(m.group(2)), b2n(m.group(3))))

    print("0x17 segment definitions:")
    for s in sorted(segs):
        rs = segs[s]
        print("  %02X n=%-3d %s" % (s, len(rs),
              " ".join("%08X..%08X" % r for r in rs[:4])))
    print("\n0x1A containers by segment:")
    for s in sorted(conts):
        rs = conts[s]
        print("  %02X n=%-3d %s" % (s, len(rs),
              " ".join("%08X..%08X" % r for r in rs[:6])))

    for nm, rx in (("geo 0x1F", GEO_RE), ("coll 0x2E", COLL_RE),
                   ("macro 0x39", MAC_RE)):
        c = collections.Counter()
        off = collections.defaultdict(list)
        for m in rx.finditer(rom.data):
            s = m.group(1)[0]
            c[s] += 1
            off[s].append(b2n(m.group(2)))
        print("\n%s refs by segment: %s" % (
            nm, ", ".join("%02X:%d" % (s, n) for s, n in sorted(c.items()))))
        for s in (0x09, 0x0A, 0x19):
            if s in off:
                v = sorted(off[s])
                print("   seg %02X: n=%d min=%X max=%X" % (s, len(v), v[0], v[-1]))


if __name__ == "__main__":
    main()
