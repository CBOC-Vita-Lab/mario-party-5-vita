#!/usr/bin/env bash
# Security unit tests of the network code: ./sec_unit.sh [outdir=/tmp/mp5sec] [test...]      tests: auth engine kick pair
# Light job (small files).  Each test fails on the code before the fix it belongs to.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; NET="$HERE/.."; OUT="${1:-/tmp/mp5sec}"; shift || true
V="$NET/vendor"; VL="$V/vlink"; VO="$VL/online"; mkdir -p "$OUT"
F="-DMP5NET_TESTHOOKS -std=c++17 -O2 -g -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined -fno-sanitize-recover=all -I$NET -I$V -I$VL -I$VO"
gcc -O2 -g -c "$VO/third_party/monocypher/monocypher.c" -o "$OUT/monocypher.o"
rc=0
for t in ${*:-auth engine kick pair}; do
  case $t in
  auth) g++ $F -DMP5_CODE_INLINE -o "$OUT/auth_unit" "$HERE/auth_unit.cpp" "$V/hdnet_auth.cpp" "$OUT/monocypher.o"; "$OUT/auth_unit" || rc=1 ;;
  engine) g++ $F -Wno-unused-function -I"$HERE" -o "$OUT/engine_unit" "$HERE/engine_unit.cpp" "$NET/mp5net_core.cpp"; "$OUT/engine_unit" || rc=1 ;;
  kick) g++ $F -w -I"$HERE" -o "$OUT/hub_kick_test" "$HERE/hub_kick_test.cpp" "$NET/mp5net_core.cpp"; "$OUT/hub_kick_test" || rc=1 ;;
  pair)
    O=""
    for f in "$NET/mp5net_core.cpp" "$NET/mp5net_hub.cpp" "$V"/hdnet_auth.cpp "$V"/hdnet_tx_udp.cpp "$V"/hdnet_tx_vlink.cpp "$V"/hdnet_port_log.cpp "$VL"/{vlink,vlink_udp,vlink_online,np_glue,np_https,np_https_sys,np_keyboard_host}.cpp \
      "$VO"/{np_net,np_hash,np_turn,np_stun,np_peer,np_online,np_fault,np_signal_fake,np_signal_http,np_http,np_http_plain,np_udp_posix,np_upnp,np_natpmp,np_crypto}.cpp "$HERE/mp5hub_stubs.cpp" "$HERE/online_pair_test.cpp"; do
      o="$OUT/p_$(basename "$f" .cpp).o"; O="$O $o"
      [ "$o" -nt "$f" ] && [ "${FORCE:-1}" = 0 ] || g++ $F -w -DMP5HUB_VLINK -c "$f" -o "$o"
    done
    g++ -fsanitize=address,undefined -o "$OUT/online_pair_test" $O "$OUT/monocypher.o" -lpthread
    ASAN_OPTIONS=detect_leaks=0 "$OUT/online_pair_test" 2>"$OUT/pair.err" || { tail -3 "$OUT/pair.err"; rc=1; }
    for m in pair roomkey shared short; do
      port=$((21000 + RANDOM % 8000)); python3 "$HERE/pair_service_fake.py" $port $m & srv=$!; sleep 0.7
      NO_PROXY=127.0.0.1 no_proxy=127.0.0.1 ASAN_OPTIONS=detect_leaks=0 "$OUT/online_pair_test" http $port $m 2>"$OUT/pair_$m.err" || { tail -3 "$OUT/pair_$m.err"; rc=1; }
      kill $srv; wait $srv 2>/dev/null || true
    done ;;
  esac
done
exit $rc
