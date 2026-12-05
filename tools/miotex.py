"""Test whether the MIO0 payload regions are raw RGBA5551 texture data.

For each block the payload is [p+B, p+B+size).  We interpret it as a u16
RGBA5551 texel array and score candidate row widths by vertical coherence
(mean |pixel[i] - pixel[i+w]|), the metric already validated for B3313
textures.  Blocks that score well are exported as PNGs.
"""
import os
import struct
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom

WIDTHS = [16, 32, 64, 128, 256, 512, 1024, 2048, 4096]


def blocks_of(d):
    out, i = [], 0
    while True:
        i = d.find(b"MIO0", i + 1)
        if i < 0:
            return out
        out.append(i)


def rgba5551(v):
    r = (v >> 10) & 0x1F
    g = (v >> 5) & 0x1F
    b = v & 0x1F
    a = (v & 1) * 255
    return (r * 255 // 31, g * 255 // 31, b * 255 // 31, a)


def coherence(px, w, n):
    """Mean abs difference between vertically and horizontally adjacent RGBA."""
    if n <= w + 1:
        return 0.0, 0.0
    v = 0
    for i in range(n - w):
        a = px[i]
        b = px[i + w]
        v += abs(a[0] - b[0]) + abs(a[1] - b[1]) + abs(a[2] - b[2])
    h = 0
    for i in range(n - 1):
        a = px[i]
        b = px[i + 1]
        h += abs(a[0] - b[0]) + abs(a[1] - b[1]) + abs(a[2] - b[2])
    return v / (n - w), h / (n - 1)


def main():
    rom = Rom()
    d = rom.data
    os.makedirs("out/assets/decomp", exist_ok=True)
    for bi, p in enumerate(blocks_of(d)):
        size, A, B = struct.unpack(">3I", d[p + 4:p + 16])
        pay = d[p + B:p + B + size]
        n = len(pay) // 2
        vals = struct.unpack(">%dH" % n, pay[:n * 2])
        px = [rgba5551(v) for v in vals]
        alpha0 = sum(1 for v in vals if not (v & 1))
        print("block %2d %08X size=%06X texels=%d alpha0=%d" %
              (bi, p, size, n, alpha0))
        best = None
        for w in WIDTHS:
            if w >= n:
                continue
            v, h = coherence(px, w, n)
            score = h / v if v else 0.0
            print("    w=%5d h=%5d  vert=%.2f horiz=%.2f ratio=%.2f"
                  % (w, n // w, v, h, score))
            if best is None or score > best[1]:
                best = (w, score, v, h)
        w = best[0]
        hgt = n // w
        img = Image.new("RGBA", (w, hgt))
        img.putdata(px[:w * hgt])
        fn = "out/assets/decomp/block%02d_%08X_w%d.png" % (bi, p, w)
        img.save(fn)
        print("    -> %s (%dx%d) best ratio=%.2f" % (fn, w, hgt, best[1]))


main()
