#!/bin/sh
# usage: mkshaders.sh [keys.dump] [OUTDIR]   keys.dump -> GXM shader source (glsl + translated Cg per key, manifest.tsv). Host only, no Vita, no libshacccg.
set -e
D=$(cd "$(dirname "$0")" && pwd); G=$D/../../gxm; V=$D/../../gx/vgx
IN=${1:-$D/keys.dump}; OUT=${2:-$D/source}
T=${TMPDIR:-/tmp}/mp5_dump2cg; mkdir -p "$T" "$OUT"
for f in "$G"/shaderc/preprocessor/preprocessor.cpp "$G"/shaderc/preprocessor/expression.cpp; do
  [ "$T/$(basename "$f").o" -nt "$f" ] || g++ -m32 -std=gnu++17 -w -O1 -fexceptions -I"$G" -I"$G"/shaderc -c "$f" -o "$T/$(basename "$f").o"
done
[ "$T/glsl_utils.o" -nt "$G/shaderc/glsl_utils.c" ] || gcc -m32 -w -O1 -I"$G" -I"$G"/shaderc -c "$G"/shaderc/glsl_utils.c -o "$T/glsl_utils.o"
g++ -m32 -std=gnu++17 -w -O1 -DMP5_GXM_HOST_STUB=1 -I"$G"/host_stub -I"$G" -I"$G"/shaderc -I"$V"/vgx/src -I"$V"/vgx/third_party -isystem "$V"/include "$D"/dump2cg.cpp "$T"/*.o -o "$T/dump2cg"
"$T/dump2cg" "$IN" "$OUT"
