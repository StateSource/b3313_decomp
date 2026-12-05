"""Disassemble the routine containing the ROM's only `lui rt,0x4D49`.

miosig.py found exactly one MIPS word encoding `lui` with upper imm 0x4D49
('MI') at file offset 0x0099ECF4 (VA 0x803E3CF4).  That is the magic test of
the MIO0 handler.  This tool walks the basic blocks around it and prints a
linear disassembly, plus a caller scan.
"""
import os
import struct
import sys

from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_BIG_ENDIAN

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, VA_DELTA

HIT_FILE = 0x0099ECF4


def main():
    rom = Rom()
    d = rom.data
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_BIG_ENDIAN)
    md.detail = False

    lo = int(sys.argv[1], 0) if len(sys.argv) > 1 else HIT_FILE - 0x300
    hi = int(sys.argv[2], 0) if len(sys.argv) > 2 else HIT_FILE + 0x900
    lo &= ~3
    hi &= ~3

    print("file %08X..%08X  (VA %08X..%08X)"
          % (lo, hi, lo + VA_DELTA, hi + VA_DELTA))
    code = d[lo:hi]
    for ins in md.disasm(code, lo + VA_DELTA):
        mark = ""
        if ins.address - VA_DELTA == HIT_FILE:
            mark = "   <<<<< MIO0 MAGIC TEST"
        print("  %08X %s  %-8s %s%s"
              % (ins.address, ins.bytes.hex(), ins.mnemonic, ins.op_str, mark))

    # Find every word in the ROM that references the magic halves, and every
    # branch/jump target inside the window (crude function-start detection).
    print("\n--- function boundary scan (search back for prologue) ---")
    for p in range(HIT_FILE, max(0, HIT_FILE - 0x4000), -4):
        w = struct.unpack(">I", d[p:p + 4])[0]
        # addiu $sp,$sp,-imm  = 0x27BDxxxx with high bit of imm set
        if (w & 0xFFFFFC00) == 0x27BD0000 and (w & 0x800):
            print("  prologue candidate at file %08X VA %08X  w=%08X"
                  % (p, p + VA_DELTA, w))
            break
    for p in range(HIT_FILE, min(len(d) - 4, HIT_FILE + 0x4000), 4):
        w = struct.unpack(">I", d[p:p + 4])[0]
        if w == 0x03E00008:  # jr $ra
            print("  epilogue (jr $ra) at file %08X VA %08X" % (p, p + VA_DELTA))
            break


main()
