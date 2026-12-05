"""Dump the script bank that holds the 31 delta-+0 `0x1A` container records."""
import sys

from rom import Rom


def hexdump(r, p, n, base=0):
    for i in range(0, n, 16):
        row = r.read(p + i, 16)
        print("  %08X  %s  %s" % (base + p + i, row.hex(" "),
                                  "".join(chr(c) if 32 <= c < 127 else "."
                                          for c in row)))


def main():
    r = Rom()
    sites = [int(x, 16) for x in sys.argv[1:]] or ["00269F40", "004EB594"]
    for s in sites:
        print("=== around %08X ===" % s)
        # hexdump labels rows as (base + p + i); p is already the real offset.
        hexdump(r, s - 0x60, 0xC0)
        print()


main()
