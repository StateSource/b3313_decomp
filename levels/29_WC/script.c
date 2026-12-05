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

#include "levels/29_WC/header.h"


/*
 * B3313 level script for WING CAP (course id 29).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_29_wc_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D00038C },
    {  101, 0x22,  0, 0xFF, 0x0D000450 },
    {  102, 0x22,  0, 0xFF, 0x0D000468 },
    {  103, 0x22,  0, 0xFF, 0x0D000324 },
    {  104, 0x22,  0, 0xFF, 0x0D000414 },
    {  179, 0x22,  0, 0xFF, 0x0D0002F4 },
    {  193, 0x22,  0, 0xFF, 0x0D000284 },
    {  105, 0x22,  0, 0xFF, 0x0D000000 },
    {   84, 0x22,  0, 0xFF, 0x05008D14 },
    {   85, 0x22,  0, 0xFF, 0x0C00010C },
    {   86, 0x22,  0, 0xFF, 0x0C000068 },
    {   87, 0x21,  5, 0xFF, 0x05013CB8 },
    {   88, 0x22,  0, 0xFF, 0x0C000000 },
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
    {  212, 0x22,  0, 0xFF, 0x09001170 },
    {   13, 0x22,  0, 0xFF, 0x09001E30 },
    {  147, 0x22,  0, 0xFF, 0x09003C70 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area1_objects[] = {
    {   -426,    314,    735,    0,  179,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -380,   1582, -12861,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   -532,   1164,  -4867,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -381,   1164,  -4868,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -507,   1164,  -8631,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -357,   1164,  -8632,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -360,   1582, -11837,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {   -380,   1582, -12861,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area1_warps[] = {
    {  10,  27,   1, 0x0A, 0 },
    {  11,  27,   1, 0x0C, 0 },
    {  12,  27,   1, 0x0B, 0 },
    {  13,  27,   1, 0x0E, 0 },
    {  14,  27,   1, 0x0D, 0 },
    {   0,  15,   6, 0x0A, 0 },
    {   1,  18,   4, 0x18, 0 },
    {   2,  18,   4, 0x17, 0 },
    {   3,  27,   1, 0x0A, 0 },
    {   4,  27,   1, 0x0A, 0 },
    {   5,  27,   1, 0x0A, 0 },
    {   6,  27,   1, 0x0A, 0 },
    {   7,  29,   1, 0x00, 0 },
    { 242,   6,   1, 0x0A, 0 },
    { 240,  14,   6, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x046189AC */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61E660)),
    /* 0x046189AC */ TERRAIN(/*terrainData*/ 29_wc_area1_collision),
    /* 0x046189AC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_51),
    /* 0x046189AC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area2_objects[] = {
    {    913,  -2365,   6452,    0,  179,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    266,    567,   -961,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    {   1066,  -2056,   -755,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {    981,  -3151,  -2347,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {    890,  -2386,    -60,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  -1244,    726,   -256,    0,  278,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   2357,  -2839,   1077,    0,  278,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {  -2462,  -3151,   -231,    0,  278,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {    378,  -2386,   -628,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {   1612,  -2386,   -626,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {   2612,  -3151,   -690,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {    698,  -3151,   1001,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {  -1082,  -3151,  -1020,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {    967,  -3151,  -2332,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {    378,  -2386,   -628,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1612,  -2386,   -626,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -1082,  -3151,  -1020,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {    967,  -3151,  -2332,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   2612,  -3151,   -690,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {   9343,      0,   7511,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -8899,      0,  -8379,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -483,  -3151,    849,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -2248,  -3151,  -1265,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {    315,  -3151,  -2538,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {   3380,  -3151,  -1072,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {   2964,  -3151,    924,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {    613,  -2460,  -3474,    0,    0,    0, 0x1F, 0x55, { 0, 0, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {    898,  -2460,   7721,    0,  177,    0, 0x1F, 0x00, { 10, 7, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   1890,  -3151,  -1401,    0,  126,    0, 0x1F, 0x7A, { 1, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   1890,  -3151,  -1401,    0,  126,    0, 0x1F, 0x81, { 0, 3, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 7, 0, 8 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area2_warps[] = {
    {  10,  12,   1, 0x0A, 0 },
    { 243,  28,   1, 0x0A, 0 },
    {  12,   9,   1, 0x0B, 0 },
    {  13,   9,   1, 0x0E, 0 },
    {  14,   9,   1, 0x0D, 0 },
    {   0,   9,   1, 0x0A, 0 },
    {   1,   9,   1, 0x0A, 0 },
    {   2,   9,   1, 0x0A, 0 },
    {   3,   9,   1, 0x0A, 0 },
    {   4,   9,   1, 0x0A, 0 },
    {   5,   9,   1, 0x0A, 0 },
    {   6,   9,   1, 0x0A, 0 },
    {   7,  15,   1, 0x08, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x04618B3C */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61DBA0)),
    /* 0x04618B3C */ TERRAIN(/*terrainData*/ 29_wc_area2_collision),
    /* 0x04618B3C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_60),
    /* 0x04618B3C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area3_objects[] = {
    {   1410,    180,    510,    0,  -90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2339,    180,    519,    0,    0,    0, 0x1F, 0xD4, { 0, 0, 1, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {  -7600,   3510,   6315,    0,    0,    0, 0x1F, 0x7A, { 5, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {      0,  -4152,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area3_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,  27,  12, 0x06, 0 },
    { 241,  27,  12, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x04618A24 */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61E320)),
    /* 0x04618A24 */ TERRAIN(/*terrainData*/ 29_wc_area3_collision),
    /* 0x04618A24 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_85),
    /* 0x04618A24 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area4_objects[] = {
    {     75,    240,   -577,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   -316,   1500,   2792,    0,    0,    0, 0x1F, 0x7A, { 2, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   1417,     90,    -98,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -952,     90,   -917,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x04618A4C */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61E210)),
    /* 0x04618A4C */ TERRAIN(/*terrainData*/ 29_wc_area4_collision),
    /* 0x04618A4C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_5),
    /* 0x04618A4C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area5_objects[] = {
    {    489,    685,   -742,    0,    0,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    432,      0,  -5171,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    584,      0,  -5168,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    952,      0,  -4551,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    953,      0,  -4703,    0,  270,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 50, 2, 1, 5 }, 0x1F00F800 }, /* painting object */
    {     42,      0,  -4707,    0,  270,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     44,      0,  -4555,    0,   90,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    273,    219,  -7907,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {    480,      0,  -4260,    0,    0,    0, 0x1F, 0x00, { 144, 82, 64, 0 }, 0x1F001400 }, /* None */
    {    420,      0,  -4680,    0,    0,    0, 0x00, 0x00, { 0, 2, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area5_warps[] = {
    {  10,  13,   1, 0x2C, 0 },
    {   0,  24,   3, 0x13, 0 },
    {   1,  24,   3, 0x14, 0 },
    {   2,  10,  11, 0x0A, 0 },
    {   3,  15,   4, 0x06, 0 },
    {   4,  15,   4, 0x05, 0 },
    {   5,  10,   6, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x046189D4 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61E550)),
    /* 0x046189D4 */ TERRAIN(/*terrainData*/ 29_wc_area5_collision),
    /* 0x046189D4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x046189D4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area6_objects[] = {
    {   4713,   7630,   5508,    0,  271,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -6347,  -3535,  -5773,    0,    0,    0, 0x1F, 0x16, { 0, 56, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 10 }, 0x1F00706C }, /* ai object */
    {   3152,   7085,   7005,    0,  271,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13008068 }, /* None */
    {   4662,   7325,   5486,    0,  271,    0, 0x1F, 0x00, { 3, 0, 128, 104 }, 0x1F001898 }, /* TOP star spawn bhv killed */
    {   3155,   7085,   4036,    0,  271,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13008068 }, /* None */
    {   6105,   7085,   7031,    0,  271,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13008068 }, /* None */
    {   6108,   7085,   4045,    0,  271,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13008068 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    {   0,  29,   6, 0x00, 0 },
    {  56,  36,   9, 0x02, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x04618A74 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61E100)),
    /* 0x04618A74 */ TERRAIN(/*terrainData*/ 29_wc_area6_collision),
    /* 0x04618A74 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x04618A74 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SLIDE),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area7_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {     56,    -83,   4275,    0,  180,    0, 0x1F, 0x25, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    -91,    -83,   4274,    0,    0,    0, 0x1F, 0x25, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1162,   -145,    513,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1258,   -145,   2971,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   7978,   -293,  -9228,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5485,   -293,  -6806,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 2, 0, 10 }, 0x1F00706C }, /* ai object */
    {  10188,   -199,  -2251,    0,  270,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4358,   -199,  -6515,    0,  180,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -5070,    314,  -1433,    0,   90,    0, 0x1F, 0x25, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -5070,    314,  -1580,    0,  270,    0, 0x1F, 0x25, { 0, 6, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     36, -32748,      5,    0,    0,    0, 0x1F, 0x00, { 14, 2, 35, 192 }, 0x00401700 }, /* None */
    {      4, -32748,      5,    0,    0,    0, 0x1F, 0x00, { 14, 2, 71, 176 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    {   0,  29,   7, 0x00, 0 },
    {   1,   6,   4, 0x06, 0 },
    {   2,   6,   4, 0x05, 0 },
    {   3,   9,   8, 0x03, 0 },
    {   4,   6,   8, 0x01, 0 },
    {   5,   6,   9, 0x01, 0 },
    {   6,   6,   9, 0x02, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x046189FC */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61E430)),
    /* 0x046189FC */ TERRAIN(/*terrainData*/ 29_wc_area7_collision),
    /* 0x046189FC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_46),
    /* 0x046189FC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area8_objects[] = {
    {    302,     90,     32,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    814,   3960,   1723,    0,    0,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13007824 }, /* None */
    {    208,   3630,   2716,    0,    0,    0, 0x1F, 0x81, { 0, 10, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {    481,   3390,   2447,    0,    0,    0, 0x1F, 0x81, { 0, 10, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {    302,      0,    627,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    302,    750,   8489,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    302,   1920,   9412,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    302,   2220,   8865,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    302,   2490,   7777,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    302,   2940,   6095,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    302,   3060,   4057,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -246,  10086,   9184,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -165,  10625,  11593,    0,  355,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -132,  10863,  12283,    0,  267,    0, 0x1F, 0x7A, { 4, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {     -5,   7920,   4625,    0,    0,    0, 0x1F, 0x0D, { 50, 230, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {    814,   3960,   1244,    0,    0,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13007824 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area8_warps[] = {
    {  10,  16,   2, 0x0A, 0 },
    { 240,  26,   9, 0x10, 0 },
    { 241,  26,   9, 0x11, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x04618A9C */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61DFF0)),
    /* 0x04618A9C */ TERRAIN(/*terrainData*/ 29_wc_area8_collision),
    /* 0x04618A9C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04618A9C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area9_objects[] = {
    {   -473,   4209,  -4337,    0,  269,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {    686,   2452,  -4267,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    685,   2452,  -4417,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1804,   2452,  -4255,    0,   90,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1805,   2452,  -4405,    0,  270,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1639,   3142,  -4329,    0,  270,    0, 0x1F, 0x93, { 0, 0, 0, 0 }, 0x130083BC }, /* None */
    {  -1211,   2452,  -3323,    0,  150,    0, 0x1F, 0x00, { 10, 145, 0, 0 }, 0x1F001444 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    {   0,  29,   9, 0x00, 0 },
    {   1,  30,  14, 0x0B, 0 },
    {   2,  30,  14, 0x0C, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x04618AC4 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61DED0)),
    /* 0x04618AC4 */ TERRAIN(/*terrainData*/ 29_wc_area9_collision),
    /* 0x04618AC4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04618AC4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area10_objects[] = {
    {     46,    495,   -961,    0,  180,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3102,   1217,  -1773,    0,   90,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    647,    559,  -1139,    0,    0,    0, 0x1F, 0xB2, { 186, 0, 1, 0 }, 0x13007EC8 }, /* None */
    {    647,    495,  -1139,    0,    0,    0, 0x1F, 0x00, { 120, 0, 126, 200 }, 0x1F001970 }, /* None */
    {    647,    495,  -1139,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {     46,    495,  -1455,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area10_warps[] = {
    {  10,  26,  14, 0x00, 0 },
    {   0,  29,  10, 0x00, 0 },
    {   1,  30,  13, 0x10, 0 },
    {   2,  29,  10, 0x00, 0 },
    { 240,  29,  10, 0x02, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x04618AEC */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61DDC0)),
    /* 0x04618AEC */ TERRAIN(/*terrainData*/ 29_wc_area10_collision),
    /* 0x04618AEC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04618AEC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_HAUNTED_HOUSE),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_29_wc_area11_objects[] = {
    {   2561,   2540,  -5480,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   2635,   2197,    -15,    0,  180,    0, 0x1F, 0x7C, { 0, 144, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_29_wc_area11_warps[] = {
    {  10,   9,  11, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  13,   1, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x04618B14 */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x61DCB0)),
    /* 0x04618B14 */ TERRAIN(/*terrainData*/ 29_wc_area11_collision),
    /* 0x04618B14 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04618B14 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

