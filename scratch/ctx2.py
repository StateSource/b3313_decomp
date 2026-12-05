import sys
sys.path.insert(0, "tools")
import b3313_diff as d
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_BIG_ENDIAN

md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_BIG_ENDIAN)
p = d.Pair(d.MATCH_MAP, d.MATCH_ROM)

# (function, addr, before, after)
targets = [
    ("update_default_camera", 0x802844F0, 10, 8),
    ("update_fixed_camera", 0x8028244C, 12, 6),
    ("rotate_camera_around_walls", 0x8028FC10, 10, 6),
    ("exit_c_up", 0x80285474, 10, 6),
    ("exit_c_up", 0x802857D8, 8, 6),
    ("handle_c_button_movement", 0x8028BE58, 10, 6),
    ("act_decelerating", 0x802670C4, 10, 6),
    ("check_common_hold_idle_cancels", 0x80260B30, 8, 6),
    ("seq_player_unlower_volume", 0x803210B8, 10, 4),
    ("play_mode_normal", 0x8024B5A4, 10, 4),
    ("make_shadow_vertex", 0x802CDFDC, 8, 6),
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

