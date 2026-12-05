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

#include "levels/07_C6/header.h"


/*
 * B3313 level script for HAZY MAZE (course id 7).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_07_c6_models[] = {
    {   60, 0x22,  0, 0xFF, 0x12000530 },
    {   59, 0x22,  0, 0xFF, 0x12000588 },
    {   58, 0x22,  0, 0xFF, 0x12000570 },
    {   57, 0x22,  0, 0xFF, 0x12000548 },
    {   56, 0x22,  0, 0xFF, 0x120005D0 },
    {   55, 0x22,  0, 0xFF, 0x120005B8 },
    {   54, 0x22,  0, 0xFF, 0x120005A0 },
    {   29, 0x22,  0, 0xFF, 0x160004D0 },
    {  100, 0x22,  0, 0xFF, 0x0D0000DC },
    {  101, 0x22,  0, 0xFF, 0x0D000394 },
    {  102, 0x22,  0, 0xFF, 0x0D00001C },
    {  103, 0x22,  0, 0xFF, 0x0D000000 },
    {  104, 0x22,  0, 0xFF, 0x0D000230 },
    {  206, 0x22,  0, 0xFF, 0x0D0001A0 },
    {   84, 0x22,  0, 0xFF, 0x0C000264 },
    {   85, 0x22,  0, 0xFF, 0x0C000000 },
    {   86, 0x22,  0, 0xFF, 0x0C000018 },
    {   87, 0x22,  0, 0xFF, 0x0C0001E4 },
    {   88, 0x22,  0, 0xFF, 0x0C000248 },
    {   89, 0x22,  0, 0xFF, 0x0C00028C },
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
    {   22, 0x22,  0, 0xFF, 0x16000388 },
    {   23, 0x22,  0, 0xFF, 0x16000FE8 },
    {   24, 0x22,  0, 0xFF, 0x16001000 },
    {   25, 0x22,  0, 0xFF, 0x16001018 },
    {   27, 0x22,  0, 0xFF, 0x16001048 },
    {   31, 0x22,  0, 0xFF, 0x160005F8 },
    {   32, 0x22,  0, 0xFF, 0x1600068C },
    {   34, 0x22,  0, 0xFF, 0x160007B4 },
    {   35, 0x22,  0, 0xFF, 0x16000868 },
    {   36, 0x22,  0, 0xFF, 0x1600091C },
    {   37, 0x22,  0, 0xFF, 0x160009D0 },
    {   38, 0x22,  0, 0xFF, 0x160003A8 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area0_objects[] = {
    {   2363,  -2940,  -4943,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x1F001200 }, /* None */
    {   2363,    428,  -2543,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area0_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_07_c6_area0_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_1[] = {
    /* 0x01FA3774 */ AREA(/*index*/ 0, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA9040)),
    /* 0x01FA3774 */ TERRAIN(/*terrainData*/ 07_c6_area0_collision),
    /* 0x01FA3774 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x01FA3774 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area1_objects[] = {
    {  -4321,   2161,   8961,    0,  136,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -1298,  -7178,   7100,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -3450,   2258,   8049,    0,  128,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -3092,   2048,   8311,    0,  128,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   -759,   2056,   8003,    0,  225,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {   -612,   2056,   6802,    0,   53,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {   4721,   2056,   8312,    0,   53,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {   8682,   2056,   7627,    0,   53,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {   8303,   2056,   5816,    0,   53,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {  -4715,   2161,   8548,    0,   35,    0, 0x1F, 0x7C, { 0, 88, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   -920,   2048,   7602,    0,   35,    0, 0x1F, 0xC3, { 0, 3, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -3747,   1837,   6278,    0,   35,    0, 0x1F, 0xC3, { 0, 3, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -3429,   1536,   2657,    0,   35,    0, 0x1F, 0xC3, { 0, 3, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   -759,   2056,   8003,    0,  225,    0, 0x1F, 0x00, { 0, 0, 1, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {   -657,  -4279,   5321,    0,  225,    0, 0x1F, 0x00, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 0, 0, 42 }, 0x1F00706C }, /* ai object */
    {  -3450,   2048,   8049,    0,  128,    0, 0x1F, 0x00, { 10, 88, 3, 0 }, 0x13007DD0 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area1_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    { 240,   6,   3, 0x34, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x01FA36F8 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA9370)),
    /* 0x01FA36F8 */ TERRAIN(/*terrainData*/ 07_c6_area1_collision),
    /* 0x01FA36F8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x01FA36F8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area2_objects[] = {
    {  -6270,    526,  20664,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -5761,      0,  19515,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -6347,    283,  19520,    0,   40,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -8974,   2652,  -3086,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003DA0 }, /* Boulder spawn (Hazy Maze Cave) */
    {  -3107,    932,  -3938,    0,    0,    0, 0x1F, 0x38, { 0, 0, 0, 0 }, 0x13000D30 }, /* Elevator platform in HMC */
    {    497,  -5653,   6391,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  18563,  -5653, -14528,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -7567,      0,  14952,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -5155,      0,  14865,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3669,  -1161,  10423,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3045,  -1161,   8909,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -5850,      0,   8198,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4958,   1036,  -3926,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -6479,  -2613,     -3,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   9334,  -5663,  -7739,    0,    0,    0, 0x1F, 0x68, { 0, 0, 0, 0 }, 0x13004F90 }, /* Dorrie */
    {  18840,  -5124,  -4005,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -7230,      0,  12735,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -6254,      0,  13348,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -3579,   1036,  -2779,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3579,   1231,  -2779,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2049,   1291,  -3341,    0,    0,    0, 0x1F, 0x7A, { 6, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  10041,  -4757,  -4014,    0,    0,    0, 0x1F, 0x7A, { 3, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  10041,  -4757,  -4014,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5203,   -321,  17780,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {  -5145,   -321,  16233,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {  -5145,   -321,  16233,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  -5176,      0,  16985,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3728,  -1161,  12696,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -2451,   -753,  13566,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -4752,  -1161,  11356,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -3432,    722,  14504,    0,    0,    0, 0x1F, 0x36, { 0, 0, 0, 0 }, 0x130041BC }, /* Hovering Metal Platform */
    {  -2056,   -414,  13688,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {  23144,  -4926,  -4021,    0,    0,    0, 0x1F, 0x7A, { 5, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -2156,  -1161,   9095,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -718,   -672,   8560,    0,   90,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -926,   -672,   8470,    0,   90,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -2399,  -2873,   6863,    0,   90,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -2195,  -2694,   8613,    0,   90,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4648,  -2873,   2114,    0,   90,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -3088,  -2873,  -2315,    0,   90,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -1121,  -2641,    -24,    0,   90,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -5226,  -2641,    119,    0,   90,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -4939,  -2641,   6939,    0,   90,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -6737,  -2177,   -227,    0,   90,    0, 0x1F, 0xC2, { 0, 2, 0, 0 }, 0x13003354 }, /* Homing Amp */
    { -10762,    445,    177,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -7792,  -1993,   -212,    0,  157,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -7626,  -1713,   -537,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -7554,  -2379,    934,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -3168,   -794,   8913,    0,   90,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -3672,   -806,  10535,    0,   90,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -2832,   -414,  15169,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  -3427,    900,  11660,    0,    0,    0, 0x1F, 0x7A, { 4, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -3109,   -137,  15169,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  -5764,   3510,  -1796,    0,    0,    0, 0x1F, 0x7A, { 7, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -5764,   3072,  -1796,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 8 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area2_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    { 240,   6,   8, 0x26, 0 },
    { 241,   6,   8, 0x27, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x01FA37EC */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA8D00)),
    /* 0x01FA37EC */ TERRAIN(/*terrainData*/ 07_c6_area2_collision),
    /* 0x01FA37EC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_48),
    /* 0x01FA37EC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area3_objects[] = {
    {  10838,   2982,  14414,    0,  231,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {  -5858,      0,  -6515,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -967,   4628,  10396,    0,    0,    0, 0x1F, 0xBC, { 0, 112, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    { -15170,  -1945,   6842,    0,  107,    0, 0x1F, 0x7A, { 80, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -3528,      0,  -6521,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1157,      0,  -6479,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1310,      0,  -4494,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    951,      0,  -6510,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    767,      0,  -4419,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2709,      0,  -6523,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2919,      0,  -4283,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5028,      0,  -4214,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1018,      0,  -2593,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3177,      0,  -2678,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5232,      0,  -2515,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2565,      0,   -592,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4735,      0,   -992,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5357,      0,   3641,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2153,      0,   5154,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1110,      0,   2232,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1018,   4628,  11110,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3240,    330,   8319,    0,  339,    0, 0x1F, 0x97, { 0, 6, 0, 0 }, 0x1F0014A0 }, /* None */
    {   1502,    330,   3682,    0,  339,    0, 0x1F, 0x97, { 0, 6, 0, 0 }, 0x1F0014A0 }, /* None */
    {   1499,    330,  -5352,    0,  348,    0, 0x1F, 0x97, { 0, 6, 0, 0 }, 0x1F0014A0 }, /* None */
    {  -7762,    968,  13318,    0,  348,    0, 0x1F, 0x97, { 0, 6, 0, 0 }, 0x1F0014A0 }, /* None */
    {   5955,    390,   2936,    0,  348,    0, 0x1F, 0x97, { 0, 6, 0, 0 }, 0x1F0014A0 }, /* None */
    {    -27,   4988,  10853,    0,    0,    0, 0x1F, 0x00, { 53, 0, 1, 0 }, 0x1F0014D0 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 2, 0, 8 }, 0x1F00706C }, /* ai object */
    {  -5664,   1955,   -351,    0,  107,    0, 0x1F, 0x7A, { 63, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   3188,    150,   9419,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {      8, -32748,     60,    0,    0,    0, 0x1F, 0x00, { 14, 0, 242, 160 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x01FA3724 */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA9260)),
    /* 0x01FA3724 */ TERRAIN(/*terrainData*/ 07_c6_area3_collision),
    /* 0x01FA3724 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_82),
    /* 0x01FA3724 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area4_objects[] = {
    {   -250,   5242,  -8213,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {   4981,   8070,  -1180,    0,  329,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003DA0 }, /* Boulder spawn (Hazy Maze Cave) */
    {  -5728,   5292,   -669,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {  -6872,   5493,   1848,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {  -5230,   5230,   2816,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {  -5959,   5399,   4316,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {  -4519,   5389,   4654,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {  -6868,   5461,   5081,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {  -6254,   5344,   6439,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {  -3516,   5552,   7067,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {  -3809,   5552,   -361,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {  -5485,   5389,   5495,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   3819,   5059,   8347,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   -216,   5083,   8247,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   -927,   5139,   4729,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   4327,   5158,   3235,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   3945,   5365,   2516,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   2161,   5365,   1330,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   1529,   5365,   1956,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   1629,   5091,  -2940,    0,    0,    0, 0x1F, 0x00, { 0, 150, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {    245,   4922,   2782,    0,  219,    0, 0x1F, 0x20, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1856,   4546,   9625,    0,  179,    0, 0x1F, 0x20, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3142,   4932,    557,    0,   89,    0, 0x1F, 0x20, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1547,   4922,   6417,    0,  270,    0, 0x1F, 0x20, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,   4149,      0,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   -257,   4922,  -6044,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3788,   5399,    802,    0,  329,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3855,   5076,    601,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3855,   5466,    601,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -6350,   5556,   3017,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -2460,   5346,   6415,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {    742,   5037,   5774,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   2797,   5076,   5996,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {    653,   5076,   3043,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   -243,   5406,  12350,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   6581,   6504,  10695,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   5399,   6324,   8920,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   4378,   4055,   5943,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   3156,   4546,  12709,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   6397,   5994,   9892,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {    534,   4546,  12749,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {    912,   4200,   5528,    0,  265,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {   1589,   3872,  15394,    0,  179,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {   1933,   4546,  12282,    0,  179,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   6563,   5994,  10057,    0,  179,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5792,   7621,   -296,    0,  179,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -301,   4922,  -4757,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4803,   6229,   5035,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   4589,   6229,   4523,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1117,   4193,   7138,    0,    0,    0, 0x1F, 0x00, { 3, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   1854,   4112,  15282,    0,    0,    0, 0x1F, 0x00, { 100, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   5792,   8071,   -296,    0,  179,    0, 0x1F, 0x7A, { 84, 2, 1, 0 }, 0x13003E3C }, /* Star */
    {   3961,   6567,   7214,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   3011,   6567,   7399,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2051,   6567,   7850,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1224,   6567,   7344,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2659,   6567,   8397,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   4181,   6567,   6405,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   4474,   6567,   5523,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    348,   6421,   6583,    0,    0,    0, 0x1F, 0x00, { 85, 0, 1, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  -5076,   6380,     86,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -5076,   6380,     86,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -6710,   6531,   2280,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -6710,   6531,   2280,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -5499,   6446,   5779,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -5499,   6446,   5779,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -5928,   6573,   1608,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -5928,   6573,   1608,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -5859,   6446,   -106,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -5859,   6446,   -106,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3742,   5976,  -1066,    0,    0,    0, 0x1F, 0x00, { 86, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {   3404,   6567,   8230,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1854,   3512,  15282,    0,    0,    0, 0x1F, 0x00, { 100, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   1563,   4282,  -2492,    0,    0,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   4744,   4391,   4286,    0,    0,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -1873,   5386,   6919,    0,    0,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2691,   5820,   5786,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -2718,   5820,   7077,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -4639,   5820,   7079,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -4591,   5820,   4714,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -6891,   5820,   3156,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -6426,   5820,   -249,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -3622,   5820,   1364,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -4672,   5820,   1778,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    724,   5820,  -3997,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -1269,   5820,  -3985,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    221,   5520,   2749,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    397,   5520,   2978,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1879,   4990,   9560,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1849,   4990,   9780,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    852,   5041,  13371,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   2880,   5041,  13385,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -307,   5380,  11688,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1873,   4546,  10382,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1330,   4546,  11703,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   1941,   5415,  10988,    0,  124,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   2658,   5415,  12019,    0,  124,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -2617,   5415,   1114,    0,  157,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   1817,   4546,  13914,    0,   87,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -285,   4966,  -3010,    0,  184,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   -399,   5086,   2168,    0,  163,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   1910,   4055,   3224,    0,  163,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3459,   4055,   8012,    0,  163,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1959,   5037,   5545,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   1849,   4929,   7630,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   -591,   5086,   6920,    0,  214,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {     91,   4055,   8160,    0,  214,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   1844,   4546,   9051,    0,   87,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {     63,   5048,  11764,    0,   26,    0, 0x1F, 0x65, { 0, 120, 0, 0 }, 0x13008248 }, /* None */
    {  11205,   6555,  14708,    0,  179,    0, 0x1F, 0x7A, { 87, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  10999,   5994,  12918,    0,  284,    0, 0x1F, 0x77, { 0, 2, 0, 0 }, 0x00410000 }, /* None */
    {   9576,   5994,  12858,    0,  284,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3856,   4329,   3191,    0,  314,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {  -2262,   4922,   6883,    0,  117,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {  -1179,   4475,  -2077,    0,  139,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {   2883,   4977,   2064,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {     41, -32748,     60,    0,    0,    0, 0x1F, 0x00, { 14, 2, 128, 112 }, 0x00401700 }, /* None */
    {     11, -32748,     60,    0,    0,    1, 0x1F, 0x00, { 14, 2, 161, 48 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    {   0,   7,   4, 0x00, 0 },
    {   1,   5,  14, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x01FA383C */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA8AC0)),
    /* 0x01FA383C */ TERRAIN(/*terrainData*/ 07_c6_area4_collision),
    /* 0x01FA383C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x01FA383C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area5_objects[] = {
    {   1001,    384,  -2619,    0,   50,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -2955,      0,    345,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2956,      0,    194,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2932,      0,  -1225,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2932,      0,  -1375,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    118,      0,   5979,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    119,      0,   6130,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    149,      0,   8266,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    149,      0,   8410,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -7076,      0,   1912,    0,    1,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4983,      0,   2149,    0,    0,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -7101,      0,  -4630,    0,  359,    0, 0x1F, 0x67, { 1, 0, 6, 0 }, 0x1F000C00 }, /* None */
    {   5021,      0,   9441,    0,  181,    0, 0x1F, 0x67, { 1, 0, 6, 0 }, 0x1F000C00 }, /* None */
    {   -226,      0,  -2434,    0,    0,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    842,   -188,  -2918,    0,  236,    0, 0x1F, 0x98, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   2397,    532,  -2536,    0,    0,    0, 0x1F, 0x7A, { 8, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -4416,      0,   9289,    0,    0,    0, 0x1F, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -4442,      0,   1790,    0,  359,    0, 0x1F, 0x67, { 1, 0, 6, 0 }, 0x1F000C00 }, /* None */
    {  -8913,      0,  -1973,    0,   93,    0, 0x1F, 0x67, { 1, 0, 6, 0 }, 0x1F000C00 }, /* None */
    {  -6612,      0,   5372,    0,   91,    0, 0x1F, 0x67, { 1, 0, 6, 0 }, 0x1F000C00 }, /* None */
    {  -9059,      0,    322,    0,   90,    0, 0x1F, 0x67, { 1, 0, 6, 0 }, 0x1F000C00 }, /* None */
    {   -222,      0,  12465,    0,  180,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -601,      0,   5298,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -599,      0,   5449,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -564,      0,   7548,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -567,      0,   7698,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -212,      0,   1850,    0,  180,    0, 0x1F, 0x67, { 1, 0, 0, 0 }, 0x1F001E00 }, /* None */
    {  -7052,      0,   1708,    0,  180,    0, 0x1F, 0x67, { 1, 0, 0, 0 }, 0x1F001E00 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   1,   7,   5, 0x02, 0 },
    {   2,   7,   5, 0x01, 0 },
    {   3,   7,   5, 0x02, 0 },
    {   4,  24,   5, 0x0B, 0 },
    {   5,   7,   5, 0x02, 0 },
    {   6,   7,   5, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_07_c6_area5_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x01FA37C4 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA8E20)),
    /* 0x01FA37C4 */ TERRAIN(/*terrainData*/ 07_c6_area5_collision),
    /* 0x01FA37C4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x01FA37C4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area6_objects[] = {
    {   2262,   1913, -21100,    0,   65,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   1965,  -9450,   1583,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   8997,   2491, -11438,    0,    0,    0, 0x1F, 0x7A, { 83, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {   2288, -12102,   2707,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2402,  -9450,   -831,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   1312,  -9450,  -2460,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   4259,  -9450,  -4608,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   1617,    856, -11123,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   2280,    856, -12214,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   3217,    533,  -8156,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   3694,    533,  -6394,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   1354,    533,  -3521,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  10291,      0,  -3759,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   8969,      0,  -2595,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   2043,   1655, -14391,    0,  173,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {   9422,      0,  -2720,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   2548,   1131,  -4994,    0,  180,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   3058,    533, -18653,    0,   93,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   2890,    436,  -8756,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   9603,    436,  -3573,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   3950,    676, -17888,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   9895,   -434,  -7307,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {   3260,      0,  -4016,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1175,      0,  -5875,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3907,    533, -21612,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   6405,    533, -18844,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1827,    533, -11768,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   1919,    533, -16064,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   3770,   1043, -21025,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   5771,    533, -20864,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 0, 0, 8 }, 0x1F00706C }, /* ai object */
    {   3630,  -9642,  -2640,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   2621,  -9642,   -249,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   1475,  -9642,  -2957,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   4704,  -9642,   1423,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   4968,  -9642,  -1007,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   1723, -10239,   2871,    0,    0,    0, 0x1F, 0x00, { 82, 0, 1, 0 }, 0x1F0014D0 }, /* None */
    {   -596,   1952,  -8977,    0,    0,    0, 0x1F, 0x36, { 0, 0, 0, 0 }, 0x130041BC }, /* Hovering Metal Platform */
    {   -805,    637,  -9161,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -604,    814,  -9161,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -404,    989,  -9161,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -205,   1166,  -9161,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {     -6,   1342,  -9161,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -596,   2031,  -8977,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -596,   1994,  -8977,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {    314,   2031,  -6834,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    314,   1994,  -6834,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {   -279,   2031,  -2996,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -279,   1994,  -2996,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {   2684,   2031,  -2999,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2684,   1994,  -2999,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {   3242,   2031,  -7509,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3242,   1994,  -7509,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {   1882,   1760,  -7305,    0,    0,    0, 0x1F, 0x00, { 81, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {   1516,      0,  -6415,    0,    0,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {   -596,   2031,  -8977,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {    314,   2031,  -6834,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   -279,   2031,  -2996,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   2684,   2031,  -2999,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3242,   2031,  -7509,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   4934,      0,  -4904,    0,    0,    0, 0x1F, 0xCA, { 1, 10, 37, 40 }, 0x1300787C }, /* None */
    {   4934,      0,  -5211,    0,    0,    0, 0x1F, 0xCA, { 1, 10, 37, 40 }, 0x1300787C }, /* None */
    {   4934,      0,  -5518,    0,    0,    0, 0x1F, 0xCA, { 1, 10, 37, 40 }, 0x1300787C }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area6_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    { 240,  14,   6, 0x1B, 0 },
    { 241,  14,   6, 0x1C, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x01FA374C */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA9150)),
    /* 0x01FA374C */ TERRAIN(/*terrainData*/ 07_c6_area6_collision),
    /* 0x01FA374C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_44),
    /* 0x01FA374C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area7_objects[] = {
    {   3633,   2698,  -5162,    0,  270,    0, 0x1F, 0x00, { 30, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   2650,   2698,  -5146,    0,  270,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {  -1118,   2052,  -4144,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2914,   2052,  -4786,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2950,    684,  -2524,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3480,   2301,  -4791,    0,   90,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -3480,   2301,  -4791,    0,   90,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -3480,   2301,  -4791,    0,   90,    0, 0x1F, 0x89, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -3508,   2099,  -5794,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  -3512,    734,  -1527,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    {   1079,   2052,  -7183,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -5286,   2052,    528,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -227,   2052,  -4790,  270,    0,  116, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13002A48 }, /* Static object */
    {    133,   2052,  -4774,  270,    0,  200, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13002A48 }, /* Static object */
    {   -148,   2052,  -5238,    0,    2,    0, 0x1F, 0x00, { 20, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1213,    954,  -3134,    0,    0,    0, 0x1F, 0x7A, { 79, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -1213,    684,  -3134,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 3, 4, 32 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    {   0,   7,   7, 0x00, 0 },
    {   1,   7,  12, 0x02, 0 },
    {   2,   6,  11, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x01FA388C */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA8890)),
    /* 0x01FA388C */ TERRAIN(/*terrainData*/ 07_c6_area7_collision),
    /* 0x01FA388C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_121),
    /* 0x01FA388C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area8_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2374,    600,  -2484,    0,    0,    0, 0x1F, 0x00, { 0, 1, 2, 0 }, 0x130025E0 }, /* Openable Grills */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area8_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x01FA379C */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA8F30)),
    /* 0x01FA379C */ TERRAIN(/*terrainData*/ 07_c6_area8_collision),
    /* 0x01FA379C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x01FA379C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area9_objects[] = {
    {  -2624,   3892,   2184,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -500,   3171,  -1841,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {    221,   3204,  -3621,    0,  306,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {   2533,   3204,  -3807,    0,  273,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002BA0 }, /* Scuttlebug spawn */
    {  -2131,   3296,    816,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -3441,   3566,   1114,    0,  325,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1021,  -1063,  -3368,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   9437,  -1063, -10853,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -3179,   3657, -15892,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -5935,   3657, -15833,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -5938,   3657,  -6804,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3108,   3657,  -6951,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -4276,   4498, -12307,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4526,   4493, -10058,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1409,   3296,   3106,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  13305,   3296, -12131,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8087,   3296,  -7647,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   6416,   3296,  -6748,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8512,   3673,  -6352,    0,    0,    0, 0x1F, 0x00, { 1, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  10343,   3296,  -9702,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  12737,   3296, -11862,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  15494,   3296,  -6741,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  12907,   3296,  -4833,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  17942,   3296,   -755,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -3409,   3296,  -8407,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -6312,   3296, -13213,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -2969,   3296, -13509,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -5950,   3296,  -8513,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    { -10540,  -1255, -10546,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    { -15607,  -1409, -10754,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    { -16587,  -1409,  -9077,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    { -17953,  -1255, -15618,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    { -15652,  -1409, -15834,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    { -13186,  -1409, -15802,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    { -11984,  -1409, -14403,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -6192,  -1409, -15381,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -5182,  -1409, -16943,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -3761,  -1255, -18804,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -5436,  -1255, -20505,    0,  325,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -5935,   3657, -15833,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5938,   3657,  -6804,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8512,   3296,  -6352,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4830,   -628,  -5183,    0,    0,    0, 0x1F, 0x7A, { 0, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   4830,   -898,  -5183,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4530,   3296,  -5587,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   6327,   3296,  -5219,    0,  295,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4526,   4446, -10058,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  18262,   3296,   -729,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3957,   3566,  -7519,    0,  325,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  10697,   3566,    198,    0,  325,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -9338,  -1020, -14015,    0,  325,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    { -13222,   -783, -22467,    0,    0,    0, 0x1F, 0x89, { 0, 11, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   6416,   3296,  -6748,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4645,   3296, -14378,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -4538,   3296,  -8403,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -8423,  -1255, -10112,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -5891,  -1255, -13628,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -7489,  -1255, -21535,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    { -15526,  -1255, -18817,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4858,   3296,  -4368,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   9039,   3296,  -6453,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  16441,   3296,    118,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    { -11776,  -1079, -15173,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    { -14214,  -1079, -15631,    0,  139,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    { -15788,  -1079, -17721,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    { -13649,  -1079, -19220,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    { -15923,  -1079, -14120,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    { -16723,  -1079, -10010,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    { -14123,  -1079, -11073,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -9688,  -1079, -10519,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -6337,  -1079, -16610,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -7429,  -1079, -22187,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -4476,   3686,  -6689,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    { -11595,   -989, -13487,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    { -12376,   -989, -14955,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    { -14957,   -989, -15614,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    { -15763,   -989, -16947,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    { -13217,   -989, -20551,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -7287,   -989, -20614,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -3768,   -989, -17437,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -6232,  -1229, -16318,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -7989,  -1079, -13691,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -7110,  -1019, -13551,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -5156,   4486, -13188,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -5351,   4996,  -9797,    0,  135,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -9586,   3332, -11406,    0,   90,    0, 0x1F, 0x7C, { 0, 33, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   7746,   3332,  -5924,    0,  298,    0, 0x1F, 0x7C, { 0, 125, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -2642,   3332,     33,    0,    0,    0, 0x1F, 0x7C, { 0, 85, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 8 }, 0x1F00706C }, /* ai object */
    {      4, -32748,     60,    0,    0,    0, 0x1F, 0x00, { 14, 1, 133, 224 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area9_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    {   0,  24,   0, 0x00, 0 },
    {   1,  29,   3, 0x01, 0 },
    {   2,   5,  14, 0x0A, 0 },
    { 240,  24,   3, 0x21, 0 },
    { 241,  24,   3, 0x22, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x01FA3814 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA8BE0)),
    /* 0x01FA3814 */ TERRAIN(/*terrainData*/ 07_c6_area9_collision),
    /* 0x01FA3814 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x01FA3814 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_07_c6_area12_objects[] = {
    {  -1082,   3941,  -1224,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {    228,   6478,   9619,    0,    0,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    222,   6478,   7114,    0,  180,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {      0,   4770,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {  -1999,    750,   3587,    0,    0,    0, 0x1F, 0x00, { 36, 40, 128, 1 }, 0x1F001400 }, /* None */
    {  -1082,   4121,  -1224,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002998 }, /* Plays music track when touched (used along with penguin shortcut) */
    {   3573,   3660,  -4452,    0,    0,    0, 0x1F, 0x00, { 80, 81, 64, 1 }, 0x1F001400 }, /* None */
    {      4, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 1, 174, 80 }, 0x00401700 }, /* None */
    {     18, -32748,     10,    0,    0,    1, 0x1F, 0x00, { 14, 1, 174, 144 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_07_c6_area12_warps[] = {
    {  10,   6,   1, 0x0A, 0 },
    {   0,   7,  12, 0x00, 0 },
    {   1,   7,   7, 0x0A, 0 },
    {   2,   7,  12, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x01FA3864 */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xFA89A0)),
    /* 0x01FA3864 */ TERRAIN(/*terrainData*/ 07_c6_area12_collision),
    /* 0x01FA3864 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_105),
    /* 0x01FA3864 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

