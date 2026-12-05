"""Sanity report for the exported assets and the rebuilt ROM.

Checks, without needing an emulator or a player:
  * build/b3313.z64 header CRCs match the N64 6102 checksum
  * every out/audio/midi/*.mid has a self-consistent MThd/MTrk layout
  * every out/audio/samples/**/*.aiff is a FORM AIFF/AIFC with a sound chunk
Exit code is non-zero if anything is wrong.
"""
import glob
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import midi_convert  # noqa: E402
from n64cksum import n64cksum_calc_6102  # noqa: E402

ROOT = midi_convert.ROOT
BUILT = os.path.join(ROOT, "build", "b3313.z64")
AUDIO = os.path.join(ROOT, "out", "audio")


def check_rom():
    if not os.path.exists(BUILT):
        print("rom   : MISSING (run: make rom)")
        return False
    with open(BUILT, "rb") as f:
        data = f.read()
    if len(data) < 0x101000:
        print("rom   : too short (%d bytes)" % len(data))
        return False
    stored = struct.unpack_from(">II", data, 0x10)
    calc = n64cksum_calc_6102(data)
    ok = stored == calc
    print("rom   : %d bytes, CRC %08X %08X %s"
          % (len(data), stored[0], stored[1],
             "OK" if ok else "!= computed %08X %08X" % calc))
    return ok


def check_midi():
    files = sorted(glob.glob(os.path.join(AUDIO, "midi", "*.mid")))
    if not files:
        print("midi  : none exported (run: make midi)")
        return False
    bad = []
    tracks = 0
    for p in files:
        ok, n = midi_convert.valid_mid(p)
        if not ok:
            bad.append(os.path.basename(p))
        else:
            tracks += n
            with open(p, "rb") as f:
                f.seek(10)
                ntr = struct.unpack(">H", f.read(2))[0]
            if ntr != n:
                bad.append(os.path.basename(p) + " (header %d != %d tracks)"
                           % (ntr, n))
    print("midi  : %d files, %d tracks, %d bad" % (len(files), tracks,
                                                   len(bad)))
    for b in bad[:10]:
        print("        ", b)
    return not bad


def check_aiff():
    files = sorted(glob.glob(os.path.join(AUDIO, "samples", "*", "*.aiff")))
    if not files:
        print("aiff  : none exported (run: make audio)")
        return False
    bad = []
    total_frames = 0
    for p in files:
        with open(p, "rb") as f:
            data = f.read()
        reason = None
        frames = 0
        if len(data) < 12 or data[:4] != b"FORM" or data[8:12] != b"AIFF":
            reason = "not a FORM AIFF"
        elif 8 + struct.unpack(">I", data[4:8])[0] > len(data):
            reason = "FORM size past EOF"
        else:
            pos = 12
            comm = ssnd = mark = None
            while pos + 8 <= len(data):
                cid = data[pos:pos + 4]
                clen = struct.unpack(">I", data[pos + 4:pos + 8])[0]
                body = data[pos + 8:pos + 8 + clen]
                if cid == b"COMM":
                    comm = body
                elif cid == b"SSND":
                    ssnd = body
                elif cid == b"MARK":
                    mark = body
                pos += 8 + clen + (clen & 1)
            if comm is None or len(comm) < 18:
                reason = "COMM missing/short"
            elif ssnd is None or len(ssnd) < 8:
                reason = "SSND missing/short"
            else:
                channels, frames, bits = struct.unpack_from(">hIh", comm, 0)
                nbytes = len(ssnd) - 8
                if bits != 16 or channels != 1:
                    reason = "COMM says %d ch / %d bits" % (channels, bits)
                elif nbytes < frames * 2 or nbytes - frames * 2 > 1:
                    reason = "SSND %d bytes for %d frames" % (nbytes, frames)
                elif mark is not None:
                    nmark = struct.unpack_from(">H", mark, 0)[0]
                    q, worst = 2, 0
                    for _ in range(nmark):
                        if q + 8 > len(mark):
                            break
                        _, mpos = struct.unpack_from(">II", mark, q)
                        worst = max(worst, mpos)
                        q += 8
                        if q >= len(mark):
                            break
                        plen = 1 + mark[q]
                        q += plen + (plen & 1)
                    if worst > frames:
                        reason = "MARK past end of sound (%d > %d)" % (worst,
                                                                       frames)
            if reason is None and frames <= 0:
                reason = "no frames"
        if reason:
            bad.append("%s: %s" % (os.path.basename(p), reason))
        else:
            total_frames += frames
    print("aiff  : %d files, %d samples, %d bad" % (len(files), total_frames,
                                                    len(bad)))
    for b in bad[:10]:
        print("        ", b)
    return not bad


def check_manifests():
    p = os.path.join(AUDIO, "audio.json")
    if not os.path.exists(p):
        print("audio : no manifest (run: make audio)")
        return False
    a = json.load(open(p, encoding="utf-8"))
    seq = a.get("sequences", [])
    print("audio : %d sequences, %d banks, %d samples, %d midi"
          % (len(seq), len(a.get("banks", [])), a.get("aiffWritten", -1),
             a.get("midiWritten", -1)))
    missing = [s["name"] for s in seq if "midi" not in s]
    if missing:
        print("        no midi:", ", ".join(missing))
    return True


def main():
    if not os.path.isdir(AUDIO):
        sys.exit("no out/audio (run: make export)")
    results = [check_manifests(), check_midi(), check_aiff(), check_rom()]
    print("verify:", "OK" if all(results) else "PROBLEMS")
    return 0 if all(results) else 1


if __name__ == "__main__":
    sys.exit(main())
