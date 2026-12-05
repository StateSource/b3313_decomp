#!/usr/bin/env python3
"""Emit stock-sm64-shaped model / texture C for every B3313 area.

B3313 object records preserve a model ID and behavior pointer, and course
scripts map model IDs to geo/display-list pointers. Semantic actor names are
not available for every behavior, so the exporter keeps geometry area-local
and writes a behavior-indexed placement list with each placement's model ID:

    levels/<NN_CODE>/areas/<A>/model.inc.c     Lights1 / Vtx / Gfx arrays
    levels/<NN_CODE>/texture.inc.c            Texture arrays (area-ordered)
    levels/<NN_CODE>/tex/<name>.rgba16.inc.c  texel words (included above)
    out/assets/actors.json                    behaviour-indexed placements and model IDs
    out/assets/model_syms.json                fast3D addr -> Gfx symbol name

This emits level geometry only. ``tools/actor_tree.py`` separately emits
actor-oriented model / geo / texture folders under ``actors/<name>/``.

The emitted C is compilable against the stock engine's ``PR/gbi.h`` (the same
headers ``sm64/`` builds with), so the geometry can be edited and rebuilt rather
than only inspected. Every emitted macro expands back to the original two-word
fast3D command; ``--verify`` re-assembles each generated ``Gfx[]`` and checks it
against the ROM bytes it came from.

Usage:
    python tools/model_tree.py [--courses 4,10] [--no-texels] [--verify]
"""
from __future__ import annotations

import argparse
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from rom import Rom  # noqa: E402
import f3d  # noqa: E402
from levels_tree import LAYERS, ident  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SUBJECT = os.path.join(ROOT, "b3313v1.0.2 6150ce351a4b5263dfebff62.z64")
DLMAP = os.path.join(ROOT, "build", "dlmap.json")
ASSETS = os.path.join(ROOT, "out", "assets")
LEVELS = os.path.join(ROOT, "levels")

GEOM_BITS = [
    (0x00000001, "G_ZBUFFER"),
    (0x00000002, "G_TEXTURE_ENABLE"),
    (0x00000004, "G_SHADE"),
    (0x00000200, "G_SHADING_SMOOTH"),
    (0x00001000, "G_CULL_FRONT"),
    (0x00002000, "G_CULL_BACK"),
    (0x00010000, "G_FOG"),
    (0x00020000, "G_LIGHTING"),
    (0x00040000, "G_TEXTURE_GEN"),
    (0x00080000, "G_TEXTURE_GEN_LINEAR"),
    (0x00100000, "G_LOD"),
]


def geom_str(mask: int) -> str:
    parts = [name for bit, name in GEOM_BITS if mask & bit]
    return " | ".join(parts) if parts else "0"


def cfmt(fmt: str) -> str:
    return "G_IM_FMT_" + fmt


def csiz(siz: str) -> str:
    return "G_IM_SIZ_" + siz


class ModelTree:
    def __init__(self, rom, dlmap, inventory, course_dirs, texels=True):
        self.rom = rom
        self.areas = {(a["course"], a["area"]): a for a in dlmap["areas"]}
        self.course_dirs = course_dirs
        self.texels = texels
        # (course, area, file_off) -> inventory row
        self.tex = {}
        self.canonical_name = {}
        self.canonical_rows = {}
        for row in inventory["textures"]:
            row = dict(row)
            row["file_off"] = int(row["offset"], 16)
            key = (row["course"], row["area"], row["file_off"])
            self.tex[key] = row
            canonical = row.get("dup_of") or row["name"]
            self.canonical_name[key] = canonical
            if not row.get("dup_of"):
                self.canonical_rows[row["name"]] = row
        self.missing = []

    # ---------------------------------------------------------------- naming
    def area_prefix(self, course, area):
        return "b3313_c%02d_a%02d" % (course, area)

    def tex_sym(self, course, area, off):
        key = (course, area, off)
        row = self.tex.get(key)
        if row is None:
            self.missing.append(key)
            return "tex_%06X" % off
        return ident(self.canonical_name[key])

    def tex_row(self, course, area, off):
        key = (course, area, off)
        return self.tex.get(key)

    def add_fallback_texture(self, course, area, off, settimg, byte_count):
        """Preserve a malformed/tiny image load omitted by texexport's decoder."""
        key = (course, area, off)
        name = "%d_%d_%06X" % (course, area, off)
        row = {
            "name": name, "course": course, "area": area,
            "offset": "0x%X" % off, "file_off": off,
            "w": 1, "h": 1, "fmt": settimg["fmt"], "siz": settimg["siz"],
            "bytes": byte_count,
        }
        self.tex[key] = row
        self.canonical_name[key] = name
        self.canonical_rows[name] = row
        return row

    # ---------------------------------------------------------------- lights
    def emit_lights(self, out, area_key, lights, prefix):
        """Emit one Lights1 per loaded light record, return {segOff: sym}."""
        syms = {}
        for rec in lights.get("lights", []):
            amb = rec.get("ambient")
            d = (rec.get("diffuse") or [None])[0]
            if not amb or not d:
                continue
            seg_off = int(rec["segOff"], 16)
            sym = "%s_lights_%06X" % (prefix, seg_off)
            a = amb["col"]
            g = d["col"]
            dr = d["dir"]
            out.append("static const Lights1 %s =" % sym)
            out.append("    gdSPDefLights1(0x%02X, 0x%02X, 0x%02X,"
                       " 0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X);"
                       % (a[0], a[1], a[2], g[0], g[1], g[2],
                          dr[0] & 0xFF, dr[1] & 0xFF, dr[2] & 0xFF))
            out.append("")
            syms[seg_off] = sym
        return syms

    # --------------------------------------------------------------- vertices
    def emit_vertices(self, out, tables, prefix):
        """Emit one Vtx[] per merged G_VTX stream, return {segOff: (sym,count)}."""
        syms = {}
        for t in tables:
            seg_off = int(t["segOff"], 16)
            sym = "%s_vertex_%06X" % (prefix, seg_off)
            out.append("ALIGNED8 static const Vtx %s[] = {" % sym)
            for v in t["verts"]:
                out.append("    {{{%5d, %5d, %5d}, 0, {%5d, %5d},"
                           " {0x%02X, 0x%02X, 0x%02X, 0x%02X}}},"
                           % (v["x"], v["y"], v["z"], v["s"], v["t"],
                              v["r"] & 0xFF, v["g"] & 0xFF,
                              v["b"] & 0xFF, v["a"] & 0xFF))
            out.append("};")
            out.append("")
            syms[seg_off] = (sym, int(t["count"]))
        return syms

    # ------------------------------------------------------------------- Gfx
    def emit_dl(self, out, area_key, rec, cmds, light_syms, vtx_syms, prefix):
        """Emit one Gfx[] for a display list. Returns the symbol name."""
        dl_sym = "dl_%07X" % (rec["addr"] & 0xFFFFFF)
        layer = LAYERS.get(rec["layer"], "LAYER_%d" % rec["layer"])
        out.append("// layer %s  (%d cmds, %d tris, %d vtx cmds)"
                   % (layer, rec["cmds"], rec["tris"], rec["vtx_cmds"]))
        out.append("static const Gfx %s[] = {" % dl_sym)
        course, area = (int(x) for x in area_key.split("_"))
        base = self.areas[(course, area)]["row"][0]
        pending_tri = []
        def flush_tri():
            nonlocal pending_tri
            if not pending_tri:
                return
            while len(pending_tri) >= 2:
                a, b = pending_tri.pop(0), pending_tri.pop(0)
                out.append("    gsSP2Triangles(%2d, %2d, %2d, 0x%X,"
                           " %2d, %2d, %2d, 0x%X),"
                           % (a[0], a[1], a[2], a[3], b[0], b[1], b[2], b[3]))
            if pending_tri:
                a = pending_tri.pop(0)
                out.append("    gsSP1Triangle(%2d, %2d, %2d, 0x%X),"
                           % (a[0], a[1], a[2], a[3]))
            pending_tri = []

        for cmd_index, c in enumerate(cmds):
            name = c["name"]
            if name != "G_TRI1":
                flush_tri()
            if name == "G_VTX":
                v = c["vtx"]
                off = c["off"]
                hit = None
                for tsoff, (s, n) in vtx_syms.items():
                    if tsoff <= off and off + v["n"] * f3d.Vtx_SIZE <= tsoff + n * f3d.Vtx_SIZE:
                        if hit is None or tsoff > hit[0]:
                            hit = (tsoff, s, n)
                if hit is None:
                    raise ValueError("no vertex table for 0x0E_%06X (DL %s)"
                                     % (off, dl_sym))
                tsoff, s, n = hit
                vertex_index = (off - tsoff) // f3d.Vtx_SIZE
                out.append("    gsSPVertex(%s + %d, %d, %d),"
                           % (s, vertex_index, v["n"], v["v0"]))
            elif name == "G_TRI1":
                t = c["tri1"]
                pending_tri.append((t["v0"], t["v1"], t["v2"],
                                    t["flag"]))
            elif name == "G_MOVEMEM":
                mm = c["movemem"]
                off = c["off"]
                light_hit = None
                for lsoff, s in light_syms.items():
                    if lsoff <= off < lsoff + f3d.LIGHTS1_SIZE:
                        light_hit = (lsoff, s)
                if light_hit is None:
                    raise ValueError("no Lights1 for G_MOVEMEM at 0x0E_%06X (DL %s)"
                                     % (off, dl_sym))
                lsoff, light_sym = light_hit
                if mm["indexName"] == "G_MV_L0" and off == lsoff + 8:
                    member, num = "l", 1
                elif mm["indexName"] == "G_MV_L1" and off == lsoff:
                    member, num = "a", 2
                else:
                    raise ValueError("unexpected light load %s at 0x0E_%06X"
                                     % (mm["indexName"], off))
                out.append("    gsSPLight(&%s.%s, %d)," % (light_sym, member, num))
            elif name == "G_SETTIMG":
                st = c["settimg"]
                off = base + c["off"]
                row = self.tex_row(course, area, off)
                if row is None:
                    load = next((following["loadblock"] for following in cmds[cmd_index + 1:]
                                 if following["name"] == "G_LOADBLOCK"), None)
                    size = (load["lrs"] + 1) * 2 if load else 2
                    row = self.add_fallback_texture(course, area, off, st, size)
                texture_sym = self.tex_sym(course, area, off)
                out.append("    gsDPSetTextureImage(%s, %s, %d, %s),"
                           % (cfmt(st["fmt"]), csiz(st["siz"]), st["width"],
                              texture_sym))
            elif name == "G_LOADBLOCK":
                lb = c["loadblock"]
                out.append("    gsDPLoadBlock(%d, %d, %d, %d, %d),"
                           % (lb["tile"], lb["uls"], lb["ult"], lb["lrs"],
                              lb["dxt"]))
            elif name == "G_SETTILE":
                s = c["settile"]
                out.append("    gsDPSetTile(%s, %s, %d, %s, %d, %d, %d, %d, %d,"
                           " %d, %d, %d),"
                           % (cfmt(s["fmt"]), csiz(s["siz"]), s["line"],
                              s["tmem"], s["tile"], s["palette"], s["cmt"],
                              s["maskt"], s["shiftt"], s["cms"], s["masks"],
                              s["shifts"]))
            elif name == "G_SETTILESIZE":
                s = c["settilesize"]
                out.append("    gsDPSetTileSize(%d, %d, %d, %d, %d),"
                           % (s["tile"], s["uls"], s["ult"], s["lrs"], s["lrt"]))
            elif name in ("G_SETGEOMETRYMODE", "G_CLEARGEOMETRYMODE"):
                gm = c["geometrymode"]
                fn = ("gsSPSetGeometryMode" if name == "G_SETGEOMETRYMODE"
                      else "gsSPClearGeometryMode")
                out.append("    %s(%s)," % (fn, geom_str(int(gm["mode"], 16))))
            elif name in ("G_SETOTHERMODE_H", "G_SETOTHERMODE_L"):
                om = c["othermode"]
                out.append("    gsSPSetOtherMode(G_SETOTHERMODE_%s, %d, %d, %s),"
                           % ("H" if name == "G_SETOTHERMODE_H" else "L",
                              om["shift"], om["len"], om["data"]))
            elif name == "G_SETCOMBINE":
                out.append("    gsDPSetCombineMode(0x%06X, 0x%08X),"
                           % (c["w0"] & 0xFFFFFF, c["w1"]))
            elif name == "G_SETENVCOLOR":
                color = c["color"]
                out.append("    gsDPSetEnvColor(0x%02X, 0x%02X, 0x%02X, 0x%02X),"
                           % (color["r"], color["g"], color["b"], color["a"]))
            elif name == "G_SETFOGCOLOR":
                color = c["color"]
                out.append("    gsDPSetFogColor(0x%02X, 0x%02X, 0x%02X, 0x%02X),"
                           % (color["r"], color["g"], color["b"], color["a"]))
            elif name == "G_MOVEWORD":
                mw = c["moveword"]
                if mw["indexName"] != "G_MW_FOG" or mw["offset"] != 0:
                    raise ValueError("unsupported G_MOVEWORD %s offset %d"
                                     % (mw["indexName"], mw["offset"]))
                out.append("    gsSPFogFactor(0x%04X, 0x%04X),"
                           % ((mw["data"] >> 16) & 0xFFFF, mw["data"] & 0xFFFF))
            elif name == "G_TEXTURE":
                t = c["texture"]
                out.append("    gsSPTexture(0x%04X, 0x%04X, %d, %d, %s),"
                           % (t["sc"] & 0xFFFF, t["tc"] & 0xFFFF, t["level"],
                              t["tile"],
                              "G_ON" if t["on"] else "G_OFF"))
            elif name == "G_RDPPIPESYNC":
                out.append("    gsDPPipeSync(),")
            elif name == "G_RDPLOADSYNC":
                out.append("    gsDPLoadSync(),")
            elif name == "G_RDPTILESYNC":
                out.append("    gsDPTileSync(),")
            elif name == "G_ENDDL":
                if c["w0"] == 0xB8000000 and c["w1"] == 0:
                    out.append("    gSPEndDisplayList(),")
                else:
                    out.append("    {{0x%08X, 0x%08X}}," % (c["w0"], c["w1"]))
            else:
                raise ValueError("unhandled fast3D opcode %s at 0x%08X"
                                 % (name, c["addr"]))
        flush_tri()
        out.append("};")
        out.append("")
        return dl_sym


# ------------------------------------------------------------------ textures
def emit_textures(course_dir, rows, mt, texels):
    """Write course-local texture symbols and their u8 texel includes."""
    lines = []
    names = []
    canonical_names = sorted({mt.canonical_name[
        (row["course"], row["area"], row["file_off"])] for row in rows},
        key=lambda n: mt.canonical_rows[n]["file_off"])
    for canonical in canonical_names:
        row = mt.canonical_rows[canonical]
        sym = ident(canonical)
        ext = "%s%s.inc.c" % (row["fmt"].lower(), row["siz"][:-1])
        lines.append("// %s  %dx%d %s/%s" % (row["offset"], row["w"], row["h"],
                                             row["fmt"], row["siz"]))
        lines.append("ALIGNED8 static const Texture %s[] = {" % sym)
        lines.append('#include "levels/%s/tex/%s.%s"' % (course_dir, canonical, ext))
        lines.append("};")
        lines.append("")
        names.append(sym)
        if texels:
            texdir = os.path.join(LEVELS, course_dir, "tex")
            os.makedirs(texdir, exist_ok=True)
            path = os.path.join(texdir, "%s.%s" % (canonical, ext))
            bits = {"4b": 4, "8b": 8, "16b": 16, "32b": 32}[row["siz"]]
            size = row.get("bytes", (row["w"] * row["h"] * bits + 7) // 8)
            data = mt.rom.read(row["file_off"], size)
            body = []
            for i in range(0, len(data), 16):
                body.append("    " + ", ".join("0x%02X" % b
                                               for b in data[i:i + 16]) + ",")
            with open(path, "w", newline="\n") as fh:
                fh.write("// %s  %dx%d %s/%s  (%s)\n"
                         % (row["offset"], row["w"], row["h"],
                            row["fmt"], row["siz"], canonical))
                fh.write("\n".join(body) + "\n")
    path = os.path.join(LEVELS, course_dir, "texture.inc.c")
    with open(path, "w", newline="\n") as fh:
        fh.write("// Textures referenced by this course's display lists, in ROM order.\n"
                 "// Extent comes from G_SETTIMG fmt/siz + G_SETTILESIZE + G_LOADBLOCK.\n\n")
        fh.write("\n".join(lines) + "\n")
    return names


# --------------------------------------------------------------------- actors
def build_actors(dlmap, levels_out, course_dirs, courses=None):
    """Build the behavior-indexed placement manifest, not actor source folders.

    B3313 has no actor table; preserve behavior identity and each placement
    rather than inventing actor/model ownership that the ROM does not encode.
    ``tools/actor_tree.py`` emits the corresponding model assets separately.
    """
    actors = {}
    areas = []
    behavior_names = {}
    behavior_params = {}
    bife_path = os.path.join(ROOT, "ref", "BIFE", "BehaviorList.json")
    if os.path.isfile(bife_path):
        definitions = json.load(open(bife_path, encoding="utf-8"))["BehaviorNames"]
        for definition in definitions:
            behavior = int(definition["Behavior"])
            behavior_names[behavior] = definition["Name"]
            behavior_params[behavior] = [
                definition.get("BP%d Name" % i, "") for i in range(1, 5)
            ]
    config_path = os.path.join(ROOT, "ref", "silved.config")
    if os.path.isfile(config_path):
        configs = json.load(open(config_path, encoding="utf-8-sig"))
        for definition in configs.get("GlobalBehaviorBank", {}).get(
                "BehaviorConfigs", []):
            if definition.get("Name"):
                behavior_names.setdefault(int(definition["BankAddress"]),
                                          definition["Name"])
    for rec in sorted(dlmap["areas"], key=lambda a: (a["course"], a["area"])):
        course, area = rec["course"], rec["area"]
        if courses is not None and course not in courses:
            continue
        course_dir = course_dirs[course]
        lp = os.path.join(levels_out, course_dir, "levels.json")
        data = json.load(open(lp, encoding="utf-8"))
        area_data = data["areas"].get(str(area), {})
        placements = []
        for obj in area_data.get("objects", []):
            behavior = obj["behavior"]
            name = (obj.get("name") or behavior_names.get(behavior)
                    or "Unknown behavior")
            placement = {
                "course": course,
                "courseDir": course_dir,
                "area": area,
                "offset": obj.get("offset"),
                "acts": obj.get("actMask"),
                "modelID": obj.get("modelID"),
                "position": [obj.get("x"), obj.get("y"), obj.get("z")],
                "rotation": [obj.get("rx"), obj.get("ry"), obj.get("rz")],
                "bparams": obj.get("bparams", [0, 0, 0, 0]),
            }
            placements.append(placement)
            key = (behavior, name)
            actor = actors.setdefault(key, {
                "behavior": "0x%08X" % behavior,
                "name": name,
                "bparamNames": behavior_params.get(behavior, ["", "", "", ""]),
                "placements": [],
            })
            actor["placements"].append(placement)
        areas.append({"course": course, "courseDir": course_dir,
                      "area": area, "objects": placements})
    return {"actors": [
        actor for _, actor in sorted(actors.items(), key=lambda item: item[0])
    ], "areas": areas}


# --------------------------------------------------------------------- verify
def _macro_args(line):
    import re
    raw = re.match(r"\s*\{\{\s*(0x[0-9A-Fa-f]+)\s*,\s*(0x[0-9A-Fa-f]+)\s*\}\},\s*$",
                   line)
    if raw:
        return "raw", [raw.group(1), raw.group(2)]
    match = re.match(r"\s*(\w+)\((.*)\),\s*$", line)
    if not match:
        raise ValueError("unparsed Gfx initializer: " + line.strip())
    return match.group(1), [arg.strip() for arg in match.group(2).split(",")]


def _cvalue(value):
    value = value.strip()
    if value == "G_ON":
        return 1
    if value == "G_OFF":
        return 0
    if value.startswith("G_IM_FMT_"):
        return {"RGBA": 0, "YUV": 1, "CI": 2, "IA": 3, "I": 4}[value[9:]]
    if value.startswith("G_IM_SIZ_"):
        return {"4b": 0, "8b": 1, "16b": 2, "32b": 3}[value[9:]]
    if value in GEOM_VALUE:
        return GEOM_VALUE[value]
    return int(value, 0)


GEOM_VALUE = {name: bit for bit, name in GEOM_BITS}


def _encoded_line(line):
    """Expand emitted macro arguments to fast3D words (None marks a pointer)."""
    macro, args = _macro_args(line)
    val = _cvalue
    if macro == "raw":
        return [(val(args[0]), val(args[1]))]
    if macro == "gsDPPipeSync":
        return [(0xE7000000, 0)]
    if macro == "gsDPLoadSync":
        return [(0xE6000000, 0)]
    if macro == "gsDPTileSync":
        return [(0xE8000000, 0)]
    if macro == "gSPEndDisplayList":
        return [(0xB8000000, 0)]
    if macro == "gsSPVertex":
        n, v0 = val(args[1]), val(args[2])
        return [(0x04000000 | (((n - 1) << 4 | v0) << 16) | (16 * n), None)]
    if macro == "gsSP1Triangle":
        a = [val(x) for x in args]
        return [(0xBF000000, (a[3] << 24) | (a[0] * 10 << 16)
                 | (a[1] * 10 << 8) | (a[2] * 10))]
    if macro == "gsSP2Triangles":
        a = [val(x) for x in args]
        return [(0xBF000000, (a[3] << 24) | (a[0] * 10 << 16)
                 | (a[1] * 10 << 8) | (a[2] * 10)),
                (0xBF000000, (a[7] << 24) | (a[4] * 10 << 16)
                 | (a[5] * 10 << 8) | (a[6] * 10))]
    if macro == "gsSPLight":
        light = 0x86 if ".l" in args[0] else 0x88
        return [(0x03000000 | (light << 16) | 0x10, None)]
    if macro == "gsDPSetTextureImage":
        fmt, siz, width = val(args[0]), val(args[1]), val(args[2])
        return [(0xFD000000 | (fmt << 21) | (siz << 19) | width, None)]
    if macro == "gsDPLoadBlock":
        tile, uls, ult, lrs, dxt = [val(x) for x in args]
        return [(0xF3000000 | (uls << 12) | ult,
                 (tile << 24) | (min(lrs, 2047) << 12) | dxt)]
    if macro == "gsDPSetTile":
        a = [val(x) for x in args]
        w0 = (0xF5000000 | (a[0] << 21) | (a[1] << 19)
              | (a[2] << 9) | a[3])
        w1 = (a[4] << 24) | (a[5] << 20) | (a[6] << 18) | (a[7] << 14)
        w1 |= (a[8] << 10) | (a[9] << 8) | (a[10] << 4) | a[11]
        return [(w0, w1)]
    if macro == "gsDPSetTileSize":
        tile, uls, ult, lrs, lrt = [val(x) for x in args]
        return [(0xF2000000 | (uls << 12) | ult,
                 (tile << 24) | (lrs << 12) | lrt)]
    if macro in ("gsSPSetGeometryMode", "gsSPClearGeometryMode"):
        mask = 0
        for part in args[0].split("|"):
            part = part.strip()
            mask |= val(part) if part != "0" else 0
        op = 0xB7 if macro == "gsSPSetGeometryMode" else 0xB6
        return [(op << 24, mask)]
    if macro == "gsSPSetOtherMode":
        cmd = 0xBA if args[0] == "G_SETOTHERMODE_H" else 0xB9
        return [((cmd << 24) | (val(args[1]) << 8) | val(args[2]), val(args[3]))]
    if macro == "gsDPSetCombineMode":
        return [(0xFC000000 | val(args[0]), val(args[1]))]
    if macro in ("gsDPSetEnvColor", "gsDPSetFogColor"):
        op = 0xFB if macro == "gsDPSetEnvColor" else 0xF8
        color = [val(x) for x in args]
        return [(op << 24, (color[0] << 24) | (color[1] << 16)
                 | (color[2] << 8) | color[3])]
    if macro == "gsSPFogFactor":
        fm, fo = [val(x) for x in args]
        return [(0xBC000008, (fm << 16) | fo)]
    if macro == "gsSPTexture":
        s, t, level, tile, on = [val(x) for x in args]
        return [(0xBB000000 | (level << 11) | (tile << 8) | on,
                 ((s & 0xFFFF) << 16) | (t & 0xFFFF))]
    raise ValueError("unsupported emitted Gfx macro: " + macro)


def verify(rom, path, sym, cmds):
    """Re-expand the emitted Gfx macros and compare them to the source words."""
    import re
    src = open(path, encoding="utf-8").read()
    match = re.search(r"static const Gfx %s\[\] = \{(.*?)\n\};"
                      % re.escape(sym), src, re.S)
    if not match:
        return "symbol %s not found" % sym
    encoded = []
    try:
        for line in match.group(1).splitlines():
            if line.strip():
                encoded.extend(_encoded_line(line.strip()))
    except (ValueError, KeyError) as exc:
        return str(exc)
    expected = [(cmd["w0"], cmd["w1"]) for cmd in cmds]
    if len(encoded) != len(expected):
        return "command count differs: emitted %d, original %d" % (
            len(encoded), len(expected))
    for index, (got, want) in enumerate(zip(encoded, expected)):
        if got[0] != want[0] or (got[1] is not None and got[1] != want[1]):
            return ("word %d differs: emitted %08X %s, original %08X %08X"
                    % (index, got[0],
                       "????????" if got[1] is None else "%08X" % got[1],
                       want[0], want[1]))
        raw = rom.read(cmds[index]["addr"], 8)
        if raw != cmds[index]["w0"].to_bytes(4, "big") + cmds[index]["w1"].to_bytes(4, "big"):
            return "source ROM mismatch at 0x%08X" % cmds[index]["addr"]
    return "ok"


# ----------------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--courses", help="comma list of course numbers")
    ap.add_argument("--no-texels", action="store_true",
                    help="emit texture.inc.c symbol tables without texel data")
    ap.add_argument("--verify", action="store_true",
                    help="re-assemble each emitted Gfx[] and check the words")
    args = ap.parse_args()

    want = None
    if args.courses:
        want = {int(x) for x in args.courses.split(",")}

    rom = Rom(SUBJECT)
    dlmap = json.load(open(DLMAP, encoding="utf-8"))
    index = json.load(open(os.path.join(ROOT, "out", "index.json"),
                           encoding="utf-8"))
    course_dirs = {c["course"]: c["dir"] for c in index["courses"]}
    inv = json.load(open(os.path.join(ASSETS, "inventory.json"), encoding="utf-8"))
    mt = ModelTree(rom, dlmap, inv, course_dirs, texels=not args.no_texels)

    by_area = {}
    for source_rec in json.load(open(os.path.join(ASSETS, "dlists.json"),
                                     encoding="utf-8"))["displayLists"]:
        rec = dict(source_rec)
        rec["addr"] = int(rec["addr"], 16)
        by_area.setdefault((rec["course"], rec["area"]), []).append(rec)

    syms = {}
    verify_queue = []
    stats = {"model": 0, "gfx": 0, "vtx": 0, "lights": 0, "tex": 0}
    for (course, area), recs in sorted(by_area.items()):
        if want and course not in want:
            continue
        rec_area = mt.areas.get((course, area))
        if not rec_area:
            continue
        cdir = course_dirs[course]
        adir = os.path.join(LEVELS, cdir, "areas", str(area))
        os.makedirs(adir, exist_ok=True)
        key = "%d_%d" % (course, area)

        prefix = mt.area_prefix(course, area)
        out = ["// Generated by tools/model_tree.py from the area's fast3D data.",
               "// Macro forms follow sm64/levels/<course>/areas/<area>/*/model.inc.c.",
               "// Light order: B3313 loads the ambient (G_MV_L1) before the diffuse",
               "// (G_MV_L0); gsSPLight(&x.l,1)/(&x.a,2) emit the same two commands.",
               ""]
        lpath = os.path.join(ASSETS, "lights", "%d_%d.json" % (course, area))
        light_syms = {}
        if os.path.exists(lpath):
            lights = json.load(open(lpath, encoding="utf-8"))
            light_syms = mt.emit_lights(out, key, lights, prefix)
            stats["lights"] += len(light_syms)

        vpath = os.path.join(ASSETS, "vertices", "%d_%d.json" % (course, area))
        vtx_syms = {}
        if os.path.exists(vpath):
            tables = json.load(open(vpath, encoding="utf-8"))["tables"]
            vtx_syms = mt.emit_vertices(out, tables, prefix)
            stats["vtx"] += len(vtx_syms)

        segs = f3d.Segs({0x0E: (rec_area["row"][0], rec_area["row"][1])})
        area_verify = []
        for rec in sorted(recs, key=lambda r: r["addr"]):
            cmds = f3d.disasm(rom, rec["addr"], segs=segs)[1]
            sym = mt.emit_dl(out, key, rec, cmds, light_syms, vtx_syms, prefix)
            syms["%08X" % rec["addr"]] = sym
            area_verify.append((sym, cmds))
            stats["gfx"] += 1

        model_path = os.path.join(adir, "model.inc.c")
        with open(model_path, "w", newline="\n") as fh:
            fh.write("\n".join(out) + "\n")
        verify_queue.extend((model_path, sym, cmds) for sym, cmds in area_verify)
        stats["model"] += 1

    # Emit one course-local definition for each canonical texture used there.
    rows_by_course = {}
    for row in mt.tex.values():
        if want and row["course"] not in want:
            continue
        rows_by_course.setdefault(row["course"], []).append(row)
    for course in course_dirs:
        rows = rows_by_course.get(course, [])
        cdir = course_dirs[course]
        names = emit_textures(cdir, rows, mt, not args.no_texels)
        stats["tex"] += len(names)

    if args.verify:
        failures = []
        for path, sym, cmds in verify_queue:
            result = verify(rom, path, sym, cmds)
            if result != "ok":
                failures.append("%s: %s" % (sym, result))
        if failures:
            raise SystemExit("Gfx verification failed:\n" + "\n".join(failures[:20]))
        print("verified Gfx[]:", len(verify_queue))

    with open(os.path.join(ASSETS, "model_syms.json"), "w",
              encoding="utf-8") as fh:
        json.dump(syms, fh, indent=1, sort_keys=True)

    actors = build_actors(dlmap, os.path.join(ROOT, "out", "levels"),
                          course_dirs)
    with open(os.path.join(ASSETS, "actors.json"), "w", encoding="utf-8") as fh:
        json.dump(actors, fh, indent=1)

    print("model.inc.c: %d  Gfx[]: %d  Vtx[]: %d  Lights1: %d  Texture[]: %d"
          % (stats["model"], stats["gfx"], stats["vtx"], stats["lights"],
             stats["tex"]))
    if mt.missing:
        print("texture refs without an inventory row: %d (first: %s)"
              % (len(mt.missing), mt.missing[:3]))


if __name__ == "__main__":
    main()
