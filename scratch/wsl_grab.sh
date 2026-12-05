#!/usr/bin/env bash
set -u
SRC="$HOME/sm64build/sm64"
OUT="/mnt/d/b3313_102_decomp/build/matching-us"
mkdir -p "$OUT"
B="$SRC/build/us"
ls -la "$B"/*.z64 "$B"/*.elf "$B"/*.map 2>/dev/null
cp -f "$B/sm64.us.z64" "$OUT/sm64.us.matching.z64"
[ -f "$B/sm64.us.elf" ] && cp -f "$B/sm64.us.elf" "$OUT/sm64.us.elf"
[ -f "$B/sm64.us.map" ] && cp -f "$B/sm64.us.map" "$OUT/sm64.us.map"
echo "--- sha1 ---"
sha1sum "$OUT/sm64.us.matching.z64" "$SRC/baserom.us.z64"
cmp "$OUT/sm64.us.matching.z64" "$SRC/baserom.us.z64" \
  && echo "RESULT: MATCHING (byte-identical to baserom.us.z64)" \
  || echo "RESULT: differs"
# also grab the linker script + symbol map for engine work
for f in sm64.us.ld; do [ -f "$B/$f" ] && cp -f "$B/$f" "$OUT/"; done
[ -f "$SRC/sm64.us.symbols64" ] && cp -f "$SRC/sm64.us.symbols64" "$OUT/"
ls -la "$OUT"
