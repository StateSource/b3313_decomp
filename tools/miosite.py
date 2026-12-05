"""Locate every MIPS word that materialises the 'MIO0' magic in a register.

`lui rt, 0x4D49`  -> 0x3C004D49 | 0x001F0000 (rt field)
`ori  rt, r0, 0x4F30` etc. also possible; we scan for the lui halves and for
the two 16-bit halves compared against the magic, then disassemble a window
around each hit so we can tell live code from data coincidence.
"""
import os
import struct
import sys

from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_BIG_ENDIAN

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, VA_DELTA


def main():
    rom = Rom()
    d = rom.data
    hits = []
    for p in range(0, len(d) - 4, 4):
        w = struct.unpack_from(">I", d, p)[0]
        if (w & 0xFFFF0000) == 0x3C004D49:      # lui rt, 0x4D49
            hits.append((p, "lui 0x4D49"))
        elif (w & 0xFC1F0000) == 0x34004F30:    # ori rt, r0, 0x4F30
            hits.append((p, "ori 0x4F30"))
        elif (w & 0xFFFF0000) == 0x3C004F30:    # lui rt, 0x4F30
            hits.append((p, "lui 0x4F30"))
    print("hits:", len(hits))
    for p, kind in hits:
        print("  file %08X  VA %08X  %s" % (p, p + VA_DELTA, kind))

    if not hits:
        return
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_BIG_ENDIAN)
    for p, kind in hits[:4]:
        lo = (p - 0x180) & ~3
        hi = (p + 0x400) & ~3
        print("\n=== disasm file %08X..%08X (VA %08X..%08X) around %s ==="
              % (lo, hi, lo + VA_DELTA, hi + VA_DELTA, kind))
        n = 0
        for ins in md.disasm(d[lo:hi], lo + VA_DELTA):
            mark = "   <<<<< %s" % kind if ins.address - VA_DELTA == p else ""
            print("  %08X %08X  %-8s %s%s"
                  % (ins.address, struct.unpack(">I", d[ins.address - VA_DELTA:
                                                        ins.address - VA_DELTA + 4])[0],
                     ins.mnemonic, ins.op_str, mark))
            n += 1
        print("  (%d instructions decoded)" % n)


main()
