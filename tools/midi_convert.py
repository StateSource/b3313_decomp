"""Run tools/m642mid_cli.exe over a directory of .m64 sequences.

Shared by tools/audio_export.py (inline MIDI stage) and tools/midi_export.py
(standalone `make midi`).  The converter is a re-hosted .NET WinForms app and
occasionally dies with EndOfStreamException on a file that converts fine on
the next attempt, so each sequence gets RETRIES attempts and the output is
validated before it is accepted.
"""
import os
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CLI = os.path.join(ROOT, "tools", "m642mid_cli.exe")
RETRIES = 3


def valid_mid(path):
    """Structural check + track count. Returns (ok, tracks).

    MThd header plus well-formed MTrk chunks that end exactly at EOF.
    """
    try:
        with open(path, "rb") as f:
            data = f.read()
    except OSError:
        return False, 0
    if len(data) < 14 or data[:4] != b"MThd":
        return False, 0
    hlen = struct.unpack(">I", data[4:8])[0]
    if hlen < 6 or 8 + hlen > len(data):
        return False, 0
    pos = 8 + hlen
    tracks = 0
    while pos + 8 <= len(data):
        if data[pos:pos + 4] != b"MTrk":
            return False, tracks
        tlen = struct.unpack(">I", data[pos + 4:pos + 8])[0]
        pos += 8 + tlen
        tracks += 1
    return (pos == len(data) and tracks > 0), tracks


def fix_track_count(path, tracks):
    """Rewrite the MThd track count.

    m642mid writes `++TotalLayers` into the header, which is one short of the
    MTrk chunks it actually emitted (it trims empty layers afterwards). Most
    players ignore the field, but strict ones reject the file.
    """
    with open(path, "r+b") as f:
        f.seek(10)
        f.write(struct.pack(">H", tracks))


def convert_one(src, outdir):
    """Convert one .m64. Returns (relpath|None, error|None)."""
    if not os.path.exists(CLI):
        return None, ("missing %s - build it with: make tools/m642mid_cli.exe"
                      % os.path.relpath(CLI, ROOT).replace("\\", "/"))
    dst = os.path.join(outdir, os.path.basename(src)[:-4] + ".mid")
    err = None
    for _ in range(RETRIES):
        r = subprocess.run([CLI, "-o", outdir, src],
                           stdout=subprocess.DEVNULL,
                           stderr=subprocess.PIPE)
        ok, tracks = valid_mid(dst)
        if r.returncode == 0 and ok:
            fix_track_count(dst, tracks)
            return os.path.relpath(dst, ROOT).replace("\\", "/"), None
        err = (r.stderr or b"").decode(errors="replace").strip()
        if not err:
            err = "exit %s" % r.returncode
        if os.path.exists(dst):
            os.remove(dst)
    return None, err


def convert_all(seqdir, middir):
    """Convert every .m64 in seqdir. Returns (entries, okCount)."""
    os.makedirs(middir, exist_ok=True)
    entries, ok = [], 0
    for fn in sorted(os.listdir(seqdir)):
        if not fn.endswith(".m64"):
            continue
        rel, err = convert_one(os.path.join(seqdir, fn), middir)
        entry = {"file": fn}
        if rel:
            entry["midi"] = rel
            entry["bytes"] = os.path.getsize(os.path.join(middir,
                                                          fn[:-4] + ".mid"))
            ok += 1
        else:
            entry["error"] = err
        entries.append(entry)
    return entries, ok
