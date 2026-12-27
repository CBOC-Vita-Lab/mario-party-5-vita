#!/bin/bash
# usage: ws2_run.sh <mgIndex> <outdir> [extra env...]
idx=$1; out=$2; shift 2
rm -rf $out; mkdir -p $out/shots $out/save
cd /build/mp5-port
/build/mptools/heavy.sh env "$@" MP5_DISC=/build/mp5-disc GXV_LA88=0 MP5_GX=slim MP5_HOST_PRESENT=1 MP5_WS_LOG=1 MP5_TEST_MG_DIRECT=$idx MP5_PAD_STRICT=1 MP5_PAD_QUIT_AT_END=1 MP5_TEST_TURNS=2 \
  timeout 1500 ${EXE:-/tmp/ws2/exe} --frames 60000 --render 960x544 --pad-script ${PAD:-/build/mp5-port/port/tests/ws2_mg.pad} --verbose --shots $out/shots --save-dir $out/save > $out/run.log 2>&1
echo rc=$?
