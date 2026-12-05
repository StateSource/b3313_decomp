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

#include "levels/28_MC/header.h"


/*
 * B3313 level script for METAL CAP COURSE (course id 28).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_28_mc_models[] = {
    {   58, 0x22,  0, 0xFF, 0x12000BC8 },
    {   57, 0x22,  0, 0xFF, 0x12000BE0 },
    {   56, 0x22,  0, 0xFF, 0x12000BA8 },
    {   55, 0x22,  0, 0xFF, 0x12000B90 },
    {   54, 0x22,  0, 0xFF, 0x12000B78 },
    {   47, 0x22,  0, 0xFF, 0x12000B60 },
    {   46, 0x22,  0, 0xFF, 0x12000B38 },
    {   45, 0x22,  0, 0xFF, 0x12000B10 },
    {   44, 0x22,  0, 0xFF, 0x12000AF8 },
    {  178, 0x22,  0, 0xFF, 0x12000AC8 },
    {  176, 0x22,  0, 0xFF, 0x12000AB0 },
    {  173, 0x22,  0, 0xFF, 0x12000A98 },
    {  175, 0x22,  0, 0xFF, 0x12000A58 },
    {  177, 0x22,  0, 0xFF, 0x12000A40 },
    {  174, 0x22,  0, 0xFF, 0x12000A00 },
    {   18, 0x22,  0, 0xFF, 0x120009E8 },
    {   17, 0x22,  0, 0xFF, 0x120009D0 },
    {   16, 0x22,  0, 0xFF, 0x120009B8 },
    {   15, 0x22,  0, 0xFF, 0x120009A0 },
    {   14, 0x22,  0, 0xFF, 0x12000958 },
    {   13, 0x22,  0, 0xFF, 0x12000AE0 },
    {   12, 0x22,  0, 0xFF, 0x12000940 },
    {   10, 0x22,  0, 0xFF, 0x12000900 },
    {    9, 0x22,  0, 0xFF, 0x120008E8 },
    {    8, 0x22,  0, 0xFF, 0x120008A8 },
    {    7, 0x22,  0, 0xFF, 0x12000890 },
    {    6, 0x22,  0, 0xFF, 0x12000878 },
    {    5, 0x22,  0, 0xFF, 0x12000860 },
    {    4, 0x22,  0, 0xFF, 0x12000820 },
    {    3, 0x22,  0, 0xFF, 0x120007E0 },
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
    {  175, 0x22,  0, 0xFF, 0x00568C00 },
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
static const B3313ObjectDef b3313_lvl_28_mc_area0_objects[] = {
    {  -3032,  -1667,  -4946,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2428,  -5186,   -128,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 32 }, 0x1F00706C }, /* ai object */
    {   -592,   3024,    206,    0,    0,    0, 0x1F, 0x00, { 77, 0, 1, 0 }, 0x1F00147C }, /* None */
    {   -320,   2874,    249,    0,    0,    0, 0x1F, 0x00, { 40, 10, 2, 77 }, 0x1F001930 }, /* Deathtimer */
    {   -320,   2874,    249,    0,    0,    0, 0x1F, 0x00, { 27, 252, 1, 0 }, 0x004052F4 }, /* None */
    {  -3032,  -2177,  -4946,    0,   94,    0, 0x1F, 0x00, { 30, 18, 0, 0 }, 0x1F001444 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area0_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_1[] = {
    /* 0x044FF274 */ AREA(/*index*/ 0, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x5041D0)),
    /* 0x044FF274 */ TERRAIN(/*terrainData*/ 28_mc_area0_collision),
    /* 0x044FF274 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_45),
    /* 0x044FF274 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area1_objects[] = {
    {   2674,    886,   5122,    0,   94,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3462,   1076,  -3210,    0,   90,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000B8C }, /* Thwomp 2 */
    {   3463,   1939,  -1480,    0,  180,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   1778,   2562,    -88,    0,   90,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   1148,   2562,   -996,    0,  225,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   1916,   2561,   2603,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1676,   2561,   2308,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1280,   3581,    896,    0,    0,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {   1801,   2493,   1594,    0,    0,    0, 0x1F, 0xB2, { 0, 0, 0, 0 }, 0x13000C28 }, /* Tumbling platform group (Whomp's Fortress) */
    {  -1843,   1065,   3911,    0,  180,    0, 0x1F, 0x80, { 0, 64, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   3335,   1076,   -769,    0,   90,    0, 0x1F, 0xAD, { 0, 1, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3331,   1076,  -1795,    0,   90,    0, 0x1F, 0xAD, { 0, 2, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3336,   1076,  -2816,    0,   90,    0, 0x1F, 0xAD, { 0, 3, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3836,   1116,   -736,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3842,   1116,  -1755,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3843,   1116,  -2774,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -237,   2560,   2316,    0,    0,    0, 0x1F, 0xAF, { 0, 0, 0, 0 }, 0x130006E0 }, /* Rotating counter-clockwise (bridge in Whomp's Fortress) */
    {      0,   3584,      0,    0,    0,    0, 0x1F, 0x08, { 0, 0, 0, 0 }, 0x130005D8 }, /* Solid object (Whomp's Fortress tower) */
    {    406,   5623,     -6,    0,    0,    0, 0x1F, 0x7A, { 202, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {   1280,   3707,    968,    0,  180,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {   1009,   2560,   -660,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {  -1337,   2560,   2432,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {   -511,   3584,      0,    0,    0,    0, 0x1F, 0x39, { 0, 0, 0, 0 }, 0x130006A4 }, /* Explodes when punched (Whomp's Fortress tower door) */
    {      0,   3519,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130012F4 }, /* Tower Platform Group (also disables collision type 0x65 camera settings) */
    {   -133,   3734,  -2976,    0,    0,    0, 0x1F, 0x7A, { 203, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {  -1462,   2560,   -810,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -508,   2560,  -1598,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2075,   2560,    226,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   -361,   3704,     -1,    0,   92,    0, 0x1F, 0x7A, { 204, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   4644,    291,   4997,    0,  225,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   2559,    289,   4638,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2548,    780,   4640,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130033EC }, /* Hoot the Owl */
    {  -1595,   1024,   3918,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1431,   1024,   3919,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1262,   1024,   3920,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1677,   2561,   2602,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2951,   2600,   -895,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   3302,   1076,  -4051,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {      0,   2000,      0,    0,   87,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 1, 0, 10 }, 0x1F00706C }, /* ai object */
    {   3572,   1076,   1289,    0,   90,    0, 0x1F, 0xAE, { 0, 0, 0, 0 }, 0x13003910 }, /* Rock Formation with eyes */
    {   3572,   1076,    708,    0,   90,    0, 0x1F, 0xAE, { 0, 0, 0, 0 }, 0x13003910 }, /* Rock Formation with eyes */
    {   3572,   1076,    238,    0,   90,    0, 0x1F, 0xAE, { 0, 0, 0, 0 }, 0x13003910 }, /* Rock Formation with eyes */
    {   3572,   1076,   -169,    0,   90,    0, 0x1F, 0xAE, { 0, 0, 0, 0 }, 0x13003910 }, /* Rock Formation with eyes */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area1_warps[] = {
    {  10,   9,  15, 0x00, 0 },
    {   0,  28,   1, 0x00, 0 },
    {   1,  28,   1, 0x00, 0 },
    {   2,  28,   1, 0x00, 0 },
    {   3,  28,   1, 0x04, 0 },
    {   4,  28,   1, 0x03, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x044FF2C8 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x503F90)),
    /* 0x044FF2C8 */ TERRAIN(/*terrainData*/ 28_mc_area1_collision),
    /* 0x044FF2C8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x044FF2C8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area2_objects[] = {
    {   2674,    886,   5122,    0,   94,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   1808,   2534,   1627,    0,    0,    0, 0x1F, 0xB2, { 0, 0, 0, 0 }, 0x13000C28 }, /* Tumbling platform group (Whomp's Fortress) */
    {   3323,   1117,   -741,    0,   90,    0, 0x1F, 0xAD, { 0, 1, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3326,   1118,  -1758,    0,   90,    0, 0x1F, 0xAD, { 0, 2, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3325,   1117,  -2772,    0,   90,    0, 0x1F, 0xAD, { 0, 3, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   -237,   2594,   2316,    0,    0,    0, 0x1F, 0xAF, { 0, 0, 0, 0 }, 0x130006E0 }, /* Rotating counter-clockwise (bridge in Whomp's Fortress) */
    {      0,   3624,      0,    0,    0,    0, 0x1F, 0x08, { 0, 0, 0, 0 }, 0x130005D8 }, /* Solid object (Whomp's Fortress tower) */
    {    406,   5623,     -6,    0,    0,    0, 0x1F, 0x7A, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1009,   2600,   -660,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {      0,   3519,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130012F4 }, /* Tower Platform Group (also disables collision type 0x65 camera settings) */
    {   2540,    307,   4422,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {      0,   2000,      0,    0,   87,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 3, 0, 8 }, 0x1F00706C }, /* ai object */
    {    406,   5623,     -6,    0,    0,    0, 0x1F, 0x00, { 10, 11, 0, 0 }, 0x13007918 }, /* None */
    {   2674,    296,   5122,    0,   94,    0, 0x1F, 0x00, { 30, 18, 0, 0 }, 0x1F001444 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area2_warps[] = {
    {  10,  24,   1, 0x00, 0 },
    {  11,  28,   7, 0x0A, 0 },
    {   0,   4,   2, 0x00, 0 },
    {   1,   4,   1, 0x00, 0 },
    {   2,   4,   2, 0x07, 0 },
    {   3,  28,   1, 0x04, 0 },
    {   4,  28,   1, 0x03, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x044FF1AC */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x504740)),
    /* 0x044FF1AC */ TERRAIN(/*terrainData*/ 28_mc_area2_collision),
    /* 0x044FF1AC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_45),
    /* 0x044FF1AC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area3_objects[] = {
    {   -811,  -4451,    -56,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,  -6439,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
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
    {    670,  -4005,   1056,    0,  317,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {   1858,  -3094,   -952,    0,  317,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {  -1608,  -2131,   -439,    0,  317,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {  -1609,  -1875,    610,    0,  317,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {   -439,  -1210,   1778,    0,  317,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {    360,    381,   1794,    0,  317,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {   1215,   1481,   1566,    0,  317,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {   2125,   1827,    171,    0,  317,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {   1418,   3306,  -1452,    0,  317,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {    582,   4700,  -1161,    0,  317,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {  -1250,  -4454,    327,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1883,  -3583,   1291,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1883,   -583,   1291,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1685,   1607,   1320,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1685,   3107,   1320,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1526,   3647,  -1272,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {      0, -12139,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,  -8719,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1021,  -4445,    822,    0,  211,    0, 0x1F, 0x7C, { 0, 88, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 42 }, 0x1F00706C }, /* ai object */
    {    979,   2056,   -188,    0,  225,    0, 0x1F, 0x00, { 0, 0, 1, 0 }, 0x13004148 }, /* 1-up (hidden in tree/pole) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    {   0,  28,   3, 0x00, 0 },
    {   1,  26,   6, 0x0A, 0 },
    { 240,  14,   6, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x044FF0E0 */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x504CA0)),
    /* 0x044FF0E0 */ TERRAIN(/*terrainData*/ 28_mc_area3_collision),
    /* 0x044FF0E0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_10),
    /* 0x044FF0E0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area4_objects[] = {
    {   5953,    420, -11293,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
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
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 2 }, 0x1F00706C }, /* ai object */
    {   5031,    450,   -892,    0,    0,    0, 0x1F, 0x7A, { 208, 0, 1, 0 }, 0x13003E3C }, /* Star */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area4_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    { 240,  26,   8, 0x0B, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x044FF1D4 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x504630)),
    /* 0x044FF1D4 */ TERRAIN(/*terrainData*/ 28_mc_area4_collision),
    /* 0x044FF1D4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_57),
    /* 0x044FF1D4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area5_objects[] = {
    {    588,   1845,  -4623,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    515,  -2155,  -1351,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   9384,   5339,  -4883,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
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
    {   3259,   3557,  -7157,    0,  269,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   4609,   5303,  -4782,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2805,   3557,  -6174,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {  10043,   5339,  -9365,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {      0,  -1410,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   6478,   9947,  -7558,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   3903,   3557,  -8782,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  10324,   5339,  -9729,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8940,   6394,  -8662,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   9413,   5339,  -4839,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   7349,   4898,  -5154,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   6094,   3578,  -1229,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  10715,   1845,   -433,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   5238,   3578,  -7209,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8102,   3638,  -8312,    0,    0,    0, 0x1F, 0x00, { 3, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {   6478,   9920,  -7558,    0,    0,    0, 0x1F, 0x89, { 0, 11, 0, 0 }, 0x13002250 }, /* [!] Box */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 2, 3, 0, 8 }, 0x1F00706C }, /* ai object */
    {    997,   1881,  -5369,    0,    0,    0, 0x1F, 0x7C, { 0, 56, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   3,  29,   3, 0x0D, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x044FF108 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x504B90)),
    /* 0x044FF108 */ TERRAIN(/*terrainData*/ 28_mc_area5_collision),
    /* 0x044FF108 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x044FF108 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area6_objects[] = {
    {   4149,   2498,   -820,    0,  236,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,  -2100,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -939,   1513,   -174,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   2007,   1513,   -720,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1340,   3399,  -1363,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {  -1229,   1513,   -215,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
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
    {  -1299,   3881,  -2718,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {    884,   4374,  -3928,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   2988,   4340,  -4534,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   2440,   7218,  -6407,    0,   81,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   2020,   1513,  -1471,    0,    3,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {      9,   2606,  -1750,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2986,   3233,  -3336,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4075,   3526,  -4880,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -469,   4374,  -5008,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {     79,   7081,  -6651,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -3095,   7081,  -6458,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2103,   7218,  -7614,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4494,   1637,  -2805,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2838,    877,  -1768,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   4108,   3526,  -4755,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   1912,   5554,  -4073,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   2172,   7218,  -7862,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   1428,   3283,  -2210,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {  -1482,   8111,  -7684,    0,    0,    0, 0x1F, 0x89, { 0, 10, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2027,   1513,  -1516,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1331,   3399,  -1337,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3389,   3233,  -3447,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1417,   2233,  -2174,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3021,   4340,  -4499,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1991,   3881,  -3136,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1120,   4374,  -4665,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    370,   7081,  -7622,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -557,   7081,  -5794,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1669,   7781,  -8759,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1818,   7218,  -8651,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3207,   3526,  -6361,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {  -1482,   8111,  -7684,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 8 }, 0x1F00706C }, /* ai object */
    {      4, -24556,     60,    0,    0,    0, 0x1F, 0x00, { 14, 0, 122, 144 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    {   0,  28,   6, 0x00, 0 },
    {   1,  29,   3, 0x0E, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x044FF134 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x504A80)),
    /* 0x044FF134 */ TERRAIN(/*terrainData*/ 28_mc_area6_collision),
    /* 0x044FF134 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x044FF134 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area7_objects[] = {
    {  -3032,  -1667,  -4946,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2428,  -5186,   -128,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 32 }, 0x1F00706C }, /* ai object */
    {   -592,   3024,    206,    0,    0,    0, 0x1F, 0x00, { 77, 0, 1, 0 }, 0x1F00147C }, /* None */
    {   -320,   2874,    249,    0,    0,    0, 0x1F, 0x00, { 40, 10, 2, 77 }, 0x1F001930 }, /* Deathtimer */
    {   -320,   2874,    249,    0,    0,    0, 0x1F, 0x00, { 27, 252, 1, 0 }, 0x004052F4 }, /* None */
    {  -3032,  -2177,  -4946,    0,   94,    0, 0x1F, 0x00, { 30, 18, 0, 0 }, 0x1F001444 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x044FF15C */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x504970)),
    /* 0x044FF15C */ TERRAIN(/*terrainData*/ 28_mc_area7_collision),
    /* 0x044FF15C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_45),
    /* 0x044FF15C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area8_objects[] = {
    {   2674,    886,   5122,    0,   94,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3462,   1116,  -3210,    0,   90,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000B8C }, /* Thwomp 2 */
    {   3463,   1976,  -1480,    0,  180,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   1778,   2562,    -88,    0,   90,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   1148,   2562,   -996,    0,  225,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   1916,   2560,   2603,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1676,   2560,   2308,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1280,   3578,    896,    0,    0,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {   1811,   2499,   1598,    0,    0,    0, 0x1F, 0xB2, { 0, 0, 0, 0 }, 0x13000C28 }, /* Tumbling platform group (Whomp's Fortress) */
    {  -1843,   1065,   3911,    0,  180,    0, 0x1F, 0x80, { 0, 64, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   3336,   1075,   -771,    0,   90,    0, 0x1F, 0xAD, { 0, 1, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3337,   1075,  -1789,    0,   90,    0, 0x1F, 0xAD, { 0, 2, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3332,   1075,  -2802,    0,   90,    0, 0x1F, 0xAD, { 0, 3, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3836,   1116,   -736,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3842,   1116,  -1755,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3843,   1116,  -2774,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -237,   2559,   2316,    0,    0,    0, 0x1F, 0xAF, { 0, 0, 0, 0 }, 0x130006E0 }, /* Rotating counter-clockwise (bridge in Whomp's Fortress) */
    {      0,   3584,      0,    0,    0,    0, 0x1F, 0x08, { 0, 0, 0, 0 }, 0x130005D8 }, /* Solid object (Whomp's Fortress tower) */
    {    406,   5623,     -6,    0,    0,    0, 0x1F, 0x7A, { 205, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {   1280,   3704,    968,    0,  180,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {   1009,   2560,   -660,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {  -1337,   2560,   2432,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {   -511,   3584,      0,    0,    0,    0, 0x1F, 0x39, { 0, 0, 0, 0 }, 0x130006A4 }, /* Explodes when punched (Whomp's Fortress tower door) */
    {      0,   3519,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130012F4 }, /* Tower Platform Group (also disables collision type 0x65 camera settings) */
    {   -133,   3734,  -2976,    0,    0,    0, 0x1F, 0x7A, { 206, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {  -1462,   2560,   -810,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -508,   2560,  -1598,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2075,   2560,    226,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   -361,   3704,     -1,    0,   92,    0, 0x1F, 0x7A, { 207, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   4658,    291,   5038,    0,  225,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   2568,    273,   4641,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2557,    764,   4643,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130033EC }, /* Hoot the Owl */
    {  -1595,   1024,   3918,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1431,   1024,   3919,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1262,   1024,   3920,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1677,   2560,   2602,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2951,   2600,   -895,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   3287,   1115,  -4037,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   3328,   1075,   1330,    0,   90,    0, 0x1F, 0xAE, { 0, 0, 0, 0 }, 0x13003910 }, /* Rock Formation with eyes */
    {   3319,   1075,    -30,    0,   90,    0, 0x1F, 0xAE, { 0, 0, 0, 0 }, 0x13003910 }, /* Rock Formation with eyes */
    {   3328,   1075,    630,    0,    0,    0, 0x1F, 0xB1, { 0, 0, 0, 0 }, 0x13003940 }, /* Large Rock With Eyes */
    {      0,   2000,      0,    0,   87,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 2, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -1029,   1114,   1019,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   3209,   1101,   4068,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    684,    930,   2638,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area8_warps[] = {
    {  10,   9,  15, 0x00, 0 },
    {   0,  28,   8, 0x00, 0 },
    {   1,  28,   8, 0x00, 0 },
    {   2,  28,   8, 0x00, 0 },
    {   3,  28,   8, 0x04, 0 },
    {   4,  28,   8, 0x03, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x044FF29C */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x5040B0)),
    /* 0x044FF29C */ TERRAIN(/*terrainData*/ 28_mc_area8_collision),
    /* 0x044FF29C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x044FF29C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area9_objects[] = {
    {   3084,   1256,   5248,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3306,   1117,   1281,    0,   90,    0, 0x1F, 0xAE, { 0, 0, 0, 0 }, 0x13003910 }, /* Rock Formation with eyes */
    {   3462,   1116,  -3210,    0,   90,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000B8C }, /* Thwomp 2 */
    {   3463,   1976,  -1480,    0,  180,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   1807,   2594,    -84,    0,   90,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {    396,   2594,  -1628,    0,  225,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   2084,   2594,   2650,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1660,   2594,   2220,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2560,    301,   4608,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1280,   3613,    896,    0,    0,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {   1802,   2529,   1610,    0,    0,    0, 0x1F, 0xB2, { 0, 0, 0, 0 }, 0x13000C28 }, /* Tumbling platform group (Whomp's Fortress) */
    {  -1817,   1065,   3900,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   3306,   1117,      1,    0,   90,    0, 0x1F, 0xAE, { 0, 0, 0, 0 }, 0x13003910 }, /* Rock Formation with eyes */
    {   3329,   1117,   -741,    0,   90,    0, 0x1F, 0xAD, { 0, 1, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3332,   1118,  -1758,    0,   90,    0, 0x1F, 0xAD, { 0, 2, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3331,   1117,  -2772,    0,   90,    0, 0x1F, 0xAD, { 0, 3, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3836,   1116,   -736,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3842,   1116,  -1755,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3843,   1116,  -2774,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -237,   2594,   2316,    0,    0,    0, 0x1F, 0xAF, { 0, 0, 0, 0 }, 0x130006E0 }, /* Rotating counter-clockwise (bridge in Whomp's Fortress) */
    {      0,   3613,      0,    0,    0,    0, 0x1F, 0x08, { 0, 0, 0, 0 }, 0x130005D8 }, /* Solid object (Whomp's Fortress tower) */
    {    406,   5623,     -6,    0,    0,    0, 0x1F, 0x7A, { 4, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   1280,   3739,    968,    0,  180,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {   1055,   1950,   -938,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {  -1107,   1950,   2316,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {   -511,   3613,      0,    0,    0,    0, 0x1F, 0x39, { 0, 0, 0, 0 }, 0x130006A4 }, /* Explodes when punched (Whomp's Fortress tower door) */
    {      0,   3519,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130012F4 }, /* Tower Platform Group (also disables collision type 0x65 camera settings) */
    {   1757,   3548,  -3151,    0,    0,    0, 0x1F, 0x07, { 0, 0, 0, 0 }, 0x13002A48 }, /* Static object */
    {   1757,   3615,  -3151,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   1757,   3895,  -3151,    0,    0,    0, 0x1F, 0x7A, { 5, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -1462,   2594,   -810,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1160,   2594,  -1915,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1462,   2594,    345,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2559,    754,   4605,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130033EC }, /* Hoot the Owl */
    {      0,  -3101,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1888,   2600,  -2303,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   3306,   1116,  -3982,    0,    0,    0, 0x1F, 0x00, { 0, 8, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 8 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area9_warps[] = {
    {  10,   9,   1, 0x0A, 0 },
    {  11,   9,   1, 0x0C, 0 },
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
    {   7,  28,   9, 0x08, 0 },
    {   8,  28,   9, 0x07, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x044FF184 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x504860)),
    /* 0x044FF184 */ TERRAIN(/*terrainData*/ 28_mc_area9_collision),
    /* 0x044FF184 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x044FF184 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area10_objects[] = {
    {   2570,    765,   4961,    0,   89,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3306,   1117,   1281,    0,   90,    0, 0x1F, 0xAE, { 0, 0, 0, 0 }, 0x13003910 }, /* Rock Formation with eyes */
    {   3462,   1116,  -3210,    0,   90,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000B8C }, /* Thwomp 2 */
    {   3463,   1976,  -1480,    0,  180,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {   1807,   2594,    -84,    0,   90,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   2084,   2594,   2650,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1660,   2594,   2220,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2550,    301,   4559,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1280,   4825,    896,    0,    0,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13000600 }, /* Solid object (Bullet Bill cannon collision) */
    {   1802,   2529,   1610,    0,    0,    0, 0x1F, 0xB2, { 0, 0, 0, 0 }, 0x13000C28 }, /* Tumbling platform group (Whomp's Fortress) */
    {  -1817,   1065,   3900,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   3306,   1117,      1,    0,   90,    0, 0x1F, 0xAE, { 0, 0, 0, 0 }, 0x13003910 }, /* Rock Formation with eyes */
    {   3329,   1117,   -741,    0,   90,    0, 0x1F, 0xAD, { 0, 1, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3332,   1118,  -1758,    0,   90,    0, 0x1F, 0xAD, { 0, 2, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3331,   1117,  -2772,    0,   90,    0, 0x1F, 0xAD, { 0, 3, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   3836,   1116,   -736,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3842,   1116,  -1755,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3843,   1116,  -2774,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -237,   2594,   2316,    0,    0,    0, 0x1F, 0xAF, { 0, 0, 0, 0 }, 0x130006E0 }, /* Rotating counter-clockwise (bridge in Whomp's Fortress) */
    {      0,   4844,      0,    0,    0,    0, 0x1F, 0x08, { 0, 0, 0, 0 }, 0x130005D8 }, /* Solid object (Whomp's Fortress tower) */
    {   -406,   4841,     13,    0,    0,    0, 0x1F, 0x7A, { 6, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   1280,   4951,    968,    0,  180,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1300179C }, /* Bullet Bill generator */
    {    584,   2419,   2704,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {   -511,   4844,      0,    0,    0,    0, 0x1F, 0x39, { 0, 0, 0, 0 }, 0x130006A4 }, /* Explodes when punched (Whomp's Fortress tower door) */
    {      0,   4750,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130012F4 }, /* Tower Platform Group (also disables collision type 0x65 camera settings) */
    {   1757,   3548,  -3151,    0,    0,    0, 0x1F, 0x07, { 0, 0, 0, 0 }, 0x13002A48 }, /* Static object */
    {   1757,   3615,  -3151,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003970 }, /* Sliding Brick Platform */
    {   1757,   3655,  -3151,    0,    0,    0, 0x1F, 0xD7, { 1, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1462,   2594,   -810,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1462,   2594,    345,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2549,    754,   4556,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130033EC }, /* Hoot the Owl */
    {      0,  -3101,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 3, 0, 8 }, 0x1F00706C }, /* ai object */
    {    -52,   2461,    174,    0,   90,    0, 0x1F, 0xB2, { 0, 0, 0, 0 }, 0x13000C28 }, /* Tumbling platform group (Whomp's Fortress) */
    {   -457,   2589,  -2241,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {   3086,    285,   5301,    0,   89,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13005120 }, /* Piranha Plant (THI, Sizeable) */
    {   4659,    285,   5049,    0,   89,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   2512,   1104,  -4016,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {  -1962,   2589,  -2308,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {  -1800,   2589,     28,    0,    0,    0, 0x1F, 0x67, { 0, 0, 0, 0 }, 0x13002BCC }, /* Small Whomp */
    {   1280,   5361,    922,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1280,   5361,    922,    0,    0,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1280,   5361,    922,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2441,    194,  -4407,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1322,   2589,   1335,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    719,   2589,  -1478,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -394,   2589,  -2074,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   3863,    194,  -4445,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   3709,   1424,    771,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -284,   1518,   2307,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    380,   6814,    -91,    0,    0,    0, 0x1F, 0x00, { 7, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {   1198,   3044,    300,    0,  180,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x130082C0 }, /* None */
    {    958,   3634,    808,    0,  180,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x130082C0 }, /* None */
    {   2899,   4141,    193,    0,    0,    0, 0x1F, 0x00, { 10, 9, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   3842,   1386,  -1755,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2633,   1104,  -3848,    0,    0,    0, 0x1F, 0x81, { 0, 5, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {   2631,   1104,  -3647,    0,    0,    0, 0x1F, 0x81, { 0, 5, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -1582,    194,  -4264,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x1300589C }, /* None */
    {   3414,   1681,   1836,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2239,    413,  -1202,    0,   90,    0, 0x1F, 0x81, { 0, 5, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -2435,    413,  -1199,    0,   90,    0, 0x1F, 0x81, { 0, 5, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -2903,    413,  -1173,    0,    0,    0, 0x1F, 0xC3, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -2923,    413,    -87,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1872,   2419,   -649,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {  -2135,   3022,   -123,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -1657,   2589,  -1628,    0,    0,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {   -592,   2589,  -2521,    0,  268,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   4618,    285,  -3445,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4489,    454,  -2505,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x13005598 }, /* Three butterflies group (2 turn into bombs, 1 gives a mushroom) */
    {   4721,    454,  -2247,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x13005598 }, /* Three butterflies group (2 turn into bombs, 1 gives a mushroom) */
    {   4610,    454,  -3441,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x13005598 }, /* Three butterflies group (2 turn into bombs, 1 gives a mushroom) */
    {   4328,    454,   5190,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x13005598 }, /* Three butterflies group (2 turn into bombs, 1 gives a mushroom) */
    {   1870,   2800,   2587,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1684,    951,   1954,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1872,   4664,   -649,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13007F60 }, /* None */
    {    415,    194,  -4292,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x1300589C }, /* None */
    {   2336,    194,  -4292,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x1300589C }, /* None */
    {   4681,    285,   1117,    0,   89,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {     -6,   7444,      5,    0,    0,    0, 0x1F, 0x7A, { 55, 0, 1, 0 }, 0x13003E3C }, /* Star */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area10_warps[] = {
    {  10,   9,   1, 0x0A, 0 },
    {  11,   9,   1, 0x0C, 0 },
    {  12,   9,   1, 0x0B, 0 },
    {  13,   9,   1, 0x0E, 0 },
    {  14,   9,   1, 0x0D, 0 },
    {   0,   9,   1, 0x0A, 0 },
    {   1,   9,   1, 0x0A, 0 },
    {   2,   9,   1, 0x0A, 0 },
    {   3,   9,   1, 0x0A, 0 },
    {   4,   9,   1, 0x0A, 0 },
    {   5,  28,  10, 0x06, 0 },
    {   6,  28,  10, 0x05, 0 },
    {   7,  28,   9, 0x08, 0 },
    {   8,  28,   9, 0x07, 0 },
    {   9,  28,   2, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x044FF24C */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x5042E0)),
    /* 0x044FF24C */ TERRAIN(/*terrainData*/ 28_mc_area10_collision),
    /* 0x044FF24C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_119),
    /* 0x044FF24C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area12_objects[] = {
    {   8537,   1126,  -8580,    0,  313,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2752,    660,  -3594,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4547,    908,  -1876,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2767,    973,  -1999,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4588,    987,  -1545,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   3078,    785,  -2639,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   4821,    705,  -3024,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   3998,    705,  -3455,    0,    0,    0, 0x1F, 0x00, { 10, 4, 2, 0 }, 0x13007DD0 }, /* None */
    {   3399,    915,  -3186,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F00147C }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area12_warps[] = {
    {  10,   9,  12, 0x00, 0 },
    { 240,  26,   9, 0x10, 0 },
    { 241,  26,   9, 0x11, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x044FF1FC */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x504520)),
    /* 0x044FF1FC */ TERRAIN(/*terrainData*/ 28_mc_area12_collision),
    /* 0x044FF1FC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x044FF1FC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_28_mc_area13_objects[] = {
    {      0,   1000,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -5063,   2392,   2140,    0,    0,    0, 0x1F, 0xB2, { 0, 0, 0, 0 }, 0x13000C28 }, /* Tumbling platform group (Whomp's Fortress) */
    {  -5041,   2457,   4341,    0,    0,    0, 0x1F, 0x0D, { 0, 0, 0, 0 }, 0x13000118 }, /* Giant Pole (Whomp's Fortress) */
    {  -2453,   4470,  -1299,    0,    0,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13007824 }, /* None */
    {  -2198,   4680,   -464,    0,    0,    0, 0x1F, 0xCA, { 0, 6, 0, 0 }, 0x13007824 }, /* None */
    {  -1899,   4320,    115,    0,    0,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13007824 }, /* None */
    {   1048,   7110,   3509,    0,    0,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13007824 }, /* None */
    {   1023,   7110,   2820,    0,    0,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13007824 }, /* None */
    {  -4749,   7365,    405,    0,  270,    0, 0x1F, 0xAF, { 0, 0, 0, 0 }, 0x130006E0 }, /* Rotating counter-clockwise (bridge in Whomp's Fortress) */
    {  -1269,   8534,   -355,    0,    0,    0, 0x1F, 0xCA, { 0, 40, 0, 0 }, 0x13001B70 }, /* Checkerboard elevators group */
    {    451,   9134,     -6,    0,    0,    0, 0x1F, 0x10, { 8, 0, 0, 0 }, 0x130005B4 }, /* Rotating platform (param1 = speed, param2 = collision */
    {    780,   9374,    868,    0,    0,    0, 0x1F, 0x10, { 8, 0, 0, 0 }, 0x130005B4 }, /* Rotating platform (param1 = speed, param2 = collision */
    {    244,   9554,   1887,    0,    0,    0, 0x1F, 0x10, { 8, 0, 0, 0 }, 0x130005B4 }, /* Rotating platform (param1 = speed, param2 = collision */
    {    915,   7178,   -742,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -6152,   9517,   3847,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {  -1564,   7788,   4237,    0,    0,    0, 0x1F, 0x89, { 0, 4, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4822,   8867,   1644,    0,   90,    0, 0x1F, 0xCA, { 0, 30, 0, 0 }, 0x13007824 }, /* None */
    {  -2451,   9257,  -2336,    0,    0,    0, 0x1F, 0x58, { 0, 15, 0, 0 }, 0x13000BC8 }, /* Thwomp */
    {  -2432,   9012,  -2177,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -2432,   9102,  -2177,    0,    0,    0, 0x1F, 0x7A, { 210, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -3685,   2141,  -1319,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -4642,    569,   1341,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -5125,   7365,   2221,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -1487,   8234,    282,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {     82,   7178,   4250,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {   1788,   9257,  -2197,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -6056,   9257,  -2077,    0,    0,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x13001FBC }, /* Piranha Plant */
    {  -1815,  12860,   1774,    0,    0,    0, 0x1F, 0x7A, { 209, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F00706C }, /* ai object */
    {    905,   7178,     37,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_28_mc_area13_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    {   0,  28,  13, 0x00, 0 },
    {   1,  27,  13, 0x0A, 0 },
    { 240,  27,  12, 0x06, 0 },
    { 241,  27,  12, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x044FF224 */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x504400)),
    /* 0x044FF224 */ TERRAIN(/*terrainData*/ 28_mc_area13_collision),
    /* 0x044FF224 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x044FF224 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

