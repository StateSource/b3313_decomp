"""Dump all 852 B3313 fast3D display lists plus their vertex/light tables.

Driven by build/dlmap.json (see tools/dlmap.py), which records for every one of
the 393 areas the live segment table and the area's asset-blob row
(seg0x19 base + 0x5F00 + area*0x10).  Segment 0x0E is rebound per area to that
blob so that every G_VTX / G_SETTIMG / G_MOVEMEM operand resolves.

Outputs:
  out/assets/dlists/<course>_<area>_L<layer>_<addr>.dl.txt   annotated listing
  out/assets/dlists/<course>_<area>_L<layer>_<addr>.bin      raw 8-byte commands
  out/assets/vertices/<course>_<area>.json                   decoded Vtx tables
  out/assets/lights/<course>_<area>.json                     SM64 Lights1 sets
  out/assets/dlists.json                                     index
"""
import json
import os
import sys

from rom import Rom
from f3d import (disasm, Segs, decode_vtx, decode_light, decode_ambient,
                 decode_lights1, LIGHTS1_SIZE)

DLMAP = os.path.join("build", "dlmap.json")
DL_DIR = os.path.join("out", "assets", "dlists")
VT_DIR = os.path.join("out", "assets", "vertices")
LT_DIR = os.path.join("out", "assets", "lights")
INDEX = os.path.join("out", "assets", "dlists.json")


def main():
    rom = Rom()
    m = json.load(open(DLMAP))
    areas = {(a["course"], a["area"]): a for a in m["areas"]}
    for d in (DL_DIR, VT_DIR, LT_DIR):
        os.makedirs(d, exist_ok=True)

    by_area = {}
    for dl in m["dls"]:
        by_area.setdefault(tuple(dl["area"]), []).append(dl)

    index = []
    n_vtx_cmds = n_verts = n_lights = 0
    for key, dls in sorted(by_area.items()):
        course, area = key
        a = areas[key]
        lo, hi = a["row"][0], a["row"][1]
        segs = Segs({0x0E: (lo, hi)})

        vtx_seen = {}
        light_seen = {}
        for dl in sorted(dls, key=lambda d: (d["layer"], d["addr"])):
            lines, cmds = disasm(rom, dl["addr"], segs=segs)
            name = "%d_%d_L%d_%08X" % (course, area, dl["layer"], dl["addr"])
            with open(os.path.join(DL_DIR, name + ".dl.txt"), "w") as fh:
                fh.write("B3313 fast3D display list  course %d area %d layer "
                         "%d  file 0x%08X  seg 0x%02X+0x%06X\n"
                         % (course, area, dl["layer"], dl["addr"],
                            dl["seg"], dl["off"]))
                fh.write("area asset blob (seg 0x0E): 0x%08X .. 0x%08X\n\n"
                         % (lo, hi))
                fh.write("addr      w0       w1       command\n")
                fh.write("-" * 72 + "\n")
                fh.write("\n".join(lines) + "\n")
            end = cmds[-1]["addr"] + 8 if cmds else dl["addr"]
            with open(os.path.join(DL_DIR, name + ".bin"), "wb") as fh:
                fh.write(rom.read(dl["addr"], end - dl["addr"]))

            vc = sum(1 for c in cmds if c["name"] == "G_VTX")
            n_vtx_cmds += vc
            for c in cmds:
                if c["name"] == "G_VTX" and c.get("file") is not None:
                    vtx_seen.setdefault(c["file"], c["vtx"]["n"])
                elif c["name"] == "G_MOVEMEM" and c.get("file") is not None:
                    light_seen[c["file"]] = c["movemem"]["indexName"]
            index.append({"name": name, "course": course, "area": area,
                          "layer": dl["layer"], "addr": "0x%08X" % dl["addr"],
                          "seg": "0x%02X" % dl["seg"],
                          "off": "0x%06X" % dl["off"],
                          "cmds": len(cmds), "bytes": end - dl["addr"],
                          "tris": sum(1 for c in cmds if c["name"] == "G_TRI1"),
                          "vtx_cmds": vc,
                          "textures": sum(1 for c in cmds
                                          if c["name"] == "G_SETTIMG"),
                          "end": "0x%08X" % (end - 8)})

        # vertex tables: merge overlapping streams (a G_VTX stream can be
        # re-issued, and streams may abut each other).
        tables = []
        for off in sorted(vtx_seen):
            n = vtx_seen[off]
            if tables and off <= tables[-1]["end"]:
                tables[-1]["end"] = max(tables[-1]["end"], off + n * 16)
                tables[-1]["count"] = (tables[-1]["end"] - tables[-1]["off"]) // 16
            else:
                tables.append({"off": off, "end": off + n * 16, "count": n})
        out = []
        for t in tables:
            cnt = t["count"]
            verts = decode_vtx(rom, t["off"], cnt)
            n_verts += len(verts)
            out.append({"segOff": "0x%06X" % (t["off"] - lo),
                        "file": "0x%08X" % t["off"], "count": cnt,
                        "verts": verts})
        json.dump({"course": course, "area": area,
                   "blob": ["0x%08X" % lo, "0x%08X" % hi], "tables": out},
                  open(os.path.join(VT_DIR, "%d_%d.json" % (course, area)), "w"))

        # The G_MOVEMEM light loads are the two halves of one or more SM64
        # Lights1 records at the head of the area blob: G_MV_L1 (0x88) reads
        # the 8-byte Ambient plus the first 8 bytes of the Light, and
        # G_MV_L0 (0x86) reads the Light itself.  Group the observed load
        # addresses back into whole records.
        sets = {}
        for off in sorted(light_seen):
            base = lo + ((off - lo) // LIGHTS1_SIZE) * LIGHTS1_SIZE
            sets.setdefault(base, set()).add(light_seen[off])
        lights = []
        for base in sorted(sets):
            lg = decode_lights1(rom, base)
            if lg is None:
                continue
            n_lights += 1
            lights.append({"set": base - lo,
                           "segOff": "0x%06X" % (base - lo),
                           "file": "0x%08X" % base,
                           "loaded": sorted(sets[base]), **lg})
        json.dump({"course": course, "area": area, "lights": lights},
                  open(os.path.join(LT_DIR, "%d_%d.json" % (course, area)), "w"))

    json.dump({"displayLists": index}, open(INDEX, "w"), indent=1)
    print("lists: %d  G_VTX cmds: %d  verts decoded: %d  lights: %d"
          % (len(index), n_vtx_cmds, n_verts, n_lights))
    print("wrote", INDEX)
    return 0


if __name__ == "__main__":
    sys.exit(main())
