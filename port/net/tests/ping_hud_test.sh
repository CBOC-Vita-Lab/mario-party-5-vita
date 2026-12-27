#!/usr/bin/env bash
# P12b/c: builds and runs the ping HUD + Online Settings test (light job), converts the frames to PNG.  usage: ping_hud_test.sh [outdir]
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; PORT="$HERE/../.."
OUT="${1:-/tmp/mp5_ping}"
mkdir -p "$OUT"
cc -std=gnu11 -O1 -g -Wall -Wextra -fsanitize=address,undefined -DMP5_NETSET_SVC -I"$PORT/net/ui" -I"$PORT/net" -I"$PORT/vita/src/ui" -I"$PORT/config" \
   "$HERE/ping_hud_test.c" "$PORT/net/ui/ping_hud.c" "$PORT/net/mp5net_settings.c" "$PORT/config/mp5_settings.c" -lm -o "$OUT/ping_hud_test"
"$OUT/ping_hud_test" "$OUT"
python3 -I -c "
from PIL import Image; import glob
for p in glob.glob('$OUT/ping_*.ppm'):
    Image.open(p).save(p[:-4] + '.png')"
