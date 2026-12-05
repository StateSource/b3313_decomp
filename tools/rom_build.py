"""Reassemble a playable .z64 from rom/ (see tools/rom_split.py).

Concatenates manifest chunks in order, then fixes the N64 6102 header
checksums so the result boots. Blob lengths must match the manifest; if a
blob is meant to change size, update manifest.json (and the offsets of
everything after it) -- the byte-overlay model keeps addresses stable.
"""
import json
import os
import sys

from n64cksum import update_checksums  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROMDIR = os.path.join(ROOT, "rom")


def build(out_path):
    man = json.load(open(os.path.join(ROMDIR, "manifest.json")))
    buf = bytearray()
    for c in man["chunks"]:
        p = os.path.join(ROMDIR, c["file"].replace("/", os.sep))
        data = open(p, "rb").read()
        if len(data) != c["length"]:
            sys.exit("length mismatch for %s: have %d, manifest says %d"
                     % (c["file"], len(data), c["length"]))
        buf += data
    if len(buf) != man["size"]:
        sys.exit("size mismatch: built %d, ROM is %d" % (len(buf), man["size"]))
    if man.get("checksum") == "n64-6102":
        buf = bytearray(update_checksums(buf))
    with open(out_path, "wb") as f:
        f.write(buf)
    return len(buf)


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "build", "b3313.z64")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    n = build(out)
    print("wrote %s (%d bytes)" % (out, n))


if __name__ == "__main__":
    main()
