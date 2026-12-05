#!/usr/bin/env bash
# Incremental WSL build of the in-repo stock decomp tree (sm64/).
#
# The tree lives on /mnt/d, which is slow for the many-small-files build, so it
# is rsynced to $HOME and built there; the ROM/ELF/map come back to
# build/matching-us/.  rsync (not a fresh extract) keeps object files, so after
# the first full build only edited .c files are recompiled.
#
#   wsl bash scratch/wsl_build.sh            # build us (ido, matching)
#   wsl bash scratch/wsl_build.sh --clean    # force a full rebuild
#   B3313=1 wsl bash scratch/wsl_build.sh    # build the B3313 hack target
#                                          # (the #ifdef B3313 edits) into
#                                          # build/b3313-us/ instead
set -u
REPO_WIN='D:\b3313_102_decomp'
REPO="/mnt/d/b3313_102_decomp"
SRC="$HOME/sm64build/sm64"
VERSION="${VERSION:-us}"
COMPILER="${COMPILER:-ido}"
B3313="${B3313:-0}"
if [ "$B3313" = 1 ]; then
  # separate object tree: the -DB3313 flag is not tracked by the .d files, so
  # the stock and hack builds must never share build/us
  BUILD_DIR="b3313/$VERSION"
  MAKE_ARGS="B3313=1 COMPARE=0 BUILD_DIR_BASE=b3313"
  OUT="$REPO/build/b3313-$VERSION"
else
  BUILD_DIR="$VERSION"
  MAKE_ARGS=""
  OUT="$REPO/build/matching-$VERSION"
fi
CLEAN=0
for a in "$@"; do [ "$a" = "--clean" ] && CLEAN=1; done

command -v rsync >/dev/null || { echo "rsync missing: sudo apt-get install -y rsync"; exit 1; }

echo "=== [1/4] sync sm64/ -> $SRC ==="
mkdir -p "$SRC" "$OUT"
# build/ and the ROM are regenerated or already present; exclude them from the
# sync so incremental object files survive.
rsync -a --delete \
  --exclude 'build/' --exclude 'b3313/' --exclude '*.z64' --exclude '.git/' \
  "$REPO/sm64/" "$SRC/"
# the prebuilt IDO static-recomp binaries live under sm64/tools/.../build, which
# the exclude above drops, so put them back explicitly
if [ ! -x "$SRC/tools/ido-static-recomp/build/out/cc" ]; then
  echo "restoring prebuilt IDO static-recomp"
  rsync -a "$REPO/sm64/tools/ido-static-recomp/build/" \
          "$SRC/tools/ido-static-recomp/build/"
fi
chmod +x "$SRC"/tools/ido-static-recomp/build/out/* 2>/dev/null || true
[ -f "$SRC/baserom.us.z64" ] || cp -f "$REPO/baserom.us.z64" "$SRC/baserom.us.z64"
[ "$CLEAN" = 1 ] && rm -rf "$SRC/build" "$SRC/b3313"

echo "=== [2/4] host tools ==="
cd "$SRC" || exit 1
make -C tools -j"$(nproc)" >/tmp/tools.log 2>&1; rc=$?
echo "tools exit=$rc"; [ $rc -ne 0 ] && tail -20 /tmp/tools.log

echo "=== [3/4] make COMPILER=$COMPILER VERSION=$VERSION $MAKE_ARGS ==="
make COMPILER=$COMPILER VERSION=$VERSION $MAKE_ARGS -j"$(nproc)" >/tmp/build.log 2>&1; rc=$?
echo "build exit=$rc"
grep -Ei '^(sm64|Error|make).*' /tmp/build.log | tail -20

echo "=== [4/4] result ==="
ROM="$SRC/$BUILD_DIR/sm64.$VERSION.z64"
if [ -f "$ROM" ]; then
  if [ "$B3313" = 1 ]; then
    cp -f "$ROM" "$OUT/sm64.$VERSION.b3313.z64"
    for x in elf map; do
      f="$SRC/$BUILD_DIR/sm64.$VERSION.$x"
      [ -f "$f" ] && cp -f "$f" "$OUT/sm64.$VERSION.$x"
    done
  else
    cp -f "$ROM" "$OUT/sm64.us.matching.z64"
    for x in elf map; do
      f="$SRC/$BUILD_DIR/sm64.$VERSION.$x"
      [ -f "$f" ] && cp -f "$f" "$OUT/sm64.us.$x"
    done
  fi
  echo "built   sha1: $(sha1sum "$ROM" | cut -d' ' -f1)"
  echo "baserom sha1: $(sha1sum "$SRC/baserom.us.z64" | cut -d' ' -f1)"
  cmp -s "$ROM" "$SRC/baserom.us.z64" \
    && echo "RESULT: MATCHING (byte-identical to baserom)" \
    || echo "RESULT: non-matching (expected once B3313 edits land)"
  ls -l "$OUT"
else
  echo "NO ROM PRODUCED"; ls "$SRC/build" 2>/dev/null | head
  tail -40 /tmp/build.log
  exit 1
fi
