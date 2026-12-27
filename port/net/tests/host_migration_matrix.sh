#!/usr/bin/env bash
# M5-1: acting-host migration on the toy game (real engine, loopback UDP).  Host (console 0) killed with SIGKILL at random frames, in the lobby and at the
# begin barrier; non-host drops; cascade (host, then the next host).  usage: host_migration_matrix.sh [frames=3000] [seed=20261220] [random_kills=10]
# Env: MP5NET_TOY (default /tmp/mp5net_test/mp5net_toy), OUTROOT (default /tmp/mp5net_hm)
HERE="$(cd "$(dirname "$0")" && pwd)"; FR=${1:-3000}; SEED=${2:-20261220}; NK=${3:-10}
export MP5NET_TOY=${MP5NET_TOY:-/tmp/mp5net_test/mp5net_toy}; ROOT=${OUTROOT:-/tmp/mp5net_hm}; mkdir -p "$ROOT"
RANDOM=$SEED; pass=0; fail=0
run() { local name=$1; shift; OUT=$ROOT/$name "$HERE/run_case.sh" "$name" "$@" > $ROOT/$name.res 2>&1; local rc=$?; cat $ROOT/$name.res | head -4; if [ $rc -eq 0 ]; then pass=$((pass+1)); else fail=$((fail+1)); fi; }
# 1. random host kills (own PID, SIGKILL at a random frame): 3 and 4 consoles, clean / 5 % loss / jitter
for k in $(seq 1 $NK); do
  n=$((3 + k % 2)); f=$((200 + RANDOM % (FR - 400)))
  case $((k % 3)) in 0) sim="";; 1) sim="loss=5";; 2) sim="delay=20,jitter=15";; esac
  run hostkill_${k}_c${n}_f$f $n $FR "$sim" kill=0:$f
done
# 2. host dies in the lobby, before START (the next console hosts the lobby and starts)
run lobby_3 3 $FR "" lobbywait=4000 dielobby=0:1500
run lobby_4 4 $FR "" lobbywait=4000 dielobby=0:1500
# 3. host dies right after START while a slow console keeps the begin barrier open (host seats are CPUs from frame 0)
run barrier_3 3 $FR "" diready=0:300 begdelay=2:3000
run barrier_4 4 $FR "" diready=0:300 begdelay=3:3000
# 4. a guest dies at the barrier
run barrier_guest_3 3 $FR "" diready=1:300 begdelay=2:3000
# 5. non-host drops mid-party
for k in 1 2 3; do f=$((200 + RANDOM % (FR - 400))); run guestkill_${k}_f$f 4 $FR "" kill=$((1 + k % 3)):$f; done
# 6. cascade: the host, then the next host
f1=$((300 + RANDOM % 800)); f2=$((f1 + 400 + RANDOM % 800)); run cascade_4 4 $FR "" kill=0:$f1 kill=1:$f2
# 7. host leaves politely (Leave from the stall banner)
f=$((300 + RANDOM % 800)); run hostleave_3 3 $FR "" leave=0:$f
echo "host_migration_matrix: $pass passed, $fail failed"
[ $fail -eq 0 ]
