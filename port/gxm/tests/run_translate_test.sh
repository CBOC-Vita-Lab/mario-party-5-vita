#!/bin/sh
# usage: run_translate_test.sh [shader.vs.glsl shader.fs.glsl ...]   (files containing ".fs" or "frag" in the name are fragment shaders)
set -e
D=$(cd "$(dirname "$0")" && pwd)/..
OUT=${TMPDIR:-/tmp}/mp5_translate_test
mkdir -p "$OUT"
for f in "$D"/shaderc/preprocessor/preprocessor.cpp "$D"/shaderc/preprocessor/expression.cpp; do
  g++ -m32 -std=gnu++17 -w -O1 -fexceptions -I"$D" -I"$D"/shaderc -c "$f" -o "$OUT/$(basename "$f").o"
done
gcc -m32 -w -O1 -I"$D" -I"$D"/shaderc -c "$D"/shaderc/glsl_utils.c -o "$OUT/glsl_utils.o"
g++ -m32 -std=gnu++17 -w -O1 -I"$D" -I"$D"/shaderc "$D"/tests/translate_test.cpp "$OUT"/*.o -o "$OUT/translate_test"
"$OUT/translate_test" "$@"
