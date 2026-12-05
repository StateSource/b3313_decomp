"""Find the sequence pointer table.

In SM64, sequence assets are loaded into segment 0x10, so the game's sequence
pointer table is a run of u32 values of the form 0x10xxxxxx (or 0x0Fxxxxxx in
some hacks).  We scan for the longest runs of monotonically-increasing u32s
whose high byte is a single constant, which is what such a table looks like.
"""
import os, collections
from rom import Rom

ROOT = r"D:\b3313_102_decomp"
rom = Rom(path=os.path.join(ROOT, "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"))
d = rom.data
N = rom.size

best = []
p = 0
while p + 4 <= N:
    hi = d[p]
    if hi not in (0x0F, 0x10, 0x11, 0x0B, 0x0C, 0x0D, 0x0E):
        p += 4
        continue
    n = 0
    prev = -1
    q = p
    while q + 4 <= N:
        v = int.from_bytes(d[q:q + 4], "big")
        if (v >> 24) != hi:
            break
        if v <= prev:
            break
        prev = v
        n += 1
        q += 4
    if n >= 8:
        best.append((p, hi, n, int.from_bytes(d[p:p + 4], "big"),
                     int.from_bytes(d[q - 4:q], "big")))
        p = q
    else:
        p += 4

best.sort(key=lambda t: -t[2])
print("runs of >=8 monotonic same-high-byte u32:", len(best))
for p, hi, n, lo, hv in best[:40]:
    print("  file %08X  hi=%02X  n=%3d  range %08X..%08X" % (p, hi, n, lo, hv))
