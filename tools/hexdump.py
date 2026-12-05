"""hexdump.py -- raw hex dump of a ROM file-offset range.

Usage: python tools/hexdump.py 012965C0 0x120
"""
import sys
sys.path.insert(0, __file__.rsplit("\\", 1)[0])
from rom import Rom

ROM = "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"


def main():
    a = int(sys.argv[1], 16)
    n = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x80
    r = Rom(ROM)
    for o in range(a, a + n, 16):
        b = r.read(o, 16)
        hx = " ".join("%02X" % x for x in b)
        asc = "".join(chr(x) if 32 <= x < 127 else "." for x in b)
        print("%08X  %-47s %s" % (o, hx, asc))


if __name__ == "__main__":
    main()
