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

#include "levels/22_C7/header.h"


/*
 * B3313 level script for LETHAL LAVA LAND (course id 22).
 *
 * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;
 * B3313 encodes jump/area/terrain targets as a segment byte plus a
 * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()
 * forms. Model loads and inline objects are emitted as tables; each
 * object keeps its model ID and raw behavior ROM address.
 */

// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----
static const B3313ModelDef b3313_lvl_22_c7_models[] = {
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
    {   67, 0x22,  0, 0xFF, 0x12000C10 },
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
    {  100, 0x22,  0, 0xFF, 0x0D0000DC },
    {  101, 0x22,  0, 0xFF, 0x0D000394 },
    {  102, 0x22,  0, 0xFF, 0x0D00001C },
    {  103, 0x22,  0, 0xFF, 0x0D000000 },
    {  104, 0x22,  0, 0xFF, 0x0D000230 },
    {  206, 0x22,  0, 0xFF, 0x0D0001A0 },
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
    {   22, 0x22,  0, 0xFF, 0x16000388 },
    {   23, 0x22,  0, 0xFF, 0x16000FE8 },
    {   24, 0x22,  0, 0xFF, 0x16001000 },
    {   25, 0x22,  0, 0xFF, 0x16001018 },
    {   27, 0x22,  0, 0xFF, 0x16001048 },
    {   31, 0x22,  0, 0xFF, 0x160005F8 },
    {   32, 0x22,  0, 0xFF, 0x1600068C },
    {   34, 0x22,  0, 0xFF, 0x160007B4 },
    {   35, 0x22,  0, 0xFF, 0x16000868 },
    {   36, 0x22,  0, 0xFF, 0x1600091C },
    {   37, 0x22,  0, 0xFF, 0x160009D0 },
    {   38, 0x22,  0, 0xFF, 0x160003A8 },
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area0_objects[] = {
    {      0,   1000,      0,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    284,   2318,  -1297,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {     59,   2303,   -961,    0,    0,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {  -3316,  -1686,  -6146,    0,    0,    0, 0x1F, 0x80, { 0, 100, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   2437,    426, -16239,    0,  180,    0, 0x1F, 0xCF, { 0, 0, 0, 0 }, 0x130014AC }, /* Floor Switch (hidden objects) */
    {   2664,      0, -12129,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -12317,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -12505,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -12687,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -12869,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -13018,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -13179,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -13369,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -14560,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -14741,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -14914,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -15089,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -15272,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -15472,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2664,      0, -15664,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   1097,    865,  -5538,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {    992,    262,  -7048,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   -606,    730, -11428,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -3319,  -1672, -10745,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   3033,  -1672,  -9430,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   1073,    865,  -5605,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2647,    357, -10115,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3085,  -1672,  -8391,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3262,  -1672,  -7842,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    -95,   7688,  -9286,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -2620,  -1672, -12288,    0,    0,    0, 0x1F, 0x8C, { 0, 0, 0, 0 }, 0x13002568 }, /* Blue Coins Switch */
    {  -2290,  -1672, -12268,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -1901,  -1672, -12268,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {  -1433,  -1672, -12268,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {   -869,  -1672, -12268,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {   -361,  -1672, -12268,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {    295,  -1672, -12268,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {   1008,  -1672, -12268,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {   1709,  -1672, -12268,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {   2351,  -1672, -12268,    0,    0,    0, 0x1F, 0x76, { 0, 0, 0, 0 }, 0x13002588 }, /* Coin (Blue) */
    {   -107,   2286,  -8765,    0,    0,    0, 0x1F, 0x00, { 230, 0, 0, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {   2863,    516, -16048,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   3080,  -1560, -12320,    0,    0,    0, 0x1F, 0x00, { 0, 13, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {   -151,   7470,  -9866,    0,  180,    0, 0x1F, 0x00, { 0, 14, 0, 0 }, 0x13002F60 }, /* Warp 12128 */
    {  -1694,   1356, -10945,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   -727,   2526,  -9889,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {   -163,   7176, -10240,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {    -13,     96,  -2314,  180,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 4, 10 }, 0x1F00706C }, /* ai object */
    {   2863,    516, -16048,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1694,   1356, -10945,    0,  180,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -727,   2526,  -9889,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -163,   7176, -10240,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    -13,     96,  -2314,  180,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {     14, -24556,    -80,    0,    0,    0, 0x1F, 0x00, { 14, 0, 242, 16 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area0_warps[] = {
    {  10,  24,   1, 0x0A, 0 },
    {  11,  24,   1, 0x0C, 0 },
    {  12,  24,   1, 0x0B, 0 },
    {   0,  24,   2, 0x0A, 0 },
    {  13,  22,   0, 0x0E, 0 },
    {  14,  24,   1, 0x0D, 0 },
    { 240,  26,   9, 0x10, 0 },
    { 241,  26,   9, 0x11, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_1[] = {
    /* 0x021811CC */ AREA(/*index*/ 0, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x185AC0)),
    /* 0x021811CC */ TERRAIN(/*terrainData*/ 22_c7_area0_collision),
    /* 0x021811CC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_6),
    /* 0x021811CC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area1_objects[] = {
    {  -6639,    804,  16995,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 8 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -6636,    804,  16995,    0,  271,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -7394,   3972,  -9768,    0,    0,    0, 0x1F, 0x00, { 20, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -3531,   4610, -10008,    0,   90,    0, 0x1F, 0x7A, { 1, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {  -9158,    776,  -1403,    0,    0,    0, 0x1F, 0x00, { 2, 0, 0, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  -5149,     90,  -1801,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4630,    337,   1893,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    { -10427,    741,  -1564,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1166,   1388,   1184,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1612,   3972,  -1622,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    468,     65,   4151,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -6173,     60,   1922,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -9456,   1050,   7647,    0,    0,    0, 0x1F, 0x89, { 0, 1, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   -356,   3973,  -2686,    0,  180,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -358,   3973,  -3778,    0,  180,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -317,   3972,  -5084,    0,  177,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -364,   3974,  -2259,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x13001650 }, /* Jumping Box */
    {  -4764,    337,   8423,    0,  182,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -6645,    565,   -937,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -7201,    565,  -1600,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -6956,    565,  -1787,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -8896,    507,   3483,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3384,    337,  11415,    0,  194,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -10979,   1191,  -1105,    0,    0,    0, 0x1F, 0x89, { 0, 0, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -6166,      0,   1920,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001E30 }, /* Floating wood bridge (LLL) */
    {    478,      0,   4218,    0,   88,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {  -6201,      0,    684,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001E30 }, /* Floating wood bridge (LLL) */
    {  -5158,      0,  -1791,    0,   88,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001E30 }, /* Floating wood bridge (LLL) */
    {  -8144,    741,  -1723,    0,    0,    0, 0x1F, 0x57, { 0, 0, 0, 0 }, 0x13003660 }, /* Big Bully Boss */
    {  -9447,      0,  -1922,    0,    0,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13001D40 }, /* Sinking Lava Rock Block */
    {  -3747,    204,  13144,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {    726,   3333,    776,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   -716,   3973,  -3168,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -4113,    204,  13475,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -7826,      0,  15490,    0,  270,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  -9246,      0,  14751,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {    358,   1667,   2277,    0,  182,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    396,   3333,    258,    0,  182,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -12066,    676,  13634,    0,   90,    0, 0x1F, 0x7A, { 8, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  -7665,      0,   1320,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001E30 }, /* Floating wood bridge (LLL) */
    { -10313,      0,  11160,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  -8405,      0,   9992,    0,  270,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  -9287,    638,  10174,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -11936,    499,   8281,    0,    0,    0, 0x1F, 0x3A, { 0, 1, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    { -11936,    499,   8281,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -11409,    499,   7875,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -8896,    507,   3483,    0,    0,    0, 0x1F, 0xD7, { 0, 2, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   1179,   3783,   -488,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -3089,      0,   9341,    0,    3,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -3224,      0,   2900,    0,   84,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -6860,      0,   1452,    0,  348,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -9384,      0,  15002,    0,  315,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -4930,      0,   6425,    0,  348,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -6673,      0,  13604,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  -4373,      0,  12310,    0,   26,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -2898,      0,   6416,    0,   84,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -4628,      0,   1199,    0,   84,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -3724,      0,   7808,    0,  350,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   -430,      0,   5150,    0,   46,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {    668,   4240,  -7824,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -8914,    507,   3494,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -7916,    407,  13633,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -9235,    407,  13599,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -3695,    204,  13544,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 4, 10 }, 0x1F00706C }, /* ai object */
    {      6, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 1, 86, 32 }, 0x00401700 }, /* None */
    {    100, -32748,     10,    0,    0,    1, 0x1F, 0x00, { 14, 2, 13, 96 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area1_warps[] = {
    {  10,   9,   1, 0x0A, 0 },
    {   1,  33,   2, 0x0A, 0 },
    {  11,  22,   3, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_22_c7_area1_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_2[] = {
    /* 0x02180F8C */ AREA(/*index*/ 1, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x1869D0)),
    /* 0x02180F8C */ TERRAIN(/*terrainData*/ 22_c7_area1_collision),
    /* 0x02180F8C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_6),
    /* 0x02180F8C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area2_objects[] = {
    {  -7728,    960,   2814,    0,  109,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   8731,    897,  -2652,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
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
    {   3755,   1446,  18885,    0,  247,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13002F64 }, /* Warp (Mario Start 2) */
    {  -5272,   1478,  17052,    0,   95,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x1300075C }, /* Warp (Fading) */
    {  -5283,   1446,  17116,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x007F8130 }, /* None */
    {  30809,   1047,  25301,    0,   91,    0, 0x1F, 0x00, { 0, 3, 0, 0 }, 0x007F8130 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 2 }, 0x1F00706C }, /* ai object */
    {  -5283,   1446,  17116,    0,    0,    0, 0x1F, 0x00, { 200, 4, 3, 0 }, 0x1F001660 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area2_warps[] = {
    {  10,   9,   2, 0x00, 0 },
    {   0,  22,   2, 0x00, 0 },
    {   1,  22,   2, 0x00, 0 },
    {   2,  22,   2, 0x00, 0 },
    {   3,  14,   3, 0x0A, 0 },
    {   4,   8,   3, 0x01, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_3[] = {
    /* 0x02181038 */ AREA(/*index*/ 2, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x186580)),
    /* 0x02181038 */ TERRAIN(/*terrainData*/ 22_c7_area2_collision),
    /* 0x02181038 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_74),
    /* 0x02181038 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area3_objects[] = {
    {  -6639,    804,  16995,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -6636,    804,  16995,    0,  271,    0, 0x1F, 0x00, { 0, 1, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   6959,   3972,   2807,    0,    0,    0, 0x1F, 0x00, { 20, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   8919,   5150,  10112,    0,   90,    0, 0x1F, 0x7A, { 3, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {  -6517,   1667,  11661,    0,  177,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -6720,    688,   8336,    0,  182,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -12112,    507,   3310,    0,  181,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -6915,    337,    712,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -8502,    337,   -500,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -7723,    337,  -1855,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -8819,    507,   3510,    0,    0,    0, 0x1F, 0x00, { 0, 19, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3384,    337,  11415,    0,  194,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -101,    837,   5756,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {     78,    837,   9813,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {    211,   3730,  10210,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -10666,    436,  12612,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -13739,      0,   9149,    0,  270,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  -8755,      0,   9352,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    { -12185,    507,   4197,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -12151,    507,   2818,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   6946,   3612,   2865,    0,    0,    0, 0x1F, 0x00, { 20, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   6946,    852,   2865,    0,    0,    0, 0x1F, 0x00, { 20, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -6542,   1667,  12137,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -5087,   1988,  11644,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4121,   2310,  11631,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4141,   2631,  10691,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5085,   2953,  10749,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -11718,    717,   4637,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -7340,    897,   7590,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -5909,   2117,  12482,    0,    0,    0, 0x1F, 0x89, { 0, 6, 0, 0 }, 0x13002250 }, /* [!] Box */
    { -11202,    741,   9211,    0,  357,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -6747,    322,   4588,    0,  177,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -6720,    688,   8336,    0,  182,    0, 0x1F, 0x77, { 0, 2, 0, 0 }, 0x00410000 }, /* None */
    {    -49,    837,   7645,    0,  270,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 1, 0, 8 }, 0x1F00706C }, /* ai object */
    {     99, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 1, 188, 128 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area3_warps[] = {
    {  10,   9,   1, 0x0A, 0 },
    {   1,  33,   2, 0x0A, 0 },
    {  11,  22,   3, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- instant warps (0x28 INSTANT_WARP) ----
static const B3313InstantWarp b3313_22_c7_area3_instant_warps[] = {
    {   0,   0,      0,      0,      0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_4[] = {
    /* 0x0218100C */ AREA(/*index*/ 3, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x1866A0)),
    /* 0x0218100C */ TERRAIN(/*terrainData*/ 22_c7_area3_collision),
    /* 0x0218100C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_6),
    /* 0x0218100C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area4_objects[] = {
    { -13799,   1114,   3227,    0,   90,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    { -12852,    400,   3940,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -12809,    400,   2508,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -4903,   3902,   3101,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -8539,   1450,   1302,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    { -11457,    400,   3170,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -584,   4748,   1083,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -4927,   3069,    986,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2820,   5135,   1612,    0,    0,    0, 0x1F, 0x89, { 0, 13, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -4762,   4262,   2574,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    { -10173,   1450,    -90,    0,    0,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    { -11304,    400,   3258,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -8585,   1311,  -2332,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   2874,   4748,   -119,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   2844,   4748,   3145,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    {   1800,   4748,   1557,    0,    0,    0, 0x1F, 0xC0, { 0, 0, 0, 0 }, 0x1300472C }, /* Goomba */
    { -12755,    150,   1532,    0,    1,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  -7963,    758,   2855,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    { -12819,      0,   4842,    0,   49,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    { -12812,      0,   1087,    0,  310,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    { -13794,    258,   1171,    0,   90,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -13810,    258,   5155,    0,   90,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 4, 10 }, 0x1F00706C }, /* ai object */
    {   -199,   4748,   3352,    0,  271,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   -205,   4748,   -247,    0,  271,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   -276,   4748,   1493,    0,  271,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -6581,   2166,   1313,    0,  271,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area4_warps[] = {
    {  10,   9,   4, 0x00, 0 },
    {   0,  22,   4, 0x00, 0 },
    {   1,  11,   7, 0x01, 0 },
    {   2,  11,   7, 0x02, 0 },
    {   3,  22,   2, 0x01, 0 },
    {   4,  22,   2, 0x0A, 0 },
    { 240,  24,   3, 0x29, 0 },
    { 241,  24,   3, 0x2A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_5[] = {
    /* 0x02180FB8 */ AREA(/*index*/ 4, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x1868C0)),
    /* 0x02180FB8 */ TERRAIN(/*terrainData*/ 22_c7_area4_collision),
    /* 0x02180FB8 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_6),
    /* 0x02180FB8 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area5_objects[] = {
    {   3756,   1542,  10282,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    251,   1419,   7641,    0,    0,    0, 0x1F, 0x38, { 0, 0, 0, 0 }, 0x130038D0 }, /* Bascule Bridge */
    {   2417,   1129,   4222,    0,    0,    0, 0x1F, 0x3E, { 0, 0, 0, 0 }, 0x13001E6C }, /* Rotating platform (stops and produces fire if stepped on) (LLL) */
    {   4162,    954,   5767,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   4163,    954,   6538,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   2105,   1482,   7688,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   5193,   1129,   5018,    0,  270,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   2805,   1343,   9019,    0,  272,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   1575,   1343,   8497,    0,   95,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   3267,    954,   6429,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   2497,   1656,  -1381,    0,    0,    0, 0x1F, 0x7A, { 88, 0, 1, 2 }, 0x13003E3C }, /* Star */
    {  -3442,   1129,   7474,    0,    2,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   -699,   1124,   2358,    0,  269,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13001D14 }, /* Y-rotation (LLL hexagonal platform) */
    {   -723,   1438,   2374,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {  -3627,   1242,   8155,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3233,   1242,   8155,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3253,   1242,   7766,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3254,   1242,   7283,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3263,   1242,   6741,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3652,   1242,   6747,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3643,   1242,   7286,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3635,   1242,   7765,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   4684,   1182,   5000,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   5613,   1182,   4996,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -755,   1439,   4759,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   -753,   1439,   3939,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   -865,   1114,   6157,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001E30 }, /* Floating wood bridge (LLL) */
    {    712,   1129,    997,    0,  269,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   6515,   1284,   2582,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   7095,   1284,   3474,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   7329,   1284,   4319,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   6413,   1439,    839,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13007BB4 }, /* None */
    {   7690,   1439,    800,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13007BB4 }, /* None */
    {   7072,   1439,   1523,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13007BB4 }, /* None */
    {   2425,   1279,   4186,    0,    0,    0, 0x1F, 0x00, { 30, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   3600,   1279,   7704,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  -1035,   1439,   7450,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {   2487,   1439,   -265,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13000C28 }, /* Tumbling platform group (Whomp's Fortress) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 1, 1, 4, 10 }, 0x1F00706C }, /* ai object */
    {   7074,   1769,   1307,    0,   90,    0, 0x1F, 0x00, { 89, 0, 123, 180 }, 0x1F001898 }, /* TOP star spawn bhv killed */
    {      8, -32748,     60,    0,    0,    0, 0x1F, 0x00, { 14, 0, 227, 160 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area5_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,  22,   5, 0x00, 0 },
    {   1,  24,   2, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_6[] = {
    /* 0x02180FE0 */ AREA(/*index*/ 5, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x1867B0)),
    /* 0x02180FE0 */ TERRAIN(/*terrainData*/ 22_c7_area5_collision),
    /* 0x02180FE0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_6),
    /* 0x02180FE0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area6_objects[] = {
    {  -3030,    889, -15090,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -4629,    679, -13055,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {    778,   1446,   7415,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -5086,    949,  -2568,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {   3178,    286,  -7272,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {  -1149,    256,    146,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {  -3463,    466,   2847,    0,    0,    0, 0x1F, 0x78, { 0, 0, 0, 0 }, 0x13004EF8 }, /* Recovery Heart */
    {   1161,    -25,  -3994,    0,    0,    0, 0x1F, 0x40, { 0, 0, 0, 0 }, 0x13001EC4 }, /* Slow and minimal up-down movement (LLL) */
    {   1025,    -25,   -938,    0,    0,    0, 0x1F, 0x40, { 0, 0, 0, 0 }, 0x13001EC4 }, /* Slow and minimal up-down movement (LLL) */
    {  -1032,      0,  -4378,    0,    0,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {  -1018,      0,  -7081,    0,    0,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {  -3467,      0,   4646,    0,    0,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {  -3410,      0,   1306,    0,    0,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {  -2551,    717,   7432,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    453,    952,   6545,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2792,   1322,   6567,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1167,      0,   1672,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -1006,      0,   4514,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -3329,    -25,  -3814,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   5105,   2898,   1770,    0,    0,    0, 0x1F, 0x7A, { 5, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {   5125,   1897,   4385,    0,  180,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1485,    496,  -7823,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {    568,    496,  -7280,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   1235,    496,  -6672,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -3274,    171,   -703,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -3738,    171,  -1105,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   1212,    496,  -7289,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1139,    607,   -873,    0,  180,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1442,    772,   6333,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   4866,   1440,   6593,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   5078,   1567,   4502,    0,  269,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   -789,    690,   -677,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -4814,    690,  -2883,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {   2045,    690,  -7404,    0,    0,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -1810,    289, -12883,    0,   90,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3043,    289, -16154,    0,    0,    0, 0x1F, 0x00, { 10, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -3035,    289, -15031,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -3311,    289, -16177,    0,    0,    0, 0x1F, 0x00, { 10, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -2768,    289, -16220,    0,    0,    0, 0x1F, 0x00, { 10, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {  -3046,    589, -16124,    0,    0,    0, 0x1F, 0x00, { 10, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 4, 10 }, 0x1F00706C }, /* ai object */
    {  -1139,    407,   -873,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1139,    407,   -873,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {    886,    289, -10743,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {    886,    289, -10743,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -5068,    135,  -1101,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -5068,    135,  -1101,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3618,    135,  -2589,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3618,    135,  -2589,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -4711,    289, -12558,    0,    0,    0, 0x1F, 0x97, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -4711,    289, -12558,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13003F1C }, /* Secret numbers (touch 5 to get a star) */
    {  -4204,    546, -12757,    0,    0,    0, 0x1F, 0x00, { 62, 0, 1, 0 }, 0x13003EFC }, /* Star (Secrets) */
    {     74, -32748,     10,    0,    0,    0, 0x1F, 0x00, { 14, 0, 208, 48 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area6_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    {   0,  22,   6, 0x00, 0 },
    {   1,  22,   7, 0x0A, 0 },
    {   2,  22,   6, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_7[] = {
    /* 0x02181060 */ AREA(/*index*/ 6, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x186470)),
    /* 0x02181060 */ TERRAIN(/*terrainData*/ 22_c7_area6_collision),
    /* 0x02181060 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_3),
    /* 0x02181060 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area7_objects[] = {
    {   6585,  -3290,   1235,    0,  270,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   7783,  -3800,   1189,    0,  276,    0, 0x1F, 0x00, { 30, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   3744,   1590,   3103,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   5885,  -3900,  -2300,    0,  270,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   3701,  -3900,  -2300,    0,  270,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   1788,  -3900,  -2300,    0,  270,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   -795,   -900,  -2300,    0,  270,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -2866,   -900,  -2300,    0,  270,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -3700,   -900,   -191,    0,  269,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -4413,   3100,   4756,    0,  270,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -3465,   3100,   5470,    0,  270,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -2757,   3100,   4646,    0,  270,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   5248,  -3800,   2753,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2560,  -3800,   1708,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4208,  -3800,   -477,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -1945,   -800,  -4195,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -5328,   -800,   -833,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -6688,   3200,   2939,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4029,   1200,   5812,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4048,  -3800,   1481,    0,  106,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -5621,   3200,   2420,    0,   36,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {    600,   2085,   5761,    0,  270,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -7247,   3800,  -3171,    0,  146,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -5794,   3800,  -4769,    0,  136,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4044,  -3800,   1497,    0,  136,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3966,   1200,   5772,    0,  136,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1550,   -800,   -393,    0,  136,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -4523,   -800,  -3644,    0,  136,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -6494,   3200,   3032,    0,  136,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1330,  -3800,  -1101,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   1311,  -3800,  -3313,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   3399,  -3800,    346,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   5242,  -3800,   2008,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -2183,   3200,   6698,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -5881,   3200,   3761,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -4862,   -800,  -2686,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   -552,  -2300,   1480,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   2850,  -1335,   3892,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   5141,   -700,   3911,    0,   90,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   4111,      0,   3901,    0,   90,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1415,   4210,  -6243,    0,    0,    0, 0x1F, 0x7A, { 6, 0, 0, 2 }, 0x13003E3C }, /* Star */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 4, 10 }, 0x1F00706C }, /* ai object */
    {   3886,  -3800,  -3782,    0,   23,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {    420,  -2600,  -5814,    0,   23,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {  -6825,   3200,   2198,    0,   23,    0, 0x1F, 0x00, { 6, 0, 0, 0 }, 0x1F007000 }, /* None */
    {   2335,  -3800,    158,    0,  106,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   2501,  -3800,  -4734,    0,   42,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   -757,   -800,  -3709,    0,   42,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {    750,  -1700,   2130,    0,  154,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {    299,  -1100,   3604,    0,  154,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -1080,   -800,   -702,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   3176,  -3800,   2794,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {    190,   2354,   6104,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {  -7474,   3940,  -1465,    0,   39,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   -336,  -2300,   1606,    0,    0,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {  -2086,   -800,   -687,    0,    0,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {   2474,   1200,   5833,    0,    0,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {  -4382,   3800,  -5906,    0,    0,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {     66, -24556,    -20,    0,    0,    0, 0x1F, 0x00, { 14, 0, 131, 128 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area7_warps[] = {
    {  10,   9,   7, 0x00, 0 },
    {   0,  22,   7, 0x00, 0 },
    {   1,  22,   6, 0x02, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_8[] = {
    /* 0x02181088 */ AREA(/*index*/ 7, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x186350)),
    /* 0x02181088 */ TERRAIN(/*terrainData*/ 22_c7_area7_collision),
    /* 0x02181088 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_3),
    /* 0x02181088 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area8_objects[] = {
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  -4394,    536,   -339,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {  -4090,    536,    480,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {  -4572,    536,   1239,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {  -3186,    686,   4878,    0,    0,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {  -2897,    506,   6857,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {  -2667,    416,   7939,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {  -2638,    307,   9056,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {  -2669,     97,  10255,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   1796,    556,  12280,    0,  270,    0, 0x1F, 0x80, { 0, 0, 0, 0 }, 0x130004A8 }, /* Open cannon (grouped object) */
    {   1785,    511,  11812,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2034,    612,  11748,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2274,    718,  11727,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2469,    826,  11954,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2583,   1105,  12225,    0,    0,    0, 0x1F, 0x81, { 0, 0, 0, 0 }, 0x130014BC }, /* Hidden object (param2 = object#) */
    {   2575,   1540,  12238,    0,    0,    0, 0x1F, 0x00, { 93, 0, 1, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {  -1673,    176,  12280,    0,    0,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13001D40 }, /* Sinking Lava Rock Block */
    {   -810,    176,  12280,    0,    0,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13001D40 }, /* Sinking Lava Rock Block */
    {  -1226,    176,  12280,    0,    0,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13001D40 }, /* Sinking Lava Rock Block */
    {   -384,    176,  12280,    0,    0,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13001D40 }, /* Sinking Lava Rock Block */
    {    479,    176,  12280,    0,    0,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13001D40 }, /* Sinking Lava Rock Block */
    {     63,    176,  12280,    0,    0,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13001D40 }, /* Sinking Lava Rock Block */
    {    914,    176,  12280,    0,    0,    0, 0x1F, 0x37, { 0, 0, 0, 0 }, 0x13001D40 }, /* Sinking Lava Rock Block */
    {  -2723,      4,   1875,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {   -468,      4,    379,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 4, 10 }, 0x1F00706C }, /* ai object */
    {     82,   1013, -10598,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4550,   1831,  -5266,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   6356,   2563,  -5657,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   5140,   2358,  -5968,    0,    3,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13007824 }, /* None */
    {   3967,   2238,  -5532,    0,   30,    0, 0x1F, 0xCA, { 0, 0, 0, 0 }, 0x13007824 }, /* None */
    {     82,   1013, -10598,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3746,   2202,  -4582,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8985,   2362,  14350,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -2520,    534,  12233,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4066,    863,    525,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8431,   1013, -11085,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {    786,   2362,   5954,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   4520,   2362,   8563,    0,  201,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   -824,     65,  -1623,    0,  148,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -4467,   1013,  -2501,    0,  148,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {     31,    550,  -7834,    0,    0,    0, 0x1F, 0x7A, { 57, 0, 1, 0 }, 0x13003E3C }, /* Star */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area8_warps[] = {
    {  10,   9,   1, 0x00, 0 },
    { 240,  26,   9, 0x10, 0 },
    { 241,  26,   9, 0x11, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_9[] = {
    /* 0x021811A4 */ AREA(/*index*/ 8, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x185BE0)),
    /* 0x021811A4 */ TERRAIN(/*terrainData*/ 22_c7_area8_collision),
    /* 0x021811A4 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_48),
    /* 0x021811A4 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area9_objects[] = {
    {   3756,   1542,  10282,    0,  272,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    251,   1419,   7641,    0,    0,    0, 0x1F, 0x38, { 0, 0, 0, 0 }, 0x130038D0 }, /* Bascule Bridge */
    {   2417,   1129,   4222,    0,    0,    0, 0x1F, 0x3E, { 0, 0, 0, 0 }, 0x13001E6C }, /* Rotating platform (stops and produces fire if stepped on) (LLL) */
    {   4162,    954,   5767,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   4163,    954,   6538,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   4520,    954,   4133,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   2105,   1482,   7688,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   5193,   1129,   5018,    0,  270,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   2805,   1343,   9019,    0,  272,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   1575,   1343,   8497,    0,   95,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   6228,   1129,   5999,    0,  270,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   3267,    954,   6429,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   1026,   1656,  -2204,    0,    0,    0, 0x1F, 0x7A, { 90, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {  -3560,   1129,   7029,    0,    0,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   5804,    954,   3122,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {  -2756,   1124,      0,    0,  269,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13001D14 }, /* Y-rotation (LLL hexagonal platform) */
    {  -2780,   1438,     16,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {  -3745,   1242,   7710,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3351,   1242,   7710,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3371,   1242,   7321,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3372,   1242,   6838,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3381,   1242,   6296,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3770,   1242,   6302,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3761,   1242,   6841,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -3753,   1242,   7320,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   4684,   1182,   5000,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   5613,   1182,   4996,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -2763,   1439,   2317,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -2761,   1439,   1497,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {    684,   1129,     52,    0,  269,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   6515,   1284,   2582,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   7095,   1284,   3474,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   7329,   1284,   4319,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   6413,   1439,    839,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13007BB4 }, /* None */
    {   7690,   1439,    800,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13007BB4 }, /* None */
    {   7072,   1439,   1523,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x13007BB4 }, /* None */
    {   2425,   1279,   4186,    0,    0,    0, 0x1F, 0x00, { 30, 1, 0, 0 }, 0x13000780 }, /* Warp Hole */
    {   3600,   1279,   7704,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  -1035,   1439,   7450,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {   2493,   1317,  -1031,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13000C28 }, /* Tumbling platform group (Whomp's Fortress) */
    {   2470,   1435,  -1803,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 2, 1, 4, 10 }, 0x1F00706C }, /* ai object */
    {  -2725,   1129,   5055,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13002068 }, /* Bowser Puzzle (Only in Lethal Lava Land) */
    {   7095,   1769,    978,    0,   90,    0, 0x1F, 0x00, { 91, 0, 123, 180 }, 0x1F001898 }, /* TOP star spawn bhv killed */
    {  -1218,   1129,     41,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001E30 }, /* Floating wood bridge (LLL) */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area9_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,  22,   5, 0x00, 0 },
    {   1,  24,   2, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_10[] = {
    /* 0x021810B0 */ AREA(/*index*/ 9, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x186240)),
    /* 0x021810B0 */ TERRAIN(/*terrainData*/ 22_c7_area9_collision),
    /* 0x021810B0 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_6),
    /* 0x021810B0 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area10_objects[] = {
    {  -1760,   -137,     81,    0,   44,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {    180,  -3704,     17,    0,  339,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {  -1363,  -1067,    329,    0,   43,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {    163,   -498,   3058,    0,   90,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1470,    834,   1825,    0,   93,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   2465,    834,  -1276,    0,  227,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2899,    834,    419,    0,   43,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13004770 }, /* Goomba group (x3) */
    {   -511,   2117,  -1053,    0,  227,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003388 }, /* Circling Amp */
    {  -2960,   2717,   -103,    0,  227,    0, 0x1F, 0xC2, { 0, 0, 0, 0 }, 0x13003354 }, /* Homing Amp */
    {   -656,    834,   2658,    0,   93,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -1292,   2124,  -1678,    0,   45,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   1376,   3251,   1882,    0,  291,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   1376,   3251,   1882,    0,  291,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {    184,   5357,      3,    0,  291,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   2267,   3611,    242,    0,  291,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   2811,   3879,   -424,    0,  291,    0, 0x1F, 0x74, { 0, 2, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   1593,   4388,  -1373,    0,   47,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1504,   7775,  -1415,    0,   47,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   1504,   7775,  -1415,    0,   47,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {    152,   8133,   1921,    0,    0,    0, 0x1F, 0x16, { 0, 3, 0, 0 }, 0x130007A0 }, /* Warp Pipe */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 3, 1, 0, 2 }, 0x1F00706C }, /* ai object */
    {     58, -32748,      5,    0,    0,    0, 0x1F, 0x00, { 14, 0, 218, 160 }, 0x00401700 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area10_warps[] = {
    {  10,   9,  10, 0x00, 0 },
    {   3,   8,  10, 0x03, 0 },
    { 240,   6,   1, 0x32, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_11[] = {
    /* 0x021810DC */ AREA(/*index*/ 10, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x186130)),
    /* 0x021810DC */ TERRAIN(/*terrainData*/ 22_c7_area10_collision),
    /* 0x021810DC */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_17),
    /* 0x021810DC */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area11_objects[] = {
    {   1114,   1542,  10287,    0,   89,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   4613,   1419,   7650,    0,    0,    0, 0x1F, 0x38, { 0, 0, 0, 0 }, 0x130038D0 }, /* Bascule Bridge */
    {   2417,   1129,   4222,    0,    0,    0, 0x1F, 0x3E, { 0, 0, 0, 0 }, 0x13001E6C }, /* Rotating platform (stops and produces fire if stepped on) (LLL) */
    {   5789,    954,   4966,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   5790,    954,   5737,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   4761,    954,   4121,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   2704,   1482,   7686,    0,  359,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   -943,   1129,  -1723,    0,  270,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   3492,   1343,   9558,    0,  272,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   2004,   1343,   8842,    0,   95,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  -1332,   1129,   7486,    0,  270,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {    296,    954,   5820,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   3807,   1656,  -1424,    0,    0,    0, 0x1F, 0x7A, { 94, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {   8642,   1129,   4014,    0,    2,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   5804,    954,   3122,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   6541,   1124,  -1368,    0,  269,    0, 0x1F, 0x09, { 0, 0, 0, 0 }, 0x13001D14 }, /* Y-rotation (LLL hexagonal platform) */
    {   6517,   1438,  -1352,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {   8484,   1242,   4659,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   8878,   1242,   4659,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   8858,   1242,   4270,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   8857,   1242,   3787,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   8848,   1242,   3245,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   8459,   1242,   3251,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   8468,   1242,   3790,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   8476,   1242,   4269,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  -1846,   1182,   7518,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   -917,   1182,   7514,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   6904,   1439,   2572,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   6906,   1439,   1752,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   5217,   1129,    530,    0,  269,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   2017,   1439,    894,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   2722,   1439,    967,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   2372,   1439,   1326,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   1257,   1279,   7726,    0,    0,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {   5934,   1439,   7372,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {   2487,   1313,   -265,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x13000C28 }, /* Tumbling platform group (Whomp's Fortress) */
    {   2464,   1435,  -1037,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 2, 1, 4, 10 }, 0x1F00706C }, /* ai object */
    {   -817,   1497,  10271,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -3890,   1208,  -2940,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -1298,   1217,    255,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8387,   1724,  -2946,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   8622,   1274,    324,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {   -583,   1710,   4237,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4022,   1248,   7324,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -3176,   1274,   9576,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4434,   1284,   1424,    0,    0,    0, 0x1F, 0xD7, { 0, 0, 0, 0 }, 0x13003EAC }, /* Coin (Red) */
    {  -4434,   1284,   1424,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -3176,   1274,   9576,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8622,   1274,    324,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -583,   1710,   4237,    0,  343,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8387,   1724,  -2946,    0,   46,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001298 }, /* Coins */
    {  -4525,   1129,   -740,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -3641,   1129,   2706,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -3427,   1129,   8397,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -2216,   1129,  10328,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   8420,   1129,   1652,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   8696,   1129,  -1040,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   6173,   1129,  -2947,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -2187,   1129,  -2764,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {    719,   1129,   -140,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -1040,   1129,   2402,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   -817,   1284,  10271,    0,   91,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   2352,   1859,   1009,    0,    0,    0, 0x1F, 0x00, { 95, 0, 1, 0 }, 0x13003E8C }, /* Star (Red Coins) */
    {   7133,   1439,   7391,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {  -3363,   1439,   4476,    0,  359,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area11_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,  22,   5, 0x00, 0 },
    {   1,  24,   2, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_12[] = {
    /* 0x0218117C */ AREA(/*index*/ 11, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x185CF0)),
    /* 0x0218117C */ TERRAIN(/*terrainData*/ 22_c7_area11_collision),
    /* 0x0218117C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_6),
    /* 0x0218117C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area12_objects[] = {
    {   8238,    787,    777,    0,  180,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {  10138,    460,  -4499,    0,    0,    0, 0x1F, 0x38, { 0, 0, 0, 0 }, 0x130038D0 }, /* Bascule Bridge */
    {   8256,    153,  -8164,    0,    0,    0, 0x1F, 0x3E, { 0, 0, 0, 0 }, 0x13001E6C }, /* Rotating platform (stops and produces fire if stepped on) (LLL) */
    {  10745,    153,  -9516,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {  10746,    153,  -8745,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {  11737,    153,  -8698,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   8310,    460,  -4446,    0,  359,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   5487,    153,  -6797,    0,  270,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   8783,    153,   -454,    0,  272,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   7489,    153,  -1153,    0,   95,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  12061,    153,  -1432,    0,  270,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   5378,    153,  -9986,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   8181,    460, -23454,    0,    0,    0, 0x1F, 0x7A, { 7, 0, 0, 0 }, 0x13003E3C }, /* Star */
    {  14615,    153, -15096,    0,    2,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {   4688,    153, -12463,    0,    0,    0, 0x1F, 0x41, { 0, 0, 0, 0 }, 0x13001EF8 }, /* Tilts if Mario is stepping on it (LLL) */
    {   3261,    460, -13893,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {  14385,    280, -14317,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14779,    280, -14317,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14759,    280, -14706,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14758,    280, -15189,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14749,    280, -15731,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14360,    280, -15725,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14369,    280, -15186,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  14377,    280, -14707,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  11547,    217,  -1400,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {  12476,    217,  -1404,    0,    0,    0, 0x1F, 0x74, { 0, 0, 0, 0 }, 0x1300090C }, /* Coin (type 1) */
    {   6806,    307,    723,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   9502,    307,    743,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   4463,   1129,    570,    0,  269,    0, 0x1F, 0x3F, { 0, 0, 0, 0 }, 0x13001E94 }, /* Slow and minimal tilting movement (LLL) */
    {  11703,    460, -13881,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  12408,    460, -13808,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  12147,    460, -13454,    0,   90,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   5641,    309,  -8002,    0,   87,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  14168,    867,  -4282,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {   8220,    309, -10184,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001108 }, /* Flame Thrower */
    {  13574,    867,  -4286,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {  13572,    867,  -5139,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {  14162,    867,  -5145,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {   8207,    153, -15914,    0,   90,    0, 0x1F, 0x35, { 1, 60, 30, 0 }, 0x130064E4 }, /* None */
    {   8231,  -2397, -10173,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {   8251,    153, -16785,    0,   90,    0, 0x1F, 0x35, { 1, 60, 30, 0 }, 0x130064E4 }, /* None */
    {   8259,    153, -17690,    0,   90,    0, 0x1F, 0x35, { 1, 60, 30, 0 }, 0x130064E4 }, /* None */
    {   8269,    153, -18525,    0,   90,    0, 0x1F, 0x35, { 1, 60, 30, 0 }, 0x130064E4 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 0, 2 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area12_warps[] = {
    {  10,   9,   5, 0x00, 0 },
    {   0,  22,   5, 0x00, 0 },
    {   1,  24,   2, 0x0A, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_13[] = {
    /* 0x02181104 */ AREA(/*index*/ 12, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x186020)),
    /* 0x02181104 */ TERRAIN(/*terrainData*/ 22_c7_area12_collision),
    /* 0x02181104 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_6),
    /* 0x02181104 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area13_objects[] = {
    {   3322,    510,  -5758,    0,  350,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   3322,    131,  -5758,    0,  350,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1453,   3491,   4750,    0,  350,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1453,   3671,   4750,    0,  350,    0, 0x1F, 0x7A, { 98, 3, 1, 0 }, 0x13003E3C }, /* Star */
    {  -6230,    221,  -5727,    0,  350,    0, 0x1F, 0x7A, { 96, 3, 1, 0 }, 0x13003E3C }, /* Star */
    {   4652,    360,   5262,    0,    0,    0, 0x1F, 0x57, { 97, 0, 1, 0 }, 0x13003660 }, /* Big Bully Boss */
    {   1701,    161,  -2150,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -1729,   2651,   3894,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -4157,    161,   -725,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -4882,    161,   1194,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -6482,    161,    424,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -5853,    161,   -137,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -1554,    161,  -2692,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   4191,    161,    388,    0,    0,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   2730,    180,  -2717,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {   2208,    180,  -3376,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -3588,    180,   3275,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -3851,    180,   2069,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {  -1976,    180,   2291,    0,    0,    0, 0x1F, 0xBC, { 0, 0, 0, 0 }, 0x13003174 }, /* Bob-Omb */
    {    793,     90,  -5336,    0,  306,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -1083,     90,  -3131,    0,  318,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {  -2836,     90,   2654,    0,   26,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3127,     90,  -3287,    0,   39,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   3810,     90,   2275,    0,    7,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   -278,    210,    740,    0,    0,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -6280,      0,  -5730,    0,    0,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 0, 0, 0, 0 }, 0x13000000 }, /* Sliding star door */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 250, 95, 0, 0 }, 0x1F001488 }, /* music mangler */
    {      0,      0,      0,    0,    0,    0, 0x00, 0x00, { 255, 90, 0, 0 }, 0x1F001488 }, /* music mangler */
    {   4729,    480,   5164,    0,    0,    0, 0x1F, 0x00, { 97, 0, 1, 0 }, 0x1F00147C }, /* None */
    {  -1814,  -1170,   3952,    0,    0,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x1F000500 }, /* None */
    {   -170,    -25,  -1842,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   2269,    -25,    140,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   5061,    -25,   2403,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 0, 1, 4, 2 }, 0x1F00706C }, /* ai object */
    {  -5093,    -49,  -4879,    0,  142,    0, 0x1F, 0x35, { 1, 60, 30, 0 }, 0x130064E4 }, /* None */
    {  -4060,    -49,  -3998,    0,  142,    0, 0x1F, 0x35, { 1, 60, 30, 0 }, 0x130064E4 }, /* None */
    {  -3019,    -49,  -3184,    0,  142,    0, 0x1F, 0x35, { 1, 60, 30, 0 }, 0x130064E4 }, /* None */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area13_warps[] = {
    {  10,   9,  13, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_14[] = {
    /* 0x0218112C */ AREA(/*index*/ 13, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x185F10)),
    /* 0x0218112C */ TERRAIN(/*terrainData*/ 22_c7_area13_collision),
    /* 0x0218112C */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_28),
    /* 0x0218112C */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----
// B3313 has no macro objects (opcode 0x39 count = 0), so every object
// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.
static const B3313ObjectDef b3313_lvl_22_c7_area14_objects[] = {
    {   -247,   4776,  16939,    0,  181,    0, 0x1F, 0x00, { 0, 10, 0, 0 }, 0x13002F74 }, /* Warp (Mario Start 1) */
    {   -270,   4102,  15701,    0,    0,    0, 0x1F, 0x89, { 0, 3, 0, 0 }, 0x13002250 }, /* [!] Box */
    {  -1994,   7385, -16774,    0,    0,    0, 0x1F, 0x7A, { 100, 0, 1, 0 }, 0x13003E3C }, /* Star */
    { -25334,   4756, -22551,    0,    0,    0, 0x1F, 0x7A, { 99, 0, 1, 0 }, 0x13003E3C }, /* Star */
    {     40,   3490,  12366,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   -368,   3490,   7007,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   3675,   3490,   3352,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   2697,   3490,  -3235,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -4142,   3490,  -4584,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {  -8619,   3490,  -1030,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    { -13109,   3490,  -6957,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    { -20632,   3490,  -9292,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    { -22172,   3490, -14054,    0,    0,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    { -21377,   3490, -11721,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    { -15408,   3490,  -7695,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {  -8457,   3490,  -5935,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {  -1972,   3490,  -4615,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {   5108,   3490,  -1994,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {   3120,   3490,   5516,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {    508,   3490,   8417,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {   -188,   3490,  14007,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {    388,   3490,  13544,    0,  272,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   1145,   3490,   8256,    0,  272,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   6044,   3490,   2657,    0,  272,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   5943,   3490,  -1817,    0,  272,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   1723,   3490,  -4538,    0,  340,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {  -5603,   3490,  -6177,    0,  340,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    { -10361,   3490,    -24,    0,   51,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    { -11735,   3490,  -7631,    0,  340,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    { -18494,   3490,  -9450,    0,  340,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    { -21739,   3490, -14559,    0,  271,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13001168 }, /* Flame (jumping fireball) */
    {   7726,   3652, -14110,    0,  340,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {   7726,   3652, -14110,    0,  340,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   8319,   3652, -11741,    0,  340,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   8022,   3652,  -9997,    0,  340,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   7547,   3652,  -8438,    0,  340,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   6952,   3652, -15391,    0,  217,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4291,   4157, -17698,    0,  340,    0, 0x1F, 0x00, { 0, 2, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {   4291,   4157, -17698,    0,  340,    0, 0x1F, 0x00, { 0, 0, 0, 0 }, 0x13000054 }, /* Mr. I (grouped object) */
    {   2596,   5240, -17711,    0,  340,    0, 0x1F, 0xDC, { 0, 0, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {  -1292,   7536, -17670,    0,  340,    0, 0x1F, 0xDC, { 0, 1, 0, 0 }, 0x130046DC }, /* Fly Guy */
    {   2296,   3490, -19791,    0,  340,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    {   1860,   3490, -14182,    0,  340,    0, 0x1F, 0x54, { 0, 0, 0, 0 }, 0x1F002600 }, /* None */
    { -23287,   3490, -16256,    0,  269,    0, 0x1F, 0x3A, { 0, 0, 0, 0 }, 0x13001DA8 }, /* Rotating Hexa Block With Fire Bars */
    {   2557,   4684, -17268,    0,  340,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   1116,   5280, -17325,    0,  340,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {   -256,   5777, -19243,    0,  340,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -2019,   6267, -18716,    0,  340,    0, 0x1F, 0x56, { 0, 0, 0, 0 }, 0x1300362C }, /* Small Bully */
    {  -1994,   6986, -17247,    0,  340,    0, 0x1F, 0x77, { 0, 0, 0, 0 }, 0x00410000 }, /* None */
    {  -8268,   3490,  -1816,    0,  323,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    { -10687,   3490,   1762,    0,  323,    0, 0x1F, 0x00, { 0, 4, 0, 0 }, 0x130008EC }, /* Coin Formation */
    {      0,      0,      0,    0,    0,    0, 0x1F, 0x00, { 4, 1, 4, 10 }, 0x1F00706C }, /* ai object */
};

// ---- warps (0x26 WARP_NODE) ----
static const B3313WarpNode b3313_22_c7_area14_warps[] = {
    {  10,   9,  14, 0x00, 0 },
    { 240,  27,   7, 0x2D, 0 },
    { 241,  14,   3, 0x0A, 0 },
};

// ---- area script (segment-encoded, B3313 form) ----
static const LevelScript script_func_local_15[] = {
    /* 0x02181154 */ AREA(/*index*/ 14, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x185E00)),
    /* 0x02181154 */ TERRAIN(/*terrainData*/ 22_c7_area14_collision),
    /* 0x02181154 */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ SEQ_B3313_6),
    /* 0x02181154 */ TERRAIN_TYPE(/*terrainType*/ TERRAIN_NORMAL),
    END_AREA(),
};

