#!/bin/sh
# port/vita/shaderpack/skinkeys.py writes the same texts as the generator (vgx_shadergen.cpp), for a few hundred vertex keys and under several switches.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd); out=${1:-/tmp/skinkeys}; mkdir -p "$out"
v=$root/port/gx/vgx
cat > "$out/t.cpp" <<'C'
#include "vgx_shadergen.h"
#include <cstdio>
using namespace vgx;
static unsigned r = 7; static unsigned rnd() { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return r; }
static void put(const VsKey& k0, int pv) { VsKey k = k0; k.perVtxPos = pv; ShaderSource s; GenerateVertexShader(k, s); std::printf("@@ %d\n%s", pv, s.text.c_str()); }
int main() {
    for (int n = 0; n < 300; ++n) {
        VsKey k; k.numTexGens = rnd() % 4; k.numChans = rnd() % 2;
        VsKey::Chan c; c.enable = rnd() % 2; c.matSrcVtx = rnd() % 2; c.diffuse = rnd() % 3; c.attn = rnd() % 3; c.lightMask = rnd() % 8;
        k.chan[0] = c; k.chan[2] = c;
        for (int i = 0; i < k.numTexGens; ++i) { unsigned s = rnd() % 4; k.tg[i].src = s == 0 ? 0 : s == 1 ? 1 : 5; k.tg[i].proj = rnd() % 2; k.tg[i].inputAbc1 = s < 2 ? rnd() % 2 : 0; }
        for (int pv : {0, 9, 10, 11, 12, 13, 14}) put(k, pv);
    }
}
C
f="-I$v/vgx/src -I$v/vgx/third_party -isystem $v/include -O1 -std=gnu++20 -w"
g++ $f -c "$v/vgx/src/vgx_shadergen.cpp" -o "$out/sg.o"
g++ $f "$out/t.cpp" "$out/sg.o" -o "$out/t"
for sw in "A=1" "GXV_VS_LTSKIP=1 GXV_VS_TRIM=1 GXV_LTMERGE=1 GXV_FS_PROJ=1 GXV_TEXVEC2=1"; do
    env $sw "$out/t" > "$out/texts"
    python3 -I - "$root/port/vita/shaderpack" "$out/texts" <<'P'
import sys, re
sys.path.insert(0, sys.argv[1])
import skinkeys as s
d = open(sys.argv[2]).read().split("@@ ")[1:]
bad = n = 0
for i in range(0, len(d), 7):
    t = [x.split("\n", 1)[1] for x in d[i:i + 7]]
    want = set(t[1:])
    a = s.from_plain(t[0])
    for got in (s.siblings(t[1]), s.siblings(t[4]), s.siblings(a) if a else ["none"]):
        n += 1
        if set(got) != want:
            bad += 1
            if bad == 1: print(t[0], "WANT", t[1], "GOT", got[0])
print(f"{n} comparisons, {bad} differ")
sys.exit(bad != 0)
P
done
