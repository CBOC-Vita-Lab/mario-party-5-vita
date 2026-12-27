#!/usr/bin/env bash
# Builds the hub test program: ./build_hub.sh [outdir] [-m32]  (default outdir /tmp/mp5hub_test)
# Two programs: mp5hub_toy_udp (plain UDP link only) and mp5hub_toy_vlink (+ the vendored VLink stack: Same Wi-Fi over its desktop UDP backend).
# Light job (a few small files). Does not touch the existing build.sh / mp5net_toy.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; NET="$HERE/.."; OUT="${1:-/tmp/mp5hub_test}"; ARCH="${2:-}"
mkdir -p "$OUT"
V="$NET/vendor"; VL="$V/vlink"; VO="$VL/online"
INC="-I$NET -I$V -I$VL -I$VO"
CXXF="-DMP5NET_TESTHOOKS -std=c++17 -O2 -g -Wall -Wextra -Wno-unused-parameter $ARCH $INC"
cc -O2 -g $ARCH -c "$VO/third_party/monocypher/monocypher.c" -o "$OUT/monocypher.o"
cc_one() { c++ $CXXF "${@:2}" -c "$1" -o "$OUT/$(basename "$1" .cpp)$EXT.o"; }
EXT=""
for f in "$NET/mp5net_core.cpp" "$V/hdnet_tx_udp.cpp" "$V/hdnet_auth.cpp" "$VO/np_crypto.cpp"; do cc_one "$f"; done
# udp-only hub
c++ $CXXF -c "$NET/mp5net_hub.cpp" -o "$OUT/mp5net_hub_udp.o"
c++ $CXXF -c "$HERE/mp5hub_toy.cpp" -o "$OUT/mp5hub_toy.o"
c++ $ARCH -o "$OUT/mp5hub_toy_udp" "$OUT"/mp5net_core.o "$OUT"/hdnet_tx_udp.o "$OUT"/hdnet_auth.o "$OUT"/np_crypto.o "$OUT"/mp5net_hub_udp.o "$OUT"/mp5hub_toy.o "$OUT"/monocypher.o
c++ $CXXF -c "$HERE/mp5hub_unit.cpp" -o "$OUT/mp5hub_unit.o"
c++ $ARCH -o "$OUT/mp5hub_unit" "$OUT"/mp5net_core.o "$OUT"/hdnet_tx_udp.o "$OUT"/hdnet_auth.o "$OUT"/np_crypto.o "$OUT"/mp5net_hub_udp.o "$OUT"/mp5hub_unit.o "$OUT"/monocypher.o
echo "built $OUT/mp5hub_toy_udp, $OUT/mp5hub_unit"
[ "${NOVLINK:-0}" = 1 ] && exit 0
# vlink hub: the desktop VLink stack as Melee's host build lists it (no ad hoc radio, plain-HTTP client, POSIX UDP)
VF="$CXXF -DMP5HUB_VLINK"
VSRC="$V/hdnet_tx_vlink.cpp $V/hdnet_port_log.cpp $VL/vlink.cpp $VL/vlink_udp.cpp $VL/vlink_online.cpp $VL/np_glue.cpp $VL/np_https.cpp $VL/np_https_sys.cpp $VL/np_keyboard_host.cpp \
 $VO/np_net.cpp $VO/np_hash.cpp $VO/np_turn.cpp $VO/np_stun.cpp $VO/np_peer.cpp $VO/np_online.cpp $VO/np_fault.cpp $VO/np_signal_fake.cpp $VO/np_signal_http.cpp \
 $VO/np_http.cpp $VO/np_http_plain.cpp $VO/np_udp_posix.cpp $VO/np_upnp.cpp $VO/np_natpmp.cpp"
OBJS=""
for f in $VSRC; do o="$OUT/vl_$(basename "$f" .cpp).o"; c++ $VF -Wno-error -w -c "$f" -o "$o"; OBJS="$OBJS $o"; done
c++ $VF -c "$NET/mp5net_hub.cpp" -o "$OUT/mp5net_hub_vlink.o"
c++ $CXXF -c "$HERE/mp5hub_stubs.cpp" -o "$OUT/mp5hub_stubs.o"
c++ $ARCH -o "$OUT/mp5hub_toy_vlink" "$OUT"/mp5net_core.o "$OUT"/hdnet_tx_udp.o "$OUT"/hdnet_auth.o "$OUT"/np_crypto.o "$OUT"/mp5net_hub_vlink.o "$OUT"/mp5hub_toy.o "$OUT"/mp5hub_stubs.o "$OUT"/monocypher.o $OBJS -lpthread
echo "built $OUT/mp5hub_toy_vlink"
