#ifndef B3313_LEVELS_H
#define B3313_LEVELS_H

/*
 * Record types and pointer forms used by the generated levels script.c files.
 *
 * B3313's level engine differs from stock sm64 in two ways that these types
 * capture:
 *
 *   1. Pointers inside level scripts and geometry are segment-encoded: a single
 *      segment byte followed by a 24-bit offset, rather than a 32-bit absolute
 *      address.  SEGMENTED_ADDRESS() keeps that pair readable in C.
 *
 *   2. Objects are always inline (there are no macro objects -- opcode 0x39
 *      count is 0 across all 393 areas).  Each inline 0x24 record carries a raw
 *      model id, behavior ROM address, and four raw parameters, so it is
 *      described by B3313ObjectDef rather than the stock Object/Subobject.
 */

#define SEGMENTED_ADDRESS(seg, off) (((u32)(seg) << 24) | ((u32)(off) & 0x00FFFFFF))

/* Inline object record (level-script opcode 0x24 OBJECT_WITH_ACTS). */
typedef struct {
    s16 x, y, z;        /* position */
    s16 rx, ry, rz;     /* Euler rotation (angles) */
    u8  actFlags;       /* active-object bitmask */
    u8  modelID;        /* byte 3 of the inline 0x24 record */
    s32 bhvParams[4];   /* raw behavior parameters */
    u32 behavior;       /* behavior-script ROM address (not a bhv* symbol) */
} B3313ObjectDef;

/* Course-level model loads (opcodes 0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO). */
typedef struct {
    u16 modelID;
    u8  command;
    u8  layer;
    u8  area;           /* 0xFF when loaded outside an AREA */
    u32 targetPointer;  /* raw pointer field from the level command */
} B3313ModelDef;

/* Warp node record (opcodes 0x26 WARP_NODE / 0x27 PAINTING_WARP_NODE). */
typedef struct {
    u8  node;           /* source node id */
    u8  destCourse;     /* destination course id */
    u8  destArea;       /* destination area id */
    u8  warpID;         /* warp trigger id */
    u8  checkpoint;     /* non-zero when the warp is a checkpoint */
} B3313WarpNode;

/* Instant warp record (opcode 0x28 INSTANT_WARP). */
typedef struct {
    u8  index;          /* warp slot index */
    u8  destArea;       /* destination area id */
    s16 offsetX, offsetY, offsetZ;
} B3313InstantWarp;

#endif /* B3313_LEVELS_H */
