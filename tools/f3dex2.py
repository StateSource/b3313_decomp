"""F3DEX2 display-list disassembler (B3313 uses F3DEX2 / fast3D).

Command table cross-checked against ref/gbi.h (libgfxd).
"""

# opcode -> (name, length) ; length None = variable (G_VTX)
GBI_F3DEX2 = {
    0x00: ("G_NOOP", 8),
    0x01: ("G_VTX", None),
    0x02: ("G_MODIFYVTX", 16),
    0x03: ("G_CULLDL", 8),
    0x04: ("G_BRANCH_Z", 16),
    0x05: ("G_TRI1", 8),
    0x06: ("G_TRI2", 8),
    0x07: ("G_QUAD", 8),
    0x08: ("G_LINE3D", 8),
    0xB3: ("G_RDPHALF_1", 8),
    0xB4: ("G_RDPHALF_2", 8),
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
    0xD3: ("G_SPECIAL_3", 8),
    0xD4: ("G_SPECIAL_2", 8),
    0xD5: ("G_SPECIAL_1", 8),
    0xD6: ("G_DMA_IO", 8),
    0xD7: ("G_TEXTURE", 8),
    0xD8: ("G_POPMTX", 8),
    0xD9: ("G_GEOMETRYMODE", 8),
    0xDA: ("G_MTX", 8),
    0xDB: ("G_MOVEWORD", 8),
    0xDC: ("G_MOVEMEM", 8),
    0xDD: ("G_LOAD_UCODE", 8),
    0xDE: ("G_DL", 8),
    0xDF: ("G_ENDDL", 8),
    0xE0: ("G_SPNOOP", 8),
    0xE1: ("G_RDPHALF_1", 8),
    0xE2: ("G_SETOTHERMODE_L", 8),
    0xE3: ("G_SETOTHERMODE_H", 8),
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
    0xF1: ("G_RDPHALF_2", 8),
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

G_OK = set(GBI_F3DEX2)

# RDP G_SETTILE fields
TILE_FMT = {0: "CI", 1: "YUV", 2: "RGBA", 3: "YUV", 4: "IA", 5: "IA", 6: "CL", 7: "TT"}
TILE_SIZ = {0: 8, 1: 16, 2: 32, 3: 64}   # bit depth per pixel (G_IM_SIZ_8b..64b)
# G_SETTIMG / G_LOADBLOCK use the same siz encoding
IMG_SIZ = {0: 8, 1: 16, 2: 32, 3: 64}


def settile_fields(w0, w1):
    """Decode gsDPSetTile."""
    return {
        "fmt": (w0 >> 21) & 7,
        "siz": (w0 >> 19) & 3,
        "line": (w0 >> 9) & 0x1FF,
        "tmem": w0 & 0x1FF,
        "tile": (w1 >> 24) & 7,
        "palette": (w1 >> 20) & 0xF,
        "cmt": (w1 >> 18) & 3,
        "maskt": (w1 >> 14) & 0xF,
        "shiftt": (w1 >> 10) & 0xF,
        "cms": (w1 >> 8) & 3,
        "masks": (w1 >> 4) & 0xF,
        "shifts": w1 & 0xF,
    }


def settimg_fields(w0):
    return {
        "fmt": (w0 >> 21) & 7,
        "siz": (w0 >> 19) & 3,
        "width": ((w0 >> 0) & 0xFFFF) + 1,
    }


def loadblock_fields(w0, w1):
    return {
        "uls": (w0 >> 12) & 0xFFF,
        "ult": w0 & 0xFFF,
        "tile": (w1 >> 24) & 7,
        "lrs": (w1 >> 12) & 0xFFF,
        "dxt": w1 & 0xFFF,
    }


def settilesize_fields(w0, w1):
    return {
        "uls": (w0 >> 12) & 0xFFF,
        "ult": w0 & 0xFFF,
        "tile": (w1 >> 24) & 7,
        "lrs": (w1 >> 12) & 0xFFF,
        "lrt": w1 & 0xFFF,
    }


def loadtlut_fields(w0, w1):
    return {
        "count": w0 & 0xFFF,
        "tile": (w1 >> 24) & 7,
        "uls": (w1 >> 12) & 0xFFF,
    }


def disasm(rom, addr, segbase, max_cmds=20000, follow_dl=False, depth=0):
    """Disassemble a display list.  Returns (lines, cmds, bytes_consumed).

    segbase maps segment number -> base file offset for resolving
    G_VTX / G_SETTIMG / G_DL segment addresses.
    """
    lines = []
    cmds = []
    a = addr
    n = 0
    while n < max_cmds and depth < 8:
        if not (0 <= a < rom.size - 7):
            lines.append("  %08X  <out of range>" % a)
            break
        w0 = rom.u32(a)
        w1 = rom.u32(a + 4)
        op = w0 >> 24
        ent = GBI_F3DEX2.get(op)
        if ent is None:
            lines.append("  %08X  %08X %08X  <unknown %02X>" % (a, w0, w1, op))
            break
        name, ln = ent
        if op == 0x01:  # G_VTX
            cnt = ((w0 >> 20) & 0x1F) + 1
            v0 = (w0 >> 4) & 0xF
            ln = 8 + 16 * cnt
            lines.append("  %08X  %s n=%d v=%d" % (a, name, cnt, v0))
            cmds.append({"addr": a, "op": op, "name": name, "w0": w0, "w1": w1,
                         "count": cnt, "v0": v0})
        else:
            lines.append("  %08X  %08X %08X  %s" % (a, w0 & 0xFFFFFF, w1, name))
            c = {"addr": a, "op": op, "name": name, "w0": w0, "w1": w1}
            if op == 0xF5:
                c["tile"] = settile_fields(w0, w1)
            elif op == 0xFD:
                c["img"] = settimg_fields(w0)
                c["seg"] = (w1 >> 24) & 0xF
                c["off"] = w1 & 0xFFFFFF
            elif op == 0xF3:
                c["lb"] = loadblock_fields(w0, w1)
            elif op == 0xF2:
                c["ts"] = settilesize_fields(w0, w1)
            elif op == 0xF0:
                c["tl"] = loadtlut_fields(w0, w1)
            elif op in (0xDE, 0xBE, 0x03, 0x04):
                c["seg"] = (w1 >> 24) & 0xF
                c["off"] = w1 & 0xFFFFFF
            cmds.append(c)
        n += 1
        a += ln
        if op in (0xB8, 0xDF):
            break
    return lines, cmds, a - addr
