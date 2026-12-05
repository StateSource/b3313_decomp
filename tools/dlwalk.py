"""dlwalk.py -- decisive experiment: walk every known display list with a
strict fixed 8-byte step (no variable-length commands) and see how many
terminate exactly on G_ENDDL (0xB8).

Also reports, for G_TRI1 (0xBF), which word actually carries the vertex
indices (w0 low 24 vs w1 low 24).
"""
import sys
sys.path.insert(0, __file__.rsplit("\\", 1)[0])
from rom import Rom
from collections import Counter

ROM = "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"

# F3D / F3DEX opcode set (ref/gbi.h lines 45-81)
F3D_OPS = set([
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
    0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA,
    0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0,
]) | set(range(0xE4, 0x100))


def main():
    rom = Rom(ROM)
    addrs = [int(l, 16) for l in open("build/fast3d.txt") if l.strip()]
    stop = Counter()
    ops = Counter()
    ok = 0
    tri_w0 = tri_w1 = tri_both = tri_none = 0
    vtx_len_mismatch = 0
    vtx_n = Counter()
    for a0 in addrs:
        a = a0
        n = 0
        term = None
        while n < 200000:
            if not (0 <= a < rom.size - 7):
                term = "RANGE"
                break
            w0 = rom.u32(a)
            w1 = rom.u32(a + 4)
            op = w0 >> 24
            if op not in F3D_OPS:
                term = "BADOP:%02X" % op
                break
            ops[op] += 1
            n += 1
            if op == 0xB8:
                term = "ENDDL"
                break
            if op == 0x04:  # G_VTX
                cnt = ((w0 >> 20) & 0xF) + 1
                ln16 = w0 & 0xFFFF
                if ln16 != 16 * cnt:
                    vtx_len_mismatch += 1
                vtx_n[cnt] += 1
            if op == 0xBF:  # G_TRI1
                x = w0 & 0xFFFFFF
                y = w1 & 0xFFFFFF
                if x and y:
                    tri_both += 1
                elif x:
                    tri_w0 += 1
                elif y:
                    tri_w1 += 1
                else:
                    tri_none += 1
            a += 8
        stop[term.split(":")[0] if term else "LIMIT"] += 1
        if term == "ENDDL":
            ok += 1
    print("lists: %d   terminated on G_ENDDL: %d" % (len(addrs), ok))
    print("\nstop reason:")
    for k, v in stop.most_common(20):
        print("   %-12s %d" % (k, v))
    print("\nG_TRI1 index word: w0-only=%d w1-only=%d both=%d neither=%d"
          % (tri_w0, tri_w1, tri_both, tri_none))
    print("G_VTX: n=((w0>>20)&0xF)+1 vs (w0&0xFFFF)==16*n mismatches: %d"
          % vtx_len_mismatch)
    print("G_VTX vertex counts:", dict(sorted(vtx_n.items())))
    print("\nopcode histogram (all commands):")
    for k, v in ops.most_common(60):
        print("   %02X %d" % (k, v))


if __name__ == "__main__":
    main()
