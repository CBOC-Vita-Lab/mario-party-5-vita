#!/usr/bin/env bash
# M2-3: builds and runs the stall overlay test (light job), converts the frames to PNG.  usage: stall_overlay_test.sh [outdir] [background.png]
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; PORT="$HERE/../.."
OUT="${1:-/tmp/mp5_stall}"; BG="${2:-/tmp/mphub/shots/h01_modeselect_hint.png}"
mkdir -p "$OUT"
if [ -f "$BG" ]; then python3 -I -c "
from PIL import Image; import sys
Image.open('$BG').convert('RGB').resize((960,544)).save('$OUT/bg.ppm')"
else python3 -I -c "
from PIL import Image   # no background picture (a screenshot that is not kept in the repo): a plain grey one
Image.new('RGB',(960,544),(70,90,120)).save('$OUT/bg.ppm')"; fi
cc -std=c11 -O1 -g -Wall -Wextra -fsanitize=address,undefined -I"$PORT/net/ui" -I"$PORT/vita/src/ui" -I"$PORT/config" \
   "$HERE/stall_overlay_test.c" "$PORT/net/ui/stall_overlay.c" "$PORT/vita/src/ui/controls_layout.c" -lm -o "$OUT/stall_overlay_test"
"$OUT/stall_overlay_test" "$OUT/bg.ppm" "$OUT"
python3 -I -c "
from PIL import Image; import glob
for p in glob.glob('$OUT/stall_*.ppm'):
    Image.open(p).save(p[:-4] + '.png')"
