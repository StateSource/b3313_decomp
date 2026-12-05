"""Score format hypotheses for a texture region by pixel coherence."""
import sys, struct, os, json, collections
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "tools"))
from rom import Rom

rom = Rom()


def coh(px, w):
    n = len(px)
    if n <= w + 1:
        return 0.0, 0.0
    v = sum(abs(px[i][0] - px[i + w][0]) + abs(px[i][1] - px[i + 1][1]) if False
            else abs(px[i][0] - px[i + w][0]) + abs(px[i][1] - px[i + w][1]) +
            abs(px[i][2] - px[i + w][2]) for i in range(n - w)) / (n - w)
    h = sum(abs(px[i][0] - px[i + 1][0]) + abs(px[i][1] - px[i + 1][1]) +
            abs(px[i][2] - px[i + 1][2]) for i in range(n - 1)) / (n - 1)
    return v, h


def rgba16_be(b):
    v = struct.unpack(">%dH" % (len(b) // 2), b)
    return [(((x >> 11) & 31) * 255 // 31, ((x >> 6) & 31) * 255 // 31,
             ((x >> 1) & 31) * 255 // 31) for x in v]


def rgba16_le(b):
    v = struct.unpack("<%dH" % (len(b) // 2), b)
    return [(((x >> 11) & 31) * 255 // 31, ((x >> 6) & 31) * 255 // 31,
             ((x >> 1) & 31) * 255 // 31) for x in v]


def ia16(b):
    v = struct.unpack(">%dH" % (len(b) // 2), b)
    return [(x >> 8, x >> 8, x >> 8) for x in v]


def i8(b):
    return [(x, x, x) for x in b]


def i4(b):
    out = []
    for x in b:
        out.append(((x >> 4) * 17,) * 3)
        out.append(((x & 15) * 17,) * 3)
    return out


def ci8(b):
    return [(x, 0, 0) for x in b]  # palette unknown; use index as red


def ci4(b):
    out = []
    for x in b:
        out.append((x >> 4, 0, 0))
        out.append((x & 15, 0, 0))
    return out


def rgba32(b):
    return [(b[i], b[i + 1], b[i + 2]) for i in range(0, len(b), 4)]


def ascii_art(px, w, h):
    chars = " .:-=+*#%@"
    for r in range(h):
        row = px[r * w:r * w + w]
        print("".join(chars[min(9, sum(p) // 3 * 10 // 255)] for p in row))


def main():
    off = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x1c92078
    n = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x800
    b = rom.read(off, n)
    print("region %08X len %X" % (off, n))
    for name, fn in (("rgba16be", rgba16_be), ("rgba16le", rgba16_le),
                     ("ia16", ia16), ("rgba32", rgba32), ("i8", i8),
                     ("i4", i4), ("ci8", ci8), ("ci4", ci4)):
        px = fn(b)
        best = None
        for w in (4, 8, 16, 32, 64, 128):
            if w >= len(px):
                continue
            v, h = coh(px, w)
            if best is None or (v + h) < best[1]:
                best = (w, v + h, v, h)
        print("  %-9s n=%5d  best w=%4d vert=%.1f horiz=%.1f" %
              (name, len(px), best[0], best[2], best[3]))
    print()
    print("== rgba16be ascii (%d bytes) ==" % n)
    px = rgba16_be(b)
    w = 32
    ascii_art(px, w, len(px) // w)


main()
