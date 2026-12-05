"""F3D / F3DEX display-list disassembler (B3313 uses F3DEX == "fast3D").

Opcode + field layouts verified against ref/gbi.h (libgfxd), F3D_GBI /
F3DEX_GBI sections.
"""

# opcode -> (name, fixed length) ; G_VTX length is variable and handled inline
GBI = {
    0x00: ("G_SPNOOP", 8),
    0x01: ("G_MTX", 8),
    0x02: ("G_RESERVED_1", 8),
    0x03: ("G_MOVEMEM", 8),
    0x04: ("G_VTX", None),
    0x05: ("G_RESERVED_2", 8),
    0x06: ("G_DL", 8),
    0x07: ("G_RESERVED_3", 8),
    0xAF: ("G_LOAD_UCODE", 8),
    0xB0: ("G_BRANCH_Z", 16),
    0xB1: ("G_TRI2", 8),
    0xB2: ("G_MODIFYVTX", 16),
    0xB3: ("G_RDPHALF_2", 8),
    0xB4: ("G_RDPHALF_1", 8),
    0xB5: ("G_LINE3D", 8),
    0xB6: ("G_CLEARGEOMETRYMODE", 8),
    0xB7: ("G_SETGEOMETRYMODE", 8),
    0xB8: ("G_ENDDL", 8),
    0xB9: ("G_SETOTHERMODE_L", 8),
    0xBA: ("G_SETOTHERMODE_H", 8),
    0xBB: ("G_TEXTURE", 8),
    0xBC: ("G_MOVEWORD", 8),
    0xBD: ("G_POPMTX", 8),
    0xBE: ("G_CULLDL", 8),
    0xBF: ("G_TRI1", 8),
    0xC0: ("G_NOOP", 8),
    0xE4: ("G_TEXRECT", 8),
    0xE5: ("G_TEXRECTFLIP", 8),
    0xE6: ("G_RDPLOADSYNC", 8),
    0xE7: ("G_RDPPIPESYNC", 8),
    0xE8: ("G_RDPTILESYNC", 8),
    0xE9: ("G_RDPFULLSYNC", 8),
    0xEA: ("G_SETKEYGB", 8),
    0xEB: ("G_SETKEYR", 8),
    0xEC: ("G_SETCONVERT", 8),
    0xED: ("G_SETSCISSOR", 8),
    0xEE: ("G_SETPRIMDEPTH", 8),
    0xEF: ("G_RDPSETOTHERMODE", 8),
    0xF0: ("G_LOADTLUT", 8),
    0xF1: ("G_RESERVED_4", 8),
    0xF2: ("G_SETTILESIZE", 8),
    0xF3: ("G_LOADBLOCK", 8),
    0xF4: ("G_LOADTILE", 8),
    0xF5: ("G_SETTILE", 8),
    0xF6: ("G_FILLRECT", 8),
    0xF7: ("G_SETFILLCOLOR", 8),
    0xF8: ("G_SETFOGCOLOR", 8),
    0xF9: ("G_SETBLENDCOLOR", 8),
    0xFA: ("G_SETPRIMCOLOR", 8),
    0xFB: ("G_SETENVCOLOR", 8),
    0xFC: ("G_SETCOMBINE", 8),
    0xFD: ("G_SETTIMG", 8),
    0xFE: ("G_SETZIMG", 8),
    0xFF: ("G_SETCIMG", 8),
}
G_OK = set(GBI)

# G_IM_FMT / G_IM_SIZ (ref/gbi.h)
FMT = {0: "RGBA", 1: "YUV", 2: "CI", 3: "IA", 4: "I"}
SIZ = {0: 4, 1: 8, 2: 16, 3: 32}
SIZ_NAME = {0: "4b", 1: "8b", 2: "16b", 3: "32b"}

G_MW = {0: "SPECIAL", 1: "MATRIX", 2: "LIGHTS", 3: "LINE", 4: "OTHERMODE_L",
        5: "OTHERMODE_H", 6: "TEXTURE", 7: "COMBINE", 8: "COMBINEKEY",
        9: "CLIP", 10: "FOG", 11: "SEGMENT"}


def f(w, mask, shift):
    return (w >> shift) & mask


def settile(w0, w1):
    return dict(fmt=f(w0, 7, 21), siz=f(w0, 3, 19), line=f(w0, 0x1FF, 9),
                tmem=f(w0, 0x1FF, 0), tile=f(w1, 7, 24), palette=f(w1, 0xF, 20),
                cmt=f(w1, 3, 18), maskt=f(w1, 0xF, 14), shiftt=f(w1, 0xF, 10),
                cms=f(w1, 3, 8), masks=f(w1, 0xF, 4), shifts=f(w1, 0xF, 0))


def settimg(w0):
    return dict(fmt=f(w0, 7, 21), siz=f(w0, 3, 19), width=f(w0, 0xFFF, 0) + 1)


def loadblock(w0, w1):
    return dict(uls=f(w0, 0xFFF, 12), ult=f(w0, 0xFFF, 0), tile=f(w1, 7, 24),
                lrs=f(w1, 0xFFF, 12), dxt=f(w1, 0xFFF, 0))


def settilesize(w0, w1):
    return dict(uls=f(w0, 0xFFF, 12), ult=f(w0, 0xFFF, 0), tile=f(w1, 7, 24),
                lrs=f(w1, 0xFFF, 12), lrt=f(w1, 0xFFF, 0))


def loadtlut(w0, w1):
    return dict(count=f(w0, 0xFFF, 0), tile=f(w1, 7, 24), uls=f(w1, 0xFFF, 12))


def movemem(w0, w1):
    return dict(len=f(w0, 0x7F, 0), mem1=f(w0, 0xFF, 8), mem0=f(w0, 0xFF, 16),
                seg=f(w1, 0xF, 24), off=f(w1, 0xFFFFFF, 0))


def moveword(w0, w1):
    return dict(mask=f(w0, 0xFF, 8), num=f(w0, 0xFF, 0), value=f(w1, 0xFFFF, 0),
                off=f(w1, 0xFFFF, 16))


def texture(w0, w1):
    return dict(s=f(w0, 0xFFFF, 0), t=f(w0, 0xFFFF, 16), level=f(w1, 0xFFFF, 16),
                tile=f(w1, 7, 8), on=f(w1, 1, 0))


def geometrymode(w0, w1):
    return w0 & 0xFFFFFF, w1


def othermode(w0, w1):
    return dict(shift=f(w0, 0x1F, 8), mask=f(w0, 0xFFFFFF, 0), value=f(w1, 0xFFFFFF, 0))


def tri1(w0):
    return dict(g0=f(w0, 0x1F, 15), g1=f(w0, 0x1F, 10), g2=f(w0, 0x1F, 5))


def cullDL(w0, w1):
    return dict(start=f(w0, 0xFFF, 0), end=f(w1, 0xFFF, 0))


def dl(w0):
    return dict(branch=(w0 >> 16) & 1)


def s16(v):
    return v - 0x10000 if v & 0x8000 else v


def fmt_addr(seg, off):
    return "0x%0X_%06X" % (seg, off)


def disasm(rom, addr, max_cmds=200000, follow=(), seen=None, depth=0, indent=0):
    """Disassemble a display list at file offset `addr`.

    Returns (lines, cmds).  `follow` is a set of segment numbers whose G_DL
    targets should be recursively disassembled.
    """
    if seen is None:
        seen = set()
    lines = []
    cmds = []
    a = addr
    pad = "  " * indent
    n = 0
    while n < max_cmds:
        if not (0 <= a < rom.size - 7):
            lines.append("%s%08X  <out of range>" % (pad, a))
            break
        w0 = rom.u32(a)
        w1 = rom.u32(a + 4)
        op = w0 >> 24
        ent = GBI.get(op)
        if ent is None:
            lines.append("%s%08X  %08X %08X  <unknown %02X>" % (pad, a, w0, w1, op))
            break
        name, ln = ent
        c = {"addr": a, "op": op, "name": name, "w0": w0, "w1": w1}
        if op == 0x04:  # G_VTX
            cnt = ((w0 >> 20) & 0x1F) + 1
            v0 = (w0 >> 15) & 0x1F
            ln = 8 + 16 * cnt
            c["count"], c["v0"] = cnt, v0
            lines.append("%s%08X  %s n=%d v=%d" % (pad, a, name, cnt, v0))
        elif op == 0x01:  # G_MTX
            c["mtx"] = dict(load=(w0 >> 20) & 3, param=f(w0, 0x7F, 0),
                            seg=f(w1, 0xF, 24), off=f(w1, 0xFFFFFF, 0))
            lines.append("%s%08X  %s %s %s" % (pad, a, name,
                         ["MUL0", "MUL1", "LOAD", "LOAD+PUSH"][c["mtx"]["load"]],
                         fmt_addr(c["mtx"]["seg"], c["mtx"]["off"])))
        elif op == 0x03:  # G_MOVEMEM
            c["mm"] = movemem(w0, w1)
            lines.append("%s%08X  %s len=%d mem=%02X/%02X -> %s" %
                         (pad, a, name, c["mm"]["len"], c["mm"]["mem0"],
                          c["mm"]["mem1"], fmt_addr(c["mm"]["seg"], c["mm"]["off"])))
        elif op == 0x06:  # G_DL
            c["dl"] = dl(w0)
            c["seg"] = f(w1, 0xF, 24)
            c["off"] = f(w1, 0xFFFFFF, 0)
            lines.append("%s%08X  %s %s %s" % (pad, a, name,
                         "branch" if c["dl"]["branch"] else "call",
                         fmt_addr(c["seg"], c["off"])))
        elif op == 0xBC:  # G_MOVEWORD
            c["mw"] = moveword(w0, w1)
            lines.append("%s%08X  %s %s num=%d val=%04X off=%04X" %
                         (pad, a, name, G_MW.get(c["mw"]["mask"], "?"),
                          c["mw"]["num"], c["mw"]["value"], c["mw"]["off"]))
        elif op in (0xB6, 0xB7):
            c["gm"] = geometrymode(w0, w1)
            lines.append("%s%08X  %s %06X %08X" % (pad, a, name, c["gm"][0], c["gm"][1]))
        elif op in (0xB9, 0xBA):
            c["om"] = othermode(w0, w1)
            lines.append("%s%08X  %s shift=%d mask=%06X val=%06X" %
                         (pad, a, name, c["om"]["shift"], c["om"]["mask"], c["om"]["value"]))
        elif op == 0xBB:
            c["tx"] = texture(w0, w1)
            lines.append("%s%08X  %s s=%d t=%d level=%d tile=%d on=%d" %
                         (pad, a, name, s16(c["tx"]["s"]), s16(c["tx"]["t"]),
                          c["tx"]["level"], c["tx"]["tile"], c["tx"]["on"]))
        elif op in (0xBF,):
            c["tri"] = tri1(w0)
            lines.append("%s%08X  %s v%02d v%02d v%02d" %
                         (pad, a, name, c["tri"]["g0"], c["tri"]["g1"], c["tri"]["g2"]))
        elif op == 0xB1:
            c["tri"] = tri1(w0)
            lines.append("%s%08X  %s v%02d v%02d v%02d / v%02d v%02d v%02d" %
                         (pad, a, name, c["tri"]["g0"], c["tri"]["g1"], c["tri"]["g2"],
                          f(w0, 0x1F, 0), f(w1, 0x1F, 25), f(w1, 0x1F, 20)))
        elif op == 0x07:
            c["tri"] = tri1(w0)
            lines.append("%s%08X  %s v%02d v%02d v%02d / v%02d v%02d v%02d" %
                         (pad, a, name, c["tri"]["g0"], c["tri"]["g1"], c["tri"]["g2"],
                          f(w0, 0x1F, 0), f(w1, 0x1F, 25), f(w1, 0x1F, 20)))
        elif op == 0xBE:
            c["cull"] = cullDL(w0, w1)
            lines.append("%s%08X  %s %d..%d" % (pad, a, name, c["cull"]["start"], c["cull"]["end"]))
        elif op == 0xFD:
            c["img"] = settimg(w0)
            c["seg"] = f(w1, 0xF, 24)
            c["off"] = f(w1, 0xFFFFFF, 0)
            lines.append("%s%08X  %s fmt=%s siz=%s w=%d -> %s" %
                         (pad, a, name, FMT.get(c["img"]["fmt"], "?"),
                          SIZ_NAME.get(c["img"]["siz"], "?"), c["img"]["width"],
                          fmt_addr(c["seg"], c["off"])))
        elif op == 0xF5:
            c["tile"] = settile(w0, w1)
            t = c["tile"]
            lines.append("%s%08X  %s fmt=%s siz=%s line=%d tmem=%03X tile=%d pal=%d "
                         "cmt=%d maskt=%d shiftt=%d cms=%d masks=%d shifts=%d" %
                         (pad, a, name, FMT.get(t["fmt"], "?"), SIZ_NAME.get(t["siz"], "?"),
                          t["line"], t["tmem"], t["tile"], t["palette"], t["cmt"],
                          t["maskt"], t["shiftt"], t["cms"], t["masks"], t["shifts"]))
        elif op == 0xF3:
            c["lb"] = loadblock(w0, w1)
            lb = c["lb"]
            lines.append("%s%08X  %s uls=%d ult=%d tile=%d lrs=%d dxt=%d" %
                         (pad, a, name, lb["uls"], lb["ult"], lb["tile"], lb["lrs"], lb["dxt"]))
        elif op == 0xF2:
            c["ts"] = settilesize(w0, w1)
            ts = c["ts"]
            lines.append("%s%08X  %s uls=%d ult=%d tile=%d lrs=%d lrt=%d" %
                         (pad, a, name, ts["uls"], ts["ult"], ts["tile"], ts["lrs"], ts["lrt"]))
        elif op == 0xF0:
            c["tl"] = loadtlut(w0, w1)
            lines.append("%s%08X  %s count=%d tile=%d uls=%d" %
                         (pad, a, name, c["tl"]["count"], c["tl"]["tile"], c["tl"]["uls"]))
        elif op in (0xFA, 0xFB, 0xF8, 0xF9, 0xF7):
            c["rgba"] = (f(w1, 0xFF, 24), f(w1, 0xFF, 16), f(w1, 0xFF, 8), f(w1, 0xFF, 0))
            extra = ""
            if op == 0xFA:
                extra = "m=%d l=%d " % (f(w0, 0xFF, 8), f(w0, 0xFF, 0))
            lines.append("%s%08X  %s %sR=%02X G=%02X B=%02X A=%02X" %
                         (pad, a, name, extra, *c["rgba"]))
        elif op == 0xFC:
            lines.append("%s%08X  %s %08X %08X" % (pad, a, name, w0 & 0xFFFFFF, w1))
        else:
            lines.append("%s%08X  %08X %08X  %s" % (pad, a, w0 & 0xFFFFFF, w1, name))
        cmds.append(c)
        n += 1
        a += ln
        if op in (0xB8, 0xDF):
            break
        if op == 0x06 and not c["dl"]["branch"] and c["seg"] in follow and depth < 6:
            tgt = c["off"]
            if tgt in seen:
                lines.append("%s   (already visited %s)" % (pad, fmt_addr(c["seg"], tgt)))
                continue
            seen.add(tgt)
            sub, sc = disasm(rom, tgt, max_cmds - n, follow, seen, depth + 1, indent + 1)
            lines.extend(sub)
            cmds.extend(sc)
            n += len(sc)
    return lines, cmds
