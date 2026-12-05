"""Find the ROM code that tests for the 'MIO0' magic.

Scans the code region with capstone for instructions carrying the immediates
0x4D49 / 0x4F30 (the two halves of 'MIO0' in a lui/ori pair) and prints the
basic block context around each hit.
"""
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, SEG0_FILE, SEG0_VA

import capstone


def main():
    rom = Rom()
    lo = SEG0_FILE
    hi = 0x2ABCA0
    code = rom.read(lo, hi - lo)
    md = capstone.Cs(capstone.CS_ARCH_MIPS,
                     capstone.CS_MODE_MIPS3 | capstone.CS_MODE_BIG_ENDIAN)
    md.detail = True
    hits = []
    for ins in md.disasm(code, SEG0_VA):
        for op in ins.operands:
            val = op.imm
            if val in (0x4D49, 0x4F30, 0x4D494F30):
                hits.append((ins.address, ins.mnemonic, ins.op_str, val))
                break
    print("imm hits:", len(hits))
    for h in hits[:60]:
        print("  %08X  %-6s %-28s  imm=%04X" % h)

    # disassemble a window around each hit
    for va, _, _, _ in hits[:12]:
        f = va - SEG0_VA + SEG0_FILE
        print("\n=== window at %08X ===" % va)
        buf = rom.read(max(f - 0x60, SEG0_FILE), 0x120)
        base = max(f - 0x60, SEG0_FILE) - SEG0_FILE + SEG0_VA
        for ins in md.disasm(buf, base):
            mark = " <<<" if ins.address == va else ""
            print("  %08X: %-8s %-30s%s" % (ins.address, ins.mnemonic,
                                            ins.op_str, mark))


main()
