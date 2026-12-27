#!/usr/bin/env bash
# $1 = prepared vitaGL source copy (flat). Applies Galaxy patches 0018..0052 in numeric order on top of it; a patch that does not apply is skipped and listed.
here=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
src=$1; rec=${VGL_RECORD:-$here/recipe}
T=$(mktemp -d); mkdir "$T/source"; cp -a "$src/." "$T/source/"   # GNU patch will not go through a symlink
for p in $(ls "$here"/patches/*.patch "$here"/patches-post/*.patch | awk -F/ '{print $NF" "$0}' | sort | awk '{print $2}'); do
  n=$(basename $p); num=${n%%-*}; [ "$num" -ge 18 ] || continue
  t=$(mktemp); if grep -q '^--- a/src/' "$p"; then sed -E 's#^(---|\+\+\+) ([ab])/src/#\1 \2/source/#' "$p" > $t; else cp "$p" $t; fi
  if (cd $T && patch -p1 --dry-run -s < $t >/dev/null 2>&1); then (cd $T && patch -p1 -s --no-backup-if-mismatch < $t >/dev/null); echo "$n" >> "$rec/applied.txt"
  elif (cd $T && patch -p1 -F3 --dry-run -s < $t >/dev/null 2>&1); then (cd $T && patch -p1 -F3 -s --no-backup-if-mismatch < $t >/dev/null); echo "$n (fuzz)" >> "$rec/applied.txt"
  else echo "$n" >> "$rec/skipped.txt"; fi
  rm -f $t
done
cp -a "$T/source/." "$src/"   # patched files back over the originals (patches only add or change files)
