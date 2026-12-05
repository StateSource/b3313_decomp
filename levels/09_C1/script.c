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

#include "levels/09_C1/header.h"


/*
 * B3313 level script for BOB OMB BATTLEFIELD (course id 9).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_09_c1_models[] = {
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
    {   29, 0x22,  0, 0xFF, 0x0056B060 },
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
    {  214, 0x22,  0, 0xFF, 0x09002C30 },
    {   53, 0x22,  0, 0xFF, 0x09003F90 },
    {   64, 0x22,  0, 0xFF, 0x0900A790 },
    {    3, 0x22,  0, 0xFF, 0x0900E490 },
    {  233, 0x22,  0, 0xFF, 0x09010390 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area0_objects[] = {
    {  -1600,      0, -14724,    0,  240,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {    253,    662,   3385,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {    174,    662,   5264,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    326,    662,   5266,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    271,    161,  -2158,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {    275,    161,  -5382,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {    269,    161,  -8527,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {    443,    161, -12425,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {    268,      0, -14501,    0,   42,    0, 0x1F, 0xDD, { 156, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {    255,     64,   8483,    0,  182,    0, 0x1F, 0x7C, { 0, 88, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {    254,    662,   4288,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2737,      0,  -5451,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x13005024 }, /* Mad Piano */
    {  -1881,      0, -14837,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1934,      0, -15133,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2186,      0, -14688,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 100, 100, 0, 0 }, 0x1F001488 }, /* music mangler */
    {  -2201,      0,  -5470,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -2201,      0,  -5470,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {  -2116,    212, -15022,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area0_warps[] = {
    {  10,   9,  11, 0x00, 0 },
    {   0,  24,  15, 0x00, 0 },
    {   1,  24,  15, 0x00, 0 },
    {   2,  24,  15, 0x00, 0 },
    {   3,  24,  15, 0x00, 0 },
    {   4,  24,   3, 0x17, 0 },
    {   5,  17,   4, 0x0A, 0 },
    { 242,  14,   3, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_1[] = {
    /* 0x014CDD34 */ AREA(/*index*/ 0, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D2FF0)),
    /* 0x014CDD34 */ TERRAIN(/*terrainData*/ 09_c1_area0_collision),
    /* 0x014CDD34 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_4),
    /* 0x014CDD34 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area1_objects[] = {
    {  -2007,   1170,  -3102,    0,   32,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -2842,      0,  -4422,    0,   29,    0, 0x1F, 0x25, { 121, 16, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2712,      0,  -4492,    0,  208,    0, 0x1F, 0x25, { 0, 7, 0, 0 }, 0x13000B0C }, /* Door */
    {   2124,    510,   4056,    0,  209,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -9392,    120,  -7021,    0,    0,    0, 0x1F, 0x54, { 0, 18, 0, 0 }, 0x13002710 }, /* Boo Buddy With Cage */
    {  -3394,      0,  -3297,    0,  266,    0, 0x1F, 0x26, { 0, 20, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -682,      0,  -3291,    0,  270,    0, 0x1F, 0x26, { 0, 19, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -7784,  -5467, -13112,    0,   31,    0, 0x1F, 0x00, { 50, 22, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -7815,   -267, -13212,    0,   31,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -6442,    -19, -10659,    0,   29,    0, 0x1F, 0x25, { 121, 16, 0, 0 }, 0x13000B0C }, /* Door */
    {  -6307,    -19, -10730,    0,  208,    0, 0x1F, 0x25, { 0, 7, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -5587,      0,  -5353,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -7006,      0,  -6163,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -8579,      0,  -6043,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -8730,      0,  -7485,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -6400,      0,  -7134,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -6950,      0,  -8702,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -9102,      0,  -8783,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area1_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    {  21,  19,   1, 0x15, 0 },
    {   0,   5,   2, 0x00, 0 },
    {   1,   5,   2, 0x01, 0 },
    {   2,   6,   1, 0x00, 0 },
    {   3,  26,   1, 0x00, 0 },
    {   4,   6,   3, 0x00, 0 },
    {   5,  36,   1, 0x0A, 0 },
    {   6,   4,   3, 0x0A, 0 },
    {   7,   5,   1, 0x00, 0 },
    {   8,  36,   2, 0x0A, 0 },
    {   9,  23,   3, 0x0A, 0 },
    {  11,  23,   4, 0x0A, 0 },
    {  12,  23,   5, 0x0A, 0 },
    {  13,  25,   4, 0x0A, 0 },
    {  14,  19,   1, 0x0A, 0 },
    {  15,  14,   1, 0x0A, 0 },
    {  16,   6,   1, 0x05, 0 },
    {  17,  19,   1, 0x0A, 0 },
    {  18,  14,   3, 0x0A, 0 },
    {  19,  26,   1, 0x01, 0 },
    {  20,  16,   2, 0x1B, 0 },
    {  22,  33,   1, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  24,   1, 0x0B, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x014CDCE4 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D3230)),
    /* 0x014CDCE4 */ TERRAIN(/*terrainData*/ 09_c1_area1_collision),
    /* 0x014CDCE4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_99),
    /* 0x014CDCE4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area2_objects[] = {
    {  -2008,    728,   6690,    0,  182,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 26, 2, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   1008,   -321,    877,    0,   90,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -4944,   -431,    829,    0,  182,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -4384,   -412,  -3815,    0,   91,    0, 0x1F, 0x00, { 50, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1963,   -398,  -6093,    0,    0,    0, 0x1F, 0x00, { 50, 6, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1970,    -14,  -4757,    0,    0,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1010,    -14,  -3778,    0,  270,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2940,    -14,  -3815,    0,   85,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -119,   -238, -11756,    0,  179,    0, 0x1F, 0x00, { 30, 7, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -140,    185,  -5757,    0,    0,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -141,    182,  -8743,    0,    0,    0, 0x1F, 0x24, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    461,      0,  -2022,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    -54,   -238, -11676,    0,  179,    0, 0x1F, 0x00, { 0, 7, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -222,   -236,  -9218,    0,   91,    0, 0x1F, 0x00, { 50, 8, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    900,   -321,    811,    0,   90,    0, 0x1F, 0x00, { 40, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -4905,   -431,    928,    0,  182,    0, 0x1F, 0x00, { 40, 3, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -442,    225,  -1475,    0,  179,    0, 0x1F, 0x00, { 10, 1, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 27, 1, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   -196,    225,  -1465,    0,  179,    0, 0x1F, 0x00, { 10, 1, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {    988,    190,  -3789,    0,  266,    0, 0x1F, 0x00, { 30, 2, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {    988,    490,  -3789,    0,  266,    0, 0x1F, 0x00, { 30, 2, 1, 0 }, 0x13000780 }, /* Warp Hole */
    {    578,    190,  -4064,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {     96,    190,  -1830,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 2, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -1968,   -142,  -3738,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {  -1968,   -142,  -3738,    0,    0,    0, 0x1F, 0x00, { 0, 9, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -1940,   -182,    935,    0,  182,    0, 0x1F, 0x00, { 0, 13, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -1940,   -182,    935,    0,  182,    0, 0x1F, 0x00, { 0, 14, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area2_warps[] = {
    {  10,  26,   3, 0x01, 0 },
    {   0,   9,   2, 0x00, 0 },
    {   1,  28,   5, 0x0A, 0 },
    {   2,  10,   3, 0x0A, 0 },
    {   3,  21,   2, 0x0A, 0 },
    {   4,  31,   3, 0x0A, 0 },
    {   5,  13,   5, 0x0A, 0 },
    {   6,   5,   3, 0x0A, 0 },
    {   7,  27,   2, 0x0A, 0 },
    {   8,  27,   3, 0x0A, 0 },
    { 242,  31,   4, 0x0A, 0 },
    {   9,  26,   9, 0x01, 0 },
    {  11,  28,  11, 0x00, 0 },
    {  12,  28,  11, 0x00, 0 },
    {  13,  28,  11, 0x00, 0 },
    {  14,  28,  11, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x014CDDD4 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D2BB0)),
    /* 0x014CDDD4 */ TERRAIN(/*terrainData*/ 09_c1_area2_collision),
    /* 0x014CDDD4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_80),
    /* 0x014CDDD4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area3_objects[] = {
    {    891,      0,  -6325,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    922,  -1294,   9653,    0,    0,    0, 0x1F, 0x00, { 78, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {   1446,    176,  -4076,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    335,    176,  -4065,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1439,    176,  -2934,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    335,    176,  -2929,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1446,    176,  -1290,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    322,    176,  -1285,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    329,    176,   -180,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1438,    176,   -189,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1439,    176,   1502,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    332,    176,   1516,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1442,    176,   2428,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    318,    176,   2437,    0,  357,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1593,      0,  -1803,    0,  213,    0, 0x1F, 0xDD, { 39, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   3361,    115,  -4936,    0,  266,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -1355,    115,  -2153,    0,  266,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3442,    115,    640,    0,  266,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -1360,    115,   3370,    0,  266,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3372,    115,   3360,    0,  266,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   2589,    150,  -2178,    0,  273,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   2509,    150,   3417,    0,  273,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -1111,    150,    581,    0,   88,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   1390,  -1020,  11306,    0,  273,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {    503,  -1020,  11346,    0,   91,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   1654,  -1332,  11485,    0,    1,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    259,  -1332,  11474,    0,    1,    0, 0x1F, 0x91, { 0, 10, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   -148,   -206,  -7411,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2320,   -206,  -5672,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    881,    -21,  -7874,    0,    0,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    881,   -201,  -7874,    0,    0,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    672,   -201,  -7876,    0,    0,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   1121,   -201,  -7900,    0,    0,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   1121,     99,  -7900,    0,    0,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {    672,     99,  -7905,    0,    0,    0, 0x1F, 0x00, { 60, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 32 }, 0x1F00706C }, /* ai object */
    {      4, -32748,     20,    0,    0,    0, 0x1F, 0x00, { 14, 0, 160, 160 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    {   0,   9,   3, 0x00, 0 },
    {   1,  24,   4, 0x08, 0 },
    { 240,  24,   3, 0x1F, 0 },
    { 241,  24,   3, 0x20, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x014CDBF4 */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D38A0)),
    /* 0x014CDBF4 */ TERRAIN(/*terrainData*/ 09_c1_area3_collision),
    /* 0x014CDBF4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_51),
    /* 0x014CDBF4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_HAUNTED_HOUSE),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area4_objects[] = {
    {      0,   2350,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   1931,   -171,   3031,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3071,   -171,  -1767,    0,   64,    0, 0x1F, 0x26, { 0, 20, 0, 0 }, 0x13000AFC }, /* Door (warping) */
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
    {  -1829,   -171,   3021,    0,   90,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -3486,   -171,   3032,    0,   90,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4360,   -171,    342,    0,    1,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -995,   -171,   -627,    0,  241,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {     91,   -171,   1695,    0,  180,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    -55,   -171,   1694,    0,    0,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1228,   -171,   5298,    0,  179,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   2474,   -171,   2509,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -4311,   -171,   3054,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {     43,   -171,   3195,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2483,      9,  -1549,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -1429,      9,   4454,    0,  277,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -4306,     39,   4353,    0,  178,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -4365,     88,    905,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   3775,      0,   3006,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   3096,      0,   3532,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   4108,      0,   3832,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {   3012,     90,   2044,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2997,   -171,  -1899,    0,  242,    0, 0x1F, 0x26, { 0, 21, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     17,    171,   7994,    0,  182,    0, 0x1F, 0x25, { 2, 23, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -135,    171,   7999,    0,    1,    0, 0x1F, 0x25, { 2, 24, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -4453,   -171,   -933,    0,    0,    0, 0x1F, 0xD6, { 30, 0, 0, 0 }, 0x1300658C }, /* None */
    {  -4295,   -171,   -936,    0,  180,    0, 0x1F, 0xD6, { 30, 0, 0, 0 }, 0x1300658C }, /* None */
    {  -4346,   -103,  -2581,    0,  180,    0, 0x1F, 0xDD, { 61, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {  -1026,   -439,   1783,    0,  180,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -4398,   2741,  -3048,    0,    2,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1211,   -439,   1784,    0,  180,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1396,   -439,   1778,    0,  180,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1575,   -439,   1782,    0,  180,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1643,   -439,   1785,    0,  180,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -968,   -433,   1852,    0,  180,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -968,   -343,   1852,    0,  180,    0, 0x1F, 0x00, { 20, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1130,   -343,   1770,    0,  180,    0, 0x1F, 0x00, { 20, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1345,   -343,   1775,    0,  180,    0, 0x1F, 0x00, { 20, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1556,   -343,   1820,    0,  180,    0, 0x1F, 0x00, { 20, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -1717,   -343,   1820,    0,  180,    0, 0x1F, 0x00, { 20, 4, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -754,    171,   7144,    0,  273,    0, 0x1F, 0x26, { 0, 8, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -747,    171,   7296,    0,   93,    0, 0x1F, 0x26, { 0, 7, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1203,    249,   7157,    0,  118,    0, 0x1F, 0x7C, { 0, 50, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {    788,    171,   7147,    0,  270,    0, 0x1F, 0x26, { 0, 9, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    789,    171,   7298,    0,   90,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 8 }, 0x1F00706C }, /* ai object */
    {  -2183,   -171,   1757,    0,  277,    0, 0x1F, 0x16, { 0, 12, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -4538,   -171,   4813,    0,  139,    0, 0x1B, 0xDD, { 67, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {  -4538,   -171,   4813,    0,  139,    0, 0x1D, 0xDD, { 8, 8, 1, 43 }, 0x13002EF8 }, /* Toad */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    {   0,   9,   4, 0x00, 0 },
    {  20,  27,   8, 0x03, 0 },
    {  21,  27,   8, 0x04, 0 },
    {  23,  26,   4, 0x03, 0 },
    {  24,  26,   4, 0x02, 0 },
    {   1,   9,   4, 0x00, 0 },
    {   2,  26,   2, 0x11, 0 },
    {   3,  11,   6, 0x0A, 0 },
    {   4,   7,   4, 0x0A, 0 },
    {   5,  10,   2, 0x0A, 0 },
    {   6,  12,   4, 0x0A, 0 },
    {   7,  18,   2, 0x10, 0 },
    {   8,  18,   2, 0x11, 0 },
    {   9,  25,   4, 0x0B, 0 },
    {  11,  25,   4, 0x09, 0 },
    { 242,  31,   4, 0x0A, 0 },
    {  12,   6,  11, 0x05, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x014CDC94 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D3450)),
    /* 0x014CDC94 */ TERRAIN(/*terrainData*/ 09_c1_area4_collision),
    /* 0x014CDC94 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_78),
    /* 0x014CDC94 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area5_objects[] = {
    {     65,  -1685,   4984,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -268,  -7380,  -1017,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -600,  -7380,   -687,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -298,  -7380,   -689,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {     34,  -7380,   -689,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -298,  -7380,   -358,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -613,  -7380,   -357,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {     34,  -7380,   -358,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {     44,  -7380,  -1027,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -303,  -1985,   -709,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {   -370,  -1219,  -2496,    0,    0,    0, 0x1F, 0x25, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -223,  -1219,  -2495,    0,  180,    0, 0x1F, 0x25, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -374,  -1736,   2661,    0,    0,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -225,  -1736,   2664,    0,  179,    0, 0x1F, 0x25, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -377,  -1736,    816,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -225,  -1736,    818,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -584,  -7380,  -1035,    0,    0,    0, 0x1F, 0x00, { 0, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,   9,   6, 0x02, 0 },
    {   1,   9,   6, 0x03, 0 },
    {   2,  18,   2, 0x0D, 0 },
    {   3,  18,   2, 0x0C, 0 },
    {   4,   9,   5, 0x00, 0 },
    {   5,  17,   5, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x014CDC1C */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D3790)),
    /* 0x014CDC1C */ TERRAIN(/*terrainData*/ 09_c1_area5_collision),
    /* 0x014CDC1C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_4),
    /* 0x014CDC1C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area6_objects[] = {
    {  -2609,   3376,  -6426,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -209,  -1995,  15404,    0,  271,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002A5C }, /* Castle Floor Trap */
    {  -2255,   1409, -11538,    0,    0,    0, 0x1B, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2108,   1409, -11538,    0,  180,    0, 0x1B, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2699,    513,  17082,    0,    0,    0, 0x1F, 0x25, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2553,    513,  17082,    0,  180,    0, 0x1F, 0x25, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2264,   1409,  -3131,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2114,   1409,  -3130,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2109,    513,   2053,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2260,    513,   2052,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   3205,  -2202,  14638,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   3356,  -2202,  14638,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -4995,   1409,  -1677,    0,  212,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    687,   1409,  -1639,    0,  149,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2342,   1678,  -1612,    0,    0,    0, 0x1F, 0x00, { 80, 6, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 29, 7, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   2965,  -2202,  15480,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   2965,  -2202,  15329,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1861,   -386,  11515,    0,   91,    0, 0x1F, 0x26, { 0, 8, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1935,    513,  13952,    0,  270,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1933,    513,  14100,    0,   90,    0, 0x1F, 0x26, { 0, 9, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2383,    513,  10562,    0,  180,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2533,    513,  10561,    0,    0,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000B0C }, /* Door */
    {  -6231,    122,   8842,    0,    0,    0, 0x1F, 0x00, { 60, 12, 1, 28 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 31, 13, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 30, 14, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   1657,    990,   4664,    0,  268,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {   1208,    895,   9478,    0,  179,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x13002F6C }, /* Warp (Mario Start 3) */
    {  -5778,  -2957,   5018,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -5626,  -2957,   5018,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -5602,  -2957,   2380,    0,  180,    0, 0x1F, 0x26, { 0, 18, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -5754,  -2957,   2380,    0,    0,    0, 0x1F, 0x26, { 0, 17, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -5255,   1409,    901,    0,  212,    0, 0x1F, 0x00, { 10, 19, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -5654,  -3582,   8189,    0,  195,    0, 0x1F, 0x00, { 10, 20, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -3141,    513,  12901,    0,  270,    0, 0x1F, 0x26, { 0, 22, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3141,    513,  13053,    0,   90,    0, 0x1F, 0x26, { 0, 21, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3820,   1409,   -320,    0,  212,    0, 0x1F, 0xDD, { 73, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {   -677,   1409,    668,    0,  133,    0, 0x1F, 0xDD, { 102, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 28, 23, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -7945,   1200,   8827,    0,   88,    0, 0x1F, 0x00, { 0, 25, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 32, 24, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -6347,   1409,  -4617,    0,   96,    0, 0x1F, 0xDD, { 94, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {    724,   1639,    822,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1979,    645,   4367,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1420,    773,  10321,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -8352,    848,   9213,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -2241,  -1840,  15704,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -2255,   1409, -11538,    0,    0,    0, 0x1D, 0x26, { 0, 26, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2108,   1409, -11538,    0,  180,    0, 0x1D, 0x26, { 0, 27, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -4143,   1678,  -1289,    0,  283,    0, 0x1F, 0x00, { 80, 33, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -4143,   1678,  -1289,    0,  283,    0, 0x1F, 0x00, { 80, 34, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    {   0,   9,   6, 0x00, 0 },
    {   1,   9,   6, 0x00, 0 },
    {   2,   9,   5, 0x00, 0 },
    {   3,   9,   5, 0x01, 0 },
    {   4,  13,   1, 0x11, 0 },
    {   5,  13,   1, 0x10, 0 },
    {   6,  12,   7, 0x0A, 0 },
    {   7,  23,   4, 0x0A, 0 },
    {   8,  14,   2, 0x0F, 0 },
    {   9,  14,   3, 0x1B, 0 },
    {  11,  14,   3, 0x1C, 0 },
    {  12,  13,   1, 0x23, 0 },
    {  13,  14,   7, 0x07, 0 },
    {  14,   6,   2, 0x32, 0 },
    {  15,   9,   6, 0x00, 0 },
    {  16,   9,   6, 0x00, 0 },
    {  17,  24,   3, 0x0F, 0 },
    {  18,  24,   3, 0x10, 0 },
    {  19,   9,   6, 0x14, 0 },
    {  20,   9,   6, 0x13, 0 },
    {  21,  14,   6, 0x19, 0 },
    {  22,  14,   6, 0x18, 0 },
    {  23,  19,   7, 0x0A, 0 },
    {  24,  12,   6, 0x0A, 0 },
    {  25,   5,   2, 0x33, 0 },
    {  26,   5,   2, 0x11, 0 },
    {  27,   5,   2, 0x10, 0 },
    {  28,  13,   8, 0x0A, 0 },
    {  29,  28,  13, 0x00, 0 },
    {  30,  28,  13, 0x00, 0 },
    {  31,  28,  13, 0x00, 0 },
    {  32,  28,  13, 0x00, 0 },
    {  33,  28,  11, 0x00, 0 },
    {  34,  28,  11, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x014CDDFC */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D2A90)),
    /* 0x014CDDFC */ TERRAIN(/*terrainData*/ 09_c1_area6_collision),
    /* 0x014CDDFC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_58),
    /* 0x014CDDFC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area7_objects[] = {
    {  -2223,    600,  11846,    0,  100,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    500,    -94,   7234,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2221,    -94,  11224,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2240,    -94,   4782,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -9011,    -94,  -1320,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   7948,   -200,   6799,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -15443,   -200,  -4364,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1328,    378,   3238,    0,   44,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   -503,   1788,  -5275,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -3718,   1788,  -1565,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2611,   2869, -10100,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2700,    230,  11327,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   3406,    321,  10334,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2387,    230,   3265,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1193,   5761,  -3809,    0,    0,    0, 0x1F, 0x89, { 0, 8, 0, 1 }, 0x13002250 }, /* [!] Box */
    {  -2901,   3342, -13525,    0,   45,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   2615,    -94,   6823,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    422,    -94,   9208,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   4793,    -94,   9161,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   4872,    -94,   3108,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   7305,    981,   3039,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -3102,    -94,  10027,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    628,    -94,   6831,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1338,    -94,  11038,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1470,    -94,   8140,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3813,    -94,   9295,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5962,    -94,   6767,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2667,    -94,   6566,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3177,    -94,   3824,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -430,    -94,  10129,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3446,    -94,  13111,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    { -10977,    -94,   1350,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -7791,    -94,  -1722,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4385,   1788,  -1148,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3722,   1788,  -3345,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2159,   1788,   -948,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2650,   1788,  -4380,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3763,   2869,  -7565,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -6885,   2869,  -9195,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1462,   2869, -10893,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2512,   3425,    426,    0,    0,    0, 0x1F, 0x18, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3968,   3464, -17222,    0,    0,    0, 0x1F, 0x7A, { 1, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {  -3968,   3150, -17222,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4190,   2869,  -8734,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   1224,   1788,  -4633,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {  -9712,    -94,   4819,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -9050,    -94,   4709,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -8425,    -94,   4610,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -7763,    -94,   4500,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -7090,    -94,   4428,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -5062,   1522,   6383,    0,    0,    0, 0x1F, 0x8C, { 0, 0, 0, 0 }, 0x13002568 }, /* Blue Coins Switch */
    {  -5414,   1522,   7035,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -2213,    -52,  11840,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5007,     41,   4794,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   7356,    981,   2236,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1408,   1788,  -3446,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2711,   2869, -11125,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2357,    -94,  10951,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2502,    -94,  10194,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   7004,    -94,  10059,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   4998,   1694,  13438,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2428,   3425,    905,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -5210,   2869,  -4717,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -5362,    -94,   -277,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -9380,   3425,   -672,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    { -10206,   3755,   -859,    0,    0,    0, 0x1F, 0x00, { 156, 0, 1, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  -6151,   3330, -14060,    0,    0,    0, 0x1F, 0x00, { 7, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5271,    -94,   7639,    0,  211,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {  -1097,    -94,   8970,    0,  341,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {  -1262,   1788,  -4269,    0,  341,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 8 }, 0x1F00706C }, /* ai object */
    {  -2841,   6150,  -2724,    0,  182,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2736,   6150,  -1152,    0,  182,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2587,   6150,    606,    0,  182,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2479,   6150,   2482,    0,  182,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2360,   6150,   4238,    0,  182,    0, 0x1F, 0xE9, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {      4, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 0, 240, 112 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x014CDC44 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D3670)),
    /* 0x014CDC44 */ TERRAIN(/*terrainData*/ 09_c1_area7_collision),
    /* 0x014CDC44 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_95),
    /* 0x014CDC44 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area8_objects[] = {
    {   8826,   -876,  -6897,    0,  270,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F68 }, /* Warp 12136 */
    {  -6163,   -905,  -2157,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5861,   -905,   8447,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -279,   -964,   1685,    0,    0,    0, 0x1B, 0x16, { 0, 2, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   2455,   -724,   2785,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   4926,   -724,   5153,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   1578,   -724,   5716,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -1614,   -724,   -116,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   -533,   -724,   4962,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   -484,   -724,  -3956,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   3100,   -724,  -4531,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {   -569,   -450,    200,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {    633,   -450,   2603,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1212,   -450,   6250,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   2426,   -450,   2555,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   1189,   -450,   3906,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -1749,   -450,   1348,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -2531,   -450,   3832,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -4145,   -450,   4959,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -7474,   -450,   7236,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {   5172,   -450,   4682,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -4302,   -274,  -6926,    0,    0,    0, 0x1F, 0x90, { 0, 0, 0, 0 }, 0x13000C84 }, /* Flame (static) */
    {  -7521,   -874,   7235,    0,  270,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1372,   -874, -10238,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -4360,   -649,  -6933,    0,   90,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 0 }, 0x1F00706C }, /* ai object */
    {  10147,   -876,  -6935,    0,  270,    0, 0x1F, 0x00, { 80, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -279,   -964,   1685,    0,    0,    0, 0x1D, 0x16, { 0, 6, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {      4, -32748,      5,    0,    0,    0, 0x1F, 0x00, { 14, 0, 193, 96 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area8_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    {   0,   9,   8, 0x00, 0 },
    {   1,   6,  10, 0x03, 0 },
    {   2,   6,   1, 0x08, 0 },
    {   3,  29,   7, 0x03, 0 },
    {   4,   6,  14, 0x06, 0 },
    {   5,   9,  10, 0x2D, 0 },
    {   6,   6,   0, 0x08, 0 },
    {   7,  24,  15, 0x00, 0 },
    {   8,  24,  15, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x014CDD5C */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D2EE0)),
    /* 0x014CDD5C */ TERRAIN(/*terrainData*/ 09_c1_area8_collision),
    /* 0x014CDD5C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_85),
    /* 0x014CDD5C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area9_objects[] = {
    {   -936,  10200,  10159,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x40, { 0, 0, 0, 0 }, 0x130070EC }, /* None */
    {   -934,   7530,   6180,    0,  180,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x130071D8 }, /* None */
    {   -963,    -60,   2474,    0,  180,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {    319,   7530,   4432,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1683,   7530,   3395,    0,  180,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    266,   8790,   7930,    0,  180,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -3305,    -60,  -2096,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -2730,    -60,   -346,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -125,    -60,   1360,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    -97,    -60,  -2097,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1021,    990,   -192,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   2286,   1110,   -276,    0,    0,    0, 0x1F, 0x7A, { 39, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   -503,   7920,   3692,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -1749,   7530,   3028,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1066,    180,   -299,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 2 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    {   0,   9,   9, 0x00, 0 },
    {  11,   9,   9, 0x00, 0 },
    {   2,   9,   9, 0x00, 0 },
    { 243,   9,   9, 0x0B, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_09_c1_area9_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x014CDC6C */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D3570)),
    /* 0x014CDC6C */ TERRAIN(/*terrainData*/ 09_c1_area9_collision),
    /* 0x014CDC6C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_48),
    /* 0x014CDC6C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area10_objects[] = {
    {   9765,      0,  -2644,    0,  270,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {  11161,    210,   -921,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2100,    225,  -3370,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4691,      0,  -2590,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   -644,      0,   2027,    0,  180,    0, 0x1F, 0x00, { 0, 45, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   -585,      0,   4582,    0,    0,    0, 0x1F, 0x00, { 50, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x1F00706C }, /* ai object */
    {  11902,      0,  -2561,    0,    0,    0, 0x1F, 0x00, { 50, 243, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   7617,      0,  -2599,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   -577,      0,  -1975,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area10_warps[] = {
    {  10,   9,  10, 0x00, 0 },
    { 243,  30,   3, 0x01, 0 },
    {  45,   9,   1, 0x00, 0 },
    {   0,   9,  10, 0x00, 0 },
    {   1,   9,   8, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x014CDCBC */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D3340)),
    /* 0x014CDCBC */ TERRAIN(/*terrainData*/ 09_c1_area10_collision),
    /* 0x014CDCBC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x014CDCBC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area11_objects[] = {
    {    248,     64,   8100,    0,    4,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {    253,    662,   3385,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {    174,    662,   5264,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    326,    662,   5266,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    271,    161,  -2158,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {    275,    161,  -5382,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {    269,    161,  -8527,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {    443,    161, -12425,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {    268,      0, -14501,    0,   42,    0, 0x1F, 0xDD, { 156, 0, 0, 0 }, 0x13002EF8 }, /* Toad */
    {    255,     64,   8483,    0,  182,    0, 0x1F, 0x7C, { 0, 88, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {    254,    662,   4288,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2737,      0,  -5451,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x13005024 }, /* Mad Piano */
    {  -1881,      0, -14837,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1934,      0, -15133,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2186,      0, -14688,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2263,      0,  -8600,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -2263,      0,  -8600,    0,    0,    0, 0x1F, 0x47, { 0, 4, 0, 0 }, 0x130073E0 }, /* None */
    {  -2116,    212, -15022,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  -1874,    212, -14665,    0,    0,    0, 0x1F, 0xBB, { 0, 0, 0, 0 }, 0x130033BC }, /* Butterfly */
    {  -1651,      0, -14721,    0,    0,    0, 0x1F, 0x00, { 20, 6, 3, 0 }, 0x1F001660 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area11_warps[] = {
    {  10,   9,  11, 0x00, 0 },
    {   0,  24,  15, 0x00, 0 },
    {   1,  24,  15, 0x00, 0 },
    {   2,  24,  15, 0x00, 0 },
    {   3,  24,  15, 0x00, 0 },
    {   4,  24,   3, 0x17, 0 },
    { 242,   9,   0, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x014CDD0C */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D3110)),
    /* 0x014CDD0C */ TERRAIN(/*terrainData*/ 09_c1_area11_collision),
    /* 0x014CDD0C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_4),
    /* 0x014CDD0C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area12_objects[] = {
    {   2985,      0,  -7669,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -635,    412, -11627,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    580,      0,  -6195,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1492,      0,  -3231,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   7756,      0,  -1739,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4174,      0,  -3264,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5416,      0,   1097,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   8253,      0,   1797,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4676,      0,  -9081,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   6377,      0,  -5998,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3961,      0,  -6762,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1405,   1132,  -3129,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {    770,    412,  -9918,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   5394,      0,  -2210,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   7262,   2263,   -303,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2310,   1491,  -1121,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3038,      0,  -2218,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1605,   1132,  -3016,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4460,      0, -10119,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   9549,      0, -13648,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4849,      0,  -4122,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   7238,   -226, -11471,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    594,    278,  -2209,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    594,    256,  -2209,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1125,    604, -11001,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1125,    586, -11001,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   8140,    286,   -917,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   8140,    270,   -917,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   5255,    286,   2581,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   5255,    271,   2581,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2520,    286, -10812,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2520,    269, -10812,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {     50,   1314,  -1394,    0,    0,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {   2669,      0,  -6836,    0,    0,    0, 0x1F, 0x17, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -388,    353,  -9210,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   1464,      0,  -6420,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   2687,      0,  -4399,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   4515,      0,  -7847,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   6099,      0,  -3121,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   7558,      0,   1311,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   2966,      0,   -277,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -2719,      0,  -1901,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -578,   1132,  -1896,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {  -2415,   1491,  -1200,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   -118,   6060,     44,    0,    0,    0, 0x1F, 0x7A, { 5, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   1796,      0,  -4337,    0,    0,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 8 }, 0x1F00706C }, /* ai object */
    {   6540,      0,  -4777,    0,    0,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {      8, -32748,     20,    0,    0,    0, 0x1F, 0x00, { 14, 0, 119, 176 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area12_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x014CDD84 */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D2DD0)),
    /* 0x014CDD84 */ TERRAIN(/*terrainData*/ 09_c1_area12_collision),
    /* 0x014CDD84 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_96),
    /* 0x014CDD84 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area13_objects[] = {
    {  11895,    561,  -6493,    0,  310,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   6835,    712,  -2209,    0,  124,    0, 0x1F, 0x64, { 0, 151, 0, 0 }, 0x1300853C }, /* None */
    {   -911,    681,   6713,    0,  137,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {   2555,    681,   6542,    0,  217,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {   1450,   1581,  -3216,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {  11054,    711,    704,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {  -4630,    111,  -5906,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027D0 }, /* Boo Buddy group (x3) */
    {  -5282,    561,   -899,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   6835,    712,  -2209,    0,  320,    0, 0x1F, 0x00, { 20, 152, 2, 2 }, 0x13007DD0 }, /* None */
    {   7224,    772,  -1780,    0,  140,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x1F00147C }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 0, 0, 2 }, 0x1F00706C }, /* ai object */
    {   5347,   1136,  -6526,    0,  312,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   5347,    977,   2275,    0,  312,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -354,   1136,  -2196,    0,  312,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -3255,   1136,   2412,    0,  312,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -3071,   1136,  -4913,    0,  312,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   9224,    561,  -4040,    0,  312,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  10594,    561,  -5256,    0,  312,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5022,    637,   -691,    0,  312,    0, 0x1F, 0x00, { 113, 113, 0, 0 }, 0x1300720C }, /* None */
    {   5392,    637,   -297,    0,  312,    0, 0x1F, 0x00, { 6, 252, 1, 0 }, 0x004052F4 }, /* None */
    {  -5282,    561,   -899,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5282,    561,   -899,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {  -1841,    561,   -949,    0,  284,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area13_warps[] = {
    {  10,   9,  13, 0x00, 0 },
    {   0,  24,  15, 0x00, 0 },
    {   1,  27,  10, 0x0A, 0 },
    { 240,   6,  11, 0x16, 0 },
    { 241,   6,  11, 0x17, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x014CDDAC */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D2CC0)),
    /* 0x014CDDAC */ TERRAIN(/*terrainData*/ 09_c1_area13_collision),
    /* 0x014CDDAC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_113),
    /* 0x014CDDAC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_09_c1_area14_objects[] = {
    {  -2007,   1170,  -3102,    0,   32,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -2842,      0,  -4422,    0,   29,    0, 0x1F, 0x25, { 121, 16, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2712,      0,  -4492,    0,  208,    0, 0x1F, 0x25, { 0, 7, 0, 0 }, 0x13000B0C }, /* Door */
    {   2124,    510,   4056,    0,  209,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -9392,    120,  -7021,    0,    0,    0, 0x1F, 0x54, { 0, 18, 0, 0 }, 0x13002710 }, /* Boo Buddy With Cage */
    {  -3394,      0,  -3297,    0,  266,    0, 0x1F, 0x26, { 0, 20, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -682,      0,  -3291,    0,  270,    0, 0x1F, 0x26, { 0, 19, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -7784,  -5467, -13112,    0,   31,    0, 0x1F, 0x00, { 50, 22, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -7815,   -267, -13212,    0,   31,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130027E4 }, /* Boo Buddy */
    {  -6442,    -19, -10659,    0,   29,    0, 0x1F, 0x25, { 121, 16, 0, 0 }, 0x13000B0C }, /* Door */
    {  -6307,    -19, -10730,    0,  208,    0, 0x1F, 0x25, { 0, 7, 0, 0 }, 0x13000B0C }, /* Door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -5587,      0,  -5353,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -7006,      0,  -6163,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -8579,      0,  -6043,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -8730,      0,  -7485,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -6400,      0,  -7134,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -6950,      0,  -8702,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {  -9102,      0,  -8783,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004FD4 }, /* Haunted Chair */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -6144,      0, -10244,    0,  209,    0, 0x1F, 0x00, { 0, 13, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
    {  -2007,   1170,  -3102,    0,   32,    0, 0x1F, 0x00, { 0, 23, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {  -2007,   1170,  -3102,    0,   32,    0, 0x1F, 0x00, { 0, 24, 0, 0 }, 0x13002F70 }, /* Warp (Level Exit Recovering Life) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_09_c1_area14_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    {  21,  19,   1, 0x15, 0 },
    {   0,   5,   2, 0x00, 0 },
    {   1,   5,   2, 0x01, 0 },
    {   2,   6,   1, 0x00, 0 },
    {   3,  26,   1, 0x00, 0 },
    {   4,   6,   3, 0x00, 0 },
    {   5,  36,   1, 0x0A, 0 },
    {   6,   4,   3, 0x0A, 0 },
    {   7,   5,   1, 0x00, 0 },
    {   8,  36,   2, 0x0A, 0 },
    {   9,  23,   3, 0x0A, 0 },
    {  11,  23,   4, 0x0A, 0 },
    {  12,  23,   5, 0x0A, 0 },
    {  13,  25,   4, 0x0A, 0 },
    {  14,  19,   1, 0x0A, 0 },
    {  15,  14,   1, 0x0A, 0 },
    {  16,   6,   1, 0x05, 0 },
    {  17,  19,   1, 0x0A, 0 },
    {  18,  14,   3, 0x0A, 0 },
    {  19,  26,   1, 0x01, 0 },
    {  20,  16,   2, 0x1B, 0 },
    {  22,  33,   1, 0x0A, 0 },
    {  23,  29,  12, 0x00, 0 },
    {  24,  29,  12, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x014CDE24 */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x4D2980)),
    /* 0x014CDE24 */ TERRAIN(/*terrainData*/ 09_c1_area14_collision),
    /* 0x014CDE24 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_99),
    /* 0x014CDE24 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

