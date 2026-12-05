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

#include "levels/17_B1/header.h"


/*
 * B3313 level script for BOWSER FIRST COURSE (course id 17).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_17_b1_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D000358 },
    {  103, 0x22,  0, 0xFF, 0x0D000480 },
    {  104, 0x22,  0, 0xFF, 0x0D000214 },
    {  191, 0x22,  0, 0xFF, 0x0D0000D0 },
    {  101, 0x22,  0, 0xFF, 0x0D0005D0 },
    {  102, 0x22,  0, 0xFF, 0x0D0005EC },
    {  106, 0x22,  0, 0xFF, 0x0D000000 },
    {  107, 0x22,  0, 0xFF, 0x0D0000B8 },
    {   84, 0x22,  0, 0xFF, 0x0C0001BC },
    {   85, 0x22,  0, 0xFF, 0x0C000290 },
    {   86, 0x22,  0, 0xFF, 0x0C000328 },
    {   87, 0x22,  0, 0xFF, 0x0C000030 },
    {   88, 0x22,  0, 0xFF, 0x0500C778 },
    {   89, 0x22,  0, 0xFF, 0x0C000000 },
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
    {    7, 0x22,  0, 0xFF, 0x090084E0 },
    {    3, 0x22,  0, 0xFF, 0x0900CCF0 },
    {    4, 0x22,  0, 0xFF, 0x0900E0B0 },
    {  252, 0x22,  0, 0xFF, 0x0900EC70 },
    {  253, 0x22,  0, 0xFF, 0x0901A0B0 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area1_objects[] = {
    {  -8501,  -4418,   9101,    0,   90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -2448,   2149,   -358,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {  -4481,  -4347,   8292,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    874,  -4442,   6008,    0,    0,    0, 0x1F, 0x68, { 0, 1, 0, 0 }, 0x13004580 }, /* Koopa */
    {   -644,  -3897,   8660,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130045D0 }, /* Koopa Flag (Only in Levels with Koopas) */
    {   3180,   3690,  -3009,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   8160,  -3447,   6461,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -1750,  -3601,   5958,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x13004918 }, /* Lakitu (throws Spinies) */
    {  -8695,  -3601,   9814,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x13004918 }, /* Lakitu (throws Spinies) */
    {  -6741,  -4418,   7105,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -5380,   -387,  -2556,    0,    0,    0, 0x1F, 0x00, { 20, 11, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   5520,  -2597,   4058,    0,   35,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {   5801,  -2297,   3900,    0,   35,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {   6046,  -2006,   3733,    0,   35,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {   3821,  -1296,   4345,    0,   35,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1577,   2353,   1187,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1187,   2353,   1171,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8464,  -4264,   9009,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   3180,   3690,  -3009,    0,    0,    0, 0x1F, 0x7A, { 1, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   -644,  -3141,   8660,    0,    0,    0, 0x1F, 0x7A, { 2, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {  -3118,    727,  -1636,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   4487,  -1296,   3833,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8599,  -4244,   9371,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   9013,  -3897,   2020,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8527,  -2597,  -6976,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1769,  -2650,   1602,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3037,  -1296,   2039,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3664,   -816,   3027,    0,    0,    0, 0x1F, 0x00, { 3, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {   4487,  -1296,   3833,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   9013,  -3897,   2020,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8527,  -2597,  -6976,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5577,  -2597,   4812,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {   4114,  -1296,   4224,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {   8113,  -3897,   6759,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {  -5171,  -1296,   3374,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 8 }, 0x1F00706C }, /* ai object */
    {     16,   3917,  -1770,    0,    0,    0, 0x1F, 0x00, { 40, 9, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -6146,   -632,  -5436,    0,    0,    0, 0x1F, 0x16, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -6088,   -530,  -2516,    0,  270,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {  -5380,    -87,  -2556,    0,    0,    0, 0x1F, 0x00, { 20, 11, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -7818,  -4628,  -1772,    0,    0,    0, 0x1F, 0x59, { 0, 0, 0, 0 }, 0x130055DC }, /* Bubba */
    {   1548,  -4628,  10401,    0,    0,    0, 0x1F, 0x59, { 0, 0, 0, 0 }, 0x130055DC }, /* Bubba */
    {  -7932,  -4418,   7722,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {   -147,  -2626,   1548,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -127,  -3784,   6189,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -6185,  -1009,  -1233,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    503,   2351,   1056,    0,   88,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {     35, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 0, 131, 32 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area1_warps[] = {
    {  10,  12,   1, 0x0A, 0 },
    {  12,   9,   1, 0x0B, 0 },
    {  13,   9,   1, 0x0E, 0 },
    {  14,   9,   1, 0x0D, 0 },
    {   1,  17,   9, 0x01, 0 },
    {   2,   9,   1, 0x0A, 0 },
    {   3,   9,   1, 0x0A, 0 },
    {   4,   9,   1, 0x0A, 0 },
    {   5,   9,   1, 0x0A, 0 },
    {   6,   9,   1, 0x0A, 0 },
    {   7,   5,   4, 0x0B, 0 },
    {   8,  20,   2, 0x0A, 0 },
    {   9,  17,  12, 0x0A, 0 },
    {  11,  17,  12, 0x14, 0 },
    {   0,  17,   1, 0x00, 0 },
    {  15,  17,   1, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x049A0C44 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A67B0)),
    /* 0x049A0C44 */ TERRAIN(/*terrainData*/ 17_b1_area1_collision),
    /* 0x049A0C44 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x049A0C44 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area2_objects[] = {
    {  14698,    292, -22116,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    797,      0,  -1489,    0,  182,    0, 0x1F, 0xFC, { 0, 4, 0, 0 }, 0x13007774 }, /* None */
    { -10291,    382,   -888,    0,  181,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  12601,    292, -13829,    0,  272,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -4732,    142, -17245,    0,  182,    0, 0x1F, 0xFC, { 0, 4, 0, 0 }, 0x130059B8 }, /* None */
    {  13152,      0, -14342,    0,  357,    0, 0x1F, 0xFB, { 0, 127, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  14128,    -98, -22526,    0,   71,    0, 0x1F, 0xFB, { 0, 127, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    { -10063,    142,  -1535,    0,  337,    0, 0x00, 0xFB, { 0, 127, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -4811,    142, -17256,    0,   91,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x007F8130 }, /* None */
    {    797,    142,  -1554,    0,  183,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x007F8130 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 6, 0, 130 }, 0x1F00706C }, /* ai object */
    {    797,      0,  -1489,    0,    0,    0, 0x1F, 0x00, { 50, 7, 3, 0 }, 0x1F001660 }, /* None */
    {  -4732,    142, -17245,    0,    0,    0, 0x1F, 0x00, { 50, 7, 3, 0 }, 0x1F001660 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area2_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    {   0,  17,   2, 0x00, 0 },
    {   1,  23,   3, 0x0C, 0 },
    {   2,  17,   2, 0x00, 0 },
    {  11,  17,   2, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  31,   4, 0x07, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_17_b1_area2_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x049A0C1C */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A68D0)),
    /* 0x049A0C1C */ TERRAIN(/*terrainData*/ 17_b1_area2_collision),
    /* 0x049A0C1C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_10),
    /* 0x049A0C1C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area3_objects[] = {
    {   2856,   4084,  12099,    0,  213,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -6699,   2510,  17480,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   8561,   2510, -17613,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2653,    837,  -5770,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    563,   2707,   7921,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1092,   2914,  12802,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -262,   2914,  15114,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    130,   2707,   1556,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   3173,   2707, -12320,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   3173,   2707, -12320,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5995,  -4727, -13372,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -237,      0,   1186,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -201,      0,  -3192,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1969,  -4727,  -6718,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2600,  -4727,  -6707,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -282,   2994,  -1864,    0,    0,    0, 0x1F, 0x00, { 7, 0, 0, 0 }, 0x13003EE4 }, /* Star (Bowser Red Coins) */
    {    183,   2707,  -6367,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1694,  -2338, -12333,    0,    0,    0, 0x1F, 0x7A, { 6, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 7, 0, 10 }, 0x1F00706C }, /* ai object */
    {   2391,  -5998, -13539,    0,    0,    0, 0x1F, 0x07, { 0, 0, 0, 0 }, 0x130063F8 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1363,     21,  -1059,    1,    0,  280, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006B88 }, /* None */
    {   7288,  -2979, -15909,    0,    0,    0, 0x1F, 0x00, { 160, 0, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    516,   2557,   3689,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006BDC }, /* None */
    {    145,   2557,   1433,    0,  329,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006BDC }, /* None */
    {   1375,   2557,  -5109,    0,  289,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006BDC }, /* None */
    {   3211,  -4500, -14920,    0,    0,    0, 0x1F, 0x00, { 50, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      4, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 0, 188, 16 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    {   0,  15,   8, 0x0A, 0 },
    {   1,  29,   4, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x049A0C6C */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A6690)),
    /* 0x049A0C6C */ TERRAIN(/*terrainData*/ 17_b1_area3_collision),
    /* 0x049A0C6C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_38),
    /* 0x049A0C6C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area4_objects[] = {
    {    121,      0,    -20,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {   2469,      0,    -40,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {  -3721,      0,    -72,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {  -3721,      0,  -2595,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   2462,      0,   1689,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {     47,      0,  -1355,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   3721,      0,   -188,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  -2807,      0,  -1364,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  -1945,      0,    678,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {     89,      0,  -4345,    0,  182,    0, 0x1F, 0xFC, { 0, 4, 0, 0 }, 0x130059B8 }, /* None */
    {     59,      0,  -4694,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x007F8130 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 119, 90, 0, 0 }, 0x1F001488 }, /* music mangler */
    {     42,      0,  -3775,    0,    0,    0, 0x1F, 0x00, { 1, 10, 10, 0 }, 0x004038C8 }, /* None */
    {     46,      0,  -3040,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {     17,      0,  -4142,    0,    0,    0, 0x1F, 0x00, { 20, 7, 3, 0 }, 0x1F001660 }, /* None */
    {    129,      0,    564,    0,  178,    0, 0x1F, 0xFB, { 0, 127, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x049A0DFC */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A5BC0)),
    /* 0x049A0DFC */ TERRAIN(/*terrainData*/ 17_b1_area4_collision),
    /* 0x049A0DFC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_42),
    /* 0x049A0DFC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area5_objects[] = {
    {   2293,      0,  13717,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 2 }, 0x1F00706C }, /* ai object */
    {   2302,      0,   7762,    0,    0,    0, 0x1F, 0x00, { 200, 5, 3, 0 }, 0x1F001660 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_17_b1_area5_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x049A0C94 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A6580)),
    /* 0x049A0C94 */ TERRAIN(/*terrainData*/ 17_b1_area5_collision),
    /* 0x049A0C94 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x049A0C94 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area6_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   8760,      0, -18270,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {   5610,      0,   1342,    0,  337,    0, 0x1F, 0xFD, { 0, 0, 1, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {    603,      0,  -4945,    0,  337,    0, 0x1F, 0xFD, { 0, 0, 1, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {   3817,      0,  -9882,    0,  337,    0, 0x1F, 0xFD, { 0, 0, 1, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {   3705,      0,  -4656,    0,  257,    0, 0x1F, 0xFD, { 0, 2, 1, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {   1050,      0,   1085,    0,   90,    0, 0x1F, 0xFD, { 0, 0, 1, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {   4278,      0,    955,    0,  257,    0, 0x1F, 0xFD, { 0, 2, 1, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003CA4 }, /* PlaySound loop (sand) */
    {   2320,    480, -12470,    0,    0,    0, 0x1F, 0x7A, { 187, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 8 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x049A0CBC */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A6470)),
    /* 0x049A0CBC */ TERRAIN(/*terrainData*/ 17_b1_area6_collision),
    /* 0x049A0CBC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x049A0CBC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area7_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -3117,    142, -19736,    0,  254,    0, 0x1F, 0xFD, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 130 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x049A0CE4 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A6360)),
    /* 0x049A0CE4 */ TERRAIN(/*terrainData*/ 17_b1_area7_collision),
    /* 0x049A0CE4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x049A0CE4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area8_objects[] = {
    {     16,     -5,  -3118,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   -121,    208,   7193,    0,    0,    0, 0x1F, 0x00, { 0, 0, 2, 0 }, 0x1300407C }, /* 1-up mushroom */
    {   -121,    208,   7193,    0,    0,    0, 0x1F, 0xFD, { 0, 0, 0, 0 }, 0x1300775C }, /* None */
    {   -105,    208,   6774,    0,    0,    0, 0x1F, 0x00, { 0, 20, 0, 0 }, 0x007F8130 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 130 }, 0x1F00706C }, /* ai object */
    {   -355,     -5,  -2815,    0,  120,    0, 0x1F, 0xFB, { 0, 127, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area8_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x049A0DD4 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A5CD0)),
    /* 0x049A0DD4 */ TERRAIN(/*terrainData*/ 17_b1_area8_collision),
    /* 0x049A0DD4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x049A0DD4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area9_objects[] = {
    {  -5261,  -2209,   7346,    0,  270,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -4054,   -670,  -4606,    0,    0,    0, 0x1F, 0x16, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -3985,  -2209,  -7713,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -9582,  -3576,   8076,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -5652,  -3583,   9530,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   6978,  -3583,   4590,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -5654,  -3314,   5875,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -6307,  -3314,   6546,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 10 }, 0x1F00706C }, /* ai object */
    {   -455,  -2923,   6471,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {  -1922,   -972,   3765,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   6860,  -1948,  -2744,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1935,   -972,   2388,    0,    0,    0, 0x1F, 0x68, { 0, 0, 0, 0 }, 0x13004580 }, /* Koopa */
    {  -6416,  -2435,  -3239,    0,    0,    0, 0x1F, 0x64, { 0, 1, 0, 0 }, 0x13005120 }, /* Piranha Plant (THI, Sizeable) */
    {  -6356,  -2923,   1043,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -5669,  -2683,   1194,    0,    0,    0, 0x1F, 0x89, { 0, 5, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2486,   2888,  -2352,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    103,   2322,    781,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1910,   1559,   -148,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   6646,  -2923,   1625,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4733,   -552,  -1324,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   6199,  -2923,   4826,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {      5,  -2045,  -4554,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -285,   -869,   2507,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x13004918 }, /* Lakitu (throws Spinies) */
    {  -3051,    421,  -2000,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {    176,  -2820,   4527,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   3926,   -972,   2640,    0,  124,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4709,  -1948,   3450,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   6350,  -3183,   6773,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {     39,   2908,  -1380,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  -5601,  -2435,  -4036,    0,    0,    0, 0x1F, 0x64, { 0, 1, 0, 0 }, 0x13005120 }, /* Piranha Plant (THI, Sizeable) */
    {  -5911,  -2435,  -4879,    0,    0,    0, 0x1F, 0x64, { 0, 1, 0, 0 }, 0x13005120 }, /* Piranha Plant (THI, Sizeable) */
    {  -5847,  -2077,  -4427,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F00147C }, /* None */
    {  -5310,  -2435,  -5377,    0,    0,    0, 0x1F, 0x64, { 0, 1, 0, 0 }, 0x13005120 }, /* Piranha Plant (THI, Sizeable) */
    {  -6066,  -2435,  -5914,    0,    0,    0, 0x1F, 0x64, { 0, 1, 0, 0 }, 0x13005120 }, /* Piranha Plant (THI, Sizeable) */
    {     35, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 0, 131, 32 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    {   1,  17,  10, 0x01, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x049A0D0C */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A6240)),
    /* 0x049A0D0C */ TERRAIN(/*terrainData*/ 17_b1_area9_collision),
    /* 0x049A0D0C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_48),
    /* 0x049A0D0C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area10_objects[] = {
    {  -1936,  -1105,   2203,    0,  268,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -1443,   -188,  -1553,    0,    0,    0, 0x1F, 0x16, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -1936,  -1105,   2203,    0,  268,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2095,   -974,   1640,    0,  268,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1333,   -324,    986,    0,  268,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -695,   -324,    903,    0,  268,    0, 0x1F, 0x68, { 0, 4, 0, 0 }, 0x13004580 }, /* Koopa */
    {  -2032,   -812,  -1328,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13005120 }, /* Piranha Plant (THI, Sizeable) */
    {   -145,   -817,   2163,    0,    0,    0, 0x1F, 0x7A, { 56, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -3271,  -1193,   2662,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1264,  -1193,  -2689,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1686,  -1193,   2914,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2351,  -1193,   1406,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x1F00706C }, /* ai object */
    {   2117,   -406,  -1777,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {     86,    758,    257,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1098,    150,   -608,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1111,   -161,    616,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1570,   -216,   -407,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    -52,    -52,   1140,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x13004918 }, /* Lakitu (throws Spinies) */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {     35, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 0, 131, 32 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area10_warps[] = {
    {  10,   9,  10, 0x00, 0 },
    {   1,  17,   1, 0x01, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x049A0D34 */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A6120)),
    /* 0x049A0D34 */ TERRAIN(/*terrainData*/ 17_b1_area10_collision),
    /* 0x049A0D34 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_48),
    /* 0x049A0D34 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area11_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3585,      0,   2061,    0,  176,    0, 0x1F, 0x02, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 128 }, 0x1F00706C }, /* ai object */
    {    270,      0,   2074,    0,    0,    0, 0x1F, 0x00, { 100, 2, 2, 0 }, 0x1F001660 }, /* None */
    {   -817,      0,   1571,    0,    0,    0, 0x1F, 0x00, { 100, 2, 2, 0 }, 0x1F001660 }, /* None */
    {    505,      0,    506,    0,    0,    0, 0x1F, 0x00, { 100, 2, 2, 0 }, 0x1F001660 }, /* None */
    {    -23,      0,   2895,    0,    0,    0, 0x1F, 0x00, { 100, 2, 2, 0 }, 0x1F001660 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area11_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x049A0E24 */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A5AB0)),
    /* 0x049A0E24 */ TERRAIN(/*terrainData*/ 17_b1_area11_collision),
    /* 0x049A0E24 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_19),
    /* 0x049A0E24 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_HAUNTED_HOUSE),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area12_objects[] = {
    {    802,   2580,   -137,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {   1221,  -2157,  -1569,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1180,  -2157,   1730,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   2685,  -2157,  -1017,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1957,  -2157,    653,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   -642,  -2157,   1782,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   -768,  -2157,   -444,    0,    0,    0, 0x1F, 0x00, { 4, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {  -1612,  -2157,   -451,    0,   90,    0, 0x1F, 0x00, { 0, 20, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {    834,   -106,   -160,    0,    0,    0, 0x1F, 0x00, { 5, 0, 0, 0 }, 0x1F00147C }, /* None */
    {   -165,   2301,    103,    0,    0,    0, 0x1F, 0x57, { 5, 0, 0, 0 }, 0x13004898 }, /* Wiggler Boss */
    {    353,   2271,    101,    0,    0,    0, 0x1F, 0x00, { 3, 230, 1, 0 }, 0x004052F4 }, /* None */
    {   1221,  -2157,  -1569,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1180,  -2157,   1730,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2685,  -2157,  -1017,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1957,  -2157,    653,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -642,  -2157,   1782,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1090,  -2157,   1740,    0,    0,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x1300518C }, /* Fire Spewer */
    {  -1131,  -2157,   -454,    0,    0,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x1300518C }, /* Fire Spewer */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area12_warps[] = {
    {  10,   9,  13, 0x00, 0 },
    {  20,  20,  13, 0x00, 0 },
    { 243,  17,   1, 0x0F, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x049A0D5C */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A6000)),
    /* 0x049A0D5C */ TERRAIN(/*terrainData*/ 17_b1_area12_collision),
    /* 0x049A0D5C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_48),
    /* 0x049A0D5C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area13_objects[] = {
    {   5613,      0, -10607,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  16908,   -684, -12005,    0,   98,    0, 0x1F, 0x26, { 0, 78, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  16887,   -684, -12149,    0,  278,    0, 0x1F, 0x26, { 0, 77, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   7388,      0, -10685,    0,  280,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4399,    331,  -4275,    0,    0,    0, 0x1F, 0xC3, { 0, 43, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   7413,      0, -10540,    0,  100,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4220,    381,  -8143,    0,    6,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4368,    381,  -8159,    0,  187,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    269,    216, -20536,    0,    6,    0, 0x1F, 0x26, { 2, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   5229,    381,  -2559,    0,  187,    0, 0x1F, 0x25, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   5081,    381,  -2537,    0,   12,    0, 0x1F, 0x25, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -744,    216, -26816,    0,    6,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004538 }, /* Yoshi */
    {   -593,    216, -26097,    0,    6,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 124, 5, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   -620,    306, -26131,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {   1648,    216, -11595,    0,   10,    0, 0x1F, 0x26, { 2, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  16520,   -684, -13298,    0,    0,    0, 0x1F, 0xC3, { 0, 169, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area13_warps[] = {
    {  10,   9,  13, 0x00, 0 },
    {   0,  17,  13, 0x00, 0 },
    {  77,  16,   7, 0x11, 0 },
    {  78,  16,   7, 0x13, 0 },
    {   3,  19,   5, 0x14, 0 },
    {   4,  19,   5, 0x15, 0 },
    {   5,  12,   8, 0x0A, 0 },
    {   1,  14,   3, 0x04, 0 },
    {   2,  14,   3, 0x03, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_17_b1_area13_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x049A0D84 */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A5EF0)),
    /* 0x049A0D84 */ TERRAIN(/*terrainData*/ 17_b1_area13_collision),
    /* 0x049A0D84 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_65),
    /* 0x049A0D84 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_17_b1_area14_objects[] = {
    {  -3582,   1800, -17014,    0,  270,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {  -3585,      0, -17003,    0,    0,    0, 0x1F, 0x00, { 2, 2, 0, 0 }, 0x1F001414 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 130 }, 0x1F00706C }, /* ai object */
    {   -417,    216, -27125,    0,  337,    0, 0x1F, 0xFD, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {   -865,    216, -27086,    0,  337,    0, 0x1F, 0xFD, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {  -1617,    216, -27638,    0,  337,    0, 0x1F, 0xFD, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {   -853,    216, -27997,    0,  337,    0, 0x1F, 0xFD, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {  -1345,    576, -28043,    0,  337,    0, 0x1F, 0xFD, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {   -481,    216, -28539,    0,  337,    0, 0x1F, 0xFD, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {  -1216,    216, -26607,    0,  337,    0, 0x1F, 0xFD, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_17_b1_area14_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x049A0DAC */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x9A5DE0)),
    /* 0x049A0DAC */ TERRAIN(/*terrainData*/ 17_b1_area14_collision),
    /* 0x049A0DAC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_102),
    /* 0x049A0DAC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

