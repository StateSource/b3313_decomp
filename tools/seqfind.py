"""Locate SM64-style sequence banks in the ROM.

A SM64 sequence bank starts with a header of the form:

    00 <numSequences> 00 00 | u32 bankTableOff | u32 seqTableOff | ...

The table offsets are relative to the bank start and must be monotonically
increasing and inside the bank.  We scan for candidate headers, validate the
tables, and report.  `ref/silved.config` MusicConfig.SqeuenceNames has 124
entries, so a bank with ~124 sequences is the jackpot.
"""
import os, json
from rom import Rom

ROOT = r"D:\b3313_102_decomp"
rom = Rom(path=os.path.join(ROOT, "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"))
d = rom.data
N = rom.size

cands = []
for p in range(0, N - 0x40, 4):
    if d[p] or d[p + 2] or d[p + 3]:
        continue
    n = d[p + 1]
    if not (1 <= n <= 0xFF):
        continue
    o1 = int.from_bytes(d[p + 4:p + 8], "big")
    o2 = int.from_bytes(d[p + 8:p + 12], "big")
    o3 = int.from_bytes(d[p + 12:p + 16], "big")
    if not (0x10 < o1 < 0x400000 and o1 <= o2 <= o3 < 0x800000):
        continue
    cands.append((p, n, o1, o2, o3))

print("raw header candidates:", len(cands))
good = []
for p, n, o1, o2, o3 in cands:
    # bank table: n entries of u32 offsets (relative to bank start)
    ok = True
    vals = []
    for i in range(n):
        q = p + o1 + i * 4
        if q + 4 > N:
            ok = False
            break
        v = int.from_bytes(d[q:q + 4], "big")
        vals.append(v)
    if ok:
        good.append((p, n, o1, o2, o3, vals[:6]))
for g in good[:40]:
    print("  file %08X  n=%3d  o1=%06X o2=%06X o3=%06X  first=%s" %
          (g[0], g[1], g[2], g[3], g[4], [hex(v) for v in g[5]]))
print("validated:", len(good))
