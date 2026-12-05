"""MIO0-style decoder for B3313's asset container.

Header seen in this ROM (14 blocks):
    'MIO0'  u32 decompressedSize  u32 A  u32 B   (B == A + 2)
followed immediately by 0xFF filler, then the stream.
"""
import sys, os


def decode(data, p, limit=0x400000):
    """Decode a standard mio0 stream starting at p.  Returns (out, consumed)."""
    out = bytearray()
    n = len(data)
    i = p
    desc = 0
    bits = 0
    while len(out) < limit:
        if bits == 0:
            if i + 16 > n:
                raise IndexError("descriptor overrun")
            desc = int.from_bytes(data[i:i + 16], "big")
            i += 16
            bits = 128
        if desc & bits:
            if i + 1 > n:
                raise IndexError("literal overrun")
            out.append(data[i])
            i += 1
        else:
            if i + 2 > n:
                raise IndexError("match overrun")
            b1 = data[i]
            b2 = data[i + 1]
            i += 2
            count = b1 >> 4
            if count == 0:
                count = (data[i] + 16) if i < n else 0
                i += 1
                if i + 2 > n:
                    raise IndexError("match offset overrun")
                b1 = data[i]
                b2 = data[i + 1]
                i += 2
            else:
                count += 2
            off = ((b1 & 0x0F) << 8) | b2
            if off == 0 or len(out) - off - count < 0:
                raise IndexError("bad back-reference off=%d count=%d at %d" % (off, count, len(out)))
            src = len(out) - off - 1
            for _ in range(count):
                out.append(out[src])
                src += 1
        bits >>= 1
        if bits == 0 and i >= n:
            break
    return bytes(out), i - p


def main():
    path = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                        "b3313v1.0.2 6150ce351a4b5263dfebff62.z64")
    data = open(path, "rb").read()
    i = 0
    blocks = []
    while True:
        i = data.find(b"MIO0", i + 1)
        if i < 0:
            break
        blocks.append(i)
    print("blocks:", len(blocks))
    for p in blocks:
        size = int.from_bytes(data[p + 4:p + 8], "big")
        A = int.from_bytes(data[p + 8:p + 12], "big")
        B = int.from_bytes(data[p + 12:p + 16], "big")
        best = None
        for off in (16, 20, 24, 32, 0x110, 0x120):
            try:
                out, used = decode(data, p + off, size)
                best = (off, used, len(out))
                break
            except Exception as e:
                if best is None:
                    best = ("fail@%d: %s" % (off, e),)
        print("%08X size=%06X A=%05X B=%05X  ->  %s" % (p, size, A, B, best))


if __name__ == "__main__":
    main()
