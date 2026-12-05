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

#include "levels/34_B3/header.h"


/*
 * B3313 level script for BOWSER THIRD BATTLE (course id 34).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_34_b3_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D000AC4 },
    {  101, 0x22,  0, 0xFF, 0x0D000BBC },
    {  179, 0x22,  0, 0xFF, 0x0D000BBC },
    {  102, 0x22,  0, 0xFF, 0x0D000BFC },
    {  103, 0x22,  0, 0xFF, 0x0D000000 },
    {  104, 0x22,  0, 0xFF, 0x0D000090 },
    {  105, 0x22,  0, 0xFF, 0x0D000B40 },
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
    {   55, 0x22,  0, 0xFF, 0x09000C20 },
    {   58, 0x22,  0, 0xFF, 0x09001840 },
    {   56, 0x22,  0, 0xFF, 0x09002440 },
    {   57, 0x22,  0, 0xFF, 0x090031B0 },
    {   54, 0x22,  0, 0xFF, 0x09004500 },
    {  199, 0x22,  0, 0xFF, 0x090063D0 },
    {    4, 0x22,  0, 0xFF, 0x090076C0 },
    {    9, 0x22,  0, 0xFF, 0x09008A60 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_34_b3_area1_objects[] = {
    {   4677,  -5134,   2986,    0,   89,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  26057,  -1498,   3041,    0,    0,    0, 0x1F, 0x39, { 0, 1, 0, 0 }, 0x13004B44 }, /* Four Rotating Platforms */
    {  25490,  -4785,   3635,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007D18 }, /* None */
    {  26641,  -4785,   2544,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007D18 }, /* None */
    {  27650,  -4785,   3681,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007D18 }, /* None */
    {  28356,  -1999,   2536,    0,  180,    0, 0x1F, 0xC7, { 0, 0, 0, 0 }, 0x13007CF8 }, /* None */
    {  28357,  -1999,   2856,    0,  180,    0, 0x1F, 0xC7, { 0, 0, 0, 0 }, 0x13007CF8 }, /* None */
    {  28984,  -1999,   3174,    0,  180,    0, 0x1F, 0xC7, { 0, 0, 0, 0 }, 0x13007CF8 }, /* None */
    {  28985,  -1999,   3494,    0,  180,    0, 0x1F, 0xC7, { 0, 0, 0, 0 }, 0x13007CF8 }, /* None */
    {  14566,  -4441,   3177,    0,   90,    0, 0x1F, 0x36, { 0, 2, 0, 0 }, 0x13007C9C }, /* None */
    {  13961,  -4441,   2576,    0,   90,    0, 0x1F, 0x36, { 0, 0, 0, 0 }, 0x13007C9C }, /* None */
    {  16987,  -4441,   3131,    0,   90,    0, 0x1F, 0x36, { 0, 2, 0, 0 }, 0x13007C9C }, /* None */
    {  16382,  -4441,   2530,    0,   90,    0, 0x1F, 0x36, { 0, 0, 0, 0 }, 0x13007C9C }, /* None */
    {  19442,  -4441,   3398,    0,   90,    0, 0x1F, 0x36, { 0, 2, 0, 0 }, 0x13007C9C }, /* None */
    {  18837,  -4441,   2797,    0,   90,    0, 0x1F, 0x36, { 0, 0, 0, 0 }, 0x13007C9C }, /* None */
    {   5507,  -9341,   4071,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5507,  -5524,   4071,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -2636,    302,    -57,    0,   12,    0, 0x1F, 0x64, { 0, 2, 1, 54 }, 0x13001850 }, /* Bowser */
    {  -8644,   1052,    -13,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -2507,   1052,  -6171,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -2507,   1052,   6159,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  24298,  -4785,   2500,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007D18 }, /* None */
    {  22991,  -4785,   3447,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007D18 }, /* None */
    {  21979,  -4785,   2432,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007D18 }, /* None */
    {   5465,  -5576,   2976,    0,   90,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8176,    601,  -1248,    0,    0,    0, 0x1F, 0x00, { 8, 0, 0, 0 }, 0x13003EE4 }, /* Star (Bowser Red Coins) */
    {  17867,  -4503,   2959,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  15474,  -4503,   2906,    0,  269,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  24885,  -1502,   2983,    0,   43,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x1300589C }, /* None */
    {  30014,  -3169,   3371,    0,   43,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  18850,   -905,    596,    0,   43,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  13244,    211,  -1028,    0,   43,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  16584,  -3549,   2330,    0,   43,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   8632,  -5473,   2550,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  26751,  -1373,   3666,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  27512,   -823,   2876,    0,  180,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003354 }, /* Homing Amp */
    {  22784,  -1502,   2910,    0,  180,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {  15943,   -480,   -451,    0,   43,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  13273,  -4388,   3424,    0,  175,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  21983,  -4149,   2302,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003354 }, /* Homing Amp */
    {  22881,  -4335,   3427,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003354 }, /* Homing Amp */
    {  27633,  -4335,   3657,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003354 }, /* Homing Amp */
    {  26620,  -4335,   2431,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003354 }, /* Homing Amp */
    {  25434,  -4335,   3675,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003354 }, /* Homing Amp */
    {  24296,  -4335,   2461,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003354 }, /* Homing Amp */
    {  29363,  -4503,   2999,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F007000 }, /* None */
    {  10403,  -5576,   2957,    0,    0,    0, 0x1F, 0x59, { 0, 0, 0, 0 }, 0x13001548 }, /* Heave-Ho */
    {  19977,  -1502,   2939,    0,    0,    0, 0x1F, 0x59, { 0, 0, 0, 0 }, 0x13001548 }, /* Heave-Ho */
    {  29716,  -4503,   3019,    0,  273,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {  29733,  -4503,   3621,    0,  273,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {  29700,  -4503,   2416,    0,  273,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {  -6885,   1052,   4351,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -6781,   1052,  -4357,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   8176,    601,  -1248,    0,    0,    0, 0x1F, 0x59, { 0, 0, 0, 0 }, 0x13001548 }, /* Heave-Ho */
    {  27398,  -1498,   3008,    0,    0,    0, 0x1F, 0x39, { 0, 1, 0, 0 }, 0x13004B44 }, /* Four Rotating Platforms */
    {   4408,   -411,    -73,    0,    0,    0, 0x1F, 0x39, { 0, 1, 0, 0 }, 0x13004B44 }, /* Four Rotating Platforms */
    {  10480,  -1188,  -1064,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007D18 }, /* None */
    {   5855,  -1188,  -1152,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13007D18 }, /* None */
    {  27406,  -1498,   2383,    0,    0,    0, 0x1F, 0x39, { 0, 1, 0, 0 }, 0x13004B44 }, /* Four Rotating Platforms */
    {  29623,  -1999,   2514,    0,  180,    0, 0x1F, 0xC7, { 0, 0, 0, 0 }, 0x13007CF8 }, /* None */
    {  29624,  -1999,   2834,    0,  180,    0, 0x1F, 0xC7, { 0, 0, 0, 0 }, 0x13007CF8 }, /* None */
    {  -4349,    409,   4751,    0,  157,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {  -4328,    283,   4688,    0,  337,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {  -4340,    409,  -4502,    0,   27,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {  -4370,    283,  -4558,    0,  207,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {  -7337,    409,     19,    0,   90,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {  -7334,    283,     20,    0,  270,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {  24643,  -1370,   3260,    0,   90,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {  24638,  -1496,   3260,    0,  270,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {  19908,  -1370,   3185,    0,   90,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {  19901,  -1496,   3194,    0,  270,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {   8281,   1197,  -2756,    0,    2,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {   8281,   1071,  -2828,    0,  182,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {   8161,   1050,    530,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    180,    302,  -1278,    0,    0,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x1300518C }, /* Fire Spewer */
    {  -5507,    302,   1615,    0,    0,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x1300518C }, /* Fire Spewer */
    {  -3398,    302,  -2697,    0,    0,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x1300518C }, /* Fire Spewer */
    {  -1110,    302,   2303,    0,    0,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x1300518C }, /* Fire Spewer */
    {   -833,    512,   4391,    0,    0,    0, 0x01, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_34_b3_area1_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    {   0,  16,   0, 0x0A, 0 },
    { 240,  16,   0, 0x0A, 0 },
    { 241,  18,   3, 0x03, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_34_b3_area1_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x0503BC14 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x041500)),
    /* 0x0503BC14 */ TERRAIN(/*terrainData*/ 34_b3_area1_collision),
    /* 0x0503BC14 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_25),
    /* 0x0503BC14 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_34_b3_area2_objects[] = {
    {   1394,   1387,   5692,    0,   90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   7980,    873,   5394,    0,   90,    0, 0x1F, 0x36, { 0, 0, 0, 0 }, 0x13007C9C }, /* None */
    {  10011,   2382,   5442,    0,    0,    0, 0x1F, 0x39, { 0, 1, 0, 0 }, 0x13004B44 }, /* Four Rotating Platforms */
    {   7577,   3218,   3440,    0,    0,    0, 0x1F, 0x38, { 3, 206, 0, 0 }, 0x13004E4C }, /* Sliding back and forth (param1 = collision pointer, param2 = movement length) */
    {  10742,   3716,   3707,    0,   90,    0, 0x1F, 0x36, { 0, 2, 0, 0 }, 0x13007C9C }, /* None */
    {   8585,    873,   5995,    0,   90,    0, 0x1F, 0x36, { 0, 2, 0, 0 }, 0x13007C9C }, /* None */
    {  10151,   3716,   3113,    0,   90,    0, 0x1F, 0x36, { 0, 0, 0, 0 }, 0x13007C9C }, /* None */
    {   3696,   1086,   5689,    0,    0,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   7369,   3085,   4749,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   6653,   3162,   4771,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   5804,   3342,   4467,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   5234,   3471,   3934,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   5752,   3471,   3452,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   6424,   3471,   3451,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  14298,   3865,   3631,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   8305,   2963,   5547,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   8076,   3022,   5560,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   8330,   3870,   3412,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   8386,   2791,   5661,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  11222,   4037,   3554,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  17679,   4845,   3449,    0,    0,    0, 0x1F, 0x16, { 0, 0, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   7370,   1022,   5120,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  11455,   1683,   5246,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  12625,   3865,   3738,    0,   90,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13004B1C }, /* Tilting Bridge */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 8 }, 0x1F00706C }, /* ai object */
    {  16444,   4771,   3460,    0,   91,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_34_b3_area2_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    {   0,  30,   2, 0x0A, 0 },
    {   1,  34,   2, 0x00, 0 },
    {   2,  34,   2, 0x00, 0 },
    { 240,   6,   1, 0x2F, 0 },
    { 241,   6,   1, 0x30, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x0503BBC4 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x041730)),
    /* 0x0503BBC4 */ TERRAIN(/*terrainData*/ 34_b3_area2_collision),
    /* 0x0503BBC4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_106),
    /* 0x0503BBC4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_34_b3_area4_objects[] = {
    {     30,      0,    540,    0,  179,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {      0,    426,   -690,    0,    0,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 129, 1, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_34_b3_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    {   0,  34,   4, 0x00, 0 },
    {   1,  28,   2, 0x0A, 0 },
    {   2,  34,   4, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x0503BBEC */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x041610)),
    /* 0x0503BBEC */ TERRAIN(/*terrainData*/ 34_b3_area4_collision),
    /* 0x0503BBEC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x0503BBEC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_34_b3_area5_objects[] = {
    {     51,  -2353,  29720,    0,  181,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -2947,  -8673,  -3714,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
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
    {    878,  -3435,   4377,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {     18,  -4708,  -5984,    0,   12,    0, 0x1F, 0x64, { 0, 2, 1, 54 }, 0x13001850 }, /* Bowser */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -323,  -4516,  -8101,    0,    6,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -1739,  -4516,  -6807,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   1376,  -4516,  -7295,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -2950,  -3663,   3308,    0,   89,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   3613,  -3663,   3372,    0,   90,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_34_b3_area5_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    {   0,  16,   0, 0x0A, 0 },
    { 240,  16,   0, 0x0A, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x0503BB9C */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x041850)),
    /* 0x0503BB9C */ TERRAIN(/*terrainData*/ 34_b3_area5_collision),
    /* 0x0503BB9C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_25),
    /* 0x0503BB9C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

