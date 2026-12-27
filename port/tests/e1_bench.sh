#!/bin/bash
# E1 front-end benchmark. usage: e1_bench.sh EXE TAG [VAR=value ...]
#   Runs the host build twice (board scene = e1_board.pad, minigame = e1_minigame.pad) under the heavy lock with GXV_FEPROF=3 (exact profile of the
#   vgx front end, ProcessStream ms/frame) and prints the front-end ms per frame for the board (overlay w01dll) and the minigame (m5xx).
#   Extra VAR=value arguments go to the game (kill switches: GXV_DLCACHE, MP5_GX_HASH_ALWAYS, MP5_E1_*=0 ...). Output: $OUT/<tag>_{board,minigame}.log
#   env: DISC (default /build/mp5-disc), OUT (default /tmp/e1b), FRAMES (default 20000), SCENES (default "board minigame").
set -e
exe=$1; tag=$2; shift 2
here=$(cd "$(dirname "$0")" && pwd)
OUT=${OUT:-/tmp/e1b}; DISC=${DISC:-/build/mp5-disc}; FRAMES=${FRAMES:-20000}; SCENES=${SCENES:-"board minigame"}
mkdir -p "$OUT"
for sc in $SCENES; do
  save=$OUT/save_${tag}_$sc; rm -rf "$save"; mkdir -p "$save"
  /build/mptools/heavy.sh env MP5_DISC=$DISC GXV_FEPROF=3 GXV_FEPROF_SEC=1 GXV_FRAMESTATS=$OUT/${tag}_$sc.csv "$@" \
      "$exe" --frames $FRAMES --pad-script "$here/e1_$sc.pad" --save-dir "$save" > "$OUT/${tag}_$sc.log" 2>&1 || true
  python3 -I "$here/e1_bench_report.py" "$OUT/${tag}_$sc.log" "$sc" "$tag"
done
