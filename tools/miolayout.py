"""Characterise the 14 'MIO0' blocks under the hypothesis that the container is

    'MIO0' u32 size  u32 A  u32 B      (B == A + 2)
    [16 .. A)   0xFF filler  (length A-16)   <- erased compressed stream
    [A  .. B)   2 bytes
    [B  .. B+size)  payload (uncompressed, length == size)

and that the level script refers to the whole region by raw file offsets
(start, end) with end - start == B + size.
"""
import math
import struct
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom


def entropy(b):
    if not b:
        return 0.0
    freq = [0] * 256
    for x in b:
        freq[x] += 1
    n = len(b)
    return -sum((c / n) * math.log2(c / n) for c in freq if c)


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

    # find (start,end) pointer pairs
    for p in blocks:
        size, A, B = struct.unpack(">3I", d[p + 4:p + 16])
        st = struct.pack(">I", p)
        en = struct.pack(">I", p + B + size)
        pairs = []
        pos = 0
        while True:
            j = d.find(st, pos)
            if j < 0:
                break
            if d[j + 4:j + 8] == en:
                pairs.append(j)
            pos = j + 1
        pay = d[p + B:p + B + size]
        fil = d[p + 16:p + A]
        print("%08X size=%06X A=%05X B=%05X comp=%05X payEnd=%08X "
              "pairs=%d entPay=%.2f entFill=%.2f uniqPay=%d"
              % (p, size, A, B, A - 16, p + B + size, len(pairs),
                 entropy(pay), entropy(fil), len(set(pay))))
        print("   pair sites: " + " ".join("%08X" % x for x in pairs[:6]))
        print("   pay[0:32]: " + " ".join("%02X" % b for b in pay[:32]))
        # does the payload contain plausible F3D display lists?
        n_end = pay.count(b"\xE7\x00\x00\x00\x00\x00\x00\x00")
        n_vtx = sum(1 for k in range(0, len(pay) - 8, 8)
                    if pay[k] == 0x04 and pay[k + 1] < 0x80)
        n_img = sum(1 for k in range(0, len(pay) - 8, 8) if pay[k] == 0xFD)
        print("   payload: G_ENDDL=%d G_VTX-like=%d G_SETTIMG-like=%d"
              % (n_end, n_vtx, n_img))


main()
