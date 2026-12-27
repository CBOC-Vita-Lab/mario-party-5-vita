#!/usr/bin/env bash
# link_bench.sh [seconds]: how a session feels on typical links (light: tiny processes at 60 Hz, loopback).  Builds the bench against the engine as it is now.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; OUT=${OUT:-/tmp/mp5net_test}; S=${1:-35}; P=${PORT0:-26200}
"$HERE/build.sh" "$OUT" > "$OUT.log" 2>&1 || { cat "$OUT.log"; exit 1; }
V="$HERE/../vendor"
c++ -std=c++17 -O2 -I"$HERE/.." -I"$V" -I"$V/vlink" -I"$V/vlink/online" "$HERE/link_bench.cpp" "$OUT"/{mp5net_core,hdnet_tx_udp,hdnet_auth,np_crypto,monocypher}.o -o "$OUT/link_bench" 2>&1 | grep -E "error" || true
ONLY=${ONLY:-.}
run() { [[ "$*" =~ $ONLY ]] || return 0; local n=$1 sim=$2; shift 2; P=$((P+8)); echo "-- $n consoles, each way: ${sim:-nothing} $*"; "$OUT/link_bench" --consoles "$n" --seconds "$S" --port $P --sim "$sim" "$@"; }
run 2 ""
run 2 "delay=2,jitter=3"
run 2 "delay=2,jitter=3,loss=2"
run 2 "delay=2,jitter=3,loss=1,burst=60,every=4000"
run 2 "delay=25,jitter=5"
run 2 "delay=25,jitter=5,loss=2"
run 2 "delay=50,jitter=20,loss=2"
run 2 "delay=75,jitter=10,loss=2"
run 2 "delay=150,jitter=10,loss=2"
run 4 "delay=25,jitter=10,loss=2"
run 2 "delay=5,jitter=3,loss=1" --hitch 400 --hitch-every 25
run 2 "delay=25,jitter=5,loss=1" --hitch 400 --hitch-every 25
