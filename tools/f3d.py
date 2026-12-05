"""B3313 fast3d (F3D_GBI) display-list disassembler.

Verified against b3313v1.0.2: every one of the 852 display lists reached via the
0x15 geometry command terminates on G_ENDDL, all commands are 8 bytes, and the
field layouts below are the *fast3d* variants from ref/gbi.h (NOT F3DEX/F3DEX2).

Evidence for fast3d (not F3DEX):
  G_VTX   w0 = op | (n-1)<<20 | v0<<16 | 16*n      -> 135171/135171 match
  G_TRI1  w1 = flag<<24 | (v0*10)<<16 | (v1*10)<<8 | (v2*10)
          -> 636303/636303 triangle indices stay inside the live vertex buffer
             with scale 10; scale 2 (F3DEX) fails 501538 times, scale 1 fails
             634807 times.
  G_MV_L0/L1 light indices (134/136) appear in G_MOVEMEM, never F3DEX indices.
"""
from __future__ import annotations
import struct

# ---------------------------------------------------------------------------
# GBI: fast3d (F3D_GBI) opcode table -- ref/gbi.h lines 44..70 (the
# F3D_GBI||F3DEX_GBI branch).  fast3d has no 0x02/0x05/0x07 and no 0xAF-0xB2.
# ---------------------------------------------------------------------------
GBI = {
    0x00: "G_SPNOOP",
    0x01: "G_MTX",
    0x03: "G_MOVEMEM",
    0x04: "G_VTX",
    0x06: "G_DL",
    0xB3: "G_RDPHALF_2",
    0xB4: "G_RDPHALF_1",
    0xB5: "G_LINE3D",
    0xB6: "G_CLEARGEOMETRYMODE",
    0xB7: "G_SETGEOMETRYMODE",
    0xB8: "G_ENDDL",
    0xB9: "G_SETOTHERMODE_L",
    0xBA: "G_SETOTHERMODE_H",
    0xBB: "G_TEXTURE",
    0xBC: "G_MOVEWORD",
    0xBD: "G_POPMTX",
    0xBE: "G_CULLDL",
    0xBF: "G_TRI1",
    0xC0: "G_NOOP",
    # RDP (ref/gbi.h 113..140)
    0xE4: "G_TEXRECT",
    0xE5: "G_TEXRECTFLIP",
    0xE6: "G_RDPLOADSYNC",
    0xE7: "G_RDPPIPESYNC",
    0xE8: "G_RDPTILESYNC",
    0xE9: "G_RDPFULLSYNC",
    0xEA: "G_SETKEYGEOMETRY",
    0xEB: "G_SETKEYSCALE",
    0xEC: "G_SETCONVERT",
    0xED: "G_SETSCISSOR",
    0xEE: "G_SETPRIMDEPTH",
    0xEF: "G_RDPSETOTHERMODE",
    0xF0: "G_LOADTLUT",
    0xF2: "G_SETTILESIZE",
    0xF3: "G_LOADBLOCK",
    0xF4: "G_LOADTILE",
    0xF5: "G_SETTILE",
    0xF6: "G_FILLRECT",
    0xF7: "G_SETFILLCOLOR",
    0xF8: "G_SETFOGCOLOR",
    0xF9: "G_SETBLENDCOLOR",
    0xFA: "G_SETPRIMCOLOR",
    0xFB: "G_SETENVCOLOR",
    0xFC: "G_SETCOMBINE",
    0xFD: "G_SETTIMG",
    0xFE: "G_SETZIMG",
    0xFF: "G_SETCIMG",
}
# F3DEX-only opcodes: kept so a stray hit is reported instead of desyncing.
F3DEX_ONLY = {0xAF: "G_SETNUMPATCHES(f3dex)", 0xB0: "G_BRANCH_Z(f3dex)",
              0xB1: "G_TRI2(f3dex)", 0xB2: "G_MODIFYVTX(f3dex)"}
G_OK = set(GBI)

# ---------------------------------------------------------------------------
# constants (fast3d branch of ref/gbi.h)
# ---------------------------------------------------------------------------
FMT = {0: "RGBA", 1: "YUV", 2: "CI", 3: "IA", 4: "I"}
SIZ = {0: 4, 1: 8, 2: 16, 3: 32}
SIZ_NAME = {0: "4b", 1: "8b", 2: "16b", 3: "32b"}

G_MV = {128: "G_MV_VIEWPORT", 130: "G_MV_LOOKATY", 132: "G_MV_LOOKATX",
        134: "G_MV_L0", 136: "G_MV_L1", 138: "G_MV_L2", 140: "G_MV_L3",
        142: "G_MV_L4", 144: "G_MV_L5", 146: "G_MV_L6", 148: "G_MV_L7",
        150: "G_MV_TXTATT", 152: "G_MV_MATRIX_2", 154: "G_MV_MATRIX_3",
        156: "G_MV_MATRIX_4", 158: "G_MV_MATRIX_1"}
# libgfxd G_MW_* (gsMoveWd index); the RSP-internal numbering differs.
G_MW = {0: "G_MW_MATRIX", 2: "G_MW_NUMLIGHT", 4: "G_MW_CLIP", 6: "G_MW_SEGMENT",
        8: "G_MW_FOG", 10: "G_MW_LIGHTCOL", 12: "G_MW_POINTS",
        14: "G_MW_PERSPNORM"}
GEOM = {0x000001: "G_ZBUFFER", 0x000002: "G_TEXTURE_ENABLE", 0x000004: "G_SHADE",
        0x01000: "G_CULL_FRONT", 0x02000: "G_CULL_BACK",
        0x10000: "G_FOG", 0x20000: "G_LIGHTING",
        0x40000: "G_TEXTURE_GEN", 0x80000: "G_TEXTURE_GEN_LINEAR",
        0x100000: "G_BLINKING", 0x800000: "G_ALPHA_COMPARE_FUDGE"}
OM_H = {0x000000C0: "G_OM_H_AA16", 0x00000080: "G_OM_H_AA50",
        0x00000040: "G_OM_H_DITHER", 0x00000038: "G_OM_H_COLOR0",
        0x00000030: "G_OM_H_COLOR1", 0x00000028: "G_OM_H_COLOR2",
        0x00000020: "G_OM_H_COLOR3", 0x00000018: "G_OM_H_ALPHA0",
        0x00000010: "G_OM_H_ALPHA1", 0x00000008: "G_OM_H_ALPHA2",
        0x00000000: "G_OM_H_ALPHA3", 0x00000004: "G_OM_H_IMODE0",
        0x00000002: "G_OM_H_IMODE1", 0x00000001: "G_OM_H_IMODE2"}
OM_L = {0x00000080: "G_OM_L_ZMEMSEL_FG", 0x00000040: "G_OM_L_XLAT_0",
        0x00000020: "G_OM_L_XLAT_1", 0x00000010: "G_OM_L_XLAT_2",
        0x00000008: "G_OM_L_XLAT_3", 0x00000004: "G_OM_L_XORG_0",
        0x00000002: "G_OM_L_XORG_1", 0x00000001: "G_OM_L_XORG_2"}
MTX_PARAM = {0: "G_MTX_LOAD", 1: "G_MTX_MULT", 2: "G_MTX_PUSH",
             0x10: "G_MTX_NOPUSH", 0x20: "G_MTX_LOAD", 0x40: "G_MTX_MULT"}


def f(w, mask, shift):
    return (w >> shift) & mask


def s16(v):
    return v - 0x10000 if v >= 0x8000 else v


def bits(v, table):
    out, x = [], v
    for k in sorted(table):
        if v & k:
            out.append(table[k])
            x &= ~k
    if x:
        out.append("0x%X" % x)
    return "|".join(out) if out else "0"


# ---------------------------------------------------------------------------
# per-command field decoders.  Each returns a dict of decoded fields.
# ---------------------------------------------------------------------------
def settile(w0, w1):
    # gsDPSetTile: w0 = fmt@21 siz@19 line@9 tmem@0 ; w1 = tile@24 palette@20
    #              cmt@18 maskt@14 shiftt@10 cms@8 masks@4 shifts@0
    return {"fmt": FMT.get(f(w0, 3, 21), "?"), "siz": SIZ_NAME.get(f(w0, 3, 19), "?"),
            "line": f(w0, 0x1FF, 9), "tmem": "0x%03X" % f(w0, 0x1FF, 0),
            "tile": f(w1, 7, 24),
            "palette": f(w1, 0xF, 20),
            "cmt": f(w1, 3, 18), "maskt": f(w1, 0xF, 14), "shiftt": f(w1, 0xF, 10),
            "cms": f(w1, 3, 8), "masks": f(w1, 0xF, 4), "shifts": f(w1, 0xF, 0)}


def settimg(w0, w1):
    return {"fmt": FMT.get(f(w0, 3, 21), "?"), "siz": SIZ_NAME.get(f(w0, 3, 19), "?"),
            "width": f(w0, 0xFFF, 0)}


def loadblock(w0, w1):
    return {"uls": f(w0, 0xFFF, 12), "ult": f(w0, 0xFFF, 0),
            "tile": f(w1, 7, 24), "lrs": f(w1, 0xFFF, 12), "dxt": f(w1, 0xFFF, 0)}


def settilesize(w0, w1):
    # uls/ult/lrs/lrt are qu102 fixed point (value * 4) -- ref/gbi.h:3821
    uls, ult = f(w0, 0xFFF, 12), f(w0, 0xFFF, 0)
    lrs, lrt = f(w1, 0xFFF, 12), f(w1, 0xFFF, 0)
    return {"uls": uls, "ult": ult, "tile": f(w1, 7, 24),
            "lrs": lrs, "lrt": lrt,
            "w": (lrs - uls) // 4 + 1, "h": (lrt - ult) // 4 + 1}


def movemem(w0, w1):
    return {"index": f(w0, 0xFF, 16), "indexName": G_MV.get(f(w0, 0xFF, 16), "?"),
            "size": f(w0, 0xFFFF, 0)}


def moveword(w0, w1):
    return {"index": f(w0, 0xFF, 0), "indexName": G_MW.get(f(w0, 0xFF, 0), "?"),
            "offset": f(w0, 0xFFFF, 8), "data": w1}


def texture(w0, w1):
    return {"sc": s16(f(w1, 0xFFFF, 16)), "tc": s16(f(w1, 0xFFFF, 0)),
            "level": f(w0, 7, 11), "tile": f(w0, 7, 8), "on": f(w0, 0xFF, 0)}


def geometrymode(w0, w1):
    return {"mode": "0x%06X" % w1, "bits": bits(w1, GEOM)}


def othermode(w0, w1):
    return {"shift": f(w0, 0xFF, 8), "len": f(w0, 0xFF, 0), "data": "0x%08X" % w1}


def mtx(w0, w1):
    return {"param": "0x%02X" % f(w0, 0xFF, 16), "size": f(w0, 0xFFFF, 0)}


def cullDL(w0, w1):
    return {"v0": f(w0, 0xF, 16) // 40, "vn": (f(w0, 0xF, 0) // 40) - 1}


def tri1(w0, w1):
    return {"flag": f(w1, 0xFF, 24),
            "v0": f(w1, 0xFF, 16) // 10, "v1": f(w1, 0xFF, 8) // 10,
            "v2": f(w1, 0xFF, 0) // 10,
            "raw": "%d,%d,%d" % (f(w1, 0xFF, 16), f(w1, 0xFF, 8), f(w1, 0xFF, 0))}


def line3d(w0, w1):
    return {"flag": f(w1, 0xFF, 24), "v0": f(w1, 0xFF, 16) // 10,
            "v1": f(w1, 0xFF, 8) // 10, "wd": f(w1, 0xFF, 0)}


def setscissor(w0, w1):
    return {"mode": f(w0, 3, 0), "ulx": f(w1, 0xFFF, 12), "uly": f(w1, 0xFFF, 0),
            "lrx": f(w1, 0xFFF, 12), "lry": f(w1, 0xFFF, 0)}


def fillrect(w0, w1):
    return {"ulx": f(w1, 0x3FF, 14), "uly": f(w1, 0x3FF, 2),
            "lrx": f(w0, 0x3FF, 14), "lry": f(w0, 0x3FF, 2)}


def color(w0, w1):
    return {"r": f(w1, 0xFF, 24), "g": f(w1, 0xFF, 16),
            "b": f(w1, 0xFF, 8), "a": f(w1, 0xFF, 0)}


def setprimcolor(w0, w1):
    d = color(w0, w1)
    d["mant"] = f(w0, 0xFF, 8)
    d["level"] = f(w0, 0xFF, 0)
    return d


def rdpothermode(w0, w1):
    return {"mode0": "0x%06X" % f(w0, 0xFFFFFF, 0), "mode1": "0x%08X" % w1}


def setconvert(w0, w1):
    return {"rs": "0x%04X" % f(w0, 0xFFFF, 12), "gs": "0x%04X" % f(w0, 0xFFFF, 6),
            "bs": "0x%04X" % f(w0, 0xFFFF, 0), "rbw": "0x%04X" % f(w1, 0xFFFF, 16),
            "gbw": "0x%04X" % f(w1, 0xFFFF, 8), "bbw": "0x%04X" % f(w1, 0xFFFF, 0)}


def setkeygeometry(w0, w1):
    return {"r": f(w0, 0xFF, 24), "g": f(w0, 0xFF, 16), "b": f(w0, 0xFF, 8),
            "a": f(w0, 0xFF, 0), "primsel": f(w1, 7, 28), "lodsel": f(w1, 7, 24),
            "sharpsel": f(w1, 7, 20), "clampsel": f(w1, 3, 16),
            "dk": f(w1, 0xFFFF, 0), "bk": f(w0, 0xFFFF, 0)}


# short key used to store each decoded field-dict inside a cmd
SHORT = {"G_SETTILE": "settile", "G_SETTIMG": "settimg", "G_LOADBLOCK": "loadblock",
         "G_SETTILESIZE": "settilesize", "G_MOVEMEM": "movemem",
         "G_MOVEWORD": "moveword", "G_TEXTURE": "texture",
         "G_SETGEOMETRYMODE": "geometrymode", "G_CLEARGEOMETRYMODE": "geometrymode",
         "G_SETOTHERMODE_L": "othermode", "G_SETOTHERMODE_H": "othermode",
         "G_MTX": "mtx", "G_CULLDL": "culldl", "G_TRI1": "tri1",
         "G_LINE3D": "line3d", "G_SETSCISSOR": "setscissor", "G_FILLRECT": "fillrect",
         "G_SETFOGCOLOR": "color", "G_SETBLENDCOLOR": "color",
         "G_SETENVCOLOR": "color", "G_SETPRIMCOLOR": "setprimcolor",
         "G_RDPSETOTHERMODE": "rdpothermode", "G_SETCONVERT": "setconvert",
         "G_SETKEYGEOMETRY": "setkeygeometry"}

DEC = {
    "G_SETTILE": settile, "G_SETTIMG": settimg, "G_LOADBLOCK": loadblock,
    "G_SETTILESIZE": settilesize, "G_MOVEMEM": movemem, "G_MOVEWORD": moveword,
    "G_TEXTURE": texture, "G_SETGEOMETRYMODE": geometrymode,
    "G_CLEARGEOMETRYMODE": geometrymode, "G_SETOTHERMODE_L": othermode,
    "G_SETOTHERMODE_H": othermode, "G_MTX": mtx, "G_CULLDL": cullDL,
    "G_TRI1": tri1, "G_LINE3D": line3d, "G_SETSCISSOR": setscissor,
    "G_FILLRECT": fillrect, "G_SETFOGCOLOR": color, "G_SETBLENDCOLOR": color,
    "G_SETENVCOLOR": color, "G_SETPRIMCOLOR": setprimcolor,
    "G_RDPSETOTHERMODE": rdpothermode, "G_SETCONVERT": setconvert,
    "G_SETKEYGEOMETRY": setkeygeometry,
}

# Commands whose second word is a DRAM address (fast3d: address always in w1).
ADDR_OPS = {"G_MTX", "G_MOVEMEM", "G_VTX", "G_DL", "G_SETTIMG", "G_SETZIMG",
            "G_SETCIMG", "G_LOADTLUT"}


def fmt_addr(seg, off):
    return "0x%02X_%06X" % (seg, off)


class Segs:
    """Segment table: seg -> (startFile, endFile). Empty = unresolved."""

    def __init__(self, d=None):
        self.d = dict(d or {})

    def resolve(self, seg, off):
        v = self.d.get(seg)
        if not v:
            return None
        file_off = v[0] + off
        if not (v[0] <= file_off < v[1]):
            return None
        return file_off


# ---------------------------------------------------------------------------
Vtx_SIZE = 16


def decode_vtx(rom, file_off, n):
    """Decode n fast3d Vtx records (s16 x,y,z; u16 flag; s16 s,t; s8 r,g,b,a)."""
    out = []
    for i in range(n):
        p = file_off + i * Vtx_SIZE
        b = rom.read(p, Vtx_SIZE)
        if len(b) < Vtx_SIZE:
            break
        x, y, z = struct.unpack(">3h", b[0:6])
        tc = struct.unpack(">2h", b[8:12])
        cn = struct.unpack(">4b", b[12:16])
        out.append({"x": x, "y": y, "z": z, "s": tc[0], "t": tc[1],
                    "r": cn[0], "g": cn[1], "b": cn[2], "a": cn[3]})
    return out


LIGHTS1_SIZE = 0x18  # sizeof(Lights1) == sizeof(Ambient) + sizeof(Light)


def decode_ambient(rom, file_off):
    """Decode an Ambient: u8 col[3], pad, u8 colc[3], pad (8 bytes)."""
    b = rom.read(file_off, 8)
    if len(b) < 8:
        return None
    return {"col": list(b[0:3]), "colc": list(b[4:7]), "raw": b.hex().upper()}


def decode_light(rom, file_off):
    """Decode a Light: u8 col[3], pad, u8 colc[3], pad, s8 dir[3], pad.

    B3313 stores directional lights as SM64 does (signed-byte direction, no
    radius), not as the F3DEX Light_t with an s16 position + u16 radius.
    """
    b = rom.read(file_off, 16)
    if len(b) < 16:
        return None
    return {"col": list(b[0:3]), "colc": list(b[4:7]),
            "dir": list(struct.unpack(">3b", b[8:11])),
            "raw": b.hex().upper()}


def decode_lights1(rom, file_off):
    """Decode one SM64 Lights1 record (ambient + one diffuse light)."""
    a = decode_ambient(rom, file_off)
    l = decode_light(rom, file_off + 8)
    if a is None or l is None:
        return None
    return {"ambient": a, "diffuse": [l],
            "raw": rom.read(file_off, LIGHTS1_SIZE).hex().upper()}


def disasm(rom, addr, max_cmds=200000, follow=(), seen=None, depth=0, indent=0,
           segs=None, want_text=False):
    """Disassemble the display list at file offset `addr`.

    Returns (lines, cmds).  Each cmd dict has addr/op/name/w0/w1 plus decoded
    sub-dicts; for address-bearing ops it also carries `seg`/`off` (and `file`
    when `segs` resolves it) so callers can harvest textures/vertices.
    """
    lines, cmds = [], []
    if seen is None:
        seen = set()
    seen.add(addr)
    p = addr
    pad = "  " * indent
    while len(cmds) < max_cmds:
        w0, w1 = struct.unpack(">II", rom.read(p, 8))
        op = w0 >> 24
        name = GBI.get(op) or F3DEX_ONLY.get(op, "G_UNKNOWN_%02X" % op)
        cmd = {"addr": p, "op": op, "name": name, "w0": w0, "w1": w1}
        if name in ADDR_OPS:
            seg = f(w1, 0xFF, 24)
            off = w1 & 0xFFFFFF
            cmd["seg"], cmd["off"] = seg, off
            if segs is not None:
                cmd["file"] = segs.resolve(seg, off)
        if name in DEC:
            cmd[SHORT[name]] = DEC[name](w0, w1)
        if name == "G_VTX":
            n = f(w0, 0xF, 20) + 1
            cmd["vtx"] = {"n": n, "v0": f(w0, 0xF, 16), "len": w0 & 0xFFFF}
        cmds.append(cmd)
        lines.append("%s%08X  %08X %08X  %s" % (pad, p, w0, w1, _render(name, cmd)))
        if name == "G_ENDDL":
            break
        if name in ("G_UNKNOWN_%02X" % op,) or op not in G_OK:
            lines.append("%s!! invalid opcode %02X at %08X - walk desynced" % (pad, op, p))
            break
        if want_text and name == "G_VTX" and cmd.get("file"):
            lines.append("%s   vtx[%2d] @%s" % (pad, cmd["vtx"]["n"],
                         fmt_addr(cmd["seg"], cmd["off"])))
        if follow and name in follow and cmd.get("file") and depth < 4:
            if cmd["file"] not in seen:
                lines.append("%s   -> dl %s" % (pad, fmt_addr(cmd["seg"], cmd["off"])))
                l2, c2 = disasm(rom, cmd["file"], max_cmds - len(cmds), follow,
                                seen, depth + 1, indent + 1, segs, want_text)
                lines += l2
                cmds += c2
        p += 8
    return lines, cmds


def _render(name, cmd):
    w0, w1 = cmd["w0"], cmd["w1"]
    if name == "G_VTX":
        v = cmd["vtx"]
        a = (" @%s" % fmt_addr(cmd["seg"], cmd["off"])) if "seg" in cmd else ""
        return "G_VTX n=%d v0=%d len=%d%s" % (v["n"], v["v0"], v["len"], a)
    if name == "G_TRI1":
        t = cmd["tri1"]
        return "G_TRI1 (%d, %d, %d)%s" % (t["v0"], t["v1"], t["v2"],
                                          "" if not t["flag"] else " flag=%d" % t["flag"])
    if name in ("G_SETGEOMETRYMODE", "G_CLEARGEOMETRYMODE"):
        return "%s %s" % (name, cmd["geometrymode"]["bits"])
    if name in ("G_SETOTHERMODE_L", "G_SETOTHERMODE_H"):
        o = cmd["othermode"]
        return "%s shift=%d len=%d data=%s" % (name, o["shift"], o["len"], o["data"])
    if name == "G_TEXTURE":
        t = cmd["texture"]
        return "G_TEXTURE sc=%d tc=%d level=%d tile=%d on=%d" % (
            t["sc"], t["tc"], t["level"], t["tile"], t["on"])
    if name == "G_MOVEMEM":
        m = cmd["movemem"]
        a = (" @%s" % fmt_addr(cmd["seg"], cmd["off"])) if "seg" in cmd else ""
        return "G_MOVEMEM size=%d %s%s" % (m["size"], m["indexName"], a)
    if name == "G_MOVEWORD":
        m = cmd["moveword"]
        return "G_MOVEWORD %s offset=%d data=0x%08X" % (m["indexName"], m["offset"], m["data"])
    if name == "G_SETTIMG":
        t = cmd["settimg"]
        a = (" @%s" % fmt_addr(cmd["seg"], cmd["off"])) if "seg" in cmd else ""
        return "G_SETTIMG %s %s w=%d%s" % (t["fmt"], t["siz"], t["width"], a)
    if name == "G_SETTILE":
        t = cmd["settile"]
        return "G_SETTILE fmt=%s siz=%s line=%d tmem=%s tile=%d pal=%d cms=%d masks=%d shifts=%d cmt=%d maskt=%d shiftt=%d" % (
            t["fmt"], t["siz"], t["line"], t["tmem"], t["tile"],
            t["palette"], t["cms"], t["masks"], t["shifts"], t["cmt"], t["maskt"], t["shiftt"])
    if name == "G_LOADBLOCK":
        t = cmd["loadblock"]
        return "G_LOADBLOCK uls=%d ult=%d lrs=%d dxt=%d tile=%d" % (
            t["uls"], t["ult"], t["lrs"], t["dxt"], t["tile"])
    if name == "G_SETTILESIZE":
        t = cmd["settilesize"]
        return "G_SETTILESIZE uls=%d ult=%d lrs=%d lrt=%d tile=%d -> %dx%d" % (
            t["uls"], t["ult"], t["lrs"], t["lrt"], t["tile"], t["w"], t["h"])
    if name in ("G_SETFOGCOLOR", "G_SETENVCOLOR", "G_SETBLENDCOLOR"):
        c = cmd.get("color") or {}
        return "%s r=%d g=%d b=%d a=%d" % (name, c.get("r", 0), c.get("g", 0),
                                           c.get("b", 0), c.get("a", 0))
    if name == "G_SETPRIMCOLOR":
        c = cmd["setprimcolor"]
        return "G_SETPRIMCOLOR r=%d g=%d b=%d a=%d mant=%d level=%d" % (
            c["r"], c["g"], c["b"], c["a"], c["mant"], c["level"])
    if name == "G_MTX":
        m = cmd["mtx"]
        a = (" @%s" % fmt_addr(cmd["seg"], cmd["off"])) if "seg" in cmd else ""
        return "G_MTX param=%s size=%d%s" % (m["param"], m["size"], a)
    if name == "G_DL":
        a = (" @%s" % fmt_addr(cmd["seg"], cmd["off"])) if "seg" in cmd else ""
        return "G_DL op=%d%s" % (f(w0, 1, 31), a)
    if name == "G_CULLDL":
        c = cmd["culldl"]
        return "G_CULLDL v0=%d vn=%d" % (c["v0"], c["vn"])
    if name == "G_SETSCISSOR":
        s = cmd["setscissor"]
        return "G_SETSCISSOR mode=%d ulx=%d uly=%d lrx=%d lry=%d" % (
            s["mode"], s["ulx"], s["uly"], s["lrx"], s["lry"])
    if name == "G_RDPSETOTHERMODE":
        o = cmd["rdpothermode"]
        return "G_RDPSETOTHERMODE mode0=%s mode1=%s" % (o["mode0"], o["mode1"])
    return name
