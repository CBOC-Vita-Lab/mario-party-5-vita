#!/usr/bin/env bash
# M5-4: rejoin after a drop on the toy game (real engine, loopback UDP).  A console stops calling the engine (pause), the others drop it, it comes back and asks
# to rejoin: at the next turn boundary the acting host's board data goes to everybody including it, the epoch advances and its seats are human again.
# usage: rejoin_matrix.sh [frames=6000]     Env: ONLY=<regex of case names>, MP5NET_TOY (default /tmp/mp5net_test/mp5net_toy), OUTROOT (default /tmp/mp5net_rj)
HERE="$(cd "$(dirname "$0")" && pwd)"; FR=${1:-6000}
export MP5NET_TOY=${MP5NET_TOY:-/tmp/mp5net_test/mp5net_toy}; ROOT=${OUTROOT:-/tmp/mp5net_rj}; mkdir -p "$ROOT"
pass=0; fail=0
run() { local name=$1; shift; [[ -n "${ONLY:-}" && ! $name =~ $ONLY ]] && return; OUT=$ROOT/$name "$HERE/run_case.sh" "$name" "$@" > $ROOT/$name.res 2>&1; local rc=$?; head -4 $ROOT/$name.res
  if [ $rc -eq 0 ]; then
    # the rejoin must really have happened on the rejoining console(s)
    local want=$RJ_WANT; local got=$(grep -l "REJOINED" $ROOT/$name/err.* 2>/dev/null | wc -l)
    if [ "${want:-1}" != "$got" ]; then echo "FAIL $name: $got console(s) rejoined, expected ${want:-1}"; fail=$((fail+1)); return; fi
    pass=$((pass+1))
  else fail=$((fail+1)); fi; }
# 1. a guest drops (6 s silent, drop after 3 s) and rejoins at the next turn
run rj_guest_3 3 $FR "" resync=1 rejoin=2 pause=2:300:6000 pace=1000
run rj_guest_4_loss 4 $FR "loss=5" resync=1 rejoin=3 pause=3:400:6000 pace=1000
run rj_guest_jitter 3 $FR "delay=20,jitter=15" resync=1 rejoin=1 pause=1:300:6000 pace=1000
# 2. the host drops, the next console is the acting host and serves the rejoin (the rejoiner is console 0 again afterwards)
run rj_host_3 3 $FR "" resync=1 rejoin=0 pause=0:300:6000 pace=1000
run rj_host_4_loss 4 $FR "loss=5" resync=1 rejoin=0 pause=0:400:6000 pace=1000
# 3. a second drop while the rejoin is pending: another guest dies; the rejoiner itself goes silent again
run rj_second_guest_before 4 $FR "" resync=1 rejoin=2 pause=2:300:6000 pace=1000 kill=3:2000
run rj_second_guest_during 4 $FR "" resync=1 rejoin=2 pause=2:300:6000 pace=1000 kill=3:2700
run rj_second_rejoiner_silent 3 30000 "" resync=1 rejoin=2 pause=2:300:6000 pace=1000 rstall=2:12000
run rj_second_host_dies 4 $FR "" resync=1 rejoin=3 pause=3:300:6000 pace=1000 kill=0:2700
# 4. rejoin together with a desync heal
run rj_with_desync 3 $FR "" resync=1 rejoin=2 pause=2:300:6000 pace=1000 diverge=1:3000
# two consoles: the last one keeps the party open.  The guest is silent, the host is silent, with loss; the link between them breaks for a while and BOTH go on
# alone: when they hear each other again console 1 gives way and joins console 0 again
run rj_two_guest 2 $FR "" resync=1 rejoin=1 pause=1:300:6000 pace=1000
run rj_two_guest_loss 2 $FR "loss=5" resync=1 rejoin=1 pause=1:300:6000 pace=1000
run rj_two_host 2 $FR "" resync=1 rejoin=0 pause=0:300:6000 pace=1000
run rj_two_link 2 $FR "" resync=1 rejoin=1 cut=1/0@2000-9000 pace=2000
run rj_two_link_jitter 2 $FR "delay=20,jitter=15" resync=1 rejoin=1 cut=1/0@2000-9000 pace=2000
# two of three (four) away at the same time, as behind one router that restarts: the host never lost anything and its party goes on; both come back, one per turn
for k in 1 2 3; do RJ_WANT=2 run rj_router_3_$k 3 $FR "delay=$((k*7)),jitter=$((k*4))" resync=1 rejoin=1 rejoin=2 cut=1/0+2@$((2000+k*131))-9000 cut=2/0+1@2000-$((9000+k*70)) pace=2000; done
RJ_WANT=2 run rj_router_4 4 $FR "" resync=1 rejoin=2 rejoin=3 cut=2/0+1+3@2000-9000 cut=3/0+1+2@2100-9200 pace=2000
# both ask before the same turn boundary
RJ_WANT=2 run rj_two_ask_4 4 $FR "" resync=1 rejoin=2 rejoin=3 pause=2:300:6000 pause=3:300:6000 pace=1000
RJ_WANT=2 run rj_two_ask_4_loss 4 $FR "loss=5" resync=1 rejoin=1 rejoin=3 pause=1:300:6000 pause=3:320:6300 pace=1000
# the host alone is cut off: the two others heard each other all the time, their party is the one that goes on
run rj_host_cut_3 3 $FR "" resync=1 rejoin=0 cut=0/1+2@2000-9000 pace=2000
# 5. the same console drops twice and rejoins twice (pause again after the first rejoin)
# 6. refused: the party has ended when the dropped console asks (the others linger and answer "no")
d=$ROOT/rj_refused_ended; rm -rf $d
NO_GONE_CHECK=1 OUT=$d "$HERE/run_case.sh" rj_refused_ended 3 2500 "" resync=1 rejoin=2 pause=2:300:9000 pace=1000 linger=14000 kill=2:999999999 > $d.res 2>&1; rc=$?
head -3 $d.res
if [ $rc -eq 0 ] && grep -q "REJOIN REFUSED" $d/out.2 && grep -q "code=4" $d/out.2; then echo "PASS rj_refused_ended: $(grep 'REJOIN REFUSED' $d/out.2)"; pass=$((pass+1)); else echo "FAIL rj_refused_ended (rc $rc)"; tail -3 $d/out.2; fail=$((fail+1)); fi
echo "rejoin_matrix: $pass passed, $fail failed"
[ $fail -eq 0 ]
