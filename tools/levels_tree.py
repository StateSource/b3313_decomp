"""Re-present out/levels/ as a stock n64decomp-style levels/ tree.

Stock sm64 layout (see files/sm64_tree.txt) for one course:

    levels/<short>/header.h            header include list
    levels/<short>/level.yaml          build metadata
    levels/<short>/script.c            the level script (level_commands.h macros)
    levels/<short>/areas/N/geo.inc.c         GeoLayout arrays
    levels/<short>/areas/N/collision.inc.c   Collision arrays
    levels/<short>/areas/N/geo.bin           raw geo segment
    levels/<short>/areas/N/model.inc.c       display lists (emitted by model_tree.py)

B3313 diverges from stock in three ways that shape this generator:

  * Level scripts use *segment-encoded 3-byte offsets* (`<seg> <off24>`) rather
    than 32-bit absolute CMD_PTRs, so the emitted script macros carry segment
    + offset rather than symbol names.
  * There are no macro objects at all (opcode 0x39 count = 0 across all 393
    areas); every one of the 14035 objects is an inline 0x24 OBJECT_WITH_ACTS,
    so no macro.inc.c is emitted -- that is faithful, not missing.
  * The collision stream is NOT the stock TERRAIN_LOAD_* format.  A faithful
    stock parser (see the note in collision_note()) matches 0 of 384 streams,
    and a positive control finds 839 stock streams in a genuine vanilla
    baserom, so the negative result is real.  Collision is therefore emitted as
    documented raw byte arrays, with the recognised 16-byte record layout
    spelled out in a comment.

Usage:
    python tools/levels_tree.py [--out levels] [--from out] [--clean]
"""
import sys, os, json, argparse, shutil, struct

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, ".."))

# ---------------------------------------------------------------------------
# course naming: stock uses short lowercase names; B3313 reuses several codes
# (three OW, two B1/B2/B3), so the NN_CODE directory name from out/levels is
# used verbatim as the folder name to keep the 31 courses distinct.
# ---------------------------------------------------------------------------
TERRAIN_ENUM = {
    "Normal": "TERRAIN_NORMAL", "Snow": "TERRAIN_SNOW", "Sand": "TERRAIN_SAND",
    "Haunted House": "TERRAIN_HAUNTED_HOUSE", "Water": "TERRAIN_WATER",
    "Slippery Slide": "TERRAIN_SLIDE",
}

# Stock layer enum for GEO_DISPLAY_LIST; B3313 geo 0x15 carries the layer in
# byte 1.  Only 1, 4 and 5 were observed.
LAYERS = {0: "LAYER_OPAQUE", 1: "LAYER_ALPHA", 2: "LAYER_NOISE",
          3: "LAYER_XRAY", 4: "LAYER_TRANSPARENT", 5: "LAYER_DECAL"}

COLL_RECORD_NOTE = """\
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
"""


def hexdump(f, off, data, per_row=16, indent="    "):
    """Emit a C byte array body, 16 bytes per line, with a running offset."""
    lines = []
    for i in range(0, len(data), per_row):
        chunk = data[i:i + per_row]
        body = ", ".join("0x%02X" % b for b in chunk)
        lines.append("%s%s%s" % (indent, body, "," if i + per_row < len(data) else ""))
    return lines


def ident(s):
    """Force a valid C identifier (B3313 course dirs start with a digit)."""
    s = s.replace("-", "_").replace(".", "_")
    if s and (s[0].isdigit()):
        s = "lvl_" + s
    return s


def sym_addr(off):
    """Segment-relative symbol suffix in stock style (7 hex digits)."""
    return "%07X" % off


def geo_symbol(course_code, off):
    """Stock-style GeoLayout name: geo_<course>_<07X>."""
    return "geo_%s_%s" % (course_code.lower(), sym_addr(off))


def geo_len_b(buf, a):
    """Command length for the B3313 geometry stream, from a raw byte buffer.

    Mirrors tools/export.py:geo_len (which reads through the Rom object) so the
    tree generator can re-parse the per-area geo.bin slices without the ROM.
    """
    op = buf[a]
    if op in (0x01, 0x03, 0x04, 0x05, 0x06, 0x07, 0x09, 0x0B, 0x0C, 0x17, 0x20):
        return 4
    b1 = buf[a + 1] if a + 1 < len(buf) else 0
    if op in (0x00, 0x02, 0x0D, 0x0E, 0x16, 0x18, 0x1A, 0x1E):
        return 8
    if op == 0x0A:
        return 8 if b1 == 0 else 0x0C
    if op in (0x11, 0x12, 0x14):
        return 8 if (b1 >> 4) != 8 else 0x0C
    if op in (0x15, 0x19):
        return 8
    if op in (0x08, 0x13):
        return 0x0C
    if op == 0x0F:
        return 0x14
    if op in (0x10, 0x1F):
        return 0x10
    return 4


def parse_geo_bytes(buf, base, blob_lo=None):
    """Disassemble a geo.bin slice into the same records export.py produces.

    blob_lo is the area's seg-0x19 blob-table row base: B3313 resolves geo 0x15
    (FAST3D) segment-0x0E display lists as blob_row[0] + off3, exactly as
    tools/export.py:parse_geo does.
    """
    cmds = []
    a = 0
    guard = 0
    while a < len(buf) and guard < 200000:
        guard += 1
        ln = geo_len_b(buf, a)
        if a + ln > len(buf):
            break
        op = buf[a]
        cmd = buf[a:a + ln]
        rec = {"offset": base + a, "op": op, "len": ln, "raw": cmd.hex(" ")}
        if op == 0x15:
            seg = cmd[4]
            off3 = int.from_bytes(cmd[5:8], "big")
            rec.update(layer=cmd[1], segment=seg, off3=off3)
            if seg == 0x0E:
                rec["addr"] = (blob_lo + off3) if blob_lo else None
                rec["indirect"] = True
            else:
                rec["addr"] = None
        elif op == 0x19:
            rec["background"] = int.from_bytes(cmd[2:4], "big")
        elif op == 0x08:
            rec["arg"] = int.from_bytes(cmd[1:4], "big")
            rec["vals"] = [int.from_bytes(cmd[i:i + 2], "big") for i in (4, 6, 8, 10)]
        cmds.append(rec)
        if op == 0x01:
            break
        a += ln
    return cmds


def emit_geo(f, cmds, course_code, area_id, geo_start):
    """Emit the area's GeoLayout array in stock style where possible.

    Only GEO_DISPLAY_LIST (B3313 op 0x15 FAST3D) maps cleanly onto a stock
    macro; every other B3313 geo opcode is emitted as a documented raw word
    comment so the stream stays readable and byte-exact.
    """
    f.write("// 0x%08X\n" % geo_start)
    f.write("const GeoLayout %s[] = {\n" % geo_symbol(course_code, geo_start & 0xFFFFFF))
    depth = 1
    for cm in cmds:
        op = cm["op"]
        ind = "    " * depth
        if op == 0x15:
            layer = LAYERS.get(cm.get("layer"), "LAYER_UNKNOWN(%d)" % cm.get("layer"))
            seg = cm.get("segment")
            off3 = cm.get("off3")
            if cm.get("addr"):
                nm = "dl_%07X" % (cm["addr"] & 0xFFFFFF)
            else:
                nm = "dl_seg%02X_%s" % (seg, sym_addr(off3))
            f.write("%sGEO_DISPLAY_LIST(/*layer*/ %s, /*dl*/ %s),\n" % (ind, layer, nm))
        elif op == 0x01:
            f.write("%sGEO_END(),\n" % ind)
        elif op == 0x19:
            f.write("%s/* B3313 GEO_BACKGROUND color=0x%04X */\n"
                    % (ind, cm.get("background", 0)))
        elif op == 0x08:
            v = cm.get("vals", [0, 0, 0, 0])
            f.write("%s/* B3313 GEO_CAMERA dist=%d far=%d near=%d fov=%d */\n"
                    % (ind, v[0], v[1], v[2], v[3]))
        else:
            f.write("%s/* B3313 geo op %02X len %02X: %s */\n" % (ind, op, cm["len"], cm["raw"]))
    f.write("};\n")


def emit_collision(f, data, start, end, exact, course_dir, area_id):
    """Emit the collision stream as a documented raw byte array."""
    f.write(COLL_RECORD_NOTE)
    if exact:
        f.write("// 0x%08X - 0x%08X  (bounded by the next 0x2E pointer)\n" % (start, end))
    else:
        f.write("// 0x%08X - 0x%08X  (end estimated from the recognised record run;"
                " the next 0x2E pointer belongs to another course)\n" % (start, end))
    n = len(data) // 16
    f.write("// %d bytes = %d x 16-byte records\n" % (len(data), n))
    name = "%s_area%d_collision" % (ident(course_dir).lower(), area_id)
    f.write("static const u8 %s[] = {\n" % name)
    f.write("\n".join(hexdump(f, start, data)))
    f.write("\n};\n\n")
    f.write("static const u32 %s_size = sizeof(%s);\n" % (name, name))


def emit_script(f, course, area, course_dir):
    """Emit a stock-shaped level script for one area.

    Stock uses OBJECT()/OBJECT_WITH_ACTS() with MODEL_* + bhv* symbols.  B3313's
    inline 0x24 records carry a model id, raw behavior ROM address, and four
    raw parameters, so the object list is emitted as a documented table instead;
    the surrounding control ops (AREA/END_AREA/TERRAIN/TERRAIN_TYPE/
    SET_BACKGROUND_MUSIC/WARP_NODE/INSTANT_WARP/RETURN) do map onto stock
    macros and are emitted as such.
    """
    code = course["code"]
    objs = area.get("objects", [])
    warps = area.get("warps", [])
    pw = area.get("paintingWarps", [])
    iw = area.get("instawarps", [])

    f.write("// ---- objects (B3313 inline 0x24 OBJECT_WITH_ACTS records) ----\n")
    f.write("// B3313 has no macro objects (opcode 0x39 count = 0), so every object\n")
    f.write("// is inline. Model IDs are byte 3; behavior pointers are ROM addresses.\n")
    name = "b3313_%s_area%d_objects" % (ident(course_dir).lower(), area["area"])
    f.write("static const B3313ObjectDef %s[] = {\n" % name)
    for o in objs:
        bp = o.get("bparams", [0, 0, 0, 0])
        f.write("    { %6d, %6d, %6d, %4d, %4d, %4d, 0x%02X, 0x%02X, { %d, %d, %d, %d }, 0x%08X },"
                " /* %s */\n" % (o["x"], o["y"], o["z"], o["rx"], o["ry"], o["rz"],
                                 o["actMask"], o.get("modelID", 0), bp[0], bp[1], bp[2], bp[3],
                                 o["behavior"], o.get("name", "")))
    f.write("};\n\n")

    f.write("// ---- warps (0x26 WARP_NODE) ----\n")
    wname = "b3313_%s_area%d_warps" % (course_dir.lower(), area["area"])
    f.write("static const B3313WarpNode %s[] = {\n" % wname)
    for w in warps:
        f.write("    { %3d, %3d, %3d, 0x%02X, %d },\n"
                % (w["node"], w["destCourse"], w["destArea"], w["warpID"],
                   1 if w.get("checkpoint") else 0))
    f.write("};\n\n")

    if pw:
        f.write("// ---- painting warps (0x27 PAINTING_WARP_NODE) ----\n")
        pname = "b3313_%s_area%d_painting_warps" % (course_dir.lower(), area["area"])
        f.write("static const B3313WarpNode %s[] = {\n" % pname)
        for w in pw:
            f.write("    { %3d, %3d, %3d, 0x%02X, %d },\n"
                    % (w["node"], w["destCourse"], w["destArea"], w["warpID"],
                       1 if w.get("checkpoint") else 0))
        f.write("};\n\n")

    if iw:
        f.write("// ---- instant warps (0x28 INSTANT_WARP) ----\n")
        iname = "b3313_%s_area%d_instant_warps" % (course_dir.lower(), area["area"])
        f.write("static const B3313InstantWarp %s[] = {\n" % iname)
        for w in iw:
            f.write("    { %3d, %3d, %6d, %6d, %6d },\n"
                    % (w.get("index", 0), w.get("destArea", 0),
                       w.get("dx", 0), w.get("dy", 0), w.get("dz", 0)))
        f.write("};\n\n")

    f.write("// ---- area script (segment-encoded, B3313 form) ----\n")
    f.write("static const LevelScript script_func_local_%d[] = {\n" % (area["area"] + 1))
    f.write("    /* 0x%08X */ AREA(/*index*/ %d, /*geo*/ SEGMENTED_ADDRESS(0x19, 0x%06X)),\n"
            % (area.get("scriptOffset", 0), area["area"], (area.get("geo") or 0) & 0xFFFFFF))
    if area.get("collision") is not None:
        f.write("    /* 0x%08X */ TERRAIN(/*terrainData*/ %s_area%d_collision),\n"
                % (area.get("scriptOffset", 0), course_dir.lower(), area["area"]))
    f.write("    /* 0x%08X */ SET_BACKGROUND_MUSIC(/*settingsPreset*/ 0x0000, /*seq*/ "
            "SEQ_B3313_%d),\n" % (area.get("scriptOffset", 0), area.get("music", 0)))
    f.write("    /* 0x%08X */ TERRAIN_TYPE(/*terrainType*/ %s),\n"
            % (area.get("scriptOffset", 0),
               TERRAIN_ENUM.get(area.get("terrain"), "TERRAIN_NORMAL")))
    f.write("    END_AREA(),\n")
    f.write("};\n")


def emit_models(f, models, course_dir):
    if not models:
        return
    name = "b3313_%s_models" % ident(course_dir).lower()
    f.write("// ---- model loads (0x21 LOAD_MODEL_FROM_DL / 0x22 LOAD_MODEL_FROM_GEO) ----\n")
    f.write("static const B3313ModelDef %s[] = {\n" % name)
    for model in models:
        area = model["area"] if model["area"] is not None else 0xFF
        f.write("    { %4d, 0x%02X, %2d, 0x%02X, 0x%08X },\n"
                % (model["modelID"], model["command"], model["layer"],
                   area, model["targetPointer"]))
    f.write("};\n\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=os.path.join(ROOT, "levels"))
    ap.add_argument("--frm", dest="frm", default=os.path.join(ROOT, "out"))
    ap.add_argument("--clean", action="store_true")
    args = ap.parse_args()

    idx_path = os.path.join(args.frm, "index.json")
    idx = json.load(open(idx_path, encoding="utf-8"))
    rom_name = idx["rom"]
    rom_path = os.path.join(ROOT, rom_name)
    rom = open(rom_path, "rb").read()

    if args.clean and os.path.isdir(args.out):
        shutil.rmtree(args.out)
    os.makedirs(args.out, exist_ok=True)

    n_area = n_geo = n_coll = n_script = 0
    for c in idx["courses"]:
        d = c["dir"]
        cdir = os.path.join(args.out, d)
        os.makedirs(cdir, exist_ok=True)
        lv = json.load(open(os.path.join(args.frm, "levels", d, "levels.json"),
                            encoding="utf-8"))

        # header.h -- stock includes list, adapted
        with open(os.path.join(cdir, "header.h"), "w", encoding="utf-8") as f:
            f.write("#ifndef LEVELS_%s_HEADER_H\n#define LEVELS_%s_HEADER_H\n\n"
                    % (d.upper(), d.upper()))
            f.write("#include \"make_const_nonconst.h\"\n\n")
            texture_header = os.path.join(cdir, "texture.inc.c")
            if os.path.isfile(texture_header):
                f.write('#include "levels/%s/texture.inc.c"\n' % d)
            for a in c["areas"]:
                aid = a["area"]
                model_path = os.path.join(cdir, "areas", str(aid), "model.inc.c")
                if os.path.isfile(model_path):
                    f.write('#include "levels/%s/areas/%d/model.inc.c"\n' % (d, aid))
                collision_path = os.path.join(cdir, "areas", str(aid), "collision.inc.c")
                if os.path.isfile(collision_path):
                    f.write('#include "levels/%s/areas/%d/collision.inc.c"\n' % (d, aid))
                geo_path = os.path.join(cdir, "areas", str(aid), "geo.inc.c")
                if os.path.isfile(geo_path):
                    f.write('#include "levels/%s/areas/%d/geo.inc.c"\n' % (d, aid))
            f.write('\n#include "script.c"\n')
            f.write("\n#endif\n")

        # level.yaml -- stock build metadata (informational; B3313 does not
        # build through the stock splitter)
        with open(os.path.join(cdir, "level.yaml"), "w", encoding="utf-8") as f:
            f.write("# %s\nshort-name: %s\nfull-name: %s\n" % (c["name"], d, c["name"]))
            f.write("texture-file: []\narea-count: %d\n" % len(c["areas"]))
            f.write("objects: []\nshared-path: []\n")
            f.write("# B3313 course id %d (slot %s); not buildable with the stock splitter\n"
                    % (c["course"], c["slot"]))

        # script.c -- one file per course, stock style
        with open(os.path.join(cdir, "script.c"), "w", encoding="utf-8") as f:
            f.write("#include <ultra64.h>\n#include \"sm64.h\"\n"
                    "#include \"behavior_data.h\"\n#include \"model_ids.h\"\n"
                    "#include \"seq_ids.h\"\n#include \"segment_symbols.h\"\n"
                    "#include \"level_commands.h\"\n\n"
                    "#include \"game/level_update.h\"\n\n"
                    "#include \"levels/scripts.h\"\n\n"
                    "#include \"make_const_nonconst.h\"\n\n"
                    "#include \"b3313_levels.h\"\n\n"
                    "#include \"levels/%s/header.h\"\n\n\n" % d)
            f.write("/*\n * B3313 level script for %s (course id %d).\n"
                    " *\n"
                    " * Stock sm64 scripts embed 32-bit CMD_PTR absolute targets;\n"
                    " * B3313 encodes jump/area/terrain targets as a segment byte plus a\n"
                    " * 24-bit offset, so the emitted macros carry SEGMENTED_ADDRESS()\n"
                    " * forms. Model loads and inline objects are emitted as tables; each\n"
                    " * object keeps its model ID and raw behavior ROM address.\n"
                    " */\n\n" % (c["name"], c["course"]))
            emit_models(f, lv.get("models", []), d)
            for a in c["areas"]:
                aid = a["area"]
                full = lv["areas"][str(aid)]
                emit_script(f, c, {"area": aid, **full}, d)
                f.write("\n")
            n_script += 1

        # areas/N/{geo,collision}.inc.c
        for a in c["areas"]:
            aid = a["area"]
            adir = os.path.join(cdir, "areas", str(aid))
            os.makedirs(adir, exist_ok=True)
            la = lv["areas"][str(aid)]

            gi = la.get("geoInfo")
            if gi:
                geodata = rom[gi["offset"]:gi["end"]]
                cmds = parse_geo_bytes(geodata, gi["offset"], (la.get("blob") or [None])[0])
                with open(os.path.join(adir, "geo.inc.c"), "w", encoding="utf-8") as f:
                    f.write("#include <ultra64.h>\n#include \"sm64.h\"\n"
                            "#include \"geo_commands.h\"\n\n"
                            "#include \"make_const_nonconst.h\"\n\n"
                            "#include \"levels/%s/header.h\"\n\n\n" % d)
                    emit_geo(f, cmds, d, aid, gi["offset"])
                n_geo += len(cmds)
                with open(os.path.join(adir, "geo.bin"), "wb") as f:
                    f.write(geodata)

            if a.get("collision") is not None:
                start = a["collision"]
                end = a["collisionEnd"]
                data = rom[start:end]
                with open(os.path.join(adir, "collision.inc.c"), "w", encoding="utf-8") as f:
                    f.write("#include <ultra64.h>\n#include \"surface_terrains.h\"\n\n"
                            "#include \"make_const_nonconst.h\"\n\n")
                    emit_collision(f, data, start, end,
                                   a.get("collisionEndExact", True), d, aid)
                    f.write("\n")
                with open(os.path.join(adir, "collision.bin"), "wb") as f:
                    f.write(data)
                n_coll += 1
            n_area += 1

    print("courses:", len(idx["courses"]))
    print("areas:", n_area)
    print("geo.inc.c:", n_geo)
    print("collision.inc.c:", n_coll)
    print("script.c:", n_script)
    print("out:", args.out)


if __name__ == "__main__":
    main()
