import sys
sys.path.insert(0, "tools")
import b3313_diff as d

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
    print("== %s  %s 0x%X  %s  (%d runs, %d bytes)"
          % (name, sec, sz, obj, len(runs), sum(x[1] for x in runs)))
    for o, ln in runs:
        print("   +%03X (%08X) len=%d  %s -> %s"
              % (o, va + o, ln, s[o:o + ln].hex(), r[o:o + ln].hex()))
