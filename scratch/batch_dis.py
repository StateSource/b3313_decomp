import sys
sys.path.insert(0, "tools")
import b3313_diff as d
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_BIG_ENDIAN

md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_BIG_ENDIAN)


def dis(word, va):
    for ins in md.disasm(word.to_bytes(4, "big"), va):
        return "%-8s %s" % (ins.mnemonic, ins.op_str)
    return ".word 0x%08X" % word


def w(x):
    return int.from_bytes(x, "big")


names = [
    "osViModeTable", "update_camera", "act_feet_stuck_in_ground",
    "update_sliding", "rotate_camera_around_walls",
    "bhv_courtyard_boo_triplet_init", "stationary_ground_step",
    "bhv_star_spawn_loop", "bhv_scuttlebug_loop", "handle_c_button_movement",
    "mr_i_act_3", "act_decelerating", "exit_c_up",
    "cutscene_enter_cannon_raise", "update_default_camera",
    "bhv_snow_leaf_particle_spawn_init", "set_steep_jump_action",
    "update_fixed_camera", "seq_player_unlower_volume",
    "check_common_hold_idle_cancels", "interact_cap", "bhv_klepto_update",
    "play_mode_normal", "apply_gravity", "make_shadow_vertex",
    "tuxies_mother_act_0", "mode_c_up_camera", "bhv_fire_piranha_plant_init",
    "pan_ahead_of_player",
]
p = d.Pair(d.MATCH_MAP, d.MATCH_ROM)
for name in names:
    try:
        seg, va, sz, n, obj, sec = p.find(name)
    except KeyError:
        print("== %s: NOT IN MAP" % name)
        continue
    off = p.rom_off(va)
    s = p.stock[off:off + sz]
    r = p.b3313[off:off + sz]
    runs = []
    i = 0
    while i < sz:
        if s[i] != r[i]:
            j = i
            while j < sz and s[j] != r[j]:
                j += 1
            runs.append((i, j - i))
            i = j
        else:
            i += 1
    print("== %s  %s 0x%X  %s" % (name, sec, sz, obj))
    for o, ln in runs:
        base = (va + o) & ~3
        print("   +%03X (%08X) len=%d" % (o, va + o, ln))
        for k in range(base - (va + o), base - (va + o) + ((ln + 3 + (o & 3)) & ~3), 4):
            a = (va + o) + k
            if a + 4 > va + sz:
                break
            sw = w(s[a - va:a - va + 4])
            rw = w(r[a - va:a - va + 4])
            tag = ""
            if (sw >> 26) == 3:  # jal
                t = 0x80000000 | ((sw & 0x3FFFFFF) << 2)
                tag = "   -> %s" % (p.name_at(t) or "0x%08X" % t)
            print("     %08X  %08X  %-30s | %08X  %s%s"
                  % (a, sw, dis(sw, a), rw, dis(rw, a), tag))
