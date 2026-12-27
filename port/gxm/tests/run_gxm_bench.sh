#!/bin/sh
# usage: run_gxm_bench.sh            digests with each switch off (all must match) and, with valgrind, instructions in Execute per picture
# Host replay of the GXM back end (tests/gxm_bench.cpp). x86 instruction counts are relative only.
set -e
D=$(cd "$(dirname "$0")" && pwd)/..
G=$D/../gx/vgx
OUT=${TMPDIR:-/tmp}/mp5_gxm_bench
mkdir -p "$OUT"
g++ -pthread -std=gnu++17 -w -O2 -g -DMP5_GXM_HOST_STUB=1 -I"$D"/host_stub -I"$D" -I"$G"/vgx/src -I"$G"/include -I"$G"/vgx/third_party \
    "$D"/tests/gxm_bench.cpp "$D"/gxm_mem.cpp "$D"/gxm_core.cpp "$D"/gxm_draw.cpp "$D"/gxm_tex.cpp "$D"/gxm_efb.cpp "$D"/gxm_perf.cpp \
    "$D"/vgx_backend_gxm.cpp -o "$OUT/gxm_bench"
SWITCHES="MP5_GXM_MERGE_REBASE MP5_GXM_STANDIN_MEMO MP5_GXM_COPY_NOCLEAR MP5_GXM_CPU_SPLIT MP5_GXM_PRECOMP"
echo "defaults:              $("$OUT/gxm_bench" 20)"
for s in $SWITCHES; do echo "$s=0: $(env $s=0 "$OUT/gxm_bench" 20)"; done
echo "vertices by content:   $(BENCH_VERTS=1 "$OUT/gxm_bench" 20)"
echo "same, MP5_GXM_ARENA=1: $(BENCH_VERTS=1 MP5_GXM_ARENA=1 "$OUT/gxm_bench" 20)"
echo "same, MP5_GXM_PARCOPY=1: $(BENCH_VERTS=1 MP5_GXM_PARCOPY=1 "$OUT/gxm_bench" 20)"
echo "$(BENCH_CONTRACT=1 "$OUT/gxm_bench" 64)"
echo "MP5_GXM_ARENA=1 $(MP5_GXM_ARENA=1 BENCH_CONTRACT=1 "$OUT/gxm_bench" 64)"
rm -rf "$OUT/warm"; mkdir -p "$OUT/warm"
for v in 0 1 2 3 4 5 6 7; do for f in $(seq 0 59); do [ $((f % 8)) = $((v)) ] && for s in w01dll m501dll; do printf "%s %x %x 9 c00\n" $s $((1000 + v)) $((2000 + f)); done; done; done > "$OUT/warm/mp5_warm.txt"
echo "warm list, first run:";  BENCH_WARM="$OUT/warm" "$OUT/gxm_bench"
echo "warm list, second run:"; BENCH_WARM="$OUT/warm" "$OUT/gxm_bench"
command -v valgrind >/dev/null || exit 0
count() { env BENCH_HASH=0 "$@" valgrind --tool=callgrind --callgrind-out-file="$OUT/cg" --collect-atstart=no --toggle-collect='vgx::backend::Execute*' "$OUT/gxm_bench" 200 2>&1 | awk '/Collected :/ {print $4}'; }
echo "instructions inside Execute, 201 executions (1 set-up + 200 pictures):"
echo "defaults: $(count)"
for s in MP5_GXM_MERGE_REBASE MP5_GXM_STANDIN_MEMO; do echo "$s=0: $(count $s=0)"; done
