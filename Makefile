# B3313 v1.0.2 ROM decompilation workspace
#
#   make export    -> out/  (levels, scripts, audio: sequences/banks/samples/midi)
#   make midi      -> out/audio/midi/*.mid only (needs out/audio/sequences)
#   make banks     -> rom/blobs/audio_*.bin  (audio blobs re-serialised from out/)
#   make split     -> rom/  (editable chunk tree: header, blobs, gaps)
#   make rom       -> build/b3313.z64  (playable, CRC-fixed)
#   make check     -> rebuild + byte-compare against the original ROM
#   make verify    -> checksum + exported-asset sanity report
#   make patch     -> out/b3313_code.ips (stock-US -> B3313 code IPS, 3 segs)
#   make patchtest -> prove baserom.us.z64 + that IPS == B3313 code bytes
#   make patchmap  -> tag every hunk with its stock C function/object
#   make engine    -> engine-identification summary + top-of-worklist report
#   make enginetest-> prove the WSL source-built ROM + IPS == B3313 code
#
# There is no MIPS toolchain here, so `rom` is a byte-overlay rebuild: the ROM
# is split into fixed-offset chunks, you edit the blobs, and they are stitched
# back with the N64 6102 checksums recomputed.  The engine side is different:
# B3313's code is stock US SM64 with in-place edits, so a real C-source build
# is possible -- it happens in WSL (scratch/wsl_build.sh, driven by
# `make wslbuild`) and its output is byte-identical to baserom.us.z64.
# `make enginetest` shows that build plus out/b3313_code.ips reproduces
# B3313's three code segments exactly; `make wslbuild-b3313` followed by
# `make b3313cmp` is the Phase-3 loop that ports the edits into the C source.
#
# The ROM file name contains a space, which GNU make cannot use as a
# prerequisite (it word-splits unconditionally). tools/rom.py holds the real
# path and every script fails loudly if it is missing, so the ROM itself is
# not tracked as a dependency here.

PYTHON      ?= python
CSC         := C:/Windows/Microsoft.NET/Framework64/v4.0.30319/csc.exe
M642MID     := m642mid.exe
M642MID_CLI := tools/m642mid_cli.exe

.PHONY: all export audio midi banks split rom check verify patch patchtest patchmap engine enginetest diff diffshow wslbuild wslbuild-b3313 b3313cmp tree models actors clean help

all: rom

# ---------------------------------------------------------------- export ---

export: audio index

audio: out/audio/audio.json

# Order-only: out/index.json must exist first so audio_export.py can merge its
# summary into it instead of writing a standalone file.
out/audio/audio.json: tools/audio_export.py tools/vadpcm.py tools/midi_convert.py | out/index.json
	$(PYTHON) tools/audio_export.py

index: out/index.json

out/index.json: tools/export.py tools/rom.py
	$(PYTHON) tools/export.py

midi: $(M642MID_CLI) | out/audio/audio.json
	$(PYTHON) tools/midi_export.py

# ------------------------------------------------------------- converter ---
# m642mid.exe is a GUI-only .NET app ("M64 to MIDI" by Skelux); the wrapper
# in tools/m642mid_cli.cs drives its converter methods headlessly.

$(M642MID_CLI): tools/m642mid_cli.cs $(M642MID)
	$(CSC) /nologo /platform:x86 /out:$(M642MID_CLI) /r:$(M642MID) \
	    /r:System.Windows.Forms.dll /r:System.Drawing.dll tools/m642mid_cli.cs

# ---------------------------------------------------------------- split ----

rom/manifest.json: tools/rom_split.py tools/audio_export.py
	$(PYTHON) tools/rom_split.py

split: rom/manifest.json

# ---------------------------------------------------------------- tree -----
# Re-present the exported out/ data as a stock n64decomp-style source tree:
#   sound/                 (tools/sound_tree.py)  stock-shaped audio tree
#   levels/<NN_CODE>/...   (tools/levels_tree.py) header.h, level.yaml,
#                          script.c, areas/N/{model,geo,collision}.inc.c + .bin
#   actors/<name>/         (tools/actor_tree.py) geo.inc.c, model.inc.c,
#                          textures and actor placement metadata
#   out/assets/actors.json behavior-indexed placements; `make models` verifies
#                          emitted display lists and writes course texture tables
#   include/seq_ids.h, b3313_levels.h (tools/include_gen.py)
# These are a readable re-presentation of out/; the byte-exact ROM rebuild still
# goes through the blob tree (split/rom/check), not this source tree.

tree: sound/sequences.json levels/04_C5/script.c include/seq_ids.h models actors

sound/sequences.json: tools/sound_tree.py | out/audio/audio.json
	$(PYTHON) tools/sound_tree.py

levels/04_C5/script.c: tools/levels_tree.py | out/index.json out/audio/audio.json
	$(PYTHON) tools/levels_tree.py

build/dlmap.json: tools/dlmap.py tools/rom.py tools/f3d.py | out/index.json
	$(PYTHON) tools/dlmap.py

out/assets/dlists.json: tools/dlexport.py tools/rom.py tools/f3d.py build/dlmap.json
	$(PYTHON) tools/dlexport.py

out/assets/inventory.json: tools/texexport.py tools/rom.py tools/f3d.py build/dlmap.json
	$(PYTHON) tools/texexport.py

models: levels/04_C5/script.c out/assets/dlists.json out/assets/inventory.json tools/model_tree.py tools/levels_tree.py
	$(PYTHON) tools/model_tree.py --verify
	$(PYTHON) tools/levels_tree.py

actors: out/index.json tools/actor_tree.py tools/f3d.py tools/rom.py tools/texexport.py
	$(PYTHON) tools/actor_tree.py

include/seq_ids.h: tools/include_gen.py | out/audio/audio.json
	$(PYTHON) tools/include_gen.py

# -------------------------------------------------------------- audio ------
# tools/bank_build.py re-serialises the four audio blobs from the exported
# JSON/AIFF data (the stock sm64 assembler cannot represent B3313's aliased
# sample banks). --capture records the handful of pad bytes that carry no
# derivable pattern; it reads them straight from the ROM, so it must run
# before the rebuild.

AUDIO_BLOBS := rom/blobs/audio_ctl.bin rom/blobs/audio_tbl.bin \
               rom/blobs/audio_sequences.bin rom/blobs/audio_banksets.bin

out/audio/audio_meta.json: tools/bank_build.py | out/audio/audio.json
	$(PYTHON) tools/bank_build.py --capture

# One stamp for all four blobs: bank_build.py always regenerates the whole set,
# so giving each .bin its own recipe would run the builder four times.
build/audio.stamp: tools/bank_build.py out/audio/audio_meta.json | rom/manifest.json
	$(PYTHON) tools/bank_build.py
	@$(PYTHON) -c "import pathlib; pathlib.Path('build').mkdir(exist_ok=True); pathlib.Path('build/audio.stamp').write_text('audio blobs re-serialised\n')"

banks: $(AUDIO_BLOBS) build/audio.stamp

# ----------------------------------------------------------------- rom -----

build/b3313.z64: rom/manifest.json build/audio.stamp tools/rom_build.py tools/n64cksum.py
	$(PYTHON) tools/rom_build.py

rom: build/b3313.z64

check: build/b3313.z64
	$(PYTHON) tools/rom_check.py

verify:
	$(PYTHON) tools/verify.py

# ---------------------------------------------------- engine / code patch ---
# Phase-2 finding: B3313's engine is the *stock US* SM64 code carrying in-place
# edits.  The three executable segments of the byte-exact matching build's
# linker map (.main, .engine, .goddard) are 93.9%, 86.4% and 99.96% identical
# to stock US, so the whole engine delta travels as one IPS patch over the
# stock baserom -- which is what lets a stock n64decomp build be re-patched
# into B3313's engine.
#
#   baserom.us.z64       stock US ROM (sha1 9bef1128...), the patch base
#   out/b3313_code.ips   the engine delta (795 runs, 83 KB / 6.0% of the 3 segs)
#   out/b3313_code_funcs.json  every hunk tagged with its stock C function

BASEROM_US  := baserom.us.z64
CODE_IPS    := out/b3313_code.ips
CODE_MAN    := out/b3313_code_manifest.json
CODE_FUNCS  := out/b3313_code_funcs.json
MATCH_MAP   := build/matching-us/sm64.us.map
MATCH_ROM   := build/matching-us/sm64.us.matching.z64

$(CODE_IPS): tools/code_patch.py $(BASEROM_US)
	$(PYTHON) tools/code_patch.py extract $(BASEROM_US) b3313 $(CODE_IPS) --manifest $(CODE_MAN)

patch: $(CODE_IPS)

patchtest: $(CODE_IPS)
	$(PYTHON) tools/code_patch.py verify $(BASEROM_US) $(CODE_IPS) b3313

# Annotate every patch hunk with the stock C function / object it lands in.
# Needs the linker map from the byte-exact matching build (see `make wslbuild').
$(CODE_FUNCS): tools/patch_map.py $(CODE_MAN) $(MATCH_MAP)
	$(PYTHON) tools/patch_map.py $(MATCH_MAP) $(CODE_MAN) $(CODE_FUNCS)

patchmap: $(CODE_MAN) $(MATCH_MAP)
	@$(PYTHON) tools/patch_map.py $(MATCH_MAP) $(CODE_MAN) $(CODE_FUNCS)

engine: $(CODE_MAN)
	@$(PYTHON) tools/engine_report.py $(CODE_MAN) $(CODE_FUNCS)

# The real pipeline test: the ROM compiled from stock n64decomp sources in WSL
# (byte-identical to baserom.us.z64) + the IPS must reproduce B3313's code.
# Build it with `make wslbuild', then run this.
enginetest: $(CODE_IPS) $(MATCH_ROM)
	@$(PYTHON) tools/engine_proof.py $(MATCH_ROM) $(CODE_IPS)

# No MIPS toolchain on Windows: the matching ROM comes from the WSL build of
# the in-repo stock tree (sm64/).  rsync + IDO + make all happen in WSL.
wslbuild:
	wsl bash -c "tr -d '\\r' < /mnt/d/b3313_102_decomp/scratch/wsl_build.sh > /tmp/wsl_build.sh && bash /tmp/wsl_build.sh"

# Build the B3313 target (the #ifdef B3313 edits) in WSL into a separate object
# tree (b3313/us) so it never shares objects with the stock build.  Output:
# build/b3313-us/sm64.us.b3313.z64.  This is the Phase-3 iteration target: edit
# guarded C in sm64/src, rebuild, then `make b3313cmp' to watch the delta fall.
wslbuild-b3313:
	wsl bash -c "tr -d '\\r' < /mnt/d/b3313_102_decomp/scratch/wsl_build.sh > /tmp/wsl_build.sh && B3313=1 bash /tmp/wsl_build.sh"

# Three-way code diff: stock build vs B3313 build vs the real B3313 ROM.
# Shows how far the guarded-source port has moved the build toward B3313.
#   make b3313cmp        per-segment summary
#   make b3313cmp V=1    + every changed byte run, tagged OK/MISMATCH
B3313_ROM := build/b3313-us/sm64.us.b3313.z64
b3313cmp: $(MATCH_ROM) $(MATCH_MAP)
	@test -f "$(B3313_ROM)" || { echo "missing $(B3313_ROM) -- build it: make wslbuild-b3313"; exit 1; }
	@$(PYTHON) tools/b3313_cmp.py $(if $(V),-v)

# No MIPS toolchain on Windows: the matching ROM comes from the WSL build.
$(MATCH_ROM):
	@$(PYTHON) -c "import sys;print('missing $(MATCH_ROM)');print('build it in WSL first:  make wslbuild');sys.exit(1)"

# Phase-3 workbench: compare stock compiled code with B3313's code, function by
# function.  Both ROMs share segment layout, so each function is read at the
# same ROM offset from the matching build and from B3313 and disassembled.
#   make diff                       rank the functions that differ
#   make diff LIMIT=5 OBJECT=...    narrow the ranking
#   make diffshow SYM=find_wall_collisions   assembly diff of one function
DIFF_LIMIT ?= 25
diff: $(MATCH_ROM) $(MATCH_MAP)
	@$(PYTHON) tools/b3313_diff.py rank --limit $(DIFF_LIMIT) $(if $(DIFF_OBJECT),--object $(DIFF_OBJECT))

diffshow: $(MATCH_ROM) $(MATCH_MAP)
	@test -n "$(SYM)" || { echo "usage: make diffshow SYM=<function>"; exit 2; }
	@$(PYTHON) tools/b3313_diff.py show $(SYM)

# ---------------------------------------------------------------- misc -----

clean:
	-$(PYTHON) -c "import shutil,os; shutil.rmtree('rom',ignore_errors=True); [os.remove(f) for f in ('build/b3313.z64','build/audio.stamp') if os.path.exists(f)]; print('cleaned rom/, build/b3313.z64, build/audio.stamp (build/matching-us kept)')"

help:
	@$(PYTHON) -c "print('targets: export audio midi banks split tree models rom check verify patch patchtest patchmap engine enginetest wslbuild wslbuild-b3313 b3313cmp diff diffshow clean')"
