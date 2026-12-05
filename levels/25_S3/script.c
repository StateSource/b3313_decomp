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

#include "levels/25_S3/header.h"


/*
 * B3313 level script for END CAKE PICTURE (course id 25).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_25_s3_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D00038C },
    {  101, 0x22,  0, 0xFF, 0x0D000450 },
    {  102, 0x22,  0, 0xFF, 0x0D000468 },
    {  103, 0x22,  0, 0xFF, 0x0D000324 },
    {  104, 0x22,  0, 0xFF, 0x0D000414 },
    {  179, 0x22,  0, 0xFF, 0x0D0002F4 },
    {  193, 0x22,  0, 0xFF, 0x0D000284 },
    {  105, 0x22,  0, 0xFF, 0x0D000000 },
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
    {    3, 0x22,  0, 0xFF, 0x09005FB0 },
    {   60, 0x22,  0, 0xFF, 0x09007350 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area1_objects[] = {
    {   4029,   1380,   3440,    0,  183,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3729,   3297,  -9149,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    {   -765,    -30,  -7218,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   7919,    780,   -813,    0,    0,    0, 0x1F, 0x59, { 0, 0, 0, 0 }, 0x130055DC }, /* Bubba */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   4786,      0,   2578,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   7698,      0,   1302,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   9866,      0,   -536,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  11693,   1661,   -893,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  11616,   1661,   3190,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  11455,   1661,  -6289,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   4223,   1661, -11780,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  -1780,      0,  -7855,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   5133,   1380,  -3156,    0,    0,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {   8370,   1380,  -6164,    0,    0,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {  10553,   1380,   1334,    0,    0,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {   5171,   1380,   2813,    0,    0,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {   5160,   1380,    938,    0,    0,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {   -507,   1380,   3654,    0,    0,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {     14,   3041, -11247,    0,    0,    0, 0x1F, 0x89, { 0, 14, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -5586,   1844,  -1927,    0,    0,    0, 0x1F, 0x7A, { 6, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {  -4005,   1890, -10878,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -1961,   1890, -10870,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {    102,   1890, -10838,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   6661,   1890, -10581,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   8659,   1890, -10560,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3935,   2111, -11078,    0,    0,    0, 0x1F, 0x00, { 7, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    { -25997,      0, -25997,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  19808,      0,  15493,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -4434,   1450,  -1791,    0,    0,    0, 0x1F, 0xC0, { 0, 91, 0, 0 }, 0x1300576C }, /* None */
    {  -2896,   1450,  -3431,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 8 }, 0x1F00706C }, /* ai object */
    {   5137,    -30,  -1240,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area1_warps[] = {
    {  10,  12,   1, 0x0A, 0 },
    { 243,  28,   1, 0x0A, 0 },
    {  12,   9,   1, 0x0B, 0 },
    {  13,   9,   1, 0x0E, 0 },
    {  14,   9,   1, 0x0D, 0 },
    {   0,   9,   1, 0x0A, 0 },
    {   1,  20,   6, 0x02, 0 },
    {   2,  20,   6, 0x01, 0 },
    {   3,   9,   1, 0x0A, 0 },
    {   4,   9,   1, 0x0A, 0 },
    {   5,   9,   1, 0x0A, 0 },
    {   6,   9,   1, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x03860D2C */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x8669E0)),
    /* 0x03860D2C */ TERRAIN(/*terrainData*/ 25_s3_area1_collision),
    /* 0x03860D2C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x03860D2C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area2_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -919,  -1071,  14035,    0,    0,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -768,  -1071,  14038,    0,  180,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -866,  -2178, -11810,    0,    0,    0, 0x1F, 0x26, { 0, 20, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   -715,  -2178, -11817,    0,  180,    0, 0x1F, 0x26, { 0, 21, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1844,  -2178, -11105,    0,  271,    0, 0x1F, 0x00, { 10, 5, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area2_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    {   0,  25,   2, 0x00, 0 },
    {   1,  25,   2, 0x00, 0 },
    {   2,  25,   2, 0x00, 0 },
    {   3,  27,   8, 0x15, 0 },
    {   4,  27,   8, 0x14, 0 },
    {  20,  16,   7, 0x04, 0 },
    {  21,  16,   7, 0x03, 0 },
    {   5,   9,  11, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x03860F0C */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x865CF0)),
    /* 0x03860F0C */ TERRAIN(/*terrainData*/ 25_s3_area2_collision),
    /* 0x03860F0C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_62),
    /* 0x03860F0C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area3_objects[] = {
    {      0,     67,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    { -12120,    173, -30311,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  11125,    173,   7525,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1040,   2361, -23417,    0,    0,    0, 0x1F, 0xC3, { 0, 51, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -2608,   2398, -22713,    0,  147,    0, 0x1F, 0x7C, { 0, 66, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {     90,   1380,   3510,    0,    0,    0, 0x1F, 0x7A, { 234, 0, 0, 4 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003CA4 }, /* PlaySound loop (sand) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x03860D7C */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x8667C0)),
    /* 0x03860D7C */ TERRAIN(/*terrainData*/ 25_s3_area3_collision),
    /* 0x03860D7C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_29),
    /* 0x03860D7C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area4_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -138,      0,   3390,    0,    0,    0, 0x1F, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     12,      0,   3391,    0,  180,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    660,      0,   -832,    0,    0,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -729,      0,   -879,    0,    0,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -118,   2078,  -5865,    0,    0,    0, 0x1F, 0x26, { 0, 9, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     33,   2078,  -5864,    0,  180,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 58, 1, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -3475,    720,   1302,    0,  179,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001B54 }, /* Fish groups in castle tanks */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -3492,    620,    682,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -3655,    620,   1175,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -3654,    720,    991,    0,   86,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13005750 }, /* bbh warp */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 59, 7, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 56, 2, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 57, 13, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   4254,    220,    993,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   3750,    152,   4241,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    386,   -207,  -3138,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -956,    130,  -2664,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   3121,      0,   -409,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   3121,      0,   -409,    0,    0,    0, 0x1F, 0x00, { 0, 14, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    {   0,  25,   4, 0x00, 0 },
    {   1,  36,   1, 0x0A, 0 },
    {   2,  36,   3, 0x0A, 0 },
    {   3,  20,   5, 0x0A, 0 },
    {   4,  27,   7, 0x16, 0 },
    {   5,  27,   7, 0x17, 0 },
    {   6,  16,   7, 0x18, 0 },
    {   7,  25,   6, 0x0A, 0 },
    {   8,  25,   4, 0x00, 0 },
    {   9,   9,   4, 0x0B, 0 },
    {  11,   9,   4, 0x09, 0 },
    {  12,  25,   4, 0x00, 0 },
    {  13,  12,   3, 0x0A, 0 },
    { 242,   5,  13, 0x01, 0 },
    {  14,   5,  12, 0x04, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x03860DA4 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x8666A0)),
    /* 0x03860DA4 */ TERRAIN(/*terrainData*/ 25_s3_area4_collision),
    /* 0x03860DA4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_11),
    /* 0x03860DA4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area5_objects[] = {
    {  -4094,    436,  -4457,    0,  182,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   1935,   2280,  -7661,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {   9228,    720, -14038,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {   5531,   -447, -18416,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  11317,   -447, -12183,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  10582,   -276, -17865,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  12636,   -276, -14371,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  10624,   -276, -12389,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   9260,   -276, -11777,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    579,   -233,  -5170,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   3157,   -233,  -7811,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   5097,   -233,  -5132,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   5005,   -233,  -2928,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   9524,   -233,  -2919,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  12084,   -233, -10322,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1122,   -233, -10091,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1871,   -233, -17179,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   7331,    501, -14967,    0,  270,    0, 0x1F, 0x00, { 223, 0, 0, 0 }, 0x13003EE4 }, /* Star (Bowser Red Coins) */
    {   2932,   -300, -15823,    0,    0,    0, 0x1F, 0x16, { 0, 3, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 2, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   3,  31,   5, 0x03, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  31,   4, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x03860DCC */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x866580)),
    /* 0x03860DCC */ TERRAIN(/*terrainData*/ 25_s3_area5_collision),
    /* 0x03860DCC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03860DCC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area6_objects[] = {
    {   -314,   3930, -16978,    0,  181,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -1972,    512,   -572,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {    956,   1230,  -6113,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x13004918 }, /* Lakitu (throws Spinies) */
    {     29,      0,   1522,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {     24,      0,  -1507,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   1699,      0,  -4796,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   1674,      0,  -6955,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  -3353,    413,  -8455,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  -3411,    413,  -5666,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1525,      0,  -8355,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1983,   1132,  -1832,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2402,   1132,   2146,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1046,      0,   2555,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2167,      0,  -4028,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -6047,      0, -28513,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   5800,      0, -28474,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4227,    413,  -6935,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3702,   1132,  -1411,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3751,   1132,   3714,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   3041,   1132,   3689,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -219,   2751, -24130,    0,    0,    0, 0x1F, 0x00, { 236, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  -1040,   2361, -23417,    0,    0,    0, 0x1F, 0xC3, { 0, 48, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -3129,    480,  -7049,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2397,    507, -16969,    0,   40,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   4080,   1982,  -9619,    0,   40,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {     27,    541,   -188,    0,   40,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1997,   1658,    -45,    0,   40,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3311,    952,  -7061,    0,   40,    0, 0x1F, 0x95, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2397,    507, -16969,    0,   40,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   4080,   1952,  -9619,    0,   40,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {     27,    541,   -188,    0,   40,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1997,   1658,    -45,    0,   40,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -3311,    952,  -7061,    0,   40,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {     85,    289,   2074,    0,    0,    0, 0x1F, 0x00, { 237, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {     85,    289,   2074,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {    426,      0, -18519,    0,    0,    0, 0x1F, 0xBC, { 0, 74, 0, 0 }, 0x13008720 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    {   0,  36,   6, 0x00, 0 },
    {   1,  20,   1, 0x02, 0 },
    {   2,  20,   1, 0x01, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_25_s3_area6_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x03860D54 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x8668D0)),
    /* 0x03860D54 */ TERRAIN(/*terrainData*/ 25_s3_area6_collision),
    /* 0x03860D54 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_29),
    /* 0x03860D54 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area8_objects[] = {
    {   -622,    -38,   1282,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -1724,    -52,    458,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    462,      0,   -436,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {    730,    420,  -2246,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    281,    420,  -2246,    0,    0,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   -139,    420,  -2246,    0,    0,    0, 0x1F, 0x89, { 0, 8, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2111,    -94,  -1886,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   1860,     40,   1146,    0,    0,    0, 0x1F, 0x7C, { 0, 44, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area8_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    { 240,  26,   9, 0x10, 0 },
    { 241,  26,   9, 0x11, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x03860DF4 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x866470)),
    /* 0x03860DF4 */ TERRAIN(/*terrainData*/ 25_s3_area8_collision),
    /* 0x03860DF4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03860DF4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SLIDE),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area9_objects[] = {
    {      0,   1980,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   4443,      0,  -3144,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -5237,      0,   1300,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -3543,      0,  -3573,    0,    0,    0, 0x1F, 0x89, { 0, 10, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -3044,    276,   2096,    0,    0,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {   2099,    276,  -2538,    0,    0,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {  -1211,    276,   -785,    0,    0,    0, 0x1F, 0xD8, { 0, 0, 0, 0 }, 0x1F003000 }, /* None */
    {   3028,      0,    344,    0,    0,    0, 0x1F, 0x7C, { 0, 60, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    { 240,  26,   9, 0x10, 0 },
    { 241,  26,   9, 0x11, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x03860E1C */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x866360)),
    /* 0x03860E1C */ TERRAIN(/*terrainData*/ 25_s3_area9_collision),
    /* 0x03860E1C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03860E1C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area10_objects[] = {
    {    812,    522,  -1366,    0,   88,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -1268,   4982, -13634,    0,    0,    0, 0x1F, 0x7A, { 238, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {      0,  -4650,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {    118,    557,  -1367,    0,   90,    0, 0x1F, 0x7C, { 0, 90, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area10_warps[] = {
    {  10,   9,  10, 0x00, 0 },
    { 240,  26,   9, 0x10, 0 },
    { 241,  26,   9, 0x11, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x03860E44 */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x866250)),
    /* 0x03860E44 */ TERRAIN(/*terrainData*/ 25_s3_area10_collision),
    /* 0x03860E44 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_96),
    /* 0x03860E44 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area11_objects[] = {
    {   4360,   3092,   -300,    0,  220,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   4802,   2934,    448,    0,  212,    0, 0x1F, 0x7C, { 0, 92, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 10 }, 0x1F00706C }, /* ai object */
    {  14794,   2377,  -9703,    0,    0,    0, 0x1F, 0x7A, { 239, 0, 0, 0 }, 0x13003E3C }, /* Star */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area11_warps[] = {
    {  10,   9,  11, 0x00, 0 },
    { 240,  26,   9, 0x10, 0 },
    { 241,  26,   9, 0x11, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x03860E6C */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x866140)),
    /* 0x03860E6C */ TERRAIN(/*terrainData*/ 25_s3_area11_collision),
    /* 0x03860E6C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03860E6C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area12_objects[] = {
    {   4558,   1037,  -2429,    0,  218,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,  -2580,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -556,   7110,  -9408,    0,   58,    0, 0x1F, 0x7A, { 240, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x1F00706C }, /* ai object */
    {   3006,   1386,  -3840,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {   4875,   1037,  -2784,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {   1648,   3156,  -1887,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {    546,   4252,  -3639,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
    {  -2900,   5101,  -5228,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x130049C8 }, /* Spiny */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area12_warps[] = {
    {  10,   9,  12, 0x00, 0 },
    { 240,  26,   9, 0x10, 0 },
    { 241,  26,   9, 0x11, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x03860E94 */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x866030)),
    /* 0x03860E94 */ TERRAIN(/*terrainData*/ 25_s3_area12_collision),
    /* 0x03860E94 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_9),
    /* 0x03860E94 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area13_objects[] = {
    {      0,      0,      0,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {      0,  -5000,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    {   -872,   2035, -13084,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {    948,     50, -13821,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  -1000,      0,  -8726,    0,  180,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   1000,      0,  -8726,    0,  180,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  -1002,   1290, -11477,    0,  180,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   1002,   1290, -11477,    0,  180,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  -1322,   4550,     70,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {      0,   3239,  -4537,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {    775,   4249,    415,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  -1668,   5512,     71,    0,    0,    0, 0x1F, 0x00, { 0, 122, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {      0,   6570,     71,    0,    0,    0, 0x1F, 0x3C, { 50, 1, 0, 0 }, 0x130070BC }, /* None */
    {   2088,   6895,     72,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {   2089,   6999,   -806,    0,    0,    0, 0x1F, 0x00, { 0, 108, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   1884,   7163,  -1315,    0,    0,    0, 0x1F, 0x00, { 0, 108, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   1647,   7327,  -1991,    0,    0,    0, 0x1F, 0x00, { 0, 108, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   1795,   7990,  -2334,    0,    0,    0, 0x1F, 0x00, { 0, 108, 0, 0 }, 0x13000144 }, /* Pole (scalable by parameter 2) */
    {   2169,   9118,  -1958,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    {  -2351,   5383,  -4302,    0,    0,    0, 0x1F, 0x89, { 0, 11, 0, 0 }, 0x13002250 }, /* [!] Box */
    {      0,   9920,  -7146,    0,    0,    0, 0x1F, 0x89, { 0, 12, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   2000,   2505,  -4254,    0,    0,    0, 0x1F, 0x00, { 235, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {      0,   2205,  -5832,    0,    0,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,   2090, -11665,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -716,   3349,  -3513,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    145,   2205,   -347,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    255,   2205,  -1394,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1410,   2867,  -3753,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -621,   3858,     88,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    766,   3528,    774,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2098,   2469, -14869,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {      0,   9120,  -6201,    0,    0,    0, 0x1F, 0x3C, { 70, 1, 0, 0 }, 0x130070BC }, /* None */
    {   -366,    645, -10013,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {    467,    645, -10148,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {    775,   3528,    -95,    0,  180,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13007080 }, /* None */
    {   -629,   5389,   -293,    0,    0,    0, 0x1F, 0xC2, { 0, 1, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -2391,   5300,  -4658,    0,    0,    0, 0x1F, 0xC2, { 0, 2, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   2156,   2205, -11349,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2179,   2205, -13562,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {      0,   4500,      0,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -1074,   3900,  -4351,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   2552,   2565, -13338,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -1103,   2205,  -2232,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   1999,   2205,  -7112,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   -838,   2205,  -6719,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {      0,   3179,  -4059,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   1738,   2205,   -699,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   -674,   7132,    304,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   2122,   8422,  -3027,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003354 }, /* Homing Amp */
    {      0,   9920,  -7146,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,  -7146,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,   2205,  -7146,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -246,   2205,    166,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {    652,   2205,  -7327,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {      0,   3179,  -4537,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -613,   4189,   -262,    0,    0,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    772,   3197,   -622,    0,    0,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    412,   2867,   -630,    0,    0,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1671,   3197,  -4287,    0,    0,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2023,   3528,  -4657,    0,    0,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -456,   2205,  -6279,    0,  180,    0, 0x1F, 0xBC, { 0, 1, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   -317,   3179,  -4493,    0,   90,    0, 0x1F, 0xC3, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 8 }, 0x1F00706C }, /* ai object */
    {    608,      0,   -988,    0,    0,    0, 0x1F, 0xBC, { 0, 74, 0, 0 }, 0x13008720 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area13_warps[] = {
    {  10,  12,   1, 0x0A, 0 },
    {   0,  25,  14, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x03860EBC */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x865F20)),
    /* 0x03860EBC */ TERRAIN(/*terrainData*/ 25_s3_area13_collision),
    /* 0x03860EBC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x03860EBC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_25_s3_area14_objects[] = {
    {      0,      0,   -300,    0,    0,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    -25,    670,   1466,    0,  180,    0, 0x1F, 0x20, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    -25,    670,   4582,    0,  180,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    -24,    670,   7702,    0,  180,    0, 0x1F, 0x9B, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    -24,    602,   6183,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {    -24,  -3890,  14827,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {    -24,  -3796,  13495,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -390,  -4410,  10322,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {    159,  -4410,  11543,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {    165,  -4410,  10712,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300213C }, /* Group of 20 fish */
    {    -24,    272,   6183,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300214C }, /* Group of 5 fish */
    {   1142,  -3782,  17653,    0,  180,    0, 0x1F, 0x03, { 0, 50, 0, 0 }, 0x13007080 }, /* None */
    {   1713,  -2284,  18772,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {    275,  -1774,  18392,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -1391,  -3782,  18109,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1784,  -2284,  18832,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2291,   -985,  17977,    0,    0,    0, 0x1F, 0x89, { 0, 13, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2291,  -1195,  17977,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    334,  -1480,  19034,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   1109,  -2284,  18234,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   2317,  -2284,  18608,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {    -24,  -3924,  14823,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    -24,  -3782,  12056,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    -24,  -3782,  13106,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    -24,  -4882,  10918,    0,   90,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    -24,  -4410,  12346,    0,    0,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -673,  -3572,  17150,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -1885,  -3662,  18994,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -1816,  -3662,  17017,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {     96,  -1262,  18671,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {    -48,  -3782,  17111,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -861,  -3782,  19024,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  -1330,  -3782,  16823,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  -1391,  -3782,  18109,    0,  180,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {  -2018,  -1195,  17566,    0,   90,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   -725,  -3782,  12000,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   2058,  -3782,  16699,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {   2199,  -2284,  18250,    0,    0,    0, 0x1F, 0xDF, { 0, 0, 0, 0 }, 0x13000528 }, /* Chuckya */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 10 }, 0x1F00706C }, /* ai object */
    {  -1283,  -3782,  17389,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {  -1283,  -3782,  17389,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {     14, -32748,      5,    0,    0,    0, 0x1F, 0x00, { 14, 1, 33, 208 }, 0x00401700 }, /* None */
    {      4, -32748,      5,    0,    0,    1, 0x1F, 0x00, { 14, 1, 36, 160 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_25_s3_area14_warps[] = {
    {   0,  25,  13, 0x00, 0 },
    {   1,  25,  14, 0x02, 0 },
    {   2,  25,  14, 0x01, 0 },
    { 240,  27,   8, 0x28, 0 },
    { 241,  27,   8, 0x29, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x03860EE4 */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x865E00)),
    /* 0x03860EE4 */ TERRAIN(/*terrainData*/ 25_s3_area14_collision),
    /* 0x03860EE4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x03860EE4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

