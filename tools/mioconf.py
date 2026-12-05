"""Confirm the MIO0 container layout and locate every level-script reference.

Layout (verified against the (start,end) pointer pairs in the level script):

    +0x00 'MIO0'
    +0x04 u32 size   length of the payload
    +0x0A u32 A      offset just past the 0xFF filler run
    +0x0C u32 B      == A + 2
    +0x10 .. +A   0xFF filler (length A-16)
    +A    .. +B   2 bytes (part of the reserved gap)
    +B    .. +B+size   payload, stored UNCOMPRESSED

The level script refers to the region with a (start,end) u32 pair where
start == file offset of the header and end == start + B + size.
"""
import json
import struct
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, VA_DELTA, SEG0_FILE, LEVEL_SCRIPT_HEAD


def blocks_of(d):
    out = []
    i = 0
    while True:
        i = d.find(b"MIO0", i + 1)
        if i < 0:
            break
        out.append(i)
    return out


def main():
    rom = Rom()
    d = rom.data
    blocks = blocks_of(d)
    with open("build/walk.json") as f:
        walk = json.load(f)

    # Build a map from file offset -> (course, area) using the walker's steps.
    # walk["courses"] holds per-course info; fall back to nearest preceding
    # script anchor if a step index isn't recorded.
    print("blocks:", len(blocks))
    for p in blocks:
        size, A, B = struct.unpack(">3I", d[p + 4:p + 16])
        end = p + B + size
        st = struct.pack(">I", p)
        en = struct.pack(">I", end)
        sites = []
        pos = 0
        while True:
            j = d.find(st, pos)
            if j < 0:
                break
            nxt = d[j + 4:j + 8]
            kind = "pair" if nxt == en else ("end" if nxt[:2] == en[:2] else "?")
            sites.append((j, kind, nxt))
            pos = j + 1
        ok = sum(1 for _, k, _ in sites if k == "pair")
        print("\n%08X size=%06X A=%05X B=%05X end=%08X  pairs=%d/%d"
              % (p, size, A, B, end, ok, len(sites)))
        for j, k, nxt in sites[:10]:
            pre = d[j - 8:j]
            print("   %08X %-4s prev8=%s  next=%s"
                  % (j, k, " ".join("%02X" % b for b in pre),
                     " ".join("%02X" % b for b in nxt)))
        # sanity: payload must not contain another MIO0 header
        pay = d[p + B:end]
        assert len(pay) == size
        print("   payload len=%06X  magic-in-payload=%d"
              % (len(pay), pay.count(b"MIO0")))


main()
