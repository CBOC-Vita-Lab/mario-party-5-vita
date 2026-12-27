#!/bin/bash
# MP5 multiplayer design, seed sensitivity probe (read-only: no source changed).
# Runs the host build once under gdb on the virtual clock, sets frand's static seed to SEED at the first frand() call (frame 1), then lets the run go at
# full speed; compares its sequence of "[state]" lines (frame numbers stripped) with a det_probe.sh "virt" run. A different sequence shows that the board
# (dice, spaces, minigame picks) follows frand's starting state, i.e. what an un-agreed seed would do to two consoles.
# usage: det_seed_probe.sh <seed-hex> <frames> <reference seq file from det_probe.sh>
# Memory rule (PORT_PLAN.md): starts only when `free -m` shows >= 3300 MB available; runs through heavy.sh.
set -u
SEED=$1; FRAMES=$2; REF=$3
ROOT=/build/mp5-port
EXE=$ROOT/build/host32/mp5_host32
PAD=$ROOT/port/tests/party_toydream.pad
OUT=${MP_PROBE_DIR:-/tmp/mp5_det_probe}/seed_$SEED
mkdir -p "$OUT"; rm -rf "$OUT/save"; mkdir -p "$OUT/save"
while :; do
  avail=$(free -m | awk '/^Mem:/{print $7}')
  [ "$avail" -ge 3300 ] && break
  echo "det_seed_probe: only ${avail} MB available, waiting" >&2; sleep 20
done
env MP5_DISC=/build/mp5-disc MP5_TEST_TURNS=2 /build/mptools/heavy.sh timeout 1200 \
  gdb -q -batch -ex "break frand" -ex "run" -ex "set var frand_seed = $SEED" -ex "print/x frand_seed" -ex "delete" -ex "continue" \
  --args "$EXE" --frames "$FRAMES" --pad-script "$PAD" --save-dir "$OUT/save" > "$OUT/run.out" 2> "$OUT/run.err"
grep -h '^\[state\]' "$OUT/run.out" "$OUT/run.err" > "$OUT/state.txt"
sed -E 's/^\[state\] f[0-9]+ //' "$OUT/state.txt" | uniq > "$OUT/seq.txt"
grep -h '^\$1' "$OUT/run.out" | head -1
if cmp -s "$REF" "$OUT/seq.txt"; then echo "seed $SEED: same sequence of states as the reference ($(wc -l < "$OUT/seq.txt") distinct)"
else echo "seed $SEED: DIFFERENT sequence of states from the reference:"; diff "$REF" "$OUT/seq.txt" | head -8; fi
