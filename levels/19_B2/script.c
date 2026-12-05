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

#include "levels/19_B2/header.h"


/*
 * B3313 level script for BOWSER SECOND COURSE (course id 19).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_19_b2_models[] = {
    {   60, 0x22,  0, 0xFF, 0x12000640 },
    {   59, 0x22,  0, 0xFF, 0x12000628 },
    {   58, 0x22,  0, 0xFF, 0x12000610 },
    {   57, 0x22,  0, 0xFF, 0x120005E8 },
    {   56, 0x22,  0, 0xFF, 0x120005C0 },
    {   55, 0x22,  0, 0xFF, 0x12000598 },
    {   54, 0x22,  0, 0xFF, 0x12000580 },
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
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_19_b2_area0_objects[] = {
    {   4708,    960,   6820,    0,  209,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2832,   -200,   -819,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3794,   -200,   -189,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3390,   -200,    655,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2543,   -200,   1408,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3740,   -200,   2299,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2196,   -200,   2666,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1368,   -200,   1082,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    205,   -200,   1195,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    847,   -200,   2205,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1344,   -200,   2093,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2682,   -200,    887,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2958,   -200,   1946,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -977,   -200,   4715,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1089,   -200,   5283,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3035,   -200,   5474,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4624,   -200,   4664,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   6025,   -200,   4057,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1306,   -200,   6667,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {      0,   -200,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -308,   -200,   6297,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2975,   -200,   3283,    0,    0,    0, 0x1F, 0xC3, { 0, 138, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -6538,   -950,  -8926,    0,   31,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    { -10239,   -438, -13367,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5334,   -438,    283,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -6538,   -770,  -8926,    0,   31,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -6538,  -1100,  -8926,    0,   31,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -6441,   -950,  -8996,    0,   31,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   2414,   -200,   6415,    0,   74,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {   1344,   -200,    219,    0,   74,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -4970,   -200,   1506,    0,   74,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {   2784,   -200,  -3876,    0,   74,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -1097,   -200,   1318,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -6471,   -200,    -12,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4189,   -200,  -2606,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   6065,   -200,   7643,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3837,   -200,   7585,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2111,   -200,  -8108,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -7791,   -200,  -1490,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -6089,   -200,   3546,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1066,   -200,  -1530,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1066,   -200,  -1530,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1276,  -1800,  -8361,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -7754,  -1800,  -2009,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2396,      0,   6076,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003EE4 }, /* Star (Bowser Red Coins) */
    {  -6599,   1380,  -8764,    0,   43,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {  -6941,   2880,  -9293,    0,   43,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {  -6758,   -200,   1479,    0,    0,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {   4822,   -200,  -1033,    0,    0,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {   5816,   -200,   2971,    0,    0,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 8 }, 0x1F00706C }, /* ai object */
    {  -5895,   -950,  -7982,    0,   31,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13002F6C }, /* Warp (Mario Start 3) */
    {  -3453,  -1560,  -4265,    0,    0,    0, 0x1F, 0x59, { 0, 0, 0, 0 }, 0x130055DC }, /* Bubba */
    {   3141,   -200,   6807,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {   2274,   -200,   3362,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {   -436,   -200,   2921,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {  -1296,   -200,    155,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {  -4292,   -200,    181,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {   2374,   -200,  -2302,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {  -3881,   -200,   5842,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {     97, -24556,    -30,    0,    0,    0, 0x1F, 0x00, { 14, 0, 147, 32 }, 0x00401700 }, /* None */
    {      4, -24556,    -30,    0,    0,    1, 0x1F, 0x00, { 14, 0, 153, 48 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_19_b2_area0_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    {   0,   4,   8, 0x00, 0 },
    {   1,   4,   7, 0x0A, 0 },
    {   2,  19,   0, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_1[] = {
    /* 0x04A95388 */ AREA(/*index*/ 0, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xA9A9C0)),
    /* 0x04A95388 */ TERRAIN(/*terrainData*/ 19_b2_area0_collision),
    /* 0x04A95388 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_56),
    /* 0x04A95388 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_19_b2_area1_objects[] = {
    {  -7803,   3790,   7487,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3729,   6267,  -9149,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    {   -434,   2974,   7308,    0,    0,    0, 0x1F, 0x38, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   -472,  -4313, -22230,    0,    0,    0, 0x1F, 0x38, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   -744,   2974,  -8616,    0,    0,    0, 0x1F, 0x38, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  21156,      0, -32402,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -19224,   3146,  15238,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -10899,   1634,  10427,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1137,   2974,  11289,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    { -10912,   1634,   4457,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -720,  -4313, -10730,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2126,   2974, -10926,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2356,  -4313, -32014,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4815,   1634,   4281,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -738,   2974,  -8283,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -566,  -3923, -27987,    0,    0,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x13003EE4 }, /* Star (Bowser Red Coins) */
    {   -386,  -3950, -26309,    0,    0,    0, 0x1F, 0x89, { 0, 14, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   -495,  -4177, -14926,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {   -473,  -4240, -22426,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {   -345,  -4240, -30876,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    { -11075,  10061,   3998,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -7742,   4821,   7350,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {  -3086,   3521,   7383,    0,  272,    0, 0x1F, 0x78, { 0, 17, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {  -7900,   4821,   8353,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300213C }, /* Group of 20 fish */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 7, 0, 8 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_19_b2_area1_warps[] = {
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
    { 240,   9,  14, 0x17, 0 },
    { 241,   9,  14, 0x18, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x04A952C0 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xA9AF30)),
    /* 0x04A952C0 */ TERRAIN(/*terrainData*/ 19_b2_area1_collision),
    /* 0x04A952C0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_60),
    /* 0x04A952C0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_19_b2_area2_objects[] = {
    {   -155,   -355,  -4432,    0,   90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -4560,  -2992,  -4416,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {   2776,  -1138,  -7135,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {   5689,   -730,   -809,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {   2054,  -2105,   1596,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {  -7198,  -1317,  -8958,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   9438,   -988,   5363,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {  -1095,   1198,    435,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -288,  -2397,   1499,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {  -2368,  -2397,   2107,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   -659,   -236,   2012,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   2820,   -196,  -2833,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   2711,  -1228,  -3043,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   7517,   -820,     59,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1610,  -1169,  -7151,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3184,  -3082,  -4397,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1238,  -1383,   1348,    0,    0,    0, 0x1F, 0x7A, { 7, 0, 0, 128 }, 0x13003E3C }, /* Star */
    {  -1209,   1355,   -296,    0,    0,    0, 0x1F, 0x89, { 4, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_19_b2_area2_warps[] = {
    {  10,  12,   1, 0x0A, 0 },
    { 243,  16,   1, 0x0A, 0 },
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
    {   7,   5,   4, 0x0B, 0 },
    {   8,  20,   2, 0x0A, 0 },
    { 240,  13,   1, 0x30, 0 },
    { 241,  13,   1, 0x42, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x04A953B0 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xA9A8A0)),
    /* 0x04A953B0 */ TERRAIN(/*terrainData*/ 19_b2_area2_collision),
    /* 0x04A953B0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_38),
    /* 0x04A953B0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_19_b2_area4_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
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
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 2 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_19_b2_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x04A952E8 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xA9AE20)),
    /* 0x04A952E8 */ TERRAIN(/*terrainData*/ 19_b2_area4_collision),
    /* 0x04A952E8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04A952E8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_19_b2_area5_objects[] = {
    {     62,    677,  -1752,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -2026,   -163,  -1437,    0,   90,    0, 0x1F, 0x26, { 0, 20, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2029,   -163,  -1586,    0,  270,    0, 0x1F, 0x26, { 0, 21, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    110,  -1049,   7175,    0,  182,    0, 0x1F, 0x26, { 0, 23, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    -39,  -1049,   7176,    0,    2,    0, 0x1F, 0x26, { 0, 24, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -6662,   -243,  -8923,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 2 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_19_b2_area5_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    {   0,  16,   3, 0x00, 0 },
    {  20,  17,  13, 0x03, 0 },
    {  21,  17,  13, 0x04, 0 },
    {  23,  26,   2, 0x06, 0 },
    {  24,  26,   2, 0x05, 0 },
    {   1,  26,   1, 0x03, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x04A95310 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xA9AD10)),
    /* 0x04A95310 */ TERRAIN(/*terrainData*/ 19_b2_area5_collision),
    /* 0x04A95310 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_80),
    /* 0x04A95310 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_19_b2_area6_objects[] = {
    {   3006,   1799,   3495,    0,  358,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  12737,      2,  -4037,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -13085,      2,  18852,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1961,    930,   3409,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   6257,   3630,   -929,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -4703,     98,  11854,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -4561,     87,   5929,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -4561,     87,   5929,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3359,    896,    558,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -3838,   1457,   3004,    0,    0,    0, 0x1F, 0x7A, { 1, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {  -4203,   1665,  13219,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4824,     98,  14752,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   5884,    117,   9464,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   9724,    595,  13761,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   9242,    282,  15385,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1376,   2401,    697,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1904,   3864,  -2453,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   6760,   3630,  -2172,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   4273,   2251,  12725,    0,    0,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  -4703,     87,   7046,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -5610,     87,   5872,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -4585,     87,   5154,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -3694,     87,   6010,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -4409,     87,  12050,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -7398,    900,   6569,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x13004918 }, /* Lakitu (throws Spinies) */
    {  -2530,    900,  12504,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x13004918 }, /* Lakitu (throws Spinies) */
    {   2023,   1950,   2619,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x13004918 }, /* Lakitu (throws Spinies) */
    {  -7517,   1101,   3824,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1576,    473,   8347,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -106,    810,   8017,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3365,   1053,   7702,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   1426,   1207,   7791,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   1706,   1657,   8990,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x13004918 }, /* Lakitu (throws Spinies) */
    {  -4489,    389,   8709,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4203,   1665,  13219,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4557,     87,   6008,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -7681,    188,   1363,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -9144,   1211,   1760,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -8104,    188,   -855,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3259,    896,    595,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -573,    256,  11128,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5780,    124,   9731,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   9767,    595,  13872,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2627,    929,   3728,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5975,    920,   3530,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5955,      0,   1684,    0,    0,    0, 0x1F, 0x59, { 0, 0, 0, 0 }, 0x130055DC }, /* Bubba */
    {   3381,      0,   9525,    0,   87,    0, 0x1F, 0x3B, { 0, 0, 0, 0 }, 0x130042B4 }, /* Platform floating on water (rectangular) */
    {  -3041,      0,   8552,    0,   97,    0, 0x1F, 0x3B, { 0, 0, 0, 0 }, 0x130042B4 }, /* Platform floating on water (rectangular) */
    {   3091,   3552,  -2606,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5074,   3552,     80,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   3906,   2376,   1126,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5422,   2376,   2410,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4371,    885,   3137,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4371,    885,   3137,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1587,      0,   9417,    0,   87,    0, 0x1F, 0x3B, { 0, 0, 0, 0 }, 0x130042B4 }, /* Platform floating on water (rectangular) */
    {   4820,    927,   3790,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {   4616,   2274,   1657,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {   4350,   3350,   -613,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {   7299,   2870,   7189,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {  -4285,     87,   6550,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {  -4602,     98,  11443,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {  -1793,     98,  12271,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {  -7932,    188,   1721,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {  -3710,    895,    440,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {   1357,    929,   3567,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {   3535,   2406,   1908,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130058E0 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 8 }, 0x1F00706C }, /* ai object */
    {     18, -24556,    -20,    0,    0,    0, 0x1F, 0x00, { 14, 1, 251, 48 }, 0x00401700 }, /* None */
    {     71, -24556,    -20,    0,    0,    0, 0x1F, 0x00, { 14, 3, 92, 96 }, 0x00401700 }, /* None */
    {      4, -24556,    -20,    0,    0,    0, 0x1F, 0x00, { 14, 1, 166, 96 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_19_b2_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x04A95338 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xA9ABF0)),
    /* 0x04A95338 */ TERRAIN(/*terrainData*/ 19_b2_area6_collision),
    /* 0x04A95338 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_30),
    /* 0x04A95338 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_19_b2_area7_objects[] = {
    {  -4511,   1120,  -2553,    0,  270,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -1071,   -400,  -8628,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -9044,   -400,   7944,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -2364,   4810,   3017,    0,    0,    0, 0x1F, 0x7A, { 3, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {  -1849,   -200,    735,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {    346,   1799,  -1278,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {    780,   3200,   1686,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1922,     61,  -2568,    0,    0,    0, 0x1F, 0x68, { 0, 1, 0, 0 }, 0x13004580 }, /* Koopa */
    {  -7333,  -1000,   -933,    0,    3,    0, 0x1F, 0x59, { 0, 0, 0, 0 }, 0x130055DC }, /* Bubba */
    {    428,   1946,    470,    0,    0,    0, 0x1F, 0x68, { 0, 1, 0, 0 }, 0x13004580 }, /* Koopa */
    {   1670,   4600,   2552,    0,    0,    0, 0x1F, 0x68, { 0, 1, 0, 0 }, 0x13004580 }, /* Koopa */
    {    118,   2163,   1587,    0,  341,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    445,   3047,   2637,    0,  345,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,   2310,      0,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   1012,   4920,   2265,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   -783,   4394,   3008,    0,  271,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1371,    690,   2534,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x13004918 }, /* Lakitu (throws Spinies) */
    {    437,    400,   2045,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1357,   4277,  -2151,    0,    0,    0, 0x1F, 0x00, { 4, 0, 0, 0 }, 0x1F0014D0 }, /* None */
    {    817,   3300,    361,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -8219,    -40,  -4168,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {  -8893,    -40,   -816,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {  -7892,    -40,   4001,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {  -5841,    -40,   5701,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {  -5455,    -40,  -7261,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 8 }, 0x1F00706C }, /* ai object */
    {  -1867,    700,  -1092,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {    726,    200,   -406,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {    907,   3200,   1538,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   1154,   4600,   2932,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {   1606,   4000,  -1818,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1F0014A0 }, /* None */
    {     28, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 0, 220, 64 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_19_b2_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x04A95360 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xA9AAE0)),
    /* 0x04A95360 */ TERRAIN(/*terrainData*/ 19_b2_area7_collision),
    /* 0x04A95360 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_40),
    /* 0x04A95360 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

