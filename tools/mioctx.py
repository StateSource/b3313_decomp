"""Dump level-script context around each MIO0 (start,end) pair and the payload head."""
import struct
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom


def blocks_of(d):
    out, i = [], 0
    while True:
        i = d.find(b"MIO0", i + 1)
        if i < 0:
            return out
        out.append(i)


def hx(b, n=None):
    return " ".join("%02X" % x for x in (b if n is None else b[:n]))


def main():
    rom = Rom()
    d = rom.data
    blocks = blocks_of(d)
    for bi, p in enumerate(blocks):
        size, A, B = struct.unpack(">3I", d[p + 4:p + 16])
        end = p + B + size
        en = struct.pack(">I", end)
        st = struct.pack(">I", p)
        print("=" * 78)
        print("block %d  %08X size=%06X A=%05X B=%05X end=%08X  (size%%0x400=%d)"
              % (bi, p, size, A, B, end, size % 0x400))
        pos = 0
        while True:
            j = d.find(st, pos)
            if j < 0:
                break
            pos = j + 1
            if d[j + 4:j + 8] != en:
                continue
            print("  script site %08X:" % j)
            print("    before: %s" % hx(d[j - 0x20:j]))
            print("    after : %s" % hx(d[j:j + 0x20]))
        print("  payload head @%08X:" % (p + B))
        for o in range(0, 0x60, 16):
            print("    +%04X  %s" % (o, hx(d[p + B + o:p + B + o + 16])))
        print("  payload tail:")
        print("    -%04X  %s" % (0x20, hx(d[end - 0x20:end])))
        # u32 table sanity at payload start
        vals = struct.unpack(">%dI" % 16, d[p + B:p + B + 64])
        print("  payload u32[0..15]: %s" % " ".join("%08X" % v for v in vals))
        print("  payload u16[0..31]: %s"
              % " ".join("%04X" % v for v in struct.unpack(">32H", d[p + B:p + B + 64])))


main()
