#!/usr/bin/env bash
# One consolidated host-side test run for the Mario Party 5 port: every check we have, one PASS/FAIL table, a markdown summary, exit status != 0 on any FAIL.
#   usage: port/tests/run_all.sh [--full] [--shots] [--no-build] [--serial] [--only REGEX] [--out DIR]
#     (default)   quick mode, about 10 minutes on 2 cores: unit tests, quick engine / hub matrices, svc client vs the fake server, stall overlay, digest unit test,
#                 identity check, and ONE null-backend game run (see below) plus its replay
#     --full      the slow matrices instead of the quick ones (engine matrix 10000 frames, whole hub matrix)
#     --shots     also a GL (slim) playthrough for screenshots + contact sheet (build/host32gl/mp5_host32 must exist; not rebuilt here)
#     --no-build  do not run ninja for the null host exe (use the one that is there; BLOCKED when there is none)
#     --serial    no overlap between the game run and the light stages (default: the game run goes in the background while the light stages run)
#     --only RE   run only the stages whose name matches RE
#     --out DIR   work dir (default /tmp/mp5_all); the summary goes to port/reports/test-summary.md
#   The ONE game run (port/tests/playthrough.sh -n, which does the stage checks and the [state] probe): party_toydream.pad, MP5_TEST_TURNS=2, MP5_NET_DET=77
#   (session clock + seed), MP5_NET_RECORD (pad + digest recording), MP5_NET_DIGEST_LOG (per-frame digest log). Then the recording is replayed
#   (REPLAY OK) and the replay's own digest log is compared with the first run's (IDENTICAL).
#   Stage status: PASS, FAIL, BLOCKED (could not run: the shared host build does not link yet / a tool is missing: not counted as a failure,
#   but listed; exit status 2 when nothing failed but something is BLOCKED), SKIP (not asked for).
#   The scripts called are the existing ones (config/tests/run_tests.sh, net/tests/*, net/mp5net_digest_test.sh, tests/playthrough.sh): no logic is copied.
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd); T=$root/port/net/tests
full=0; shots=0; build=1; serial=0; only=.; out=/tmp/mp5_all
while [ $# -gt 0 ]; do case $1 in --full) full=1;; --shots) shots=1;; --no-build) build=0;; --serial) serial=1;; --only) only=$2; shift;; --out) out=$2; shift;;
  -h|--help) sed -n 2,19p "$0"; exit 0;; *) echo "unknown option $1" >&2; exit 64;; esac; shift; done
DISC=${MP5_DISC:-/build/mp5-disc}; export MP5_DISC=$DISC
rm -rf "$out"; mkdir -p "$out"; res=$out/results.tsv; : > "$res"
t_all=$(date +%s)
rec() { printf '%s\t%s\t%s\t%s\n' "$1" "$2" "$3" "$4" >> "$res"; printf '%-7s %-26s %4ss  %s\n' "$2" "$1" "$3" "$4"; }
# stage NAME CMD...  : runs CMD with its output in $out/NAME.log; PASS on exit 0. Detail = last line of output. rc 77 = BLOCKED.
stage() { local n=$1; shift; [[ $n =~ $only ]] || return 0; local t0=$(date +%s) rc; "$@" > "$out/$n.log" 2>&1; rc=$?
  local d; d=$(grep -v '^$' "$out/$n.log" | tail -1 | cut -c1-110); local dt=$(( $(date +%s) - t0 ))
  if [ $rc -eq 0 ]; then rec "$n" PASS $dt "$d"; elif [ $rc -eq 77 ]; then rec "$n" BLOCKED $dt "$d"; else rec "$n" FAIL $dt "rc=$rc: $d"; fi; }
skip() { [[ $1 =~ $only ]] || return 0; rec "$1" SKIP 0 "$2"; }
echo "run_all: out=$out full=$full shots=$shots  ($(date -u +%H:%M:%SZ) UTC)"; free -m | sed -n 2p

# ---------------- the game run (background unless --serial) ----------------
exe=$root/build/host32/mp5_host32
game() { # prints nothing; writes $out/game.status (lines: name|status|detail) so the table can be printed in order afterwards
  local g=$out/game st=$out/game.status; mkdir -p "$g"; : > "$st"
  local t0=$(date +%s)
  if [ $build -eq 1 ]; then
    # up to date (or a small step) = no heavy slot needed (the machine is often full of other heavy jobs); real work (ccache-friendly, incremental) takes a slot
    timeout 25 ninja -C "$root/build/host32" mp5_host32 > "$g/build.log" 2>&1; brc=$?
    if [ $brc -eq 124 ]; then /build/mptools/heavy.sh ninja -C "$root/build/host32" mp5_host32 > "$g/build.log" 2>&1; brc=$?; fi
    true; [ $brc -eq 0 ]
    if [ $? -ne 0 ]; then echo "game-build|BLOCKED|host build does not link: $(grep -m1 'error\|multiple definition\|undefined' "$g/build.log" | cut -c1-100)" >> "$st"; return; fi
    echo "game-build|PASS|ninja mp5_host32 ($(( $(date +%s) - t0 ))s, ccache)" >> "$st"
  elif [ ! -x "$exe" ]; then echo "game-build|BLOCKED|no $exe and --no-build" >> "$st"; return; fi
  rm -f "$g/rec.bin" "$g/dig_a.log" "$g/dig_b.log"
  t0=$(date +%s)
  MP5_NET_DET=77 MP5_NET_RECORD="$g/rec.bin" MP5_NET_DIGEST_LOG="$g/dig_a.log" "$here/playthrough.sh" -n -t 2 -o "$g/pt" -e "$exe" > "$g/playthrough.out" 2>&1
  local fails=$?; local dt=$(( $(date +%s) - t0 ))
  # playthrough: one FAIL line per stage that failed; name each stage so the table shows them
  while IFS= read -r l; do case $l in PASS*|FAIL*) s=${l%% *}; nm=$(echo "$l" | sed 's/^[A-Z]* *//; s/  .*//'); d=$(echo "$l" | sed 's/^[A-Z]* *[^(]*//');
        echo "game: $nm|$s|$d" >> "$st";; esac; done < "$g/playthrough.out"
  [ $fails -eq 0 ] && echo "game-run|PASS|party_toydream 2 turns, MP5_NET_DET=77 (${dt}s)" >> "$st" || echo "game-run|FAIL|$fails stage(s) failed, see $g/pt/run.log" >> "$st"
  n=$(grep -c '^\[state\]' "$g/pt/run.log"); [ "$n" -ge 5 ] && echo "state-probe|PASS|$n [state] lines" >> "$st" || echo "state-probe|FAIL|only $n [state] lines" >> "$st"
  if [ -s "$g/dig_a.log" ] && [ -s "$g/rec.bin" ]; then echo "digest-log|PASS|$(wc -c < "$g/dig_a.log") bytes digest log, $(wc -c < "$g/rec.bin") bytes recording" >> "$st"
  else echo "digest-log|FAIL|digest log or recording missing/empty" >> "$st"; return; fi
  # replay of the recording (fresh save dir; env comes from the file) and its digest log against the first run's
  t0=$(date +%s); mkdir -p "$g/save_r"
  MP5_NET_REPLAY="$g/rec.bin" MP5_NET_DIGEST_LOG="$g/dig_b.log" /build/mptools/heavy.sh "$exe" --frames 0 --save-dir "$g/save_r" > "$g/replay.log" 2>&1
  local rrc=$?; line=$(grep -m1 'REPLAY' "$g/replay.log")
  if [ $rrc -eq 0 ] && echo "$line" | grep -q 'REPLAY OK'; then echo "replay|PASS|$line ($(( $(date +%s) - t0 ))s)" >> "$st"; else echo "replay|FAIL|rc=$rrc ${line:-no REPLAY line}" >> "$st"; fi
  if [ -s "$g/dig_b.log" ]; then r=$(python3 -I "$root/port/net/mp5net_digest_diff.py" "$g/dig_a.log" "$g/dig_b.log" 2>&1 | tail -1)
    echo "$r" | grep -q IDENTICAL && echo "digest-compare|PASS|record run vs replay run: $r" >> "$st" || echo "digest-compare|FAIL|$r" >> "$st"
  else echo "digest-compare|FAIL|no replay digest log" >> "$st"; fi
  if [ $shots -eq 1 ]; then
    if [ ! -x "$root/build/host32gl/mp5_host32" ]; then echo "game-shots|BLOCKED|no build/host32gl/mp5_host32 (build it: see playthrough.sh header)" >> "$st"
    else MP5_GX=slim "$here/playthrough.sh" -t 2 -o "$g/gl" > "$g/gl.out" 2>&1; rc=$?
      [ $rc -eq 0 ] && echo "game-shots|PASS|$(grep -m1 'contact sheet' "$g/gl.out" | cut -c1-100)" >> "$st" || echo "game-shots|FAIL|$rc stage(s) failed, see $g/gl.out" >> "$st"; fi
  fi
}
want_game=0; for n in game-build game-run state-probe digest-log replay digest-compare game-shots 'game:'; do [[ $n =~ $only || $only =~ $n ]] && want_game=1; done
[ "$only" = . ] && want_game=1
if [ $want_game -eq 1 ]; then
  if [ $serial -eq 1 ]; then game; else game & gpid=$!; fi
fi

# ---------------- the light stages ----------------
stage config-unit        "$root/port/config/tests/run_tests.sh" "$DISC"
stage identity-check     "$T/identity_check.sh"
stage digest-unit        bash "$root/port/net/mp5net_digest_test.sh"
stage stall-overlay      bash -c "'$T/stall_overlay_test.sh' '$out/stall' && ls '$out'/stall/stall_*.png > /dev/null && echo 'stall overlay frames rendered'"
if [ $full -eq 1 ]; then
  stage engine-matrix    env JOBS=2 OUT="$out/matrix" "$T/run_matrix.sh" 10000
  stage hub-build        bash "$T/build_hub.sh" /tmp/mp5hub_test
  stage hub-matrix       python3 -I "$T/run_hub_matrix.py" --bin /tmp/mp5hub_test --out "$out/hub" --jobs 2
else
  stage engine-matrix    env QUICK=1 JOBS=2 OUT="$out/matrix" "$T/run_matrix.sh"
  stage hub-build        bash "$T/build_hub.sh" /tmp/mp5hub_test
  stage hub-matrix       python3 -I "$T/run_hub_matrix.py" --quick --bin /tmp/mp5hub_test --out "$out/hub" --jobs 2
fi
if command -v node > /dev/null && [ -d /build/mp5-online/fake ]; then stage svc-client "$T/svc_run.sh"
else [[ svc-client =~ $only ]] && rec svc-client BLOCKED 0 "node or /build/mp5-online/fake missing"; fi
[ $shots -eq 0 ] && skip game-shots "(use --shots)"

# ---------------- collect the game stages ----------------
if [ -n "${gpid:-}" ]; then echo "waiting for the game run..."; wait $gpid; fi
if [ -s "$out/game.status" ]; then while IFS='|' read -r n s d; do rec "$n" "$s" 0 "$d"; done < "$out/game.status"; fi

# ---------------- summary ----------------
np=$(grep -c $'\tPASS\t' "$res"); nf=$(grep -c $'\tFAIL\t' "$res"); nb=$(grep -c $'\tBLOCKED\t' "$res"); ns=$(grep -c $'\tSKIP\t' "$res")
total=$(( $(date +%s) - t_all ))
md=$root/port/reports/test-summary.md
{ echo "# Host test summary ($(date -u '+%Y-%m-%d %H:%M UTC'))"; echo
  echo "\`port/tests/run_all.sh$([ $full -eq 1 ] && echo ' --full')$([ $shots -eq 1 ] && echo ' --shots')\`: **$np passed, $nf failed, $nb blocked, $ns skipped** in ${total}s. Logs: \`$out\`."; echo
  echo "| Stage | Status | Seconds | Detail |"; echo "|---|---|---|---|"
  while IFS=$'\t' read -r n s t d; do echo "| $n | $s | $t | ${d//|/\\|} |"; done < "$res"; echo
  echo "Blocked = could not run (not counted as a failure); the exit status is 1 on any FAIL, 2 when only BLOCKED stages exist, 0 otherwise."; } > "$md"
echo; echo "==== $np PASS, $nf FAIL, $nb BLOCKED, $ns SKIP  (${total}s)   summary: $md"
[ $nf -gt 0 ] && exit 1; [ $nb -gt 0 ] && exit 2; exit 0
