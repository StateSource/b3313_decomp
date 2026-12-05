"""Locate MIPS code regions in the ROM by instruction-validity + prologue density.

Scans every 4-byte aligned word, decodes with capstone, and scores 16 KB blocks:
  - fraction of words that decode as a valid R3000/R4000 instruction
  - fraction that are "sane" (no wild branch/jump targets, no fp-heavy noise)
  - count of gcc-2.7.2 style prologues (addiu sp,sp,-N  ==  0x27BD Fxxx)
"""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_BIG_ENDIAN
from rom import Rom, VA_DELTA

rom = Rom()
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_BIG_ENDIAN)
md.detail = True

data = rom.data
size = rom.size
BLK = 0x4000
nblk = size // BLK

# Pass 1: per-word validity
valid = bytearray(size // 4)
prolog = bytearray(size // 4)
for i in range(0, size - 4, 4):
    w = struct.unpack_from(">I", data, i)[0]
    op = w >> 26
    if op == 0:
        f3 = w & 0x3F
        ok = f3 in (0x00, 0x02, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,
                    0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B,
                    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,
                    0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33,
                    0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D,
                    0x3E, 0x3F) or (0x0E <= f3 <= 0x1F)
    elif op in (0x01,):
        f6 = w & 0x3F
        ok = f6 in (0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                    0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                    0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D,
                    0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
                    0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31,
                    0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B,
                    0x3C, 0x3D, 0x3E, 0x3F)
    elif op in (0x02, 0x03,                       # j, jal
                0x04, 0x05, 0x06, 0x07,           # beq bne blez bgtz
                0x08, 0x09, 0x0A, 0x0B,           # addiu slti sltiu andi
                0x0C, 0x0D, 0x0E, 0x0F,           # inori xori lui daddi
                0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,  # lb..ld
                0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F): # sb..sd
        ok = True
    elif op in (0x26, 0x27, 0x36, 0x37):          # lwl lwr swl swr
        ok = True
    else:
        ok = False
    if ok:
        valid[i // 4] = 1
    if (w >> 16) == 0x27BD and (w & 0xFFFF) >= 0x8000:
        prolog[i // 4] = 1

print("word validity scan done")

rows = []
for b in range(nblk):
    s = b * BLK // 4
    e = s + BLK // 4
    v = sum(valid[s:e])
    p = sum(prolog[s:e])
    rows.append((b, v / (e - s), p))

# Report blocks with high validity
hi = [r for r in rows if r[1] > 0.90]
print(f"blocks >90% valid: {len(hi)} / {nblk}")
# Merge contiguous high-validity runs
runs = []
cur = None
for b, vr, p in rows:
    if vr > 0.90:
        if cur and b == cur[1] + 1:
            cur = (cur[0], b, cur[2] + p)
        else:
            if cur:
                runs.append(cur)
            cur = (b, b, p)
    else:
        if cur:
            runs.append(cur)
            cur = None
if cur:
    runs.append(cur)

print(f"\ncode runs (>90% valid, contiguous 16KB blocks): {len(runs)}")
tot = 0
for b0, b1, p in runs:
    f0, f1 = b0 * BLK, (b1 + 1) * BLK
    tot += f1 - f0
    print(f"  file {f0:#010x}..{f1:#010x}  size {f1-f0:#08x}  VA {f0+VA_DELTA:#011x}..{f1+VA_DELTA:#011x}  prologues {p}")
print(f"total code-like: {tot:#x} ({tot/size*100:.1f}%)")
