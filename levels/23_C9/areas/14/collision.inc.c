#include <ultra64.h>
#include "surface_terrains.h"

#include "make_const_nonconst.h"

/*
 * B3313 collision stream -- NOT the stock sm64 terrain format.
 *
 * Stock sm64 stores collision as a u16-word stream of TERRAIN_LOAD_* blocks
 * (0x40 VERTICES / 0x41 CONTINUE / 0x42 END / 0x43 OBJECTS / 0x44 ENVIRONMENT
 * plus one word per surface type header).  A parser for that format walks
 * 839 valid streams in a genuine vanilla baserom but ZERO of the 384 streams
 * referenced by B3313's 0x2E TERRAIN commands, at any start offset and with a
 * relaxed opcode ceiling.  B3313 replaced the format entirely.
 *
 * What B3313 does use, established by census over all 384 streams: a stream of
 * 16-byte big-endian records
 *
 *      s16 f0  s16 f1  s16 f2  s16 f3(==0)  s16 f4  s16 f5  s8 n0 s8 n1 s8 n2  u8 0xFF
 *
 * where (n0,n1,n2) is a face normal quantised to |n| ~= 127 (always in
 * [-127,127], never zero-length) and f3 is zero in every record.  93 streams
 * are exactly this record repeated with no header or trailer (78402 records);
 * 52 more begin with such a run before switching encoding; the rest use other
 * encodings (dense u8 pairs, repeating 4-byte groups) that were not resolved.
 * There is no triangle grouping: consecutive records do not share vertex
 * triples, so this is not a vertex/index mesh either.
 *
 * The bytes are emitted verbatim below so the data is available and diffable;
 * they are NOT a compilable Collision[] array.  Reverse-engineering the
 * remainder is tracked as an open item.
 */
// 0x024AAC40 - 0x024AAC60  (bounded by the next 0x2E pointer)
// 32 bytes = 2 x 16-byte records
static const u8 lvl_23_c9_area14_collision[] = {
    0x1D, 0x94, 0xFB, 0xCB, 0x01, 0xCD, 0x00, 0x00, 0xFA, 0xC3, 0xFF, 0xEE, 0x00, 0x7F, 0x00, 0xFF,
    0x1D, 0x94, 0xFB, 0xCB, 0x02, 0xD3, 0x00, 0x00, 0xFA, 0xC3, 0x0B, 0x89, 0x00, 0x7F, 0x00, 0xFF
};

static const u32 lvl_23_c9_area14_collision_size = sizeof(lvl_23_c9_area14_collision);

