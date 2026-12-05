"""Decode the B3313 level script byte-by-byte so command formats can be pinned down."""
import sys
sys.path.insert(0, __file__.rsplit("\\", 1)[0])
from rom import Rom

rom = Rom()
head = 0x2ABCA0
end = 0x2AC6B0
addr = head
rows = []
while addr < end:
    ln = rom.u8(addr + 1)
    if ln == 0:
        break
    cmd = rom.read(addr, ln)
    rows.append((addr, cmd))
    addr += ln

print("total commands:", len(rows))
hist = {}
for a, c in rows:
    hist[c[0]] = hist.get(c[0], 0) + 1
print("opcode histogram:", {hex(k): v for k, v in sorted(hist.items())})
print()
for a, c in rows[:70]:
    print(f"{a:08x} len={c[1]:02x}  " + c.hex(" "))
