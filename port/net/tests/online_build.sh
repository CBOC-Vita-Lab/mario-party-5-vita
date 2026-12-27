#!/usr/bin/env bash
# Builds the online test program: ./online_build.sh [outdir] [-m32]   (default outdir /tmp/mp5online_test)
# online_toy = the real engine + the hub with -DMP5HUB_VLINK -DMP5HUB_ONLINE + mp5svc + the vendored VLink / online transport (STUN, punch, TURN, np_http plain client).
# Light job (about 35 small files, no game code). Nothing of the existing tests is touched.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; NET="$HERE/.."; OUT="${1:-/tmp/mp5online_test}"; ARCH="${2:-}"
mkdir -p "$OUT"
V="$NET/vendor"; VL="$V/vlink"; VO="$VL/online"
INC="-I$NET -I$V -I$VL -I$VO"
CXXF="-DMP5NET_TESTHOOKS -std=c++17 -O2 -g -Wall -Wextra -Wno-unused-parameter -Wno-unused-result $ARCH $INC"
cc -O2 -g $ARCH -c "$VO/third_party/monocypher/monocypher.c" -o "$OUT/monocypher.o"
OBJS="$OUT/monocypher.o"
build() { # file extra-flags
  local f="$1"; shift
  local o="$OUT/$(basename "$f" .cpp).o"
  if [ ! -f "$o" ] || [ "$f" -nt "$o" ] || [ "${FORCE:-0}" = 1 ]; then c++ $CXXF "$@" -c "$f" -o "$o"; fi
  OBJS="$OBJS $o"
}
for f in "$NET/mp5net_core.cpp" "$V/hdnet_tx_udp.cpp" "$V/hdnet_auth.cpp" "$VO/np_crypto.cpp"; do build "$f"; done
for f in "$V/hdnet_tx_vlink.cpp" "$V/hdnet_port_log.cpp" "$VL/vlink.cpp" "$VL/vlink_udp.cpp" "$VL/vlink_online.cpp" "$VL/np_glue.cpp" "$VL/np_https.cpp" "$VL/np_https_sys.cpp" "$VL/np_keyboard_host.cpp" \
  "$VO/np_net.cpp" "$VO/np_hash.cpp" "$VO/np_turn.cpp" "$VO/np_stun.cpp" "$VO/np_peer.cpp" "$VO/np_online.cpp" "$VO/np_fault.cpp" "$VO/np_signal_fake.cpp" "$VO/np_signal_http.cpp" \
  "$VO/np_http.cpp" "$VO/np_http_plain.cpp" "$VO/np_udp_posix.cpp" "$VO/np_upnp.cpp" "$VO/np_natpmp.cpp"; do build "$f" -DMP5HUB_VLINK -w; done
# hub + service client + test program (always rebuilt: they are the files under test)
c++ $CXXF -DMP5HUB_VLINK -DMP5HUB_ONLINE -c "$NET/mp5net_hub.cpp" -o "$OUT/mp5net_hub_online.o"
c++ $CXXF -c "$NET/mp5svc.cpp" -o "$OUT/mp5svc.o"
c++ $CXXF -c "$HERE/online_toy.cpp" -o "$OUT/online_toy.o"
c++ $CXXF -c "$HERE/mp5hub_stubs.cpp" -o "$OUT/mp5hub_stubs.o"
c++ $ARCH -o "$OUT/online_toy" $OBJS "$OUT/mp5net_hub_online.o" "$OUT/mp5svc.o" "$OUT/online_toy.o" "$OUT/mp5hub_stubs.o" -lpthread
echo "built $OUT/online_toy"
