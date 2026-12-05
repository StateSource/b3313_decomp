"""Hexdump the start of each MIO0 container payload + the 0x17 seg-09 range
that belongs to the same course bank, to compare their record structure.
"""
import sys, os, re

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom


def hd(r, a, n):
    for i in range(0, n, 16):
        row = r.read(a + i, 16)
        print("  %08X  %-47s %s" % (a + i, row.hex(" "),
              "".join(chr(c) if 32 <= c < 127 else "." for c in row)))


def main():
    r = Rom()
    for p in (0x00CA7BF0, 0x00CBD410, 0x00CD3530, 0x00B10650):
        size, A, B = r.u32(p + 4), r.u32(p + 8), r.u32(p + 12)
        pay = p + B
        print("== container %08X size=%X A=%X B=%X payload@%08X" % (p, size, A, B, pay))
        print("  -- filler/header region at payload-0x20:")
        hd(r, pay - 0x20, 0x20)
        print("  -- payload[0:0x100]:")
        hd(r, pay, 0x100)
        print("  -- payload tail 0x40:")
        hd(r, pay + size - 0x40, 0x40)
        print()


if __name__ == "__main__":
    main()
