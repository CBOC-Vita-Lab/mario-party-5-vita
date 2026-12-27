#!/bin/bash
# MP5 multiplayer, M0-4: perturbation matrix (mp-design.md 2.5).
# Replays ONE recorded party (M0-3 file, MP5_NET_RECORD) under perturbations that must NOT change the game, and compares the per-frame digest
# (M0-1 log) of every run with the unperturbed replay. A row is IDENTICAL when the digest logs are identical and the replay itself says
# REPLAY OK; otherwise DIFF with the first differing frame and field (mp5net_digest_diff.py) and the replay's own verdict.
#
# usage: det_matrix.sh [options] [row ...]
#   -b BIN      host binary (null back end; default $MP5_BIN or build/host32/mp5_host32)
#   -g GLBIN    GL back end binary for the null-vs-GL row (default $MP5_BIN_GL or build/host32gl/mp5_host32; row SKIPPED when absent)
#   -r FILE     recorded party; made with -R when missing (default $OUT/party.mp5r)
#   -R          (re)record the party first (virtual clock, MP5_NET_DET=$SEED, pad script party_toydream.pad)
#   -f N        frames to record / replay (default 5000: boot to the end of board turn 2)
#   -o DIR      output dir (default /tmp/mp5_det_matrix)
#   -s SEED     MP5_NET_DET seed for recording (default 77)
#   -j N        runs at the same time (default 1; a null run is ~60 MB, a GL slim run ~300 MB)
#   -l          list the rows and exit
#   rows        names of rows to run (default: all). The baseline rows always run first.
# Every run goes through /build/mptools/heavy.sh (global lock) unless MP5_NO_HEAVY=1.
# Output: $OUT/matrix.md (the table), $OUT/<row>/{run.err,dig.log,diff.txt,rc}. Exit 0 when every row that ran is IDENTICAL, 1 otherwise.
set -u
ROOT=${MP5_ROOT:-/build/mp5-port}
BIN=${MP5_BIN:-$ROOT/build/host32/mp5_host32}
GLBIN=${MP5_BIN_GL:-$ROOT/build/host32gl/mp5_host32}
OUT=/tmp/mp5_det_matrix; FRAMES=5000; SEED=77; JOBS=1; REC=; DOREC=0; LIST=0
DISC=${MP5_DISC:-/build/mp5-disc}
PADSCRIPT=$ROOT/port/tests/party_toydream.pad
DIFF=$ROOT/port/net/mp5net_digest_diff.py
HEAVY=/build/mptools/heavy.sh; [ "${MP5_NO_HEAVY:-0}" = 1 ] && HEAVY=
while getopts "b:g:r:Rf:o:s:j:lh" o; do case $o in
  b) BIN=$OPTARG;; g) GLBIN=$OPTARG;; r) REC=$OPTARG;; R) DOREC=1;; f) FRAMES=$OPTARG;; o) OUT=$OPTARG;; s) SEED=$OPTARG;; j) JOBS=$OPTARG;;
  l) LIST=1;; *) sed -n 2,22p "$0"; exit 2;; esac; done
shift $((OPTIND-1))
[ -z "$REC" ] && REC=$OUT/party.mp5r

# ---- the rows: name | description | how (env assignments; prefix words "WRAP:" for a command wrapper, "BIN:gl" for the GL binary) ----
# Env values are applied with `env`; WRAP: items are prepended to the command.
declare -A DESC HOW
ROWS=(base2 heap_shift_4k heap_shift_odd heap_shift_1m stack_a5 stack_ff fill_00 fill_ff fill_pat fill_pat_free malloc_perturb_00 malloc_perturb_ff malloc_perturb_a5
      aslr_off aslr_on one_core busy_neighbour clock_real clock_virtual aspect_169 aspect_43 combined gl_slim ctl_seed ctl_poke)
add() { DESC[$1]=$2; HOW[$1]=$3; }
add base2             "second unperturbed replay (the noise floor)"                         ""
add heap_shift_4k     "game heap base +4 KB (MP5_HEAP_SHIFT=4096)"                           "MP5_HEAP_SHIFT=4096"
add heap_shift_odd    "game heap base +0x13000 (MP5_HEAP_SHIFT=77824, not a power of 2)" "MP5_HEAP_SHIFT=77824"
add heap_shift_1m     "game heap base +1 MB (MP5_HEAP_SHIFT=1048576)"                        "MP5_HEAP_SHIFT=1048576"
add stack_a5          "stack below main dirtied with 0xA5 (LD_PRELOAD constructor, 3 MB)"     "PRELOAD:A5"
add stack_ff          "stack below main dirtied with 0xFF"                                    "PRELOAD:FF"
add fill_00           "game heap filled 0x00 at create and at every alloc (MP5_HEAP_FILL=00)" "MP5_HEAP_FILL=00"
add fill_ff           "game heap filled 0xFF (MP5_HEAP_FILL=ff)"                              "MP5_HEAP_FILL=ff"
add fill_pat          "game heap filled with an address-derived pattern (MP5_HEAP_FILL=pat)"  "MP5_HEAP_FILL=pat"
add fill_pat_free     "pattern fill + freed blocks poisoned (MP5_HEAP_FILL_FREE=1)"           "MP5_HEAP_FILL=pat MP5_HEAP_FILL_FREE=1"
add malloc_perturb_00 "libc malloc returns 0x00 (MALLOC_PERTURB_=255), freed = 0xFF"           "MALLOC_PERTURB_=255"
add malloc_perturb_ff "libc malloc returns 0xFE (MALLOC_PERTURB_=1), freed = 0x01" "MALLOC_PERTURB_=1"
add malloc_perturb_a5 "libc malloc returns 0xA5 (MALLOC_PERTURB_=90)"                         "MALLOC_PERTURB_=90"
add aslr_off          "ASLR off (setarch -R)"                                                 "WRAP:setarch $(uname -m) -R"
add aslr_on           "ASLR on (kernel default, a fresh process; the baseline is ASLR-on too, so this is a second sample of random addresses)" ""
add one_core          "one core (taskset -c 0)"                                               "WRAP:taskset -c 0"
add busy_neighbour    "one core shared with 2 busy-loop processes"                            "WRAP:taskset -c 0 BUSY:2"
add clock_real        "real clock instead of virtual (MP5_CLOCK=real; the session clock takes over inside the session)" "MP5_CLOCK=real"
add clock_virtual     "virtual clock explicit (MP5_CLOCK=virtual)"                            "MP5_CLOCK=virtual"
add aspect_169        "16:9 widescreen (MP5_ASPECT=16:9)"                                     "MP5_ASPECT=16:9"
add aspect_43         "4:3 (MP5_ASPECT=4:3)"                                                  "MP5_ASPECT=4:3"
add combined          "heap +0x13000, heap pattern fill + free poison, malloc perturb 90, stack 0xA5, ASLR off, one core" "MP5_HEAP_SHIFT=77824 MP5_HEAP_FILL=pat MP5_HEAP_FILL_FREE=1 MALLOC_PERTURB_=90 PRELOAD:A5 WRAP:setarch $(uname -m) -R WRAP:taskset -c 0"
add ctl_seed          "POSITIVE CONTROL, must be DIFF: a different session seed (MP5_NET_DET=78)"  "MP5_NET_DET=78"
add ctl_poke          "POSITIVE CONTROL, must be DIFF: a 1-bit poke of player 2's coins at frame 3000 (MP5_TEST_DESYNC_AT)" "MP5_TEST_DESYNC_AT=3000:coin2"
add gl_slim           "GL back end (llvmpipe, MP5_GX=slim) instead of the null back end"      "BIN:gl MP5_GX=slim"

if [ "$LIST" = 1 ]; then for r in base2 "${ROWS[@]:1}"; do printf '%-20s %s\n' "$r" "${DESC[$r]}"; done; exit 0; fi
SEL=("$@"); [ ${#SEL[@]} -eq 0 ] && SEL=("${ROWS[@]}")
mkdir -p "$OUT"; OUT=$(cd "$OUT" && pwd)

# ---- stack-dirtying preload (built once, 32-bit) ----
mkpreload() {
  local b=$1 f=$OUT/stackdirt_$1.so
  [ -f "$f" ] && { echo "$f"; return; }
  cat > "$OUT/stackdirt.c" <<'EOF'
#include <stdlib.h>
#include <string.h>
#include <alloca.h>
/* dirties 3 MB of the main thread's stack below the constructor frame, so later frames start on garbage instead of fresh zero pages */
__attribute__((constructor, noinline)) static void stackdirt(void)
{
    const char *e = getenv("MP5_STACKDIRT_BYTE");
    unsigned char b = e ? (unsigned char)strtoul(e, 0, 16) : 0xA5;
    volatile unsigned char *p = alloca(3u << 20);
    memset((void *)p, b, 3u << 20);
    __asm__ volatile("" ::: "memory");
}
EOF
  cc -m32 -shared -fPIC -O1 -o "$f" "$OUT/stackdirt.c" 2>/dev/null && echo "$f"
}

run_one() { # name  -> writes $OUT/name/{run.err,dig.log,rc}
  local name=$1 how=$2 bin=$BIN rec=$3
  local d=$OUT/$name; rm -rf "$d"; mkdir -p "$d/save"
  local envs=() wrap=() busy=0 pre= w
  for w in $how; do case $w in
    BIN:gl) bin=$GLBIN;;
    PRELOAD:*) pre=$(mkpreload "${w#PRELOAD:}"); envs+=("LD_PRELOAD=$pre" "MP5_STACKDIRT_BYTE=${w#PRELOAD:}");;
    BUSY:*) busy=${w#BUSY:};;
    WRAP:*) wrap+=("${w#WRAP:}");;
    *=*) envs+=("$w");;
    *) wrap+=("$w");;   # words after WRAP:xxx (arguments of the wrapper)
  esac; done
  if [ ! -x "$bin" ]; then echo "SKIPPED (no binary $bin)" > "$d/rc"; return; fi
  if ! grep -aq MP5_NET_REPLAY "$bin"; then echo "SKIPPED ($bin is older than M0-3: no MP5_NET_REPLAY; rebuild it)" > "$d/rc"; return; fi
  local pids=() i tmo=${DET_TMO:-1200}
  # busy neighbours run INSIDE the heavy slot (started after the slot is won, killed with the run): started before, they could die of their own
  # timeout while the run still waited in the queue.  DET_TMO (default 1200 s) is the run's timeout.
  # shellcheck disable=SC2086
  env MP5_DISC="$DISC" MP5_NET_REPLAY="$rec" MP5_NET_DIGEST_LOG="$d/dig.log" "${envs[@]}" \
    $HEAVY bash -c 'busy=$1; tmo=$2; shift 2; for ((i=0;i<busy;i++)); do taskset -c 0 timeout $((tmo+300)) sh -c "while :; do :; done" & done; "$@"; rc=$?; kill $(jobs -p) 2>/dev/null; exit $rc' _ "$busy" "$tmo" \
    ${wrap[@]+"${wrap[@]}"} timeout "$tmo" "$bin" --frames 0 --save-dir "$d/save" > "$d/run.out" 2> "$d/run.err"
  echo $? > "$d/rc"
  for p in ${pids[@]+"${pids[@]}"}; do kill "$p" 2>/dev/null; wait "$p" 2>/dev/null; done
  rm -rf "$d/save"
}

# ---- record the party (virtual clock, session seed) ----
if [ "$DOREC" = 1 ] || [ ! -s "$REC" ]; then
  d=$OUT/record; rm -rf "$d"; mkdir -p "$d/save"
  echo "recording $FRAMES frames -> $REC" >&2
  env MP5_DISC="$DISC" MP5_TEST_TURNS=2 MP5_NET_DET="$SEED" MP5_NET_RECORD="$REC" MP5_NET_DIGEST_LOG="$d/dig.log" \
    $HEAVY timeout 1200 "$BIN" --frames "$FRAMES" --pad-script "$PADSCRIPT" --save-dir "$d/save" > "$d/run.out" 2> "$d/run.err"
  echo "record rc=$?" >&2; rm -rf "$d/save"
  [ -s "$REC" ] || { echo "recording failed, see $d/run.err" >&2; exit 3; }
fi

# ---- baseline replay (everything else is compared with this) ----
echo "baseline replay" >&2
run_one baseline "" "$REC"
[ -s "$OUT/baseline/dig.log" ] || { echo "baseline produced no digest log, see $OUT/baseline/run.err" >&2; exit 3; }
if [ -s "$OUT/record/dig.log" ]; then
  python3 -I "$DIFF" "$OUT/record/dig.log" "$OUT/baseline/dig.log" > "$OUT/record_vs_baseline.txt" 2>&1; RVB=$(head -1 "$OUT/record_vs_baseline.txt")
else RVB="(no recording log: recording was made in an earlier run)"; fi

# ---- the rows ----
want() { local r; for r in "${SEL[@]}"; do [ "$r" = "$1" ] && return 0; done; return 1; }
RUN=()
for r in "${ROWS[@]}"; do want "$r" && RUN+=("$r"); done
for r in "${SEL[@]}"; do [ -n "${HOW[$r]+x}" ] || { echo "unknown row $r (see -l)" >&2; exit 2; }; done
n=0
for r in "${RUN[@]}"; do
  echo "row $r" >&2
  run_one "$r" "${HOW[$r]}" "$REC" &
  n=$((n+1)); if [ $((n % JOBS)) -eq 0 ]; then wait; fi
done
wait

# ---- the table ----
T=$OUT/matrix.md
{
  echo "| perturbation | result | detail |"
  echo "|---|---|---|"
  bad=0
  for r in "${RUN[@]}"; do
    d=$OUT/$r; rc=$(cat "$d/rc" 2>/dev/null || echo ?)
    verdict=$(grep -a -m1 -E '^\[replay\] (REPLAY|replay)|REPLAY (OK|DIVERGED|INCOMPLETE)' "$d/run.err" | sed 's/^\[replay\] //')
    if [[ "$rc" == SKIPPED* ]]; then echo "| $r | SKIPPED | $rc |"; continue; fi
    if [ ! -s "$d/dig.log" ]; then echo "| $r | NO-LOG | rc=$rc, no digest log (crash?) $(tail -c 200 "$d/run.err" | tr '\n|' '  ') |"; bad=1; continue; fi
    python3 -I "$DIFF" "$OUT/baseline/dig.log" "$d/dig.log" > "$d/diff.txt" 2>&1; drc=$?
    if [ $drc -eq 0 ] && [ "$rc" = 0 ] && grep -aq 'REPLAY OK' "$d/run.err"; then
      if [[ $r == ctl_* ]]; then echo "| $r | **IDENTICAL (harness is blind!)** | ${DESC[$r]} |"; bad=1; else echo "| $r | IDENTICAL | ${DESC[$r]} |"; fi
    elif [[ $r == ctl_* ]]; then
      first=$(grep -a -m1 DIFFERENT "$d/diff.txt"); fld=$(grep -a -m1 'fields that changed\|test poke' "$d/diff.txt" | cut -c1-200)
      echo "| $r | DIFF (expected) | ${DESC[$r]}. $first $fld. replay: $verdict |"
    else
      bad=1
      first=$(grep -a -m1 DIFFERENT "$d/diff.txt"); fld=$(grep -a -m1 'fields that changed' "$d/diff.txt" | cut -c1-300)
      echo "| $r | **DIFF** | ${DESC[$r]}. rc=$rc. $first $fld. replay: $verdict |"
    fi
  done
} > "$T"
{ echo; echo "recording vs baseline replay: $RVB"; echo "binary: $BIN  frames: $FRAMES  record: $REC"; } >> "$T"
cat "$T"
exit $bad
