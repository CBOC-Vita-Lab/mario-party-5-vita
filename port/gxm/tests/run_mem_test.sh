#!/bin/sh
# usage: run_mem_test.sh    the pool allocator with and without its size classes (host)
set -e
D=$(cd "$(dirname "$0")" && pwd)/..; G=$D/../gx/vgx; o=$(mktemp -d); trap 'rm -rf "$o"' EXIT
g++ -pthread -std=gnu++17 -w -O2 -DMP5_GXM_HOST_STUB=1 -I"$D"/host_stub -I"$D" -I"$G"/vgx/src -I"$G"/include -I"$G"/vgx/third_party "$D"/tests/mem_test.cpp "$D"/gxm_mem.cpp -o "$o/t"
"$o/t"; echo "MP5_GXM_MEMBINS=0:"; MP5_GXM_MEMBINS=0 "$o/t"
