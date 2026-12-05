"""Hex-dump the head, the filler boundary and the tail of each MIO0 block so
the container layout can be read directly instead of inferred."""
import struct
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom


def hx(d, p, n):
    out = []
    for i in range(p, p + n, 16):
        chunk = d[i:i + 16]
        out.append("%08X  %s  %s" % (
            i, " ".join("%02X" % b for b in chunk),
            "".join(chr(b) if 32 <= b < 127 else "." for b in chunk)))
    return "\n".join(out)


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
    sel = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    p = blocks[sel]
    size, A, B = struct.unpack(">3I", d[p + 4:p + 16])
    nxt = blocks[sel + 1] if sel + 1 < len(blocks) else rom.size
    print("block %d @ %08X size=%06X A=%05X B=%05X next=%08X span=%06X"
          % (sel, p, size, A, B, nxt, nxt - p))
    print("\n-- head p+0x00")
    print(hx(d, p, 0x60))
    print("\n-- around p+A-0x40")
    print(hx(d, p + A - 0x40, 0x80))
    print("\n-- around p+B")
    print(hx(d, p + B, 0x60))
    print("\n-- tail of span (last 0x60 before next block)")
    print(hx(d, nxt - 0x60, 0x60))
    # count 0xFF run right after header
    q = p + 16
    while d[q] == 0xFF:
        q += 1
    print("\n0xFF run after header ends at %08X (len %05X, A=%05X)"
          % (q, q - (p + 16), A))
    # how far does the block's non-FF data extend?
    print("\n-- last 0x40 bytes of the declared compressed region p+A..p+A+?")


main()
