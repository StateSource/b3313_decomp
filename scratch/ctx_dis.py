import sys
sys.path.insert(0, "tools")
import b3313_diff as d
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_BIG_ENDIAN

md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_BIG_ENDIAN)
p = d.Pair(d.MATCH_MAP, d.MATCH_ROM)

# (function, addr, before, after)
targets = [
    ("update_sliding", 0x80264908, 8, 4),
    ("apply_gravity", 0x802567B4, 10, 4),
    ("apply_gravity", 0x8025699C, 10, 4),
    ("interact_cap", 0x8024FBF8, 8, 6),
    ("act_feet_stuck_in_ground", 0x8025BBC4, 8, 4),
    ("update_default_camera", 0x80283D88, 6, 8),
    ("update_default_camera", 0x80283E54, 6, 6),
    ("update_default_camera", 0x8028404C, 6, 6),
    ("update_default_camera", 0x80284338, 8, 6),
    ("update_default_camera", 0x80284480, 8, 8),
]
for name, addr, before, after in targets:
    seg, va, sz, n, obj, sec = p.find(name)
    off = p.rom_off(va)
    print("=== %s  hit %08X" % (name, addr))
    for a in range(addr - 4 * before, addr + 4 * (after + 1), 4):
        o = off + (a - va)
        sw = int.from_bytes(p.stock[o:o + 4], "big")
        rw = int.from_bytes(p.b3313[o:o + 4], "big")
        mark = "  <<" if sw != rw else ""
        ds = " ".join(x for x in [i.mnemonic + " " + i.op_str
                                  for i in md.disasm(sw.to_bytes(4, "big"), a)]) or "?"
        dr = " ".join(x for x in [i.mnemonic + " " + i.op_str
                                  for i in md.disasm(rw.to_bytes(4, "big"), a)]) or "?"
        print("  %08X  %08X %-34s | %08X %-34s%s" % (a, sw, ds, rw, dr, mark))
    print()
