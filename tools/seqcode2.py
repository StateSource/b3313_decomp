"""Disassemble the audio sequence setter to recover gSequencePointers."""
import os
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_BIG_ENDIAN
from rom import Rom

ROOT = r"D:\b3313_102_decomp"
rom = Rom(path=os.path.join(ROOT, "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"))
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_BIG_ENDIAN)

for va, n in ((0x803219AC, 0x90), (0x80322230, 0x90), (0x80320678, 0x60),
              (0x80321F9C, 0x60)):
    off = va - 0x80245000
    print("=== %08X (file %08X)" % (va, off))
    for ins in md.disasm(rom.read(off, n), va):
        print("  %08X  %-28s %s %s" % (ins.address, ins.bytes.hex(" "),
                                       ins.mnemonic, ins.op_str))
