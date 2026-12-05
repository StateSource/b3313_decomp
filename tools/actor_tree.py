#!/usr/bin/env python3
"""Extract placed B3313 models and PNG textures into actor-oriented folders.

The generated C arrays preserve the ROM's segmented command words. They are
an exact asset extraction, not yet relocated for a standalone source build.
Texture dimensions and palette-less CI previews are documented in actor.json.
"""
from __future__ import annotations

import argparse
import collections
import json
import math
import os
import re
import shutil
import struct
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from rom import Rom  # noqa: E402
import f3d  # noqa: E402
from texexport import DECODERS, SIZ_BYTES  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROM_PATH = os.path.join(ROOT, "b3313v1.0.2 6150ce351a4b5263dfebff62.z64")
LEVELS_OUT = os.path.join(ROOT, "out", "levels")
ACTORS_OUT = os.path.join(ROOT, "actors")
MAX_GEO_COMMANDS = 10000
MAX_GFX_COMMANDS = 200000


def ident(value):
    value = re.sub(r"[^A-Za-z0-9_]", "_", value)
    if not value or value[0].isdigit():
        value = "actor_" + value
    return value


def slug(value):
    value = value.lower().replace("bob-omb", "bobomb")
    value = re.sub(r"\s*\([^)]*\)\s*$", "", value)
    value = re.sub(r"[^a-z0-9]+", "_", value).strip("_")
    return value[:56]


def geo_length(data, addr):
    op, params = data[addr], data[addr + 1]
    if op in (0x01, 0x03, 0x04, 0x05, 0x06, 0x07, 0x09, 0x0B, 0x0C,
              0x17, 0x1B, 0x20):
        return 4
    if op in (0x00, 0x02, 0x0D, 0x0E, 0x16, 0x18, 0x1A, 0x1E):
        return 8
    if op == 0x0A:
        return 12 if params else 8
    if op in (0x11, 0x12, 0x14):
        return 12 if params & 0x80 else 8
    if op in (0x15, 0x19):
        return 8
    if op in (0x08, 0x13):
        return 12
    if op == 0x0F:
        return 20
    if op == 0x10:
        layout = (params >> 4) & 7
        base = 8 if layout == 3 else 12 if layout in (1, 2) else 16
        return base + (4 if params & 0x80 else 0)
    if op == 0x1F:
        return 16
    if op == 0x1C:
        return 12
    if op == 0x1D:
        return 12 if params & 0x80 else 8
    return 4


def geo_references(raw, op, params):
    if op in (0x00, 0x02, 0x15):
        return [("geo" if op in (0x00, 0x02) else "gfx",
                 int.from_bytes(raw[4:8], "big"))]
    if op == 0x13:
        return [("gfx", int.from_bytes(raw[8:12], "big"))]
    if op == 0x10 and params & 0x80:
        return [("gfx", int.from_bytes(raw[-4:], "big"))]
    if op in (0x11, 0x12, 0x14) and params & 0x80:
        return [("gfx", int.from_bytes(raw[8:12], "big"))]
    if op == 0x1D and params & 0x80:
        return [("gfx", int.from_bytes(raw[-4:], "big"))]
    return []


def add_unresolved(package, kind, pointer, source):
    if not pointer:
        return
    item = {"kind": kind, "pointer": "0x%08X" % pointer,
            "source": "0x%08X" % source}
    if item not in package["unresolved"]:
        package["unresolved"].append(item)


def source_segments(record):
    return {
        int(segment, 16): (entry["start"], entry["end"])
        for segment, entry in record.get("segments", {}).items()
    }


def resolve_pointer(segment_map, pointer):
    segment, offset = pointer >> 24, pointer & 0xFFFFFF
    bounds = segment_map.get(segment)
    if bounds is None:
        return None
    start, end = bounds
    address = start + offset
    return address if start <= address < end else None


def segment_end(segment_map, address):
    ends = [end for start, end in segment_map.values()
            if start <= address < end]
    return max(ends) if ends else None


def parse_geo(rom, package, record, segment_map):
    root = record["targetRomOffset"]
    queue = [root]
    visited = set()
    scripts = []
    gfx_roots = set()
    segs = f3d.Segs(segment_map)
    stopped_on_seen = False

    while queue:
        start = queue.pop()
        if start in visited or not (0 <= start < rom.size - 4):
            continue
        end = segment_end(segment_map, start)
        if end is None:
            add_unresolved(package, "geo", record["targetPointer"], start)
            continue
        script_words = []
        addr = start
        ended = False
        stopped_on_seen = False
        for _ in range(MAX_GEO_COMMANDS):
            if addr in visited:
                stopped_on_seen = True
                break
            if not (0 <= addr < min(rom.size - 4, end - 4)):
                break
            visited.add(addr)
            op = rom.u8(addr)
            params = rom.u8(addr + 1)
            length = geo_length(rom.data, addr)
            if addr + length > end:
                break
            raw = rom.read(addr, length)
            if len(raw) != length:
                break
            script_words.extend(
                int.from_bytes(raw[i:i + 4], "big")
                for i in range(0, length, 4)
            )
            for kind, pointer in geo_references(raw, op, params):
                if not pointer:
                    continue
                target = segs.resolve(pointer >> 24, pointer & 0xFFFFFF)
                if target is None:
                    add_unresolved(package, kind, pointer, addr)
                elif kind == "geo":
                    queue.append(target)
                else:
                    gfx_roots.add(target)
            addr += length
            if op in (0x01, 0x03):
                ended = True
                break
        if script_words:
            scripts.append({
                "address": start,
                "words": script_words,
                "ended": ended,
            })
        if not ended and not stopped_on_seen:
            package["truncatedGeoScripts"] += 1

    for script in scripts:
        package["geoScripts"][script["address"]] = script
    return gfx_roots


def extract_gfx(rom, package, roots, segment_map):
    segs = f3d.Segs(segment_map)
    queue = sorted(roots, reverse=True)
    visited = set()
    while queue:
        start = queue.pop()
        if start in visited or not (0 <= start < rom.size - 8):
            continue
        end = segment_end(segment_map, start)
        if end is None:
            add_unresolved(package, "gfx", 0, start)
            continue
        visited.add(start)
        decoded = f3d.disasm(
            rom, start,
            max_cmds=min(MAX_GFX_COMMANDS, max(1, (end - start) // 8)),
            segs=segs
        )[1]
        decoded_by_addr = {command["addr"]: command for command in decoded}
        words = []
        addr = start
        ended = False
        limit = min(MAX_GFX_COMMANDS, max(0, (end - start) // 8))
        for _ in range(limit):
            raw = rom.read(addr, 8)
            if len(raw) != 8:
                break
            w0, w1 = struct.unpack(">II", raw)
            words.append((w0, w1))
            op = w0 >> 24
            command = decoded_by_addr.get(addr)
            if command is not None:
                _collect_gfx_references(package, command, segment_map)
            if op == 0x06:
                if w1:
                    target = resolve_pointer(segment_map, w1)
                    if target is None:
                        add_unresolved(package, "gfx", w1, addr)
                    else:
                        queue.append(target)
                if w0 & 0x00010000:
                    ended = True
                    break
            if op == 0xB8:
                ended = True
                break
            addr += 8
        package["displayLists"][start] = {
            "words": words,
            "ended": ended,
        }
        _flush_texture(package)
        if not ended:
            package["truncatedDisplayLists"] += 1


def _collect_gfx_references(package, command, segment_map):
    name = command["name"]
    file_addr = command.get("file")
    if name == "G_VTX":
        if file_addr is None:
            add_unresolved(package, "vertex", _segptr(command), command["addr"])
        else:
            count = command["vtx"]["n"]
            bounds = segment_map.get(command["seg"])
            if bounds and file_addr + count * f3d.Vtx_SIZE <= bounds[1]:
                package["vertices"][(file_addr, count)] = None
            else:
                add_unresolved(package, "vertex", _segptr(command), command["addr"])
    elif name == "G_MOVEMEM":
        if file_addr is None:
            add_unresolved(package, "light", _segptr(command), command["addr"])
        else:
            segment = command.get("seg")
            bounds = segment_map.get(segment)
            if bounds:
                base = bounds[0] + ((command["off"] // f3d.LIGHTS1_SIZE)
                                    * f3d.LIGHTS1_SIZE)
                if base + f3d.LIGHTS1_SIZE <= bounds[1]:
                    package["lights"][base] = None
    elif name == "G_SETTIMG":
        if package["pendingTexture"] is not None:
            _flush_texture(package)
        info = command["settimg"]
        package["pendingTexture"] = {
            "address": file_addr,
            "segment": command.get("seg"),
            "offset": command.get("off"),
            "fmt": info["fmt"],
            "siz": info["siz"],
            "imageWidth": info["width"],
            "bytes": 0,
            "source": command["addr"],
            "segmentEnd": segment_map.get(command.get("seg"), (0, 0))[1],
            "line": 0,
            "tileSize": None,
        }
        if file_addr is None:
            add_unresolved(package, "texture", _segptr(command), command["addr"])
    elif name == "G_LOADBLOCK" and package["pendingTexture"] is not None:
        load_bytes = (command["loadblock"]["lrs"] + 1) * 2
        package["pendingTexture"]["bytes"] = max(
            package["pendingTexture"]["bytes"], load_bytes
        )
    elif name == "G_SETTILE" and package["pendingTexture"] is not None:
        tile = command["settile"]
        if tile["tile"] == 0:
            package["pendingTexture"]["line"] = tile["line"]
    elif name == "G_SETTILESIZE" and package["pendingTexture"] is not None:
        tile_size = command["settilesize"]
        if tile_size["tile"] == 0:
            package["pendingTexture"]["tileSize"] = tile_size


def _segptr(command):
    if "seg" not in command:
        return 0
    return (command["seg"] << 24) | command.get("off", 0)


def _flush_texture(package):
    texture = package["pendingTexture"]
    package["pendingTexture"] = None
    if texture is None or texture["address"] is None or texture["bytes"] <= 0:
        return
    if texture["address"] + texture["bytes"] > texture["segmentEnd"]:
        package["truncatedTextures"] += 1
        return
    key = (texture["address"], texture["bytes"], texture["fmt"], texture["siz"])
    package["textures"][key] = texture


def geo_source(package, folder_slug):
    lines = ["// Generated by tools/actor_tree.py; raw GeoLayout words from ROM.", ""]
    for index, script in enumerate(sorted(package["geoScripts"].values(),
                                         key=lambda row: row["address"])):
        name = "%s_geo_%02d" % (ident(folder_slug), index)
        lines.append("// ROM address 0x%08X" % script["address"])
        lines.append("const GeoLayout %s[] = {" % name)
        words = script["words"]
        for i in range(0, len(words), 4):
            lines.append("    " + ", ".join("0x%08X" % word
                                             for word in words[i:i + 4]) + ",")
        lines.extend(["};", ""])
    return "\n".join(lines)


def model_source(package, folder_slug):
    prefix = ident(folder_slug)
    lines = [
        "// Generated by tools/actor_tree.py; raw segmented model data from ROM.",
        "// Pointer words remain in their original ROM segment namespace.",
        "",
    ]

    for index, ((address, count), _value) in enumerate(
            sorted(package["vertices"].items())):
        vertices = f3d.decode_vtx(package["rom"], address, count)
        if len(vertices) != count:
            continue
        name = "%s_vtx_%02d" % (prefix, index)
        lines.append("// ROM address 0x%08X" % address)
        lines.append("ALIGNED8 static const Vtx %s[] = {" % name)
        for vertex in vertices:
            lines.append(
                "    {{{%5d, %5d, %5d}, 0, {%5d, %5d}, "
                "{0x%02X, 0x%02X, 0x%02X, 0x%02X}}},"
                % (vertex["x"], vertex["y"], vertex["z"],
                   vertex["s"], vertex["t"], vertex["r"] & 0xFF,
                   vertex["g"] & 0xFF, vertex["b"] & 0xFF,
                   vertex["a"] & 0xFF)
            )
        lines.extend(["};", ""])

    for index, (address, _value) in enumerate(sorted(package["lights"].items())):
        light = f3d.decode_lights1(package["rom"], address)
        if light is None:
            continue
        ambient = light["ambient"]["col"]
        diffuse = light["diffuse"][0]
        color, direction = diffuse["col"], diffuse["dir"]
        name = "%s_lights_%02d" % (prefix, index)
        lines.append("// ROM address 0x%08X" % address)
        lines.append("static const Lights1 %s =" % name)
        lines.append(
            "    gdSPDefLights1(0x%02X, 0x%02X, 0x%02X, "
            "0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X);"
            % (ambient[0], ambient[1], ambient[2],
               color[0], color[1], color[2],
               direction[0] & 0xFF, direction[1] & 0xFF,
               direction[2] & 0xFF)
        )
        lines.append("")

    for index, (address, display_list) in enumerate(
            sorted(package["displayLists"].items())):
        name = "%s_dl_%04d" % (prefix, index)
        lines.append("// ROM address 0x%08X" % address)
        lines.append("const Gfx %s[] = {" % name)
        for w0, w1 in display_list["words"]:
            lines.append("    {{0x%08X, 0x%08X}}," % (w0, w1))
        lines.extend(["};", ""])
    return "\n".join(lines)


def _texture_dimensions(texture):
    size = texture["bytes"]
    fmt, siz = texture["fmt"], texture["siz"]
    tile = texture.get("tileSize")
    if (fmt, siz) == ("CI", "16b") and tile:
        width, height = tile["w"], tile["h"]
        if width > 0 and height > 0 and size == width * height:
            return width, height, "tile size (8-bit CI indices)"

    bpp = SIZ_BYTES.get(siz)
    if bpp is None:
        return None
    candidates = []
    if tile and tile["w"] > 0:
        candidates.append((tile["w"], tile["h"], "tile size"))
    line = texture.get("line", 0)
    if line > 0:
        candidates.append((int(line * 8 / bpp), None, "tile line"))
    image_width = texture.get("imageWidth", 0)
    if image_width > 0:
        candidates.append((image_width, None, "image width"))

    for require_tile_height in (True, False):
        for width, tile_height, source in candidates:
            if width <= 0 or size % (width * bpp):
                continue
            height = int(size / (width * bpp))
            if height <= 0:
                continue
            if (require_tile_height and tile_height is not None
                    and height != tile_height):
                continue
            if tile_height is not None and height != tile_height:
                source += " (height derived from load size)"
            return width, height, source

    pixel_count = size / bpp
    if pixel_count.is_integer():
        pixel_count = int(pixel_count)
        square_side = math.isqrt(pixel_count)
        if square_side * square_side == pixel_count:
            return square_side, square_side, "inferred square from texel count"
        factor_pairs = []
        width = 1
        while width * width <= pixel_count:
            height, remainder = divmod(pixel_count, width)
            if (remainder == 0 and width & (width - 1) == 0
                    and height & (height - 1) == 0):
                factor_pairs.append((width, height))
            width *= 2
        if factor_pairs:
            width, height = factor_pairs[-1]
            return width, height, "inferred closest power-of-two aspect ratio"
    return None


def _texture_pixels(texture, raw, width, height):
    count = width * height
    decoder = DECODERS.get((texture["fmt"], texture["siz"]))
    if decoder is not None:
        return decoder(raw, count), "RGBA"
    if (texture["fmt"], texture["siz"]) == ("CI", "16b") and len(raw) == count:
        pixels = bytearray(count * 4)
        for index, value in enumerate(raw):
            start = index * 4
            pixels[start:start + 4] = bytes((value, value, value, 255))
        return bytes(pixels), "CI indices as grayscale; palette not captured"
    raise ValueError(
        "Cannot decode actor texture %s/%s at ROM 0x%08X"
        % (texture["fmt"], texture["siz"], texture["address"])
    )


def _write_textures(rom, package, folder, folder_slug):
    texdir = os.path.join(folder, "textures")
    os.makedirs(texdir, exist_ok=True)
    records = []
    for index, (key, texture) in enumerate(sorted(package["textures"].items())):
        address, size, fmt, siz = key
        raw = rom.read(address, size)
        if len(raw) != size:
            package["truncatedTextures"] += 1
            continue
        dimensions = _texture_dimensions(texture)
        if dimensions is None:
            raise ValueError(
                "Cannot determine dimensions for actor texture %s/%s at ROM 0x%08X"
                % (fmt, siz, address)
            )
        width, height, dimension_source = dimensions
        rgba, png_encoding = _texture_pixels(texture, raw, width, height)
        filename = "%s_tex_%03d_%s_%s.png" % (
            ident(folder_slug), index, fmt.lower(), siz.lower()
        )
        Image.frombytes("RGBA", (width, height), rgba).save(
            os.path.join(texdir, filename)
        )
        records.append({
            "address": "0x%08X" % address,
            "bytes": size,
            "format": fmt,
            "size": siz,
            "width": width,
            "height": height,
            "dimensionSource": dimension_source,
            "pngEncoding": png_encoding,
            "sourceCommand": "0x%08X" % texture["source"],
            "file": ("textures/" + filename),
        })
    return records


def _actor_name(package):
    names = [(name, count) for name, count in package["behaviors"].items()
             if name and name != "Unknown behavior"]
    if names:
        return sorted(names, key=lambda row: (-row[1], row[0]))[0][0]
    return "model_%03x" % min(package["modelIDs"])


def _add_model_record(groups, record, placements):
    model_id = record["modelID"]
    if not model_id:
        return
    key = (record["kind"], record["targetPointer"], record["targetRomOffset"])
    package = groups.setdefault(key, {
        "kind": record["kind"],
        "targetPointer": record["targetPointer"],
        "targetRomOffset": record["targetRomOffset"],
        "modelIDs": set(),
        "links": set(),
        "records": [],
        "behaviors": collections.Counter(),
        "placements": [],
        "geoScripts": {},
        "displayLists": {},
        "vertices": {},
        "lights": {},
        "textures": {},
        "unresolved": [],
        "truncatedGeoScripts": 0,
        "truncatedDisplayLists": 0,
        "truncatedTextures": 0,
        "pendingTexture": None,
    })
    course = record["course"]
    link = (course, model_id)
    package["modelIDs"].add(model_id)
    package["records"].append(record)
    if link not in package["links"]:
        package["links"].add(link)
        package["behaviors"].update(placements[link]["behaviors"])
        package["placements"].extend(placements[link]["placements"])


def _collect_package(rom, package):
    maps_seen = set()
    for record in package["records"]:
        mapping = source_segments(record)
        signature = tuple(sorted(
            (segment, bounds[0], bounds[1]) for segment, bounds in mapping.items()
        ))
        if signature in maps_seen:
            continue
        maps_seen.add(signature)
        pointer = record["targetPointer"]
        address = resolve_pointer(mapping, pointer)
        if address != record["targetRomOffset"]:
            raise ValueError(
                "model pointer 0x%08X resolves to %s, expected %s"
                % (pointer, address, record["targetRomOffset"])
            )
        if record["kind"] == "geoLayout":
            roots = parse_geo(rom, package, record, mapping)
        else:
            roots = {record["targetRomOffset"]}
        extract_gfx(rom, package, roots, mapping)
    _flush_texture(package)


def _package_json(package, folder_slug):
    return {
        "format": "B3313 raw actor asset extraction",
        "name": _actor_name(package),
        "folder": folder_slug,
        "modelIDs": ["0x%03X" % value for value in sorted(package["modelIDs"])],
        "behaviors": [
            {"name": name, "placements": count}
            for name, count in sorted(package["behaviors"].items())
        ],
        "sources": [
            {
                "course": record["course"],
                "modelID": "0x%03X" % record["modelID"],
                "kind": record["kind"],
                "command": "0x%02X" % record["command"],
                "globalModel": bool(record.get("globalModel")),
                "commandOffset": "0x%08X" % record["offset"],
                "targetPointer": "0x%08X" % record["targetPointer"],
                "targetRomOffset": "0x%08X" % record["targetRomOffset"],
                "segments": {
                    segment: {
                        "start": "0x%08X" % entry["start"],
                        "end": "0x%08X" % entry["end"],
                    }
                    for segment, entry in sorted(record.get("segments", {}).items())
                },
            }
            for record in package["records"]
        ],
        "placements": package["placements"],
        "geoLayouts": [
            {"romAddress": "0x%08X" % row["address"],
             "words": len(row["words"]), "terminated": row["ended"]}
            for row in sorted(package["geoScripts"].values(),
                              key=lambda item: item["address"])
        ],
        "displayLists": [
            {"romAddress": "0x%08X" % address,
             "commands": len(item["words"]), "terminated": item["ended"]}
            for address, item in sorted(package["displayLists"].items())
        ],
        "vertices": [
            {"romAddress": "0x%08X" % address, "count": count}
            for address, count in sorted(package["vertices"])
        ],
        "textures": package["textureRecords"],
        "unresolvedPointers": package["unresolved"],
        "truncatedGeoScripts": package["truncatedGeoScripts"],
        "truncatedDisplayLists": package["truncatedDisplayLists"],
        "truncatedTextures": package["truncatedTextures"],
    }


def _write_package(rom, package, folder_slug):
    folder = os.path.join(ACTORS_OUT, folder_slug)
    os.makedirs(folder, exist_ok=True)
    package["textureRecords"] = _write_textures(rom, package, folder, folder_slug)
    old_metadata_path = os.path.join(folder, "actor.json")
    if os.path.isfile(old_metadata_path):
        with open(old_metadata_path, encoding="utf-8") as fh:
            old_metadata = json.load(fh)
        if (old_metadata.get("format") == "B3313 raw actor asset extraction"
                and old_metadata.get("folder") == folder_slug):
            current_textures = {row["file"] for row in package["textureRecords"]}
            texdir = os.path.join(folder, "textures")
            for old_texture in old_metadata.get("textures", []):
                old_name = old_texture.get("file", "")
                if old_name in current_textures:
                    continue
                if (os.path.dirname(old_name) != "textures"
                        or os.path.basename(old_name) != old_name.split("/")[-1]):
                    continue
                old_path = os.path.abspath(os.path.join(folder, old_name))
                if os.path.commonpath([texdir, old_path]) == os.path.abspath(texdir):
                    if os.path.isfile(old_path):
                        os.remove(old_path)
    geofile = os.path.join(folder, "geo.inc.c")
    with open(geofile, "w", newline="\n") as fh:
        fh.write(geo_source(package, folder_slug) + "\n")
    package["rom"] = rom
    model_file = os.path.join(folder, "model.inc.c")
    with open(model_file, "w", newline="\n") as fh:
        fh.write(model_source(package, folder_slug) + "\n")
    metadata = _package_json(package, folder_slug)
    with open(os.path.join(folder, "actor.json"), "w", encoding="utf-8") as fh:
        json.dump(metadata, fh, indent=1)
        fh.write("\n")
    return metadata


def build():
    rom = Rom(ROM_PATH)
    index_path = os.path.join(ACTORS_OUT, "actor_index.json")
    previous_folders = []
    if os.path.isfile(index_path):
        with open(index_path, encoding="utf-8") as fh:
            previous_folders = [
                row["folder"] for row in json.load(fh).get("actors", [])
                if isinstance(row.get("folder"), str)
            ]
    groups = {}
    placements = collections.defaultdict(
        lambda: {"behaviors": collections.Counter(), "placements": []}
    )
    model_pairs = set()
    for name in sorted(os.listdir(LEVELS_OUT)):
        path = os.path.join(LEVELS_OUT, name, "levels.json")
        if not os.path.isfile(path):
            continue
        with open(path, encoding="utf-8") as fh:
            data = json.load(fh)
        course = data["course"]
        for area_key, area in data.get("areas", {}).items():
            for obj in area.get("objects", []):
                model_id = obj.get("modelID")
                if not model_id:
                    continue
                link = (course, model_id)
                behavior_name = obj.get("name") or "Unknown behavior"
                placements[link]["behaviors"][behavior_name] += 1
                placements[link]["placements"].append({
                    "course": course,
                    "area": int(area_key),
                    "modelID": "0x%03X" % model_id,
                    "behavior": "0x%08X" % obj["behavior"],
                    "behaviorName": behavior_name,
                    "offset": obj.get("offset"),
                    "position": [obj.get("x"), obj.get("y"), obj.get("z")],
                    "rotation": [obj.get("rx"), obj.get("ry"), obj.get("rz")],
                    "bparams": obj.get("bparams", [0, 0, 0, 0]),
                })
        for record in data.get("models", []):
            record["course"] = course
            if record["modelID"]:
                model_pairs.add((course, record["modelID"]))
            if (course, record["modelID"]) in placements:
                if record.get("targetRomOffset") is None:
                    continue
                _add_model_record(groups, record, placements)

    with open(os.path.join(ROOT, "out", "index.json"), encoding="utf-8") as fh:
        export_index = json.load(fh)
    global_by_id = collections.defaultdict(list)
    for record in export_index.get("globalModels", []):
        if record.get("modelID"):
            global_by_id[record["modelID"]].append(record)
    ambiguous_global_pairs = set()
    unresolved_global_pairs = set()
    for course, model_id in sorted(placements):
        pair = (course, model_id)
        if pair in model_pairs:
            continue
        candidates = global_by_id.get(model_id, [])
        if not candidates:
            continue
        if any(record.get("targetRomOffset") is None for record in candidates):
            unresolved_global_pairs.add(pair)
            continue
        targets = {
            (record["kind"], record["targetPointer"], record["targetRomOffset"])
            for record in candidates
        }
        if len(targets) != 1:
            ambiguous_global_pairs.add(pair)
            continue
        for record in candidates:
            linked = dict(record)
            linked["course"] = course
            linked["globalModel"] = True
            _add_model_record(groups, linked, placements)

    actor_packages = {}
    for package in groups.values():
        package["name"] = _actor_name(package)
        base = slug(package["name"]) or "model_%03x" % min(package["modelIDs"])
        package["folderSlug"] = base
        _collect_package(rom, package)
        actor = actor_packages.setdefault(base, {
            "name": package["name"],
            "modelIDs": set(),
            "links": set(),
            "records": [],
            "behaviors": collections.Counter(),
            "placementsByKey": {},
            "geoScripts": {},
            "displayLists": {},
            "vertices": {},
            "lights": {},
            "textures": {},
            "unresolved": [],
            "truncatedGeoScripts": 0,
            "truncatedDisplayLists": 0,
            "truncatedTextures": 0,
            "pendingTexture": None,
        })
        actor["modelIDs"].update(package["modelIDs"])
        actor["links"].update(package["links"])
        actor["behaviors"].update(package["behaviors"])
        for record in package["records"]:
            key = (record["course"], record["modelID"], record["offset"])
            if not any((old["course"], old["modelID"], old["offset"]) == key
                       for old in actor["records"]):
                actor["records"].append(record)
        for placement in package["placements"]:
            key = (placement["course"], placement["area"], placement["offset"],
                   placement["behavior"])
            actor["placementsByKey"][key] = placement
        actor["geoScripts"].update(package["geoScripts"])
        actor["displayLists"].update(package["displayLists"])
        actor["vertices"].update(package["vertices"])
        actor["lights"].update(package["lights"])
        actor["textures"].update(package["textures"])
        for unresolved in package["unresolved"]:
            if unresolved not in actor["unresolved"]:
                actor["unresolved"].append(unresolved)
        actor["truncatedGeoScripts"] += package["truncatedGeoScripts"]
        actor["truncatedDisplayLists"] += package["truncatedDisplayLists"]
        actor["truncatedTextures"] += package["truncatedTextures"]

    index = []
    stats = collections.Counter()
    for folder_slug, package in sorted(actor_packages.items()):
        package["placements"] = list(package.pop("placementsByKey").values())
        package["placements"].sort(key=lambda row: (
            row["course"], row["area"], row["offset"] or 0
        ))
        package["behaviors"] = collections.Counter(
            row["behaviorName"] for row in package["placements"]
        )
        package["name"] = _actor_name(package)
        package["textureRecords"] = []
        metadata = _write_package(rom, package, folder_slug)
        sources = {
            (row["targetPointer"], row["targetRomOffset"])
            for row in package["records"]
        }
        index.append({
            "folder": folder_slug,
            "name": package["name"],
            "modelIDs": metadata["modelIDs"],
            "sourceTargets": [
                {"pointer": "0x%08X" % pointer,
                 "romOffset": "0x%08X" % offset}
                for pointer, offset in sorted(sources)
            ],
            "placements": len(package["placements"]),
            "displayLists": len(package["displayLists"]),
            "textures": len(package["textures"]),
            "unresolvedPointers": len(package["unresolved"]),
        })
        stats["actors"] += 1
        stats["placements"] += len(package["placements"])
        stats["displayLists"] += len(package["displayLists"])
        stats["geoLayouts"] += len(package["geoScripts"])
        stats["textures"] += len(package["textures"])
        stats["unresolved"] += len(package["unresolved"])

    loaded_pairs = set()
    for package in groups.values():
        loaded_pairs.update(package["links"])
    unresolved = []
    for course, model_id in sorted(set(placements) - loaded_pairs):
        pair = (course, model_id)
        if pair in model_pairs:
            reason = "course model-load target is unresolved"
        elif pair in ambiguous_global_pairs:
            reason = "ambiguous global model-load targets"
        elif pair in unresolved_global_pairs:
            reason = "global model-load target is unresolved"
        else:
            reason = "no course or global model-load record"
        unresolved.append({
            "course": course,
            "modelID": "0x%03X" % model_id,
            "reason": reason,
            "behaviors": [
                {"name": name, "placements": count}
                for name, count in sorted(
                    placements[(course, model_id)]["behaviors"].items()
                )
            ],
        })
    output = {
        "format": "B3313 actor asset index",
        "actors": index,
        "unresolvedModelPairs": unresolved,
    }
    os.makedirs(ACTORS_OUT, exist_ok=True)
    keep_folders = {row["folder"] for row in index}
    removed = 0
    for folder_slug in sorted(set(previous_folders) - keep_folders):
        if (not folder_slug or os.path.basename(folder_slug) != folder_slug
                or folder_slug in (".", "..")):
            continue
        folder = os.path.abspath(os.path.join(ACTORS_OUT, folder_slug))
        if os.path.commonpath([os.path.abspath(ACTORS_OUT), folder]) != os.path.abspath(ACTORS_OUT):
            continue
        actor_file = os.path.join(folder, "actor.json")
        model_file = os.path.join(folder, "model.inc.c")
        geo_file = os.path.join(folder, "geo.inc.c")
        if not (os.path.isfile(actor_file) and os.path.isfile(model_file)
                and os.path.isfile(geo_file)):
            continue
        with open(actor_file, encoding="utf-8") as fh:
            old_metadata = json.load(fh)
        with open(model_file, encoding="utf-8") as fh:
            model_header = fh.readline()
        with open(geo_file, encoding="utf-8") as fh:
            geo_header = fh.readline()
        if (old_metadata.get("format") != "B3313 raw actor asset extraction"
                or old_metadata.get("folder") != folder_slug
                or "Generated by tools/actor_tree.py" not in model_header
                or "Generated by tools/actor_tree.py" not in geo_header):
            continue
        shutil.rmtree(folder)
        removed += 1
    with open(os.path.join(ACTORS_OUT, "actor_index.json"), "w",
              encoding="utf-8") as fh:
        json.dump(output, fh, indent=1)
        fh.write("\n")
    print("actors:", stats["actors"],
          "placements:", stats["placements"],
          "GeoLayout arrays:", stats["geoLayouts"],
          "Gfx arrays:", stats["displayLists"],
          "textures:", stats["textures"],
          "unresolved pointers:", stats["unresolved"],
          "stale generated folders removed:", removed)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", help="output directory (defaults to actors/)")
    args = parser.parse_args()
    global ACTORS_OUT
    if args.out:
        ACTORS_OUT = os.path.abspath(args.out)
    build()


if __name__ == "__main__":
    main()
