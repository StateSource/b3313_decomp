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

#include "levels/26_OW/header.h"


/*
 * B3313 level script for CASTLE COURTYARD (course id 26).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_26_ow_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D000448 },
    {  101, 0x22,  0, 0xFF, 0x0D0005B0 },
    {  102, 0x22,  0, 0xFF, 0x0D000000 },
    {  221, 0x22,  0, 0xFF, 0x0D0003E4 },
    {   84, 0x22,  0, 0xFF, 0x0C000224 },
    {   86, 0x22,  0, 0xFF, 0x0C0000D8 },
    {   87, 0x22,  0, 0xFF, 0x0C0001B4 },
    {   88, 0x22,  0, 0xFF, 0x0C000000 },
    {   89, 0x22,  0, 0xFF, 0x0C0000C0 },
    {   90, 0x22,  0, 0xFF, 0x0C000274 },
    {  214, 0x22,  0, 0xFF, 0x12000F00 },
    {  209, 0x22,  0, 0xFF, 0x12000F00 },
    {  213, 0x22,  0, 0xFF, 0x12000F00 },
    {  208, 0x22,  0, 0xFF, 0x12000F00 },
    {   29, 0x22,  0, 0xFF, 0x0056B060 },
    {   28, 0x22,  0, 0xFF, 0x160003A8 },
    {   41, 0x22,  0, 0xFF, 0x160005F8 },
    {   39, 0x22,  0, 0xFF, 0x160004D0 },
    {   57, 0x22,  0, 0xFF, 0x12001518 },
    {   56, 0x22,  0, 0xFF, 0x12001548 },
    {   55, 0x22,  0, 0xFF, 0x12001530 },
    {   54, 0x22,  0, 0xFF, 0x12001940 },
    {   53, 0x22,  0, 0xFF, 0x12000F18 },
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
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area0_objects[] = {
    {    223,     49,   -685,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    208,    112,   8637,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     81,    112,   5264,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    697,    112,  -2975,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    236,    112,  -1197,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    228,      0,    249,    0,  180,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     76,      0,    249,    0,    0,    0, 0x1F, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  16995,  -1110,  -4422,    0,  180,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  16843,  -1110,  -4422,    0,    0,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  16976,  -1993,   4076,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   2679,    456,  -5347,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  14303,  -1441,  -1470,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   7964,    112,    839,    0,  270,    0, 0x1F, 0x26, { 0, 15, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   4042,    112,    839,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 0, 4, 10 }, 0x1F00706C }, /* ai object */
    {   5547,    636,  -3974,    0,  270,    0, 0x1F, 0x89, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   7551,    391,   -910,    0,  270,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {     34,    174,   7534,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {   1214,    174,  -3543,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {   3837,    595,  -4988,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {  11465,  -1395,   -652,    0,   90,    0, 0x00, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 141, 14, 1, 0 }, 0x1F00F800 }, /* painting object */
    {    -90,    636,  -5388,    0,  270,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   6677,    262,    742,    0,  271,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x13007AD8 }, /* None */
    {    207,    555,   9029,    0,    0,    0, 0x1F, 0x00, { 20, 13, 0, 0 }, 0x13000780 }, /* Warp Hole */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area0_warps[] = {
    {  10,   9,  15, 0x00, 0 },
    {   0,  26,   4, 0x0D, 0 },
    {   1,  26,  12, 0x03, 0 },
    {   2,  26,   0, 0x04, 0 },
    {   3,  26,   0, 0x05, 0 },
    {   4,  26,   0, 0x02, 0 },
    {   5,  26,   0, 0x03, 0 },
    {   6,  25,   7, 0x00, 0 },
    {   7,  25,   7, 0x00, 0 },
    {   8,  25,   7, 0x00, 0 },
    {   9,  25,   7, 0x00, 0 },
    {  11,  25,   7, 0x00, 0 },
    {  12,  25,   7, 0x00, 0 },
    {  13,  14,   3, 0x0A, 0 },
    {  14,   9,  13, 0x0A, 0 },
    {  15,  30,  13, 0x21, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_1[] = {
    /* 0x043B34D0 */ AREA(/*index*/ 0, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8860)),
    /* 0x043B34D0 */ TERRAIN(/*terrainData*/ 26_ow_area0_collision),
    /* 0x043B34D0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_88),
    /* 0x043B34D0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area1_objects[] = {
    {  -4175,  -1045,  -4977,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -697,   -810,  -7218,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   3480,   -500,  -2142,    0,  180,    0, 0x1F, 0x00, { 0, 13, 0, 0 }, 0x13002F8C }, /* Warp (Level Exit) */
    {   3480,   -290,  -2142,    0,  180,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F90 }, /* Warp (Level Exit From Hole) */
    {   -665,  -1555,  -7679,    0,    0,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -3963,   -991,  -6943,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {  -7279,   -852,  -5846,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {  -1979,  -1240,  -6928,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2083,  -1240,  -7974,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1688,  -1240,  -7727,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1371,  -1240,  -6952,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1818,  -1240,  -6249,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2449,  -1239,  -5651,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6645,  -1240,  -6144,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6961,  -1240,  -6735,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6789,  -1240,  -7699,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6064,  -1241,  -5640,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6459,  -1241,  -7327,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6236,  -1240,  -7954,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1229,   -887,  -6596,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C90 }, /* Ambient Sounds? */
    {  -1867,   -713,  -5823,    0,    0,    0, 0x1B, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {  -3979,    -65,  -6723,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -686,   -750,  -6994,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4213,     68,  -4309,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130044FC }, /* MIPS the Rabbit */
    {  -7280,  -1018,  -5039,    0,  130,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -992,  -1017,  -5042,    0,  221,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3363,  -1033,  -5172,    0,  182,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4972,  -1033,  -5178,    0,  179,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -716,  -1555,  -7593,    0,    0,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -4847,  -1033,  -7814,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -3532,  -1033,  -6497,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1992,  -1247,  -9341,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4472,  -1247,  -9447,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6405,  -1247,  -9289,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5945,  -1118, -11806,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1881,  -1237, -12624,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1742,  -1237, -14344,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2484,  -1228, -24928,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4359,    562, -25184,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {  -4264,  -1220, -26185,    0,  180,    0, 0x1F, 0x26, { 1, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -5712,  -1118, -11415,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {  -3034,  -1247, -13605,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {  -6062,  -1247, -25711,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 2 }, 0x1F00706C }, /* ai object */
    {  -2232,  -1247, -18442,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -5821,  -1247, -16839,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2729,  -1247, -21909,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -6822,  -1247, -20500,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1653,  -1247, -16745,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1632,  -1247, -20465,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4255,  -1247, -21053,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4024,  -1247, -18940,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4671,  -1247, -18879,    0,    0,    0, 0x1F, 0x00, { 5, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  -2392,   -367, -23171,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -5688,   -367, -23408,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -3357,   -367, -21479,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  -2718,   -917, -21151,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -3695,   -917, -22651,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -6413,   -917, -19354,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -1688,   -917, -17012,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -3684,    750,  -5656,    0,    0,    0, 0x1D, 0x00, { 36, 40, 128, 1 }, 0x1F001400 }, /* None */
    {  -3389,    750, -22359,    0,    0,    0, 0x1D, 0x00, { 36, 40, 128, 1 }, 0x1F001400 }, /* None */
    {  -4270,  -1220, -25791,    0,  180,    0, 0x1F, 0x00, { 0, 80, 0, 0 }, 0x1300720C }, /* None */
    {  -4270,  -1220, -25791,    0,  180,    0, 0x1F, 0x00, { 3, 252, 1, 0 }, 0x004052F4 }, /* None */
    {  -4751,  -1220, -15361,    0,  180,    0, 0x1F, 0x00, { 3, 252, 2, 0 }, 0x004052F4 }, /* None */
    {  -1482,  -1247,  -7404,    0,   90,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -1482,  -1247,  -7404,    0,  268,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area1_warps[] = {
    {  10,  26,   1, 0x0A, 0 },
    {  11,  26,   1, 0x0B, 0 },
    {  12,  18,   1, 0x0A, 0 },
    {   1,  16,   4, 0x1B, 0 },
    {  13,  23,   1, 0x0A, 0 },
    {   2,  26,   1, 0x00, 0 },
    {   3,  19,   5, 0x01, 0 },
    {   4,  28,  11, 0x00, 0 },
    {   5,  28,  11, 0x00, 0 },
    { 240,  12,  14, 0x0A, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_26_ow_area1_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x043B3548 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8510)),
    /* 0x043B3548 */ TERRAIN(/*terrainData*/ 26_ow_area1_collision),
    /* 0x043B3548 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x043B3548 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area2_objects[] = {
    {   5235,    609,   1480,    0,  270,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   4241,   1179,    161,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {   4871,     60,   2601,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {   3084,   -171,    -24,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4075,   -171,    -28,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5073,   -171,     -1,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5432,   -171,   2950,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4153,   -171,   3053,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2998,   -171,   3000,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3032,   -171,    376,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {   3769,    180,    711,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   4903,    180,   2097,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   3545,    180,   1939,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   2177,   -171,    -69,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   2265,   -171,   1343,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   2237,   -171,   3031,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1006,   -171,   3018,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -646,   -171,   3030,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1829,   -171,   3018,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3474,   -171,   3030,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4679,   -171,   3018,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -6313,   -171,   3032,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -7489,   -171,   3020,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -9134,   -171,   3030,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -10340,   -171,   3018,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -11975,   -171,   3031,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -13172,   -171,   3019,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -14809,   -171,   3032,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -14848,   -171,   1344,    0,  273,    0, 0x1F, 0x26, { 0, 14, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -13179,   -171,   1328,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -12013,   -171,   1341,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -10345,   -171,   1329,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -9161,   -171,   1342,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -7489,   -171,   1328,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -6317,   -171,   1342,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4666,   -171,   1328,    0,   90,    0, 0x1F, 0x26, { 0, 0, 128, 0 }, 0x13000B0C }, /* Door */
    {  -3481,   -171,   1340,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1824,   -171,   1330,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -656,   -171,   1342,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    999,   -171,   1327,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1006,   -171,    -80,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -641,   -171,    -65,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1842,   -171,    -80,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3486,   -171,    -67,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4687,   -171,    -82,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -6326,   -171,    -69,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -7507,   -171,    -82,    0,   90,    0, 0x1F, 0x26, { 0, 0, 128, 0 }, 0x13000B0C }, /* Door */
    {  -9157,   -171,    -71,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -10347,   -168,    -82,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -12019,   -168,    -69,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -13181,   -168,    -83,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    { -14831,   -168,    -65,    0,   97,    0, 0x1F, 0x26, { 0, 15, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   5691,   -171,   1657,    0,   90,    0, 0x1F, 0x26, { 0, 6, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   5693,   -171,   1508,    0,  268,    0, 0x1F, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -15989,   -168,   2249,    0,  179,    0, 0x1F, 0x26, { 0, 17, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -6793,   -171,   2857,    0,    0,    0, 0x1F, 0xDD, { 19, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    { -16270,    -66,   3108,    0,   90,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -6793,   -171,   2857,    0,    0,    0, 0x1F, 0x00, { 1, 10, 20, 0 }, 0x004038C8 }, /* None */
    {   3683,     90,    691,    0,    0,    0, 0x1F, 0x00, { 80, 81, 64, 1 }, 0x1F001400 }, /* None */
    {   3032,   -104,    376,    0,    0,    0, 0x1F, 0xB2, { 255, 0, 128, 0 }, 0x13007EC8 }, /* None */
    {   2854,      0,    635,    0,    0,    0, 0x1F, 0x00, { 120, 0, 126, 200 }, 0x1F001970 }, /* None */
    {   5237,    609,   1599,    0,   90,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {   5237,    609,   1599,    0,   90,    0, 0x1F, 0x00, { 0, 20, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area2_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {  11,  23,   2, 0x0C, 0 },
    {  12,  23,   2, 0x0B, 0 },
    {   2,  13,   5, 0x07, 0 },
    {   3,  13,   5, 0x08, 0 },
    {   0,  13,   1, 0x0A, 0 },
    {   5,  19,   5, 0x18, 0 },
    {   6,  19,   5, 0x17, 0 },
    {   7,  10,   1, 0x14, 0 },
    {   8,  10,   1, 0x15, 0 },
    {   1,  28,   7, 0x01, 0 },
    {   4,  28,   7, 0x02, 0 },
    {   9,  10,   2, 0x0A, 0 },
    {  13,  23,   2, 0x00, 0 },
    {  17,   9,   4, 0x02, 0 },
    {  14,  26,   2, 0x05, 0 },
    {  15,  26,   2, 0x06, 0 },
    {  16,  26,   2, 0x0A, 0 },
    {  18,  28,  11, 0x00, 0 },
    {  19,  28,  11, 0x00, 0 },
    {  20,  28,  11, 0x00, 0 },
    { 240,  26,   2, 0x13, 0 },
    { 241,  26,   2, 0x14, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x043B3570 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8400)),
    /* 0x043B3570 */ TERRAIN(/*terrainData*/ 26_ow_area2_collision),
    /* 0x043B3570 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_39),
    /* 0x043B3570 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area3_objects[] = {
    {   1774,   4973,  -3640,    0,  328,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -1989,   1377,  -5170,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3024,   1377,  -5365,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   4457,   1377,   -603,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    517,   1377,   2168,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3052,   1377,   -693,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    503,   1377,    858,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3546,   1377,   -765,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2526,   1377,  -4552,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1425,   1377,  -4591,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2016,   1377,  -1040,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -656,   1377,  -3184,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1659,   1377,  -1104,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -776,   1377,  -1104,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    846,   1377,  -1210,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {    144,   1737,  -2433,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  -1059,   1737,  -1140,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   -102,   1737,    412,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {    953,   1737,  -1394,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   1314,   1977,  -3481,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {    528,   1377,  -1753,    0,   92,    0, 0x1F, 0x00, { 10, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   1767,   1962,  -3563,    0,    0,    0, 0x1F, 0x00, { 250, 0, 128, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 2, 3, 0, 8 }, 0x1F00706C }, /* ai object */
    {  -1989,   1377,  -5170,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3024,   1377,  -5365,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   4457,   1377,   -603,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -3052,   1377,   -693,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1793,   1991,  -3544,    0,    0,    0, 0x1F, 0x00, { 250, 0, 128, 0 }, 0x1F00147C }, /* None */
    {    517,   1377,   2168,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1774,   4973,  -3640,    0,  328,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {      4, -32748,     60,    0,    0,    0, 0x1F, 0x00, { 14, 1, 127, 128 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    {   0,  26,   3, 0x00, 0 },
    {   1,   9,   2, 0x0A, 0 },
    {   2,  26,   3, 0x00, 0 },
    {   3,  26,   3, 0x00, 0 },
    { 240,  26,   3, 0x03, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x043B33DC */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8EE0)),
    /* 0x043B33DC */ TERRAIN(/*terrainData*/ 26_ow_area3_collision),
    /* 0x043B33DC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_110),
    /* 0x043B33DC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area4_objects[] = {
    {      9,  -2624,  -1142,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -1612,  -1943,  -1970,    0,   89,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4134,  -1289,   -654,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    891,  -1669,  -2284,    0,   95,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {    -58,  -2624,   -777,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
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
    {     44,  -1943,  -2582,    0,  181,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    899,   -908,    898,    0,  180,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    751,   -908,    897,    0,  360,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    749,      0,    -71,    0,    1,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    898,      0,    -69,    0,  179,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   2670,  -1943,  -1968,    0,  267,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   7897,  -1943,  -1969,    0,  273,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {     94,  -2624,   -777,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   8285,  -1943,  -1960,    0,  273,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    804,   1616,  -7127,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    820,   1706,  -7126,    0,    0,    0, 0x1F, 0x00, { 10, 6, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    359,      0,     50,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    748,   1818,  -7725,    0,    0,    0, 0x1F, 0x25, { 0, 7, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    897,   1818,  -7723,    0,  180,    0, 0x1F, 0x25, { 0, 8, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    164,  -3238,   7329,    0,  180,    0, 0x1F, 0x25, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     12,  -3238,   7329,    0,    0,    0, 0x1F, 0x25, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   5308,  -1741,  -2275,    0,  269,    0, 0x1F, 0x01, { 41, 255, 30, 150 }, 0x1F002C00 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {    971,  -1669,  -2197,    0,   95,    0, 0x1F, 0x00, { 0, 9, 1, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 123, 1, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   1443,  -2400,   -728,    0,    0,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13005750 }, /* bbh warp */
    {   6561,  -1741,  -2029,    0,    0,    0, 0x1F, 0x66, { 0, 0, 0, 0 }, 0x13007AD8 }, /* None */
    {   1443,  -2624,   -728,    0,    0,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {  -5475,  -1841,  -1963,    0,   90,    0, 0x1F, 0x26, { 0, 13, 0, 0 }, 0x13000AFC }, /* Door (warping) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area4_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    {   0,  26,   1, 0x00, 0 },
    {   1,   6,   2, 0x0B, 0 },
    {   2,   9,   4, 0x18, 0 },
    {   3,   9,   4, 0x17, 0 },
    {   4,   6,   2, 0x0A, 0 },
    {   5,  28,   2, 0x0A, 0 },
    {   6,  30,   1, 0x0A, 0 },
    {   7,  16,   6, 0x03, 0 },
    {   8,  16,   6, 0x04, 0 },
    {   9,  26,   4, 0x00, 0 },
    {  11,  16,  12, 0x0B, 0 },
    {  12,  16,  12, 0x14, 0 },
    {  13,  26,   0, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x043B3404 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8DD0)),
    /* 0x043B3404 */ TERRAIN(/*terrainData*/ 26_ow_area4_collision),
    /* 0x043B3404 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_88),
    /* 0x043B3404 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area5_objects[] = {
    {   4648,   1920,   -820,    0,  182,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   7298,   1754, -25200,    0,  359,    0, 0x1F, 0x7C, { 0, 157, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   6967,  -7571, -26701,    0,    0,    0, 0x1F, 0x00, { 200, 0, 0, 0 }, 0x13007918 }, /* None */
    {   5594,   1754, -25782,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   9496,   1754, -25916,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 2 }, 0x1F00706C }, /* ai object */
    {   7698,  -5411, -28472,    0,    0,    0, 0x1F, 0x00, { 200, 4, 3, 0 }, 0x1F001660 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area5_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    {   0,  13,   1, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x043B342C */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8CC0)),
    /* 0x043B342C */ TERRAIN(/*terrainData*/ 26_ow_area5_collision),
    /* 0x043B342C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_57),
    /* 0x043B342C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area6_objects[] = {
    {  -4183,   -519,  -1857,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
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
    {  -4152,  -1143,  -6970,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002998 }, /* Plays music track when touched (used along with penguin shortcut) */
    {  -4141,   -932,  -7118,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002998 }, /* Plays music track when touched (used along with penguin shortcut) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 2 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_26_ow_area6_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x043B33B4 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8FF0)),
    /* 0x043B33B4 */ TERRAIN(/*terrainData*/ 26_ow_area6_collision),
    /* 0x043B33B4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_10),
    /* 0x043B33B4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area7_objects[] = {
    {  -4235,   2675,  -5977,    0,  181,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -6770,   -935, -18406,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {  17826,  -7741,  -9496,    0,  272,    0, 0x1F, 0x00, { 100, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -4178,  -1045,  -1039,    0,    0,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3361,  -1020,  -5160,    0,  182,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4978,  -1033,  -5171,    0,  179,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6061,  -1241,  -5637,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6644,  -1240,  -6156,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6959,  -1240,  -6741,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6457,  -1241,  -7324,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6787,  -1240,  -7697,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6233,  -1240,  -7950,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -7339,  -1018,  -5033,    0,  130,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3361,  -1033,  -5163,    0,  182,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2448,  -1239,  -5655,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1817,  -1240,  -6255,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1978,  -1240,  -6925,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1685,  -1240,  -7739,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2080,  -1240,  -7984,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -975,  -1017,  -5042,    0,  221,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -669,  -1353,  -7585,    0,  221,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  -5698,   -827, -10867,    0,    0,    0, 0x1F, 0x89, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -1590,   -827, -14383,    0,    0,    0, 0x1F, 0x89, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -6205,   -827, -14033,    0,    0,    0, 0x1F, 0x89, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2890,   -827, -18930,    0,    0,    0, 0x1F, 0x89, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   -745,   -827,  -7166,    0,    0,    0, 0x1F, 0x89, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -3890,   -197, -11607,    0,    0,    0, 0x1F, 0x89, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4490,   -420, -11213,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4445,   -420, -12409,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4187,    515,  -6922,    0,  181,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {  -1369,  -1240,  -6954,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4162,   -780,  -7345,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003CA4 }, /* PlaySound loop (sand) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -4405,   -420, -11862,    0,    0,    0, 0x1F, 0x00, { 120, 0, 7, 92 }, 0x1F001970 }, /* None */
    {  -3890,   -197, -11607,    0,    0,    0, 0x1F, 0x89, { 0, 23, 0, 0 }, 0x130077F8 }, /* None */
    {  -4405,   -420, -11862,    0,    0,    0, 0x1F, 0x00, { 120, 0, 119, 248 }, 0x1F001970 }, /* None */
    {  -6770,   -935, -18406,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13005750 }, /* bbh warp */
    {  -4187,    515,  -6922,    0,  181,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -2919,   -577, -12217,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area7_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    {   0,  23,   3, 0x00, 0 },
    {   1,  14,   3, 0x0A, 0 },
    {  11,  14,   3, 0x02, 0 },
    {  12,  23,   3, 0x00, 0 },
    {   2,  23,   2, 0x0A, 0 },
    {   3,  28,  11, 0x00, 0 },
    {   4,  28,  11, 0x00, 0 },
    {   5,  28,  11, 0x00, 0 },
    {   6,  29,  12, 0x00, 0 },
    { 240,  26,   7, 0x06, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x043B35E8 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B80A0)),
    /* 0x043B35E8 */ TERRAIN(/*terrainData*/ 26_ow_area7_collision),
    /* 0x043B35E8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_27),
    /* 0x043B35E8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area8_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,    460,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   3457,    150,  -1639,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x13002804 }, /* Boo Buddy (ghost hunt) */
    {  -3217,    100,   -101,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {   3317,    100,   -101,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {    986,      1,  -1682,    0,    0,    0, 0x1F, 0x65, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {   2170,   -214,  -1381,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1672,   -214,   -272,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2647,   -214,   -855,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2430,   -214,  -2050,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2045,   -214,  -2269,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2563,   -214,  -1895,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2815,   -214,  -1294,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2308,   -214,   -410,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2700,      0,  -1652,    0,    0,    0, 0x1B, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {   2700,      0,  -1652,    0,    0,    0, 0x1B, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {   3177,     10,    318,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3188,     10,    336,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -820,     10,    216,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    815,     10,    193,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {      0,    803,   1284,    0,  180,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {     12,  -1083,  -1293,    0,    0,    0, 0x1F, 0x00, { 30, 3, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   3479,   -411,  -1958,    0,    0,    0, 0x1F, 0x00, { 30, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2130,      0,  -1650,    0,    0,    0, 0x1F, 0x54, { 0, 5, 0, 0 }, 0x13002710 }, /* Boo Buddy With Cage */
    {    -28,    750,  -1002,    0,    0,    0, 0x1D, 0x00, { 36, 40, 128, 1 }, 0x1F001400 }, /* None */
    {   2183,     90,   -957,    0,    0,    0, 0x1F, 0x00, { 80, 81, 64, 1 }, 0x1F001400 }, /* None */
    {    -25,    450,  -1997,    0,    0,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {    -25,    450,  -1997,    0,    0,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area8_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    {   0,   6,   7, 0x02, 0 },
    {   1,  26,   8, 0x00, 0 },
    {   2,  31,  13, 0x03, 0 },
    {   3,  14,   3, 0x0A, 0 },
    {   4,  28,   4, 0x0A, 0 },
    {   5,  14,   9, 0x0A, 0 },
    {   6,  18,  12, 0x00, 0 },
    {   7,  18,  12, 0x00, 0 },
    {   8,  18,  12, 0x00, 0 },
    {   9,  18,  12, 0x00, 0 },
    {  11,  18,  12, 0x00, 0 },
    {  12,  18,  12, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x043B34F8 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8740)),
    /* 0x043B34F8 */ TERRAIN(/*terrainData*/ 26_ow_area8_collision),
    /* 0x043B34F8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x043B34F8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area9_objects[] = {
    {    850,    420,  -3365,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    935,   -353,   6568,    0,  180,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {    925,      0,  -2615,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000B0C }, /* Door */
    {    899,      0,  -3941,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000B0C }, /* Door */
    {    152,      0,  -3315,    0,   90,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000B0C }, /* Door */
    {   1678,      0,  -3311,    0,  270,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000B0C }, /* Door */
    {   4252,      0,  -3391,    0,  270,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000B0C }, /* Door */
    {   4248,      0,  -3241,    0,   90,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 119, 80, 0, 0 }, 0x1F001488 }, /* music mangler */
    {  -4157,      0,    964,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -6191,    266,  -3744,    0,    0,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   4716,      0,   -559,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   2939,    227,  -8576,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   1448,   -132,  -4660,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   -339,    227, -11633,    0,    0,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -3932,      0,  -1803,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 122, 14, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -4811,   -644,   -417,    0,    0,    0, 0x1F, 0x00, { 0, 13, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -4811,   -644,   -417,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {  -1439,      0,  -7762,    0,    0,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -1439,      0,  -7762,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   3688,      0,  -1632,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   3688,      0,  -1632,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {    850,    420,  -3365,    0,    0,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {    850,    420,  -3365,    0,    0,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    {   0,  29,   8, 0x0A, 0 },
    {   1,   9,   2, 0x09, 0 },
    {   2,  25,   9, 0x0A, 0 },
    {   3,  25,  11, 0x0A, 0 },
    {   4,  25,  12, 0x0A, 0 },
    {   5,  25,  10, 0x0A, 0 },
    {   6,  25,   8, 0x0A, 0 },
    {   7,  20,   9, 0x0A, 0 },
    {   8,  20,  10, 0x0A, 0 },
    {   9,  20,  11, 0x0A, 0 },
    {  11,  20,   9, 0x0A, 0 },
    {  12,  22,   0, 0x0A, 0 },
    {  13,  22,   8, 0x0A, 0 },
    {  14,  20,   9, 0x0A, 0 },
    {  15,  28,  12, 0x0A, 0 },
    {  16,  28,  11, 0x00, 0 },
    {  17,  28,  11, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x043B3520 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8630)),
    /* 0x043B3520 */ TERRAIN(/*terrainData*/ 26_ow_area9_collision),
    /* 0x043B3520 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_87),
    /* 0x043B3520 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area10_objects[] = {
    {   1423,    870,   -838,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {  -5194,    -25,  -4429,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5321,    -25,   4339,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -2177,    -42,   -355,    0,    0,    0, 0x1F, 0xDD, { 161, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {  -1550,    -42,   1231,    0,    0,    0, 0x1F, 0xDD, { 161, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   1002,    -42,   1157,    0,    0,    0, 0x1F, 0xDD, { 161, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   1423,    870,   -838,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {  -2279,    360,   -331,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {   2747,      0,  -2542,    0,  307,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 3, 0, 2 }, 0x1F00706C }, /* ai object */
    {   4281,      0,   1866,    0,   90,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 120, 3, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x1300720C }, /* None */
    {    346, -24556,   -150,    0,    0,    0, 0x1F, 0x00, { 14, 1, 29, 96 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area10_warps[] = {
    {  10,   9,  10, 0x00, 0 },
    { 243,  31,  13, 0x0A, 0 },
    {   0,  26,  10, 0x00, 0 },
    {   1,  26,  10, 0x00, 0 },
    {   2,   6,  14, 0x07, 0 },
    {   3,  12,   9, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x043B35C0 */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B81C0)),
    /* 0x043B35C0 */ TERRAIN(/*terrainData*/ 26_ow_area10_collision),
    /* 0x043B35C0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_4),
    /* 0x043B35C0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area11_objects[] = {
    {      0,      0,   2190,    0,  357,    0, 0x1B, 0x99, { 0, 0, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    815,     10,   1945,    0,  180,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -815,     10,   1945,    0,  180,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2403,   -204,   1094,    0,   90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2392,   -204,   1096,    0,  -90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2603,   -204,    494,    0,   90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2592,   -204,    496,    0,  -90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2803,   -204,   -206,    0,   90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2792,   -204,   -204,    0,  -90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2203,   -204,   -306,    0,   90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2192,   -204,   -304,    0,  -90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2503,   -204,   -706,    0,   90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2492,   -204,   -704,    0,  -90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2003,   -204,   -906,    0,   90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1992,   -204,   -904,    0,  -90,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3265,    110,   1900,    0, -225,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3265,    110,   1900,    0,  225,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3140,    110,   2025,    0, -225,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3140,    110,   2025,    0,  225,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3015,    110,   2150,    0, -225,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3015,    110,   2150,    0,  225,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {      0,      0,   2000,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -2671,      0,   -986,    0,    0,    0, 0x1F, 0x54, { 2, 2, 0, 0 }, 0x13002710 }, /* Boo Buddy With Cage */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 3, 5, 2 }, 0x1F00706C }, /* ai object */
    {      0,      0,   2190,    0,  357,    0, 0x1D, 0x99, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    112,    750,     79,    0,    0,    0, 0x1D, 0x00, { 36, 40, 128, 1 }, 0x1F001400 }, /* None */
    {      0,    420,      0,    0,  181,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {      0,    420,      0,    0,  181,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {   2183,     90,   -957,    0,    0,    0, 0x1F, 0x00, { 80, 81, 64, 1 }, 0x1F001400 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area11_warps[] = {
    {   0,  30,   0, 0x0A, 0 },
    {   1,  30,   0, 0x0A, 0 },
    {  10,  26,   1, 0x0A, 0 },
    {   2,  14,  12, 0x0A, 0 },
    {   3,  26,  11, 0x00, 0 },
    {   4,  26,  11, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x043B3454 */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8BA0)),
    /* 0x043B3454 */ TERRAIN(/*terrainData*/ 26_ow_area11_collision),
    /* 0x043B3454 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x043B3454 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area12_objects[] = {
    {    138,    392,   1288,    0,  180,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -987,    437,    260,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {    145,   1107,   2320,    0,    0,    0, 0x1F, 0x26, { 0, 41, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    147,    609,   -131,    0,    0,    0, 0x1F, 0x00, { 10, 1, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   2637,    533,   -272,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2260,    533,    343,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1994,    533,    945,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1417,    533,   -604,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1844,    533,     21,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1725,    533,    697,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    554,    532,  -3011,    0,    0,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,   1200,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {   1996,    437,   -608,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {   2183,    570,   -957,    0,    0,    0, 0x1F, 0x00, { 80, 81, 64, 1 }, 0x1F001400 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area12_warps[] = {
    {  10,  16,  12, 0x0A, 0 },
    {  41,  33,  10, 0x01, 0 },
    {   0,  26,  12, 0x00, 0 },
    {   1,  26,   6, 0x0A, 0 },
    {   2,  24,  13, 0x0A, 0 },
    {   3,  26,   0, 0x01, 0 },
    {   4,  26,  12, 0x00, 0 },
    {   5,   9,  13, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x043B347C */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8A90)),
    /* 0x043B347C */ TERRAIN(/*terrainData*/ 26_ow_area12_collision),
    /* 0x043B347C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x043B347C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area13_objects[] = {
    {    151,   1620,   1778,    0,  179,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {     75,      0,   4243,    0,    0,    0, 0x1F, 0x26, { 0, 12, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    224,      0,   4237,    0,  180,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     78,   1079,  -7486,    0,    0,    0, 0x1F, 0x26, { 0, 8, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    227,   1079,  -7492,    0,  180,    0, 0x1F, 0x26, { 0, 9, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -2034,      0,   1681,    0,   90,    0, 0x1F, 0x26, { 0, 0, 128, 0 }, 0x13000B0C }, /* Door */
    {   2373,      0,   1677,    0,   90,    0, 0x1F, 0x26, { 0, 0, 128, 0 }, 0x13000B0C }, /* Door */
    {  -1396,      0,    135,    0,   51,    0, 0x1F, 0x26, { 0, 0, 128, 0 }, 0x13000B0C }, /* Door */
    {   1704,      0,    128,    0,  133,    0, 0x1F, 0x26, { 0, 0, 128, 0 }, 0x13000B0C }, /* Door */
    {   2468,      0,   -616,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   2635,      0,   1681,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2378,      0,   1658,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1638,      0,    -78,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000780 }, /* Warp Hole */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area13_warps[] = {
    {  10,   9,  13, 0x00, 0 },
    {   0,  14,   3, 0x0A, 0 },
    {   1,  26,  13, 0x00, 0 },
    {   2,  26,  13, 0x00, 0 },
    {   3,  26,  13, 0x00, 0 },
    {   4,  26,  13, 0x00, 0 },
    {   5,  26,  13, 0x00, 0 },
    {   6,  26,  13, 0x00, 0 },
    {   7,  26,  13, 0x00, 0 },
    {   8,   6,   9, 0x0C, 0 },
    {   9,   6,   9, 0x0B, 0 },
    {  11,   6,  13, 0x09, 0 },
    {  12,   6,  13, 0x08, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x043B34A4 */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B8980)),
    /* 0x043B34A4 */ TERRAIN(/*terrainData*/ 26_ow_area13_collision),
    /* 0x043B34A4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_78),
    /* 0x043B34A4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_26_ow_area14_objects[] = {
    {  -6977,   4950,   5636,    0,  141,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {    341,      0,    -10,    0,    0,    0, 0x1B, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {   -578,    750,  -8246,    0,    0,    0, 0x1D, 0x00, { 36, 40, 128, 1 }, 0x1F001400 }, /* None */
    {  12356,   -575, -10573,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -10924,   -575,  10252,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -4536,   2520,   6036,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   2328,    -86,  -4886,    0,    0,    0, 0x1F, 0x26, { 14, 0, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1847,    -63,  -5186,    0,    0,    0, 0x00, 0xC4, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -6340,   3330,   4802,    0,  141,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {  -3384,      0,   2295,    0,  141,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {  -2741,   -630,   1425,    0,  141,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {     34, -32748,     60,    0,    0,    0, 0x1F, 0x00, { 14, 0, 199, 176 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_26_ow_area14_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    {   0,  29,  10, 0x0A, 0 },
    {   1,  26,  14, 0x00, 0 },
    {   2,  29,  12, 0x00, 0 },
    {   3,  29,  12, 0x00, 0 },
    {   4,  29,  12, 0x00, 0 },
    {   5,  29,  12, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,  10, 0x02, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x043B3598 */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x3B82E0)),
    /* 0x043B3598 */ TERRAIN(/*terrainData*/ 26_ow_area14_collision),
    /* 0x043B3598 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_27),
    /* 0x043B3598 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

