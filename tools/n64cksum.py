"""N64 (CIC-NUS-6102) boot checksum, ported from sm64tools/n64cksum.c.

The SM64 boot code replicates this algorithm; if the header CRCs at 0x10/0x14
don't match, real hardware (and some emulators) refuse to boot.
"""
import struct
import sys

M32 = 0xFFFFFFFF


def n64cksum_calc_6102(buf):
    seed = 0xF8CA4DDB + 1
    a3 = t2 = t3 = s0 = a2 = t4 = seed
    buf_offset = 0x1000
    for _ in range(0x100000 // 4):
        v0 = struct.unpack_from(">I", buf, buf_offset)[0]
        v1 = a3 + v0
        a1 = v1 & M32
        if v1 > M32:
            t2 = (t2 + 1) & M32
        shift = v0 & 0x1F
        t8 = v0 >> (32 - shift) if shift else 0
        t6 = (v0 << shift) & M32
        a0 = t6 | t8
        a3 = a1
        t3 ^= v0
        s0 = (s0 + a0) & M32
        if a2 < v0:
            a2 ^= a3 ^ v0
        else:
            a2 ^= a0
        t7 = v0 ^ s0
        buf_offset += 4
        t4 = (t4 + t7) & M32
    return ((a3 ^ t2) ^ t3) & M32, ((s0 ^ a2) ^ t4) & M32


def update_checksums(buf):
    """Return a copy of buf with header CRCs recomputed."""
    out = bytearray(buf)
    ck = n64cksum_calc_6102(out)
    struct.pack_into(">II", out, 0x10, *ck)
    return bytes(out)


def main():
    p = sys.argv[1]
    data = open(p, "rb").read()
    want = struct.unpack_from(">II", data, 0x10)
    got = n64cksum_calc_6102(data)
    print("stored     %08X %08X" % want)
    print("calculated %08X %08X" % got)
    print("MATCH" if want == got else "MISMATCH")


if __name__ == "__main__":
    main()
