#!/usr/bin/env bash
# Builds Galaxy's patched vitaGL for the MP5 Vita port -> port/third_party/vitagl/out/{lib,include}.
#   VITASDK=/usr/local/vitasdk VGL_UPSTREAM=/build/port-src/vgl312/vitagl ./build-vitagl-mp5.sh
# Phase A: patches 0001-0017 + gpu_timers.py + fbo_msaa.py on upstream; build-vitagl.sh adds its option patches; phase B (post-hook.sh): 0018-0052.
# Differs from Galaxy's tools/vitagl/build-release.sh only in that a patch that does not apply cleanly to the upstream base is
# SKIPPED (and listed in out/skipped.txt) instead of aborting: Galaxy's series was cut against a Dec-8 working tree, not 9bf3e3f.
set -uo pipefail
here=$(cd "$(dirname "$0")" && pwd)
export VITASDK=${VITASDK:-/usr/local/vitasdk}
export PATH=$VITASDK/bin:$PATH
upstream=${VGL_UPSTREAM:-/build/port-src/vgl312/vitagl}
base=9bf3e3f4e55efd1f4a191b179144f7f9a98cd925
libs=${VGL_LIBS:-$here/libs}
S=$VITASDK/arm-vita-eabi
rm -rf "$libs"; mkdir -p "$libs/lib" "$libs/include"
for a in libvitashark.a libSceShaccCgExt.a libmathneon.a libtaihen_stub.a libkubridge_stub.a libkubridge_stub_weak.a; do cp $S/lib/$a $libs/lib/; done
for h in vitashark.h math_neon.h shacccg_ext.h taihen.h kubridge.h; do cp $S/include/$h $libs/include/; done
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
git -C "$upstream" archive --format=tar $base | tar -x -C "$work"
rec=$here/recipe; mkdir -p "$rec"; : > "$rec/applied.txt"; : > "$rec/skipped.txt"
apply() {  # $1 patch
  local p=$1 t=$(mktemp)
  if grep -q '^--- a/src/' "$p"; then sed -E 's#^(---|\+\+\+) ([ab])/src/#\1 \2/source/#' "$p" > $t; else cp "$p" $t; fi
  if (cd "$work" && patch -p1 --dry-run -s < $t >/dev/null 2>&1); then (cd "$work" && patch -p1 -s --no-backup-if-mismatch < $t >/dev/null); echo "$(basename $p)" >> "$rec/applied.txt"
  elif (cd "$work" && patch -p1 -F3 --dry-run -s < $t >/dev/null 2>&1); then (cd "$work" && patch -p1 -F3 -s --no-backup-if-mismatch < $t >/dev/null); echo "$(basename $p) (fuzz)" >> "$rec/applied.txt"
  else echo "$(basename $p)" >> "$rec/skipped.txt"; fi
  rm -f $t
}
for p in "$here"/patches/00{01..17}-*.patch; do apply $p; done
python3 -I "$here/gpu_timers.py" "$work" || echo "gpu_timers.py failed" >> "$rec/skipped.txt"
python3 -I "$here/fbo_msaa.py" "$work" || echo "fbo_msaa.py failed" >> "$rec/skipped.txt"
options="DEPTH_HINT UNIFORM_PINGPONG ALIGNED_POOL GPU_TIMERS ANISO_SWITCH FBO_MSAA DEPTH_SAMPLE MASK_SKIP MASK_KEEP COLOR_LOAD_FROM DRAW_SPEEDHACK INDICES_SPEEDHACK SAMPLERS_SPEEDHACK GXM_STATE_CACHE HAVE_SCRATCH_MEMORY GXV_SHADER_CACHE_READER VP23_F16_FAST VP23_DS_LEAKFIX VP24_NATIVE_COLOR VP24_RT_LASTFRAME VP26_VALID_REGION VP26_SKIP_COLOR VP26_LOADFROM_INIT VP26_SURFACE_RETRY VP27_DISPLAY_MODE VP28_DIRECT_DISPLAY VP29_SLOW24 VP31_FINISH_NOSCENE ${VGL_EXTRA:-}"
VGL_POST_HOOK="$here/post-hook.sh" VGL_RECORD="$rec" VGL_SRC="$work/source" VGL_LIBS="$libs" OUT="$here/out" JOBS=${JOBS:-8} bash "$here/build-vitagl.sh" mp5 "$options"
