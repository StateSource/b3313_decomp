"""Generate the B3313-specific headers the levels/ tree references.

The vendored stock headers (geo_commands.h, level_commands.h, ...) describe the
vanilla sm64 formats.  B3313's level scripts and geometry use a handful of
custom record types and segment-encoded pointers that have no stock equivalent,
so those live here.  Two headers are written:

    include/seq_ids.h      SEQ_B3313_<id> defines, one per exported sequence,
                           built from out/audio/audio.json so the names match
                           the .m64/.mid files on disk.
    include/b3313_levels.h the B3313ObjectDef / B3313WarpNode / B3313InstantWarp
                           record structs and the SEGMENTED_ADDRESS() macro used
                           by the generated script.c files.

Usage:
    python tools/include_gen.py [--from out] [--out include]
"""
import os, json, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, ".."))


def cident(name):
    s = "".join(ch if (ch.isalnum() or ch == "_") else "_" for ch in name)
    if s and s[0].isdigit():
        s = "_" + s
    return s.upper()


def gen_seq_ids(au, out):
    seqs = au.get("sequences", [])
    seen = set()
    with open(out, "w", encoding="utf-8") as f:
        f.write("#ifndef SEQ_IDS_H\n#define SEQ_IDS_H\n\n")
        f.write("/*\n * B3313 background-music sequence ids.\n *\n")
        f.write(" * Generated from out/audio/audio.json.  The numeric id is the index\n")
        f.write(" * carried by the level script's 0x36 SET_BACKGROUND_MUSIC command;\n")
        f.write(" * the name matches the exported .m64/.seq/.mid file.\n")
        f.write(" */\n\n")
        for s in seqs:
            idx = s["index"]
            if idx in seen:
                continue
            seen.add(idx)
            f.write("#define SEQ_B3313_%-3d  %d\n" % (idx, idx))
            nm = cident(s.get("name") or ("seq%d" % idx))
            if nm and nm != "SEQ_B3313_%d" % idx:
                f.write("#define %-24s SEQ_B3313_%d\n" % ("SEQ_B3313_" + nm, idx))
        f.write("\n#endif\n")
    return len(seqs)


B3313_LEVELS_H = """\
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
"""


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--frm", dest="frm", default=os.path.join(ROOT, "out"))
    ap.add_argument("--out", default=os.path.join(ROOT, "include"))
    args = ap.parse_args()

    os.makedirs(args.out, exist_ok=True)
    au_path = os.path.join(args.frm, "audio", "audio.json")
    if os.path.exists(au_path):
        au = json.load(open(au_path, encoding="utf-8"))
        n = gen_seq_ids(au, os.path.join(args.out, "seq_ids.h"))
        print("seq_ids.h sequences:", n)
    else:
        print("no audio.json; skipping seq_ids.h (run `make audio` first)")

    with open(os.path.join(args.out, "b3313_levels.h"), "w", encoding="utf-8") as f:
        f.write(B3313_LEVELS_H)
    print("wrote b3313_levels.h")
    print("out:", args.out)


if __name__ == "__main__":
    main()
