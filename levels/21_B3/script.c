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

#include "levels/21_B3/header.h"


/*
 * B3313 level script for BOWSER THIRD COURSE (course id 21).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_21_b3_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D000358 },
    {  103, 0x22,  0, 0xFF, 0x0D000480 },
    {  104, 0x22,  0, 0xFF, 0x0D000214 },
    {  191, 0x22,  0, 0xFF, 0x0D0000D0 },
    {  101, 0x22,  0, 0xFF, 0x0D0005D0 },
    {  102, 0x22,  0, 0xFF, 0x0D0005EC },
    {  106, 0x22,  0, 0xFF, 0x0D000000 },
    {  107, 0x22,  0, 0xFF, 0x0D0000B8 },
    {   84, 0x22,  0, 0xFF, 0x0C000308 },
    {   85, 0x22,  0, 0xFF, 0x0C000328 },
    {   86, 0x22,  0, 0xFF, 0x0C000000 },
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
    {   76, 0x22,  0, 0xFF, 0x09000B20 },
    {   55, 0x22,  0, 0xFF, 0x09001F40 },
    {   56, 0x22,  0, 0xFF, 0x09002A80 },
    {    3, 0x22,  0, 0xFF, 0x09003470 },
    {    4, 0x22,  0, 0xFF, 0x0900B270 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area1_objects[] = {
    {   2753,    810,   2695,    0,  227,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    777,      0,     40,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    {  -1972,    512,   -572,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1914,   2304,  -2925,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   -641,   3072,  -3971,    0,   95,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   -402,   3341,  -3824,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   3612,   2304,  -1811,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3667,   1536,   -335,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1245,   2304,  -2807,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2879,    512,   -381,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {  -1092,   4249,   -349,    0,    0,    0, 0x1F, 0x7A, { 189, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -4021,    713,   4034,    0,  136,    0, 0x1F, 0x7A, { 190, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -3016,   1196,  -1677,    0,   99,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -3340,    205,   3422,    0,   99,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   1546,      0,   1599,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   1151,   2836,  -1448,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  -2472,    512,   -844,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -130,   2304,  -1656,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {    158,   2304,  -2752,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1085,   2304,  -3645,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {   2224,   1380,    -71,    0,    0,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {  -3713,      0,   1482,    0,    0,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {   2616,   2465,  -1891,    0,   99,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   3484,   3584,  -3471,  265,    0,  231, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4043,      0,   4036,    0,    0,    0, 0x1F, 0x00, { 20, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -677,    512,   -724,    0,    0,    0, 0x1F, 0xC3, { 0, 81, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   4042,   2574,  -2472,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4064,   1778,  -4048,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -1576,    849,  -1724,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   3731,   1862,   -396,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    138,    458,   3419,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   4042,   2555,  -2472,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -4064,   1759,  -4048,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -1576,    830,  -1724,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3731,   1843,   -396,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {    138,    439,   3419,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2975,   1806,  -3064,    0,    0,    0, 0x1F, 0x00, { 191, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {  -2975,   1536,  -3064,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 7, 0, 0 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area1_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    {   0,  21,   1, 0x00, 0 },
    {   1,  20,   1, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   6, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x04C21C94 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC27300)),
    /* 0x04C21C94 */ TERRAIN(/*terrainData*/ 21_b3_area1_collision),
    /* 0x04C21C94 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x04C21C94 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area2_objects[] = {
    {  -1259,   5187,  -2866,    0,  306,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2103,  -4590,   2602,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    857,  -1988,   3838,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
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
    {    800,   2221,   -129,    0,    0,    0, 0x1F, 0x7A, { 7, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {    800,   2153,   -129,    0,    0,    0, 0x1F, 0x81, { 5, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area2_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    { 240,   9,   2, 0x0D, 0 },
    { 241,   9,   2, 0x0E, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x04C21BF4 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC27770)),
    /* 0x04C21BF4 */ TERRAIN(/*terrainData*/ 21_b3_area2_collision),
    /* 0x04C21BF4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x04C21BF4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area3_objects[] = {
    {  -7749,   -510,  11034,    0,   47,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   1665,   3240,   -289,    0,    0,    0, 0x1F, 0x7A, { 20, 13, 0, 0 }, 0x13003E3C }, /* Star */
    {    328,   2903,   -458,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    267,   2903,     98,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    725,   2903,    733,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1098,   2903,    849,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   2143,   2903,    492,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   2316,   2903,   -181,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -8240,  -1327,  10970,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -8134,  -1327,   9021,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -6243,  -1327,   8888,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -5991,  -1327,  11079,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -2857,  -1327,   4972,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -3502,  -1387,   7652,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -2247,  -1387,   8172,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1444,  -1387,   8989,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   -752,  -1387,   8725,    0,    0,    0, 0x1F, 0xBC, { 0, 60, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   3004,   1680,   5684,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   2932,   1650,   2020,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   5023,    690,  -2578,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x13004F10 }, /* Water Bomb Cannon */
    {   4059,     90,   9058,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {  -7010,  -1320,  10072,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x13004F10 }, /* Water Bomb Cannon */
    {  -6332,    -30,    947,    0,   63,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {  -4829,  -1375,  10088,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1485,  -1390,   8245,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -7221,   -622,   6607,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -8153,   -366,   3062,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -6513,   -366,   3160,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -7886,   -366,   -967,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -5130,   -366,    913,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2769,   -619,   -416,    0,    0,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x13003A08 }, /* Metal Balls */
    {  -2264,   -673,    760,    0,    0,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x13003A08 }, /* Metal Balls */
    {    246,    -36,   2325,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3020,    504,   2215,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {    995,   2904,    218,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3658,   -463,   7577,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2448,   -630,   6616,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {    350,   -630,  10797,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -5150,   -630,   6595,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2889,   -570,   7173,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5609,  -1390,   9064,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1720,  -1390,  11390,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2498,  -1390,   5078,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -8012,   -622,   5341,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5740,   -622,   5539,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -8132,   -622,   7879,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5819,   -622,   7960,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -8203,   -366,   4427,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6366,   -366,   4303,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -8146,   -366,   2422,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -7927,   -366,   -376,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3340,   -622,  10836,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2399,   1682,   6635,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3887,   1682,   5566,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1340,   -960,  11423,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1725,   -240,  10616,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2508,   1860,   4969,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -7348,   -150,   2789,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   3786,   1694,   1631,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -8280,   -366,   3868,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {  -6638,   -366,   3930,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {  -8288,   -366,   2733,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {  -6484,   -366,   2822,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {   3907,   1860,   5100,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2549,   2904,   -971,    0,    0,    0, 0x1F, 0x16, { 0, 11, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -5625,   -900,  10242,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -6997,   -900,  10566,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -3275,   -900,   8795,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -1626,   -900,   8488,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -7030,   -240,   6656,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -7449,    690,   3445,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {    410,   1710,   1831,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -5733,  -1320,  11053,    0,    0,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x1300518C }, /* Fire Spewer */
    {  -5225,  -1390,   9569,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -5499,  -1390,   9414,    0,  159,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 4, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -7195,      0,   1652,    0,    0,    0, 0x1F, 0x00, { 10, 10, 0, 0 }, 0x13004B8C }, /* Water Bomb Spawner */
    {  -3774,      0,   2857,    0,    0,    0, 0x1F, 0x00, { 10, 10, 0, 0 }, 0x13004B8C }, /* Water Bomb Spawner */
    {    111,      0,   6049,    0,    0,    0, 0x1F, 0x00, { 10, 10, 0, 0 }, 0x13004B8C }, /* Water Bomb Spawner */
    {  -3712,      0,   8488,    0,    0,    0, 0x1F, 0x00, { 10, 10, 0, 0 }, 0x13004B8C }, /* Water Bomb Spawner */
    {  -3143,      0,  10757,    0,    0,    0, 0x1F, 0x00, { 10, 10, 0, 0 }, 0x13004B8C }, /* Water Bomb Spawner */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    {  11,  21,   6, 0x0A, 0 },
    {   0,  21,   3, 0x00, 0 },
    {   1,  21,   3, 0x00, 0 },
    { 240,  21,   5, 0x0B, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x04C21BCC */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC27880)),
    /* 0x04C21BCC */ TERRAIN(/*terrainData*/ 21_b3_area3_collision),
    /* 0x04C21BCC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_10),
    /* 0x04C21BCC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area4_objects[] = {
    {  -6202,   1020,   4163,    0,  123,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -5219,      0,   3440,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1303,    750,   -749,    0,  330,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x13005C3C }, /* None */
    {    869,    300,   4478,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    391,      0,   3468,    0,  270,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4550,   1282,  -5695,    0,   91,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {  -5227,    120,   3436,    0,   89,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x13004F10 }, /* Water Bomb Cannon */
    {   5837,   1530,   2438,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   2220,   1265,  -4404,    0,  342,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   2191,   1292,  -4287,    0,   76,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    590,   4033,  -1034,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {     44,   3613,   -124,    0,  274,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   -206,   3613,    302,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1575,      0,   1447,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1623,      0,    524,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -4048,    768,   -965,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {   1945,    287,   2433,    0,  176,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13001B70 }, /* Checkerboard elevators group */
    {    356,      0,   1481,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -5404,   1024,  -3560,    0,   47,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   4724,   3043,  -4628,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x13004F10 }, /* Water Bomb Cannon */
    {  -6444,   1024,  -1941,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -5844,   1024,  -3287,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   -976,    717,  -6789,    0,   31,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x13003A08 }, /* Metal Balls */
    {   -319,    717,  -5412,    0,   26,    0, 0x1F, 0xB4, { 0, 0, 0, 0 }, 0x13003A08 }, /* Metal Balls */
    {  -1487,    224,   3643,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  -5136,    768,    240,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {  -2907,      0,   4260,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -2907,     -1,   4060,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -4048,    768,    240,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {   2207,   4458,  -6967,    0,    0,    0, 0x1F, 0x7A, { 193, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {  -5136,    768,   -965,    0,    0,    0, 0x1F, 0x6B, { 0, 0, 0, 0 }, 0x1300481C }, /* Poundable Wooden Log */
    {  -1251,    240,   3176,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   3190,   4293,  -6143,    0,    0,    0, 0x1F, 0x16, { 0, 12, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   2943,   4293,  -7751,    0,   87,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   -600,   3860,    600,    0,    0,    0, 0x1F, 0x7A, { 194, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   3851,    777,   3630,    0,    0,    0, 0x1F, 0x68, { 0, 1, 0, 0 }, 0x13004580 }, /* Koopa */
    {   4174,    866,   3323,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4686,    929,   1609,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3404,    768,   3728,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5958,    870,   3826,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6175,    768,   1454,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3620,    768,    863,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3605,    768,   -644,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4644,    768,   -160,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3084,    768,    376,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5660,   1024,  -2569,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5288,   1024,  -6852,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6301,   1024,  -7044,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5639,    896,  -8687,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   6523,   2197,  -9855,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1938,   1098,  -1763,    0,  326,    0, 0x1F, 0x4C, { 0, 0, 0, 0 }, 0x13006C68 }, /* None */
    {  -1820,    708,  -1154,    0,   44,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13006C98 }, /* None */
    {   4763,    902,   3330,    0,    0,    0, 0x1F, 0xBE, { 0, 0, 0, 0 }, 0x13003420 }, /* Can be picked up (unused) */
    {  -1864,    250,  -5792,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   6300,   1000,   4700,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   6812,   2080,  -9239,    0,   91,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   4475,   3015,  -4415,    0,   91,    0, 0x1F, 0xBC, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -3360,   1534,  -5534,    0,    0,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13004B8C }, /* Water Bomb Spawner */
    {  -1192,      0,   2197,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {   1202,      0,   2061,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {   -722,      0,   1058,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {  -1145,      0,  -1778,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {   2400,    768,   4437,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {  -5583,   1024,  -7489,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   1012,   2683,  -7635,    0,  212,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   2106,   3835,  -7782,    0,  212,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   3713,   1664,  -3611,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {   5683,   1850,  -4915,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {   6436,   1992,  -7567,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {   5103,   2217,  -8874,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {   1633,   2542,  -8512,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {   2037,   2808,  -4985,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {   5560,   3101,  -6695,    0,    0,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006E0C }, /* None */
    {   1849,   2918,  -4539,    0,  340,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   2333,   2918,  -4385,    0,   73,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5189,   3079,  -4890,    0,  121,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5219,    120,   3442,    0,   87,    0, 0x00, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5571,   1020,   4625,    0,  123,    0, 0x1F, 0x00, { 0, 45, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   2057,   1008,  -1924,    0,    0,    0, 0x1F, 0x7A, { 195, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {  -5597,   1024,  -7478,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2182,     97,  -2153,    0,    0,    0, 0x1F, 0x00, { 10, 6, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   1303,    750,   -749,    0,  330,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x13001478 }, /* Purple switch (grills) */
    {   1353,    768,    562,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   3322,   2433,  -6865,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {  -1061,      0,  -4810,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   6564,   1316,   2376,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area4_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    {  11,  21,   3, 0x0A, 0 },
    {  12,  12,   1, 0x0A, 0 },
    {   0,  21,   4, 0x00, 0 },
    {   1,  21,   4, 0x02, 0 },
    {   2,  21,   4, 0x01, 0 },
    {   3,  21,   4, 0x04, 0 },
    {   4,  21,   4, 0x03, 0 },
    {  45,  21,   4, 0x00, 0 },
    {   5,  21,   4, 0x00, 0 },
    {   6,  27,   5, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x04C21CBC */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC271E0)),
    /* 0x04C21CBC */ TERRAIN(/*terrainData*/ 21_b3_area4_collision),
    /* 0x04C21CBC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_119),
    /* 0x04C21CBC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area5_objects[] = {
    {    592,   2903,   -131,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2190,   2903,   -989,    0,    0,    0, 0x1F, 0x56, { 0, 104, 0, 0 }, 0x13005804 }, /* None */
    {    592,   3473,   -131,    0,    0,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -3106,   2874,    386,    0,   96,    0, 0x1F, 0x00, { 33, 10, 0, 0 }, 0x1F001930 }, /* Deathtimer */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 2 }, 0x1F00706C }, /* ai object */
    {  -3106,   2574,    386,    0,   96,    0, 0x1F, 0x00, { 8, 0, 0, 0 }, 0x1F00147C }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,  21,   5, 0x00, 0 },
    {  11,  21,   5, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x04C21C1C */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC27650)),
    /* 0x04C21C1C */ TERRAIN(/*terrainData*/ 21_b3_area5_collision),
    /* 0x04C21C1C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_10),
    /* 0x04C21C1C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area6_objects[] = {
    {   5223,    820,  11915,    0,  190,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2042,   9414,   -186,    0,    0,    0, 0x1F, 0x7A, { 91, 13, 0, 2 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 4, 0, 10 }, 0x1F00706C }, /* ai object */
    {   2131,   8201,  -1256,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2340,   8411,  -1281,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2565,   8591,  -1180,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2688,   8801,  -1046,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   1675,   8201,   -986,    0,    0,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {     24, -32748,     60,    0,    0,    0, 0x1F, 0x00, { 14, 5, 96, 192 }, 0x00401700 }, /* None */
    {      4, -32748,     60,    0,    0,    1, 0x1F, 0x00, { 14, 5, 98, 64 }, 0x00401700 }, /* None */
    {     69, -32748,     60,    0,    0,    0, 0x1F, 0x00, { 14, 5, 98, 128 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    {  11,  21,   4, 0x0A, 0 },
    { 240,  21,   4, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x04C21C44 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC27530)),
    /* 0x04C21C44 */ TERRAIN(/*terrainData*/ 21_b3_area6_collision),
    /* 0x04C21C44 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_118),
    /* 0x04C21C44 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area7_objects[] = {
    {  -4908,      0,   4125,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 2 }, 0x1F00706C }, /* ai object */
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
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x04C21C6C */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC27410)),
    /* 0x04C21C6C */ TERRAIN(/*terrainData*/ 21_b3_area7_collision),
    /* 0x04C21C6C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_89),
    /* 0x04C21C6C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area8_objects[] = {
    {    740,   1000,   3212,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   4748,   3434,   1521,    0,  270,    0, 0x1F, 0x89, { 0, 11, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -1407,    801,  -3011,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -1680,    801,    447,    0,    0,    0, 0x1F, 0x64, { 0, 1, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -2120,    801,   4204,    0,    0,    0, 0x1F, 0x64, { 0, 1, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -2434,    801,  -1473,    0,    0,    0, 0x1F, 0x64, { 0, 1, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -4829,   4271,  -1104,    0,    0,    0, 0x1F, 0x64, { 0, 1, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -4209,   4271,  -1659,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   4748,   3202,   2742,    0,    0,    0, 0x1F, 0x80, { 0, 128, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {  -1816,   2423,  -1087,    0,    0,    0, 0x1F, 0x89, { 0, 8, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    740,      0,   -121,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1853,      0,   -271,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2066,      0,   3792,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -322,      0,   3523,    0,  180,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   1836,      0,  -2743,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13005120 }, /* Piranha Plant (THI, Sizeable) */
    {  -2101,   3050,   2281,    0,    0,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13004B8C }, /* Water Bomb Spawner */
    {   4748,   5272,   2215,    0,    0,    0, 0x1F, 0x00, { 0, 25, 0, 0 }, 0x13004B8C }, /* Water Bomb Spawner */
    {  -4298,   6442,   -753,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13004B8C }, /* Water Bomb Spawner */
    {   4736,   3202,  -1552,    0,  270,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x13004F10 }, /* Water Bomb Cannon */
    {  -4424,   3202,   4172,    0,   90,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x13004F10 }, /* Water Bomb Cannon */
    {   2128,      0,   1521,    0,    0,    0, 0x1F, 0x68, { 0, 0, 0, 0 }, 0x13004580 }, /* Koopa */
    {   -973,    801,  -1768,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {  -2375,    801,   2651,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   4940,   3202,  -1552,    0,  270,    0, 0x1F, 0xBC, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -4271,   4271,   -819,    0,   90,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {  -3942,   4271,   -374,    0,  180,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   4778,   4253,    264,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130041A4 }, /* 1-up (hidden in tree or pole) */
    {  -5200,   1545,  -1804,    0,  270,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -5728,   1669,    499,    0,  270,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    734,    424,  -1989,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2794,   4132,  -1483,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4402,   3300,   1851,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5029,   5279,   3233,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4814,   4271,   -217,    0,  180,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5728,   1669,    499,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5025,   5279,   2269,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  -4420,   3322,   3906,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -4530,   3202,   3248,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    772,   1801,  -3077,    0,  270,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -3947,   1704,   2657,    0,  270,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -5511,   5609,   4868,    0,  135,    0, 0x1F, 0x00, { 1, 0, 0, 0 }, 0x1F00147C }, /* None */
    {  -5511,   5279,   4868,    0,  154,    0, 0x1F, 0x67, { 1, 0, 0, 0 }, 0x13002BB8 }, /* Whomp King */
    {  -4359,   5279,   4186,    0,  154,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x1300866C }, /* None */
    {  -5904,   5279,   3884,    0,  154,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x1300866C }, /* None */
    {  -4523,   5279,   5438,    0,  154,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x1300866C }, /* None */
    {  -6320,   5279,   5330,    0,  154,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x1300866C }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area8_warps[] = {
    {  10,   9,   1, 0x0A, 0 },
    {  11,   9,   1, 0x0B, 0 },
    {  12,   9,   1, 0x0C, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x04C21CE4 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC270C0)),
    /* 0x04C21CE4 */ TERRAIN(/*terrainData*/ 21_b3_area8_collision),
    /* 0x04C21CE4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x04C21CE4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area9_objects[] = {
    {      3,   8796,  -7413,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {  15158,  -6549,   6281,    0,    0,    0, 0x1F, 0x00, { 30, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    -32,   7750,  -5802,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {     29,   7010,  -3818,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {     11,   6041,  -1152,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {     20,   5613,     14,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x130030A4 }, /* Moving Blue Coin */
    {     -9,   5077,   2485,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    -59,   3568,   6272,    0,   27,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  12416,    863,  16371,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  12531,    923,  16996,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   9312,  -1787,  12809,    0,  330,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  15298,  -4632,  16237,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  15299,  -4996,  14521,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  15191,  -5333,  12935,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  15088,  -6194,   9822,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  15172,  -6549,   7033,    0,  180,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area9_warps[] = {
    {  10,   9,   2, 0x0A, 0 },
    {   0,   9,   1, 0x14, 0 },
    {   1,  23,  10, 0x0B, 0 },
    {   2,  21,   9, 0x00, 0 },
    { 240,  27,  12, 0x06, 0 },
    { 241,  27,  12, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x04C21D0C */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC26FB0)),
    /* 0x04C21D0C */ TERRAIN(/*terrainData*/ 21_b3_area9_collision),
    /* 0x04C21D0C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_92),
    /* 0x04C21D0C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SLIDE),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area10_objects[] = {
    {  -2107,    970,    579,    0,  154,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -731,    752,    321,    0,  154,    0, 0x1F, 0xDC, { 0, 10, 0, 0 }, 0x1300589C }, /* None */
    {  -1131,    752,   -611,    0,  154,    0, 0x1F, 0xDC, { 0, 10, 0, 0 }, 0x1300589C }, /* None */
    {  -2085,    752,   -510,    0,  154,    0, 0x1F, 0xDC, { 0, 10, 0, 0 }, 0x1300589C }, /* None */
    {    535,    752,    457,    0,  154,    0, 0x1F, 0x64, { 0, 10, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -1951,    752,  -1279,    0,  154,    0, 0x1F, 0x64, { 0, 10, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   1870,   1851,  -1181,    0,  154,    0, 0x1F, 0x64, { 0, 10, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -1668,   3247,  -3978,    0,  154,    0, 0x1F, 0x64, { 0, 10, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   1163,   3247,  -7175,    0,  154,    0, 0x1F, 0x64, { 0, 10, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -1677,   3652, -10308,    0,  154,    0, 0x1F, 0x64, { 0, 10, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {    633,   4362, -11708,    0,  154,    0, 0x1F, 0x64, { 0, 10, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   1521,   5539, -12830,    0,  154,    0, 0x1F, 0x64, { 0, 10, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   3421,   5539, -12976,    0,  154,    0, 0x1F, 0x64, { 0, 10, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   1037,   1851,  -2388,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1940,   3247,  -4977,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {     89,   2988,  -6050,    0,    0,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x13005C3C }, /* None */
    {   -621,   3652,  -9564,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x1300589C }, /* None */
    {   2448,   5782, -12175,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   2619,   5539, -14154,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -121,   6450, -15824,    0,    0,    0, 0x1F, 0xDF, { 0, 5, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   2052,   2401,  -6355,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -1893,   8070, -12443,    0,    0,    0, 0x1F, 0x7A, { 197, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   2211,    752,    139,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2456,   1851,  -3324,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2884,   3467,  -5410,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2293,   3652, -13810,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    232,   5034, -12924,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   3376,   5539, -10219,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1373,   5539, -15988,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -640,   6450, -15159,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    -82,   6450, -14821,    0,    0,    0, 0x1F, 0x00, { 198, 0, 1, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  -2846,   3652, -14796,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area10_warps[] = {
    {  10,   9,  10, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x04C21D34 */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC26EA0)),
    /* 0x04C21D34 */ TERRAIN(/*terrainData*/ 21_b3_area10_collision),
    /* 0x04C21D34 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_56),
    /* 0x04C21D34 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area11_objects[] = {
    {    323,   1987,   7725,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {    304,   1987,   1519,    0,    0,    0, 0x1F, 0x9B, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area11_warps[] = {
    {  10,  11,   1, 0x01, 0 },
    {   0,  21,  11, 0x00, 0 },
    {   1,  27,  11, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  27,  12, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x04C21D84 */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC26C60)),
    /* 0x04C21D84 */ TERRAIN(/*terrainData*/ 21_b3_area11_collision),
    /* 0x04C21D84 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_48),
    /* 0x04C21D84 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_21_b3_area12_objects[] = {
    {      0,   1000,      0,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   6724,     99,  -6551,    0,  270,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13006C98 }, /* None */
    {  -8403,   3291, -11417,    0,  240,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13006C98 }, /* None */
    {  -2071,    424,  -9555,    0,   40,    0, 0x1F, 0x38, { 0, 0, 0, 0 }, 0x130083E4 }, /* None */
    {  -1267,    184,  -8552,    0,    0,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x13005C3C }, /* None */
    {  -6259,    768,  -5006,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   6631,   2130, -14792,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {  -9937,   4894, -11854,    0,    0,    0, 0x1F, 0xC3, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -9266,   5715,  -9001,    0,    0,    0, 0x1F, 0x7A, { 3, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -2197,    514,  -9634,    0,    0,    0, 0x1F, 0x89, { 0, 14, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2797,   3409, -11232,    0,    0,    0, 0x1F, 0x7A, { 4, 0, 0, 0 }, 0x13003E3C }, /* Star */
    { -13394,    184, -11245,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    { -13394,    784, -11245,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3867,    184, -10049,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3867,    784, -10049,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   9125,    182,  -8175,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   9125,    782,  -8175,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2320,   1834, -13771,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2320,   2404, -13771,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -1380,   -146,     64,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1380,    424,     64,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {      0,    360,      0,    0,    0,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {   3035,    454, -10379,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -9767,   3433, -11653,    0,  150,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    { -11446,   3972, -10933,    0,  205,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   -568,    184,  -8791,    0,   40,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    693,    184,  -8566,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5488,    184,  -7584,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5389,    184,  -5892,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4996,    184, -12571,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1077,    184,  -5575,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -9761,    184,  -5064,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5538,    184,  -6400,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -7515,    184, -11575,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5907,    184, -11525,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5267,   1834, -13767,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    { -11207,   1834, -14276,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    934,   -146,   -877,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5028,   1834, -14676,    0,   40,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2329,   1998, -14332,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2329,   1834, -14332,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    276,    -88,  -1076,    0,    0,    0, 0x1F, 0xC3, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -6763,    184,  -6113,    0,  158,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {    690,    359, -11518,    0,   40,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -6790,    184, -12139,    0,   40,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -9730,   1897, -13628,    0,   40,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {   1134,    251,  -8201,    0,   40,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1059,   -258,  -2171,    0,   40,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -6490,   -126,  -8992,    0,   40,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {     81, -24556,    -60,    0,    0,    0, 0x1F, 0x00, { 14, 0, 208, 224 }, 0x00401700 }, /* None */
    {     14, -24556,    -60,    0,    0,    1, 0x1F, 0x00, { 14, 1, 222, 240 }, 0x00401700 }, /* None */
    {      4, -24556,    -60,    0,    0,    0, 0x1F, 0x00, { 14, 1, 223, 208 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_21_b3_area12_warps[] = {
    {  10,   4,   1, 0x0A, 0 },
    {  11,  21,  12, 0x0C, 0 },
    {  12,  21,  12, 0x0B, 0 },
    { 240,   5,  12, 0x06, 0 },
    { 241,   5,  12, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x04C21D5C */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC26D80)),
    /* 0x04C21D5C */ TERRAIN(/*terrainData*/ 21_b3_area12_collision),
    /* 0x04C21D5C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_95),
    /* 0x04C21D5C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

