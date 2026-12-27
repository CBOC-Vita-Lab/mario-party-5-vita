#!/usr/bin/env bash
# Game files against data from other consoles, with index checks (UBSan) and 32 bit like the console: window_codes_test.c (the message window) and blob_test.c
# (board data).  The game file is compiled into its test, everything else is a stub.  Light job.  window_codes_test.sh [outdir]
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; P="$HERE/../.."; R="$P/.."; OUT="${1:-/tmp/mp5window_codes}"; mkdir -p "$OUT"
rc=0
build() { # name, more sources
  local n=$1; shift
  gcc -m32 -std=gnu11 -O1 -g -w -funsigned-char -fno-strict-aliasing -fwrapv -fpermissive -fno-pie -no-pie -fsanitize=bounds,address -fno-sanitize-recover=all \
    -DBYTESWAPPING=1 -DGXSetArray=port_GXSetArray -DMTX_USE_C=1 -DMUSY_TARGET=MUSY_TARGET_PC -DTARGET_HOST=1 -DTARGET_PC=1 -DVERSION=0 \
    -I"$P/third_party/musyx/include" -I"$P/audio" -I"$P/include" -I"$P/config" -I"$P/vita/src/ui" -I"$P/net/ui" -I"$P/third_party" -I"$R/src" ${CASEFIX:+-I"$CASEFIX"} \
    -include "$P/include/port/pc_compat.h" -idirafter "$R/include" -include "$P/include/port/kr/dol.h" \
    -o "$OUT/$n" "$HERE/$n.c" "$@" -Wl,--unresolved-symbols=ignore-all
  ASAN_OPTIONS=detect_leaks=0 "$OUT/$n" || rc=1
}
build window_codes_test "$P/config/mp5_msgfix.c"
build blob_test "$R/src/game/mgdata.c"
exit $rc
