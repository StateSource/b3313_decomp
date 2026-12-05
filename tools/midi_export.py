"""Convert the exported .m64 sequences to .mid using m642mid_cli.exe.

Standalone so `make midi` can re-run just this step after editing a sequence.
Writes out/audio/midi/NNN_name.mid and records results in
out/audio/midi.json (index -> file / error).
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import midi_convert  # noqa: E402

ROOT = midi_convert.ROOT
SEQDIR = os.path.join(ROOT, "out", "audio", "sequences")
MIDDIR = os.path.join(ROOT, "out", "audio", "midi")


def main():
    if not os.path.exists(midi_convert.CLI):
        sys.exit("missing %s (build it with: make midi)" % midi_convert.CLI)
    if not os.path.isdir(SEQDIR):
        sys.exit("no sequences exported yet (run: make audio)")

    entries, ok = midi_convert.convert_all(SEQDIR, MIDDIR)

    with open(os.path.join(ROOT, "out", "audio", "midi.json"), "w",
              encoding="utf-8") as f:
        json.dump({"converter": "m642mid.exe (Skelux, M64 to MIDI)",
                   "written": ok, "entries": entries}, f, indent=1)
    print("midi:", ok, "/", len(entries))
    for e in entries:
        if "error" in e:
            print("  fail:", e["file"], "-", e["error"])


if __name__ == "__main__":
    main()
