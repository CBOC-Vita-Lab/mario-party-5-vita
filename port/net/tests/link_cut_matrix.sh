#!/usr/bin/env bash
# One link of a party breaks while everybody is still there (real engine, toy game, loopback UDP).  The party goes on for the others, all of them agree, and the
# console that is cut off ends with "dropped" (8), which offers the rejoin window, not with "playing on alone" (1).
#   usage: link_cut_matrix.sh [frames=4000]     Env: MP5NET_TOY (default /tmp/mp5net_test/mp5net_toy), OUTROOT (default /tmp/mp5net_cut)
HERE="$(cd "$(dirname "$0")" && pwd)"; FR=${1:-4000}
export MP5NET_TOY=${MP5NET_TOY:-/tmp/mp5net_test/mp5net_toy} NO_GONE_CHECK=1; ROOT=${OUTROOT:-/tmp/mp5net_cut}; mkdir -p "$ROOT"
pass=0; fail=0
run() { # <name> <the one who is out> <run_case args...>
  local name=$1 out=$2; shift 2; OUT=$ROOT/$name "$HERE/run_case.sh" "$name" "$@" resync=1 pace=2500 kill=$out:999999999 > $ROOT/$name.res 2>&1; local rc=$?
  local end; end=$(grep -oE " end=[0-9]+" $ROOT/$name/out.$out | head -1); head -3 $ROOT/$name.res
  if [ $rc -eq 0 ] && [ "$end" = " end=8" ]; then pass=$((pass+1)); else echo "FAIL $name: console $out:$end (8 = dropped), rc $rc"; fail=$((fail+1)); fi
}
run link01_3 1 3 $FR "" cut=1/0@3000
run link01_4 1 4 $FR "" cut=1/0@3000
# (links between two guests: the acting host hears both and takes one of them out, whichever holds the party up first; engine_unit.cpp has the exact orders)
run link02_3 2 3 $FR "" cut=2/0@3000
run hears_no_host_3 1 3 $FR "" cut=1/in:0@3000
run hears_no_host_4 1 4 $FR "loss=3" cut=1/in:0@3000
run hears_no_host_last 2 3 $FR "" cut=2/in:0@3000
echo "link_cut_matrix: $pass passed, $fail failed"
[ $fail -eq 0 ]
