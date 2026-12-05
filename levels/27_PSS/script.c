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

#include "levels/27_PSS/header.h"


/*
 * B3313 level script for PEACH SECRET SLIDE (course id 27).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_27_pss_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D000358 },
    {  103, 0x22,  0, 0xFF, 0x0D000480 },
    {  104, 0x22,  0, 0xFF, 0x0D000214 },
    {  191, 0x22,  0, 0xFF, 0x0D0000D0 },
    {  101, 0x22,  0, 0xFF, 0x0D0005D0 },
    {  102, 0x22,  0, 0xFF, 0x0D0005EC },
    {  106, 0x22,  0, 0xFF, 0x0D000000 },
    {  107, 0x22,  0, 0xFF, 0x0D0000B8 },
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
    {  227, 0x22,  0, 0xFF, 0x09001180 },
    {   96, 0x22,  0, 0xFF, 0x09009A70 },
    {   68, 0x22,  0, 0xFF, 0x0900ABF0 },
    {    8, 0x22,  0, 0xFF, 0x0900DD30 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area1_objects[] = {
    {   -207,   -338, -12492,    0,    2,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -289,  -2512,  -1581,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   -315,  -2527,   1198,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   1323,  -4995,   2921,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   -295,  -2512,  -2074,    0,    0,    0, 0x1F, 0x89, { 0, 8, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    968,  -4995,   1367,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    590,  -4995,    149,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1340,  -4995,   1430,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1682,  -4995,    494,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1194,  -4451,     53,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   -378,  -4227,   3947,    0,    0,    0, 0x1F, 0xC3, { 0, 87, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -1994,  -4995,    939,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -2859,  -4995,   -521,    0,  180,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {   -649,  -3270,   1175,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    {   2636,  -3847,   2475,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  -1187,  -1950,   5050,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1445,  -5807,  -3904,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1210,  -4995,   -410,    0,  177,    0, 0x1F, 0xE0, { 0, 0, 0, 0 }, 0x13005BAC }, /* None */
    {    733,  -4995,   3105,    0,  181,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {    513,  -4995,   -554,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2093,  -4995,   -298,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1691,  -4995,   3724,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3209,  -4893,   1953,    0,   89,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1815,  -4995,   3846,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -289,  -4962,  -2809,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2243,  -3843,   1549,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -6506,      0, -13557,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2417,  -4278,   3984,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2604,  -3843,    505,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3198,  -4995,    467,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3233,  -4995,   4225,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3114,  -3554,   3160,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3285,  -3587,   1147,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3249,  -4995,  -1651,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2553,  -4995,  -1704,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -316,  -4602,    672,    0,    0,    0, 0x1F, 0x00, { 1, 0, 0, 0 }, 0x13003EE4 }, /* Star (Bowser Red Coins) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 119, 90, 37, 37 }, 0x1F001488 }, /* music mangler */
    {    620,  -4995,   2021,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1548,  -4995,   2067,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2313,  -4995,    321,    0,    0,    0, 0x1F, 0xE3, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 8 }, 0x1F00706C }, /* ai object */
    {  -1642,  -2460,  -5827,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {    964,  -2460,  -5977,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 119, 90, 0, 0 }, 0x1F001488 }, /* music mangler */
    {     79,  -1572, -11480,    0,  238,    0, 0x1F, 0xBC, { 0, 74, 0, 0 }, 0x13008720 }, /* None */
    {     88, -24556,    -60,    0,    0,    0, 0x1F, 0x00, { 14, 1, 90, 208 }, 0x00401700 }, /* None */
    {      7, -24556,    -60,    0,    0,    1, 0x1F, 0x00, { 14, 1, 125, 48 }, 0x00401700 }, /* None */
    {     35, -24556,    -60,    0,    0,    0, 0x1F, 0x00, { 14, 0, 250, 64 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area1_warps[] = {
    {  10,  27,   1, 0x0A, 0 },
    {  11,  27,   1, 0x0C, 0 },
    {  12,  27,   1, 0x0B, 0 },
    {  13,  27,   1, 0x0E, 0 },
    {  14,  27,   1, 0x0D, 0 },
    {   0,  27,   1, 0x0A, 0 },
    {   1,  21,   3, 0x0A, 0 },
    {   2,  27,   1, 0x0A, 0 },
    {   3,  27,   1, 0x0A, 0 },
    {   4,  27,   1, 0x0A, 0 },
    {   5,  27,   1, 0x0A, 0 },
    {   6,  27,   1, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x034879DC */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48D690)),
    /* 0x034879DC */ TERRAIN(/*terrainData*/ 27_pss_area1_collision),
    /* 0x034879DC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_42),
    /* 0x034879DC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area2_objects[] = {
    {  -2071,      0,   2478,    0,  179,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -2126,   8067, -14557,    0,   28,    0, 0x1F, 0x7A, { 6, 0, 0, 2 }, 0x13003E3C }, /* Star */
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
    {   2603,   -120,  -3814,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    827,     37,   3716,    0,  270,    0, 0x1F, 0x7C, { 0, 55, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 8 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area2_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    { 240,   9,   2, 0x0D, 0 },
    { 241,   9,   2, 0x0E, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x03487A04 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48D580)),
    /* 0x03487A04 */ TERRAIN(/*terrainData*/ 27_pss_area2_collision),
    /* 0x03487A04 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x03487A04 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area3_objects[] = {
    {     22,   2998,   8894,    0,  181,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    -98,   2697,   2914,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -3211,   1618,    133,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {      0,  -2880,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    189,   4464, -12601,    0,    0,    0, 0x1F, 0x7A, { 7, 0, 0, 2 }, 0x13003E3C }, /* Star */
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
    {   1308,   3132, -10241,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -762,   5097,  -8816,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -430,   6940,  -9436,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3225,   1618,    422,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3005,   1618,   3305,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3233,   1618,   3404,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2642,   4164, -13403,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2182,   4164, -13466,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2185,   1879,  -7937,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {     36,   1655,   9618,    0,  180,    0, 0x1F, 0x7C, { 0, 42, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 8 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    { 240,   9,   2, 0x0D, 0 },
    { 241,   9,   2, 0x0E, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x03487A2C */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48D470)),
    /* 0x03487A2C */ TERRAIN(/*terrainData*/ 27_pss_area3_collision),
    /* 0x03487A2C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x03487A2C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area4_objects[] = {
    {  -1892,   1612,   1402,    0,   93,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -3587,      0,   3463,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   6566,      0,  -7454,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   9924,   3900,  -8187,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  13367,   4020,  -7304,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  11399,   3934,  -7158,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  13351,   4020,  -7310,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4529,    230,   1671,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B70 }, /* Checkerboard elevators group */
    {  10053,   4334,  -6021,    0,   67,    0, 0x1F, 0x00, { 1, 0, 0, 0 }, 0x13001B70 }, /* Checkerboard elevators group */
    {  10157,   6454,  -8161,    0,  109,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B70 }, /* Checkerboard elevators group */
    {  11281,   1599,   -866,    0,    0,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x1300478C }, /* Chain Chomp */
    {    663,      0,   1093,    0,    0,    0, 0x1F, 0x68, { 0, 0, 0, 0 }, 0x13004580 }, /* Koopa */
    {   3057,      0,   2225,    0,    0,    0, 0x1F, 0x68, { 0, 0, 0, 0 }, 0x13004580 }, /* Koopa */
    {   6045,    793,    487,    0,    0,    0, 0x1F, 0x68, { 0, 0, 0, 0 }, 0x13004580 }, /* Koopa */
    {    349,    796,  -2176,    0,    0,    0, 0x1F, 0x68, { 0, 0, 0, 0 }, 0x13004580 }, /* Koopa */
    {   7861,   5594,  -7042,    0,    0,    0, 0x1F, 0x68, { 0, 0, 0, 0 }, 0x13004580 }, /* Koopa */
    {   8024,   5594,  -9028,    0,    0,    0, 0x1F, 0x68, { 0, 0, 0, 0 }, 0x13004580 }, /* Koopa */
    {   6601,    793,   1507,    0,  284,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {    997,    796,  -1664,    0,   76,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {  -2808,   1594,  -4803,    0,   88,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   6633,   5594,  -9052,    0,   28,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {  -1730,     82,   1383,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  11278,   1599,   -819,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  13422,   3993,  -6741,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8884,   5594,  -9139,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5831,   1599,  -4566,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5831,   1599,  -4566,    0,    0,    0, 0x1F, 0x58, { 0, 2, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   9513,   2364,  -3538,    0,    0,    0, 0x1F, 0x58, { 0, 2, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   1807,   1332,  -6976,    0,  288,    0, 0x1F, 0x58, { 0, 2, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   2158,      0,    900,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   6456,    793,    661,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  10481,    793,   1302,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  13073,   1907,   -564,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   8598,   5594,  -8461,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  11826,   7213, -11919,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -194,      0,    752,    0,    0,    0, 0x1F, 0xBC, { 0, 86, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   3064,      0,   1644,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   5649,   1554,   1324,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   6128,    793,  -2764,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    916,    793,  -4084,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   -118,   1594,  -5236,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   6951,   1599,  -4173,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   7767,   5594,  -6820,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   6219,   5594,  -9779,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  13784,   3418,  -3894,    0,   52,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B70 }, /* Checkerboard elevators group */
    {   4080,   5452, -13626,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  10705,   7213, -13330,    0,   28,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {    -78,      0,   2253,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2182,      0,    910,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1343,   1590,  -6587,    0,   42,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   9532,   2364,  -3487,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   9205,    793,    314,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  12569,   3993,  -6065,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   6310,   5594, -10257,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   7536,   5594,  -5689,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  12140,   7530, -12173,    0,    0,    0, 0x1F, 0x00, { 3, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {   7150,   6134, -10244,    0,    0,    0, 0x1F, 0x00, { 4, 13, 0, 4 }, 0x13003EFC }, /* Star (Secrets) */
    {   8349,    793,    850,    0,  294,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -1318,   1723,  -6492,    0,   40,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  11662,   4033,  -5503,    0,  294,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   8288,   5594, -10109,    0,  329,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   6302,   5594, -10283,    0,  359,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   8349,    793,    850,    0,  294,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1318,   1723,  -6492,    0,   40,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  11662,   4033,  -5503,    0,  294,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   8288,   5594, -10109,    0,  329,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   6302,   5594, -10283,    0,  359,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  10160,   4020,  -5758,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  13648,   4020, -10737,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  10750,   7543,  -8487,    0,    0,    0, 0x1F, 0x7A, { 2, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {   8050,    627,  -1637,    0,    0,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x1300478C }, /* Chain Chomp */
    {   8192,    793,   1276,    0,    0,    0, 0x1F, 0xC0, { 0, 103, 0, 0 }, 0x1300576C }, /* None */
    {   1353,    796,  -3998,    0,    0,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {  13760,   3168,  -2968,    0,  294,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x1F00706C }, /* ai object */
    {     12, -24556,    -30,    0,    0,    0, 0x1F, 0x00, { 14, 0, 181, 192 }, 0x00401700 }, /* None */
    {     71, -24556,    -30,    0,    0,    0, 0x1F, 0x00, { 14, 1, 115, 160 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area4_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    { 240,  27,   6, 0x0A, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x03487ACC */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48D010)),
    /* 0x03487ACC */ TERRAIN(/*terrainData*/ 27_pss_area4_collision),
    /* 0x03487ACC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_56),
    /* 0x03487ACC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area5_objects[] = {
    {   1523,  14308,  -2238,    0,  179,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   1412,  14308,  -3683,    0,    0,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x13005C3C }, /* None */
    {   1049,  13843,  -6450,    0,    0,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x13005C3C }, /* None */
    {   3435,  13843,  -8591,    0,    0,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x13005C3C }, /* None */
    {   4757,  15181,  -2001,    0,    0,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x13005C3C }, /* None */
    {   2195,  13629,  -7591,    0,  319,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   5084,  13629,  -4759,    0,  180,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   5817,  15181,  -2182,    0,  138,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1008,  13843,  -4682,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x1300589C }, /* None */
    {   2943,  13645,  -8212,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x1300589C }, /* None */
    {   8042,  14196,  -2994,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x1300589C }, /* None */
    {   6239,  15618,  -1401,    0,   49,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   5974,  16038,   -896,    0,    0,    0, 0x1F, 0x7A, { 5, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {    681,  13843,  -5071,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x1300589C }, /* None */
    {   1539,  14308,  -3106,    0,  191,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3655,  13645,  -7157,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x1300589C }, /* None */
    {   6060,  13869,  -4362,    0,  180,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   8053,  13068,  -3682,    0,   11,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   8251,  13249,  -3727,    0,   11,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   8452,  13430,  -3761,    0,   11,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   8597,  13618,  -3798,    0,   11,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   7273,  13068,  -3762,    0,   11,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {   7185,  14789,  -2223,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x1300589C }, /* None */
    {   5102,  13811,  -5000,    0,  180,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1523,  14308,  -2238,    0,  179,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x03487B44 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48CCE0)),
    /* 0x03487B44 */ TERRAIN(/*terrainData*/ 27_pss_area5_collision),
    /* 0x03487B44 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x03487B44 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area6_objects[] = {
    {  -1797,    812,   1558,    0,   86,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003CA4 }, /* PlaySound loop (sand) */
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
    {     43,      0,   2362,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   7106,   6294, -11768,    0,  359,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  11436,   4852,  -6936,    0,   67,    0, 0x1F, 0x00, { 1, 0, 0, 0 }, 0x13001B70 }, /* Checkerboard elevators group */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 128 }, 0x1F00706C }, /* ai object */
    {   7154,   6763, -13384,    0,  150,    0, 0x1F, 0x60, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    {   0,  27,   6, 0x00, 0 },
    {   1,  14,   3, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x03487A54 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48D360)),
    /* 0x03487A54 */ TERRAIN(/*terrainData*/ 27_pss_area6_collision),
    /* 0x03487A54 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03487A54 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area7_objects[] = {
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
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 20, 6, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   2903,   2068,    374,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2894,   1593,  -1403,    0,    0,    0, 0x1F, 0x26, { 0, 22, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -8170,   1795,  -2608,    0,  270,    0, 0x1F, 0x26, { 0, 13, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -849,   2352,   1131,    0,  120,    0, 0x1F, 0x00, { 30, 7, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {   -291,    120,     46,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    322,    120,     38,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    321,    120,    507,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -289,    120,    493,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -301,    120,    981,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    317,    120,   1006,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 25, 8, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -5901,    -96,   1144,    0,   93,    0, 0x1F, 0x00, { 50, 9, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -8167,   1795,  -2455,    0,   90,    0, 0x1F, 0x26, { 0, 12, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 22, 15, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   2889,   1451,   1866,    0,  179,    0, 0x1F, 0x00, { 30, 16, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   2714,   2822,   3551,    0,  180,    0, 0x1F, 0x26, { 0, 19, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   2563,   2822,   3548,    0,    0,    0, 0x1F, 0x26, { 0, 17, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -6175,   1795,  -2431,    0,   90,    0, 0x1F, 0x81, { 0, 12, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -6171,   1795,  -2626,    0,   90,    0, 0x1F, 0x81, { 0, 12, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -6171,   1986,  -2626,    0,   90,    0, 0x1F, 0x81, { 0, 12, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -6174,   1986,  -2432,    0,   90,    0, 0x1F, 0x81, { 0, 12, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 21, 14, 1, 25 }, 0x1F00F800 }, /* painting object */
    {   -666,   2352,   1084,    0,  120,    0, 0x1F, 0x00, { 30, 7, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1165,   2352,   1092,    0,  120,    0, 0x1F, 0x00, { 30, 7, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {   1599,   1593,  -9696,    0,  276,    0, 0x1F, 0x00, { 20, 21, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 23, 18, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 24, 20, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -2742,   1593,  -1403,    0,  180,    0, 0x1F, 0x26, { 0, 23, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -6156,   1795,  -2450,    0,   88,    0, 0x1F, 0x02, { 41, 255, 25, 130 }, 0x1F002C00 }, /* None */
    {  -6131,   1795,  -2501,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002998 }, /* Plays music track when touched (used along with penguin shortcut) */
    {   -344,   1751, -12496,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1001,   1920,  -2928,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   9010,   1932, -11950,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  10370,   1793,   -816,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -6306,   1333,   1365,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {    192,   2822,   1039,    0,  269,    0, 0x1F, 0x00, { 0, 26, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {    192,   2822,   1039,    0,  269,    0, 0x1F, 0x00, { 0, 27, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {   2963,   2068,    881,    0,    1,    0, 0x1F, 0x00, { 0, 28, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   2963,   2068,    881,    0,    1,    0, 0x1F, 0x00, { 0, 29, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {   9593,   1932,  -5056,    0,   91,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    {   0,  16,   7, 0x00, 0 },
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
    {  22,  25,   4, 0x04, 0 },
    {  23,  25,   4, 0x05, 0 },
    {  24,  27,   7, 0x00, 0 },
    {  25,  33,   6, 0x0A, 0 },
    {  26,  27,   7, 0x00, 0 },
    {  27,  27,   7, 0x00, 0 },
    {  28,  27,   7, 0x00, 0 },
    {  29,  27,   7, 0x00, 0 },
    {  30,  27,   7, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x03487A7C */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48D240)),
    /* 0x03487A7C */ TERRAIN(/*terrainData*/ 27_pss_area7_collision),
    /* 0x03487A7C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_78),
    /* 0x03487A7C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area8_objects[] = {
    {  -9827,   6042,  -5473,    0,  183,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   1113,   4437,  -8060,    0,    0,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1259,   4437,  -8060,    0,  180,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  10254,   4180,  -9686,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2514,   4180,  -1580,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4881,   4273,  -6174,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   7433,   4273,  -4218,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -7716,   5952,  -5426,    0,   88,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000B0C }, /* Door */
    {  -7710,   5952,  -5571,    0,  268,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -11752,   5952,  -5417,    0,   88,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000B0C }, /* Door */
    { -11747,   5952,  -5564,    0,  268,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000B0C }, /* Door */
    { -10664,   5952,  -4178,    0,  150,    0, 0x1F, 0x00, { 10, 141, 0, 0 }, 0x1F001444 }, /* None */
    { -10683,   5952,  -6848,    0,   29,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000B0C }, /* Door */
    { -20138,   5952,  -5425,    0,   88,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000B0C }, /* Door */
    { -20133,   5952,  -5575,    0,  268,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000B0C }, /* Door */
    { -22763,   5952,  -5425,    0,   88,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -22758,   5952,  -5567,    0,  268,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    760,   1990,  18747,    0,    0,    0, 0x1F, 0x26, { 0, 21, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    906,   1990,  18745,    0,  180,    0, 0x1F, 0x26, { 0, 20, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    161,   1723,  14022,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1530,   1723,  14068,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    155,   1723,  14833,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1514,   1723,  14790,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1527,   1723,  15352,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1512,   1723,  16104,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1519,   1723,  16658,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    166,   1723,  16651,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    166,   1723,  16108,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    170,   1723,  15372,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    160,   1723,  13549,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1516,   1723,  13495,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -203,   1723,  17486,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1897,   1723,  17531,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1859,   2859,   5761,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    113,   2859,   5780,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {     27,   4574,  -4260,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {     15,   4574,  -6188,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   2158,   4574,  -6002,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   2226,   4574,  -7231,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   3243,   4574,  -7233,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   2152,   4574,  -4722,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   4314,   4472,   -900,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   4298,   4472,    524,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   5465,   4472,    496,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   5446,   4472,   -905,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   4765,   4272,  -1262,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4915,   4272,  -1262,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    893,   3255,   4724,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1043,   3255,   4724,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -560,   2723,   8382,    0,  124,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -475,   2723,   5920,    0,   52,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   2273,   2723,   8388,    0,  232,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   2366,   2723,   5922,    0,  302,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -8859,   5952,  -6814,    0,  330,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -8859,   5952,  -4177,    0,  210,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -1610,   2823,   9196,    0,  120,    0, 0x00, 0x00, { 102, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   3416,   2823,   9028,    0,  232,    0, 0x00, 0x00, { 103, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -12395,   6145,  -9127,    0,   30,    0, 0x00, 0x00, { 102, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   3832,   4792,  -5719,    0,  270,    0, 0x00, 0x00, { 103, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -7621,   6145,  -9720,    0,  330,    0, 0x00, 0x00, { 102, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   9756,   4421,  -4543,    0,  268,    0, 0x00, 0x00, { 105, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4554,   4331,  -9083,    0,    0,    0, 0x00, 0x00, { 105, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 105, 5, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 106, 6, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 107, 7, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 108, 8, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 109, 9, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 110, 11, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 111, 12, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -9217,   5952,  -7726,    0,   29,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2715,   4259,  -3882,    0,  180,    0, 0x1F, 0x00, { 30, 29, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1491,   2544,   5125,    0,   52,    0, 0x1F, 0x00, { 0, 16, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {   3424,   2545,   5551,    0,   31,    0, 0x1F, 0x00, { 0, 25, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {   4035,   4273,  -5534,    0,    0,    0, 0x1F, 0x00, { 0, 18, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   4864,   4273,    595,    0,    0,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   3664,   4447,  -2969,    0,  270,    0, 0x1F, 0x26, { 0, 22, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   3664,   4447,  -2821,    0,   90,    0, 0x1F, 0x26, { 0, 23, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -21229,   5822,  -5497,    0,    0,    0, 0x1F, 0x00, { 0, 24, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 112, 28, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   4024,   4403,  -5972,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   4027,   4403,  -5099,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   5838,   2429,  -3209,    0,    0,    0, 0x1F, 0x00, { 100, 30, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   6049,   2429,  -3199,    0,    0,    0, 0x1F, 0x00, { 100, 30, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   2092,   4587,  -5426,    0,  182,    0, 0x1F, 0x00, { 0, 31, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {   2092,   4587,  -5426,    0,  182,    0, 0x1F, 0x00, { 0, 32, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    { -17205,   6360,  -3385,    0,  180,    0, 0x1F, 0xB2, { 216, 0, 0, 0 }, 0x13007EC8 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 120, 0, 126, 200 }, 0x1F001970 }, /* None */
    { -21844,   5952,  -5505,    0,   90,    0, 0x1F, 0x00, { 0, 33, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    { -21844,   5952,  -5505,    0,   90,    0, 0x1F, 0x00, { 0, 34, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {   3105,   2722,   5068,    0,   31,    0, 0x1F, 0x00, { 0, 35, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   3105,   2722,   5068,    0,   31,    0, 0x1F, 0x00, { 0, 36, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {  -1112,   2639,   5441,    0,  232,    0, 0x1F, 0x00, { 0, 37, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -1112,   2639,   5441,    0,  232,    0, 0x1F, 0x00, { 0, 38, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    { -17267,   6360,  -5484,    0,  180,    0, 0x1F, 0x00, { 0, 39, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -7791,   6071,  -8550,    0,  150,    0, 0x1F, 0x00, { 0, 40, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -7791,   6071,  -8550,    0,  151,    0, 0x1F, 0x00, { 0, 41, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area8_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    {   0,  27,   8, 0x00, 0 },
    {   1,   6,  14, 0x09, 0 },
    {   2,   6,  14, 0x08, 0 },
    {   3,   9,   4, 0x14, 0 },
    {   4,   9,   4, 0x15, 0 },
    {  20,  25,   2, 0x04, 0 },
    {  21,  25,   2, 0x03, 0 },
    {   5,  12,   4, 0x0A, 0 },
    {   6,  24,   9, 0x0A, 0 },
    {   7,  24,  12, 0x0A, 0 },
    {   8,  12,  10, 0x0A, 0 },
    {   9,  25,  13, 0x0A, 0 },
    {  11,  23,  13, 0x0A, 0 },
    {  12,  31,  14, 0x0A, 0 },
    {  13,  15,  10, 0x0A, 0 },
    {  14,  20,  10, 0x0A, 0 },
    {  15,  20,   9, 0x0A, 0 },
    {  16,  10,   7, 0x0A, 0 },
    {  17,  23,  12, 0x0A, 0 },
    {  18,  12,  12, 0x04, 0 },
    {  19,   6,  13, 0x02, 0 },
    {  22,   6,   8, 0x0E, 0 },
    {  23,   6,   8, 0x0F, 0 },
    {  24,   5,   8, 0x0A, 0 },
    {  25,  11,   8, 0x0A, 0 },
    {  26,   4,   8, 0x0A, 0 },
    {  27,   8,  11, 0x0A, 0 },
    {  28,  31,  10, 0x0A, 0 },
    {  29,  23,   9, 0x0A, 0 },
    { 242,   5,  12, 0x05, 0 },
    {  30,  18,   9, 0x0A, 0 },
    {  31,  27,   8, 0x00, 0 },
    {  32,  27,   8, 0x00, 0 },
    {  33,  27,   8, 0x00, 0 },
    {  34,  27,   8, 0x00, 0 },
    {  35,  27,   8, 0x00, 0 },
    {  36,  27,   8, 0x00, 0 },
    {  37,  27,   8, 0x00, 0 },
    {  38,  27,   8, 0x00, 0 },
    {  39,  27,   8, 0x00, 0 },
    {  40,  27,   8, 0x00, 0 },
    {  41,  27,   8, 0x00, 0 },
    { 240,  27,   8, 0x27, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_27_pss_area8_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x03487AA4 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48D120)),
    /* 0x03487AA4 */ TERRAIN(/*terrainData*/ 27_pss_area8_collision),
    /* 0x03487AA4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_86),
    /* 0x03487AA4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area9_objects[] = {
    { -12481,   5952,  -2098,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    { -12923,   5952,    -80,    0,  150,    0, 0x1F, 0x60, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 130 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x03487AF4 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48CF00)),
    /* 0x03487AF4 */ TERRAIN(/*terrainData*/ 27_pss_area9_collision),
    /* 0x03487AF4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_102),
    /* 0x03487AF4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area10_objects[] = {
    {  -1193,    561,   7327,    0,  123,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   9808,    921,  -7122,    0,  150,    0, 0x1F, 0x60, { 0, 0, 2, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 0, 0, 128 }, 0x1F00706C }, /* ai object */
    {  -1193,    561,   7327,    0,  123,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area10_warps[] = {
    {  10,   9,  13, 0x01, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x03487B1C */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48CDF0)),
    /* 0x03487B1C */ TERRAIN(/*terrainData*/ 27_pss_area10_collision),
    /* 0x03487B1C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_113),
    /* 0x03487B1C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area11_objects[] = {
    {  -3170,    631,  -3670,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {  -2105,   -369,   2312,    0,   45,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    860,   -369,  -1494,    0,    0,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1741,   -369,    248,    0,  270,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2705,   -369,   -718,    0,  180,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2647,   -369,   1195,    0,    0,    0, 0x1F, 0xC3, { 0, 18, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -2297,   -369,   1321,    0,    0,    0, 0x1F, 0x82, { 0, 0, 0, 0 }, 0x13004218 }, /* Breakable Box (Small) */
    {  -2976,   -369,   1424,    0,    0,    0, 0x1F, 0x81, { 0, 2, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {      0,   2580,   -330,    0,    0,    0, 0x1F, 0x7A, { 199, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {      0,    630,      0,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -2808,   -369,   2072,    0,    0,    0, 0x1F, 0x81, { 0, 3, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -2826,   -369,   2090,    0,  180,    0, 0x1F, 0xC3, { 0, 36, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -2665,   -369,     29,    0,  311,    0, 0x1F, 0xC3, { 0, 39, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -2237,    216,   -305,    0,   90,    0, 0x1F, 0xC3, { 0, 42, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -2478,    216,   -240,    0,  270,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1945,   -369,  -2283,    0,  270,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,   1829,   1006,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {      0,  -5000,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    {  -2905,  -1059,  -2705,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  -5828,  -1059,   3535,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4810,  -1059,  -4915,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2826,   -747,   2837,    0,    0,    0, 0x1F, 0x00, { 0, 250, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {  -4445,  -1440,  -1656,    0,  180,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {  -4446,   -369,  -1152,    0,  180,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {      0,   1794,   1999,    0,  180,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {  -4903,     -9,   -937,    0,    0,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {      0,   1590,      0,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {      0,   1920,   -330,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   3296,   -391,  -3031,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  -2067,  -2889,    626,    0,    0,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1009,  -3165,   2684,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,   1437,   2700,    0,    0,    0, 0x1F, 0x00, { 0, 90, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   2704,   1340,   2579,    0,    0,    0, 0x1F, 0x7A, { 200, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   1776,    860,    251,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2327,   -368,  -1438,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2327,   -368,  -2463,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3313,   -391,  -3622,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3144,   -391,  -2433,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {      0,   1769,   1006,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    281,   -368,  -2264,    0,    0,    0, 0x1F, 0x81, { 0, 2, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {   1389,   -368,  -1900,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {    860,   -308,  -2695,    0,    0,    0, 0x1F, 0x82, { 0, 0, 0, 0 }, 0x13004218 }, /* Breakable Box (Small) */
    {  -1600,  -1113,  -2148,    0,   90,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1021,  -1113,  -2324,    0,    0,    0, 0x1F, 0xC3, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -3918,   -369,   -970,    0,  180,    0, 0x1F, 0xC3, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -2976,   -369,   1424,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2836,    983,   -241,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -625,   -369,  -1566,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2071,  -3347,  -2147,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    860,   -368,  -2930,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2601,    -21,   1368,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1237,    552,  -1967,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {      0,    548,   2509,    0,    0,    0, 0x1F, 0x00, { 201, 0, 1, 0 }, 0x13003EE4 }, /* Star (Bowser Red Coins) */
    {  -2829,   -369,    615,    0,    0,    0, 0x1F, 0xD4, { 0, 1, 0, 0 }, 0x130040EC }, /* 1-up mushroom (enable when behavior 0x13004124 is touched) */
    {   3155,   -391,  -3379,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   3144,     59,  -2433,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130041A4 }, /* 1-up (hidden in tree or pole) */
    {    860,   -368,  -2430,    0,  180,    0, 0x1F, 0xC3, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   2823,   -368,     17,    0,  315,    0, 0x1F, 0xC3, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   2676,    236,    368,    0,  315,    0, 0x1F, 0x81, { 0, 3, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {   2049,    236,    192,    0,   45,    0, 0x1F, 0x81, { 0, 2, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {   2129,   -309,   -534,    0,    0,    0, 0x1F, 0x82, { 0, 0, 0, 0 }, 0x13004218 }, /* Breakable Box (Small) */
    {   2129,    236,   -534,    0,    0,    0, 0x1F, 0x82, { 0, 0, 0, 0 }, 0x13004218 }, /* Breakable Box (Small) */
    {   2751,    236,   -203,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   -711,   -369,  -2277,    0,    0,    0, 0x1F, 0x82, { 0, 0, 0, 0 }, 0x13004218 }, /* Breakable Box (Small) */
    {   1471,   -369,   2023,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    860,    609,  -2269,    0,    0,    0, 0x1F, 0x89, { 0, 4, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2458,    977,    251,    0,    0,    0, 0x1F, 0x89, { 0, 4, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2829,   -369,    615,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004124 }, /* Trigger for hidden 1-up */
    {     -6,   -369,   -429,    0,  172,    0, 0x1F, 0x60, { 0, 0, 0, 0 }, 0x13008294 }, /* None */
    {  -1003,  -1105,    499,    0,    0,    0, 0x1F, 0x00, { 4, 252, 1, 1 }, 0x004052F4 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 119, 149, 0, 0 }, 0x1F001488 }, /* music mangler */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -3273,   -369,  -2819,    0,    0,    0, 0x1F, 0xBC, { 0, 74, 0, 0 }, 0x13008720 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area11_warps[] = {
    {  10,  27,  11, 0x0A, 0 },
    {  11,  27,  11, 0x0C, 0 },
    {  12,  27,  11, 0x0B, 0 },
    { 240,  27,  12, 0x06, 0 },
    { 241,  27,  12, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x03487B6C */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48CBC0)),
    /* 0x03487B6C */ TERRAIN(/*terrainData*/ 27_pss_area11_collision),
    /* 0x03487B6C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_48),
    /* 0x03487B6C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area12_objects[] = {
    {   -229,   4801,  -5738,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -520,      0,   3635,    0,    0,    0, 0x1F, 0x44, { 0, 0, 0, 0 }, 0x13008344 }, /* None */
    {   7119,      0,  -1110,    0,    0,    0, 0x1F, 0x44, { 0, 0, 0, 0 }, 0x13008344 }, /* None */
    {  -9563,      0,  -2855,    0,    0,    0, 0x1F, 0x44, { 0, 0, 0, 0 }, 0x13008344 }, /* None */
    {  -3168,      0, -13964,    0,    0,    0, 0x1F, 0x44, { 0, 0, 0, 0 }, 0x13008344 }, /* None */
    {   6308,      0, -12864,    0,    0,    0, 0x1F, 0x44, { 0, 0, 0, 0 }, 0x13008344 }, /* None */
    { -10015,   1380,  -7340,    0,    0,    0, 0x1F, 0x44, { 0, 0, 0, 0 }, 0x13008344 }, /* None */
    {  -8759,   4590, -16641,    0,    0,    0, 0x1F, 0x44, { 0, 0, 0, 0 }, 0x13008344 }, /* None */
    { -11848,   4770,   -267,    0,    0,    0, 0x1F, 0x44, { 0, 0, 0, 0 }, 0x13008344 }, /* None */
    { -11543,  10530,   4805,    0,    0,    0, 0x1F, 0x44, { 0, 0, 0, 0 }, 0x13008344 }, /* None */
    {  -2543,   -803,  -6498,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   2361,   -803,  -6574,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   -282,   -803,  -8463,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -1710,   -803,  -3541,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   1379,   -803,  -3500,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   -229,    -29,  -5738,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   -229,    -29,  -5738,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {   -229,   -779,  -5738,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -8968,  -1487, -13306,    0,    0,    0, 0x1F, 0x00, { 1, 203, 13, 12 }, 0x1F0018E0 }, /* None */
    {  -8535,  -1487, -13160,    0,   61,    0, 0x1F, 0x7C, { 0, 146, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -8968,  -1487, -13306,    0,    0,    0, 0x1F, 0x47, { 0, 8, 0, 0 }, 0x130073E0 }, /* None */
    {  10303,  10530,  10981,    0,    0,    0, 0x1F, 0x44, { 0, 0, 0, 0 }, 0x13008344 }, /* None */
    {   -229,   -779,  -5738,    0,    0,    0, 0x1F, 0x00, { 0, 117, 0, 0 }, 0x1300720C }, /* None */
    {   -229,   -779,  -5738,    0,    0,    0, 0x1F, 0x00, { 1, 252, 1, 0 }, 0x004052F4 }, /* None */
    {   -229,   -779,  -5738,    0,    0,    0, 0x1F, 0x00, { 30, 89, 0, 0 }, 0x1F001444 }, /* None */
    {   -229,   4801,  -5738,    0,    0,    0, 0x1F, 0x00, { 0, 9, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 119, 0, 37, 37 }, 0x1F001488 }, /* music mangler */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   -229,   -779,  -5267,    0,  178,    0, 0x1F, 0x7C, { 0, 16, 0, 0 }, 0x13008720 }, /* None */
    {    317,   -806,  -5584,    0,    0,    0, 0x1F, 0x08, { 0, 0, 0, 0 }, 0x1300875C }, /* None */
    {  -4612,   -873,  -7160,    0,    0,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {  -7760,  -1487, -12358,    0,  218,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {     54, -32748,     60,    0,    0,    0, 0x1F, 0x00, { 14, 1, 53, 64 }, 0x00401700 }, /* None */
    {     75, -32748,     60,    0,    0,    1, 0x1F, 0x00, { 14, 1, 195, 208 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area12_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    {   0,  27,  12, 0x00, 0 },
    {   1,  23,  10, 0x0A, 0 },
    {   2,  29,   3, 0x0A, 0 },
    {   3,  21,  11, 0x0A, 0 },
    {   4,  28,  13, 0x0A, 0 },
    {   5,   4,  11, 0x0A, 0 },
    {   6,  14,   3, 0x0A, 0 },
    {   7,  27,  12, 0x00, 0 },
    {   8,  11,  10, 0x0D, 0 },
    {   9,  27,  12, 0x00, 0 },
    {  11,  29,  12, 0x00, 0 },
    {  12,  13,   0, 0x0A, 0 },
    {  13,  27,  14, 0x0A, 0 },
    {  14,  29,  12, 0x00, 0 },
    {  15,  27,  12, 0x10, 0 },
    {  16,  27,  12, 0x0F, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  27,  12, 0x09, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x03487BE8 */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48C870)),
    /* 0x03487BE8 */ TERRAIN(/*terrainData*/ 27_pss_area12_collision),
    /* 0x03487BE8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03487BE8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area13_objects[] = {
    {    312,   1987,    249,    0,  180,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    309,   1987,   1192,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    337,   1987,   6717,    0,  180,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130084F4 }, /* None */
    {    337,   2325,   6717,    0,  180,    0, 0x1F, 0x00, { 26, 0, 1, 0 }, 0x1F00147C }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area13_warps[] = {
    {  10,  28,  13, 0x01, 0 },
    { 240,  27,  12, 0x06, 0 },
    { 241,  27,  12, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x03487B98 */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48CAA0)),
    /* 0x03487B98 */ TERRAIN(/*terrainData*/ 27_pss_area13_collision),
    /* 0x03487B98 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x03487B98 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_27_pss_area14_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {    415, -10700,   1415,    0,    0,    0, 0x1F, 0x00, { 200, 2, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   8645,   1380,   2877,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   8645,      0,   2877,    0,    0,    0, 0x00, 0x00, { 10, 144, 4, 0 }, 0x1F001444 }, /* None */
    {   8645,      0,   2877,    0,    0,    0, 0x1F, 0x00, { 200, 4, 0, 0 }, 0x13005750 }, /* bbh warp */
    {   8645,      0,   2877,    0,    0,    0, 0x1F, 0x00, { 100, 0, 1, 0 }, 0x1F001660 }, /* None */
    {    415, -10700,   1415,    0,    0,    0, 0x1F, 0x00, { 200, 7, 0, 0 }, 0x13007918 }, /* None */
    {   8627,      0,  -4323,    0,    0,    0, 0x00, 0x00, { 10, 144, 4, 0 }, 0x1F001444 }, /* None */
    {   8627,      0,  -4323,    0,    0,    0, 0x1F, 0x00, { 200, 4, 0, 0 }, 0x13005750 }, /* bbh warp */
    {   8627,      0,  -4323,    0,    0,    0, 0x1F, 0x00, { 100, 0, 1, 0 }, 0x1F001660 }, /* None */
    {   8627,    930,  -4323,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   8627,      0,  -4323,    0,    0,    0, 0x00, 0x00, { 10, 144, 4, 0 }, 0x1F001444 }, /* None */
    {    229,  -7600,   1483,    0,  159,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_27_pss_area14_warps[] = {
    {  10,   7,  12, 0x0A, 0 },
    {   0,   6,   5, 0x04, 0 },
    {   1,   6,   5, 0x02, 0 },
    {   2,  27,  14, 0x03, 0 },
    {   3,  31,  15, 0x00, 0 },
    {   4,  27,  12, 0x0A, 0 },
    {   5,   6,   0, 0x0A, 0 },
    {   6,  27,  14, 0x06, 0 },
    {   7,  27,  14, 0x06, 0 },
    {   8,  29,  12, 0x00, 0 },
    {   9,  29,  12, 0x00, 0 },
    {  11,  29,  12, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  27,  12, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x03487BC0 */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x48C990)),
    /* 0x03487BC0 */ TERRAIN(/*terrainData*/ 27_pss_area14_collision),
    /* 0x03487BC0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03487BC0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

