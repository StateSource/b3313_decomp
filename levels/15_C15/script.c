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

#include "levels/15_C15/header.h"


/*
 * B3313 level script for RAINBOW RIDE (course id 15).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_15_c15_models[] = {
    {  100, 0x22,  0, 0xFF, 0x0D00038C },
    {  101, 0x22,  0, 0xFF, 0x0D000450 },
    {  102, 0x22,  0, 0xFF, 0x0D000468 },
    {  103, 0x22,  0, 0xFF, 0x0D000324 },
    {  104, 0x22,  0, 0xFF, 0x0D000414 },
    {  179, 0x22,  0, 0xFF, 0x0D0002F4 },
    {  193, 0x22,  0, 0xFF, 0x0D000284 },
    {  105, 0x22,  0, 0xFF, 0x0D000000 },
    {   84, 0x22,  0, 0xFF, 0x05008D14 },
    {   85, 0x22,  0, 0xFF, 0x0C00010C },
    {   86, 0x22,  0, 0xFF, 0x0C000068 },
    {   87, 0x21,  5, 0xFF, 0x05013CB8 },
    {   88, 0x22,  0, 0xFF, 0x0C000000 },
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
    {    8, 0x22,  0, 0xFF, 0x090092B0 },
    {    9, 0x22,  0, 0xFF, 0x090115D0 },
    {    4, 0x22,  0, 0xFF, 0x09012330 },
    {    3, 0x22,  0, 0xFF, 0x09013580 },
    {   90, 0x22,  0, 0xFF, 0x09017D40 },
    {   64, 0x22,  0, 0xFF, 0x090210C0 },
    {   65, 0x22,  0, 0xFF, 0x09023600 },
    {   60, 0x22,  0, 0xFF, 0x09024A00 },
    {  147, 0x22,  0, 0xFF, 0x09024F50 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area0_objects[] = {
    {   -822,    845, -14764,    0,  275,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3729,   6267,  -9149,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002620 }, /* Initialize behavior 0x130025F8 */
    { -22093,   1518, -14670,    0,    0,    0, 0x1F, 0x00, { 176, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    { -22258,   1530, -15894,    0,  269,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    { -10185,    576, -14679,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    { -22851,   1548, -14823,    0,    0,    0, 0x1F, 0xE6, { 0, 0, 0, 0 }, 0x130025F8 }, /* Crystal Tap (modifies water level in WDW) */
    { -16901,    726, -14899,    0,  278,    0, 0x1F, 0x5A, { 0, 2, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    { -16562,    726, -12964,    0,  278,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    { -20217,   1446, -14448,    0,  278,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    { -21862,    516, -19966,    0,  278,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    { -20575,    516, -22329,    0,  278,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13002338 }, /* Sushi the shark */
    { -18015,    726, -12515,    0,  278,    0, 0x1F, 0x55, { 0, 1, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    { -18722,    726, -17565,    0,  278,    0, 0x1F, 0x55, { 0, 0, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    { -17307,    726, -19915,    0,  278,    0, 0x1F, 0x5A, { 0, 0, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    { -20704,    726, -11235,    0,  278,    0, 0x1F, 0x55, { 0, 0, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    { -23506,   1476, -10526,    0,  132,    0, 0x1F, 0x5A, { 0, 1, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    { -22751,    876, -12962,    0,   93,    0, 0x1F, 0x55, { 0, 0, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    { -23490,   1518, -13950,    0,   85,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    { -22265,   1518, -15878,    0,   85,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    { -20235,    516, -19031,    0,   85,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    { -27842,    516, -16063,    0,   85,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    { -27122,    516, -10567,    0,   85,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    { -18392,    516,  -8321,    0,   85,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    { -19476,    516, -13022,    0,   85,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    { -13958,    516, -15602,    0,   85,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    { -17850,    516, -22679,    0,   85,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {  -4801,    527, -14694,    0,   87,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -7299,    533, -14684,    0,   91,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -23459,   1530, -13964,    0,  269,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    { -20298,    540, -19056,    0,  269,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    { -13936,    540, -15657,    0,  269,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    { -10067,    516, -14678,    0,   85,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    { -10115,    480, -14679,    0,  269,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 8 }, 0x1F00706C }, /* ai object */
    { -31197,    516, -26722,    0,    0,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x007F8130 }, /* None */
    { -31557,    516, -23645,    0,    0,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x007F8130 }, /* None */
    { -31699,    516, -19976,    0,    0,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x007F8130 }, /* None */
    { -31742,    516, -17217,    0,    0,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x007F8130 }, /* None */
    { -31703,    516, -10771,    0,    0,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x007F8130 }, /* None */
    { -30317,    516,  -6151,    0,    0,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x007F8130 }, /* None */
    { -26575,    516,  -3850,    0,    0,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x007F8130 }, /* None */
    { -22126,    516,  -2498,    0,    0,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x007F8130 }, /* None */
    { -17384,    516,  -4874,    0,    0,    0, 0x1F, 0x00, { 0, 30, 0, 0 }, 0x007F8130 }, /* None */
    {  -9970,    516, -14325,    0,  120,    0, 0x1F, 0xFB, { 0, 127, 0, 0 }, 0x130031DC }, /* Pink Bob-omb (Generates Message) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area0_warps[] = {
    {  10,  12,   1, 0x0A, 0 },
    { 243,  28,   1, 0x0A, 0 },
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
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_1[] = {
    /* 0x03064C50 */ AREA(/*index*/ 0, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x069B30)),
    /* 0x03064C50 */ TERRAIN(/*terrainData*/ 15_c15_area0_collision),
    /* 0x03064C50 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_60),
    /* 0x03064C50 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area1_objects[] = {
    { -14160,   1083,   3967,    0,   88,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   6313,   2577,   4532,    0, -151,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {   5456,  -4320,   1955,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   3232,   2008,  -3056,    0,    0,    0, 0x1F, 0x7A, { 0, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {    274,   -714,   -111,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   9547,  -5616,   -569,    0,  284,    0, 0x1F, 0x00, { 60, 7, 0, 16 }, 0x13000780 }, /* Warp Hole */
    {   5671,  -7249,  -3555,    0,    0,    0, 0x1F, 0xBE, { 0, 0, 0, 0 }, 0x13000708 }, /* Koopa Shell */
    {   2561,  -4253,   2132,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {    100,  -2190,   1149,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   4780,  -4320,    409,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   5141,  -6870,    120,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    { -15402,    151,   2044,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1932,    151,   5957,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1136,    294,    541,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1693,  -8350,   2324,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2929,  -8350,   3874,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   4121,    534,   1957,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   5465,    580,   1989,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1926,  -8350,    230,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -9483,    151,   1514,    0,    0,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {  -9490,    151,   6018,    0,  194,    0, 0x1F, 0x1B, { 0, 0, 0, 0 }, 0x13002AA4 }, /* Tree */
    {   -764,    860,   2407,    0,  -29,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -911,    860,   1898,    0,  -29,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -222,    860,   1601,    0,  -29,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {    294,    860,   1147,    0,  -29,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -3609,    120,   1388,    0,   89,    0, 0x1F, 0xE5, { 0, 6, 0, 0 }, 0x13005BDC }, /* None */
    { -14160,    243,   3967,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   6313,   2577,   4532,    0, -151,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   7301,  -5430,    -47,    0,  280,    0, 0x1F, 0x00, { 0, 8, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 8 }, 0x1F00706C }, /* ai object */
    {   4605,   1080, -18445,    0,   93,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {   4713,   1080, -17206,    0,   93,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {   2818,   1080, -17399,    0,   93,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {   1666,   1080, -15502,    0,   93,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {     42,   1080, -16692,    0,   93,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {   3924,  -8351,   1539,  334,  212,    9, 0x1F, 0x40, { 0, 0, 0, 0 }, 0x130063D0 }, /* None */
    {   -407,   2610,   2081,    0,   11,    0, 0x01, 0x09, { 0, 0, 0, 0 }, 0x13006490 }, /* None */
    {    807,      0,   3011,    0,    0,    0, 0x01, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   -904,      0,   2379,    0,    0,    0, 0x01, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   6530,  -8350,   1655,    0,    0,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x1F001520 }, /* None */
    {   6530,  -8441,   1655,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13008778 }, /* None */
    {   4793,    906,   2193,    0,  304,    0, 0x1F, 0x00, { 171, 0, 135, 120 }, 0x1F001898 }, /* TOP star spawn bhv killed */
    {   7755,    320,   2830,    0,   34,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1926,  -8350,    230,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {   2929,  -8350,   3874,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {   1693,  -8350,   2324,    0,    0,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {  -5768,    120,   1331,    0,   89,    0, 0x1F, 0xE5, { 0, 6, 0, 0 }, 0x13005BDC }, /* None */
    {  -4678,   1080, -19110,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -8997,  -7709,  -3761,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   8510,  -7709,  10665,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -9251,      0,  -4057,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   7755,    104,   2830,    0,  147,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   6934,    104,   3605,    0,  147,    0, 0x1F, 0xE0, { 0, 0, 0, 0 }, 0x13005BAC }, /* None */
    {   4812,  -1290,   1755,    0,    0,    0, 0x00, 0x09, { 0, 0, 0, 0 }, 0x13006490 }, /* None */
    {   4731,   1101,   5045,    0,    0,    0, 0x01, 0x00, { 10, 9, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {     16,   4576,   4458,    0,   11,    0, 0x01, 0x00, { 10, 15, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   -622,   4576,    704,    0,   11,    0, 0x01, 0x7A, { 172, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   1686,  -4360,   1575,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   2173,  -3370,   2805,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {    248,  -3370,   3079,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   3109,  -3370,   4054,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   1355,  -3370,   4574,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -467,  -4420,   4630,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   3833,  -4360,   4976,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   1077,  -4360,   5543,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -881,  -3010,   3021,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -9489,    151,   3740,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -5567,  -2702,   3802,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -4636,  -2599,   6486,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -1597,  -6754,   2958,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {    494,  -6897,   4510,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {    482,  -7970,   1946,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {   -722,  -5662,   5545,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -2775,  -4842,   4903,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -4777,  -1496,    995,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -6857,  -1459,   3322,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -2302,   1080, -19523,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {  -3311,  -5371,  -9807,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   -727,  -3090,   3273,    0,  281,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
    {   2349,  -2820,   2468,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
    {   2292,  -3870,   4734,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
    {   2456,  -3870,    311,    0,  300,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
    {  -5583,    151,   5570,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -5915,    151,   5897,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -6097,    151,   6164,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2023,    151,   6048,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1691,    151,   6375,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1509,    151,   6642,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2827,    558,   6079,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1932,    151,   5957,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -152,    151,   6018,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3635,    151,   5786,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    { -11930,      0, -17117,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  10681,      0,  11654,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   9627,  -5436,   -341,    0,  284,    0, 0x1F, 0x00, { 60, 7, 0, 16 }, 0x13000780 }, /* Warp Hole */
    {   9537,  -5436,   -751,    0,  284,    0, 0x1F, 0x00, { 60, 7, 0, 16 }, 0x13000780 }, /* Warp Hole */
    {   9627,  -5856,   -341,    0,  284,    0, 0x1F, 0x00, { 60, 7, 0, 16 }, 0x13000780 }, /* Warp Hole */
    {   9503,  -5826,   -773,    0,  284,    0, 0x1F, 0x00, { 60, 7, 0, 16 }, 0x13000780 }, /* Warp Hole */
    {  -4968,   1538, -13012,    0,  115,    0, 0x1F, 0x7A, { 1, 0, 0, 2 }, 0x13003E3C }, /* Star */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area1_warps[] = {
    {  10,   9,   2, 0x00, 0 },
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
    {   7,  29,   2, 0x0A, 0 },
    {   8,  15,   1, 0x00, 0 },
    { 243,   9,   9, 0x0A, 0 },
    {   9,  15,   1, 0x0F, 0 },
    {  15,  15,   1, 0x09, 0 },
    {  16,  15,   0, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x03064A98 */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x06A730)),
    /* 0x03064A98 */ TERRAIN(/*terrainData*/ 15_c15_area1_collision),
    /* 0x03064A98 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_34),
    /* 0x03064A98 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area2_objects[] = {
    {  -1284,   1267,   6873,    0,  182,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   6583,   2908, -13478,    0,  182,    0, 0x1F, 0x16, { 0, 1, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {   4630,   1409,  -6052,    0,    0,    0, 0x1F, 0x22, { 0, 0, 0, 0 }, 0x13000B0C }, /* Door */
    {   3677,   -119,   9853,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -5493,   -119,   3327,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   1036,  -2762,   -312,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 2 }, 0x1F00706C }, /* ai object */
    {   4609,   1469,  -7492,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {  -1297,    375,   5792,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area2_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    {   0,  14,   3, 0x0A, 0 },
    {   1,  27,  12, 0x0A, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  27,  12, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x03064AC0 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x06A610)),
    /* 0x03064AC0 */ TERRAIN(/*terrainData*/ 15_c15_area2_collision),
    /* 0x03064AC0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_26),
    /* 0x03064AC0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area3_objects[] = {
    {  -3775,   5115, -30929,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {   4319,   5058,  -1470,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -6347,   3182,  13440,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -1360,   7450,  -1706,    0,  331,    0, 0x1F, 0x89, { 0, 2, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   1467,   4622,    448,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {    824,   2312,   1499,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   1017,    360,   1026,    0,    0,    0, 0x1F, 0x7A, { 174, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -1110,   7216,  -2098,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2010,   5061,  -3390,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3792,   5061,   -576,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   1868,   5061,  -4982,    0,    0,    0, 0x1F, 0x00, { 0, 34, 0, 0 }, 0x1300720C }, /* None */
    {   1868,   5061,  -4982,    0,    0,    0, 0x1F, 0x00, { 3, 100, 1, 0 }, 0x004052F4 }, /* None */
    {  -1110,   7216,  -2098,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -1110,   7216,  -2098,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    576,   7150,  -4226,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {    576,   7150,  -4226,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   3895,   7216,  -3485,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3895,   7216,  -3485,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   4083,   7150,    459,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   4083,   7150,    459,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3185,   7150,   2129,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3185,   7150,   2129,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1874,   5661,  -4763,    0,    0,    0, 0x1F, 0x00, { 173, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {  -1621,   1669,   8667,  352,  161,    1, 0x1F, 0x5A, { 0, 1, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {  -1087,   1219,   6966,    0,    0,    0, 0x1F, 0x00, { 6, 232, 1, 0 }, 0x004052F4 }, /* None */
    {  -1358,   1609,   7560,    0,    0,    0, 0x1F, 0x7A, { 175, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   -753,   1609,   5127,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x1300720C }, /* None */
    {   -753,   1609,   5127,    0,    0,    0, 0x00, 0x00, { 3, 232, 1, 0 }, 0x004052F4 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 8 }, 0x1F00706C }, /* ai object */
    {   -235,   2269,   4067,    0,    0,    0, 0x1F, 0x00, { 1, 190, 60, 0 }, 0x004038C8 }, /* None */
    {     87,   4980,   1024,    0,    0,    0, 0x1F, 0xE5, { 0, 0, 0, 0 }, 0x13005BDC }, /* None */
    {    853,   3653,    969,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
    {   -527,   1403,   4992,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area3_warps[] = {
    {  10,   6,  14, 0x0D, 0 },
    { 240,   6,  14, 0x20, 0 },
    { 241,   6,  14, 0x21, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x03064BB0 */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x069F70)),
    /* 0x03064BB0 */ TERRAIN(/*terrainData*/ 15_c15_area3_collision),
    /* 0x03064BB0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03064BB0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area4_objects[] = {
    {     78,      0,  13170,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    136,      0,  14108,    0,    0,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    288,      0,  14109,    0,  180,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {     51,      0, -18432,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {    -24,      0,   9327,    0,    0,    0, 0x1F, 0x26, { 0, 6, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {    128,      0,   9327,    0,  180,    0, 0x1F, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 6, 0, 0 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    {   0,  15,   4, 0x00, 0 },
    {   1,  14,   3, 0x24, 0 },
    {   2,  14,   3, 0x23, 0 },
    {   3,  15,   4, 0x00, 0 },
    {   4,   8,   3, 0x0A, 0 },
    {   5,  29,   5, 0x04, 0 },
    {   6,  29,   5, 0x03, 0 },
    {   7,  15,   4, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x03064AE8 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x06A500)),
    /* 0x03064AE8 */ TERRAIN(/*terrainData*/ 15_c15_area4_collision),
    /* 0x03064AE8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_10),
    /* 0x03064AE8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area5_objects[] = {
    {  -3545,   -810,   -817,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -4986,  -1171,   -649,    0,   90,    0, 0x1F, 0x26, { 0, 2, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -4985,  -1171,   -798,    0,  270,    0, 0x1F, 0x26, { 0, 1, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {   2905,      0,   -231,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C7C }, /* PlaySound loop (birds) */
    {  -3362,  -1171,  -2378,    0,  178,    0, 0x1F, 0x26, { 0, 4, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -3400,  -1171,    960,    0,    0,    0, 0x1F, 0x26, { 0, 5, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1750,  -1171,    973,    0,  180,    0, 0x1F, 0x26, { 0, 6, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {  -1750,  -1171,  -2387,    0,    0,    0, 0x1F, 0x26, { 0, 7, 0, 0 }, 0x13000AFC }, /* Door (warping) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 3, 0, 2 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,  15,   5, 0x00, 0 },
    {   1,  14,   3, 0x03, 0 },
    {   2,  14,   3, 0x04, 0 },
    {   3,  25,   1, 0x00, 0 },
    {   4,  30,   7, 0x01, 0 },
    {   5,  33,   8, 0x04, 0 },
    {   6,  14,   6, 0x12, 0 },
    {   7,  16,   5, 0x11, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  26,   7, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x03064B10 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x06A3E0)),
    /* 0x03064B10 */ TERRAIN(/*terrainData*/ 15_c15_area5_collision),
    /* 0x03064B10 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_41),
    /* 0x03064B10 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area6_objects[] = {
    {  -4238,   -205,  -1108,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003CA4 }, /* PlaySound loop (sand) */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 130 }, 0x1F00706C }, /* ai object */
    {  -4149,  -1045,  -5372,    0,    0,    0, 0x1F, 0x00, { 200, 2, 3, 0 }, 0x1F001660 }, /* None */
    {  -4149,  -1045,  -5372,    0,    0,    0, 0x1F, 0x00, { 200, 4, 3, 0 }, 0x1F001660 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area6_warps[] = {
    {  10,   9,   6, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_15_c15_area6_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x03064B38 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x06A2C0)),
    /* 0x03064B38 */ TERRAIN(/*terrainData*/ 15_c15_area6_collision),
    /* 0x03064B38 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03064B38 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area7_objects[] = {
    {  -4257,      0,  -5581,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -4301,  -1143,  -6862,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003DA0 }, /* Boulder spawn (Hazy Maze Cave) */
    {  -4301,  -1143,  -6862,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {  -4301,  -1143,  -6862,    0,    0,    0, 0x1F, 0xD1, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -4301,  -1143,  -6862,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130052B4 }, /* Eyerok Boss */
    {  -4301,  -1143,  -6862,    0,    0,    0, 0x1F, 0x06, { 0, 0, 0, 0 }, 0x13002A48 }, /* Static object */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 6, 0, 130 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,   6,   1, 0x64, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x03064B60 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x06A1A0)),
    /* 0x03064B60 */ TERRAIN(/*terrainData*/ 15_c15_area7_collision),
    /* 0x03064B60 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_0),
    /* 0x03064B60 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area8_objects[] = {
    {    720,  -4008,     45,    0,  263,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F94 }, /* Warp (to level) */
    { -26880,     41,  22483,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  23885,     41, -22339,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -13611,     41,   1727,    0,    0,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -13611,     41,   1727,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2936,     41,  12470,    0,   89,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2936,     41,  12470,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   9693,     41,   2355,    0,    0,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   9693,     41,   2355,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3546,     41,  -9418,    0,   53,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3546,     41,  -9418,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -7022,     41,  -9383,    0,  326,    0, 0x1F, 0x00, { 0, 16, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -7022,     41,  -9383,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2822,   3437,   3885,    0,    0,    0, 0x1F, 0x00, { 5, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {   1683,   1644,  -2250,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -6042,  -4835,   1551,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -7287,  -4835,    720,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -6221,  -4835,  -1344,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -4363,  -4835,   -975,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -4300,  -4835,    516,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -2715,  -4374,    -91,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -2555,  -4152,   -404,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -1524,  -4366,    205,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {   -286,  -4366,     84,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {  -9435,  -1712,   5159,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    { -15020,  -1712,  -2266,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003158 }, /* Seaweed */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 40, 100, 0, 0 }, 0x1F001488 }, /* music mangler */
    {  -9572,      0,   4471,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {   8483,      0,   3993,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003C30 }, /* PlaySound loop (waterfall) */
    {   -200,   1230,  -2649,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {   2563,   3137,   -211,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {   1198,   1332,   2734,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {  -1335,      0,   5329,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1181,   1332,  -2643,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -277,   1332,   2609,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -7524,   1284,   -113,    0,    0,    0, 0x1F, 0x00, { 0, 17, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3755,   1222,  12272,    0,    0,    0, 0x1F, 0x80, { 0, 90, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   4127,   1026,  11595,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2565,   5852,  -3063,    0,    0,    0, 0x1F, 0x7A, { 4, 0, 0, 32 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 10 }, 0x1F00706C }, /* ai object */
    {   6567,  -1170,   4092,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
    {   6401,  -1170,  -2965,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
    {  -5505,  -3030,      0,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
    {     24, -32748,      5,    0,    0,    0, 0x1F, 0x00, { 14, 2, 205, 80 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area8_warps[] = {
    {  10,   9,   8, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x03064C78 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x069A10)),
    /* 0x03064C78 */ TERRAIN(/*terrainData*/ 15_c15_area8_collision),
    /* 0x03064C78 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_5),
    /* 0x03064C78 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area10_objects[] = {
    {     25,    313,  10155,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {  -3580,      0,  -3595,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   2211,  -1920,    247,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 2 }, 0x1F00706C }, /* ai object */
    {      0,   -600,      0,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {      0,  -1170,      0,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {      0,  -1770,      0,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {      0,  -2580,      0,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {    -23,     90,   3495,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {   2517,  -4607,  -2164,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2646,  -4607,  -2285,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2401,  -4607,   2448,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2431,  -4607,   2376,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2517,  -1476,  -2164,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2646,  -1476,  -2285,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2401,  -1476,   2448,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2431,  -1476,   2376,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2517,  -4607,  -2164,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2646,  -4607,  -2285,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2401,  -4607,   2448,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2431,  -4607,   2376,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2517,  -1476,  -2164,    0,    0,    0, 0x1F, 0x00, { 0, 18, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2646,  -1476,  -2285,    0,    0,    0, 0x1F, 0x00, { 0, 18, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2401,  -1476,   2448,    0,    0,    0, 0x1F, 0x00, { 0, 18, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2431,  -1476,   2376,    0,    0,    0, 0x1F, 0x00, { 0, 18, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    -78,  -4347,      1,    0,    0,    0, 0x1F, 0x00, { 177, 0, 1, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {  -2130,      0,   1830,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   2130,      0,   2190,    0,    0,    0, 0x1F, 0x69, { 0, 0, 0, 0 }, 0x13005468 }, /* Skeeter */
    {   1783,  -1530,    459,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {  -1651,  -1530,    182,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300213C }, /* Group of 20 fish */
    {   1779,   -630,  -1274,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13002338 }, /* Sushi the shark */
    {  -1651,  -3510,    182,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300213C }, /* Group of 20 fish */
    {   1709,  -3510,      2,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300213C }, /* Group of 20 fish */
    {   1169,  -1980,   1232,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {   1179,  -2370,  -1380,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {  -1007,  -1830,   1959,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {   1654,  -1830,   2415,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {   1205,  -1740,  -1801,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
    {   -815,  -3870,   1291,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area10_warps[] = {
    {  10,   9,  10, 0x00, 0 },
    { 240,   6,   1, 0x27, 0 },
    { 241,   6,   1, 0x28, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x03064B88 */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x06A090)),
    /* 0x03064B88 */ TERRAIN(/*terrainData*/ 15_c15_area10_collision),
    /* 0x03064B88 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_60),
    /* 0x03064B88 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area11_objects[] = {
    {   2450,    282,    -17,    0,  270,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -4315,   -660,   1644,  342,   93,   42, 0x1F, 0x55, { 0, 0, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {      0,    480,      0,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -2917,     90,    -19,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -4858,   -480,    202,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -4460,   -480,   -836,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -5877,   -480,   -210,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -5725,  -1260,  -1054,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -5809,  -1890,  -1672,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -5279,  -1890,  -1216,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -6266,  -1890,   -907,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -7080,  -1890,  -1416,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -7678,   -870,  -3493,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -5709,  -1230,  -4590,   36,  287,  351, 0x1F, 0x55, { 0, 0, 0, 0 }, 0x13004F40 }, /* Unagi the eel (swimming) */
    {  -7541,   -870,   3831,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -6971,    120,   3726,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -7512,    660,   4191,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -9551,   2460,  10829,    0,    0,    0, 0x1F, 0x7A, { 3, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -8073,  -1710,    174,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -8912,  -1710,    578,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    { -12787,  -2100,    939,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    { -10356,  -2220,    364,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -4983,   -408,   -273,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x1F001570 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 10 }, 0x1F00706C }, /* ai object */
    { -13870,   1980,  14598,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   4930,    518,  -6612,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {  -7459,    930,   4508,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area11_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x03064BD8 */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x069E60)),
    /* 0x03064BD8 */ TERRAIN(/*terrainData*/ 15_c15_area11_collision),
    /* 0x03064BD8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_120),
    /* 0x03064BD8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area12_objects[] = {
    {     -5,   1000,    -44,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -217,  -1333,   1939,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -254,  -1222,   4548,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -174,  -1657,   6508,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    134,   -720,   1393,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300215C }, /* Group of fish */
    {     39,  -1140,   3039,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300214C }, /* Group of 5 fish */
    {    322,   -540,   1054,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {   -216,   -780,   6476,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {    240,  -1140,   6133,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {   -865,      0,   7957,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -101,  -1657,   8698,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    -83,  -3006,  11525,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    413,   -101,   9385,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    288,   1756,  14639,    0,    0,    0, 0x1F, 0x7A, { 6, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   -887,  -1486,    978,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -925,  -1550,   6772,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1112,  -3006,  10996,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -985,      0,  13116,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1447,   1576,  15543,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2035,  -5640,  21255,    0,  180,    0, 0x1F, 0x7A, { 7, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 7, 0, 0 }, 0x1F00706C }, /* ai object */
    {     24,   -907,   2976,    0,  284,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13002338 }, /* Sushi the shark */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area12_warps[] = {
    {  10,  10,   1, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x03064C28 */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x069C40)),
    /* 0x03064C28 */ TERRAIN(/*terrainData*/ 15_c15_area12_collision),
    /* 0x03064C28 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_120),
    /* 0x03064C28 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_15_c15_area13_objects[] = {
    {      0,   1000,  -2500,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    569,  -1270,  15514,    0,  270,    0, 0x1F, 0x40, { 0, 0, 0, 0 }, 0x13007F04 }, /* None */
    {   2704,   -150,  14542,    0,    0,    0, 0x1F, 0x3C, { 0, 0, 0, 0 }, 0x13007F34 }, /* None */
    {   -243,   -150,  13907,    0,    0,    0, 0x1F, 0x3C, { 0, 0, 0, 0 }, 0x13007F34 }, /* None */
    {  -2465,   -150,  16659,    0,    0,    0, 0x1F, 0x3C, { 0, 0, 0, 0 }, 0x13007F34 }, /* None */
    {   -160,   -150,  17371,    0,    0,    0, 0x1F, 0x3C, { 0, 0, 0, 0 }, 0x13007F34 }, /* None */
    {   1898,   -150,  17223,    0,    0,    0, 0x1F, 0x3C, { 0, 0, 0, 0 }, 0x13007F34 }, /* None */
    {  -2135,   -150,  14257,    0,    0,    0, 0x1F, 0x3C, { 0, 0, 0, 0 }, 0x13007F34 }, /* None */
    {   2198,    600,  15530,    0,    0,    0, 0x1F, 0x7A, { 182, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {    335,  -7604,  20348,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300213C }, /* Group of 20 fish */
    {    122,  -2050,  15463,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13002338 }, /* Sushi the shark */
    {   2074,  -2137,  17216,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {  -2630,  -2137,  13657,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {   1149,  -7327,  18947,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {    -38,  -5797,  20079,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130021E4 }, /* Chirp Chirp (In Water Levels only) */
    {  -2900,  -4027,  14641,    0,   90,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {  -2443,  -2596,  15034,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300214C }, /* Group of 5 fish */
    {  -3466,  -4027,  15799,    0,   90,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {  -2908,  -4027,  16953,    0,   90,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {   3099,  -4027,  16623,    0,  270,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {   2902,  -4027,  15052,    0,  270,    0, 0x1F, 0x58, { 0, 0, 0, 0 }, 0x13005440 }, /* Clam Shell */
    {  -2900,  -4027,  14641,    0,    0,    0, 0x1F, 0xBE, { 0, 0, 0, 0 }, 0x13000708 }, /* Koopa Shell */
    {      0,   -930,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300214C }, /* Group of 5 fish */
    {      0,  -1920,   9650,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300213C }, /* Group of 20 fish */
    {   2369,  -2596,  14947,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1300214C }, /* Group of 5 fish */
    {      0,  -2188,  27567,    0,    0,    0, 0x1F, 0x7A, { 185, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -2143,  -2488,  25639,    0,   90,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {   1083,  -2728,  27323,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {  -1489,  -2728,  23727,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   -900,  -2488,  23727,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {      0,  -4900,  20532,    0,   90,    0, 0x1F, 0xE0, { 0, 0, 0, 0 }, 0x13005BAC }, /* None */
    {    668,  -4900,  19327,    0,   90,    0, 0x1F, 0xE0, { 0, 0, 0, 0 }, 0x13005BAC }, /* None */
    {  -1001,  -4900,  21516,    0,   90,    0, 0x1F, 0xE0, { 0, 0, 0, 0 }, 0x13005BAC }, /* None */
    {      0,  -1892,   2865,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {      0,  -2312,  11409,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -2824,  -1652,  15567,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   1583,  -2072,  13674,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   2652,  -1082,  16483,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -1754,  -1082,  16936,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {  -1968,  -1322,  14150,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {      0,  -6052,  17485,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {      0,  -6352,  16628,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -907,  -6592,  20566,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   1003,  -6592,  19313,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -810,  -5992,  19559,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -556,  -5812,  21199,    0,    0,    0, 0x1F, 0xB3, { 0, 0, 0, 0 }, 0x130037EC }, /* Spikey Bowser bomb */
    {   -978,  -4831,  23774,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {   1535,  -4831,  24035,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {   1135,  -4831,  25553,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {  -1125,  -4831,  27075,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {   1745,  -4831,  27450,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {   -669,  -4831,  25913,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {    256,  -4831,  26864,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {  -1382,  -4831,  24998,    0,    0,    0, 0x1F, 0x04, { 0, 0, 0, 0 }, 0x13006B98 }, /* None */
    {      0,      0,  -2500,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {     85,  -2596,    745,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,  -1892,   2865,    0,    0,    0, 0x1F, 0x00, { 0, 18, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2576,  -4027,  15669,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2973,  -4027,  15796,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,  12935,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,  18002,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3487,      0,  15591,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3487,      0,  15591,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,  -5861,  21484,    0,    0,    0, 0x1F, 0x00, { 0, 18, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {     -8,  -4921,  25558,    0,    0,    0, 0x1F, 0x00, { 0, 18, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    391,  -8100,  20513,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   1448,  -4824,  21503,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -1462,  -4824,  19141,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   2173,  -4794,  22144,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -2086,  -4794,  18728,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {      0,  -4494,  18712,    0,    0,    0, 0x1F, 0x00, { 184, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {  -3466,  -4027,  15799,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2902,  -4027,  15052,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2769,    870,  13141,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   2667,    870,  17763,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2921,    870,  13202,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3381,    870,  17464,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3721,   -131,    -24,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2528,   1680,  15418,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -629,    560,  15455,    0,    0,    0, 0x1F, 0x00, { 183, 0, 1, 0 }, 0x13003EE4 }, /* Star (Bowser Red Coins) */
    {   1141,  -4501,  26390,    0,    0,    0, 0x1F, 0xDC, { 0, 4, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {    485,  -4321,  24799,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {      0,   1000,  13183,    0,    0,    0, 0x1F, 0x00, { 0, 11, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,  -3794,  20532,    0,    0,    0, 0x1F, 0x00, { 0, 12, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 3, 0, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_15_c15_area13_warps[] = {
    {  10,  24,   1, 0x0A, 0 },
    {  11,  24,   1, 0x0B, 0 },
    {  12,  24,   1, 0x0C, 0 },
    { 243,  15,  13, 0x0B, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x03064C00 */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x069D50)),
    /* 0x03064C00 */ TERRAIN(/*terrainData*/ 15_c15_area13_collision),
    /* 0x03064C00 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_73),
    /* 0x03064C00 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_WATER),
    END_AREA(),
};

