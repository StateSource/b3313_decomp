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

#include "levels/31_S1/header.h"


/*
 * B3313 level script for RAINBOW CLOUDS (course id 31).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_31_s1_models[] = {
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
    {  250, 0x22,  0, 0xFF, 0x07001E90 },
    {  251, 0x22,  0, 0xFF, 0x07004630 },
    {  123, 0x22,  0, 0xFF, 0x07006230 },
    {  224, 0x22,  0, 0xFF, 0x07006DF0 },
    {  229, 0x22,  0, 0xFF, 0x07007D10 },
    {   71, 0x22,  0, 0xFF, 0x07008D40 },
    {  230, 0x22,  0, 0xFF, 0x07009890 },
    {  178, 0x22,  0, 0xFF, 0x0700B040 },
    {  126, 0x22,  0, 0xFF, 0x0700BE10 },
    {    7, 0x22,  0, 0xFF, 0x090084C0 },
    {   73, 0x22,  0, 0xFF, 0x0900BB50 },
    {    9, 0x22,  0, 0xFF, 0x0900CEF0 },
    {    3, 0x22,  0, 0xFF, 0x0900E240 },
    {    4, 0x22,  0, 0xFF, 0x0900F530 },
    {    8, 0x22,  0, 0xFF, 0x09010950 },
    {   96, 0x22,  0, 0xFF, 0x0901CB90 },
    {   85, 0x22,  0, 0xFF, 0x09021350 },
    {  227, 0x22,  0, 0xFF, 0x09021CF0 },
    {   65, 0x22,  0, 0xFF, 0x09027160 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area0_objects[] = {
    {  -5739,    818,   3691,    0,   89,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3932,   5249,  -7774,    0,    0,    0, 0x1F, 0x7A, { 8, 13, 0, 0 }, 0x13003E3C }, /* Star */
    {  -2029,    710,  -1327,    0,   47,    0, 0x1F, 0x08, { 0, 0, 0, 0 }, 0x130072B0 }, /* None */
    {  -5739,    141,   3691,    0,   89,    0, 0x1F, 0x00, { 30, 18, 0, 0 }, 0x1F001444 }, /* None */
    {   8457,   1502,  -9799,    0,    0,    0, 0x1F, 0x00, { 30, 0, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 6, 4, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area0_warps[] = {
    {  10,   9,  15, 0x00, 0 },
    {   0,  18,  10, 0x0A, 0 },
    { 240,  24,  15, 0x27, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_1[] = {
    /* 0x0367DC8C */ AREA(/*index*/ 0, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x682910)),
    /* 0x0367DC8C */ TERRAIN(/*terrainData*/ 31_s1_area0_collision),
    /* 0x0367DC8C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_45),
    /* 0x0367DC8C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area1_objects[] = {
    {  -3071,   3000,    700,    0,    7,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -3052,  -4607,     69,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004494 }, /* Treasure chest group (DDD) */
    {  -8803,      0,   8762,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  18901,      0,  -6305,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -2571,   -270,      0,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13002338 }, /* Sushi the shark */
    {  -2571,  -4270,      0,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13002338 }, /* Sushi the shark */
    {    -43,  -4270,      0,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {    768,  -4270,      0,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -4886,  -5000,    209,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -4393,  -5000,   1016,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3577,  -5000,   1765,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2838,  -5000,   1688,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2166,  -5000,   1549,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -4342,  -5000,  -1252,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3071,   -130,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {  -3071,  -4270,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {  -2571,  -2000,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {  -2571,  -3000,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {  13412,   -825,   3082,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  12681,   -825,   4223,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  11424,   -825,   3900,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  11035,   -825,   2546,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  12578,  -1665,   3211,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  11774,  -1665,   2012,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  12110,    571,   3002,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  12102,    571,   2513,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  12114,    571,   1014,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  12101,    571,    575,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  12110,    571,     88,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  12094,    850,   -704,    0,    0,    0, 0x1F, 0x7A, { 248, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -5975,   -630,    906,    0,  240,    0, 0x1F, 0x00, { 1, 0, 0, 0 }, 0x1F000500 }, /* None */
    {  -6108,    206,   1069,    0,    0,    0, 0x1F, 0x00, { 249, 0, 0, 0 }, 0x1F00147C }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 7, 0, 10 }, 0x1F00706C }, /* ai object */
    {  12126,    932,   1687,    0,    0,    0, 0x1F, 0x00, { 5, 1, 0, 0 }, 0x13007DF8 }, /* None */
    {  12123,    932,   1937,    0,    0,    0, 0x1F, 0x00, { 5, 1, 0, 0 }, 0x13007DF8 }, /* None */
    {  12132,    932,   1814,    0,    0,    0, 0x1F, 0x00, { 5, 1, 0, 0 }, 0x13007DF8 }, /* None */
    {  12124,    932,   1956,    0,    0,    0, 0x1F, 0x00, { 5, 1, 0, 0 }, 0x13007DF8 }, /* None */
    {  11607,  -3328,   -505,    0,    0,    0, 0x1F, 0x00, { 241, 0, 0, 0 }, 0x13003738 }, /* Manta Rings (In Water Levels only) */
    {  11607,  -2818,   -505,    0,    0,    0, 0x1F, 0x00, { 241, 0, 0, 0 }, 0x1F00147C }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area1_warps[] = {
    {  10,   9,  12, 0x00, 0 },
    {   0,  31,   1, 0x00, 0 },
    {   1,   4,   9, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x0367DC34 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x682B40)),
    /* 0x0367DC34 */ TERRAIN(/*terrainData*/ 31_s1_area1_collision),
    /* 0x0367DC34 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_74),
    /* 0x0367DC34 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area2_objects[] = {
    {     -9,  -2627,   2438,    0,  333,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   5321,   -599, -14282,    0,  342,    0, 0x1F, 0x7A, { 247, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 3, 0, 8 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area2_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    { 240,   9,   2, 0x0D, 0 },
    { 241,   9,   2, 0x0E, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x0367DA7C */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x683730)),
    /* 0x0367DA7C */ TERRAIN(/*terrainData*/ 31_s1_area2_collision),
    /* 0x0367DA7C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x0367DA7C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area3_objects[] = {
    {     -9,  -2627,   2438,    0,  333,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -3781,  -2464,  11742,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5865,  -2567,    617,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -986,   2059,  -4256,    0,   20,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2190,  -2765,   2924,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   3860,   5483,  -6576,    0,  342,    0, 0x1F, 0x7A, { 8, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   -223,   2068,  -5127,    0,   20,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -151,   2278,  -4963,    0,   20,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {    -91,   2488,  -4826,    0,   20,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {    -28,   2698,  -4658,    0,   20,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {     53,   2908,  -4498,    0,   20,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 3, 0, 8 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  26,   2, 0x0E, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_31_s1_area3_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x0367DAA4 */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x683620)),
    /* 0x0367DAA4 */ TERRAIN(/*terrainData*/ 31_s1_area3_collision),
    /* 0x0367DAA4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x0367DAA4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area4_objects[] = {
    {   -169,      0, -12742,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -295,      0,  -4564,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -144,      0,  -4564,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -317,      0,   7881,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -167,      0,   7883,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -403,    -51,  12406,    0,  186,    0, 0x1F, 0x00, { 30, 2, 1, 1 }, 0x13000780 }, /* Warp Hole */
    {   -403,    279,  12406,    0,  186,    0, 0x1F, 0x00, { 30, 1, 1, 5 }, 0x13000780 }, /* Warp Hole */
    {    -60,    -51,  12336,    0,  186,    0, 0x1F, 0x00, { 30, 3, 1, 4 }, 0x13000780 }, /* Warp Hole */
    {   -628,      0,   8873,    0,  147,    0, 0x1F, 0xFA, { 0, 113, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {    -60,    279,  12336,    0,  186,    0, 0x1F, 0x00, { 30, 4, 1, 2 }, 0x13000780 }, /* Warp Hole */
    {   -274,    519,  12316,    0,  186,    0, 0x1F, 0x00, { 30, 5, 1, 1 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {   -225,   -512,  10216,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   -225,   -512,  10216,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    {   2,  25,   5, 0x0A, 0 },
    {   1,   8,   0, 0x0A, 0 },
    {   3,  17,   2, 0x0A, 0 },
    {   4,  17,   2, 0x0B, 0 },
    {   5,  24,   5, 0x0A, 0 },
    {   6,  31,   4, 0x00, 0 },
    {   7,  31,   4, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_31_s1_area4_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x0367DACC */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x683500)),
    /* 0x0367DACC */ TERRAIN(/*terrainData*/ 31_s1_area4_collision),
    /* 0x0367DACC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x0367DACC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area5_objects[] = {
    {  12126,  -1316,  -6116,    0,  115,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {  15321,  -1316,  -2338,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  15472,  -1316,  -2339,    0,  180,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  10884,  -1316,  -7680,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  12913,  -1316,  -7328,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  13230,  -1316,  -6387,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  12838,  -1316,  -5375,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  10915,  -1316,  -4233,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  20028,  -1316,  -4532,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  18119,  -1316,  -5654,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  17642,  -1316,  -6353,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  18208,  -1316,  -7349,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  19817,  -1316,  -7536,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  16950,  -1316, -10851,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  16934,  -1316, -12840,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  16930,  -1316, -14502,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  16849,  -1316, -16154,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  13988,  -1316, -16261,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  13979,  -1316, -14482,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  13940,  -1316, -12750,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  13994,  -1316, -10908,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  17147,   -785,  -7612,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  18457,   -785,  -6337,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  16928,   -785, -10074,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  16851,   -785, -13806,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  13945,   -785, -13090,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  12164,   -785,  -7017,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  12433,   -785,  -3949,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  17533,   -544,  -8441,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {  11751,  -1316,  -6563,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  19019,  -1316,  -6351,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  18050,  -1316,  -9580,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  13659,  -1316, -10009,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  17304,  -1316, -13529,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  13960,  -1316, -13693,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  13923,  -1316, -15452,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  17011,  -1316, -15378,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  15323,  -1316, -18580,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  15475,  -1316, -18577,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  15577,  -1110, -23281,    0,    0,    0, 0x1F, 0x7A, { 8, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 8 }, 0x1F00706C }, /* ai object */
    {   9654,  -1316,  -3778,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   9654,  -1316,  -3778,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  10770,  -1316,  -5134,    0,  292,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13008374 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 120, 0, 131, 116 }, 0x1F001970 }, /* None */
    {  12126,  -1316,  -6116,    0,  115,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  12126,  -1316,  -6116,    0,  115,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,  14,   3, 0x20, 0 },
    {   1,  14,   3, 0x21, 0 },
    {   2,  31,   5, 0x00, 0 },
    {   3,  25,   5, 0x03, 0 },
    { 243,  10,  12, 0x0A, 0 },
    {   4,  31,   5, 0x00, 0 },
    {   5,  31,   5, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_31_s1_area5_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x0367DAF4 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x6833F0)),
    /* 0x0367DAF4 */ TERRAIN(/*terrainData*/ 31_s1_area5_collision),
    /* 0x0367DAF4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_27),
    /* 0x0367DAF4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area6_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003CA4 }, /* PlaySound loop (sand) */
    {  15373,   -690, -22975,    0,    0,    0, 0x1F, 0x55, { 0, 1, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {  15481,   -750, -20186,    0,    0,    0, 0x1F, 0x55, { 0, 2, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {  15407,   -690, -22256,    0,    0,    0, 0x1F, 0x55, { 0, 2, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {  15407,   -180, -22256,    0,    0,    0, 0x1F, 0x55, { 0, 2, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {  15323,  -1316, -18580,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  15475,  -1316, -18577,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  14477,  -1316, -18245,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  16779,      0, -24038,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  14477,   1234, -18245,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 130 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x0367DB1C */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x6832E0)),
    /* 0x0367DB1C */ TERRAIN(/*terrainData*/ 31_s1_area6_collision),
    /* 0x0367DB1C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x0367DB1C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area7_objects[] = {
    {    191,   -957,  -3422,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3883,  -1718,  -3909,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   5274,    444,   4016,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   2943,  -2300,  -2224,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1676,  -2120,  -2029,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1300,  -2120,    370,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1122,  -2120,   3246,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -3567,  -2120,   4008,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   7873,  -1718,  -1458,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   4396,  -1718,  -3730,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1122,  -2120,  -2450,    0,  284,    0, 0x1F, 0x60, { 0, 160, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   9024,  -1856,   1544,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1803,  -1856,   1769,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {    145,  -2120,  -1012,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -5746,  -1718,   6195,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1732,  -2285,    534,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    191,  -2007,  -3422,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5201,  -1718,  -4110,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -6603,  -1277,   2078,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1383,  -1208,   6843,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   4672,  -1452,   1251,    0,  270,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    988,  -1854,   4685,    0,  270,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1900,  -1912,  -5046,    0,  270,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3693,  -1099,   2678,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   5274,    444,   4016,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   9074,    680,   4457,    0,    0,    0, 0x1F, 0x7A, { 5, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {   9576,  -1856,   3198,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  10547,  -1718,   7246,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3910,   -881,   7259,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   6319,  -1718,   2238,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3465,  -1899,   -318,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -7049,  -1054,   3643,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4235,  -1718,  -6457,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   7241,   -817,  -5863,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -7049,  -1054,   3643,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3510,  -2300,  -2360,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   7262,  -1369,  -3598,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   6901,    831,   2958,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -5179,   -525,   7295,    0,    0,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  -1582,  -2120,  -1217,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1576,  -2120,  -3885,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1166,  -2120,    537,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1746,  -2285,   3242,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4167,  -1718,   5245,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6551,  -1718,   6727,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6904,  -1277,   1980,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6527,  -1535,    -49,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2747,  -1718,  -5854,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5514,  -1718,  -3846,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5517,  -1718,  -1166,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   7618,  -1718,  -1103,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   7283,  -1718,   2519,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   9123,  -1856,    465,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   9123,  -1856,   2887,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   7339,  -1718,   3759,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -288,  -1718,  -6358,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1194,  -2285,   1876,    0,    0,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {   3434,  -2300,  -2585,    0,    0,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {   8608,  -1856,   1972,    0,    0,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -1631,  -2120,  -3179,    0,    0,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {   8516,  -1718,   -928,    0,  313,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 8 }, 0x1F00706C }, /* ai object */
    {  -2757,  -2285,   1048,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2757,  -2285,   1048,    0,    0,    0, 0x1F, 0x00, { 1, 1, 1, 0 }, 0x004052F4 }, /* None */
    {  -2757,  -2285,   1048,    0,  359,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2757,  -2285,   1048,    0,  359,    0, 0x1F, 0x00, { 30, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   -852,  -2285,    985,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -852,  -2285,    985,    0,    0,    0, 0x1F, 0x00, { 1, 1, 1, 0 }, 0x004052F4 }, /* None */
    {   -852,  -2285,    985,    0,  359,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -852,  -2285,    985,    0,  359,    0, 0x1F, 0x00, { 30, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   2953,  -2300,  -2941,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2953,  -2300,  -2941,    0,    0,    0, 0x1F, 0x00, { 1, 1, 1, 0 }, 0x004052F4 }, /* None */
    {   2953,  -2300,  -2941,    0,  359,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2953,  -2300,  -2941,    0,  359,    0, 0x1F, 0x00, { 30, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   4258,  -2300,  -2138,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4258,  -2300,  -2138,    0,    0,    0, 0x1F, 0x00, { 1, 1, 1, 0 }, 0x004052F4 }, /* None */
    {   4258,  -2300,  -2138,    0,  359,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   4258,  -2300,  -2138,    0,  359,    0, 0x1F, 0x00, { 30, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   9701,  -1856,   1592,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   9701,  -1856,   1592,    0,    0,    0, 0x1F, 0x00, { 1, 1, 1, 0 }, 0x004052F4 }, /* None */
    {   9701,  -1856,   1592,    0,  359,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   9701,  -1856,   1592,    0,  359,    0, 0x1F, 0x00, { 30, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3417,   -679,   1806,    0,    0,    0, 0x1F, 0x00, { 7, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x0367DB44 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x6831D0)),
    /* 0x0367DB44 */ TERRAIN(/*terrainData*/ 31_s1_area7_collision),
    /* 0x0367DB44 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_104),
    /* 0x0367DB44 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area8_objects[] = {
    { -12487,   5241,   -339,    0,  258,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    { -20138,   -350,   9949,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  21685,   -350, -15266,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  13923,  -1530,   3429,    0,    7,    0, 0x1F, 0x07, { 0, 0, 0, 0 }, 0x13006508 }, /* None */
    {  13477,     47,   9749,    0,    0,    0, 0x1F, 0x00, { 246, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {  12925,    437,   3389,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14089,    437,   1550,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  13207,    437,   1665,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  13306,    -73,   5233,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14191,    -73,   5128,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  18424,   -163,   4290,    0,  359,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {  17938,   -364,   1909,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  17752,   -364,   1908,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  17562,   -364,   1907,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  17370,   -364,   1905,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  17184,   -364,   1904,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  16994,   -364,   1903,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  16210,   -364,   1891,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  16794,   -364,   1899,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  16994,   -364,   1903,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  16596,   -364,   1896,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  16396,   -364,   1892,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  16013,   -175,   1894,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  15824,   -175,   1897,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  15643,   -175,   1901,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 10 }, 0x1F00706C }, /* ai object */
    {  12925,    437,   3389,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  14089,    437,   1550,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  13207,    437,   1665,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  13306,    -73,   5233,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  14191,    -73,   5128,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {     28, -32748,      6,    0,    0,    0, 0x1F, 0x00, { 14, 0, 168, 208 }, 0x00401700 }, /* None */
    {     19, -32748,      6,    0,    0,    0, 0x1F, 0x00, { 14, 0, 252, 160 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area8_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x0367DCB4 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x6827F0)),
    /* 0x0367DCB4 */ TERRAIN(/*terrainData*/ 31_s1_area8_collision),
    /* 0x0367DCB4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_73),
    /* 0x0367DCB4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area9_objects[] = {
    {  -1154,   2165,   8208,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130053C4 }, /* Finishing Line Check */
    {  -1136,    695,   6115,    0,    0,    0, 0x1F, 0xB3, { 0, 10, 0, 0 }, 0x130067D4 }, /* None */
    {  -1156,    695,   4768,    0,    0,    0, 0x1F, 0xB3, { 0, 10, 0, 0 }, 0x130067D4 }, /* None */
    {  -1157,    134,   1256,    0,    0,    0, 0x1F, 0xB3, { 0, 10, 0, 0 }, 0x130067D4 }, /* None */
    {  -1163,   -256,  -6633,    0,    0,    0, 0x1F, 0xB3, { 0, 10, 0, 0 }, 0x130067D4 }, /* None */
    {  -1149,    801,   3589,    0,  180,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {  -1149,    927,   3661,    0,    0,    0, 0x1F, 0x49, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {  -1120,    299,   -654,    0,  180,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {  -1120,    425,   -582,    0,    0,    0, 0x1F, 0x49, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {  -1150,    299,  -3599,    0,  180,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {  -1150,    425,  -3527,    0,    0,    0, 0x1F, 0x49, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {  -1139,    864,   2113,   90,    0,    0, 0x1F, 0xB3, { 0, 10, 0, 0 }, 0x130067D4 }, /* None */
    {  -1149,    864,    378,   90,    0,    0, 0x1F, 0xB3, { 0, 10, 0, 0 }, 0x130067D4 }, /* None */
    {  -1140,    864,  -1739,   90,    0,    0, 0x1F, 0xB3, { 0, 10, 0, 0 }, 0x130067D4 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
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
    {  -1149,    526,  -9928,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -2059,    -36,   2102,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  -2059,     -3,   2102,    0,   90,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x1300518C }, /* Fire Spewer */
    {  -2059,    -36,  -2204,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  -2059,     -3,  -2204,    0,   90,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x1300518C }, /* Fire Spewer */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    {   0,  31,   9, 0x00, 0 },
    {   1,  33,  12, 0x0A, 0 },
    { 240,   6,   8, 0x28, 0 },
    { 241,   6,   8, 0x29, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x0367DB6C */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x6830C0)),
    /* 0x0367DB6C */ TERRAIN(/*terrainData*/ 31_s1_area9_collision),
    /* 0x0367DB6C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_106),
    /* 0x0367DB6C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area10_objects[] = {
    {  -2125,   2594,   5331,    0,   80,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -5030,   2291,    632,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -3619,   2953,   1008,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -6565,   3386,   6953,    0,   60,    0, 0x1F, 0x00, { 214, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {  -3235,    915,   8714,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -9325,   2743,   9899,    0,   45,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -6775,   1601,   7094,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -6870,   2380,    216,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -4642,    741,   2782,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -3235,    915,   8714,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -4642,    741,   2782,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -6870,   2380,    216,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -6775,   1601,   7094,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -9325,   2743,   9899,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 8 }, 0x1F00706C }, /* ai object */
    {  -3942,   1666,   7652,    0,  198,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -4058,   1613,   7338,    0,  201,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -3597,   1939,   8101,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -8553,   2353,   4540,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x13007B24 }, /* None */
    {  -5816,   1658,   4759,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -5264,   2228,   7853,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -9330,   2283,   9903,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007278 }, /* None */
    {  -7892,   2283,   2246,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007278 }, /* None */
    {  -7213,   3155,   8803,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -9177,   3508,   9184,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -6522,   3215,   6967,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4974,   1166,   2288,    0,   64,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -4004,   1251,   6963,    0,  241,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -7542,   2013,   7157,    0,    0,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 48, 0, 0, 0 }, 0x0040388C }, /* None */
    {  -5423,   2386,  10523,    0,  160,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -7512,   1638,   7982,  310,   92,  339, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -5641,   2877,  11699,    0,  163,    0, 0x1F, 0x89, { 0, 5, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -9332,   2283,   3786,    0,   73,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007278 }, /* None */
    {  -5216,   2386,  10084,    0,  170,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F007000 }, /* None */
    {  -7687,   2050,    101,    0,   84,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -7896,   2283,   5311,    0,    0,    0, 0x1F, 0x04, { 0, 0, 10, 0 }, 0x13007278 }, /* None */
    {  -6023,   2412,  11952,    0,  191,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -4033,   2510,  12036,    0,  254,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -2154,   2283,   2248,    0,  214,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007278 }, /* None */
    {  -6802,   2050,    418,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {  -5770,     80,   7018,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300213C }, /* Group of 20 fish */
    {  -8794,     80,  11656,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300213C }, /* Group of 20 fish */
    {  -6324,   2050,    322,    0,    0,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {  -4200,   2552,    748,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -2841,   3044,    990,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -2162,   2796,   2211,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -7090,   2850,   6450,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4081,   1476,   9620,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3369,   2548,  12161,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -9303,   2822,   3821,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3267,    800,   7147,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -5512,   1008,   8754,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -5954,   2833,   6666,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -8993,   2981,  11527,    0,    0,    0, 0x1F, 0x00, { 215, 0, 1, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  -2680,   1290,   7781,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -5603,   1964,    487,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {      6, -32748,      8,    0,    0,    0, 0x1F, 0x00, { 14, 0, 103, 128 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area10_warps[] = {
    {  10,   9,  10, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x0367DC0C */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x682C50)),
    /* 0x0367DC0C */ TERRAIN(/*terrainData*/ 31_s1_area10_collision),
    /* 0x0367DC0C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x0367DC0C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area11_objects[] = {
    {   1440,    450,   -745,    0,  138,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {     -9,      0,  -1648,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   1193,      0,  -7059,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   4573,      0, -10228,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   4292,      0,   -309,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   6547,      0,  -3568,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   1849,   1258,  -2380,    0,    0,    0, 0x1F, 0x00, { 245, 0, 0, 0 }, 0x1F0014D0 }, /* None */
    {   7343,   3657,  -1813,    0,    0,    0, 0x1F, 0x7A, { 244, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 10 }, 0x1F00706C }, /* ai object */
    {    -56,      0,  -2969,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4172,    313,  -7563,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3647,      0,  -8219,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4301,      0,  -6456,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   6934,    313,  -9236,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   7368,      0,  -7492,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3451,      0,  -5268,    0,    0,    2, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   5388,      0, -10162,    0,    0,    2, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   7512,      0, -10131,    0,    0,    2, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   6393,      0,  -6349,    0,    0,    2, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   7854,      0,  -3475,    0,    0,    2, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   4759,      0,   -477,    0,    0,    2, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   -489,      0,  -4663,    0,    0,    2, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   7116,      0,   -458,    0,    0,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   7457,    533,  -4626,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   6203,    136,  -4564,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5294,      0,  -3148,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   7343,   3227,  -1813,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4172,   -686,  -7563,    0,    0,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1585,      0,  -8986,    0,    0,    0, 0x00, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3014,      0,  -2203,    0,   45,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area11_warps[] = {
    {  10,   9,  11, 0x00, 0 },
    { 240,   5,  12, 0x0B, 0 },
    { 241,   5,  12, 0x0C, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x0367DB94 */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x682FB0)),
    /* 0x0367DB94 */ TERRAIN(/*terrainData*/ 31_s1_area11_collision),
    /* 0x0367DB94 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x0367DB94 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area12_objects[] = {
    {  -1396,   4446,  -1209,    0,  205,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   4136,   2599,  11727,    0,  288,    0, 0x1F, 0x7A, { 242, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {   -195,  -2048,   1888,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -485,  -2138,   1084,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   1024,   2304,  12760,    0,  288,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1386,   2302,  12640,    0,  288,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2231,  -3490,  -2169,    0,    0,    0, 0x1F, 0x00, { 243, 0, 0, 0 }, 0x13004470 }, /* Treasure chest group (JRB) */
    {      0,   -357,      0,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13002338 }, /* Sushi the shark */
    {   -980,  -2044,  -2309,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {  -1396,  -2859,    239,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   1611,    305,  12023,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300214C }, /* Group of 5 fish */
    {   -664,  -2823,   -841,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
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
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   3182,   2295,  12037,    0,  288,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1045,   -149,  -1221,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {  -1829,  -1979,  -1599,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {    380,  -3004,  -1476,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -326,  -3004,  -2829,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1954,  -3004,  -2906,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3022,  -3004,  -1448,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2370,  -3004,   -206,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -736,  -3004,    117,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {     71,  -3004,   -570,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2466,   1440,  12207,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1579,  -1312,   8613,    0,  288,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    824,    682,  13768,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -469,   1072,  14017,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -1053,   1282,  13709,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -1603,   1372,  13135,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {    362,   1012,  12961,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   2833,   2296,  12154,    0,  288,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3531,   2294,  11921,    0,  288,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {      0,  -2288,      0,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13002338 }, /* Sushi the shark */
    {    421,   1668,  -4402,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1404,   4441,  -1212,    0,  203,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002AF0 }, /* Sparkles (power-ups) */
    {  -1404,   4771,  -1212,    0,  203,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002AF0 }, /* Sparkles (power-ups) */
    {  -3717,    781,  -3090,    0,  203,    0, 0x1F, 0x00, { 1, 0, 0, 0 }, 0x1F000500 }, /* None */
    {  -1404,   4651,  -1212,    0,  203,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002AF0 }, /* Sparkles (power-ups) */
    {  -1404,   4441,  -1212,    0,  203,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002AF0 }, /* Sparkles (power-ups) */
    {  -1404,   4351,  -1212,    0,  203,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002AF0 }, /* Sparkles (power-ups) */
    {  -1404,   4201,  -1212,    0,  203,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002AF0 }, /* Sparkles (power-ups) */
    {  -1404,   4111,  -1212,    0,  203,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002AF0 }, /* Sparkles (power-ups) */
    {  -1404,   4531,  -1212,    0,  203,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002AF0 }, /* Sparkles (power-ups) */
    {  -1222,   1416,  -1212,    0,  205,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {  -2245,   1416,  -1774,    0,  205,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {    212,  -3004,  -2248,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1125,  -3004,  -3118,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2666,  -3004,  -2350,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2815,  -3004,   -670,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1727,  -3004,    114,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1343,   1402,  14103,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -1153,    442,  13950,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -876,   1102,  13086,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -9090,   1720,  -4587,    0,   23,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  15198,   1720,  16113,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 2, 7, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area12_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x0367DC60 */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x682A30)),
    /* 0x0367DC60 */ TERRAIN(/*terrainData*/ 31_s1_area12_collision),
    /* 0x0367DC60 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_74),
    /* 0x0367DC60 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area13_objects[] = {
    {   4888,    884,   1684,    0,  264,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {      0,   1110,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {  -1225,    884,  -1278,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    166,    884,  -1278,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    679,    884,    -19,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1479,    884,     81,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1455,    884,   1279,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2075,    884,    919,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4313,    884,   1048,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4190,    884,   2257,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3895,   1019,   1350,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   2015,   1019,   1434,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   -549,   1019,    329,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {    156,   1019,   -603,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   2039,    362,    150,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {   2903,    536,   2602,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {   -610,    884,  -1878,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -468,    884,  -1878,    0,  180,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -494,    897,   1776,    0,    0,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   2271,   -436,  -5510,    0,  270,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   3139,      0,   1592,    0,    0,    0, 0x1F, 0x00, { 50, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -561,   5580,  -2936,    0,    0,    0, 0x1F, 0xB2, { 222, 0, 0, 0 }, 0x13007EC8 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 120, 0, 126, 200 }, 0x1F001970 }, /* None */
    {     -4,   4133,  -2983,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -1132,   4583,  -2938,    0,    0,    0, 0x01, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -881,   4853,  -2677,    0,    0,    0, 0x01, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -453,   5093,  -2661,    0,    0,    0, 0x01, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -975,   4253,  -3229,    0,    0,    0, 0x01, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -565,   4133,  -3486,    0,    0,    0, 0x01, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area13_warps[] = {
    {  10,   9,  13, 0x00, 0 },
    { 243,  26,  10, 0x01, 0 },
    {   0,  31,  13, 0x00, 0 },
    {   1,   6,   8, 0x1D, 0 },
    {   2,   6,   8, 0x1E, 0 },
    {   3,  26,   8, 0x02, 0 },
    {   4,  14,   3, 0x0A, 0 },
    {   5,  31,  13, 0x00, 0 },
    { 240,  31,  13, 0x05, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x0367DBBC */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x682E90)),
    /* 0x0367DBBC */ TERRAIN(/*terrainData*/ 31_s1_area13_collision),
    /* 0x0367DBBC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x0367DBBC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_31_s1_area14_objects[] = {
    {    -65,   1854,  11130,    0,   90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   5071,    988,   8754,    0,    0,    0, 0x1F, 0x04, { 0, 10, 0, 0 }, 0x13007278 }, /* None */
    {  -1422,    988,   1484,    0,    0,    0, 0x1F, 0x04, { 0, 10, 0, 0 }, 0x13007278 }, /* None */
    {   1801,    988,     52,    0,    0,    0, 0x1F, 0x04, { 0, 10, 0, 0 }, 0x13007278 }, /* None */
    {  -4452,   1274,    375,    0,    0,    0, 0x1F, 0x1B, { 0, 10, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   8647,   1274,   1390,    0,    0,    0, 0x1F, 0x1B, { 0, 10, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   7384,   1274,   9557,    0,    0,    0, 0x1F, 0x1B, { 0, 10, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1663,   1274,   4158,    0,    0,    0, 0x1F, 0x03, { 0, 0, 1, 0 }, 0x13007240 }, /* None */
    {  -1508,      0,  -1553,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   3182,      0,   9918,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   -814,   1439,   8484,    0,   90,    0, 0x1F, 0x08, { 0, 0, 0, 0 }, 0x130072B0 }, /* None */
    {   5047,   1578,  11105,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   5047,   1284,  11105,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,   1764,      0,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   4664,   1764,  -2254,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   7049,   1764,    764,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   7110,   1764,   7408,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   -163,   1764,   9848,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  -3078,   1764,   6054,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  -3074,   1764,  -1520,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   2677,  -4116,   1512,    0,    0,    0, 0x1F, 0x54, { 3, 0, 0, 0 }, 0x13004370 }, /* Manta Ray */
    {   2113,  -1236,  -1961,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13002338 }, /* Sushi the shark */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {  -1978,      0,  10610,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {   1992,      0,    -29,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {   6215,   1723,   7021,    0,   90,    0, 0x1F, 0x97, { 0, 10, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   6215,   1723,   7021,    0,   90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   8199,   1253,   7278,    0,   90,    0, 0x1F, 0x97, { 0, 10, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   5539,   1234,    242,    0,   90,    0, 0x1F, 0x97, { 0, 10, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   5539,   1234,    242,    0,   90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   8199,   1253,   7278,    0,   90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -4127,   1731,  -2900,    0,   90,    0, 0x1F, 0x97, { 0, 10, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -4127,   1731,  -2900,    0,   90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   8060,   1230,  -3007,    0,   90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   8060,   1230,  -3007,    0,   90,    0, 0x1F, 0x97, { 0, 10, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1924,   1694,   3802,    0,    0,    0, 0x1F, 0x00, { 1, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {   6215,   1723,   7021,    0,  196,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8199,   1253,   7278,    0,  193,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5539,   1234,    242,    0,  219,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4127,   1731,  -2900,    0,  135,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8060,   1230,  -3007,    0,  223,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    364,   1694,  -1489,    0,    0,    0, 0x1F, 0x7A, { 0, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   6610,   1439,   4172,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   7378,   1439,   4814,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   7988,   1439,   4195,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   7511,   1589,   4451,    0,    0,    0, 0x1F, 0x00, { 213, 0, 5, 40 }, 0x1F001898 }, /* TOP star spawn bhv killed */
    {  -2723,   1439,   2228,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -2723,   1439,   2228,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1506,   1439,   8530,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {      0,  -6208,      0,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {   5354,  -6208,   5643,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {   6106,  -6208,   9971,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {    992,  -6208,   9603,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {  -2406,  -6208,    387,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {  -4085,   1635,   7781,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1989,  -6837,   3463,    0,    0,    0, 0x1F, 0x7A, { 2, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {      0,  -1590,      0,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   1029,  -1590,   2079,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -403,  -1590,   4124,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   1300,  -1590,   7841,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   3426,  -1590,  10730,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -682,  -1590,  10217,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -3250,  -1590,   9693,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -3869,  -1590,   5732,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -2394,  -1590,   7268,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -2394,  -3570,   7268,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   2011,  -3570,   5559,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   4462,  -3570,   4741,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   6013,  -3570,   1277,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   5397,  -4560,   2673,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -3065,   1439,   8331,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 10 }, 0x1F00706C }, /* ai object */
    {   4206,  -6208,    562,    0,    0,    0, 0x1F, 0xC0, { 4, 0, 0, 0 }, 0x004038A0 }, /* None */
    {   4206,  -6028,    562,    0,    0,    0, 0x00, 0x00, { 30, 153, 0, 0 }, 0x1F001444 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_31_s1_area14_warps[] = {
    {  10,   9,  14, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x0367DBE4 */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x682D70)),
    /* 0x0367DBE4 */ TERRAIN(/*terrainData*/ 31_s1_area14_collision),
    /* 0x0367DBE4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_123),
    /* 0x0367DBE4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

