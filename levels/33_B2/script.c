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

#include "levels/33_B2/header.h"


/*
 * B3313 level script for BOWSER SECOND BATTLE (course id 33).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_33_b2_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D000AC4 },
    {  101, 0x22,  0, 0xFF, 0x0D000BBC },
    {  179, 0x22,  0, 0xFF, 0x0D000BBC },
    {  102, 0x22,  0, 0xFF, 0x0D000BFC },
    {  103, 0x22,  0, 0xFF, 0x0D000000 },
    {  104, 0x22,  0, 0xFF, 0x0D000090 },
    {  105, 0x22,  0, 0xFF, 0x0D000B40 },
    {   84, 0x22,  0, 0xFF, 0x0C000240 },
    {   86, 0x22,  0, 0xFF, 0x0C000000 },
    {   87, 0x22,  0, 0xFF, 0x0C000120 },
    {   59, 0x22,  0, 0xFF, 0x12000B68 },
    {   53, 0x22,  0, 0xFF, 0x12000B50 },
    {    9, 0x22,  0, 0xFF, 0x12000A78 },
    {   57, 0x22,  0, 0xFF, 0x12000DE8 },
    {   55, 0x22,  0, 0xFF, 0x12000DD0 },
    {   54, 0x22,  0, 0xFF, 0x12000B08 },
    {   80, 0x22,  0, 0xFF, 0x12000DB0 },
    {   79, 0x22,  0, 0xFF, 0x12000D90 },
    {   78, 0x22,  0, 0xFF, 0x12000D70 },
    {   77, 0x22,  0, 0xFF, 0x12000D50 },
    {   76, 0x22,  0, 0xFF, 0x12000D30 },
    {   75, 0x22,  0, 0xFF, 0x12000D10 },
    {   74, 0x22,  0, 0xFF, 0x12000CF0 },
    {   73, 0x22,  0, 0xFF, 0x12000CD0 },
    {   72, 0x22,  0, 0xFF, 0x12000CB0 },
    {   71, 0x22,  0, 0xFF, 0x12000C90 },
    {   70, 0x22,  0, 0xFF, 0x12000C70 },
    {   69, 0x22,  0, 0xFF, 0x12000C50 },
    {   68, 0x22,  0, 0xFF, 0x12000C30 },
    {   60, 0x22,  0, 0xFF, 0x12000B80 },
    {   65, 0x22,  0, 0xFF, 0x12000BF8 },
    {   64, 0x22,  0, 0xFF, 0x12000BE0 },
    {   63, 0x22,  0, 0xFF, 0x12000BC8 },
    {   62, 0x22,  0, 0xFF, 0x12000BB0 },
    {   58, 0x22,  0, 0xFF, 0x12000B38 },
    {   56, 0x22,  0, 0xFF, 0x12000B20 },
    {   14, 0x22,  0, 0xFF, 0x12000AF0 },
    {   13, 0x22,  0, 0xFF, 0x12000AD8 },
    {   12, 0x22,  0, 0xFF, 0x12000AC0 },
    {   11, 0x22,  0, 0xFF, 0x12000AA8 },
    {   10, 0x22,  0, 0xFF, 0x12000A90 },
    {    8, 0x22,  0, 0xFF, 0x12000A60 },
    {    7, 0x22,  0, 0xFF, 0x12000A40 },
    {    6, 0x22,  0, 0xFF, 0x12000A28 },
    {    5, 0x22,  0, 0xFF, 0x12000A10 },
    {    4, 0x22,  0, 0xFF, 0x120009F8 },
    {    3, 0x22,  0, 0xFF, 0x120009E0 },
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
static const B3313ObjectDef b3313_lvl_33_b2_area1_objects[] = {
    {   3114,   1102,  -5912,    0,   55,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   5700,    112,  -4421,    0,   59,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   5773,    112,  -4546,    0,  241,    0, 0x1F, 0x25, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   8584,    202,  -1308,    0,  236,    0, 0x1F, 0x7A, { 69, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5156,    112,  -4794,    0,  238,    0, 0x1F, 0x64, { 0, 0, 1, 67 }, 0x13001850 }, /* Bowser */
    {   8361,    262,  -4170,    0,  329,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   7318,    262,  -2323,    0,  329,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   4819,    262,  -6821,    0,  329,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   8577,    112,  -1303,    0,  236,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014E0 }, /* Breakable Box (Big) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 34 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area1_warps[] = {
    {  10,  14,   3, 0x0A, 0 },
    {   0,  29,   1, 0x0A, 0 },
    {  11,  26,   7, 0x0A, 0 },
    { 240,  13,   3, 0x02, 0 },
    { 241,   9,  14, 0x0D, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x04F93204 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF98D80)),
    /* 0x04F93204 */ TERRAIN(/*terrainData*/ 33_b2_area1_collision),
    /* 0x04F93204 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_50),
    /* 0x04F93204 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area2_objects[] = {
    { -10435,   7185, -14103,    0,  199,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    { -11592,  -4335, -17628,    0,    9,    0, 0x1F, 0x64, { 0, 0, 2, 70 }, 0x13001850 }, /* Bowser */
    {  -2887,  -4335, -12084,    0,  285,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -12487,  -4335,  -6038,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -13469,  -3945,  -6322,    0,  345,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -1762,  -3975, -13184,    0,   62,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    { -13277,  -3915, -19451,    0,  345,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -7553,  -3945,  -6766,    0,   75,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    { -11085,  -4335, -11169,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -6196,  -4335, -13252,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -11337,  -4335, -12796,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -9656,  -4335, -14878,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -11456,  -4335, -16971,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -13054,  -4335, -17737,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -14875,  -4335, -18089,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -12478,  -4335, -14899,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -12784,  -4335, -11577,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -14173,  -4335, -11258,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -13535,  -4335,  -9469,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -15648,  -4335,  -8000,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -12909,  -4335, -16761,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -11933,  -4335, -18476,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -10589,  -4335, -16078,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -11605,  -4335, -14520,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -11464,  -4335, -13361,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -12098,  -4335, -10670,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -11057,  -4335,  -9163,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -11444,  -4335,  -7511,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -6788,  -4335, -14065,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -5042,  -4335, -16074,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -4693,  -4335, -14926,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -8399,  -4335, -14147,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -9917,  -4335, -12886,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -8076,  -4335, -13038,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -9045,  -4335, -12405,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -9454,  -4335, -13346,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -10757,  -4335, -14634,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -11511,  -4335, -19863,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 34 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area2_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    { 240,  13,   3, 0x02, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x04F9322C */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF98C70)),
    /* 0x04F9322C */ TERRAIN(/*terrainData*/ 33_b2_area2_collision),
    /* 0x04F9322C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_63),
    /* 0x04F9322C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area3_objects[] = {
    {      0,   1307,      0,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,    300,  -1000,    0,    0,    0, 0x1F, 0x64, { 0, 0, 1, 15 }, 0x13001850 }, /* Bowser */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   3414,    589,     16,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -3346,    589,     -6,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   4487,  -3210,   -839,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,  -2820,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -848,    570,    -30,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F00147C }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area3_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    { 240,  33,  13, 0x0A, 0 },
    { 241,  24,   3, 0x27, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x04F933E4 */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF980B0)),
    /* 0x04F933E4 */ TERRAIN(/*terrainData*/ 33_b2_area3_collision),
    /* 0x04F933E4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_50),
    /* 0x04F933E4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area4_objects[] = {
    {  11092,    799,   7832,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   5042,      0,  -1368,    0,   90,    0, 0x1F, 0x26, { 0, 18, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   5044,      0,  -1519,    0,  270,    0, 0x1F, 0x26, { 0, 17, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  12534,    438,   7959,    0,  270,    0, 0x1F, 0x26, { 0, 21, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  10036,    567,   7959,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   6302,   -229,   7965,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   7842,   -229,   5448,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   3322,   -229,   7438,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    514,    203,   7434,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {    608,    312,  -1440,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   5265,   -398,   6172,   28,    0,  281, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  -2410,    450,   2969,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -528,    -52,   1561,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -628,    312,  -2073,    0,  177,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {   9230,   -301,   4295,    0,   90,    0, 0x1F, 0x26, { 0, 20, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   9236,   -301,   4144,    0,  270,    0, 0x1F, 0x26, { 0, 19, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   6069,    150,   6896,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13005750 }, /* bbh warp */
    {   5259,   -488,   4747,    0,    0,    0, 0x1F, 0xB2, { 92, 0, 1, 0 }, 0x13007EC8 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 120, 0, 126, 200 }, 0x1F001970 }, /* None */
    {   5287,   -488,   5102,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    {  17,  30,   7, 0x11, 0 },
    {  18,  30,   7, 0x12, 0 },
    {  21,  18,   2, 0x15, 0 },
    {  19,   6,  12, 0x0E, 0 },
    {  20,   6,  12, 0x0F, 0 },
    {   0,  33,   4, 0x00, 0 },
    {   1,  16,   9, 0x52, 0 },
    {   2,  16,  12, 0x0D, 0 },
    {   3,  33,   4, 0x00, 0 },
    { 240,  33,   4, 0x03, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x04F93254 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF98B60)),
    /* 0x04F93254 */ TERRAIN(/*terrainData*/ 33_b2_area4_collision),
    /* 0x04F93254 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_47),
    /* 0x04F93254 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area5_objects[] = {
    {  -8377,   1330,  -5149,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x04F9327C */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF98A50)),
    /* 0x04F9327C */ TERRAIN(/*terrainData*/ 33_b2_area5_collision),
    /* 0x04F9327C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04F9327C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area6_objects[] = {
    {   4223,    182,  11030,    0,  187,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {      0,    116,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x007F8130 }, /* None */
    {   9680,   2976,    325,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x007F8130 }, /* None */
    {   7730,   4136,  -3790,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x007F8130 }, /* None */
    {   4430,   1983,  -2296,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x007F8130 }, /* None */
    {   4467,    182,  10645,    0,  320,    0, 0x1F, 0xFB, { 0, 127, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x04F932A4 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF98940)),
    /* 0x04F932A4 */ TERRAIN(/*terrainData*/ 33_b2_area6_collision),
    /* 0x04F932A4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04F932A4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area7_objects[] = {
    {     -8,   -373,   4379,    0,    0,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  10794,   -760,   1614,    0,  270,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  10795,   -760,   1761,    0,   90,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    -82,    153,  -5232,    0,    0,    0, 0x1F, 0x26, { 0, 6, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     67,    153,  -5232,    0,  180,    0, 0x1F, 0x26, { 0, 7, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2032,    153,  -3205,    0,   90,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   5527,     60,   1694,    0,  269,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000B0C }, /* Door */
    {  -8170,   -326,   3030,    0,  270,    0, 0x1F, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -8175,   -326,   3174,    0,   90,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2048,    153,  -3202,    0,  272,    0, 0x1F, 0x26, { 0, 8, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    549,   -137,      6,    0,  270,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000B0C }, /* Door */
    {   -553,   -137,      6,    0,   80,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   5114,   -320,   2766,    0,  270,    0, 0x1F, 0x00, { 0, 9, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   5114,   -320,   2766,    0,    0,    0, 0x1F, 0x47, { 0, 9, 0, 0 }, 0x130073E0 }, /* None */
    {  -1593,   -373,   2770,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {  -1593,   -373,   2770,    0,   90,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area7_warps[] = {
    {  10,  13,   1, 0x34, 0 },
    {   0,  33,   7, 0x00, 0 },
    {   1,  24,   3, 0x09, 0 },
    {   2,  24,   3, 0x08, 0 },
    {   3,  30,  11, 0x02, 0 },
    {   4,  16,   5, 0x04, 0 },
    {   5,  16,   5, 0x03, 0 },
    {   6,  33,   8, 0x02, 0 },
    {   7,  33,   8, 0x03, 0 },
    {   8,  12,  12, 0x02, 0 },
    {   9,   5,  12, 0x0A, 0 },
    {  11,  10,  10, 0x01, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x04F932CC */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF98830)),
    /* 0x04F932CC */ TERRAIN(/*terrainData*/ 33_b2_area7_collision),
    /* 0x04F932CC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_70),
    /* 0x04F932CC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area8_objects[] = {
    {   1147,   -122, -11177,    0,    0,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1294,   -122, -11176,    0,  180,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1091,     -8,   3871,    0,    0,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1238,     -8,   3872,    0,  180,    0, 0x1F, 0x26, { 0, 3, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   2695,    220,  -1277,    0,  270,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -6063,   -122,  -7995,    0,  270,    0, 0x1F, 0x26, { 0, 6, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   8107,   -122,  -1122,    0,    0,    0, 0x1F, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -2967,   -122, -11347,    0,   50,    0, 0x1F, 0x26, { 0, 7, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1B, 0xBA, { 118, 9, 1, 0 }, 0x1F00F800 }, /* painting object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0xBA, { 119, 8, 1, 0 }, 0x1F00F800 }, /* painting object */
    {  -2997,   -122,  -7996,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4815,   -122,  -7920,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   4815,   -122,  -8067,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -125,    220,  -1204,    0,   90,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -125,    220,  -1351,    0,  270,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1086,   -122,  -4168,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1237,   -122,  -4169,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1085,    220,   -154,    0,    0,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   1236,    220,   -155,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   -667,   -122,  -9513,    0,   50,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   6289,    570,  -5038,    0,    0,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13005750 }, /* bbh warp */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 10 }, 0x1F00706C }, /* ai object */
    {      0,      0,      0,    0,    0,    0, 0x1D, 0xBA, { 118, 13, 1, 0 }, 0x1F00F800 }, /* painting object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area8_warps[] = {
    {  10,   5,   1, 0x03, 0 },
    {  11,   5,   1, 0x02, 0 },
    {   1,  33,   8, 0x00, 0 },
    {   0,  33,   8, 0x00, 0 },
    {   2,  33,   7, 0x06, 0 },
    {   3,  33,   7, 0x07, 0 },
    {   4,  15,   5, 0x05, 0 },
    {   5,  12,   2, 0x09, 0 },
    {   6,  16,  12, 0x12, 0 },
    {   7,  12,   6, 0x14, 0 },
    {   8,  14,   8, 0x0A, 0 },
    {   9,   6,   1, 0x0A, 0 },
    {  12,  16,  12, 0x0E, 0 },
    {  13,   6,   0, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x04F932F4 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF98720)),
    /* 0x04F932F4 */ TERRAIN(/*terrainData*/ 33_b2_area8_collision),
    /* 0x04F932F4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_78),
    /* 0x04F932F4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area9_objects[] = {
    {  -8237,  -3499, -18335,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {   7753,  -4033,   4317,    0,    0,    0, 0x1F, 0x26, { 0, 1, 0, 3 }, 0x13000AFC }, /* Door (warping) */
    {   7898,  -4033,   4315,    0,  180,    0, 0x1F, 0x26, { 0, 2, 0, 3 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    {   0,  33,   9, 0x00, 0 },
    {   1,  33,  10, 0x0A, 0 },
    {   2,  33,  10, 0x0B, 0 },
    {   3,  33,  11, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x04F9331C */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF98610)),
    /* 0x04F9331C */ TERRAIN(/*terrainData*/ 33_b2_area9_collision),
    /* 0x04F9331C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04F9331C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area10_objects[] = {
    { -16025,    -46,  -2286,    0,   90,    0, 0x1F, 0x26, { 0, 10, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    { -16025,    -46,  -2434,    0,  270,    0, 0x1F, 0x26, { 0, 11, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1B, 0xBA, { 121, 17, 1, 0 }, 0x1F00F800 }, /* painting object */
    {   1860,   2282,   4293,    0,  180,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   1858,    -46,  -1390,    0,  180,    0, 0x1F, 0x26, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {  16137,    330,  -2394,    0,    0,    0, 0x1F, 0x7A, { 181, 1, 1, 0 }, 0x13003E3C }, /* Star */
    {  17098,      0,  -2284,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {      0,      0,      0,    0,    0,    0, 0x1D, 0xBA, { 121, 2, 1, 0 }, 0x1F00F800 }, /* painting object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area10_warps[] = {
    {  10,  33,   9, 0x01, 0 },
    {  11,  33,   9, 0x02, 0 },
    {  17,   6,   1, 0x0A, 0 },
    {   0,  33,  10, 0x00, 0 },
    {   1,  26,  12, 0x29, 0 },
    {   2,   6,   0, 0x0A, 0 },
    { 240,   6,   1, 0x37, 0 },
    { 241,   6,   1, 0x38, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x04F93344 */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF984F0)),
    /* 0x04F93344 */ TERRAIN(/*terrainData*/ 33_b2_area10_collision),
    /* 0x04F93344 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04F93344 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area11_objects[] = {
    {  -3164,      0,  -3480,    0,   89,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {  -3611,      0,  -3606,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  -3616,      0,  -3307,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {  19886,    360,  -3485,    0,    0,    0, 0x1F, 0x7A, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  19886,    360,  -3485,    0,    0,    0, 0x1F, 0x00, { 100, 241, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  18356,      0,  -2138,    0,    0,    0, 0x1F, 0xD9, { 0, 0, 0, 0 }, 0x13001518 }, /* Pushable Metal Box */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area11_warps[] = {
    {  10,   9,  11, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x04F9336C */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF983E0)),
    /* 0x04F9336C */ TERRAIN(/*terrainData*/ 33_b2_area11_collision),
    /* 0x04F9336C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x04F9336C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area12_objects[] = {
    {    138,    270,  -1342,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   1572,    180,   1528,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -1132,    180,   1321,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {    170,      0,     85,    0,  185,    0, 0x1F, 0x64, { 0, 0, 3, 71 }, 0x13001850 }, /* Bowser */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 34 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area12_warps[] = {
    {  10,   9,  12, 0x00, 0 },
    { 240,   6,   8, 0x28, 0 },
    { 241,   6,   8, 0x29, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x04F93394 */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF982D0)),
    /* 0x04F93394 */ TERRAIN(/*terrainData*/ 33_b2_area12_collision),
    /* 0x04F93394 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_83),
    /* 0x04F93394 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_33_b2_area13_objects[] = {
    {  -4197,   3697,   5809,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F88 }, /* Warp (Level Exit Ceiling) */
    {     76,      0,   1420,    0,  180,    0, 0x1F, 0x25, { 0, 10, 0, 0 }, 0x13000B0C }, /* Door */
    {    -76,      0,   1420,    0,    0,    0, 0x1F, 0x25, { 0, 10, 0, 0 }, 0x13000B0C }, /* Door */
    {  -1358,     60,    182,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1072,     60,    581,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {    965,    324,   -487,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1337,    673,  -2370,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -4099,    673,   3467,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -1358,      0,    182,    0,    0,    0, 0x1F, 0xC0, { 0, 83, 0, 0 }, 0x1300576C }, /* None */
    {   1072,     60,    581,    0,    0,    0, 0x1F, 0xC0, { 0, 83, 0, 0 }, 0x1300576C }, /* None */
    {    965,    324,   -487,    0,    0,    0, 0x1F, 0xC0, { 0, 83, 0, 0 }, 0x1300576C }, /* None */
    {   1337,    673,  -2370,    0,    0,    0, 0x1F, 0xC0, { 0, 83, 0, 0 }, 0x1300576C }, /* None */
    {  -4099,    673,   3467,    0,    0,    0, 0x1F, 0xC0, { 0, 83, 0, 0 }, 0x1300576C }, /* None */
    {      3,    133,   2883,    0,    0,    0, 0x1F, 0x00, { 11, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {    562,    270,  -7316,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4711,    849,   5709,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4763,    819,  -6831,    0,    0,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_33_b2_area13_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,  24,   3, 0x28, 0 },
    { 241,  24,   3, 0x27, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x04F933BC */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0xF981C0)),
    /* 0x04F933BC */ TERRAIN(/*terrainData*/ 33_b2_area13_collision),
    /* 0x04F933BC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_122),
    /* 0x04F933BC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

