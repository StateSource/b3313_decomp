"""Probe the 'SLB!' container used by B3313's compressed asset blocks.

B3313 replaced SM64's MIO0 with a custom container.  This script locates every
'SLB!' magic in the ROM, prints the header fields, and looks for the matching
decompressor in the code so the format can be reverse-engineered.
"""
import struct
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, VA_DELTA


def find_all(data, magic):
    pos = 0
    while True:
        i = data.find(magic, pos)
        if i < 0:
            return
        yield i
        pos = i + 4


def main():
    rom = Rom()
    d = rom.data
    hits = list(find_all(d, b"SLB!"))
    print("SLB! hits:", len(hits))
    for h in hits[:40]:
        f = struct.unpack(">12I", d[h + 4:h + 52])
        print("  file %08X  VA %08X  fields: %s"
              % (h, h + VA_DELTA, " ".join("%08X" % x for x in f)))
    # also count other candidate magics
    for m in (b"MIO0", b"SLB1", b"SLB2", b"YYSZ", b"YYS2"):
        print("%s hits: %d" % (m.decode(), len(list(find_all(d, m)))))


main()
