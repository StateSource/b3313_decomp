"""dlfields.py -- verify F3D_BETA field layouts empirically.

Checks:
  * G_TRI1 (0xBF): indices at gF_(v0,5,19)|gF_(v1,5,14)|gF_(v2,5,9) in w1
  * G_TRI2 (0xB1): same, plus w0 low 24 for the second tri
  * G_VTX  (0x04): v0 at gF_(v0,4,16)
  * G_MTX  (0x01): param at gF_(param,8,16), size at gF_(16,16,0)
  * G_MOVEMEM(0x03): index gF_(index,8,16) | size gF_(size,16,0)
  * G_DL   (0x06): branch bit at shift 16
  * G_TEXTURE(0xBB): level gF_(level,3,11) | tile gF_(tile,3,8) | on gF_(on,1,0)
  * G_MOVEWORD(0xBC): mask gF_(index,8,8) | num gF_(index,8,0)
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


def main():
    rom = Rom(ROM)
    addrs = [int(l, 16) for l in open("build/fast3d.txt") if l.strip()]
    tri_max = 0
    tri_hi = Counter()
    vtx_v0 = Counter()
    mtx_param = Counter()
    mtx_size = Counter()
    mm_index = Counter()
    mm_size = Counter()
    dl_branch = Counter()
    tx = Counter()
    mw_mask = Counter()
    om_l = Counter()
    om_h = Counter()
    gm_clear = Counter()
    gm_set = Counter()
    scissor = Counter()
    combine = Counter()
    for a0 in addrs:
        a = a0
        while 0 <= a < rom.size - 7:
            w0 = rom.u32(a)
            w1 = rom.u32(a + 4)
            op = w0 >> 24
            if op not in F3D_OPS:
                break
            if op == 0xBF:
                v0, v1, v2 = f(w1, 0x1F, 19), f(w1, 0x1F, 14), f(w1, 0x1F, 9)
                flag = f(w1, 1, 8)
                tri_max = max(tri_max, v0, v1, v2)
                tri_hi[(w1 >> 5) & 0xF] += 1
            elif op == 0xB1:
                v0, v1, v2 = f(w1, 0x1F, 19), f(w1, 0x1F, 14), f(w1, 0x1F, 9)
                u0, u1, u2 = f(w0, 0x1F, 19), f(w0, 0x1F, 14), f(w0, 0x1F, 9)
                tri_max = max(tri_max, v0, v1, v2, u0, u1, u2)
            elif op == 0x04:
                cnt = f(w0, 0xF, 20) + 1
                v0 = f(w0, 0xF, 16)
                if v0 + cnt > 64:
                    vtx_v0[(cnt, v0)] += 1
            elif op == 0x01:
                mtx_param[f(w0, 0xFF, 16)] += 1
                mtx_size[w0 & 0xFFFF] += 1
            elif op == 0x03:
                mm_index[f(w0, 0xFF, 16)] += 1
                mm_size[w0 & 0xFFFF] += 1
            elif op == 0x06:
                dl_branch[f(w0, 1, 16)] += 1
            elif op == 0xBB:
                tx[(f(w1, 7, 11), f(w1, 7, 8), f(w1, 1, 0))] += 1
            elif op == 0xBC:
                mw_mask[f(w0, 0xFF, 8)] += 1
            elif op == 0xB9:
                om_l[(f(w0, 0x1F, 8), f(w0, 0x3F, 2))] += 1
            elif op == 0xBA:
                om_h[(f(w0, 0x1F, 8), f(w0, 0x3F, 2))] += 1
            elif op in (0xB6, 0xB7):
                gm_clear[(op, w0 & 0xFFFFFF, w1)] += 1
            elif op == 0xED:
                scissor[(f(w0, 0xFFF, 12), f(w0, 0xFFF, 0), f(w1, 0xFFF, 12), f(w1, 0xFFF, 0))] += 1
            if op == 0xB8:
                break
            a += 8
    print("G_TRI1/TRI2 max index seen: %d  (5-bit field max = 31)" % tri_max)
    print("G_TRI1 w1 bits 5-8 histogram:", dict(sorted(tri_hi.items())))
    print("G_VTX (cnt,v0) pairs overflowing 64 slots:", dict(vtx_v0.most_common(8)))
    print("G_MTX param byte:", dict(mtx_param.most_common(12)))
    print("G_MTX w0&0xFFFF:", dict(mtx_size.most_common(6)))
    print("G_MOVEMEM index byte:", dict(mm_index.most_common(16)))
    print("G_MOVEMEM size:", dict(mm_size.most_common(8)))
    print("G_DL branch bit:", dict(dl_branch))
    print("G_TEXTURE (level,tile,on):", dict(tx.most_common(12)))
    print("G_MOVEWORD mask:", dict(mw_mask.most_common(16)))
    print("G_SETOTHERMODE_L (shift,len):", dict(om_l.most_common(12)))
    print("G_SETOTHERMODE_H (shift,len):", dict(om_h.most_common(12)))
    print("G_GEOMETRYMODE samples:", list(gm_clear.most_common(6)))
    print("G_SETSCISSOR samples:", list(scissor.most_common(6)))


if __name__ == "__main__":
    main()
