"""Corrected census: which segments do area geo (0x1F), collision (0x2E) and
macro (0x39) records reference?

Record layouts (per ref/BIFE/main.js and tools/export.py):
  1F 08 <area> <b3> <seg> <u24 off>
  2E 08 <b2> <b3> <seg> <u24 off>
  39 08 <b2> <b3> <seg> <u24 off>
Also lists every 0x17 definition of segments 09/0A/19 with its site address.
"""
import sys, os, re, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom

ANY = r"(?:[\s\S])"
GEO_RE = re.compile(rb"\x1f\x08(" + ANY.encode() + rb")(" + ANY.encode() +
                    rb")(" + ANY.encode() + rb")([\s\S]{3})")
COLL_RE = re.compile(rb"\x2e\x08(" + ANY.encode() + rb")(" + ANY.encode() +
                     rb")(" + ANY.encode() + rb")([\s\S]{3})")
MAC_RE = re.compile(rb"\x39\x08(" + ANY.encode() + rb")(" + ANY.encode() +
                    rb")(" + ANY.encode() + rb")([\s\S]{3})")
SEG_RE = re.compile(rb"\x17\x0c\x00((?:[\s\S]))([\s\S]{4})([\s\S]{4})")


def b2n(b):
    return int.from_bytes(b, "big")


def main():
    rom = Rom()
    for nm, rx in (("geo 0x1F", GEO_RE), ("coll 0x2E", COLL_RE),
                   ("macro 0x39", MAC_RE)):
        c = collections.Counter()
        off = collections.defaultdict(list)
        for m in rx.finditer(rom.data):
            s = m.group(3)[0]
            c[s] += 1
            off[s].append(b2n(m.group(4)))
        print("%s refs by segment: %s" % (
            nm, ", ".join("%02X:%d" % (s, n) for s, n in sorted(c.items()))))
        for s in sorted(off):
            v = sorted(off[s])
            if len(v) > 1:
                print("   seg %02X: n=%-5d off min=%06X max=%06X" %
                      (s, len(v), v[0], v[-1]))

    print("\n0x17 definitions of seg 09 / 0A / 19 (site -> range):")
    for m in SEG_RE.finditer(rom.data):
        s = m.group(1)[0]
        if s in (0x09, 0x0A, 0x19):
            print("  seg %02X @%08X  %08X..%08X" %
                  (s, m.start(), b2n(m.group(2)), b2n(m.group(3))))


if __name__ == "__main__":
    main()
