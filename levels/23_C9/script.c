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

#include "levels/23_C9/header.h"


/*
 * B3313 level script for DIRE DIRE DOCKS (course id 23).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_23_c9_models[] = {
    {  100, 0x22,  0, 0xFF, 0x06003754 },
    {  101, 0x22,  0, 0xFF, 0x06003874 },
    {  102, 0x22,  0, 0xFF, 0x0D0000F0 },
    {   84, 0x22,  0, 0xFF, 0x0C000000 },
    {   85, 0x22,  0, 0xFF, 0x0C00021C },
    {   86, 0x22,  0, 0xFF, 0x0C000348 },
    {   87, 0x22,  0, 0xFF, 0x0C000104 },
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
    {  246, 0x22,  0, 0xFF, 0x09002830 },
    {   11, 0x22,  0, 0xFF, 0x09004570 },
    {  239, 0x22,  0, 0xFF, 0x09006440 },
    {  241, 0x22,  0, 0xFF, 0x09008310 },
    {  243, 0x22,  0, 0xFF, 0x0900A7B0 },
    {  247, 0x22,  0, 0xFF, 0x0900BA50 },
    {    3, 0x22,  0, 0xFF, 0x0900D920 },
    {    4, 0x22,  0, 0xFF, 0x0900F7F0 },
    {  249, 0x22,  0, 0xFF, 0x09010B40 },
    {    5, 0x22,  0, 0xFF, 0x09011CF0 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area1_objects[] = {
    {    557,    198,    764,    0,  177,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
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
    {   -250,    750,   -290,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    550,    451, -21495,    0,    0,    0, 0x1F, 0x7A, { 8, 1, 0, 0 }, 0x13003E3C }, /* Star */
    {     65,   1140,  -7755,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -266,    750,  -1074,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -260,    750,  -2176,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -252,    750,  -3490,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -244,    750,  -4846,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -256,    750,  -6393,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -247,    750,  -7792,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1383,    750,  -7712,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1372,    750,  -6327,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1372,    750,  -4823,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1368,    750,  -3379,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1384,    750,  -2057,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1381,    750,   -974,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1369,    750,   -253,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    397,    481, -21592,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    694,    481, -21618,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    550,    451, -21495,    0,    0,    0, 0x1F, 0x00, { 50, 1, 0, 0 }, 0x13007918 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 2 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area1_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,  26,   5, 0x00, 0 },
    {   1,  26,   5, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x0248F45C */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x495110)),
    /* 0x0248F45C */ TERRAIN(/*terrainData*/ 23_c9_area1_collision),
    /* 0x0248F45C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_10),
    /* 0x0248F45C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area2_objects[] = {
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
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 8 }, 0x1F00706C }, /* ai object */
    {   5031,    450,   -892,    0,    0,    0, 0x1F, 0x7A, { 135, 0, 1, 0 }, 0x13003E3C }, /* Star */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area2_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    { 240,  26,   7, 0x05, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x0248F484 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x495000)),
    /* 0x0248F484 */ TERRAIN(/*terrainData*/ 23_c9_area2_collision),
    /* 0x0248F484 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_57),
    /* 0x0248F484 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area4_objects[] = {
    {   2100,    402,   -731,    0,  181,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   2252,   1926,  -3655,    0,    0,    0, 0x1F, 0x7A, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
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
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area4_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,  14,   3, 0x0A, 0 },
    { 241,   6,  13, 0x06, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x0248F4AC */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x494EF0)),
    /* 0x0248F4AC */ TERRAIN(/*terrainData*/ 23_c9_area4_collision),
    /* 0x0248F4AC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x0248F4AC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area5_objects[] = {
    {   1671,   7006,  -1756,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   5464,  -2193,   5264,    0,  355,    0, 0x1F, 0x7A, { 108, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {   7118,  -2752,   6209,    0,   51,    0, 0x1F, 0x57, { 109, 0, 1, 0 }, 0x13002088 }, /* Penguin mother */
    {   6868,  -2752,   6209,    0,   27,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {   6993,  -2752,   6029,    0,   57,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {   2696,   5266,   -316,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13007918 }, /* None */
    {   1892,   5183,  -1376,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {   7090,  -1787,   5357,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4330,  -2365,  -8576,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   7190,  -2572,   4686,    0,    1,    0, 0x1F, 0x00, { 0, 7, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   1144,  -2062,    575,    0,  339,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {   -752,  -5310,  -1251,    0,    0,    0, 0x1F, 0x00, { 1, 4, 4, 10 }, 0x1F00706C }, /* ai object */
    {   7193,  -2752,   4964,    0,    0,    0, 0x1F, 0xF9, { 0, 0, 0, 0 }, 0x130059F0 }, /* None */
    {   6105,  -2493,   5953,    0,  355,    0, 0x00, 0x00, { 1, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2696,   5266,   -316,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13000780 }, /* Warp Hole */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area5_warps[] = {
    {  10,  13,   3, 0x0A, 0 },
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
    {   6,  36,   2, 0x0A, 0 },
    {   7,  23,   5, 0x06, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x0248F554 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x494A90)),
    /* 0x0248F554 */ TERRAIN(/*terrainData*/ 23_c9_area5_collision),
    /* 0x0248F554 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x0248F554 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area6_objects[] = {
    {   1898,   2214,   6831,    0,  209,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    399,   3401,  -8267,    0,  180,    0, 0x1F, 0x7A, { 2, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -4466,    624,   -973,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3611,    624,     49,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3096,    624,   1321,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -502,    624,   2077,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3155,    624,   5310,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    198,    624,   7288,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3334,    624,   4736,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1962,    624,   1059,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -686,    624,   3426,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2167,    624,   4458,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1726,    624,   -898,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2710,    624,   1232,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3227,    624,  -2538,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {     -8,    624,   4404,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {    768,    624,  -1446,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3245,   1114, -10975,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   1674,    624,   1922,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {  -2087,    624,    213,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {  -4459,    624,   3067,    0,    0,    0, 0x1F, 0x00, { 0, 45, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   1899,    624,  -2661,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1765,    624,  -3883,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1583,    492,  -7294,    0,    0,    0, 0x1F, 0x97, { 0, 6, 0, 0 }, 0x1F0014A0 }, /* None */
    {  -1556,    624,   5367,    0,    0,    0, 0x1F, 0x97, { 0, 6, 0, 0 }, 0x1F0014A0 }, /* None */
    {  -1834,    745, -12204,    0,    0,    0, 0x1F, 0x97, { 0, 6, 0, 0 }, 0x1F0014A0 }, /* None */
    {   1338,    624,    527,    0,    0,    0, 0x1F, 0x97, { 0, 6, 0, 0 }, 0x1F0014A0 }, /* None */
    {   3416,    586,  -6506,    0,    0,    0, 0x1F, 0x97, { 0, 6, 0, 0 }, 0x1F0014A0 }, /* None */
    {   4800,   1800,   9619,    0,    0,    0, 0x1F, 0x00, { 3, 0, 0, 0 }, 0x1F0014D0 }, /* None */
    {   2758,    624,   2806,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 8 }, 0x1F00706C }, /* ai object */
    {   2752,    833,   4488,    0,  119,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2800,    833,   4578,    0,  119,    0, 0x1F, 0x7E, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2701,    833,   4399,    0,  119,    0, 0x1F, 0x7E, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4459,    624,   3067,    0,    0,    0, 0x1F, 0x47, { 0, 45, 0, 0 }, 0x130073E0 }, /* None */
    {  -3482,   1100,   2748,    0,    0,    0, 0x1F, 0x7A, { 19, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -3445,   1520,   2780,    0,    0,    0, 0x1F, 0x05, { 19, 0, 0, 0 }, 0x130078B4 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area6_warps[] = {
    {  10,  13,   3, 0x0A, 0 },
    {  10,   9,   1, 0x0A, 0 },
    {  11,  11,   3, 0x0C, 0 },
    {  12,  11,   3, 0x0B, 0 },
    {  13,  11,   3, 0x0D, 0 },
    {  14,   9,   1, 0x0D, 0 },
    {   0,  11,   3, 0x03, 0 },
    {   1,  11,   3, 0x02, 0 },
    {   2,  11,   3, 0x00, 0 },
    {   3,  11,   3, 0x06, 0 },
    {   4,  11,   3, 0x05, 0 },
    {   5,  11,   3, 0x04, 0 },
    {   6,  11,   3, 0x01, 0 },
    {   7,  11,   2, 0x0A, 0 },
    {   8,  11,   6, 0x0A, 0 },
    {   9,  36,   2, 0x0A, 0 },
    {  15,  11,   4, 0x00, 0 },
    {  45,  23,   7, 0x2D, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x0248F4D8 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x494DE0)),
    /* 0x0248F4D8 */ TERRAIN(/*terrainData*/ 23_c9_area6_collision),
    /* 0x0248F4D8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x0248F4D8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area7_objects[] = {
    {  -1280,  -1097,  -6500,    0,  299,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    212,  -1396,  -4464,    0,   -9,    0, 0x01, 0xC3, { 0, 1, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -3086,  -1396,  -4576,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3689,  -1396,  -4051,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2492,  -1396,  -5132,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {  -4237,  -1396,  -3410,    0,  327,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1225,   1969,   -441,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -2311,   1875,  -3265,    0,  159,    0, 0x1F, 0x7C, { 0, 62, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -2482,   3062,    719,    0,   96,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   2328,   1808,   1572,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   2330,   -503,  -1295,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   1084,   2107,  -1343,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -4029,   5595,    632,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -1920,   3165,    992,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   -565,   3062,   1384,    0,  112,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {  -3317,   1888,   2938,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -1485,   3069,    683,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -1684,   3268,    683,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -1882,   3466,    683,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -2078,   3644,    683,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {    798,   1845,   -760,    0,   90,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5111,   -190,   2212,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -3572,   5639,   1009,    0,    0,    0, 0x1F, 0x89, { 0, 8, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -6612,   4560,  -4930,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1513,   -448,   3690,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1632,   -448,   3405,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1646,   -448,   3132,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1586,   -448,   2859,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   1546,   -448,   2512,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1004,   -448,   3388,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    171,   3062,   3007,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1827,  -1396,  -4294,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {  -1789,  -1396,  -4253,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2648,   5465,   1856,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1649,   2768,   3439,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4136,   3062,   1657,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2749,   2061,   3044,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -2632,   4539,  -2337,    0,    0,    0, 0x1F, 0x00, { 1, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {   -117,   3062,    -12,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   -405,   3062,   1721,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -4932,  -1396,  -2802,    0,   96,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -5617,   -550,   -311,    0,  146,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   -479,  -1396,  -2692,    0,  146,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2167,   1759,   3424,    0,  146,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   -373,   3062,   3344,    0,  146,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -1484,   3062,   2289,    0,  146,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {      2,   3062,   2588,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   -236,   3062,   2106,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {  -1486,   3062,   1282,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -2848,   4058,    590,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   -868,   3062,   2675,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -5338,   -550,    780,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -1400,  -1396,  -4184,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   1272,   -448,   3888,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -2979,     19,   3966,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {    542,  -1396,  -4597,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -3757,   3262,   2026,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   3248,    -44,   -457,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -2659,   5465,      0,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -3500,   5465,     73,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -3892,   5339,  -1994,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -3182,   5339,    964,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -8721,   3834,   1212,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -6552,   4590,  -4970,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -2053,   4885,    374,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   1069,  -5086,  -4427,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -2850,   4153,    802,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1353,   3787,  -1834,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    723,   1845,  -1315,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2261,   1922,  -2966,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2656,   1832,  -2208,    0,  158,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2394,   1832,  -2146,    0,  158,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2935,   1832,  -2335,    0,  158,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2935,   2102,  -2335,    0,  158,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2644,   2102,  -2266,    0,  158,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2382,   2102,  -2204,    0,  158,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   1256,  -1126,  -4247,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    343,   -959,   5486,    0,    0,    0, 0x1F, 0x00, { 0, 45, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2644,   1875,  -2266,    0,  158,    0, 0x1F, 0x00, { 20, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2985,   1875,  -2380,    0,  158,    0, 0x1F, 0x00, { 20, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2369,   1875,  -2143,    0,  158,    0, 0x1F, 0x00, { 20, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2779,   1875,  -2125,    0,  158,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -3086,   1875,  -2245,    0,  158,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2416,   1875,  -1983,    0,  158,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 4, 4, 10 }, 0x1F00706C }, /* ai object */
    {   1318,   5542,   -828,    0,    0,    0, 0x1F, 0xF9, { 0, 0, 0, 0 }, 0x1300862C }, /* None */
    {   1310,   5872,  -1067,    0,    0,    0, 0x1F, 0xB2, { 220, 0, 0, 0 }, 0x13007EC8 }, /* None */
    {   1318,   5542,   -828,    0,    0,    0, 0x1F, 0x00, { 120, 0, 134, 44 }, 0x1F001970 }, /* None */
    {  -2680,      0,    127,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 120, 0, 126, 200 }, 0x1F001970 }, /* None */
    {   1154,  -1126,  -4247,    0,    0,    0, 0x1F, 0x7E, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1358,  -1126,  -4249,    0,    0,    0, 0x1F, 0x7E, { 0, 15, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2490,   1875,  -3055,    0,  158,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {    481,   5581,  -1201,    0,    0,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area7_warps[] = {
    {  10,   9,   1, 0x0A, 0 },
    {   0,   9,   1, 0x0A, 0 },
    {   1,   9,   1, 0x0A, 0 },
    {   2,   9,   1, 0x0A, 0 },
    {   3,   9,   1, 0x0A, 0 },
    {   4,   9,   1, 0x0A, 0 },
    {   5,   9,   1, 0x0A, 0 },
    {   6,   9,   1, 0x0A, 0 },
    {   7,   9,   1, 0x0A, 0 },
    {   8,   9,   1, 0x0A, 0 },
    {   9,   9,   1, 0x0A, 0 },
    {  10,   9,   1, 0x0A, 0 },
    {  11,  10,   1, 0x0A, 0 },
    {  12,  10,   2, 0x0A, 0 },
    {  13,  16,   3, 0x0A, 0 },
    {  14,  11,   3, 0x00, 0 },
    {  15,  11,   6, 0x0A, 0 },
    {  45,  23,   6, 0x2D, 0 },
    {  16,  23,   7, 0x00, 0 },
    {  17,  23,   7, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x0248F500 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x494CD0)),
    /* 0x0248F500 */ TERRAIN(/*terrainData*/ 23_c9_area7_collision),
    /* 0x0248F500 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_8),
    /* 0x0248F500 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area8_objects[] = {
    {   1671,   7006,  -1756,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   5450,  -2159,   5290,    0,  355,    0, 0x1F, 0x7A, { 110, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {   7118,  -2752,   6209,    0,   51,    0, 0x1F, 0x57, { 111, 0, 1, 0 }, 0x13002088 }, /* Penguin mother */
    {   6868,  -2752,   6209,    0,   27,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {   6993,  -2752,   6029,    0,   57,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {   2696,   5266,   -316,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x13007918 }, /* None */
    {   1892,   5183,  -1376,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {   7090,  -1787,   5357,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4330,  -2365,  -8576,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   7815,  -2682,   4493,    0,    1,    0, 0x1F, 0x00, { 0, 7, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   1144,  -2062,    575,    0,  339,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {   -752,  -5310,  -1251,    0,    0,    0, 0x1F, 0x00, { 2, 4, 4, 10 }, 0x1F00706C }, /* ai object */
    {   2543,   5453,   -780,    0,  186,    0, 0x1F, 0x00, { 0, 8, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area8_warps[] = {
    {  10,  13,   3, 0x0A, 0 },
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
    {   6,  36,   2, 0x0A, 0 },
    {   7,  23,   5, 0x06, 0 },
    {   8,  23,   8, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x0248F528 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x494BB0)),
    /* 0x0248F528 */ TERRAIN(/*terrainData*/ 23_c9_area8_collision),
    /* 0x0248F528 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x0248F528 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area9_objects[] = {
    {     50,   1844,  15882,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   1760,   -200,  14500,    0,    0,    0, 0x1F, 0xF7, { 0, 20, 10, 10 }, 0x13005A4C }, /* None */
    {  -1599,   -200,  13600,    0,  180,    0, 0x1F, 0xF7, { 0, 20, 10, 10 }, 0x13005A4C }, /* None */
    {   1740,   -200,  12700,    0,    0,    0, 0x1F, 0xF7, { 0, 20, 10, 0 }, 0x13005A4C }, /* None */
    {  -1618,   -200,  11800,    0,  180,    0, 0x1F, 0xF7, { 0, 20, 10, 0 }, 0x13005A4C }, /* None */
    {     45,     60,   9552,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 2, 20 }, 0x13005A14 }, /* None */
    {     36,    -90,   8895,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 0, 60 }, 0x13005A14 }, /* None */
    {     39,      0,   8258,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 0, 90 }, 0x13005A14 }, /* None */
    {     10,      0,   7562,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 0, 40 }, 0x13005A14 }, /* None */
    {    767,    657,   5650,    0,    0,    0, 0x1F, 0x0B, { 0, 0, 0, 0 }, 0x13005A84 }, /* None */
    {   -893,    657,   4718,    0,    0,    0, 0x1F, 0x0B, { 0, 0, 0, 0 }, 0x13005A84 }, /* None */
    {    779,    657,   3537,    0,    0,    0, 0x1F, 0x0B, { 0, 0, 0, 0 }, 0x13005A84 }, /* None */
    {  -1132,    657,   2489,    0,    0,    0, 0x1F, 0x0B, { 0, 0, 0, 0 }, 0x13005A84 }, /* None */
    {     -2,   -211,  -1365,    0,    0,    0, 0x1F, 0xF3, { 0, 0, 1, 1 }, 0x13005B10 }, /* None */
    {     -1,   -211,  -3197,    0,    0,    0, 0x1F, 0xF3, { 0, 0, 1, 1 }, 0x13005B10 }, /* None */
    {     33,   -211,  -4976,    0,    0,    0, 0x1F, 0xF3, { 0, 0, 1, 1 }, 0x13005B10 }, /* None */
    {     47,    360, -10288,    0,    0,    0, 0x1F, 0x7A, { 114, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x1F00706C }, /* ai object */
    {   -649,    150,   9574,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 1, 30 }, 0x13005A14 }, /* None */
    {   -669,      0,   8884,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 10, 30 }, 0x13005A14 }, /* None */
    {   -656,   -150,   8222,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 0, 90 }, 0x13005A14 }, /* None */
    {   -645,      0,   7530,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 0, 17 }, 0x13005A14 }, /* None */
    {    611,      0,   9543,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 0, 30 }, 0x13005A14 }, /* None */
    {    595,      0,   8913,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 0, 60 }, 0x13005A14 }, /* None */
    {    608,    120,   8251,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 0, 60 }, 0x13005A14 }, /* None */
    {    589,   -210,   7561,    0,    0,    0, 0x1F, 0xF6, { 1, 5, 0, 30 }, 0x13005A14 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area9_warps[] = {
    {  10,   9,  12, 0x00, 0 },
    { 240,  27,   8, 0x20, 0 },
    { 241,  27,   8, 0x1F, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x0248F580 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x494980)),
    /* 0x0248F580 */ TERRAIN(/*terrainData*/ 23_c9_area9_collision),
    /* 0x0248F580 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_81),
    /* 0x0248F580 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area10_objects[] = {
    {      0,    390,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -9002,  -9385,  -1174,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      1,  -3509,   1046,    0,    0,    0, 0x1F, 0x05, { 0, 0, 0, 0 }, 0x130078B4 }, /* None */
    {     -9,  -3688,   1061,    0,    0,    0, 0x1F, 0x7A, { 4, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -6319,  -2611,  -3575,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   1007,  -6327,  -4609,    0,   92,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   1348,      0,   -503,    0,  270,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -4679,  -5553,  -3201,    0,  285,    0, 0x1F, 0x57, { 6, 0, 0, 0 }, 0x13002088 }, /* Penguin mother */
    {   -270,  -1798,  -5517,    0,    0,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {   2938,  -6267,   1086,    0,    0,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {    231,  -1216,    652,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    { -10344,  -3025,  -3945,    0,    0,    0, 0x1F, 0x89, { 0, 14, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   4181,  -5912,  -4604,    0,    0,    0, 0x1F, 0x7A, { 7, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   1007,  -6196,  -4609,    0,    0,    0, 0x1F, 0x05, { 0, 0, 0, 0 }, 0x130078B4 }, /* None */
    {  -5017,  -5100,  -3087,    0,  286,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F00147C }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 119, 0, 11, 11 }, 0x1F001488 }, /* music mangler */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area10_warps[] = {
    {  10,   9,  10, 0x00, 0 },
    {   0,  23,  10, 0x00, 0 },
    {   1,  23,  10, 0x00, 0 },
    {  12,  21,   9, 0x0A, 0 },
    {  11,  23,  10, 0x0C, 0 },
    { 240,  27,  12, 0x06, 0 },
    { 241,  27,  12, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x0248F620 */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x494500)),
    /* 0x0248F620 */ TERRAIN(/*terrainData*/ 23_c9_area10_collision),
    /* 0x0248F620 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_8),
    /* 0x0248F620 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area11_objects[] = {
    {  -3828,   9215,  -2255,    0,  115,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   5665,  -1660,   6658,    0,  355,    0, 0x1F, 0x7A, { 112, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {   8398,  -2433,   7130,    0,   51,    0, 0x1F, 0x57, { 113, 0, 1, 0 }, 0x13002088 }, /* Penguin mother */
    {   8216,  -2433,   7121,    0,   27,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {   8341,  -2433,   6941,    0,   57,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {  -3205,   8525,  -2592,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {  -2066,  -5713,   -977,    0,  339,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {   -752,  -5310,  -1251,    0,    0,    0, 0x1F, 0x00, { 1, 4, 0, 0 }, 0x1F00706C }, /* ai object */
    {   8187,  -1983,   7159,    0,    0,    0, 0x1F, 0x00, { 113, 0, 1, 0 }, 0x1F00147C }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area11_warps[] = {
    {  10,  13,   3, 0x0A, 0 },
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
    {   6,  36,   2, 0x0A, 0 },
    {   7,  36,   2, 0x07, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x0248F5A8 */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x494860)),
    /* 0x0248F5A8 */ TERRAIN(/*terrainData*/ 23_c9_area11_collision),
    /* 0x0248F5A8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x0248F5A8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area13_objects[] = {
    {  13672,    764,  -1630,    0,  215,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  11495,      0,  -2405,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  14387,      0,  -3476,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  13034,      0,  -5213,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   8973,      0,  -4496,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   6433,      0,  -4834,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   2591,      0,  -8349,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   2988,      0, -13053,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  13421,      0,  -3173,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {  12698,     11,  -2496,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  12086,      0,  -1590,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   5909,     11,  -5592,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   7111,     11,  -5589,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   6541,     11,  -5603,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   3349,      0,  -7174,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   2289,    210, -12415,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2289,      0, -12415,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2292,   1024, -10235,    0,    0,    0, 0x1F, 0x74, { 0, 3, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2292,   1024, -10235,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   2313,   1024,  -6911,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   2313,   1024,  -6911,    0,    0,    0, 0x1F, 0x74, { 0, 3, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2458,    256,  -8891,    0,    0,    0, 0x1F, 0x00, { 117, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {   5752,   1019,  -6988,    0,   85,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   7048,   1229,  -6935,    0,  105,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8486,   1229,  -7925,    0,  105,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   8936,   2228, -10453,    0,  105,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   8894,   2996,  -8121,    0,  132,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   7580,   2996,  -6934,    0,  132,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   6520,   3197,  -9176,    0,  132,    0, 0x1F, 0x7A, { 115, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   8519,   1024, -11133,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   8519,   1024, -11133,    0,    0,    0, 0x1F, 0x74, { 0, 3, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14800,   1091,  -7207,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  14800,   1091,  -7207,    0,    0,    0, 0x1F, 0x74, { 0, 3, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14674,   1024,  -3986,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  14674,   1024,  -3986,    0,    0,    0, 0x1F, 0x74, { 0, 3, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  16610,   -161, -16573,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4393,   -176,  -6428,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4726,   1400,  -5024,    0,    0,    0, 0x1F, 0x05, { 0, 0, 0, 0 }, 0x130078B4 }, /* None */
    {   4726,    501,  -5024,    0,  132,    0, 0x1F, 0x7A, { 116, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x1F00706C }, /* ai object */
    {  11619,    451,  -2927,    0,   57,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area13_warps[] = {
    {  10,   9,  13, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x0248F5D0 */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x494740)),
    /* 0x0248F5D0 */ TERRAIN(/*terrainData*/ 23_c9_area13_collision),
    /* 0x0248F5D0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_8),
    /* 0x0248F5D0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_23_c9_area14_objects[] = {
    {     95,    630,   -506,    0,   38,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   6345,   3544,  -6539,    0,   85,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   5056,   3714,  -6983,    0,   85,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3496,   3964,  -6830,    0,   85,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   4182,    919,     46,    0,  270,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   1395,    919,   1298,    0,   50,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   7900,   3544,  -5545,    0,    7,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   3948,   3783,  -3136,    0,   85,    0, 0x1F, 0x77, { 0, 1, 0, 0 }, 0x00410000 }, /* None */
    {   7130,   1565,     60,    0,  300,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   4499,   1277,  -1555,    0,  281,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {    693,      0,   -130,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   5050,    919,   -761,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1854,    840,  -1293,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1539,    840,    206,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    430,    840,   1087,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   3878,   4443,  -3177,    0,    0,    0, 0x1F, 0x00, { 118, 0, 1, 0 }, 0x1F00147C }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x1F00706C }, /* ai object */
    {   4171,   3783,  -3646,    0,  318,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
    {   3683,    919,   -677,    0,  318,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
    {   3417,    919,   1170,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13002A48 }, /* Static object */
    {   1018,      0,   -939,    0,  270,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2102,    840,   -881,    0,  270,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1885,    840,   -281,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   4950,    919,   1702,    0,  270,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   7967,   1858,  -2333,    0,  270,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5090,   4254,  -7063,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   3817,   1407,    790,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3817,   1407,   1690,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4994,   1487,  -1480,    0,  270,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2275,   4413,  -5857,    0,  281,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_23_c9_area14_warps[] = {
    {  10,   9,  14, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x0248F5F8 */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x494620)),
    /* 0x0248F5F8 */ TERRAIN(/*terrainData*/ 23_c9_area14_collision),
    /* 0x0248F5F8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_59),
    /* 0x0248F5F8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

