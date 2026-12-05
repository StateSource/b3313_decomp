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

#include "levels/11_C11/header.h"


/*
 * B3313 level script for WET DRY WORLD (course id 11).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_11_c11_models[] = {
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
    {   73, 0x22,  0, 0xFF, 0x09001000 },
    {   74, 0x22,  0, 0xFF, 0x09001BC0 },
    {    3, 0x22,  0, 0xFF, 0x090031B0 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area1_objects[] = {
    {   -223,    -99, -12551,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -370,  -4995,   3926,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   -370,  -4995,   3926,    0,    0,    0, 0x1F, 0x47, { 0, 0, 0, 0 }, 0x130073E0 }, /* None */
    {   -283,  -4995,  -2798,    0,  180,    0, 0x01, 0x7C, { 0, 6, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {  -8187,      0,    -69,    0,    0,    0, 0x1F, 0x00, { 80, 90, 0, 0 }, 0x1F001488 }, /* music mangler */
    {      7, -32748,     60,    0,    0,    0, 0x1F, 0x00, { 14, 0, 151, 96 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area1_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    {   0,  11,   1, 0x00, 0 },
    {   1,  21,  11, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  27,  12, 0x07, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x0282415C */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x829410)),
    /* 0x0282415C */ TERRAIN(/*terrainData*/ 11_c11_area1_collision),
    /* 0x0282415C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_112),
    /* 0x0282415C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area2_objects[] = {
    {      0,   7680,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area2_warps[] = {
    {  10,  28,   1, 0x0A, 0 },
    { 240,   6,   2, 0x08, 0 },
    { 241,  26,  10, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x02824184 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x829300)),
    /* 0x02824184 */ TERRAIN(/*terrainData*/ 11_c11_area2_collision),
    /* 0x02824184 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_24),
    /* 0x02824184 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area3_objects[] = {
    {  -4715,      0,  -1513,    0,   95,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   6945,  -1106,   4390,    0,    0,    0, 0x1F, 0x77, { 7, 1, 0, 0 }, 0x00410000 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 4, 0, 0 }, 0x1F00706C }, /* ai object */
    {   2857,    143,  -4754,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -6816,  -1333,  -5164,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -3107,  -1170,  -3325,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -2458,  -1116,   5153,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   2358,   -719,   2238,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   3498,    -34,   6658,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   7286,  -1120,  -4425,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   5096,  -1048,  -7050,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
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
    {  -1181,  -1014,   -623,    0,    0,    0, 0x1F, 0x57, { 6, 0, 0, 0 }, 0x13002088 }, /* Penguin mother */
    {   3419,  -1455,  -7062,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {   -553,  -1440,  -7010,    0,    0,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {  -5064,    -91,      9,    0,    0,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {  -5384,  -1353,  -3345,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -4929,  -1316,   1727,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -1427,  -1034,   2368,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   4627,   -199,   2103,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   3851,    606,   5659,    0,    0,    0, 0x1F, 0x00, { 7, 0, 0, 0 }, 0x1F00147C }, /* None */
    {   3851,    126,   5659,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2335,    126,   6619,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   3204,   -661,   1785,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {    498,   -879,   -567,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {  -4856,  -1311,  -1871,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   3876,  -1230,  -7121,    0,    0,    0, 0x1F, 0x89, { 0, 14, 0, 0 }, 0x13002250 }, /* [!] Box */
    {     28,  -1230,  -7120,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4610,  -1291,   -875,    0,   95,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13007624 }, /* None */
    {  -1207,   -840,  -1363,    0,    0,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F00147C }, /* None */
    {   7234,  -1106,   3945,    0,  318,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
    {  -3710,  -1201,    976,    0,  318,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area3_warps[] = {
    {  10,   9,   3, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x0282410C */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x829630)),
    /* 0x0282410C */ TERRAIN(/*terrainData*/ 11_c11_area3_collision),
    /* 0x0282410C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_115),
    /* 0x0282410C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area4_objects[] = {
    {  -4972,   9918,  -1504,    0,   83,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   4522,   2324,    293,    0,  137,    0, 0x1F, 0x89, { 0, 12, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -5438,   7851,  -1963,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2390,   2687,   1640,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5107,  -3106,   1612,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2854,   3363,  -5795,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    895,   1591,   5672,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2971,   2687,    470,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5754,  -3106,   5610,    0,    0,    0, 0x1F, 0x57, { 2, 0, 0, 0 }, 0x13002088 }, /* Penguin mother */
    {  -2351,  -2914,   9931,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2326,  -3106,   8524,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3167,  -3106,   9389,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   7267,  -2973,   1967,    0,    0,    0, 0x1F, 0x00, { 30, 17, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2989,   7956,  -1127,    0,  287,    0, 0x1F, 0x00, { 30, 18, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   -147,   7676,  -3689,    0,  110,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3599,   6934,   -455,    0,   13,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2321,  -2914,  10008,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -8121,   1800,   4531,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -7336,   1698,   6439,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -8867,   1874,   -239,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -8169,   2082,  -3573,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -2797,   9244,     40,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {   4509,   2324,    309,    0,  137,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   3953,   2433,  -9114,    0,  118,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 4, 0, 0 }, 0x1F00706C }, /* ai object */
    {  -5438,   7851,  -1963,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -2809,   9244,     40,    0,    0,    0, 0x1F, 0x57, { 0, 1, 0, 0 }, 0x130020E8 }, /* Penguin baby */
    {  -3664,   8404,   -540,    0,   16,    0, 0x1F, 0x00, { 0, 15, 0, 0 }, 0x13001B70 }, /* Checkerboard elevators group */
    {   5754,  -2446,   5610,    0,    0,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x1F00147C }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 119, 0, 11, 11 }, 0x1F001488 }, /* music mangler */
    {   3853,  -1230,   4797,    0,    0,    0, 0x1F, 0x7A, { 58, 0, 1, 0 }, 0x13003E3C }, /* Star */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area4_warps[] = {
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
    {  45,  11,   3, 0x2D, 0 },
    {  16,  15,   3, 0x01, 0 },
    {  17,  11,   4, 0x12, 0 },
    {  18,  11,   9, 0x0A, 0 },
    { 240,  16,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
    { 240,  16,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x02824018 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x829CB0)),
    /* 0x02824018 */ TERRAIN(/*terrainData*/ 11_c11_area4_collision),
    /* 0x02824018 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_8),
    /* 0x02824018 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area5_objects[] = {
    {    596,   6834,   7551,    0,  177,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 4, 0, 8 }, 0x1F00706C }, /* ai object */
    {   -610,   5539,    166,    0,    0,    0, 0x1F, 0x00, { 0, 22, 0, 0 }, 0x1300720C }, /* None */
    {   -610,   5539,    166,    0,    0,    0, 0x1F, 0x00, { 3, 100, 1, 0 }, 0x004052F4 }, /* None */
    {   -610,   5539,    166,    0,   88,    0, 0x1F, 0x65, { 40, 0, 1, 0 }, 0x13003700 }, /* Big Chill Bully */
    {  -1300,   5539,   -301,    0,    0,    0, 0x1F, 0x64, { 4, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
    {    308,   5539,   -448,    0,    0,    0, 0x1F, 0x64, { 4, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
    {   -294,   5539,  -1242,    0,  318,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    { 240,  16,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x028240BC */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x829860)),
    /* 0x028240BC */ TERRAIN(/*terrainData*/ 11_c11_area5_collision),
    /* 0x028240BC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_124),
    /* 0x028240BC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area6_objects[] = {
    {   6472,   1977,   -746,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -226,   1789,  -2643,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {    -51,   1809,   -645,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {  -5856,   4873,  -2342,    0,    0,    0, 0x1F, 0x89, { 0, 8, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   3190,   1493,  -1306,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   1563,   1475,   -965,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   1193,   1687,    336,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -4950,   1789,  -3199,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -3007,   3260,    627,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   5849,   1742,  -1133,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   2935,   1493,  -1700,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   -895,   1789,  -2728,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {  -6221,   4585,  -1461,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {  -2572,   3341,  -3185,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -5786,   4585,    342,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -6016,   3458,   -995,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -4745,   3842,    788,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -1839,   3283,   -759,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -4483,   3842,    374,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   3236,   1493,   -263,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -1940,   1789,  -2316,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -3723,   2880,  -3374,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   -187,   1809,  -1325,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   -124,   1809,   -919,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -5322,   4055,    974,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -6298,   4585,  -1871,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   5612,   1742,   -131,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -2345,   3341,  -3540,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -6246,   3627,   -822,    0,    0,    0, 0x1F, 0x00, { 1, 0, 0, 2 }, 0x13003EFC }, /* Star (Secrets) */
    {    829,    169,  -1291,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1204,  -4476,   -916,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   7744,   1742,  -1004,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   7735,   1742,   -763,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   7757,   1742,   -494,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   7745,   1742,   -283,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   7883,   1742,   -700,    0,  272,    0, 0x1F, 0x00, { 10, 10, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 2 }, 0x1F00706C }, /* ai object */
    {   5310,   1742,  -1428,    0,  272,    0, 0x1F, 0x97, { 0, 10, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   5310,   1742,  -1428,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3256,   1493,    -17,    0,  272,    0, 0x1F, 0x97, { 0, 10, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3256,   1493,    -17,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1505,   1493,   -941,    0,  272,    0, 0x1F, 0x97, { 0, 10, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1505,   1493,   -941,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2096,   1789,  -2963,    0,  272,    0, 0x1F, 0x97, { 0, 10, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2096,   1789,  -2963,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -3528,   3260,    483,    0,  272,    0, 0x1F, 0x97, { 0, 10, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3528,   3260,    483,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -3528,   3260,    483,    0,  272,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area6_warps[] = {
    {  10,  23,   7, 0x10, 0 },
    {   0,  11,   6, 0x00, 0 },
    {   1,  26,   6, 0x0A, 0 },
    { 240,  16,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x02824068 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x829A80)),
    /* 0x02824068 */ TERRAIN(/*terrainData*/ 11_c11_area6_collision),
    /* 0x02824068 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_59),
    /* 0x02824068 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area7_objects[] = {
    {   5183,   2190, -11265,    0,  339,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   5310,   -752,  -5417,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1524,  -1794,  -4587,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1397,  -1794,  -4346,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -4374,  -1794,  -5917,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4327,     80,  -8942,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5686,    488, -10455,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  10449,   2102,  -6224,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -9844,    100,  -2171,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    { -15221,   1404,   2124,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    { -11245,   3800,   1060,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    { -12578,   4773,   6973,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5523,   6501,   7875,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5004,   6501,   6276,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -5582,   6501,   4555,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -7138,   6501,   3340,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -8932,   6501,   3860,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    748,   2725,   3062,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1873,   2769,   7100,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   3676,   3019,  10612,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   1069,  -1794,  -2703,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -8684,    100,  -1699,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    { -14710,   1867,   7713,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -5165,   2510,  13301,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -2925,   2673,   2564,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -5350,   6501,   5351,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {  -6827,   3337,    815,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -2179,   2712,  12660,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    { -11834,   5041,   8252,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -7646,   5526,  10750,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -1273,   2539,   6185,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -7433,  -1794,  -6867,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   3494,  -1794,  -2269,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   1112,  -1358,   3708,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -8169,  11604,   7090,    0,    0,    0, 0x1F, 0x7A, { 140, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {   1890,  -1358,   1869,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   1988,  -1481,   1815,    0,    0,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1066,  -1358,   3673,    0,    0,    0, 0x1F, 0xD7, { 0, 2, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    484,  -1516,   2036,    0,    0,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   2227,  -1414,    348,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1081,  -1693,    355,    0,    0,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2106,   2772,   2798,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4186,   3019,  10367,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -6743,   6501,   4448,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   6098,   3225,    858,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1980,  -1794,  -4246,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3329,  -2073,   5103,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    { -11795,  -1794,  -5801,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    { -13898,   1290,    868,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    { -12672,   4073,   2872,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3026,   2725,   2986,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4715,   2925,   5745,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2378,   3019,   9761,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4840,   3019,   9748,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5012,  -2073,   9567,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -4326,   -384,   -925,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    { -12464,   1185,    -87,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -7824,  -1794,  -4474,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {  -1794,  -1219,   -699,    0,  256,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -6656,    100,  -1550,    0,  261,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -13079,   1233,    421,    0,  297,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -15617,   1643,   4574,    0,  297,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -12944,   4511,   5421,    0,  297,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -9726,   6501,   4362,    0,  297,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5476,   6501,   3247,    0,  297,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3486,   6501,   5230,    0,  297,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -7707,    100,  -1696,    0,    0,    0, 0x1F, 0xD7, { 0, 2, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   4904,   2925,   5414,    0,    0,    0, 0x1F, 0xD7, { 0, 2, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -9951,   5472,  10492,    0,    0,    0, 0x1F, 0xD7, { 0, 2, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2606,   3019,  11065,    0,    0,    0, 0x1F, 0xD7, { 0, 2, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1606,   2769,   6967,    0,    0,    0, 0x1F, 0xD7, { 0, 2, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1666,   2712,  12487,    0,    0,    0, 0x1F, 0xD7, { 0, 2, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -8064,   6501,   2409,    0,    0,    0, 0x1F, 0xD7, { 0, 2, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -8044,   6801,   3560,    0,    0,    0, 0x1F, 0x00, { 141, 0, 1, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {   1967,   2725,   2940,    0,    0,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   6034,   3225,    807,    0,    0,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    { -11440,    583,  -1019,    0,    0,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    { -15842,   1452,   2583,    0,    0,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    { -13131,   4211,   3880,    0,    0,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {  -7707,    100,  -1696,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4904,   2925,   5414,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -9951,   5472,  10492,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -11181,   5315,   9591,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1606,   2769,   6967,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1666,   2712,  12487,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1066,  -1358,   3673,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2227,  -1414,    348,    0,    0,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x130039D4 }, /* Moneybag (with coin) */
    {   6034,   3934,    958,    0,    0,    0, 0x1F, 0x7A, { 138, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 4, 4, 10 }, 0x1F00706C }, /* ai object */
    {   1928,   2725,   4519,    0,    0,    0, 0x1F, 0x49, { 0, 0, 0, 0 }, 0x13006D38 }, /* None */
    {   2106,   2772,   2798,    0,    0,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   1914,   2995,   4522,    0,    0,    0, 0x1F, 0x80, { 0, 90, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   2106,   2982,   2798,    0,    0,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   2106,   3192,   2798,    0,    0,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   2106,   3282,   2798,    0,    0,    0, 0x1F, 0x7A, { 139, 0, 1, 0 }, 0x13003E3C }, /* Star */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    {   0,  11,   7, 0x0A, 0 },
    {   1,  22,   4, 0x0A, 0 },
    {   2,  22,   4, 0x02, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x02824040 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x829B90)),
    /* 0x02824040 */ TERRAIN(/*terrainData*/ 11_c11_area7_collision),
    /* 0x02824040 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_35),
    /* 0x02824040 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area8_objects[] = {
    {  -3440,    810,    614,    0,   91,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -2324,      0,    792,    0,  241,    0, 0x1F, 0xC3, { 0, 111, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   -280,      0,    730,    0,   39,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1692,      0,    526,    0,  314,    0, 0x1F, 0xC3, { 0, 123, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   6004,      0,    547,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   6004,      0,    547,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4750,   2566,    755,    0,   91,    0, 0x1F, 0x7C, { 0, 105, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
    {   2730,   2755,   -291,    0,   91,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   -466,   2564,   1496,    0,   91,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  -2821,   2783,    604,    0,    0,    0, 0x1F, 0x7A, { 136, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   3654,   2566,    744,    0,   88,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   7149,   3172,    578,    0,    0,    0, 0x1F, 0x49, { 0, 0, 0, 0 }, 0x13006D38 }, /* None */
    {   7135,   3438,    583,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   8357,   3430,    643,    0,  322,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   8357,   3430,    643,    0,  322,    0, 0x1F, 0x7A, { 137, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   7785,   2960,   1100,    0,  322,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006D58 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x1F00706C }, /* ai object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 119, 0, 11, 11 }, 0x1F001488 }, /* music mangler */
    {     11, -32748,      5,    0,    0,    0, 0x1F, 0x00, { 14, 0, 189, 208 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area8_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    { 240,  27,   8, 0x23, 0 },
    { 241,  27,   8, 0x24, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x028240E4 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x829740)),
    /* 0x028240E4 */ TERRAIN(/*terrainData*/ 11_c11_area8_collision),
    /* 0x028240E4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_8),
    /* 0x028240E4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area9_objects[] = {
    {  -5744,   6656,  -6125,    0,   92,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 4, 0, 8 }, 0x1F00706C }, /* ai object */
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
    {  -6490,  -5824,  -8446,    0,    0,    0, 0x1F, 0x00, { 20, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -5565,  -4631,  -6646,    0,    0,    0, 0x1F, 0x7A, { 4, 0, 0, 0 }, 0x13003E3C }, /* Star */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area9_warps[] = {
    {  10,   9,   9, 0x00, 0 },
    {   0,  11,   9, 0x00, 0 },
    {   1,  11,   4, 0x11, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x02824134 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x829520)),
    /* 0x02824134 */ TERRAIN(/*terrainData*/ 11_c11_area9_collision),
    /* 0x02824134 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_92),
    /* 0x02824134 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SLIDE),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area10_objects[] = {
    {  -2007,   1170,  -3102,    0,   32,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 10 }, 0x1F00706C }, /* ai object */
    {  15983,      0, -20515,    0,    0,    0, 0x1F, 0x00, { 0, 13, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area10_warps[] = {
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
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x028241AC */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x8291F0)),
    /* 0x028241AC */ TERRAIN(/*terrainData*/ 11_c11_area10_collision),
    /* 0x028241AC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_102),
    /* 0x028241AC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_11_c11_area14_objects[] = {
    {   7748,   5463,   9370,    0,  227,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -3258,   2048,    437,    0,   29,    0, 0x1F, 0x00, { 30, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   7788,   1042,   2350,    0,  318,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
    {  -3502,   2053,    528,    0,   29,    0, 0x1F, 0x00, { 30, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -3119,   2048,    362,    0,   29,    0, 0x1F, 0x00, { 30, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2955,   2048,    346,    0,   29,    0, 0x1F, 0x00, { 30, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2529,   2048,   3367,    0,  318,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
    {   6936,   1047,    750,    0,  318,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
    {   5201,   1024,    475,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -854,   1095,   8609,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   6610,   1024,   5643,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   6387,   1564,   3212,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   -465,   1234,   7136,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   5287,   1057,   5979,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   -539,   1355,   9330,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   -919,   1090,    910,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   4601,   1024,   -263,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   7794,    957,   5948,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13004DBC }, /* Mr. Blizzard */
    {   5132,    802,  10781,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   2733,    765,   9523,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   1303,    866,   5597,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   2781,   1126,    961,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x130012B4 }, /* Spindrift */
    {   4570,   1024,   1355,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   7521,   1024,    250,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    968,   1112,   -208,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    371,    961,   5554,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   4408,    961,   6556,    0,   52,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5284,   1023,   5452,    0,   52,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2782,    850,   7321,    0,   52,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   2025,   1439,  11701,    0,   52,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {    390,   1491,  10335,    0,   52,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -1946,   1382,   9454,    0,   52,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -3449,   2048,   2504,    0,  318,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
    {  -2766,   2048,   1518,    0,  318,    0, 0x1F, 0x64, { 0, 0, 0, 0 }, 0x130036C8 }, /* Small Chill Bully (unused) */
    {   7558,   1318,   3732,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   5097,   1370,   4005,    0,    0,    0, 0x1F, 0x19, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   6442,   1047,   1301,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1023,   1047,   1229,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1233,   1157,   7004,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5141,    802,  10840,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3448,   1825,   6624,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5744,   1681,   3938,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   4642,   1171,   7390,    0,    0,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   2925,   2773,   5048,    0,   87,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 4, 0, 8 }, 0x1F00706C }, /* ai object */
    {   1417,   1149,   5895,    0,    0,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   1821,   1419,   6153,    0,   43,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   2225,   1749,   6295,    0,   43,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   2624,   2019,   6504,    0,   43,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   2921,   2469,   6646,    0,   43,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   4089,   2889,   7193,    0,   43,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006D58 }, /* None */
    {   5404,   3429,   6134,    0,   43,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006D58 }, /* None */
    {   5410,   4359,   4773,    0,   43,    0, 0x1F, 0x49, { 0, 0, 0, 0 }, 0x13006D38 }, /* None */
    {   4282,   2889,   6593,    0,   43,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   5835,   4474,   4857,    0,   43,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006D58 }, /* None */
    {   5350,   3638,   5458,    0,   43,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   5400,   4634,   4778,    0,   43,    0, 0x1F, 0x80, { 0, 180, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   3435,   4864,   5273,    0,   43,    0, 0x1F, 0x4A, { 0, 0, 0, 0 }, 0x13006D04 }, /* None */
    {   3435,   4864,   5273,    0,   43,    0, 0x1F, 0x7A, { 134, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   5142,   3429,   4851,    0,   43,    0, 0x1F, 0x03, { 0, 0, 0, 0 }, 0x13006D58 }, /* None */
    {   -349,    999,  -1348,    0,   43,    0, 0x1F, 0x49, { 0, 0, 0, 0 }, 0x13006D38 }, /* None */
    {   -359,   1274,  -1343,    0,   43,    0, 0x1F, 0x80, { 0, 180, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   7908,   1152,   3208,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   7443,   1152,   7714,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   1073,   1152,   3903,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   3603,   2832,   7048,    0,  283,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {    730,   1291,   2601,    0,   26,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_11_c11_area14_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    {   0,  11,   2, 0x00, 0 },
    {   1,  11,   5, 0x0A, 0 },
    { 240,  16,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x02824094 */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x829970)),
    /* 0x02824094 */ TERRAIN(/*terrainData*/ 11_c11_area14_collision),
    /* 0x02824094 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_12),
    /* 0x02824094 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_SNOW),
    END_AREA(),
};

