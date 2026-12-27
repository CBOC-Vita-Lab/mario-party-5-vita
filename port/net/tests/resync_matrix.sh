#!/usr/bin/env bash
# M5-2: turn-boundary resync on the toy game (real engine, loopback UDP).  usage: resync_matrix.sh [frames=1500]
# Env: MP5NET_TOY (default /tmp/mp5net_test/mp5net_toy), OUTROOT (default /tmp/mp5net_rs)
HERE="$(cd "$(dirname "$0")" && pwd)"; FR=${1:-1500}
export MP5NET_TOY=${MP5NET_TOY:-/tmp/mp5net_test/mp5net_toy}; ROOT=${OUTROOT:-/tmp/mp5net_rs}; mkdir -p "$ROOT"
pass=0; fail=0
run() { local name=$1; shift; OUT=$ROOT/$name "$HERE/run_case.sh" "$name" "$@" > $ROOT/$name.res 2>&1; local rc=$?; head -4 $ROOT/$name.res; if [ $rc -eq 0 ]; then pass=$((pass+1)); else fail=$((fail+1)); fi; }
# expect_end <name> <n> <frames> <sim> [specs]: nobody may hang; every console must end early (exit 4 or 5)
expect_end() { local name=$1 n=$2 fr=$3 sim=$4; shift 4; local d=$ROOT/$name; rm -rf $d; mkdir -p $d; local bad=""
  OUT=$d "$HERE/run_case.sh" "$name" $n $fr "$sim" "$@" > $d.res 2>&1
  local codes=""; for i in $(seq 0 $((n-1))); do c=$(grep -o "code=[0-9]*" $d/out.$i 2>/dev/null | head -1 | cut -d= -f2); codes="$codes ${c:-none}"; case ${c:-none} in 4|5) ;; *) bad="$bad c$i";; esac; done
  if [ -z "$bad" ]; then echo "PASS $name (expected end) exit codes:$codes"; pass=$((pass+1)); else echo "FAIL $name exit codes:$codes"; fail=$((fail+1)); fi; }
run rs3_guest 3 $FR "" resync=1 diverge=1:300
run rs3_host  3 $FR "" resync=1 diverge=0:300
run rs4_guest 4 $FR "" resync=1 diverge=2:300
run rs4_two_diverge 4 2000 "" resync=1 diverge=3:300 diverge2=1:900
run rs3_loss 3 $FR "loss=5" resync=1 diverge=2:300
run rs4_loss10 4 2000 "loss=10" resync=1 diverge=3:300 diverge2=1:1000
run rs3_jitter 3 $FR "delay=25,jitter=20" resync=1 diverge=1:300
run rs3_diverge_all_other 3 $FR "" resync=1 diverge=1:300 diverge2=2:320
run rs3_hostkill_before_boundary 3 $FR "" resync=1 diverge=2:300 kill=0:480
run rs4_guestkill_before_boundary 4 $FR "" resync=1 diverge=1:300 kill=3:470
run rs3_fail_once 3 $FR "" resync=1 diverge=1:300 bevery=250
# after a mismatch one console needs much longer to the end of the turn (a minigame that goes on): it joins the others there instead of ending the party
run rs2_late_guest 2 $FR "" resync=1 diverge=1:300 late=1:3000 pace=3000
run rs2_late_host 2 $FR "" resync=1 diverge=0:300 late=0:3000 pace=3000
run rs2_late_fast 2 20000 "" resync=1 diverge=1:300 late=1:30000   # thousands of frames before the 300 ms are over: the waiting console must feed it all the time
run rs3_late_host_loss 3 $FR "loss=5" resync=1 diverge=0:300 late=0:3000 pace=3000
run rs4_late_two 4 $FR "delay=20,jitter=10" resync=1 diverge=0:300 late=0:3000 diverge=2:310 late=2:2500 pace=3000
echo "(fail-once above runs without the hook; the hook cases follow)"
export MP5NET_TEST_RSFAIL=1; run rs3_fail_once_hook 3 $FR "" resync=1 diverge=1:300; unset MP5NET_TEST_RSFAIL
export MP5NET_TEST_RSFAIL=2; expect_end rs3_fail_twice 3 $FR "" resync=1 diverge=1:300; unset MP5NET_TEST_RSFAIL
echo "resync_matrix: $pass passed, $fail failed"
[ $fail -eq 0 ]
