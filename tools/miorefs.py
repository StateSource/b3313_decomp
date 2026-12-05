"""Examine the pointer sites that reference the 14 MIO0 blocks, and check
whether any already-exported asset addresses fall inside the MIO0 regions.

If the blocks are stored raw (header + uncompressed payload), the existing
export pipeline should already be reading them directly.
"""
import json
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

    # 1. do any exported dl addresses land inside a MIO0 span?
    with open("build/dlmap.json") as f:
        dm = json.load(f)
    lo, hi = blocks[0], blocks[-1]
    inside = [dl for dl in dm["dls"] if lo <= dl["addr"] < hi]
    print("dl addrs inside MIO0 span:", len(inside), "of", len(dm["dls"]))
    rows = [a for a in dm["areas"] if lo <= a["row"][0] < hi]
    print("areas whose blob row is inside span:", len(rows))

    # 2. dump context around each raw-file-offset pointer site
    for p in blocks[:3]:
        fo = struct.pack(">I", p)
        pos = 0
        sites = []
        while True:
            j = d.find(fo, pos)
            if j < 0:
                break
            sites.append(j)
            pos = j + 4
        print("\n=== block %08X referenced at %d sites" % (p, len(sites)))
        for j in sites[:6]:
            ctx = d[max(0, j - 0x20):j + 0x28]
            base = max(0, j - 0x20)
            print("  site %08X (in %s)"
                  % (j, "code" if j < 0x2ABCA0 else "data"))
            for k in range(0, len(ctx), 8):
                mark = " <<<" if base + k == j else ""
                print("    %08X  %s%s"
                      % (base + k,
                         " ".join("%08X" % struct.unpack(
                             ">I", ctx[k + m * 4:k + m * 4 + 4])[0]
                             for m in range(2)), mark))

    # 3. are the pointer sites contiguous tables?
    print("\n=== pointer site clustering ===")
    for p in blocks:
        fo = struct.pack(">I", p)
        pos = 0
        sites = []
        while True:
            j = d.find(fo, pos)
            if j < 0:
                break
            sites.append(j)
            pos = j + 4
        code = [s for s in sites if s < 0x2ABCA0]
        print("block %08X sites=%d code=%d first=%s"
              % (p, len(sites), len(code),
                 ["%08X" % s for s in code[:6]]))


main()
