"""Shared ROM access + B3313 layout helpers.

B3313 ("Build 3313", SM64 Internal Plexus) v1.0.2.
Segment 0 is loaded from file 0x1000 to VA 0x80246000  =>  VA = file + 0x80245000.
"""
import os, re, struct

ROM_PATH = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                        "b3313v1.0.2 6150ce351a4b5263dfebff62.z64")

SEG0_FILE = 0x1000
SEG0_VA   = 0x80246000
VA_DELTA  = SEG0_VA - SEG0_FILE          # 0x80245000

# BIFE-confirmed constants (B3313 is built on the US SM64 ROM)
LEVEL_SCRIPT_HEAD = 0x2ABCA0             # segments[0x15].start
SEG02_RANGE       = (0x108A40, 0x114750)
MACRO_PRESET_TABLE = 0xEC7E0
VERSION_MARKER    = 0x1201FF8


class Rom:
    def __init__(self, path=ROM_PATH):
        self.path = path
        self.data = open(path, "rb").read()
        self.size = len(self.data)

    def __len__(self):
        return self.size

    def u8(self, o):
        return self.data[o]

    def u16(self, o):
        return struct.unpack_from(">H", self.data, o)[0]

    def u32(self, o):
        return struct.unpack_from(">I", self.data, o)[0]

    def s32(self, o):
        return struct.unpack_from(">i", self.data, o)[0]

    def read(self, o, n):
        return self.data[o:o + n]

    def slice(self, o, e):
        return self.data[o:e]

    # ---- address helpers -------------------------------------------------
    @staticmethod
    def file_to_va(off):
        return off + VA_DELTA

    @staticmethod
    def va_to_file(va):
        return va - VA_DELTA

    def in_file(self, off):
        return 0 <= off < self.size


def load_symbols(path):
    """Parse the dev symbol dump: '<8 hex addr> <name>' (one per line)."""
    syms = {}
    pat = re.compile(r"^([0-9a-fA-F]{1,8})\s+(\S.*)$")
    with open(path, "r", errors="replace") as f:
        for line in f:
            m = pat.match(line.strip())
            if m:
                syms[int(m.group(1), 16)] = m.group(2).strip()
    return syms


def version_info(rom):
    b = rom.read(VERSION_MARKER, 8)
    return {
        "raw": b.hex(" "),
        "major": b[4], "minor": b[5], "patch": b[6], "revision": b[7],
    }
