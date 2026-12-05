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

#include "levels/16_OW/header.h"


/*
 * B3313 level script for CASTLE GROUNDS (course id 16).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_16_ow_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D000448 },
    {  101, 0x22,  0, 0xFF, 0x0D0005B0 },
    {  102, 0x22,  0, 0xFF, 0x0D000000 },
    {  221, 0x22,  0, 0xFF, 0x0D0003E4 },
    {   84, 0x22,  0, 0xFF, 0x0C000000 },
    {  222, 0x22,  0, 0xFF, 0x0C000410 },
    {   85, 0x22,  0, 0xFF, 0x0C000468 },
    {   29, 0x22,  0, 0xFF, 0x0056B060 },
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
    {   53, 0x22,  0, 0xFF, 0x09001320 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area0_objects[] = {
    {  -2244,    514,  -2226,    0,   40,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -3333,    154,  -3520,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {  -3333,    154,  -3520,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -3228,    154,  -2960,    0,   30,    0, 0x1F, 0x7C, { 0, 119, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 0, 0, 2 }, 0x1F00706C }, /* ai object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 33, 0, 7, 160 }, 0x1F001970 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 33, 0, 115, 224 }, 0x1F001970 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area0_warps[] = {
    {  10,   9,  14, 0x00, 0 },
    {   0,  28,   2, 0x00, 0 },
    {   1,  21,   4, 0x0A, 0 },
    {   2,  28,   2, 0x00, 0 },
    {   3,  28,   2, 0x00, 0 },
    {   4,  28,   2, 0x00, 0 },
    {   5,  28,   2, 0x00, 0 },
    {   6,  28,   2, 0x00, 0 },
    {   7,  16,   1, 0x0A, 0 },
    { 242,   6,   1, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_1[] = {
    /* 0x03BFDB80 */ AREA(/*index*/ 0, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC02E00)),
    /* 0x03BFDB80 */ TERRAIN(/*terrainData*/ 16_ow_area0_collision),
    /* 0x03BFDB80 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03BFDB80 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area1_objects[] = {
    {  -2831,    -75,   5909,    0,  180,    0, 0x1F, 0x16, { 0, 10, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -1492,    417,  -5711,    0,  177,    0, 0x1F, 0xDE, { 0, 0, 0, 0 }, 0x1F000600 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -1530,    449,  -5420,    0,    0,    0, 0x1F, 0x00, { 25, 49, 1, 2 }, 0x13007DD0 }, /* None */
    {  -1564,    467,  -1968,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1413,    467,  -1970,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3558,    672,  -6790,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13007504 }, /* None */
    {  -2847,    467,  -7140,    0,  359,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13007504 }, /* None */
    {   -292,    467,  -7147,    0,  359,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13007504 }, /* None */
    {  -1635,    979,  -7137,    0,  359,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13007504 }, /* None */
    {  -1343,    979,  -7130,    0,  180,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13007504 }, /* None */
    {   -786,    467,  -6842,    0,   47,    0, 0x1F, 0x99, { 0, 0, 0, 0 }, 0x13007504 }, /* None */
    {  -2305,    467,  -6937,    0,  317,    0, 0x1F, 0x99, { 0, 0, 0, 0 }, 0x13007504 }, /* None */
    {    128,   1081,  -7620,    0,  319,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13007504 }, /* None */
    {  -3264,    926,  -7681,    0,   47,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  -3715,    672,  -6871,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {   -285,    436,  -7259,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  -2730,    436,  -7268,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {   -797,    436,  -6999,    0,  137,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  -2156,    436,  -6985,    0,  137,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {    276,   1025,  -7645,    0,  137,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  -1461,    979,  -7272,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  -1491,    618,     45,    0,    0,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x13007AD8 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 33, 0, 7, 160 }, 0x1F001970 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area1_warps[] = {
    {  10,  16,   1, 0x0A, 0 },
    {   0,  20,   8, 0x00, 0 },
    {   1,  16,   1, 0x0A, 0 },
    {   2,  24,   0, 0x0A, 0 },
    {   3,  20,   8, 0x00, 0 },
    {   4,  20,   8, 0x00, 0 },
    { 243,  17,  11, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x03BFDBD0 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC02BD0)),
    /* 0x03BFDBD0 */ TERRAIN(/*terrainData*/ 16_ow_area1_collision),
    /* 0x03BFDBD0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_26),
    /* 0x03BFDBD0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area2_objects[] = {
    {      0,      0,    256,    0,  182,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    -76,      0,   1224,    0,    0,    0, 0x1F, 0x26, { 0, 24, 0, 5 }, 0x13000AFC }, /* Door (warping) */
    {     76,      0,   1224,    0,  181,    0, 0x1F, 0x26, { 0, 23, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     -2,      0,  -2989,    0,    0,    0, 0x1F, 0x26, { 0, 27, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1701,    208,     10,    0,   90,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -940,      0,   -706,    0,    0,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -336,      0,   -505,    0,  312,    0, 0x1F, 0x26, { 0, 25, 0, 0 }, 0x13000B0C }, /* Door */
    {    336,      0,   -505,    0,   46,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    934,      0,   -706,    0,    0,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1700,    208,     12,    0,  270,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 9, 16, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 11, 8, 1, 0 }, 0x1F00F800 }, /* painting object */
    {    -79,    426,   -707,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {     75,    426,   -707,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4341,      0,   -690,    0,    0,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3749,      0,   -495,    0,  317,    0, 0x1F, 0x26, { 0, 25, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3075,      0,   -510,    0,   43,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2468,      0,   -704,    0,    0,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3478,    426,   -678,    0,    0,    0, 0x1F, 0x26, { 0, 20, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3332,    426,   -677,    0,  179,    0, 0x1F, 0x26, { 0, 21, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -5094,    208,     10,    0,   92,    0, 0x1F, 0x23, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3332,      0,  -4054,    0,  180,    0, 0x1F, 0x25, { 0, 31, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3482,      0,  -4055,    0,    0,    0, 0x1F, 0x25, { 0, 30, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3332,      0,   1224,    0,  181,    0, 0x1F, 0x26, { 0, 23, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3479,      0,   1224,    0,    0,    0, 0x1F, 0x26, { 0, 5, 0, 24 }, 0x13000AFC }, /* Door (warping) */
    {    -33,    166,  -3629,    0,    0,    0, 0x1F, 0x00, { 40, 2, 0, 11 }, 0x13000780 }, /* Warp Hole */
    {      0,    634,  -3617,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002A5C }, /* Castle Floor Trap */
    {  -1982,    335,      7,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {   -141,    426,  -1038,    0,    1,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {    -98,    634,  -1984,    0,    1,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {    -68,    634,  -2865,    0,    1,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {  -3422,    553,   -694,    0,    1,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {    -80,    426,   -697,    0,    1,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 8, 9, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 10, 17, 1, 0 }, 0x1F00F800 }, /* painting object */
    {    660,    160,    800,    0,    0,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {    -83,    634,  -5629,    0,    0,    0, 0x1F, 0x26, { 0, 13, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     69,    634,  -5629,    0,  181,    0, 0x1F, 0x26, { 0, 14, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      2,    634,  -4309,    0,    1,    0, 0x1D, 0xDE, { 0, 0, 0, 0 }, 0x1F000600 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area2_warps[] = {
    {   8,  15,   1, 0x0A, 0 },
    {  17,  22,   6, 0x0A, 0 },
    {  16,  12,   1, 0x0A, 0 },
    {   9,  23,   6, 0x0A, 0 },
    {  25,  16,   2, 0x19, 0 },
    {  20,  14,   3, 0x07, 0 },
    {  21,  14,   3, 0x08, 0 },
    {  27,   9,  14, 0x14, 0 },
    {  23,   5,   2, 0x08, 0 },
    {  24,   5,   2, 0x07, 0 },
    {  30,  24,   3, 0x01, 0 },
    {  31,  24,   3, 0x00, 0 },
    {  10,  16,   1, 0x0A, 0 },
    {   0,  16,   1, 0x00, 0 },
    {   1,  16,   2, 0x0A, 0 },
    {   2,  30,   1, 0x0A, 0 },
    {   3,  16,   2, 0x00, 0 },
    {   4,  24,   3, 0x01, 0 },
    {   5,  12,   0, 0x07, 0 },
    { 242,  16,   3, 0x0A, 0 },
    {   6,  16,   2, 0x00, 0 },
    {   7,  16,   2, 0x00, 0 },
    {  11,  16,   4, 0x0A, 0 },
    {  12,  16,   2, 0x00, 0 },
    {  13,  12,  12, 0x00, 0 },
    {  14,  12,  12, 0x01, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x03BFDA88 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC03490)),
    /* 0x03BFDA88 */ TERRAIN(/*terrainData*/ 16_ow_area2_collision),
    /* 0x03BFDA88 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_4),
    /* 0x03BFDA88 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area3_objects[] = {
    {      0,      0,    256,    0,  182,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {    -76,      0,   1224,    0,    0,    0, 0x1F, 0x26, { 0, 24, 0, 3 }, 0x13000AFC }, /* Door (warping) */
    {     76,      0,   1224,    0,  181,    0, 0x1F, 0x26, { 0, 23, 0, 2 }, 0x13000AFC }, /* Door (warping) */
    {    -79,    426,   -707,    0,    0,    0, 0x1F, 0x26, { 0, 20, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     75,    426,   -707,    0,  180,    0, 0x1F, 0x26, { 0, 21, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     -3,      0,  -2992,    0,    0,    0, 0x1F, 0x26, { 0, 27, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1700,    208,     12,    0,   90,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -940,      0,   -706,    0,    0,    0, 0x1F, 0x23, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -336,      0,   -505,    0,  312,    0, 0x1F, 0x26, { 0, 25, 0, 0 }, 0x13000B0C }, /* Door */
    {    336,      0,   -505,    0,   46,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    934,      0,   -706,    0,    0,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1700,    208,     12,    0,  270,    0, 0x1F, 0x1D, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 1, 16, 1, 1 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 3, 8, 1, 0 }, 0x1F00F800 }, /* painting object */
    {    -34,    426,   -706,    0,    1,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 0, 9, 1, 4 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 2, 17, 1, 0 }, 0x1F00F800 }, /* painting object */
    {    660,    160,    800,    0,    0,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area3_warps[] = {
    {   8,   5,   7, 0x0A, 0 },
    {  17,  22,   1, 0x0A, 0 },
    {  16,   4,   1, 0x0A, 0 },
    {   9,  23,   7, 0x0A, 0 },
    {  25,  16,   2, 0x19, 0 },
    {  20,  16,   7, 0x02, 0 },
    {  21,  16,   7, 0x01, 0 },
    {  27,  14,   3, 0x0C, 0 },
    {  23,  13,   1, 0x08, 0 },
    {  24,  13,   1, 0x07, 0 },
    {  30,  16,   1, 0x18, 0 },
    {  31,  16,   1, 0x17, 0 },
    {  10,  16,   3, 0x0A, 0 },
    {   0,  16,   1, 0x00, 0 },
    {   1,  28,   0, 0x0A, 0 },
    { 242,  16,   2, 0x0A, 0 },
    {   2,   5,   2, 0x08, 0 },
    {   3,  12,   0, 0x07, 0 },
    {   4,  25,  11, 0x0A, 0 },
    {   5,  25,  15, 0x00, 0 },
    {   6,  25,  15, 0x00, 0 },
    {   7,  25,  15, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x03BFDAB4 */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC03370)),
    /* 0x03BFDAB4 */ TERRAIN(/*terrainData*/ 16_ow_area3_collision),
    /* 0x03BFDAB4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_4),
    /* 0x03BFDAB4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area4_objects[] = {
    {      0,      0,    256,    0,  182,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    -68,    426,   -696,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {     -3,      0,  -2992,    0,    0,    0, 0x1F, 0x26, { 0, 27, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1700,    208,     12,    0,   90,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -940,      0,   -706,    0,    0,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -336,      0,   -505,    0,  312,    0, 0x1F, 0x26, { 0, 25, 0, 0 }, 0x13000B0C }, /* Door */
    {    336,      0,   -505,    0,   46,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    934,      0,   -706,    0,    0,    0, 0x1F, 0x23, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1700,    208,     12,    0,  270,    0, 0x1F, 0x1D, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 4, 9, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 5, 16, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 7, 8, 1, 0 }, 0x1F00F800 }, /* painting object */
    {     22,    216,  -3871,    0,    0,    0, 0x1F, 0x00, { 40, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    -79,    426,   -707,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {     75,    426,   -707,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    250,    216,  -3641,    0,    0,    0, 0x1F, 0x00, { 40, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    -38,    216,  -3578,    0,    0,    0, 0x1F, 0x00, { 40, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {     84,    216,  -3431,    0,    0,    0, 0x1F, 0x00, { 40, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    -35,    622,  -2493,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {    -56,    622,  -3346,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {     76,      0,   1224,    0,  181,    0, 0x1F, 0x26, { 0, 23, 0, 33 }, 0x13000AFC }, /* Door (warping) */
    {    -76,      0,   1224,    0,    0,    0, 0x1F, 0x26, { 0, 24, 0, 1 }, 0x13000AFC }, /* Door (warping) */
    {      0,    634,  -3617,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002A5C }, /* Castle Floor Trap */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 6, 17, 1, 0 }, 0x1F00F800 }, /* painting object */
    {    660,    160,    800,    0,    0,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area4_warps[] = {
    {   8,  31,  12, 0x0A, 0 },
    {  17,  22,   5, 0x0A, 0 },
    {  16,  28,   1, 0x0A, 0 },
    {   9,  23,   5, 0x0A, 0 },
    {  25,  16,   2, 0x19, 0 },
    {  20,  14,   6, 0x02, 0 },
    {  21,  14,   6, 0x01, 0 },
    {  27,  26,   1, 0x01, 0 },
    {  23,  13,   1, 0x08, 0 },
    {  24,  13,   1, 0x07, 0 },
    {  30,  16,   1, 0x18, 0 },
    {  31,  16,   1, 0x17, 0 },
    {  10,  16,   1, 0x0A, 0 },
    {  33,   5,   2, 0x08, 0 },
    {   1,   5,   2, 0x07, 0 },
    {   2,  16,   3, 0x0A, 0 },
    { 242,  26,   3, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x03BFDA34 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC036D0)),
    /* 0x03BFDA34 */ TERRAIN(/*terrainData*/ 16_ow_area4_collision),
    /* 0x03BFDA34 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_4),
    /* 0x03BFDA34 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area5_objects[] = {
    { -10510,  -1160,  18842,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    { -11945,  -1616,   4696,    0,  271,    0, 0x1F, 0x26, { 0, 20, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -11946,  -1616,   4847,    0,   89,    0, 0x1F, 0x26, { 0, 21, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1710,    334,  -5974,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    -15,    665,   -280,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4404,      0,  -3184,    0,   92,    0, 0x1F, 0x00, { 10, 9, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    135,    665,   -273,    0,  177,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1585,   -284, -19088,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1570,   -284, -19687,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1544,   -284, -20305,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1214,   -284, -20874,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1209,   -284, -20268,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1195,   -284, -19666,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -374,    -66, -18938,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {    402,    -66, -18946,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   -520,    -66, -20446,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {    644,    -66, -20501,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   1721,    334,  -3212,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1716,    334,  -5925,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1727,    334,  -3166,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -10704,  -1820,   3663,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -10683,  -1616,   5845,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -10531,  -1616,   5847,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -10552,   -965,  10557,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -494,   -256, -20325,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    618,   -256, -19310,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 12, 1, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -5522,      0, -16171,    0,   92,    0, 0x1F, 0x00, { 10, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1530,   -736,   2686,    0,    0,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1682,   -736,   2687,    0,  180,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -11330,  -1009,  16951,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -9265,  -1009,  20081,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -10461,  -1566,  19836,    0,  179,    0, 0x1F, 0x00, { 30, 0, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  11899,   -670,  -5936,    0,   90,    0, 0x1F, 0x26, { 0, 17, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -11094,  -1676,  -1098,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 8 }, 0x1F00706C }, /* ai object */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   3652,      0,  -3191,    0,  271,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   3652,      0,  -3191,    0,  271,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13002F80 }, /* Warp Painting Exit (Failure) */
    {  -8776,  -1012,  -3838,    0,    0,    0, 0x1F, 0x00, { 0, 26, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -8776,  -1012,  -3838,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {  -2723,      0,  -5951,    0,   89,    0, 0x1F, 0x00, { 0, 33, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -2723,      0,  -5951,    0,   89,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area5_warps[] = {
    {   8,  15,   1, 0x0A, 0 },
    {  17,  15,   5, 0x07, 0 },
    {  16,   4,   1, 0x0A, 0 },
    {   9,   4,   5, 0x0A, 0 },
    {  25,  16,   1, 0x19, 0 },
    {  20,  14,   3, 0x18, 0 },
    {  21,  14,   3, 0x19, 0 },
    {  27,   9,   1, 0x14, 0 },
    {  23,  13,   1, 0x08, 0 },
    {  24,  13,   1, 0x07, 0 },
    {  30,  24,   3, 0x01, 0 },
    {  31,  24,   3, 0x00, 0 },
    {  10,  16,   1, 0x0A, 0 },
    {   0,  13,   1, 0x2F, 0 },
    {   1,  11,   7, 0x0A, 0 },
    {   2,   5,   5, 0x0A, 0 },
    {   3,  33,   7, 0x05, 0 },
    {   4,  33,   7, 0x04, 0 },
    {   5,  28,  11, 0x00, 0 },
    {   6,  28,  11, 0x00, 0 },
    {   7,  29,  12, 0x00, 0 },
    {  11,  29,  12, 0x00, 0 },
    {  12,  29,  12, 0x00, 0 },
    {  13,  29,  12, 0x00, 0 },
    {  14,  29,  12, 0x00, 0 },
    {  15,  29,  12, 0x00, 0 },
    {  18,  29,  12, 0x00, 0 },
    {  19,  29,  12, 0x00, 0 },
    {  22,  29,  12, 0x00, 0 },
    {  26,  14,  10, 0x05, 0 },
    {  33,  30,  13, 0x1F, 0 },
    { 240,  16,   5, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_16_ow_area5_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x03BFDC20 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC02990)),
    /* 0x03BFDC20 */ TERRAIN(/*terrainData*/ 16_ow_area5_collision),
    /* 0x03BFDC20 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_4),
    /* 0x03BFDC20 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area6_objects[] = {
    {  -2835,    316, -14757,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 13, 2, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -2801,      0, -10156,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13003CA4 }, /* PlaySound loop (sand) */
    {  -2833,     -7,   -129,    0,    0,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2685,     -7,   -121,    0,  180,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   3120,      0,  -9428,    0,    0,    0, 0x1F, 0x55, { 0, 75, 0, 0 }, 0x130056BC }, /* None */
    {   6723,      0,  -9470,    0,    0,    0, 0x1F, 0x55, { 0, 75, 0, 0 }, 0x130056BC }, /* None */
    {   5908,      7, -10683,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {   6816,      0, -11032,    0,    0,    0, 0x1F, 0xDD, { 0, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   7840,      0, -11062,    0,    0,    0, 0x1F, 0xDD, { 0, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   6357,      0,  -8875,    0,  267,    0, 0x1F, 0xDD, { 0, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   6368,      0,  -7740,    0,  267,    0, 0x1F, 0xDD, { 0, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   4636,      0,  -7903,    0,   84,    0, 0x1F, 0xDD, { 0, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   4657,      0,  -9090,    0,   84,    0, 0x1F, 0xDD, { 0, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   4080,      0, -11012,    0,  355,    0, 0x1F, 0xDD, { 0, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   4643,      0,  -6891,    0,  355,    0, 0x1F, 0xC3, { 0, 0, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   6370,      0,  -6706,    0,  355,    0, 0x1F, 0xC3, { 0, 0, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   7933,      0,  -9470,    0,  355,    0, 0x1F, 0xC3, { 0, 0, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   2862,      0, -10997,    0,  355,    0, 0x1F, 0xC3, { 0, 0, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   4231,      0,  -9441,    0,  355,    0, 0x1F, 0xC3, { 0, 0, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   5466,      0, -12157,    0,  360,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   5613,      0, -12163,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   5460,      0,  -2902,    0,    0,    0, 0x1F, 0x26, { 0, 6, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   5610,      0,  -2901,    0,  180,    0, 0x1F, 0x26, { 0, 7, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   3807,      0, -12586,    0,    0,    0, 0x1F, 0x00, { 10, 9, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   5504,    917, -18602,    0,    0,    0, 0x1F, 0x00, { 30, 8, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {  -3186,    340, -15730,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x1F00706C }, /* ai object */
    {   5532,      0,  -3223,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    {   0,  16,   6, 0x00, 0 },
    {   1,  14,   7, 0x00, 0 },
    {   2,  14,   7, 0x0A, 0 },
    {   3,  26,   4, 0x07, 0 },
    {   4,  26,   4, 0x08, 0 },
    {   5,  16,   6, 0x00, 0 },
    {   6,  14,   7, 0x0E, 0 },
    {   7,  14,   7, 0x0E, 0 },
    {   8,  14,   7, 0x08, 0 },
    { 242,  14,   7, 0x08, 0 },
    {   9,  14,   3, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x03BFDAE0 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC03250)),
    /* 0x03BFDAE0 */ TERRAIN(/*terrainData*/ 16_ow_area6_collision),
    /* 0x03BFDAE0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_62),
    /* 0x03BFDAE0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area7_objects[] = {
    {      4,   2030,  -5479,    0,    0,    0, 0x1F, 0x00, { 0, 45, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {    -30,      0,   1801,    0,    0,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    118,      0,   1804,    0,  180,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    -55,   1593,  -6689,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {     92,   1593,  -6689,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4027,   1593,  -5017,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   2129,   2822,  -2912,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   2281,   2822,  -2912,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1659,   2822,   1100,    0,   90,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4616,   4599,   2880,    0,   90,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -4618,   4599,   2730,    0,  270,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -4301,   1593,  -2653,    0,   90,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   2903,   2068,    374,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -8170,   1795,  -2608,    0,  270,    0, 0x1F, 0x26, { 0, 13, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -849,   2352,   1131,    0,  120,    0, 0x1F, 0x00, { 30, 7, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {   -291,    120,     46,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    322,    120,     38,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    321,    120,    507,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -289,    120,    493,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -301,    120,    981,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    317,    120,   1006,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 19, 8, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -5901,    -96,   1144,    0,   93,    0, 0x1F, 0x00, { 50, 9, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {  -8167,   1795,  -2455,    0,   90,    0, 0x1F, 0x26, { 0, 12, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   2889,   1451,   1866,    0,  179,    0, 0x1F, 0x00, { 30, 16, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   2714,   2822,   3551,    0,  180,    0, 0x1F, 0x26, { 0, 19, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   2563,   2822,   3548,    0,    0,    0, 0x1F, 0x26, { 0, 17, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -6175,   1795,  -2431,    0,   90,    0, 0x1F, 0x81, { 0, 12, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -6171,   1795,  -2626,    0,   90,    0, 0x1F, 0x81, { 0, 12, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -6171,   1986,  -2626,    0,   90,    0, 0x1F, 0x81, { 0, 12, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -6174,   1986,  -2432,    0,   90,    0, 0x1F, 0x81, { 0, 12, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 17, 18, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 18, 20, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 15, 14, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   -666,   2352,   1084,    0,  120,    0, 0x1F, 0x00, { 30, 7, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1165,   2352,   1092,    0,  120,    0, 0x1F, 0x00, { 30, 7, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {   1599,   1593,  -9696,    0,  276,    0, 0x1F, 0x00, { 20, 21, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 16, 15, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 14, 6, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -2742,   1593,  -1403,    0,  180,    0, 0x1F, 0x26, { 0, 23, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2895,   1593,  -1406,    0,    0,    0, 0x1F, 0x26, { 0, 22, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -6156,   1795,  -2450,    0,   88,    0, 0x1F, 0x01, { 41, 255, 25, 130 }, 0x1F002C00 }, /* None */
    {  -6131,   1795,  -2501,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002998 }, /* Plays music track when touched (used along with penguin shortcut) */
    {   -344,   1751, -12496,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1001,   1920,  -2928,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   9010,   1932, -11950,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  10370,   1793,   -816,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -6306,   1333,   1365,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area7_warps[] = {
    {  22,  25,   4, 0x04, 0 },
    {  23,  25,   4, 0x05, 0 },
    {   1,  16,   3, 0x15, 0 },
    {   2,  16,   3, 0x14, 0 },
    {   3,  25,   2, 0x15, 0 },
    {   4,  25,   2, 0x14, 0 },
    {  14,  20,   3, 0x0A, 0 },
    {   6,  17,   3, 0x0A, 0 },
    {  18,  24,   7, 0x0A, 0 },
    {   5,  26,   6, 0x0A, 0 },
    {   7,  10,   5, 0x0A, 0 },
    {  45,  16,   7, 0x00, 0 },
    {   8,  14,   5, 0x0A, 0 },
    {   9,  26,   2, 0x0A, 0 },
    {  11,  12,   3, 0x0A, 0 },
    {  12,  14,   6, 0x02, 0 },
    {  13,  14,   6, 0x01, 0 },
    {  15,  20,   1, 0x0A, 0 },
    {  16,  20,   4, 0x0A, 0 },
    {  17,  17,  13, 0x4D, 0 },
    {  19,  17,  13, 0x4E, 0 },
    {  20,  24,   6, 0x0A, 0 },
    {  21,  26,   6, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x03BFDA60 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC035B0)),
    /* 0x03BFDA60 */ TERRAIN(/*terrainData*/ 16_ow_area7_collision),
    /* 0x03BFDA60 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_4),
    /* 0x03BFDA60 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area8_objects[] = {
    {      0,      0,    256,    0,  182,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    -68,    426,   -696,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {     -3,      0,  -2992,    0,    0,    0, 0x1F, 0x26, { 0, 27, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1700,    208,     12,    0,   90,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -940,      0,   -706,    0,    0,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -336,      0,   -505,    0,  312,    0, 0x1F, 0x26, { 0, 25, 0, 0 }, 0x13000B0C }, /* Door */
    {    336,      0,   -505,    0,   46,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    934,      0,   -706,    0,    0,    0, 0x1F, 0x23, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1700,    208,     12,    0,  270,    0, 0x1F, 0x1D, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 4, 9, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 5, 16, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 7, 8, 1, 0 }, 0x1F00F800 }, /* painting object */
    {     22,    216,  -3871,    0,    0,    0, 0x1F, 0x00, { 40, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    -79,    426,   -707,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {     75,    426,   -707,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    250,    216,  -3641,    0,    0,    0, 0x1F, 0x00, { 40, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    -38,    216,  -3578,    0,    0,    0, 0x1F, 0x00, { 40, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {     84,    216,  -3431,    0,    0,    0, 0x1F, 0x00, { 40, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    -35,    622,  -2493,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {    -56,    622,  -3346,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300407C }, /* 1-up mushroom */
    {     76,      0,   1224,    0,  181,    0, 0x1F, 0x26, { 0, 23, 0, 33 }, 0x13000AFC }, /* Door (warping) */
    {    -76,      0,   1224,    0,    0,    0, 0x1F, 0x26, { 0, 24, 0, 1 }, 0x13000AFC }, /* Door (warping) */
    {      0,    634,  -3617,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002A5C }, /* Castle Floor Trap */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 6, 17, 1, 0 }, 0x1F00F800 }, /* painting object */
    {    660,    160,    800,    0,    0,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 2, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {    -35,    622,  -2493,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area8_warps[] = {
    {   8,  31,   1, 0x0A, 0 },
    {  17,  22,   9, 0x0A, 0 },
    {  16,  28,   8, 0x0A, 0 },
    {   9,  23,   8, 0x0A, 0 },
    {  25,  16,   2, 0x19, 0 },
    {  20,  14,   6, 0x02, 0 },
    {  21,  14,   6, 0x01, 0 },
    {  27,  26,   1, 0x01, 0 },
    {  23,  13,   1, 0x08, 0 },
    {  24,  13,   1, 0x07, 0 },
    {  30,  16,   1, 0x18, 0 },
    {  31,  16,   1, 0x17, 0 },
    {  10,  16,   1, 0x0A, 0 },
    {  33,   5,   2, 0x08, 0 },
    {   1,   5,   2, 0x07, 0 },
    {   2,  16,   3, 0x0A, 0 },
    { 242,  26,   3, 0x0A, 0 },
    {   0,  29,  12, 0x00, 0 },
    {   3,  29,  12, 0x00, 0 },
    {   4,  29,  12, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x03BFDC70 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC02760)),
    /* 0x03BFDC70 */ TERRAIN(/*terrainData*/ 16_ow_area8_collision),
    /* 0x03BFDC70 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_4),
    /* 0x03BFDC70 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area9_objects[] = {
    {   -315,    960,  -1493,    0,  178,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 134, 1, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   2226,    706,    957,    0,   91,    0, 0x1F, 0x26, { 0, 8, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -12419,   1915,  -1476,    0,   90,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -12417,   1915,  -1627,    0,  270,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -5075,   1570,  -1477,    0,   90,    0, 0x1F, 0x26, { 0, 6, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -5073,   1570,  -1628,    0,  270,    0, 0x1F, 0x26, { 0, 7, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1419,    706,  -4063,    0,  270,    0, 0x1F, 0x26, { 0, 82, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4276,    915,  -1556,    0,   90,    0, 0x1F, 0x26, { 0, 9, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1551,    706,  -1554,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -813,    706,  -3607,    0,    2,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -813,    706,    504,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1149,    706,  -2224,    0,    2,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1249,      0,   -357,    0,    0,    0, 0x1F, 0x26, { 0, 12, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1099,      0,   -358,    0,  180,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -4667,     31,  -1475,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4667,     31,  -1627,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    {   0,  31,  12, 0x00, 0 },
    {   1,   6,   2, 0x22, 0 },
    {   2,   6,  11, 0x04, 0 },
    {   3,   6,  11, 0x03, 0 },
    {   4,  31,  12, 0x00, 0 },
    {   5,  31,  12, 0x00, 0 },
    {   6,   6,  14, 0x18, 0 },
    {   7,   6,  14, 0x17, 0 },
    {   8,   6,   5, 0x05, 0 },
    {   9,  10,  10, 0x0A, 0 },
    {  11,   6,   1, 0x04, 0 },
    {  12,   6,   1, 0x03, 0 },
    {  13,  31,  12, 0x00, 0 },
    {  14,  31,  12, 0x00, 0 },
    {  82,  33,   4, 0x01, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x03BFDB08 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC03140)),
    /* 0x03BFDB08 */ TERRAIN(/*terrainData*/ 16_ow_area9_collision),
    /* 0x03BFDB08 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_72),
    /* 0x03BFDB08 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area10_objects[] = {
    {  -6035,   -126,   -386,    0,  270,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -6163,    451,   -384,    0,    0,    0, 0x1F, 0x00, { 30, 16, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1254,     80,   -313,    0,   90,    0, 0x1F, 0x26, { 0, 15, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1256,     80,   -462,    0,  270,    0, 0x1F, 0x26, { 0, 14, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2591,   -126,   -384,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -5170,    734,   -386,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {    449,    210,    974,    0,  224,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B54 }, /* Fish groups in castle tanks */
    {   -783,    210,   1710,    0,  181,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B54 }, /* Fish groups in castle tanks */
    {    491,    210,  -1613,    0,  313,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B54 }, /* Fish groups in castle tanks */
    {   -764,    210,  -2325,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B54 }, /* Fish groups in castle tanks */
    {  -1276,   -447,  -2362,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000494 }, /* Fish group (in Aquarium) */
    {     54,    -22,  -1880,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000494 }, /* Fish group (in Aquarium) */
    {  -1278,   -447,   1458,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000494 }, /* Fish group (in Aquarium) */
    {    758,    -22,    545,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000494 }, /* Fish group (in Aquarium) */
    {  -1027,    -22,   -328,    0,  270,    0, 0x1D, 0xDE, { 0, 0, 0, 0 }, 0x1F000600 }, /* None */
    {  -1394,   -240,   1577,    0,   90,    0, 0x1F, 0xB2, { 34, 0, 1, 0 }, 0x13007EC8 }, /* None */
    {  -1897,    660,  -1889,    0,   45,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {    868,    128,    484,    0,  315,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {  -1842,    420,  -2222,    0,    0,    0, 0x1F, 0x00, { 120, 0, 7, 92 }, 0x1F001970 }, /* None */
    {  -1704,   -300,   1454,    0,    0,    0, 0x1F, 0x00, { 120, 0, 126, 200 }, 0x1F001970 }, /* None */
    {  -5783,    734,   -382,    0,  270,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -5783,    734,   -382,    0,  270,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {   -428,    -22,   -328,    0,  270,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area10_warps[] = {
    {  10,  16,  11, 0x0A, 0 },
    {   0,  28,   2, 0x00, 0 },
    {   1,  28,   2, 0x00, 0 },
    {   2,  28,   2, 0x00, 0 },
    {   3,  28,   2, 0x00, 0 },
    {   4,  28,   2, 0x00, 0 },
    {   5,  16,  10, 0x06, 0 },
    {   6,  28,   2, 0x00, 0 },
    {   7,  28,   2, 0x00, 0 },
    {   8,  28,   2, 0x00, 0 },
    {   9,  28,   2, 0x00, 0 },
    {  11,  28,   2, 0x00, 0 },
    {  12,  28,   2, 0x00, 0 },
    {  13,  28,   2, 0x00, 0 },
    {  14,   6,   5, 0x06, 0 },
    {  15,   6,   5, 0x07, 0 },
    {  16,  20,  12, 0x0A, 0 },
    {  17,  29,  12, 0x00, 0 },
    { 240,  16,  10, 0x11, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x03BFDC48 */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC02880)),
    /* 0x03BFDC48 */ TERRAIN(/*terrainData*/ 16_ow_area10_collision),
    /* 0x03BFDC48 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_72),
    /* 0x03BFDC48 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area11_objects[] = {
    {    -37,  -1077,  -2552,    0,    0,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    -37,  -1077,   2409,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1167,  -1077,     19,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1123,  -1077,     26,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 2 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area11_warps[] = {
    {  10,  16,  10, 0x0A, 0 },
    {   0,  31,  12, 0x00, 0 },
    {   1,   6,   5, 0x09, 0 },
    {   2,  31,  12, 0x00, 0 },
    {   3,  31,  12, 0x00, 0 },
    {   4,  31,  12, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x03BFDB30 */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC03020)),
    /* 0x03BFDB30 */ TERRAIN(/*terrainData*/ 16_ow_area11_collision),
    /* 0x03BFDB30 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03BFDB30 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area12_objects[] = {
    {  -1290,      5,   3302,    0,    0,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   3261,    432,  -1596,    0,  299,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F68 }, /* Warp 12136 */
    {  -1277,      5,   1601,    0,  181,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13002F68 }, /* Warp 12136 */
    {  -1241,    432,  -4197,    0,  177,    0, 0x1F, 0x00, { 0, 13, 0, 0 }, 0x13002F68 }, /* Warp 12136 */
    {  -5483,    437,  -1477,    0,  236,    0, 0x1F, 0x00, { 0, 14, 0, 0 }, 0x13002F68 }, /* Warp 12136 */
    {   2114,  -1143,  -3616,    0,  180,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13002F68 }, /* Warp 12136 */
    {   3328,   -734,  -3581,    0,  276,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x13005750 }, /* bbh warp */
    {  -5481,    437,  -1471,    0,  238,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x13002F68 }, /* Warp 12136 */
    {  -8699,    864,  -3473,    0,   63,    0, 0x1F, 0x26, { 0, 18, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   7824,    859,  -4289,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   7824,    859,  -4289,    0,    0,    0, 0x1F, 0x47, { 30, 2, 0, 0 }, 0x130073E0 }, /* None */
    {  -1253,    432,  -4175,    0,  180,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x13002F68 }, /* Warp 12136 */
    {   3155,    432,  -1534,    0,  119,    0, 0x1F, 0x00, { 0, 20, 0, 0 }, 0x13002F68 }, /* Warp 12136 */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -1260,    859,  -7897,    0,  175,    0, 0x1F, 0x26, { 0, 26, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1293,    207,    143,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   7824,    859,  -4289,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1877,    207,    500,    0,   65,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -706,    207,    500,    0,  297,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1711,     76,    832,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1610,     76,    760,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1514,     76,    679,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1074,     76,    677,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -977,     76,    729,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -885,     76,    818,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1319,    207,    276,    0,    0,    0, 0x1F, 0xC3, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1613,    207,    509,    0,   66,    0, 0x1F, 0xBC, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1537,    373,    268,    0,   91,    0, 0x1F, 0x89, { 0, 5, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1383,    432,   -485,    0,  297,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3826,    432,   -640,    0,   62,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -6758,    638,  -2332,    0,   62,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1284,    432,  -2117,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1280,    634,  -5641,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4389,    634,  -2230,    0,  297,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   6366,    859,  -3353,    0,  301,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   2170,   -941,  -6744,    0,    0,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   2170,   -941,  -6744,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   2170,   -941,  -6744,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3572,    503,  -2227,    0,    0,    0, 0x1F, 0x74, { 2, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3690,    503,  -2189,    0,    0,    0, 0x1F, 0x74, { 2, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3808,    503,  -2142,    0,    0,    0, 0x1F, 0x74, { 2, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3989,    503,  -1523,    0,    0,    0, 0x1F, 0x74, { 4, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   4004,    503,  -1644,    0,    0,    0, 0x1F, 0x74, { 2, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   4019,    503,  -1765,    0,    0,    0, 0x1F, 0x74, { 2, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -872,    503,  -4941,    0,    0,    0, 0x1F, 0x74, { 6, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -947,    503,  -5005,    0,    0,    0, 0x1F, 0x74, { 6, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1042,    503,  -5084,    0,    0,    0, 0x1F, 0x74, { 6, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1501,    503,  -5081,    0,    0,    0, 0x1F, 0x74, { 6, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1594,    503,  -5014,    0,    0,    0, 0x1F, 0x74, { 6, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1685,    503,  -4941,    0,    0,    0, 0x1F, 0x74, { 6, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -5949,    508,  -2341,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -6040,    508,  -2318,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -6153,    508,  -2268,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -6360,    508,  -1628,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -6373,    508,  -1743,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -6388,    508,  -1860,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1746,  -1071,  -4241,    0,    0,    0, 0x1F, 0x74, { 3, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1833,  -1071,  -4308,    0,    0,    0, 0x1F, 0x74, { 3, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1932,  -1071,  -4388,    0,    0,    0, 0x1F, 0x74, { 3, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2386,  -1071,  -4386,    0,    0,    0, 0x1F, 0x74, { 3, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2478,  -1071,  -4325,    0,    0,    0, 0x1F, 0x74, { 3, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2568,  -1071,  -4254,    0,    0,    0, 0x1F, 0x74, { 3, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area12_warps[] = {
    {  10,  26,  12, 0x0A, 0 },
    {   0,  28,   2, 0x00, 0 },
    { 242,  10,  10, 0x0A, 0 },
    {   2,  14,   4, 0x0A, 0 },
    {   3,  28,   2, 0x00, 0 },
    {   4,  28,   2, 0x00, 0 },
    {   5,  28,   2, 0x00, 0 },
    {   6,  28,   2, 0x00, 0 },
    {   7,  28,   2, 0x00, 0 },
    {   8,  28,   2, 0x00, 0 },
    {   9,  28,   2, 0x00, 0 },
    {  11,  28,   2, 0x00, 0 },
    {  12,   6,   4, 0x16, 0 },
    {  13,  28,   2, 0x00, 0 },
    {  14,  28,   2, 0x00, 0 },
    {  15,  28,   2, 0x00, 0 },
    {  16,  16,  12, 0x11, 0 },
    {  17,  28,   2, 0x00, 0 },
    {  18,  33,   8, 0x06, 0 },
    {  19,  28,   2, 0x00, 0 },
    {  20,   5,  13, 0x0A, 0 },
    {  21,  28,   2, 0x00, 0 },
    {  22,  28,   2, 0x00, 0 },
    { 242,  31,   4, 0x0A, 0 },
    {   1,  25,   7, 0x00, 0 },
    {  23,  25,   7, 0x00, 0 },
    {  24,  25,   7, 0x00, 0 },
    {  25,  25,   7, 0x00, 0 },
    {  26,   5,  13, 0x0A, 0 },
    {  27,  28,  11, 0x00, 0 },
    {  28,  28,  11, 0x00, 0 },
    {  29,  28,  11, 0x00, 0 },
    {  30,   6,   4, 0x16, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x03BFDBF8 */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC02AB0)),
    /* 0x03BFDBF8 */ TERRAIN(/*terrainData*/ 16_ow_area12_collision),
    /* 0x03BFDBF8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_99),
    /* 0x03BFDBF8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area13_objects[] = {
    {   -106,      0,   -506,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -8187,      0,    -69,    0,    0,    0, 0x1F, 0x00, { 80, 90, 0, 0 }, 0x1F001488 }, /* music mangler */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 2, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {   -320,   2634,    249,    0,    0,    0, 0x1F, 0x00, { 40, 10, 2, 2 }, 0x1F001930 }, /* Deathtimer */
    {    -12,    540,   1000,    0,  180,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x1F00147C }, /* None */
    {   -320,   2296,    249,    0,    0,    0, 0x1F, 0x00, { 40, 10, 2, 2 }, 0x13001518 }, /* Pushable Metal Box */
    {   -320,   2634,    249,    0,    0,    0, 0x1F, 0x00, { 10, 1, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {    -64,    588,   4964,    0,    0,    0, 0x1F, 0x00, { 30, 2, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   -320,   2634,    249,    0,    0,    0, 0x1F, 0x7A, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area13_warps[] = {
    {  10,   9,  13, 0x00, 0 },
    {   0,  20,   8, 0x00, 0 },
    {   1,  16,  13, 0x02, 0 },
    {   2,  16,  13, 0x01, 0 },
    {   3,  20,   8, 0x00, 0 },
    { 240,   6,   7, 0x0C, 0 },
    { 241,   6,   7, 0x0D, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x03BFDBA8 */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC02CF0)),
    /* 0x03BFDBA8 */ TERRAIN(/*terrainData*/ 16_ow_area13_collision),
    /* 0x03BFDBA8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_39),
    /* 0x03BFDBA8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_16_ow_area14_objects[] = {
    {     19,     53,     13,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -242,    241,  -3603,    0,    0,    0, 0x00, 0x04, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 128, 1, 1, 0 }, 0x1F00F800 }, /* painting object */
    {     57,     33,  -1160,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_16_ow_area14_warps[] = {
    {  10,   9,  14, 0x00, 0 },
    {   0,  28,   2, 0x00, 0 },
    {   1,  31,   0, 0x0A, 0 },
    {   2,  28,   2, 0x00, 0 },
    {   3,  28,   2, 0x00, 0 },
    {   4,  28,   2, 0x00, 0 },
    {   5,  28,   2, 0x00, 0 },
    {   6,  28,   2, 0x00, 0 },
    {   7,  28,   2, 0x00, 0 },
    { 242,   6,   1, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x03BFDB58 */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC02F10)),
    /* 0x03BFDB58 */ TERRAIN(/*terrainData*/ 16_ow_area14_collision),
    /* 0x03BFDB58 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03BFDB58 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

