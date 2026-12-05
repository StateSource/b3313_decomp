# ⚠ *important mentions below* ⚠



# B3313 v1.0.2 — fan-made decomp??

This is currently a working area for decompiling the 96 MB *Super Mario 64* hack ROM **B3313 v1.0.2**
(`b3313v1.0.2 6150ce351a4b5263dfebff62.z64`, 100,663,296 bytes). The goal is to
extract every asset, re-present the data in a stock
[n64decomp/sm64](https://github.com/n64decomp/sm64)-style source tree, and
rebuild a byte-identical playable `.z64`.

There is **no MIPS toolchain** on Windows, so this ROM is not rebuilt from C.
Instead it is a **byte-overlay rebuild**: the ROM is split into fixed-offset
chunks, the editable blobs (audio in particular) are re-serialised from the
exported data, and everything is stitched back with the N64 6102 checksums
recomputed. `make check` proves the rebuild is byte-for-byte identical to the
original.

The **engine** side is different, and better: B3313's code turns out to be the
stock US SM64 executable with in-place edits, so a real C-source build *is*
possible. The stock tree is vendored in-repo as `sm64/`, and `make wslbuild`
builds it in WSL (`scratch/wsl_build.sh`) to a ROM byte-identical to
`baserom.us.z64`; `make enginetest` proves that build plus `out/b3313_code.ips`
reproduces B3313's three code segments exactly. Phase-3 then ports B3313's
edits into that C source behind a `B3313=1` compile flag — `make wslbuild-b3313`
builds the hack target and `make b3313cmp` measures how close it got. See
[Engine](#engine-stock-us-code-in-place-patches).

## Quick start

```
make export     # out/  — levels, scripts, audio (sequences/banks/samples/midi)
make audio      # out/audio/  — sequences, banks, samples, midi
make midi       # out/audio/midi/*.mid  (via m642mid_cli.exe)
make banks      # rom/blobs/audio_*.bin  — audio blobs re-serialised
make split      # rom/  — editable chunk tree (header, blobs, gaps)
make tree       # sound/, levels/, actors/, include/seq_ids.h — source tree
make actors     # actors/<name>/{geo,model}.inc.c + textures/*.png — ROM asset export
make rom        # build/b3313.z64  — playable, CRC-fixed
make check      # rebuild + byte-compare against the original ROM
make verify     # checksum + exported-asset sanity report

make patch      # out/b3313_code.ips — stock-US -> B3313 code IPS (3 segments)
make patchtest  # baserom.us.z64 + IPS == B3313 code bytes (3x MATCH)
make patchmap   # tag every hunk with its stock C function / object file
make engine     # engine-identification report + top of the port worklist
make enginetest # WSL source-built ROM + IPS == B3313 code bytes

make wslbuild       # sm64/ -> WSL IDO build -> build/matching-us/ (MATCHING)
make wslbuild-b3313 # same, with -DB3313 -> build/b3313-us/ (hack target)
make b3313cmp       # 3-way diff: stock build vs B3313 build vs real B3313
make diff           # rank the stock functions that differ from B3313
make diffshow SYM=x # assembly diff of one function (stock vs B3313)
```

`make check` reports `differing bytes: 0` and `make verify` reports
`verify: OK` (CRC `FB1B6C1E 68BE7000`) when the pipeline is intact.

## Layout

| Path        | What it is |
|-------------|------------|
| `out/`      | Raw export: per-course `levels/` (including model loads and actor placements), `index.json`, `audio/` (sequences, banks, samples, midi), and `assets/` (textures, actor index, display-list symbols). |
| `sound/`    | Stock-shaped audio tree (38 banks, 125 sequences, 457 samples, 124 midi) from `tools/sound_tree.py`. |
| `levels/`   | Stock-shaped level tree from `tools/levels_tree.py` and `tools/model_tree.py`: `header.h`, `level.yaml`, `script.c`, `areas/N/{model,geo,collision}.inc.c` + `.bin`. |
| `actors/`   | Actor-oriented ROM extraction from `tools/actor_tree.py`: `actor.json`, `geo.inc.c`, `model.inc.c`, and decoded `textures/*.png` per behavior/model group. Segmented pointer words are preserved as extracted and are not yet relocated for a standalone source build. Unmatched placements are listed in `actors/actor_index.json`. |
| `include/`  | Vendored stock headers (`geo_commands.h`, `level_commands.h`, `surface_terrains.h`, `segments.h`, `make_const_nonconst.h`, `PR/gbi.h`) plus generated `seq_ids.h` and `b3313_levels.h`. |
| `rom/`      | Editable split tree: `manifest.json` + `blobs/`. |
| `build/`    | Rebuilt `b3313.z64`, `audio.stamp`, `dlmap.json`, `opcensus.json`; `build/matching-us/` holds the WSL source-built ROM, ELF and linker map; `build/b3313-us/` holds the same for the `-DB3313` build. |
| `sm64/`     | Vendored stock n64decomp checkout — the Phase-3 porting tree. B3313's edits land here as `#ifdef B3313` blocks. |
| `tools/`    | All Python/C# tooling. |
| `ref/`      | Reference material: vanilla `roms/`, `gbi.h`, symbol maps, `silved.config`. |
| `scratch/`  | Throwaway reverse-engineering probes. |

## How B3313 differs from stock sm64

The stock `disassemble_sound.py` / `assemble_sound.py` and the stock level
splitter cannot represent this hack. The key divergences, all documented in the
generated files:

* **Audio banks alias.** All 38 TBL entries point at ONE shared sample region,
  and 68 of 330 loop records carry an explicit `end`. A custom exporter
  (`tools/audio_export.py`) and re-assembler (`tools/bank_build.py`) reproduce
  all four audio blobs byte-exactly.
* **No macro objects.** Opcode `0x39` count is 0 across all 393 areas; every one
  of the 14,035 objects is an inline `0x24` record with a raw behavior ROM
  address and a model ID in byte 3. The exporter now preserves that model ID in
  level JSON, generated object tables, and behavior-indexed actor placements.
  Course-level `0x21`/`0x22` model-load commands are also exported, preserving
  their model IDs, area context, and raw geo/display-list pointers. These records
  link placements to model targets. `make actors` emits behavior/model-grouped
  directories under the vanilla `actors/<name>/` path, including reachable
  GeoLayout commands, display lists, vertices, lights, PNG textures, and placements.
  Raw segmented pointer words remain tied to the source segment table, so these
  extracted C arrays are not yet a relocated standalone build. Model pairs
  without a unique load target are listed in `actors/actor_index.json`.
  Texture dimensions inferred when the display lists omit tile-size commands
  are marked in each `actor.json`; the single CI16 image is a grayscale index
  preview because its palette is not captured. Level geometry stays under
  `levels/<course>/areas/`. No `macro.inc.c` is emitted because opcode `0x39`
  is absent.
* **Segment-encoded script pointers.** Level scripts encode jump/area/terrain
  targets as a segment byte + 24-bit offset instead of a 32-bit `CMD_PTR`; the
  generated `script.c` uses `SEGMENTED_ADDRESS()` from `include/b3313_levels.h`.
* **Collision format replaced.** B3313 does **not** use the stock
  `TERRAIN_LOAD_*` word stream. A faithful stock parser finds 839 valid streams
  in a genuine vanilla baserom but **zero** of B3313's 384 collision streams.
  B3313 uses a stream of 16-byte records
  (`s16 f0 f1 f2 f3(==0) f4 f5; s8 n0 n1 n2; u8 0xFF`, normal quantised to
  |n|≈127); 93 streams are exactly that, 52 begin with such a run, and the rest
  use unresolved encodings. Collision is emitted as documented raw byte arrays
  (see the note in every `collision.inc.c`).
* **CoopDX `.lvl` conversion is unresolved.** A one-course `sm64ltlvl` test
  for `36_C12` (TTM) reached compilation but failed on the generated raw
  collision declarations (`u32`, `sizeof`, and unresolved collision symbols);
  the converter rolled back staging and emitted no `.lvl`. See
  `sm64ltlvl/last_compile.log`. The installed `b3313-coop` mod has 31
  prebuilt `DYNOSBIN` `.lvl` files, including TTM, but these are reference
  outputs and have not been regenerated from this workspace. Faithful source
  conversion still requires understanding and translating B3313's collision
  data format.

## Engine: stock US code + in-place patches

Phase-2 identification, now proven rather than inferred. B3313's executable is
the **stock US SM64 engine carrying in-place edits** — not a HackerSM64/SM64Ex
base, not a recompiled fork. The evidence, reproducible with `make patchtest`
and `make enginetest`:

* A stock [n64decomp/sm64](https://github.com/n64decomp/sm64) checkout builds
  in WSL with the IDO toolchain to a ROM **byte-identical** to
  `baserom.us.z64` (SHA1 `9bef1128…`) — a *matching* build.
* That compiled ROM plus `out/b3313_code.ips` reproduces all three of B3313's
  code segments byte-for-byte.

The segments come from the matching build's linker map, each with its own
vaddr↔ROM offset (a single bias only works for `.main`):

| Segment    | ROM range            | vaddr       | stock-identical | patched |
|------------|----------------------|-------------|-----------------|---------|
| `.main`    | `0x1000–0xF5580`     | `0x80246000`| 93.90 %         | 70,629 B |
| `.engine`  | `0xF5580–0x108A10`   | `0x80378800`| 86.42 %         | 12,475 B |
| `.goddard` | `0x21F4C0–0x269EA0`  | `0x8016F000`| 99.96 %         | 125 B |

Total: **795 merged runs, 83,229 of 1,385,456 bytes (6.01 %)**. Everything after
the patch is B3313's asset data, already exported separately.

`make patchmap` resolves every hunk against the map's symbol table, giving the
Phase-3 port worklist: **795/795 hunks mapped, 488 functions across 56 object
files** (code 81,997 B, data 1,232 B). The heaviest edits land in
`behavior_actions.c` (13.6 KB), `obj_behaviors_2.c` (10.1 KB), `camera.c`
(7.3 KB), `surface_collision.c` (5.8 KB) and `obj_behaviors.c` (4.6 KB); the
largest single functions are `bhv_eyerok_boss_loop` (4.7 KB),
`audio_reset_session` (1.7 KB) and `camera_course_processing` (1.5 KB).
`.goddard` is barely touched — 125 bytes, all in the menu objects
(`file_select.c`, `intro_geo.c`, `title_screen.c`, `star_select.c`).

WSL build recipe (about 10 minutes, run from Windows):

```
make wslbuild                          # sm64/ + IDO in WSL -> build/matching-us/
make enginetest                        # source-built ROM + IPS == B3313 code
```

### Phase-3: porting the edits into C source

The goal is to replace the IPS overlay with real source. B3313's edits are
applied inside `sm64/src` guarded by `#ifdef B3313`, so one tree builds both the
stock (matching) ROM and the B3313 target:

```
make wslbuild-b3313    # -DB3313 build -> build/b3313-us/sm64.us.b3313.z64
make b3313cmp          # per-segment summary of how far the port has come
make b3313cmp V=1      # + every changed byte run, tagged OK/MISMATCH
```

`tools/b3313_cmp.py` reports three numbers per segment: `stock-r` (baseline
distance from the stock build to real B3313), `mine-r` (distance from the
B3313-target build to real B3313 — this should fall toward zero) and `stock-m`
(how many bytes the ported edits changed). A run tagged `OK` means the compiled
byte matches B3313 exactly; `MISMATCH` means the edit is wrong or misplaced.

The hack build uses a **separate object tree** (`b3313/us`, not `us`): the `.d`
dependency files do not record the `-DB3313` command-line define, so sharing a
tree would silently reuse stock objects.

Baseline before any porting: **71,875** differing code bytes
(`.main` 61,031 / `.engine` 10,731 / `.goddard` 113). Use `make diff` to rank
the functions still to port and `make diffshow SYM=<name>` to read the assembly
diff of one of them.

## Notes

* The ROM filename contains a space, which GNU make cannot use as a
  prerequisite. `tools/rom.py` holds the real path and every script fails loudly
  if it is missing, so the ROM is not tracked as a make dependency.
* `m642mid.exe` is a GUI-only .NET app ("M64 to MIDI" by Skelux).
  `tools/m642mid_cli.cs` wraps its converter methods headlessly; `make midi`
  builds that wrapper with `csc.exe`.

## Credits
ChrisRLilo and fans
decomp... by TheDoge64!  

## ⚠ Very important ⚠

Shocking thing is this decomp was made 25% using AI, that doesn't mean its vibecoded 🥀
Anyways, still enjoy using actors, textures and stuff