#include <ultra64.h>
#include "sm64.h"
#include "behavior_data.h"
#include "model_ids.h"
#include "seq_ids.h"
#include "segment_symbols.h"
#include "level_commands.h"

#include "game/level_update.h"

#include "levels/scripts.h"

#include "make_const_nonconst.h"

#include "b3313_levels.h"

#include "levels/30_B1/header.h"


/*
 * B3313 level script for BOWSER FIRST BATTLE (course id 30).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_30_b1_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D000AC4 },
    {  101, 0x22,  0, 0xFF, 0x0D000BBC },
    {  179, 0x22,  0, 0xFF, 0x0D000BBC },
    {  102, 0x22,  0, 0xFF, 0x0D000BFC },
    {  103, 0x22,  0, 0xFF, 0x0D000000 },
    {  104, 0x22,  0, 0xFF, 0x0D000090 },
    {  105, 0x22,  0, 0xFF, 0x0D000B40 },
    {   84, 0x22,  0, 0xFF, 0x0C000000 },
    {  222, 0x22,  0, 0xFF, 0x0C000410 },
    {   85, 0x22,  0, 0xFF, 0x0C000468 },
    {  140, 0x22,  0, 0xFF, 0x0F000000 },
    {  194, 0x22,  0, 0xFF, 0x0F000028 },
    {  207, 0x22,  0, 0xFF, 0x0F0004CC },
    {  202, 0x22,  0, 0xFF, 0x0F0004E4 },
    {  129, 0x22,  0, 0xFF, 0x0F0005D0 },
    {  130, 0x22,  0, 0xFF, 0x0F000610 },
    {  131, 0x22,  0, 0xFF, 0x0F000A58 },
    {  137, 0x22,  0, 0xFF, 0x0F000694 },
    {  192, 0x22,  0, 0xFF, 0x0F0006E4 },
    {  132, 0x21,  4, 0xFF, 0x08025F08 },
    {  190, 0x22,  0, 0xFF, 0x0F000AB0 },
    {  217, 0x22,  0, 0xFF, 0x0F000A30 },
    {  218, 0x21,  1, 0xFF, 0x08024BB8 },
    {  188, 0x22,  0, 0xFF, 0x0F0007B8 },
    {  195, 0x22,  0, 0xFF, 0x0F0008F4 },
    {  201, 0x21,  1, 0xFF, 0x080048E0 },
    {  180, 0x22,  0, 0xFF, 0x0F000640 },
    {  127, 0x22,  0, 0xFF, 0x0F0001C0 },
    {  128, 0x22,  0, 0xFF, 0x0F0001A8 },
    {  120, 0x22,  0, 0xFF, 0x0F0004FC },
    {  220, 0x22,  0, 0xFF, 0x0F000518 },
    {  223, 0x22,  0, 0xFF, 0x0F0001D8 },
    {  225, 0x22,  0, 0xFF, 0x0F00066C },
    {   38, 0x22,  0, 0xFF, 0x160003A8 },
    {   37, 0x22,  0, 0xFF, 0x160009D0 },
    {   36, 0x22,  0, 0xFF, 0x1600091C },
    {   35, 0x22,  0, 0xFF, 0x16000868 },
    {   34, 0x22,  0, 0xFF, 0x160007B4 },
    {   32, 0x22,  0, 0xFF, 0x1600068C },
    {   31, 0x22,  0, 0xFF, 0x160005F8 },
    {   27, 0x22,  0, 0xFF, 0x16001048 },
    {   25, 0x22,  0, 0xFF, 0x16001018 },
    {   24, 0x22,  0, 0xFF, 0x16001000 },
    {   23, 0x22,  0, 0xFF, 0x16000FE8 },
    {   22, 0x22,  0, 0xFF, 0x16000388 },
    {  250, 0x22,  0, 0xFF, 0x07001E90 },
    {  251, 0x22,  0, 0xFF, 0x07004630 },
    {  123, 0x22,  0, 0xFF, 0x07006230 },
    {  224, 0x22,  0, 0xFF, 0x07006DF0 },
    {  229, 0x22,  0, 0xFF, 0x07007D10 },
    {   71, 0x22,  0, 0xFF, 0x07008D40 },
    {  230, 0x22,  0, 0xFF, 0x07009890 },
    {  178, 0x22,  0, 0xFF, 0x0700B040 },
    {  126, 0x22,  0, 0xFF, 0x0700BE10 },
    {  233, 0x22,  0, 0xFF, 0x09000AA0 },
    {    3, 0x22,  0, 0xFF, 0x09002F10 },
    {    8, 0x22,  0, 0xFF, 0x090080D0 },
    {   96, 0x22,  0, 0xFF, 0x09010C10 },
    {  146, 0x22,  0, 0xFF, 0x090115C0 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area0_objects[] = {
    {   -265,      0,   -805,    0,   45,    0, 0x1F, 0x99, { 14, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -922,  -1043,    881,    0,  180,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1071,  -1043,    881,    0,    0,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -993,    -98,  -4965,    0,    0,    0, 0x1F, 0x26, { 14, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1720,      0,   -801,    0,  315,    0, 0x1F, 0x99, { 14, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    534,  -3592,  -2573,    0,  270,    0, 0x1B, 0x99, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -320,   -745,    213,    0,    0,    0, 0x1F, 0x99, { 14, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3011,  -1243,   1406,    0,    0,    0, 0x1F, 0x99, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1105,  -1043,  -2594,    0,  270,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    303,  -1043,   1867,    0,  270,    0, 0x1F, 0x26, { 120, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    303,  -1043,   2024,    0,   90,    0, 0x1F, 0x26, { 120, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1146,   -653,   1930,    0,   90,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   1755,  -1344,  -1917,    0,  126,    0, 0x1F, 0x08, { 76, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {    707,  -1145,   -848,    0,  270,    0, 0x1F, 0x99, { 14, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2884,   -870,    409,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -3727,   -990,  -1389,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -1617,   -780,    499,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -1978,   -780,   -102,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -1618,   -780,    -95,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -1967,   -780,   -714,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -1606,   -780,   -691,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -1846,   -810,  -3559,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -819,   -810,  -3554,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -203,   -870,   -603,    0,    0,    0, 0x1F, 0x91, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -2825,   -870,   1190,    0,    0,    0, 0x1F, 0x91, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -3225,   -870,   1190,    0,    0,    0, 0x1F, 0x91, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -1953,   -780,  -1302,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -3898,  -1342,  -1256,    0,   30,    0, 0x1F, 0x08, { 8, 8, 1, 52 }, 0x13002EF8 }, /* Toad */
    {   6114,   -653,   1950,    0,  270,    0, 0x1F, 0xB2, { 178, 0, 1, 0 }, 0x13007EC8 }, /* None */
    {    770,  -3574,  -1833,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    770,  -3574,  -3314,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4235,  -3575,  -3310,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4235,  -3574,  -1828,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -316,   -565,    444,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2836,   -874,   -303,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2836,   -874,   -632,    0,    0,    0, 0x1F, 0x7A, { 179, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   -998,    -98,  -4486,    0,    0,    0, 0x1F, 0x00, { 1, 0, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {    534,  -3592,  -2573,    0,  270,    0, 0x1D, 0x99, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   6117,   -660,   1949,    0,    0,    0, 0x1F, 0x00, { 120, 0, 126, 200 }, 0x1F001970 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 6, 4, 10 }, 0x1F00706C }, /* ai object */
    {   5006,  -1043,   1955,    0,  270,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area0_warps[] = {
    {  12,  27,   1, 0x0B, 0 },
    {   0,   6,   1, 0x02, 0 },
    {  10,  30,   0, 0x01, 0 },
    {   1,  30,   0, 0x00, 0 },
    {   2,   6,   1, 0x02, 0 },
    {   3,   6,   0, 0x02, 0 },
    {   4,  30,   0, 0x01, 0 },
    {   5,  29,  12, 0x00, 0 },
    { 240,  30,   0, 0x05, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_1[] = {
    /* 0x04E8BEE0 */ AREA(/*index*/ 0, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE90B60)),
    /* 0x04E8BEE0 */ TERRAIN(/*terrainData*/ 30_b1_area0_collision),
    /* 0x04E8BEE0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04E8BEE0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area1_objects[] = {
    {      0,   1307,      0,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,    300,  -1000,    0,    0,    0, 0x1F, 0x64, { 0, 0, 1, 67 }, 0x13001850 }, /* Bowser */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 2, 3, 4, 34 }, 0x1F00706C }, /* ai object */
    {   1086,    384,  -2621,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2172,    384,  -2171,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2622,    384,  -1085,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2622,    384,   1086,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2949,    384,      0,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2172,    384,   2172,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   1086,    384,   2622,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {      0,    384,   2949,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -1085,    384,   2622,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -2171,    384,   2172,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -2621,    384,   1086,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -2949,    384,      0,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -2621,    384,  -1085,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -2171,    384,  -2171,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -1085,    384,  -2621,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {      0,    384,  -2949,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2949,    589,      0,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {      0,    589,   2949,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -2949,    589,      0,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   4487,  -3210,   -839,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area1_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    { 240,  14,   6, 0x2D, 0 },
    { 241,  16,   8, 0x04, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x04E8BCD8 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE91980)),
    /* 0x04E8BCD8 */ TERRAIN(/*terrainData*/ 30_b1_area1_collision),
    /* 0x04E8BCD8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_7),
    /* 0x04E8BCD8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area2_objects[] = {
    {      0,   1307,      0,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,    300,  -1000,    0,    0,    0, 0x1F, 0x64, { 0, 0, 1, 188 }, 0x13001850 }, /* Bowser */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 3, 4, 8 }, 0x1F00706C }, /* ai object */
    {   1086,    384,  -2621,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2172,    384,  -2171,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2622,    384,  -1085,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2622,    384,   1086,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2949,    384,      0,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2172,    384,   2172,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   1086,    384,   2622,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {      0,    384,   2949,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -1085,    384,   2622,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -2171,    384,   2172,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -2621,    384,   1086,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -2949,    384,      0,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -2621,    384,  -1085,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -2171,    384,  -2171,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {  -1085,    384,  -2621,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {      0,    384,  -2949,    0,    0,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13005C0C }, /* None */
    {   2949,    589,      0,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {      0,    589,   2949,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -2949,    589,      0,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area2_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    { 240,   6,   1, 0x2F, 0 },
    { 241,  34,   2, 0x02, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x04E8BD00 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE91870)),
    /* 0x04E8BD00 */ TERRAIN(/*terrainData*/ 30_b1_area2_collision),
    /* 0x04E8BD00 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_7),
    /* 0x04E8BD00 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area3_objects[] = {
    {   2375,      0,   6384,    0,  181,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   2375,      0,   6384,    0,  181,    0, 0x1F, 0x47, { 0, 10, 0, 0 }, 0x130073E0 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -8077,      0,  -5678,    0,   88,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area3_warps[] = {
    {  10,  30,  11, 0x03, 0 },
    { 243,   9,  10, 0x0A, 0 },
    {   1,  30,   3, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x04E8BD28 */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE91760)),
    /* 0x04E8BD28 */ TERRAIN(/*terrainData*/ 30_b1_area3_collision),
    /* 0x04E8BD28 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04E8BD28 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area4_objects[] = {
    {   4293,      0,  12000,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -7910,      0,  -4816,    0,  270,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4270,      0,  12679,    0,  180,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3646,   -634, -15623,    0,    0,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,    510,      0,    0,    0,    0, 0x00, 0xFE, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -3773,  -2314, -22585,    0,    0,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x1F001414 }, /* None */
    {  -3773,  -2344, -22585,    0,    0,    0, 0x1F, 0x00, { 144, 4, 0, 129 }, 0x1F001400 }, /* None */
    {  -3630,  -1234, -22466,    0,    0,    0, 0x1F, 0x00, { 100, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -4079,      0,   9260,    0,  180,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -3606,   -634, -23301,    0,    0,    0, 0x1F, 0x08, { 0, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area4_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,  16,   5, 0x00, 0 },
    {   1,  30,   8, 0x01, 0 },
    {   2,   6,  14, 0x02, 0 },
    {   3,  30,   4, 0x01, 0 },
    {   4,  30,   4, 0x00, 0 },
    {   5,  30,   4, 0x0A, 0 },
    {   6,  30,   4, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_30_b1_area4_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x04E8BDF0 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE911F0)),
    /* 0x04E8BDF0 */ TERRAIN(/*terrainData*/ 30_b1_area4_collision),
    /* 0x04E8BDF0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04E8BDF0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area5_objects[] = {
    {   1182,    232,  -5682,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3316,    232,   -334,    0,   23,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   3456,    232,   -384,    0,  201,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4919,    232,  -1840,    0,  246,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  14166,    232,   2063,    0,   67,    0, 0x1F, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  14226,    232,   1923,    0,  247,    0, 0x1F, 0x26, { 0, 6, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2806,    600,   9497,    0,  161,    0, 0x1F, 0x26, { 0, 24, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {    608,    232,  -6886,    0,   23,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    748,    232,  -6936,    0,  201,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -6627,   -242,  10675,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  13587,     88,  -8483,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2138,    150,  -2724,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,  30,   5, 0x00, 0 },
    {  24,  30,   9, 0x18, 0 },
    {   1,  18,   2, 0x04, 0 },
    {   2,  18,   2, 0x05, 0 },
    {   3,  14,   4, 0x04, 0 },
    {   4,  14,   4, 0x03, 0 },
    {   5,   6,   4, 0x02, 0 },
    {   6,   6,   4, 0x03, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x04E8BD50 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE91650)),
    /* 0x04E8BD50 */ TERRAIN(/*terrainData*/ 30_b1_area5_collision),
    /* 0x04E8BD50 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_100),
    /* 0x04E8BD50 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area6_objects[] = {
    {   -107,    725,    852,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -100,    510,  -1350,    0,   90,    0, 0x1F, 0xC0, { 75, 0, 1, 0 }, 0x00403800 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 9, 0, 0, 0 }, 0x0040388C }, /* None */
    {    -79,   -131,   -174,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 34 }, 0x1F00706C }, /* ai object */
    {     24, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 0, 152, 240 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area6_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x04E8BD78 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE91540)),
    /* 0x04E8BD78 */ TERRAIN(/*terrainData*/ 30_b1_area6_collision),
    /* 0x04E8BD78 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_22),
    /* 0x04E8BD78 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area7_objects[] = {
    {    238,   1559,   -489,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    670,   1559,   1547,    0,    0,    0, 0x1F, 0x26, { 0, 15, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    818,   1559,   1543,    0,  181,    0, 0x1F, 0x26, { 0, 16, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4841,   1559,    468,    0,    0,    0, 0x1F, 0x26, { 0, 17, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4989,   1559,    464,    0,  181,    0, 0x1F, 0x26, { 0, 18, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2841,   1559,   -629,    0,   90,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    602,   2550,   -883,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    {   0,  30,   7, 0x00, 0 },
    {  15,   6,  13, 0x0F, 0 },
    {  16,   6,  13, 0x10, 0 },
    {  17,  33,   4, 0x11, 0 },
    {  18,  33,   4, 0x12, 0 },
    {   1,  15,   5, 0x04, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x04E8BDA0 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE91430)),
    /* 0x04E8BDA0 */ TERRAIN(/*terrainData*/ 30_b1_area7_collision),
    /* 0x04E8BDA0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_100),
    /* 0x04E8BDA0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area8_objects[] = {
    {  -1116,    803,  -2063,    0,    0,    0, 0x1F, 0x26, { 0, 25, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1267,    626,   -710,    0,  284,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1278,    626,   2246,    0,  284,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1460,    626,   2269,    0,   95,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1478,    626,   -685,    0,   95,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1090,    803,  -2040,    0,    0,    0, 0x1F, 0x26, { 0, 26, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    -13,   2952,   4979,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1495,    907,   1714,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   1108,    907,    257,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  -1032,    907,   2148,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  -1217,    907,    -59,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {      2,    966,   6107,    0,  183,    0, 0x1F, 0x26, { 0, 27, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    -30,   3450,     60,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {  -2328,    348,   2581,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2115,    348,   -539,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area8_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    { 243,  30,  13, 0x09, 0 },
    {  25,  30,   9, 0x19, 0 },
    {  26,  30,   9, 0x1A, 0 },
    {  27,   6,   8, 0x19, 0 },
    {   1,  30,   4, 0x01, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x04E8BF08 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE90A40)),
    /* 0x04E8BF08 */ TERRAIN(/*terrainData*/ 30_b1_area8_collision),
    /* 0x04E8BF08 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04E8BF08 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area9_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -2198,      0,   1516,    0,   90,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x1300772C }, /* None */
    {   -149,    208,   6897,    0,  353,    0, 0x1F, 0x26, { 0, 24, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1463,    364,  -7882,    0,  178,    0, 0x1F, 0x26, { 0, 25, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1684,    364,  -7887,    0,  178,    0, 0x1F, 0x26, { 0, 26, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -147,    364,  -3807,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    292,    364,  -6702,    0,    0,    0, 0x1F, 0x08, { 8, 8, 1, 180 }, 0x13002EF8 }, /* Toad */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   4320,      0,   3711,    0,    0,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4471,      0,   3712,    0,  180,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4386,   -309,  -1277,    0,    0,    0, 0x1F, 0x00, { 30, 3, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {   3019,    210,  -1869,    0,    0,    0, 0x1F, 0x00, { 30, 4, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {   -171,      0,   3621,    0,    0,    0, 0x1F, 0x7C, { 0, 110, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -1767,      0,   2019,    0,   55,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   4394,      0,   -557,    0,  181,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   4394,      0,   -557,    0,  181,    0, 0x1F, 0x00, { 0, 7, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {   2607,    364,  -1835,    0,   89,    0, 0x1F, 0x00, { 0, 8, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   2607,    364,  -1835,    0,   89,    0, 0x1F, 0x00, { 0, 9, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    {  24,  30,   5, 0x18, 0 },
    {  25,  30,   8, 0x19, 0 },
    {  26,  30,   8, 0x1A, 0 },
    { 243,  30,  13, 0x08, 0 },
    {   0,  30,   9, 0x00, 0 },
    {   1,   6,   9, 0x0D, 0 },
    {   2,   6,   9, 0x0E, 0 },
    {   3,  24,  11, 0x0A, 0 },
    {   4,   8,  11, 0x0A, 0 },
    {   5,  30,   9, 0x00, 0 },
    {   6,  30,   9, 0x00, 0 },
    {   7,  30,   9, 0x00, 0 },
    {   8,  30,   9, 0x00, 0 },
    {   9,  30,   9, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x04E8BDC8 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE91310)),
    /* 0x04E8BDC8 */ TERRAIN(/*terrainData*/ 30_b1_area9_collision),
    /* 0x04E8BDC8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_99),
    /* 0x04E8BDC8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area10_objects[] = {
    {  -3582,   1800, -17014,    0,  270,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {  -3585,      0, -17003,    0,    0,    0, 0x1F, 0x00, { 2, 2, 0, 0 }, 0x1F001414 }, /* None */
    {  -3582,      0, -17014,    0,   96,    0, 0x1F, 0x60, { 0, 0, 1, 0 }, 0x1F0014F0 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 130 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area10_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x04E8BE18 */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE910E0)),
    /* 0x04E8BE18 */ TERRAIN(/*terrainData*/ 30_b1_area10_collision),
    /* 0x04E8BE18 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_102),
    /* 0x04E8BE18 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area11_objects[] = {
    {   9349,      0,   -764,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  18052,     44,  -7515,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   7496,     44,   7164,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   7829,     62,   -685,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   5994,     62,   -686,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   3968,     62,   -688,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1932,     62,   -684,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    -90,     62,   -688,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2110,     62,   -686,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4148,     62,   -688,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -6004,     62,   -681,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -8043,     62,   -686,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -10105,     62,   -687,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -12090,     62,   -688,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -14128,     62,   -689,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -16147,     62,   -686,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -17636,     62,   -653,    0,   90,    0, 0x1F, 0x08, { 0, 0, 0, 0 }, 0x1F001678 }, /* None */
    {  13684,      0,   1219,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  10704,      0,   4763,    0,  180,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1193,     62,  -1139,    0,   40,    0, 0x1F, 0x08, { 19, 0, 0, 0 }, 0x1F001678 }, /* None */
    {  -9841,     62,  -1305,    0,   40,    0, 0x1F, 0x08, { 19, 0, 0, 0 }, 0x1F001678 }, /* None */
    {  13050,      0,  -6371,    0,    0,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  14566,      0,   1209,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {  14566,      0,   1209,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 2 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area11_warps[] = {
    {  10,   9,  11, 0x00, 0 },
    {   0,  30,  11, 0x00, 0 },
    {   1,  12,  12, 0x06, 0 },
    {   2,  33,   7, 0x03, 0 },
    {   3,  30,   3, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_30_b1_area11_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x04E8BE40 */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE90FD0)),
    /* 0x04E8BE40 */ TERRAIN(/*terrainData*/ 30_b1_area11_collision),
    /* 0x04E8BE40 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04E8BE40 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area12_objects[] = {
    {      0,      0,      0,    0,  181,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,    300,  -1000,    0,    0,    0, 0x1F, 0x64, { 0, 0, 1, 68 }, 0x13001850 }, /* Bowser */
    {     52,    270,  -3540,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {    -88,    270,   3478,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -3525,    270,   -130,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   3496,    270,   -112,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {      0,  -8427,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 4, 32 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area12_warps[] = {
    {  10,   9,  12, 0x00, 0 },
    { 240,  14,   6, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x04E8BE68 */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE90EC0)),
    /* 0x04E8BE68 */ TERRAIN(/*terrainData*/ 30_b1_area12_collision),
    /* 0x04E8BE68 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_83),
    /* 0x04E8BE68 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area13_objects[] = {
    {   5044,   1773,   8477,    0,   89,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  12080,   2702,   5239,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x1300772C }, /* None */
    {   6510,   1773,   8495,    0,   90,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x1300772C }, /* None */
    { -18967,   2014,    -16,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -16766,    634,   -501,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -16774,   2014,  -2838,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -13214,   2014,  -2836,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -8612,   2345,  -2840,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4401,   3631,  -5656,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1546,   3377,  -2838,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1546,   2345,  -2838,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4766,   2345,     83,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   8091,   2345,     97,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   8234,   2345, -11395,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   6359,   2059,  -3694,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   6332,   1773,   3521,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   5660,   1773,   7116,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -11053,   2003,   1523,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -14995,   1350,   2532,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -20084,   2230,   1969,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -17961,   2014,    411,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -17454,   2014,  -2510,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -14998,    172,  -4831,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -13223,   2003,   1084,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    328,   2345,  -2837,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -5354,   3631,  -4343,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -5349,   3631,  -1298,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -10696,   2149,   3692,    0,  180,    0, 0x00, 0x04, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -3275,   3691,  -5902,    0,  270,    0, 0x00, 0x04, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   7952,   2525, -13706,    0,    0,    0, 0x00, 0x04, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 136, 2, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 137, 1, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 138, 4, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -5289,   3709,  -7986,    0,    0,    0, 0x1F, 0x00, { 50, 3, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -5289,   4069,  -7986,    0,    0,    0, 0x1F, 0x00, { 50, 3, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   4203,   1930,   8440,    0,    0,    0, 0x1F, 0x00, { 10, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    { -13209,   1008,   1086,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -15524,      0,  -7679,    0,    0,    0, 0x1F, 0x26, { 0, 12, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -15373,      0,  -7687,    0,  180,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -8618,   4617,  -2910,    0,  270,    0, 0x1F, 0x26, { 0, 13, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -8617,   4617,  -2763,    0,   90,    0, 0x1F, 0x26, { 0, 14, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   6166,   1773,   8492,    0,  276,    0, 0x1F, 0x00, { 0, 8, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   6962,   1773,   8436,    0,  276,    0, 0x1F, 0x00, { 20, 8, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -198,   4759,  -2852,    0,  276,    0, 0x1F, 0x00, { 0, 9, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {  16264,   3054,   2389,    0,   90,    0, 0x1F, 0x26, { 0, 33, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  15800,   1199,  -4954,    0,  270,    0, 0x1F, 0x26, { 0, 34, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1500,   2345, -12086,    0,  180,    0, 0x1F, 0x26, { 0, 35, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  12103,   2702,   5572,    0,  276,    0, 0x1F, 0x00, { 20, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   6783,   1782,   5584,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
    {   1826,    787,   2126,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
    {   8284,   1782,   2194,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
    {   3667,   2351,     94,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
    {   5635,   1773,   9703,    0,    0,    0, 0x1F, 0x26, { 0, 16, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 139, 17, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 140, 18, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -1464,   2525, -10715,    0,   90,    0, 0x00, 0x04, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  16632,   2525,  -7919,    0,  270,    0, 0x00, 0x04, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    709,   2345, -10997,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  14493,   2345,  -7643,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1354,   2350,   -528,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
    {  11976,   3062,   1221,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13001B54 }, /* Fish groups in castle tanks */
    {  13279,   3272,   1203,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B54 }, /* Fish groups in castle tanks */
    {  14276,   3358,   1228,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B54 }, /* Fish groups in castle tanks */
    {  15992,   3208,   1283,    0,   89,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000494 }, /* Fish group (in Aquarium) */
    {  11570,   2938,   1369,    0,   89,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000494 }, /* Fish group (in Aquarium) */
    {  13647,   3208,   1330,    0,   89,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000494 }, /* Fish group (in Aquarium) */
    {  12758,   2883,   1337,    0,   89,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000494 }, /* Fish group (in Aquarium) */
    {  15150,   3358,   1216,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B54 }, /* Fish groups in castle tanks */
    {  -5292,   3631,  -6932,    0,  181,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -5292,   3631,  -6932,    0,  181,    0, 0x1F, 0x00, { 0, 20, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {   5044,   1773,   8477,    0,  271,    0, 0x1F, 0x00, { 0, 24, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -3894,   3631,  -5623,    0,   89,    0, 0x1F, 0x00, { 0, 25, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {  -8926,   2345,  -2528,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -8896,   2345,  -4572,    0,    0,    0, 0x1F, 0x26, { 0, 30, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -16474,    172,  -4596,    0,    0,    0, 0x1F, 0x16, { 0, 31, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   5044,   2103,   8477,    0,  269,    0, 0x1F, 0x00, { 0, 29, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area13_warps[] = {
    {  10,   9,  13, 0x00, 0 },
    {   0,  10,  13, 0x0A, 0 },
    {   1,   4,  10, 0x0A, 0 },
    {   2,  21,  10, 0x0A, 0 },
    {   3,  18,   8, 0x0A, 0 },
    {   4,  21,   8, 0x0A, 0 },
    {   5,  10,  13, 0x0A, 0 },
    {   6,  30,  13, 0x00, 0 },
    {   7,  30,  13, 0x00, 0 },
    {  11,   6,   2, 0x24, 0 },
    {  12,   6,   2, 0x25, 0 },
    {  13,   6,   2, 0x26, 0 },
    {  14,   6,   2, 0x27, 0 },
    {   8,  30,   9, 0x05, 0 },
    {   9,  30,  13, 0x00, 0 },
    {  33,  26,   0, 0x0F, 0 },
    {  34,   6,   4, 0x0F, 0 },
    {  35,   6,   8, 0x21, 0 },
    {  15,  14,   6, 0x07, 0 },
    { 243,  24,  13, 0x0A, 0 },
    {  16,  29,  10, 0x01, 0 },
    {  17,  20,   7, 0x0A, 0 },
    {  18,   8,  13, 0x0A, 0 },
    {  19,  30,  13, 0x00, 0 },
    {  20,  30,  13, 0x00, 0 },
    {  21,  28,  11, 0x00, 0 },
    {  22,  28,  11, 0x00, 0 },
    {  23,  28,  11, 0x00, 0 },
    {  24,  28,  11, 0x00, 0 },
    {  25,  28,  11, 0x00, 0 },
    {  26,  28,  11, 0x00, 0 },
    {  27,  18,  12, 0x00, 0 },
    {  28,  18,  12, 0x00, 0 },
    {  29,  18,  12, 0x00, 0 },
    {  30,  14,  10, 0x0A, 0 },
    {  31,  16,   5, 0x21, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_30_b1_area13_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x04E8BEB8 */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE90C80)),
    /* 0x04E8BEB8 */ TERRAIN(/*terrainData*/ 30_b1_area13_collision),
    /* 0x04E8BEB8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_84),
    /* 0x04E8BEB8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_30_b1_area14_objects[] = {
    {  11903,   2702,   4378,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  12080,   2702,   5239,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x1300772C }, /* None */
    {   6510,   1773,   8495,    0,   90,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x1300772C }, /* None */
    { -18967,   2014,    -16,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -16766,    634,   -501,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -16774,   2014,  -2838,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -13214,   2014,  -2836,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -8612,   2345,  -2840,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4401,   3631,  -5656,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1546,   3377,  -2838,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1546,   2345,  -2838,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4766,   2345,     83,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   8091,   2345,     97,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   8234,   2345, -11395,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   6359,   2059,  -3694,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   6332,   1773,   3521,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   5660,   1773,   7116,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -11053,   2003,   1523,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -14995,   1350,   2532,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -20084,   2230,   1969,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -17961,   2014,    411,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -17454,   2014,  -2510,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -14998,    172,  -4831,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -13223,   2003,   1084,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    328,   2345,  -2837,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -5354,   3631,  -4343,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -5349,   3631,  -1298,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -10696,   2149,   3692,    0,  180,    0, 0x00, 0x04, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -3275,   3691,  -5902,    0,  270,    0, 0x00, 0x04, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   7952,   2525, -13706,    0,    0,    0, 0x00, 0x04, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -5289,   3709,  -7986,    0,    0,    0, 0x1F, 0x00, { 50, 3, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -5289,   4069,  -7986,    0,    0,    0, 0x1F, 0x00, { 50, 3, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   4203,   1930,   8440,    0,    0,    0, 0x1F, 0x00, { 50, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    { -13209,   1008,   1086,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -15524,      0,  -7679,    0,    0,    0, 0x1F, 0x26, { 0, 12, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -15373,      0,  -7687,    0,  180,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -8618,   4617,  -2910,    0,  270,    0, 0x1F, 0x26, { 0, 13, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -8617,   4617,  -2763,    0,   90,    0, 0x1F, 0x26, { 0, 14, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   6166,   1773,   8492,    0,  276,    0, 0x1F, 0x00, { 0, 8, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   6962,   1773,   8436,    0,  276,    0, 0x1F, 0x00, { 20, 8, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -198,   4759,  -2852,    0,  276,    0, 0x1F, 0x00, { 0, 9, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {  16264,   3054,   2389,    0,   90,    0, 0x1F, 0x26, { 0, 33, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  15800,   1199,  -4954,    0,  270,    0, 0x1F, 0x26, { 0, 34, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1500,   2345, -12086,    0,  180,    0, 0x1F, 0x26, { 0, 35, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  12103,   2702,   5572,    0,  276,    0, 0x1F, 0x00, { 20, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  11057,   2702,   5222,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x1300772C }, /* None */
    {   6499,   2067,    193,    0,    0,    0, 0x1F, 0x92, { 0, 0, 0, 0 }, 0x1300839C }, /* None */
    {  14787,   1206,  -4988,    0,    0,    0, 0x1F, 0x92, { 0, 0, 0, 0 }, 0x1300839C }, /* None */
    {   2375,   2353, -11368,    0,    0,    0, 0x1F, 0x92, { 0, 0, 0, 0 }, 0x1300839C }, /* None */
    {  13921,   2353,  -6831,    0,    0,    0, 0x1F, 0x92, { 0, 0, 0, 0 }, 0x1300839C }, /* None */
    {   6616,   2281,  -1644,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {  -5304,   3642,  -2433,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
    { -14865,    187,  -1868,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
    { -20097,   2028,    343,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
    { -15065,     24,  -5992,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
    {  -3096,   2355,  -2387,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
    {  12896,   2715,   4318,    0,    0,    0, 0x1F, 0x92, { 0, 10, 0, 0 }, 0x1300839C }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_30_b1_area14_warps[] = {
    {  10,   9,  13, 0x00, 0 },
    {   0,  10,  13, 0x0A, 0 },
    {   1,   4,  10, 0x0A, 0 },
    {   2,  21,  10, 0x0A, 0 },
    {   3,  18,   8, 0x0A, 0 },
    {   4,  21,   8, 0x0A, 0 },
    {   5,  10,  13, 0x0A, 0 },
    {   6,  30,  13, 0x00, 0 },
    {   7,  30,  13, 0x00, 0 },
    {  11,  29,   9, 0x01, 0 },
    {  12,  29,   9, 0x02, 0 },
    {  13,   6,   2, 0x26, 0 },
    {  14,   6,   2, 0x27, 0 },
    {   8,  30,   9, 0x05, 0 },
    {   9,  30,  13, 0x00, 0 },
    {  33,  26,   4, 0x0D, 0 },
    {  34,   6,   4, 0x0F, 0 },
    {  35,   6,   8, 0x21, 0 },
    {  15,  14,   6, 0x07, 0 },
    { 243,  17,  11, 0x0A, 0 },
    {  16,  30,  13, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_30_b1_area14_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x04E8BE90 */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xE90DA0)),
    /* 0x04E8BE90 */ TERRAIN(/*terrainData*/ 30_b1_area14_collision),
    /* 0x04E8BE90 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_88),
    /* 0x04E8BE90 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

