#!/bin/bash
# Undrawn steps (port/runtime/skip_draw.c) must not change the game: the same scripted run with every step drawn, every 2nd
# step undrawn and 2 of 3 undrawn gives the same per-frame state digest (port/net/mp5net_digest.h) and the same hash of the
# animation state the draw path advances.  Every drawn picture must also hand the back end the same draws as in the full run
# (skipdraw_draws.py; fails if the front end stays in skip mode).  Host null-GX exe.
# usage: port/tests/skipdraw_test.sh [case ...]     case = board | <mgDataTbl index>
#   env: MP5_DISC (needed), EXE, OUT (/tmp/skipdraw), BOARD_FRAMES (16000), MG_FRAMES (12000), MODES ("1 2 3")
root=$(cd "$(dirname "$0")/.." && pwd)
exe=${EXE:-$root/../build/host32/mp5_host32}; out=${OUT:-/tmp/skipdraw}
cases=("$@"); [ $# -eq 0 ] && cases=(board 1 19 26 36 39 48 61)
fails=0
for c in "${cases[@]}"; do
  for m in ${MODES:-1 2 3}; do
    d=$out/$c-$m; rm -rf "$d"; mkdir -p "$d/save"
    if [ "$c" = board ]; then pad=$root/tests/party_toydream.pad; frames=${BOARD_FRAMES:-16000}; extra=MP5_TEST_TURNS=2
    else pad=$root/tests/ws2_mg.pad; frames=${MG_FRAMES:-12000}; extra=MP5_TEST_MG_DIRECT=$c; fi
    skip="MP5_SKIP_DRAW=0"; [ "$m" -gt 1 ] && skip="MP5_SKIP_FORCE=$m"
    env "$extra" "$skip" MP5_PAD_QUIT_AT_END=1 MP5_NET_DIGEST_LOG="$d/digest.log" MP5_SKIP_STATE_LOG="$d/anim.log" MP5_SKIP_STATS=1 \
      MP5_DRAWDIGEST="$d/draws.log" MP5_DRAWDIGEST_CONTENT=1 MP5_SKIP_STEP_LOG="$d/steps.log" \
      timeout 2400 setarch "$(uname -m)" -R "$exe" --frames "$frames" --pad-script "$pad" --save-dir "$d/save" > "$d/run.log" 2>&1
    echo "$c mode $m: rc=$? frames=$(wc -l < "$d/anim.log") $(grep '^\[skip\]' "$d/run.log" | tail -1) $(grep -o 'ovl=m[0-9]*[dD]ll' "$d/run.log" | sort -u | tr '\n' ' ')"
  done
  for m in ${MODES:-1 2 3}; do
    [ "$m" = 1 ] && continue
    if r=$(python3 -I "$root/tests/skipdraw_draws.py" "$out/$c-1/draws.log" "$out/$c-1/steps.log" "$out/$c-$m/draws.log" "$out/$c-$m/steps.log" 2>&1); then echo "$c mode $m: $r"
    else echo "FAIL $c draws mode $m: $r"; fails=$((fails+1)); fi
    if grep -q '^\[skip\] ERROR' "$out/$c-$m/run.log"; then echo "FAIL $c mode $m: a step was not ended"; fails=$((fails+1)); fi
    for f in digest.log anim.log; do
      # "C"/"#" lines carry costs, not state
      if cmp -s <(grep -v '^#' "$out/$c-1/$f") <(grep -v '^#' "$out/$c-$m/$f"); then echo "PASS $c $f: 1 = $m"
      else echo "FAIL $c $f: mode $m differs, first: $(diff <(grep -v '^#' "$out/$c-1/$f") <(grep -v '^#' "$out/$c-$m/$f") | sed -n 2p | head -c 200)"; fails=$((fails+1)); fi
    done
  done
done
echo "failures: $fails"; [ $fails -eq 0 ]
