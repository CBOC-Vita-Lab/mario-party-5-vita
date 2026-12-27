#!/bin/bash
# Scripted host tours that harvest every shader text the game asks for (GXV_SHADER_DUMP: the texts, .scenes, .warm), one process per tour.
#   usage: tour.sh [-e EXE] [-o OUTDIR] [-l "tour tour ..."]       (default: every tour of tours/tours.list; OUTDIR default /tmp/tk_shaderpack)
#   EXE is the null-back-end host build (build/host32/mp5_host32): no GL library and no rasteriser, only the renderer's front end, which is
#   what writes the shader texts. The texts are the console's only under the console's switches: this script takes kGxmShaderCuts from
#   port/vita/src/vgx_host_vita_mp5.cpp and adds what the GXM back end answers about itself (GXV_VITA..GXV_LA88). Do not harvest with defaults:
#   the console refuses such a list (profile word). Add other switches with HARVEST_ENV="NAME=value ...".
#   A tour that has its dump already is skipped (delete OUTDIR/done/<tour> to run it again); each tour appends to OUTDIR/summary.tsv.
#   Afterwards: mkkeys.py -o . OUTDIR/dumps/*.dump
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../.." && pwd)
exe=$root/build/host32/mp5_host32; out=/tmp/tk_shaderpack; list=
while getopts "e:o:l:" o; do case $o in e) exe=$OPTARG;; o) out=$OPTARG;; l) list=$OPTARG;; *) exit 64;; esac; done
[ -x "$exe" ] || { echo "no exe $exe"; exit 66; }
# The console's order of setenv(..., 0), where the first value wins: kGxmShaderCuts2, kGxmShaderCuts (vgx_host_vita_mp5.cpp), then kGxm (gx_glue.cpp, set only
# when the GXM back end is up, so not on this host: without its GXV_ATOC=0 the profile word differs and the console refuses the list).  In `env` the later
# word wins, so they are read in the reverse order.
table() {   # <file> <table name>
  awk -v t="$2[][2]" 'index($0, t) {on=1} on {print} on && /};/ {exit}' "$root/$1" | grep -o '{"GXV_[A-Z0-9_]*", "[^"]*"}' | sed 's/{"\([^"]*\)", "\([^"]*\)"}/\1=\2/'
}
h=port/vita/src/vgx_host_vita_mp5.cpp
cuts=$(echo $(table port/gx/sdk-gx/port/gx_glue.cpp kGxm) $(table $h kGxmShaderCuts) $(table $h kGxmShaderCuts2))
[ -n "${cuts// /}" ] || { echo "kGxmShaderCuts not found"; exit 65; }
vita="$cuts GXV_HRW=0 GXV_HUD_NATIVE=0 GXV_DIRECT_DISPLAY=0 GXV_VITA=1 GXV_MIPGEN=0 GXV_MIPCLAMP=1 GXV_LA88=2"
mkdir -p "$out/dumps" "$out/logs" "$out/save" "$out/done"
DISC=${MP5_DISC:-/build/mp5-disc}
grep -v '^#' "$here/tours/tours.list" | while read -r name pad envs; do
  [ -n "$name" ] || continue
  if [ -n "$list" ]; then case " $list " in *" $name "*) ;; *) continue;; esac; fi
  [ -f "$out/done/$name" ] && continue
  dump=$out/dumps/$name.dump; rm -f "$dump" "$dump.scenes" "$dump.warm"; rm -rf "$out/save/$name"; mkdir -p "$out/save/$name"
  t0=$(date +%s)
  env $vita ${HARVEST_ENV} $envs MP5_DISC=$DISC MP5_GX=slim MP5_HOST_PRESENT=1 GXV_SHADER_DUMP=$dump MP5_PAD_STRICT=1 MP5_PAD_QUIT_AT_END=1 \
      timeout ${TOUR_TIMEOUT:-1800} "$exe" --frames ${TOUR_FRAMES:-40000} --pad-script "$here/$pad" --verbose --render 960x544 --save-dir "$out/save/$name" < /dev/null > "$out/logs/$name.log" 2>&1
  rc=$?; t1=$(date +%s)
  n=$( [ -f "$dump.scenes" ] && wc -l < "$dump.scenes" || echo 0 )
  printf "%s\t%s\t%s\t%s\n" "$name" "$rc" "$((t1-t0))" "$n" >> "$out/summary.tsv"
  echo "tour $name: rc=$rc $((t1-t0))s texts=$n"
  # a tour cut off by the time limit has not seen its scene: not done, it runs again next time (raise TOUR_TIMEOUT on a busy machine)
  if [ $rc = 124 ]; then echo "tour $name: cut off after ${TOUR_TIMEOUT:-1800} s, NOT marked done"; else touch "$out/done/$name"; fi
done
