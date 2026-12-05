"""Raw-byte scan for MIPS instructions that materialise the 'MIO0' magic, plus
a scan for the classic mio0 decoder's characteristic constants.

Encodings checked:
  lui  $rt, 0x4D49   -> 3C rt 4D 49
  ori  $rt, $rs, 0x4F30 -> 0C rt rs 4F 30
  addiu $rt,$rs,0x4F30 -> 24 rt rs 4F 30
  lui  $rt, 0x4F30 / etc.
Also scans for 'MIO0' as a data word outside the 14 blocks.
"""
import struct
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, SEG0_FILE, SEG0_VA, VA_DELTA


def find_all(d, pat, lo=0, hi=None):
    hi = hi or len(d)
    out = []
    i = lo
    while True:
        i = d.find(pat, i)
        if i < 0 or i >= hi:
            break
        out.append(i)
        i += 1
    return out


def main():
    rom = Rom()
    d = rom.data
    pats = {
        "lui 4D49": b"\x3c",
    }
    # build 4-byte patterns with wildcard on register nibbles
    def wild_scan(hi2, lo2):
        res = []
        for i in range(0, len(d) - 4):
            if d[i:i + 2] == hi2 and d[i + 2:i + 4] == lo2:
                res.append(i)
        return res

    # lui rt, 0x4D49 : top nibble 0011 1100 (opcode 0x3C) -> byte0 == 0x3C
    hits = [i for i in range(0, len(d) - 4)
            if d[i] == 0x3C and d[i + 2] == 0x4D and d[i + 3] == 0x49]
    print("lui rt,0x4D49:", ["%08X" % h for h in hits[:40]], "count", len(hits))
    hits2 = [i for i in range(0, len(d) - 4)
             if (d[i] & 0xFC) == 0x0C and d[i + 2] == 0x4F and d[i + 3] == 0x30]
    print("ori/addiu imm 0x4F30:", ["%08X" % h for h in hits2[:40]],
          "count", len(hits2))
    hits3 = [i for i in range(0, len(d) - 4)
             if d[i] == 0x3C and d[i + 2] == 0x4F and d[i + 3] == 0x30]
    print("lui rt,0x4F30:", ["%08X" % h for h in hits3[:40]], "count", len(hits3))
    hits4 = [i for i in range(0, len(d) - 4)
             if (d[i] & 0xFC) == 0x0C and d[i + 2] == 0x4D and d[i + 3] == 0x49]
    print("ori imm 0x4D49:", ["%08X" % h for h in hits4[:40]], "count", len(hits4))

    # 'MIO0' occurrences
    occ = find_all(d, b"MIO0")
    print("MIO0 occurrences:", len(occ))
    # 'mio0'
    print("mio0 occurrences:", ["%08X" % h for h in find_all(d, b"mio0")][:20])
    # common decompressor library markers
    for m in (b"decompress", b"Decompress", b"DECOMPRESS", b"mio0", b"MIO0",
              b"UNCOMPRESSED", b"0x4D494F30"):
        h = find_all(d, m)
        if h:
            print(m, "->", ["%08X" % x for x in h[:20]])


main()
