#!/bin/sh
# Builds and runs the boot-UI host test, then converts the PPMs to PNGs under $OUT (default /tmp/mp5ui).  Usage: build_ui_host_test.sh [opening.bnr]
set -e
HERE=$(cd "$(dirname "$0")" && pwd); PORT=$HERE/../..; OUT=${OUT:-/tmp/mp5ui}; mkdir -p "$OUT"
U=$PORT/vita/src/ui
gcc -O1 -Wall -c "$U/boot.c" -o "$OUT/boot.o"
gcc -O1 -Wall -c "$U/boot_ctl.c" -o "$OUT/boot_ctl.o"
g++ -std=c++17 -O1 -I"$PORT/vita/src" -I"$PORT/gx/vgx/include" "$HERE/ui_host_test.cpp" "$OUT/boot.o" "$OUT/boot_ctl.o" -o "$OUT/ui_host_test" -lm
"$OUT/ui_host_test" "$OUT" "$@"
python3 -I - "$OUT" <<'PY'
import sys,glob; from PIL import Image
for p in glob.glob(sys.argv[1]+'/*.ppm'): Image.open(p).save(p[:-4]+'.png')
PY
