#!/bin/sh
# usage: run_shader_cache_test.sh    the card's shader cache file: dead file, full card, power loss, damage (host; the compiler and GXM parts are not linked)
set -e
D=$(cd "$(dirname "$0")" && pwd)/..; G=$D/../gx/vgx; o=$(mktemp -d); trap 'rm -rf "$o"' EXIT
g++ -pthread -std=gnu++17 -w -O1 -DMP5_GXM_HOST_STUB=1 -I"$D"/host_stub -I"$D" -I"$G"/vgx/src -I"$G"/include -I"$G"/vgx/third_party "$D"/tests/shader_cache_test.cpp \
    -Wl,--unresolved-symbols=ignore-all -no-pie -o "$o/t"
"$o/t"
