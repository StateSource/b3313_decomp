"""MIO0 ("SLB!") decompression + ROM-wide block scanner."""
import sys, os, re

MIO0_MAGIC = b"MIO0"


def decode(data, src=0):
    """Decompress a mio0 stream starting at `src`. Returns (out, consumed_bytes)."""
    if data[src:src + 4] != MIO0_MAGIC:
        raise ValueError("bad mio0 magic at %#x" % src)
    size = int.from_bytes(data[src + 4:src + 8], "big")
    c_off = int.from_bytes(data[src + 8:src + 12], "big")
    h_off = int.from_bytes(data[src + 12:src + 16], "big")
    if c_off == 0:
        c_off = 16
    if h_off == 0:
        h_off = 16
    out = bytearray()
    p = src + h_off
    desc = 0
    mask = 1
    while len(out) < size:
        if mask == 1:
            desc = data[p]
            p += 1
            mask = 0x80
        if desc & mask:
            out.append(data[p])
            p += 1
        else:
            off = (data[p] << 8) | data[p + 1]
            p += 2
            cnt = (off >> 12) + 2
            off &= 0x0FFF
            if off == 0:
                cnt += 1
                off = data[p] << 4
                p += 1
                if off == 0:
                    cnt += 16
                    off = data[p] << 12
                    p += 1
                    if off == 0:
                        cnt = int.from_bytes(data[p:p + 2], "big") + 0x12
                        p += 2
            start = len(out) - off - 1
            for i in range(cnt):
                out.append(out[start + i])
        mask >>= 1
    end = src + c_off
    csize = size
    # compute compressed end by re-walking to find where data ended
    return bytes(out[:size]), p - src


def scan(data, start=0, end=None):
    """Yield (offset, uncompressed_size, total_size) for every mio0 header."""
    end = end or len(data)
    pos = start
    while True:
        i = data.find(MIO0_MAGIC, pos, end)
        if i < 0:
            return
        size = int.from_bytes(data[i + 4:i + 8], "big")
        c_off = int.from_bytes(data[i + 8:i + 12], "big")
        h_off = int.from_bytes(data[i + 12:i + 16], "big")
        if size and size < 0x4000000 and c_off in (0, 16) and h_off in (0, 16, 20, 24):
            yield i, size, c_off, h_off
        pos = i + 4


def scan_valid(data, start=0, end=None, limit=None):
    """mio0 headers that actually decompress to the declared size."""
    n = 0
    for i, size, c_off, h_off in scan(data, start, end):
        try:
            out, used = decode(data, i)
        except Exception:
            continue
        if len(out) != size:
            continue
        yield i, size, used
        n += 1
        if limit and n >= limit:
            return


if __name__ == "__main__":
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    from rom import Rom
    rom = Rom()
    blocks = list(scan_valid(rom.data))
    print("valid mio0 blocks:", len(blocks))
    tot = sum(b[1] for b in blocks)
    comp = sum(b[2] for b in blocks)
    print("uncompressed total: %#x  compressed total: %#x" % (tot, comp))
    lo = min(b[0] for b in blocks)
    hi = max(b[0] for b in blocks)
    print("range: %#x .. %#x" % (lo, hi))
    for b in blocks[:25]:
        print("  %#010x  out %8d  in %8d" % b)
