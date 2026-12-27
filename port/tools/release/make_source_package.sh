#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Builds the corresponding-source tarball for a Mario Party 5 Vita release (GPL/LGPL obligations): the port and the decomp sources, from git.
# Contains NO game data and no Nintendo assets: committed files only (git archive), minus build artefacts and game screenshots, then scanned.
#   usage: make_source_package.sh [out.tar.xz] [git-rev]      default out: /tmp/mp5-vita-source-<rev>.tar.xz, rev: HEAD
# Needs python3. Does not publish anything.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../.." && pwd)
rev=${2:-HEAD}; short=$(git -C "$root" rev-parse --short "$rev")
out=${1:-/tmp/mp5-vita-source-$short.tar.xz}
prefix=mp5-vita-source-$short
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
# excluded: build outputs and prebuilt objects (vitaGL out/), game screenshots (port/reports images show Nintendo art), disc images / extracted data by extension
EXC=(':(exclude)build' ':(exclude)port/third_party/vitagl/out'
     ':(exclude,glob)port/reports/**/*.png' ':(exclude,glob)port/reports/**/*.jpg' ':(exclude,glob)port/reports/**/*.jpeg'
     ':(exclude,glob)**/*.iso' ':(exclude,glob)**/*.gcm' ':(exclude,glob)**/*.dol' ':(exclude,glob)**/*.rel' ':(exclude,glob)**/*.rso'
     ':(exclude,glob)**/*.thp' ':(exclude,glob)**/*.hsf' ':(exclude,glob)**/*.tpl' ':(exclude,glob)**/*.szs' ':(exclude,glob)**/*.vpk' ':(exclude,glob)**/*.elf')
git -C "$root" archive --format=tar --prefix="$prefix/" "$rev" -- . "${EXC[@]}" > "$T/src.tar"
mkdir "$T/x"; tar -xf "$T/src.tar" -C "$T/x" 2>/dev/null   # extracted copy is only for the scan (symlinks become files there)
# hard checks
bad=$(cd "$T/x" && find . -type f \( -path '*/orig/*' ! -name .gitkeep -o -name '*.iso' -o -name '*.dol' -o -name '*.rel' -o -name '*.thp' \) | head)
[ -z "$bad" ] || { echo "make_source_package: game-data-like files in the archive:"; echo "$bad"; exit 1; }
# Nintendo data signatures (same windows as the release ELF check) over every file
python3 -I - "$T/x" "$root/port/vita/tools/release" <<'PY'
import os, sys
root, tools = sys.argv[1], sys.argv[2]
sys.path.insert(0, tools)
import check_release_elf as c
sigs = c.load_sigs(); n = hits = 0
for d, _, fs in os.walk(root):
    for f in fs:
        p = os.path.join(d, f)
        if os.path.islink(p): continue
        data = open(p, 'rb').read(); n += 1
        for off, name, boff in c.scan_blobs(data, sigs):
            print("make_source_package: Nintendo data '%s' in %s @0x%x" % (name, os.path.relpath(p, root), off)); hits += 1
print("make_source_package: scanned %d files, %d Nintendo-data hits" % (n, hits))
sys.exit(1 if hits else 0)
PY
# SOURCE_REV.txt is appended to the original archive (keeps symlinks as they are in git)
printf 'Source of this build: git %s\nBuilt from: %s\n' "$(git -C "$root" rev-parse "$rev")" "$(git -C "$root" describe --always --dirty "$rev" 2>/dev/null || echo "$short")" > "$T/SOURCE_REV.txt"
tar -C "$T" --transform "s,^SOURCE_REV.txt,$prefix/SOURCE_REV.txt," -rf "$T/src.tar" SOURCE_REV.txt
xz -6 -T1 < "$T/src.tar" > "$out"
echo "make_source_package: wrote $out ($(du -h "$out" | cut -f1), $(find "$T/x" -type f | wc -l) files)"
