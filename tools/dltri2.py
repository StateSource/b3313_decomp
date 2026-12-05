"""dltri2.py -- decide the G_TRI1 index encoding by tracking the vertex buffer.

All candidates put three index bytes in w1 (big-endian byte order), differing
only in the scale factor (and, for F3D_GBI, a flag byte at w1>>24):
  F3D_GBI   : w1 = flag<<24 | (v0*10)<<16 | (v1*10)<<8 | (v2*10)
  F3DEX_GBI : w1 = (v0*2)<<16 | (v1*2)<<8 | (v2*2)
  raw       : w1 = v0<<16 | v1<<8 | v2
G_VTX (F3D_GBI): n = ((w0>>20)&0xF)+1, v0 = (w0>>16)&0xF, len = w0&0xFFFF
"""
import sys
sys.path.insert(0, __file__.rsplit("\\", 1)[0])
from rom import Rom
from collections import Counter

ROM = "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"
F3D_OPS = set([0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
               0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8,
               0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0]) | set(range(0xE4, 0x100))


def main():
    rom = Rom(ROM)
    addrs = [int(l, 16) for l in open("build/fast3d.txt") if l.strip()]
    stats = {s: Counter() for s in (10, 2, 1)}
    flags = Counter()
    v0_field = Counter()
    n_field = Counter()
    samples = []
    for a0 in addrs:
        a = a0
        hi = 0
        while 0 <= a < rom.size - 7:
            w0 = rom.u32(a)
            w1 = rom.u32(a + 4)
            op = w0 >> 24
            if op not in F3D_OPS:
                break
            if op == 0x04:
                n = ((w0 >> 20) & 0xF) + 1
                v0 = (w0 >> 16) & 0xF
                v0_field[v0] += 1
                n_field[n] += 1
                hi = max(hi, v0 + n)
            elif op == 0xBF:
                if len(samples) < 12:
                    samples.append((a0, a, hi, w1))
                flags[w1 >> 24] += 1
                b2, b1, b0 = (w1 >> 16) & 0xFF, (w1 >> 8) & 0xFF, w1 & 0xFF
                for s in (10, 2, 1):
                    if b2 % s or b1 % s or b0 % s:
                        stats[s]["indivisible"] += 1
                        continue
                    vs = (b2 // s, b1 // s, b0 // s)
                    stats[s]["maxidx"] = max(stats[s]["maxidx"], max(vs))
                    if max(vs) < hi:
                        stats[s]["ok"] += 1
                    else:
                        stats[s]["oob"] += 1
            if op == 0xB8:
                break
            a += 8
    for s in (10, 2, 1):
        print("scale=%-3d %s" % (s, dict(stats[s])))
    print("w1>>24 (F3D_GBI flag byte) histogram:", dict(sorted(flags.items())))
    print("G_VTX v0 field:", dict(sorted(v0_field.items())))
    print("G_VTX n field:", dict(sorted(n_field.items())))
    print("samples (list, cmd, vbufHi, w1):")
    for s in samples:
        print("   %08X +%04X hi=%2d w1=%08X" % s)


if __name__ == "__main__":
    main()
