#!/bin/bash
# MP5 multiplayer design, determinism probe (read-only experiment, no game or port source changed).
# Runs the host build N times on the same pad script and compares the per-300-frame "[state]" lines (board, turn, coins, stars of all 4 players,
# runtime/state_probe.c). Same inputs + same clock must give identical lines; a run pair on the REAL clock shows what wall-clock seeding does
# (frand.c seeds from OSGetTime when its seed is 0; the C++ minigames seed CRandom from OSGetTick).
#
# usage: det_probe.sh <label> <runs> <frames> [extra env assignments...]
#   e.g. det_probe.sh virt 2 9000                (virtual clock, the host default)
#        det_probe.sh real 2 9000 MP5_CLOCK=real (OSGetTime/OSGetTick follow the wall clock, as on the Vita: vita_main.c sets MP5_CLOCK=real)
# Memory rule (PORT_PLAN.md): one host run uses ~2.6 GB; each run starts only when `free -m` shows >= 3300 MB available, one at a time, via heavy.sh.
set -u
LABEL=$1; RUNS=$2; FRAMES=$3; shift 3
ROOT=/build/mp5-port
EXE=$ROOT/build/host32/mp5_host32
PAD=$ROOT/port/tests/party_toydream.pad
OUT=${MP_PROBE_DIR:-/tmp/mp5_det_probe}/$LABEL
mkdir -p "$OUT"
for r in $(seq 1 "$RUNS"); do
  while :; do
    avail=$(free -m | awk '/^Mem:/{print $7}')
    [ "$avail" -ge 3300 ] && break
    echo "det_probe: only ${avail} MB available, waiting" >&2; sleep 20
  done
  rm -rf "$OUT/save.$r"; mkdir -p "$OUT/save.$r"
  env MP5_DISC=/build/mp5-disc MP5_TEST_TURNS=2 "$@" \
    /build/mptools/heavy.sh timeout 900 "$EXE" --frames "$FRAMES" --pad-script "$PAD" --save-dir "$OUT/save.$r" \
    > "$OUT/run.$r.out" 2> "$OUT/run.$r.err"
  echo "run $r rc=$?" >&2
  grep '^\[state\]' "$OUT/run.$r.err" > "$OUT/state.$r.txt"
  # the same states without frame numbers, consecutive repeats collapsed: shows WHAT happened (dice, coins) even when WHEN shifted
  sed -E 's/^\[state\] f[0-9]+ //' "$OUT/state.$r.txt" | uniq > "$OUT/seq.$r.txt"
done
for r in $(seq 2 "$RUNS"); do
  if cmp -s "$OUT/state.1.txt" "$OUT/state.$r.txt"; then
    echo "$LABEL: run 1 vs run $r: IDENTICAL per frame ($(wc -l < "$OUT/state.1.txt") state lines)"
  else
    echo "$LABEL: run 1 vs run $r: DIFFERENT per frame, first difference:"
    diff "$OUT/state.1.txt" "$OUT/state.$r.txt" | head -3
  fi
  if cmp -s "$OUT/seq.1.txt" "$OUT/seq.$r.txt"; then
    echo "$LABEL: run 1 vs run $r: same sequence of states ($(wc -l < "$OUT/seq.1.txt") distinct)"
  else
    echo "$LABEL: run 1 vs run $r: DIFFERENT sequence of states:"
    diff "$OUT/seq.1.txt" "$OUT/seq.$r.txt" | head -6
  fi
done
