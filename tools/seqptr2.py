"""Find the sequence pointer table: a long run of u32s sharing one high byte
(segment number).  SM64's gSequencePointers is exactly that (124+ entries with
high byte 0x10).  Monotonicity is NOT required."""
import os
from rom import Rom

ROOT = r"D:\b3313_102_decomp"
rom = Rom(path=os.path.join(ROOT, "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"))
d = rom.data
N = rom.size

MINLEN = 60
for hi in (0x0F, 0x10, 0x11, 0x0B, 0x0C, 0x0D, 0x0E, 0x12, 0x13):
    runs = []
    p = 0
    while p + 4 <= N:
        if d[p] != hi:
            p += 4
            continue
        q = p
        n = 0
        while q + 4 <= N and d[q] == hi:
            n += 1
            q += 4
        if n >= MINLEN:
            runs.append((p, n))
        p = q
    if runs:
        print("hi=%02X:" % hi)
        for p, n in runs:
            vals = [int.from_bytes(d[p + 4 * i:p + 4 * i + 4], "big")
                    for i in range(min(n, 6))]
            print("   file %08X  n=%d  lo=%08X hi=%08X  first=%s" % (
                p, n, min(int.from_bytes(d[p + 4 * i:p + 4 * i + 4], "big")
                          for i in range(n)),
                max(int.from_bytes(d[p + 4 * i:p + 4 * i + 4], "big")
                    for i in range(n)),
                [hex(v) for v in vals]))
