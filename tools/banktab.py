"""Dump the SM64-style ROM bank table.

SM64 stores a bank table in the ROM header area: a run of 8-byte entries
    u32 segment   (0x80000000 | segment#)   -- terminator entry is 0x80000000
    u32 romOff    (file offset of the bank's data)
The table normally starts at file 0xB0.  B3313 keeps the same shape but the
offsets are all different, so we locate the table by scanning for the pattern.
"""
import os, struct
from rom import Rom

ROOT = r"D:\b3313_102_decomp"
rom = Rom(path=os.path.join(ROOT, "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"))
d = rom.data
N = rom.size


def looks_like_table(p):
    """Return entry count if p starts a plausible bank table."""
    n = 0
    q = p
    prev_seg = -1
    while q + 8 <= N and n < 400:
        seg = int.from_bytes(d[q:q + 4], "big")
        off = int.from_bytes(d[q + 4:q + 8], "big")
        if seg == 0x80000000:
            return n
        if (seg & 0x80000000) != 0x80000000:
            return -1
        s = seg & 0xFF
        if s < 1 or s > 0x20:
            return -1
        if s <= prev_seg:
            return -1
        prev_seg = s
        if off >= N:
            return -1
        n += 1
        q += 8
    return -1


found = []
for p in range(0, 0x4000, 4):
    n = looks_like_table(p)
    if n >= 20:
        found.append((p, n))
print("candidate tables:", [(hex(p), n) for p, n in found])

for p, n in found[:4]:
    print("\n=== table @ file %08X, %d entries ===" % (p, n))
    q = p
    rows = []
    while True:
        seg = int.from_bytes(d[q:q + 4], "big")
        off = int.from_bytes(d[q + 4:q + 8], "big")
        if seg == 0x80000000:
            break
        rows.append((seg & 0xFF, off))
        q += 8
    rows_sorted = sorted(rows)
    for i, (s, off) in enumerate(rows_sorted):
        nxt = rows_sorted[i + 1][1] if i + 1 < len(rows_sorted) else N
        print("  seg %02X  file %08X .. %08X  size %08X" % (s, off, nxt, nxt - off))
