"""Nintendo/VADPCM (AL ADPCM) decoder + AIFF writer, in pure Python.

Math ported 1:1 from sm64 tools/aifc_decode.c (my_decodeframe,
inner_product, readaifccodebook). Unlike that tool we do *not* run the
re-encode/permute round-trip -- that loop exists to make samples re-encodable
byte-for-byte and can spin forever on B3313's repacked data. For export we
only need the decoded waveform.
"""
import struct

M32 = 0xFFFFFFFF


def _clamp16(x):
    if x < -0x8000:
        return -0x8000
    if x > 0x7FFF:
        return 0x7FFF
    return x


def build_codebook(table, order, npredictors):
    """Expand the flat int16 codebook into coefTable[p][i][k].

    `table` is the raw 16*order*npredictors int16 list from the book record,
    stored per the ROM layout (predictor-major, then order, then 8 filters).
    """
    flat = list(table)
    idx = 0
    coef = []
    for p in range(npredictors):
        entry = [[0] * (order + 8) for _ in range(8)]
        for j in range(order):
            for k in range(8):
                entry[k][j] = flat[idx]
                idx += 1
        for k in range(1, 8):
            entry[k][order] = entry[k - 1][order - 1]
        entry[0][order] = 1 << 11
        for k in range(1, 8):
            for j in range(k):
                entry[j][k + order] = 0
            for j in range(k, 8):
                entry[j][k + order] = entry[j - k][order]
        coef.append(entry)
    assert idx == len(flat), (idx, len(flat))
    return coef


def _inner_product(v1, v2):
    out = 0
    for a, b in zip(v1, v2):
        out += a * b
    return out >> 11  # floor(out / 2**11), matches the C idiom


def _decode_frame(frame, state, order, coef):
    ix = [0] * 16
    header = frame[0]
    scale = 1 << (header >> 4)
    optimalp = header & 0xF
    for i in range(0, 16, 2):
        c = frame[1 + i // 2]
        ix[i] = c >> 4
        ix[i + 1] = c & 0xF
    for i in range(16):
        if ix[i] >= 8:
            ix[i] -= 16
        ix[i] *= scale

    table = coef[optimalp]
    for j in range(2):
        in_vec = [0] * 16
        base = 16 - order if j == 0 else 8 - order
        for i in range(order):
            in_vec[i] = state[base + i]
        for i in range(8):
            ind = j * 8 + i
            in_vec[order + i] = ix[ind]
            state[ind] = _inner_product(in_vec[:order + i + 1],
                                        table[i][:order + i + 1]) + ix[ind]


def decode(data, order, npredictors, table):
    """Decode VADPCM bytes -> list of signed 16-bit samples."""
    if len(data) % 9 == 1:
        data = data[:-1]
    assert len(data) % 9 == 0, len(data)
    coef = build_codebook(table, order, npredictors)
    state = [0] * 16
    out = []
    for off in range(0, len(data), 9):
        _decode_frame(data[off:off + 9], state, order, coef)
        out.extend(_clamp16(s) for s in state)
    return out


def _f80(x):
    """Serialize a Python number as an 80-bit IEEE 754 extended value."""
    if x == 0:
        return b"\0" * 10
    import math
    exp = math.floor(math.log2(abs(x)))
    mant = int(round(abs(x) / 2 ** (exp - 63)))
    exp_field = (exp + 16383) & 0x7FFF
    return struct.pack(">H", exp_field) + struct.pack(">Q", mant & 0xFFFFFFFFFFFFFFFF)


def write_aiff(samples, sample_rate, path, loop=None):
    """Write an uncompressed 16-bit mono AIFF.

    Chunks are COMM, then MARK + INST when the sample has a usable loop, then
    SSND carrying the decoded PCM. Loop start/end from the ROM are already in
    decoded-sample units, so they go straight into the MARK chunk.
    """
    pcm = b"".join(struct.pack(">h", s) for s in samples)
    if len(pcm) & 1:
        pcm += b"\0"

    n = len(samples)
    chunks = [(b"COMM", struct.pack(">hIh", 1, n, 16) + _f80(sample_rate))]

    if loop and loop.get("count"):
        start, end = int(loop["start"]), int(loop["end"])
        if 0 <= start < end <= n:
            markers = b""
            for mid, pos, name in ((1, start, b"start"), (2, end, b"end")):
                markers += struct.pack(">II", mid, pos)
                markers += bytes([len(name)]) + name
                if (1 + len(name)) & 1:
                    markers += b"\0"
            chunks.append((b"MARK", struct.pack(">H", 2) + markers))
            # InstrumentChunk: baseNote, detune, IDECount=2, then a sustain
            # loop (mode 1 = "loop continuously", markers 1..2) and an unused
            # release loop (mode 0 = no loop). Padded to the usual 20 bytes.
            inst = struct.pack(">BBB", 0, 0, 2)
            inst += struct.pack(">BBHHH", 1, 1, 1, 2, 0)
            inst += struct.pack(">BBHHH", 2, 0, 0, 0, 0)
            inst += b"\0"
            chunks.append((b"INST", inst))

    chunks.append((b"SSND", struct.pack(">II", 0, 0) + pcm))
    form = b"".join(cid + struct.pack(">I", len(d)) + d +
                    (b"\0" if len(d) & 1 else b"") for cid, d in chunks)
    with open(path, "wb") as f:
        f.write(b"FORM" + struct.pack(">I", 4 + len(form)) + b"AIFF" + form)
