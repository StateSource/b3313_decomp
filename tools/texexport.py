"""Export every texture referenced by the 852 B3313 fast3D display lists.

Segment model (verified by tools/texprobe.py): for an area whose live seg-0x19
base is B, the area's asset blob is the four-word row at B + 0x5F00 + area*0x10,
and words 0/1 of that row are the [start,end) file offsets that segment 0x0E
points at for that area.  Every G_SETTIMG / G_VTX / G_MOVEMEM in that area's
display lists resolves inside that window.

Image extent comes from G_SETTIMG (fmt/siz/width) + G_SETTILESIZE (qu102
uls..lrt => w,h); G_DPLoadBlock's length is then exactly w*h*bpp bytes.

Writes out/assets/textures/<course>_<area>_<off>.png and out/assets/inventory.json.
"""
import json
import hashlib
import collections
import os
import struct
import sys

from PIL import Image

from rom import Rom
from f3d import disasm, Segs, FMT, SIZ_NAME

DLMAP = os.path.join("build", "dlmap.json")
OUT_DIR = os.path.join("out", "assets", "textures")
INV = os.path.join("out", "assets", "inventory.json")

SIZ_BYTES = {"4b": 0.5, "8b": 1, "16b": 2, "32b": 4}


def _u16(px, n):
    """N64 texels are big-endian 16-bit words; px is raw bytes."""
    return struct.unpack(">%dH" % n, bytes(px[:n * 2]))


def decode_rgba16(px, n):
    out = bytearray(n * 4)
    for i, v in enumerate(_u16(px, n)):
        r = (v >> 11) & 31
        g = (v >> 6) & 31
        b = (v >> 1) & 31
        a = 255 if (v & 1) else 0
        out[i * 4:i * 4 + 4] = bytes((r * 255 // 31, g * 255 // 31,
                                      b * 255 // 31, a))
    return bytes(out)


def decode_rgba32(px, n):
    return bytes(px[0:n * 4])


def decode_ia16(px, n):
    out = bytearray(n * 4)
    for i, v in enumerate(_u16(px, n)):
        i8 = (v >> 8) & 0xFF
        a = v & 0xFF
        out[i * 4:i * 4 + 4] = bytes((i8, i8, i8, a))
    return bytes(out)


def decode_ia8(px, n):
    out = bytearray(n * 4)
    for i in range(n):
        v = px[i]
        i8 = (v >> 4) * 17
        a = (v & 15) * 17
        out[i * 4:i * 4 + 4] = bytes((i8, i8, i8, a))
    return bytes(out)


def decode_i8(px, n):
    out = bytearray(n * 4)
    for i in range(n):
        v = px[i]
        out[i * 4:i * 4 + 4] = bytes((v, v, v, 255))
    return bytes(out)


def decode_i4(px, n):
    out = bytearray(n * 4)
    for i in range(n):
        g = (px[i] >> 4) * 17
        out[i * 4:i * 4 + 4] = bytes((g, g, g, 255))
    return bytes(out)


DECODERS = {
    ("RGBA", "16b"): decode_rgba16,
    ("RGBA", "32b"): decode_rgba32,
    ("IA", "16b"): decode_ia16,
    ("IA", "8b"): decode_ia8,
    ("I", "8b"): decode_i8,
    ("I", "4b"): decode_i4,
}


def main():
    rom = Rom()
    m = json.load(open(DLMAP))
    areas = {(a["course"], a["area"]): a for a in m["areas"]}

    tex = {}
    order = []
    for dl in m["dls"]:
        key = tuple(dl["area"])
        a = areas[key]
        if dl["seg"] != 0x0E or not a["row"][0]:
            continue
        lo, hi = a["row"][0], a["row"][1]
        segs = Segs({0x0E: (lo, hi)})
        _, cmds = disasm(rom, dl["addr"], segs=segs)
        # A texture load is SETTIMG -> SETTILE(t7) -> LOADBLOCK -> SETTILE(t0)
        # -> SETTILESIZE(t0); the size command trails the load, so buffer.
        pending = None

        def flush(p):
            if p is None or p.get("img") is None or p.get("lb") is None:
                return
            si = p["img"]["settimg"]
            fmt, siz = si["fmt"], si["siz"]
            bpp = SIZ_BYTES.get(siz)
            lb, ts, rt = p["lb"], p.get("ts"), p.get("rt")
            if bpp is None:
                return
            # B3313 packs G_DPLoadBlock's length in 16-bit halfwords.
            nbytes = (lb["lrs"] + 1) * 2
            cands = []
            if ts:
                cands.append(ts["w"])
            if rt and rt["line"]:
                cands.append(rt["line"] * 8 // bpp)
            w = h = 0
            for cw in [x for x in cands if x and x > 0]:
                if nbytes % int(cw * bpp):
                    continue
                ch = nbytes // int(cw * bpp)
                if ts and ch != ts["h"]:
                    continue
                w, h = cw, ch
                break
            if not w or not h:
                for cw in [x for x in cands if x and x > 0]:
                    if nbytes % int(cw * bpp):
                        continue
                    w, h = cw, nbytes // int(cw * bpp)
                    break
            if w <= 0 or h <= 0:
                return
            off = p["img"]["file"]
            k = (key[0], key[1], off)
            rec = tex.get(k)
            if rec is None:
                rec = {"course": key[0], "area": key[1], "off": off,
                       "fmt": fmt, "siz": siz, "w": w, "h": h,
                       "bytes": nbytes, "dls": []}
                tex[k] = rec
                order.append(k)
            rec["dls"].append(dl["addr"])

        for c in cmds:
            name = c["name"]
            if name == "G_SETTIMG":
                flush(pending)
                pending = {"img": c}
            elif name == "G_LOADBLOCK":
                if pending is not None:
                    pending["lb"] = c["loadblock"]
            elif name == "G_SETTILE":
                t = c["settile"]
                if t["tile"] == 0 and pending is not None:
                    pending["rt"] = t
            elif name == "G_SETTILESIZE":
                ts = c["settilesize"]
                if ts["tile"] == 0 and pending is not None:
                    pending["ts"] = ts
                    flush(pending)
                    pending = None
        flush(pending)
    print("texture load sites:", len(tex))

    os.makedirs(OUT_DIR, exist_ok=True)
    inventory = []
    by_hash = {}
    skipped = collections.Counter()
    for k in order:
        rec = tex[k]
        course, area, off = k
        w, h = rec["w"], rec["h"]
        nbytes = rec["bytes"]
        if off + nbytes > rom.size:
            skipped["oob"] += 1
            continue
        dec = DECODERS.get((rec["fmt"], rec["siz"]))
        if dec is None:
            skipped["%s/%s" % (rec["fmt"], rec["siz"])] += 1
            continue
        px = memoryview(rom.read(off, nbytes))
        rgba = dec(px, w * h)
        digest = hashlib.md5(rgba).hexdigest()
        name = "%d_%d_%06X" % (course, area, off)
        dup_of = by_hash.get(digest)
        if dup_of is None:
            by_hash[digest] = name
            Image.frombytes("RGBA", (w, h), rgba).save(
                os.path.join(OUT_DIR, name + ".png"))
        inventory.append({"name": name, "course": course, "area": area,
                          "offset": "0x%06X" % off, "w": w, "h": h,
                          "fmt": rec["fmt"], "siz": rec["siz"],
                          "dup_of": dup_of, "dls": len(rec["dls"])})
    print("wrote %d png entries (%d unique, %d duplicates); skipped %s"
          % (len(inventory), len(by_hash), len(inventory) - len(by_hash),
             dict(skipped)))
    json.dump({"textures": inventory}, open(INV, "w"), indent=1)
    print("wrote", INV)
    return 0


if __name__ == "__main__":
    sys.exit(main())
