"""Disassemble the music entry points from sym.txt to recover the sequence
pointer table address.  sym.txt symbols are RAM VAs; file = VA - 0x80245000."""
import os
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_BIG_ENDIAN
from rom import Rom

ROOT = r"D:\b3313_102_decomp"
rom = Rom(path=os.path.join(ROOT, "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"))
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_BIG_ENDIAN)

TARGETS = ["set_background_music", "fadeout_level_music", "play_cap_music",
           "play_infinite_stairs_music", "set_sound_mode"]
syms = {}
for line in open(os.path.join(ROOT, "ref", "sym.txt"), encoding="utf-8",
                 errors="replace"):
    parts = line.split()
    if len(parts) >= 2 and len(parts[0]) == 8:
        try:
            a = int(parts[0], 16)
        except ValueError:
            continue
        syms.setdefault(parts[1], a)

for name in TARGETS:
    va = syms.get(name)
    if va is None:
        print("%s: not in sym.txt" % name)
        continue
    off = va - 0x80245000
    print("=== %s  VA %08X  file %08X" % (name, va, off))
    code = rom.read(off, 0x120)
    for ins in md.disasm(code, va):
        print("  %08X  %-28s %s %s" % (ins.address, ins.bytes.hex(" "),
                                       ins.mnemonic, ins.op_str))
