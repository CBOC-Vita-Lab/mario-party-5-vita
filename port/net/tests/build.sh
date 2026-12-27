#!/usr/bin/env bash
# Builds the toy-game test program against the REAL engine: ./build.sh [outdir] [-m32]   (default outdir /tmp/mp5net_test, native)
# Light job (5 small files): no heavy.sh needed. The vendored UDP transport, the datagram auth and monocypher are compiled as shipped.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; NET="$HERE/.."; OUT="${1:-/tmp/mp5net_test}"; ARCH="${2:-}"
mkdir -p "$OUT"
V="$NET/vendor"
INC="-I$NET -I$V -I$V/vlink -I$V/vlink/online"
CXXF="-DMP5NET_TESTHOOKS -std=c++17 -O2 -g -Wall -Wextra -Wno-unused-parameter $ARCH $INC"
cc -O2 -g $ARCH -c "$V/vlink/online/third_party/monocypher/monocypher.c" -o "$OUT/monocypher.o"
for f in "$NET/mp5net_core.cpp" "$V/hdnet_tx_udp.cpp" "$V/hdnet_auth.cpp" "$V/vlink/online/np_crypto.cpp" "$HERE/mp5net_toy.cpp"; do
  c++ $CXXF -c "$f" -o "$OUT/$(basename "$f" .cpp).o"
done
c++ $ARCH -o "$OUT/mp5net_toy" "$OUT"/mp5net_core.o "$OUT"/hdnet_tx_udp.o "$OUT"/hdnet_auth.o "$OUT"/np_crypto.o "$OUT"/mp5net_toy.o "$OUT"/monocypher.o
echo "built $OUT/mp5net_toy"
