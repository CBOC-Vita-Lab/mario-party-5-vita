#!/usr/bin/env bash
# Builds the M5-3 fuzz harnesses (host, gcc, ASan+UBSan, edge coverage on the engine's own files): ./fuzz_build.sh [outdir=/tmp/mp5fuzz] [targets=core hub svc auth json http]
# Light job (a few small files). clang's libFuzzer is not installed here, so the harnesses carry their own mutation driver (fuzz_common.h).
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; NET="$HERE/.."; OUT="${1:-/tmp/mp5fuzz}"; shift || true
TARGETS="${*:-core hub svc auth json http}"
mkdir -p "$OUT"
V="$NET/vendor"; VL="$V/vlink"; VO="$VL/online"
INC="-I$NET -I$V -I$VL -I$VO -I$HERE"
SAN="-fsanitize=address,undefined,float-cast-overflow -fno-sanitize-recover=all -fno-omit-frame-pointer -fno-pie"
COV="-fsanitize-coverage=trace-pc"
CXXF="-std=c++17 -O1 -g -Wall -Wextra -Wno-unused-parameter -Wno-unused-function -Wno-misleading-indentation $SAN $INC -DMP5NET_TESTHOOKS"
CC=${CXX:-g++}
mono() { gcc -O1 -g $SAN $COV -w -c "$VO/third_party/monocypher/monocypher.c" -o "$OUT/monocypher.o"; }
cxx() { local src="$1" obj="$2"; shift 2; $CC $CXXF "$@" -c "$src" -o "$obj"; }
for t in $TARGETS; do
  case "$t" in
  core)
    cxx "$NET/mp5net_core.cpp" "$OUT/core_eng.o" $COV
    cxx "$HERE/fuzz_core.cpp" "$OUT/fuzz_core.o"
    $CC $SAN -no-pie -o "$OUT/fuzz_core" "$OUT/fuzz_core.o" "$OUT/core_eng.o"
    ;;
  hub)
    cxx "$NET/mp5net_core.cpp" "$OUT/core_eng.o" $COV
    cxx "$NET/mp5net_hub.cpp" "$OUT/hub_eng.o" $COV
    cxx "$HERE/fuzz_hub.cpp" "$OUT/fuzz_hub.o"
    $CC $SAN -no-pie -o "$OUT/fuzz_hub" "$OUT/fuzz_hub.o" "$OUT/hub_eng.o" "$OUT/core_eng.o"
    ;;
  auth)
    mono
    cxx "$V/hdnet_auth.cpp" "$OUT/auth_eng.o" $COV -DMP5_CODE_BLOCKS=8 -DMP5_CODE_INLINE
    cxx "$HERE/fuzz_auth.cpp" "$OUT/fuzz_auth.o"
    $CC $SAN -no-pie -o "$OUT/fuzz_auth" "$OUT/fuzz_auth.o" "$OUT/auth_eng.o" "$OUT/monocypher.o"
    ;;
  svc)
    cxx "$NET/mp5svc.cpp" "$OUT/svc_eng.o" $COV
    cxx "$HERE/fuzz_svc.cpp" "$OUT/fuzz_svc.o"
    $CC $SAN -no-pie -o "$OUT/fuzz_svc" "$OUT/fuzz_svc.o" "$OUT/svc_eng.o"
    ;;
  http)
    awk '/^enum BodyMode/{p=1} /^\/\/ Sends the request and reads the answer/{p=0} p' "$VL/np_https.cpp" > "$OUT/np_https_parse.inc"
    grep -q "int ParseHead" "$OUT/np_https_parse.inc" && grep -q "int Feed" "$OUT/np_https_parse.inc"
    cxx "$HERE/fuzz_http_eng.cpp" "$OUT/http_eng.o" $COV -I"$OUT"
    cxx "$HERE/fuzz_http.cpp" "$OUT/fuzz_http.o"
    $CC $SAN -no-pie -o "$OUT/fuzz_http" "$OUT/fuzz_http.o" "$OUT/http_eng.o" -lpthread
    ;;
  json)
    cxx "$HERE/fuzz_json_eng.cpp" "$OUT/json_eng.o" $COV
    cxx "$HERE/fuzz_json.cpp" "$OUT/fuzz_json.o"
    $CC $SAN -no-pie -o "$OUT/fuzz_json" "$OUT/fuzz_json.o" "$OUT/json_eng.o"
    ;;
  esac
  echo "built $OUT/fuzz_$t"
done
