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

#include "levels/05_C4/header.h"


/*
 * B3313 level script for COOL COOL MOUNTAIN (course id 5).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_05_c4_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D0000DC },
    {  101, 0x22,  0, 0xFF, 0x0D000394 },
    {  102, 0x22,  0, 0xFF, 0x0D00001C },
    {  103, 0x22,  0, 0xFF, 0x0D000000 },
    {  104, 0x22,  0, 0xFF, 0x0D000230 },
    {  206, 0x22,  0, 0xFF, 0x0D0001A0 },
    {   84, 0x21,  4, 0xFF, 0x05002E00 },
    {   85, 0x22,  0, 0xFF, 0x0C000048 },
    {   86, 0x21,  1, 0xFF, 0x05003120 },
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
    {    3, 0x22,  0, 0xFF, 0x09001400 },
    {    4, 0x22,  0, 0xFF, 0x09002800 },
    {   76, 0x22,  0, 0xFF, 0x090033D0 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area1_objects[] = {
    {    301,    270,   -377,    0,   91,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   5432,    533,  -6523,    0,    0,    0, 0x1F, 0x00, { 30, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   5460,    907,  -6899,    0,  360,    0, 0x1F, 0xC3, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   4246,    334,  -4398,    0,   90,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4248,    334,  -4550,    0,  270,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   6630,    334,  -4399,    0,   90,    0, 0x1F, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   6632,    334,  -4551,    0,  270,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4536,    334,  -9112,    0,  180,    0, 0x1F, 0x26, { 0, 6, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   6346,    919,  -6630,    0,    0,    0, 0x1F, 0x89, { 0, 8, 0, 0 }, 0x13002250 }, /* [!] Box */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 42, 7, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      3,    170,    -97,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   5459,    840,  -5185,    0,  180,    0, 0x1F, 0x00, { 0, 9, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   5459,    840,  -5185,    0,  180,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   5459,    840,  -5185,    0,  180,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area1_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    {   0,   5,   2, 0x00, 0 },
    {   1,   4,   6, 0x0A, 0 },
    {   2,  33,   8, 0x0B, 0 },
    {   3,  33,   8, 0x0A, 0 },
    {   4,  24,   3, 0x0C, 0 },
    {   5,  24,   3, 0x0B, 0 },
    {   6,  12,   6, 0x03, 0 },
    {   7,   8,   3, 0x03, 0 },
    {   8,   5,   2, 0x00, 0 },
    {   9,   5,   1, 0x00, 0 },
    {  11,   5,   1, 0x00, 0 },
    {  12,   5,   1, 0x00, 0 },
    { 240,   5,   1, 0x09, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x01C850F4 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8AC70)),
    /* 0x01C850F4 */ TERRAIN(/*terrainData*/ 05_c4_area1_collision),
    /* 0x01C850F4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_58),
    /* 0x01C850F4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area2_objects[] = {
    {   -470,   -329,  -1649,    0,    0,    0, 0x1F, 0x26, { 0, 7, 0, 38 }, 0x13000AFC }, /* Door (warping) */
    {  -2989,   -680,   4242,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -318,   -329,  -1650,    0,  182,    0, 0x1F, 0x26, { 0, 8, 0, 38 }, 0x13000AFC }, /* Door (warping) */
    {  -1125,   -396,   3509,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6080,   -689,  -1092,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2433,   -499,   3046,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5528,   -788,   4837,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5669,   -847,   2377,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -500,   -533,   5098,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1094,   -921,   4895,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2329,   -718,   4482,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    751,   -772,   3561,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5855,   -923,   1723,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5481,   -715,    405,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5151,   -606,  -1760,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5649,   -607,  -1348,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   6105,   -642,   -162,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6567,   -880,   2617,    0,  251,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C90 }, /* Ambient Sounds? */
    {   3255,   -441,  -7332,    0,  251,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C90 }, /* Ambient Sounds? */
    {   6202,   -357,  -2855,    0,  110,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C90 }, /* Ambient Sounds? */
    {  -3526,   5280,  -2081,    0,   38,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C90 }, /* Ambient Sounds? */
    {  -6753,   -719,   -614,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5984,   -772,    902,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2757,    150,   3541,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  -4976,   -165,   5121,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {    131,    221,   4606,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  -6543,    227,   5333,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   -495,    366,   3997,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  -1302,   -165,   5203,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x13005598 }, /* Three butterflies group (2 turn into bombs, 1 gives a mushroom) */
    {    361,   -613,   4183,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    682,   -820,  -7314,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1497,   -832,  -7305,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -549,   -161,  -8167,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   3326,  -1084,  -9043,    0,  261,    0, 0x1F, 0x00, { 40, 18, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   3347,  -1084,  -8981,    0,  261,    0, 0x1F, 0x00, { 40, 18, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   3448,  -1084,  -8928,    0,  261,    0, 0x1F, 0x00, { 40, 18, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   2286,  -1084,  -8646,    0,  281,    0, 0x1F, 0x7C, { 0, 70, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -2273,   -165,   6599,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x13005598 }, /* Three butterflies group (2 turn into bombs, 1 gives a mushroom) */
    {   -231,   2740,    744,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5556,   -437,  -2947,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2817,   -917,   2036,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1574,   -842,   2705,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6989,   -876,   2996,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6702,   -669,   5072,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    275,   2682,  -3792,    0,  353,    0, 0x1F, 0x00, { 0, 40, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {   -375,  -1380,  -1199,    0,    0,    0, 0x1F, 0x00, { 0, 26, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   6099,   -267,  -3826,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -359,  -1886,   -368,    0,    0,    0, 0x1F, 0x00, { 0, 39, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   5124,   4020,   5280,    0,  226,    0, 0x1F, 0x00, { 0, 35, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {  -4206,  -3014,  -4325,    0,    0,    0, 0x1F, 0x00, { 0, 27, 0, 0 }, 0x13002F6C }, /* Warp (Mario Start 3) */
    {  -5165,   -796,   2001,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1824,   -880,   6514,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2286,  -1084,  -8646,    0,  281,    0, 0x1F, 0x7C, { 0, 70, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -4196,  -3014,  -4338,    0,    0,    0, 0x1F, 0x00, { 30, 43, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -3713,  -1009,  -4434,    0,  270,    0, 0x1F, 0x26, { 0, 44, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,  -1260,      0,    0,    0,    0, 0x1F, 0x00, { 0, 47, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 32 }, 0x1F00706C }, /* ai object */
    {   -388,   -964, -12692,    0,    0,    0, 0x1F, 0x26, { 1, 40, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1999,    750,   3587,    0,    0,    0, 0x1F, 0x00, { 36, 40, 128, 1 }, 0x1F001400 }, /* None */
    {   -578,    750,  -8246,    0,    0,    0, 0x1F, 0x00, { 36, 40, 128, 1 }, 0x1F001400 }, /* None */
    {   -470,   -591,  -5168,    0,  357,    0, 0x1B, 0x26, { 1, 52, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -319,   -591,  -5165,    0,  180,    0, 0x1B, 0x26, { 1, 51, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -319,   -591,  -5165,    0,  180,    0, 0x1D, 0x26, { 1, 16, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -470,   -591,  -5168,    0,  357,    0, 0x1D, 0x26, { 1, 17, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4762,   -450,  -4559,    0,    0,    0, 0x1F, 0x00, { 80, 81, 64, 1 }, 0x1F001400 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area2_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    {   0,  24,   1, 0x00, 0 },
    {   7,  16,   4, 0x18, 0 },
    {   8,  16,   8, 0x17, 0 },
    {   1,  14,   5, 0x0A, 0 },
    {   2,  28,   6, 0x0A, 0 },
    {   3,   7,   3, 0x0A, 0 },
    {   4,  11,   7, 0x0A, 0 },
    {   5,  14,   6, 0x0A, 0 },
    {   6,  33,   1, 0x0A, 0 },
    {   9,  10,   3, 0x0A, 0 },
    {  11,  26,   2, 0x0A, 0 },
    {  12,  14,   4, 0x05, 0 },
    {  13,  26,   1, 0x0A, 0 },
    {  14,  13,   3, 0x0A, 0 },
    {  15,  36,   6, 0x0A, 0 },
    {  16,   9,   6, 0x1B, 0 },
    {  17,   9,   6, 0x1A, 0 },
    {  18,  23,   1, 0x0A, 0 },
    {  19,  29,   1, 0x0A, 0 },
    {  20,  26,   3, 0x0A, 0 },
    {  21,  11,   3, 0x0A, 0 },
    {  22,  22,   2, 0x0A, 0 },
    {  23,  19,   1, 0x0A, 0 },
    {  24,  22,   2, 0x0A, 0 },
    {  25,  16,   6, 0x05, 0 },
    {  26,   8,   3, 0x04, 0 },
    {  27,  16,   7, 0x0A, 0 },
    {  28,  18,   4, 0x0A, 0 },
    {  29,  33,   2, 0x0A, 0 },
    {  30,  15,   2, 0x0A, 0 },
    {  31,   9,   4, 0x0A, 0 },
    {  32,  14,   4, 0x07, 0 },
    {  33,  14,   4, 0x06, 0 },
    {  34,  16,   3, 0x0A, 0 },
    {  35,  23,   6, 0x0A, 0 },
    {  36,  25,   1, 0x0A, 0 },
    {  37,  28,   6, 0x0A, 0 },
    {  38,  34,   4, 0x0A, 0 },
    {  39,  16,   5, 0x0A, 0 },
    {  40,  33,   7, 0x0A, 0 },
    {  41,   5,   2, 0x0A, 0 },
    {  42,  23,   2, 0x0A, 0 },
    {  43,  19,   2, 0x0A, 0 },
    {  44,  29,   5, 0x0A, 0 },
    {  45,  13,   6, 0x0A, 0 },
    {  46,  17,   5, 0x0A, 0 },
    {  47,  13,   1, 0x00, 0 },
    {  48,  34,   1, 0x0A, 0 },
    {  49,  15,   6, 0x0A, 0 },
    {  50,   9,   3, 0x0A, 0 },
    {  51,   9,   6, 0x05, 0 },
    {  52,   9,   6, 0x04, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x01C852B4 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8A070)),
    /* 0x01C852B4 */ TERRAIN(/*terrainData*/ 05_c4_area2_collision),
    /* 0x01C852B4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x01C852B4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area3_objects[] = {
    {   8614,   -590, -16404,    0,   38,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   4881,   1424,  -8555,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4564,  -5040,  -3116,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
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
    {    720,   1424,  -5149,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2187,   3669,  -1649,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -4142,   6679,  -7110,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4354,   1424,  -9287,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {    905,   1814,  -5109,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   5565,   1041,  -5875,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   1524,   2901,  -6102,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   -522,   4011,  -8047,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -6191,   7410,  -7250,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    { -10768,  11696, -12412,    0,   86,    0, 0x1F, 0x7A, { 31, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {  -3214,   6679, -11809,    0,    0,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {  -5226,   6679, -10534,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -5224,   6867, -10723,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -5222,   7052, -10923,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -5224,   7236, -11124,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -5221,   7432, -11311,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -5227,   7619, -11521,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -5224,   7813, -11717,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -5221,   8003, -11915,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -5224,   8200, -12115,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -5224,   8405, -12300,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -5224,   8604, -12481,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   9673,   -228, -15119,    0,   38,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  10289,    259, -13234,    0,  309,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3509,   1424,  -2791,    0,  309,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   6582,    676, -10281,    0,  309,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4859,    861,  -8871,    0,  309,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1877,   2848,  -7643,    0,  309,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -672,   3669,  -6412,    0,  309,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -723,   3669,  -9314,    0,  309,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5869,   6679,  -4287,    0,  309,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -6424,   6679,  -4420,    0,  309,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2679,   6679, -12380,    0,  309,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -4344,   6679,  -8420,    0,  309,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -7126,   9014, -11913,    0,  309,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5485,   9014, -13923,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -5880,   9014, -14296,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -5432,   9014, -13365,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -5465,   9014, -12838,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -6318,   9014, -14672,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -6775,   9014, -15070,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -5485,   9014, -12340,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -6208,   9014, -13699,    0,    0,    0, 0x1F, 0x8C, { 0, 0, 0, 0 }, 0x13002568 }, /* Blue Coins Switch */
    {   2950,   1784,  -2177,    0,   39,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1798,   2354,  -5393,    0,   39,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -1681,   4905,  -9685,    0,   39,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2629,   5865,  -9832,    0,   39,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2481,   6975, -12901,    0,   39,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -5441,   6975,  -2408,    0,   39,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -5753,   9254,  -9955,    0,   39,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4686,   6679,  -5665,    0,  126,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {  -7272,   9014,  -9595,    0,  126,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 8 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    { 240,   9,   2, 0x0D, 0 },
    { 241,   9,   2, 0x0E, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x01C85120 */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8AB60)),
    /* 0x01C85120 */ TERRAIN(/*terrainData*/ 05_c4_area3_collision),
    /* 0x01C85120 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_96),
    /* 0x01C85120 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area4_objects[] = {
    {   -846,   -276,   9886,    0,  181,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 3, 1, 0, 0 }, 0x1F00706C }, /* ai object */
    {   -520,   -496,   7543,    0,  212,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -972,   -247,   6774,    0,  212,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   -307,   -247,   5751,    0,  212,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -1290,    300,   2866,    0,  212,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   -480,    -98,   4181,    0,  212,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1147,    121,   3049,    0,  212,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1269,    300,   3449,    0,  212,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1381,   -517,   1917,    0,  212,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1143,   -517,    284,    0,  212,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1553,   -142,  -5063,    0,  212,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   -716,   -142,  -6447,    0,  212,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {     72,   -142,  -2390,    0,  212,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -1371,   1407, -10158,    0,  212,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   -447,   1407, -12500,    0,  212,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {     22,    910, -12343,    0,  275,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {     63,    910, -10645,    0,  275,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {    327,   -731,  -5251,    0,  275,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {    -51,   -731,   -904,    0,  275,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  -1623,   -731,  -3591,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  -1869,    910,  -9538,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  -1958,    910, -11496,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   -594,   1098, -10519,    0,   90,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   -306,   -495,  -5141,    0,   90,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -4220,   1228, -13150,    0,  212,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1339,    -55,  10057,    0,    0,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   -675,   1426,  -8060,    0,    0,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -5246,   1228, -11843,    0,   97,    0, 0x1F, 0x7C, { 0, 136, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   -561,   1298, -14707,    0,   90,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 4, 0 }, 0x1F00706C }, /* ai object */
    {  -4330,   1517, -14538,    0,   22,    0, 0x1F, 0x89, { 0, 10, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   -385,   3347, -16371,    0,   22,    0, 0x1F, 0x7A, { 3, 10, 0, 0 }, 0x13003E3C }, /* Star */
    {   -541,   1228, -13978,    0,   90,    0, 0x1F, 0x55, { 0, 1, 0, 0 }, 0x130001CC }, /* Cap Switch (grouped object) */
    {  -5057,   1228, -11099,    0,  120,    0, 0x00, 0xFB, { 0, 127, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {     60, -24556,    -60,    0,    0,    0, 0x1F, 0x00, { 14, 0, 217, 48 }, 0x00401700 }, /* None */
    {     82, -24556,    -60,    0,    0,    1, 0x1F, 0x00, { 14, 0, 242, 32 }, 0x00401700 }, /* None */
    {    138, -24556,    -60,    0,    0,    2, 0x1F, 0x00, { 14, 0, 247, 64 }, 0x00401700 }, /* None */
    {     38, -24556,    -60,    0,    0,    0, 0x1F, 0x00, { 14, 1, 93, 240 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    {   0,   7,   4, 0x00, 0 },
    {   1,  26,   5, 0x0A, 0 },
    {   2,  29,   3, 0x0A, 0 },
    { 243,  17,   8, 0x0A, 0 },
    { 240,  24,   3, 0x25, 0 },
    { 241,  24,   3, 0x26, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x01C8523C */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8A3C0)),
    /* 0x01C8523C */ TERRAIN(/*terrainData*/ 05_c4_area4_collision),
    /* 0x01C8523C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_6),
    /* 0x01C8523C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area5_objects[] = {
    {   1617,      0,   3796,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   1826,    756,  -8068,    0,    0,    0, 0x1F, 0x55, { 0, 3, 0, 0 }, 0x130001CC }, /* Cap Switch (grouped object) */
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
static const B3313WarpNode b3313_05_c4_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x01C8514C */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8AA50)),
    /* 0x01C8514C */ TERRAIN(/*terrainData*/ 05_c4_area5_collision),
    /* 0x01C8514C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_76),
    /* 0x01C8514C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area6_objects[] = {
    {   -127,   -270,   5292,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -9114,   -630,   7594,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    {   -599,   6037, -11457,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   -134,   -270,   3147,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -140,   -147,    -10,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -855,   -270,    645,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -863,   -270,   -814,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    562,   -270,   -798,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    570,   -270,    661,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1142,    136,  -5517,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    216,   5909, -11399,    0,    0,    0, 0x1F, 0xC3, { 0, 1, 0, 0 }, 0x13007B74 }, /* None */
    {  -4417,   -270,   1968,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3576,   -270,   1951,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3625,   -270,   4912,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3621,   -270,   4341,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3268,   -270,   4324,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3280,   -270,   4920,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3315,   -270,   1954,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4128,   -270,   1952,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3049,   -270,   -710,    0,    0,    0, 0x1F, 0xC3, { 0, 149, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {    778,    847,  -4841,    0,    0,    0, 0x1F, 0x04, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   -212,   3514, -10622,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -595,   6151, -12011,    0,    0,    0, 0x1F, 0x00, { 37, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {   -599,   6037, -11457,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   2182,  -1636,   3192,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {  -2914,  -1636,   3095,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   -176,  -1636,   3134,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3513,  -1602,   3098,    0,   90,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  -3473,  -1258,   1543,    0,   90,    0, 0x1F, 0x7A, { 33, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -3255,   -270,   -745,    0,    0,    0, 0x1F, 0x03, { 35, 0, 1, 0 }, 0x004038E0 }, /* None */
    {  -3049,   -270,   -710,    0,    0,    0, 0x1F, 0x00, { 1, 10, 1, 0 }, 0x004052F4 }, /* None */
    {  -1318,   -270,  -2064,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {    483,   -270,  -3134,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -1085,    568,  -6514,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   -572,    568,  -8509,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {    304,   6148, -12076,    0,    0,    0, 0x1F, 0x00, { 36, 0, 123, 116 }, 0x1F001898 }, /* TOP star spawn bhv killed */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 243,  12,   2, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x01C85174 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8A930)),
    /* 0x01C85174 */ TERRAIN(/*terrainData*/ 05_c4_area6_collision),
    /* 0x01C85174 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_48),
    /* 0x01C85174 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area7_objects[] = {
    { -21545,   4261,   -547,    0,  105,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    { -18167,   3844,  -3266,    0,    0,    0, 0x01, 0x55, { 0, 1, 0, 0 }, 0x130001CC }, /* Cap Switch (grouped object) */
    { -13503,   1171,  -8692,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   4607,      0,  -1256,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    { -17591,   4083,  -3291,    0,  271,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    { -23216,   2910,  -3312,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    { -19490,   3508,  -2680,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    { -15652,   3328,  -1969,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    { -16831,   2910,  -5521,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    { -15843,   1210,  -6609,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    { -10436,   1315, -10783,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -8394,   1294, -11214,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    { -17394,   3036,   -697,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    { -21836,   2864,  -2855,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    { -19230,   2864,    436,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    { -17899,   3120,  -1857,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    { -18151,   3303,  -6568,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    { -20572,   2965,  -5453,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {  -2301,   1387, -12947,    0,    0,    0, 0x1F, 0x7A, { 6, 0, 0, 0 }, 0x13003E3C }, /* Star */
    { -10436,   1569, -10783,    0,    0,    0, 0x1F, 0x00, { 7, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 7, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area7_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x01C850CC */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8AD80)),
    /* 0x01C850CC */ TERRAIN(/*terrainData*/ 05_c4_area7_collision),
    /* 0x01C850CC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_74),
    /* 0x01C850CC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area8_objects[] = {
    {     41,      0,   1746,    0,  178,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    -64,      0,  -1471,    0,    0,    0, 0x1F, 0x00, { 0, 22, 0, 0 }, 0x1300720C }, /* None */
    {    -64,      0,  -1471,    0,    0,    0, 0x1F, 0x00, { 3, 100, 1, 0 }, 0x004052F4 }, /* None */
    {    -64,      0,  -1471,    0,  268,    0, 0x1F, 0x00, { 100, 98, 0, 0 }, 0x1F001444 }, /* None */
    {    -64,      0,  -1471,    0,    0,    0, 0x1F, 0x00, { 3, 100, 1, 0 }, 0x004052F4 }, /* None */
    {    -64,      0,  -1471,    0,    0,    0, 0x1F, 0xDC, { 76, 0, 1, 0 }, 0x00405260 }, /* None */
    {    -64,      0,  -1471,    0,    0,    0, 0x1F, 0x00, { 3, 100, 1, 0 }, 0x004052F4 }, /* None */
    {    -64,    150,  -1471,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 32 }, 0x1F00706C }, /* ai object */
    {      0,     75,      0,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area8_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,  27,   8, 0x21, 0 },
    { 241,  27,   8, 0x22, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x01C8519C */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8A820)),
    /* 0x01C8519C */ TERRAIN(/*terrainData*/ 05_c4_area8_collision),
    /* 0x01C8519C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_124),
    /* 0x01C8519C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area9_objects[] = {
    {   7662,   3550, -21280,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   1363,    484,  -2714,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   9794,      0, -13870,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   9621,   2784, -15720,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    {   4123,   3503,  -2440,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  11951,   5693,  -4618,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {    835,   1019,  -9081,    0,    0,    0, 0x1F, 0x7A, { 4, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   4123,   3424,  -2440,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  12035,   2904,  -5329,    0,    0,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {  12509,   2904,  -4000,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  12509,   3104,  -3800,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  12509,   3304,  -3600,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  12509,   3504,  -3400,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  12509,   3704,  -3200,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  12509,   3904,  -3000,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  12509,   4104,  -2800,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  12309,   4304,  -2800,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  12109,   4504,  -2800,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  11909,   4704,  -2800,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   6945,   3325,  -4573,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4908,   3631,  -7552,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   3713,   3908,  -7422,    0,    0,    0, 0x1F, 0x89, { 0, 11, 0, 0 }, 0x13002250 }, /* [!] Box */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 8 }, 0x1F00706C }, /* ai object */
    {   1594,    659,  -1882,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    174,    785,  -8047,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   3999,   1723,  -4305,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   6613,   2381,  -2892,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   6453,   2727,  -7874,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8896,      0, -12186,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  10559,   1748, -17231,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8489,   3550, -22355,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  12944,    834,  -2020,    0,    0,    0, 0x1F, 0x00, { 5, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    { 240,  13,  13, 0x07, 0 },
    { 241,  13,  13, 0x08, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x01C851C4 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8A710)),
    /* 0x01C851C4 */ TERRAIN(/*terrainData*/ 05_c4_area9_collision),
    /* 0x01C851C4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_48),
    /* 0x01C851C4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area10_objects[] = {
    {   2840,   3776,   9865,    0,  207,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {   3760,   3997,   7359,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   5268,   3997,   4703,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   2104,   3997,   5747,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   2976,   3997,   2620,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {    803,   2740,   2081,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {     44,   2740,   -326,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {  -3752,   2740,    380,    0,    0,    0, 0x1F, 0xCE, { 0, 0, 0, 0 }, 0x130051E0 }, /* Snufit */
    {   2316,   2814,   5226,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4778,   3577,   4948,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  19208,      0,  13388,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -19618,      0,  -2370,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5857,   2682, -11766,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 245, 200, 0, 0 }, 0x1F001488 }, /* music mangler */
    {  -8323,   3350,  -2250,    0,    0,    0, 0x1F, 0x55, { 0, 3, 0, 0 }, 0x130001CC }, /* Cap Switch (grouped object) */
    {  -8323,   3350,  -2250,    0,    0,    0, 0x1F, 0x00, { 1, 30, 1, 1 }, 0x004052F4 }, /* None */
    {  -8323,   3680,  -2250,    0,    0,    0, 0x1F, 0x7A, { 32, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -8323,   3680,  -2250,    0,    0,    0, 0x1F, 0x00, { 1, 30, 1, 0 }, 0x004052F4 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 2 }, 0x1F00706C }, /* ai object */
    {     24, -24556,    -30,    0,    0,    0, 0x1F, 0x00, { 14, 0, 110, 192 }, 0x00401700 }, /* None */
    {      4, -24556,    -30,    0,    0,    1, 0x1F, 0x00, { 14, 0, 158, 0 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area10_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x01C85214 */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8A4D0)),
    /* 0x01C85214 */ TERRAIN(/*terrainData*/ 05_c4_area10_collision),
    /* 0x01C85214 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_74),
    /* 0x01C85214 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area11_objects[] = {
    {   1687,      0,  10468,    0,  176,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   1687,      0,  10468,    0,  176,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   1826,    756,  -8068,    0,    0,    0, 0x1F, 0x55, { 0, 3, 0, 0 }, 0x130001CC }, /* Cap Switch (grouped object) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area11_warps[] = {
    {  10,  27,  12, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x01C852E0 */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC89F60)),
    /* 0x01C852E0 */ TERRAIN(/*terrainData*/ 05_c4_area11_collision),
    /* 0x01C852E0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_76),
    /* 0x01C852E0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area12_objects[] = {
    {    325,  -9030,   3309,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 8 }, 0x1F00706C }, /* ai object */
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
    {    -86,    701,  -4767,    0,    0,    0, 0x1F, 0x4C, { 1, 15, 37, 190 }, 0x13007960 }, /* None */
    {    290,  -9030,  -2368,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    440,  -9030,  -2369,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    262,  -9030,   2257,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    412,  -9030,   2256,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    232,    572,  -3704,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    382,    572,  -3705,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0, -10824,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    325,  -9030,   3309,    0,  180,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   1230,  -4608,  -4536,    0,  180,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   1230,  -4608,  -4536,    0,  180,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   1250,  -8933,  -4550,    0,  180,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   1250,  -8933,  -4550,    0,  180,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {    877,    665,  -4543,    0,  180,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {    877,    665,  -4543,    0,  180,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -1654,   2309,  -8451,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2346,   2309,  -8451,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1654,   2309,   -451,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2346,   2309,   -451,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3654,   2309,  -6451,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3654,   2309,  -2451,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   4346,   2309,  -6451,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   4346,   2309,  -2451,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1654,   2109,  -8451,    0,    0,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2346,   2109,  -8451,    0,    0,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1654,   2109,   -451,    0,    0,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2346,   2109,   -451,    0,    0,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3654,   2109,  -6451,    0,    0,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3654,   2109,  -2451,    0,    0,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4346,   2109,  -6451,    0,    0,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4346,   2109,  -2451,    0,    0,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    310,    756,  -3072,    0,    0,    0, 0x1F, 0x00, { 38, 0, 1, 0 }, 0x13003EE4 }, /* Star (Bowser Red Coins) */
    {   2886,   1130,  -3053,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    871,  -1226,  -4054,    0,  180,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {    871,  -1226,  -4054,    0,  180,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {    314,  -9030,   2853,    0,  180,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {    605,  -9030,  -4530,    0,   90,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {    605,  -9030,  -4530,    0,   90,    0, 0x1F, 0x00, { 0, 7, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {    753,    572,  -4119,    0,   90,    0, 0x1F, 0x00, { 0, 8, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {    753,    572,  -4119,    0,   90,    0, 0x1F, 0x00, { 0, 9, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {    719,  -4608,  -4225,    0,  273,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {    719,  -4608,  -4225,    0,  273,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area12_warps[] = {
    {  10,  33,   7, 0x09, 0 },
    {   0,   5,  12, 0x00, 0 },
    {   1,  31,  11, 0x0A, 0 },
    {   2,  21,  12, 0x0A, 0 },
    {   3,  20,  10, 0x0A, 0 },
    {   4,  25,   4, 0x0E, 0 },
    {   5,   5,  12, 0x00, 0 },
    {   6,   5,  12, 0x00, 0 },
    {   7,   5,  12, 0x00, 0 },
    {   8,   5,  12, 0x00, 0 },
    {   9,   5,  12, 0x00, 0 },
    {  11,   5,  12, 0x00, 0 },
    {  12,   5,  12, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x01C851EC */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8A5F0)),
    /* 0x01C851EC */ TERRAIN(/*terrainData*/ 05_c4_area12_collision),
    /* 0x01C851EC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_98),
    /* 0x01C851EC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area13_objects[] = {
    { -10795,  15349,  -6277,    0,  270,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -12003,  15861,  -6281,    0,  272,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 120, 0, 135, 0 }, 0x1F001970 }, /* None */
    { -16419,  16881,  -7466,    0,   90,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13008700 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 120, 0, 34, 80 }, 0x1F001970 }, /* None */
    { -11926,  16131,  -7060,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    { -16727,  16881,  -7462,    0,   90,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13008700 }, /* None */
    { -11919,  16200,  -7063,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    { -16572,  17310,  -7470,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 120, 0, 9, 12 }, 0x1F001970 }, /* None */
    {      0,   9150,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -11926,  16214,  -7062,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 120, 0, 126, 200 }, 0x1F001970 }, /* None */
    { -12003,  15861,  -6281,    0,  272,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 10 }, 0x1F00706C }, /* ai object */
    { -16581,  17061,  -7462,    0,   90,    0, 0x1F, 0xB2, { 217, 0, 0, 0 }, 0x13007EC8 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area13_warps[] = {
    {  10,  16,  12, 0x1A, 0 },
    {   0,   5,  13, 0x00, 0 },
    {   1,   5,  13, 0x00, 0 },
    {   2,   5,  13, 0x00, 0 },
    {   3,   5,  13, 0x04, 0 },
    {   4,   5,  13, 0x03, 0 },
    {   5,   5,  13, 0x00, 0 },
    { 240,   5,  13, 0x05, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x01C85264 */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8A2A0)),
    /* 0x01C85264 */ TERRAIN(/*terrainData*/ 05_c4_area13_collision),
    /* 0x01C85264 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_105),
    /* 0x01C85264 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_05_c4_area14_objects[] = {
    {    983,    498,  -9806,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {    338,    150,   2548,    0,  180,    0, 0x1F, 0x00, { 74, 0, 1, 0 }, 0x1F00147C }, /* None */
    {    606,    681,  -4236,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {    316,    736,  -3213,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {    971,    568,  -6630,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {    -92,    656,  -4511,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   1178,    656,  -6459,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   -196,    746,  -2856,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {    103,   1080,  -2539,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -1568,      0,     92,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {  -1965,    251,   4898,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {    952,      0,   5332,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   1827,      0,   3815,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {   1839,      0,    414,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {    338,      0,   2548,    0,  180,    0, 0x1F, 0x65, { 0, 10, 0, 0 }, 0x1300809C }, /* None */
    {    353,   2271,    101,    0,    0,    0, 0x1F, 0x00, { 3, 230, 1, 0 }, 0x004052F4 }, /* None */
    {    966,    522,  -9290,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1585,   1080,  -6833,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {    748,    604,  -5877,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    170,    738,  -3138,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    338,      0,   2548,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x130080E4 }, /* None */
    {    353,   2271,    101,    0,    0,    0, 0x1F, 0x00, { 3, 230, 1, 1 }, 0x004052F4 }, /* None */
    {    946,   1080,  -7878,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13004698 }, /* Swoop (Bat) */
    {  -2252,    148,   2431,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002B5C }, /* Scuttlebug */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 32 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_05_c4_area14_warps[] = {
    {  10,   7,   9, 0x02, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x01C8528C */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xC8A190)),
    /* 0x01C8528C */ TERRAIN(/*terrainData*/ 05_c4_area14_collision),
    /* 0x01C8528C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x01C8528C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

