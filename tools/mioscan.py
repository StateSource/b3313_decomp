"""Locate the reference tables for the 14 'MIO0' blocks and dump the header
region of each block so the container layout can be pinned down.
"""
import struct
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, VA_DELTA


def main():
    rom = Rom()
    d = rom.data
    blocks = []
    i = 0
    while True:
        i = d.find(b"MIO0", i + 1)
        if i < 0:
            break
        blocks.append(i)
    print("blocks:", len(blocks))

    for p in blocks:
        size, A, B = struct.unpack(">3I", d[p + 4:p + 16])
        # find where the 0xFF filler run ends
        q = p + 16
        while q < len(d) and d[q] == 0xFF:
            q += 1
        gap = q - (p + 16)
        # find pointers to this block (as VA, and as raw file offset)
        va = struct.pack(">I", p + VA_DELTA)
        fo = struct.pack(">I", p)
        refs = []
        pos = 0
        while True:
            j = d.find(va, pos)
            if j < 0:
                break
            refs.append(j)
            pos = j + 4
        pos = 0
        while True:
            j = d.find(fo, pos)
            if j < 0:
                break
            refs.append(j + (1 << 31))
            pos = j + 4
        print("block %08X size=%06X A=%05X B=%05X filler=%d next=%08X refs=%s"
              % (p, size, A, B, gap, q,
                 ["%08X" % r for r in refs[:8]]))
        print("   first bytes after filler: "
              + " ".join("%02X" % b for b in d[q:q + 32]))


main()
