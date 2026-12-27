#!/bin/bash
# The whole host side of a new shader pack, in one command, repeatable after any change of the generator, its switches or what the game draws.
#   usage: harvest.sh [-o DIR] [-l "tour ..."] [FILE ...]
#   FILE   shader_cache.gxc from a console (merged into the pack) and console log.txt files (their pack-miss lines are compared)
#   DIR    work and result folder (default /tmp/mp5-harvest); tours already done there are kept while the sources are unchanged
#   HEAVY  if set, every build and tour is run through this wrapper (a shared machine's job lock)
# Writes: port/vita/shaderpack/keys.dump, keys.txt (the key list of every tour, with the other bone counts of each skinned shader)
#         DIR/keys/mp5_warm.txt (programs to patch per overlay; copy it over by hand: thousands of lines, its patcher memory never seen on a console)
#         DIR/mp5_gxp.pack (the checked-in pack plus the card caches) and prints what the console still has to compile.
# Console side: see README.md ("Console, one go").
set -e
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../.." && pwd)
out=/tmp/mp5-harvest; list=
while getopts "o:l:" o; do case $o in o) out=$OPTARG;; l) list=$OPTARG;; *) exit 64;; esac; done; shift $((OPTIND - 1))
mkdir -p "$out"
[ -f "$root/build/host32/build.ninja" ] || cmake -S "$root/port" -B "$root/build/host32" -G Ninja -DMP5_GX_BACKEND=null
$HEAVY ninja -C "$root/build/host32" -j2 mp5_host32 > "$out/build.log" 2>&1 || { tail -20 "$out/build.log"; exit 1; }
# texts depend on the program that wrote them: a new binary or new switches start the tours again
id=$( (sha256sum < "$root/build/host32/mp5_host32"; cat "$here/tour.sh" "$here/tours/"* ) | sha256sum | cut -c1-16)
[ "$(cat "$out/id" 2>/dev/null)" = "$id" ] || { rm -rf "$out/tour"; echo "$id" > "$out/id"; }
[ -n "$list" ] || list=$(grep -v '^#' "$here/tours/tours.list" | awk 'NF {print $1}')
todo=(); for t in $list; do [ -f "$out/tour/done/$t" ] || todo+=("$t"); done
# ten tours a job (one process at a time inside it): a tour takes seconds, a wait for the lock takes longer
for ((i = 0; i < ${#todo[@]}; i += 10)); do $HEAVY "$here/tour.sh" -o "$out/tour" -l "${todo[*]:i:10}" || true; done
missing=; for t in $list; do [ -f "$out/tour/done/$t" ] || missing="$missing $t"; done
python3 "$here/mkkeys.py" -o "$out/keys" "$out"/tour/dumps/*.dump > "$out/mkkeys.log"
python3 "$here/skinkeys.py" "$out/keys/keys.dump" -o "$out/keys/keys.all.dump"
cp "$out/keys/keys.all.dump" "$here/keys.dump"; cp "$out/keys/keys.txt" "$here/keys.txt"
caches=(); logs=()
for f in "$@"; do if [ "$(head -c4 "$f")" = MP5G ]; then caches+=("$f"); else logs+=("$f"); fi; done
python3 "$root/port/gxm/pack/mkpack.py" merge "$out/mp5_gxp.pack" "$here/mp5_gxp.pack" "${caches[@]}"
python3 "$root/port/tools/release/check_gxp_pack.py" "$out/mp5_gxp.pack" --texts "$here/keys.dump" | tail -15
python3 "$here/packcheck.py" "$here/keys.dump" "$out/mp5_gxp.pack" "${logs[@]}" | grep -v "not in the list:"
echo "tours not finished:${missing:- none}"
echo "tours that stopped early (their scene may be incomplete):"; awk -F'\t' '$2 != 0 {print "  " $1 " rc=" $2}' "$out/tour/summary.tsv" | sort -u
