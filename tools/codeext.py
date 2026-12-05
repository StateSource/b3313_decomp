"""Estimate the MIPS code extent of the ROM.

Walks linearly from the boot PC and reports where a run of valid R4000
instructions stops making sense, plus a histogram of valid-instruction density
per 0x1000 block over the first few MB.
"""
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_BIG_ENDIAN
from rom import Rom

rom = Rom()
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_BIG_ENDIAN)
md.detail = False

START = 0x1000  # boot PC 0x80246000


def run_len(o, limit=0x400000):
    """Length of the longest run where >=95% of words decode."""
    win = 64
    bad = 0
    i = o
    end = min(o + limit, rom.size)
    while i < end:
        chunk = rom.read(i, 4)
        got = list(md.disasm(chunk, i))
        if not got:
            bad += 1
            if bad >= win:
                return i - (win - 1) * 4
        else:
            bad = 0
        i += 4
    return end


first = run_len(START)
print("linear run from boot: file 0x%08X .. 0x%08X (0x%X bytes)"
      % (START, first, first - START))

# density map over first 4 MB
print("\nper-64K-block valid-word density (first 4MB):")
for base in range(START, START + 0x400000, 0x10000):
    blk = rom.read(base, 0x10000)
    n = 0
    for w in range(0, len(blk), 4):
        if list(md.disasm(blk[w:w + 4], base + w)):
            n += 1
    print("  %08X  %5.1f%%" % (base, 100.0 * n / (len(blk) // 4)))
