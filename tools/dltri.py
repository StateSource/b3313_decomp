"""dltri.py -- decide the G_TRI1 index layout by tracking the vertex buffer.

For each list we simulate the SP vertex buffer: G_VTX loads n verts at slot v0
(buffer high-water = v0+n). Every later G_TRI1 must reference indices strictly
below that high-water. We try both candidate layouts and count violations.
"""
import sys
sys.path.insert(0, __file__.rsplit("\\", 1)[0])
from rom import Rom
from collections import Counter

ROM = "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"
F3D_OPS = set([0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
               0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8,
               0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0]) | set(range(0xE4, 0x100))


def f(w, mask, shift):
    return (w >> shift) & mask


LAYOUTS = {
    # name -> (shifts, width)
    "F3D_GBI  6bit 17/11/5": ((17, 11, 5), 6),
    "F3DEX_GBI 5bit 19/14/9": ((19, 14, 9), 5),
}


def main():
    rom = Rom(ROM)
    addrs = [int(l, 16) for l in open("build/fast3d.txt") if l.strip()]
    stats = {k: Counter() for k in LAYOUTS}
    maxidx = {k: 0 for k in LAYOUTS}
    for a0 in addrs:
        a = a0
        hi = {k: 0 for k in LAYOUTS}
        while 0 <= a < rom.size - 7:
            w0 = rom.u32(a)
            w1 = rom.u32(a + 4)
            op = w0 >> 24
            if op not in F3D_OPS:
                break
            if op == 0x04:                      # G_VTX
                n = f(w0, 0xF, 20) + 1
                v0 = f(w0, 0xF, 16)
                for k in LAYOUTS:
                    hi[k] = max(hi[k], v0 + n)
            elif op == 0xBF:                    # G_TRI1
                for k, (sh, wid) in LAYOUTS.items():
                    vs = [f(w1, (1 << wid) - 1, s) for s in sh]
                    maxidx[k] = max(maxidx[k], *vs)
                    if max(vs) >= hi[k]:
                        stats[k]["oob"] += 1
                    else:
                        stats[k]["ok"] += 1
            elif op == 0xB1:                    # G_TRI2
                for k, (sh, wid) in LAYOUTS.items():
                    vs = [f(w1, (1 << wid) - 1, s) for s in sh]
                    vs += [f(w0, (1 << wid) - 1, s) for s in sh]
                    maxidx[k] = max(maxidx[k], *vs)
                    if max(vs) >= hi[k]:
                        stats[k]["oob2"] += 1
                    else:
                        stats[k]["ok2"] += 1
            if op == 0xB8:
                break
            a += 8
    for k in LAYOUTS:
        print("%-22s %s  maxIndex=%d" % (k, dict(stats[k]), maxidx[k]))


if __name__ == "__main__":
    main()
