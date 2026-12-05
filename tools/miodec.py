"""Try decoding the 14 'MIO0' blocks with the stream starting at the header's
third field (A), which is the offset just past the 0xFF filler run.

Two LZ variants are tried: classic MIO0 (4-bit count nibble) and the
SM64-decomp style used by some hacks.
"""
import struct
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom


def mio0_decode(data, p, size):
    out = bytearray()
    n = len(data)
    i = p
    bits = 0
    desc = 0
    while len(out) < size:
        if bits == 0:
            desc = int.from_bytes(data[i:i + 4], "big")
            i += 4
            bits = 128
        if desc & bits:
            out.append(data[i])
            i += 1
        else:
            b1, b2 = data[i], data[i + 1]
            i += 2
            cnt = (b1 >> 4) + 2
            off = ((b1 & 0xF) << 8) | b2
            if off == 0:
                cnt = b2 + 2
                off = (data[i] << 8) | data[i + 1]
                i += 2
                if off == 0:
                    cnt = int.from_bytes(data[i:i + 2], "big") + 0x12
                    off = (data[i + 2] << 8) | data[i + 3]
                    i += 4
            src = len(out) - off - 1
            if src < 0:
                raise IndexError("neg src")
            for k in range(cnt):
                out.append(out[src + k])
        bits >>= 1
    return bytes(out), i - p


def mio0_decode16(data, p, size):
    """MIO0 with a 16-bit descriptor word."""
    out = bytearray()
    i = p
    bits = 0
    desc = 0
    while len(out) < size:
        if bits == 0:
            desc = int.from_bytes(data[i:i + 2], "big")
            i += 2
            bits = 0x8000
        if desc & bits:
            out.append(data[i])
            i += 1
        else:
            b1, b2 = data[i], data[i + 1]
            i += 2
            cnt = (b1 >> 4) + 2
            off = ((b1 & 0xF) << 8) | b2
            if off == 0:
                cnt = b2 + 2
                off = (data[i] << 8) | data[i + 1]
                i += 2
            src = len(out) - off - 1
            if src < 0:
                raise IndexError("neg src")
            for k in range(cnt):
                out.append(out[src + k])
        bits >>= 1
    return bytes(out), i - p


def main():
    rom = Rom()
    d = rom.data
    blocks = []
    i = 0
    while True:
        i = d.find(b"MIO0", i + 1)
        if i < 0:
            break
        blocks.append(i)
    for p in blocks:
        size, A, B = struct.unpack(">3I", d[p + 4:p + 16])
        res = []
        for label, fn, off in (("mio0@A", mio0_decode, A),
                               ("mio0@B", mio0_decode, B),
                               ("mio0-16@A", mio0_decode16, A),
                               ("mio0-16@B", mio0_decode16, B),
                               ("mio0@16", mio0_decode, 16)):
            try:
                out, used = fn(d, p + off, size)
                res.append("%s used=%05X ok" % (label, used))
            except Exception as e:
                res.append("%s %s" % (label, e))
        print("%08X size=%06X A=%05X B=%05X | %s"
              % (p, size, A, B, " | ".join(res)))


main()
