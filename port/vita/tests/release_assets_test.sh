#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Host test of tools/release/make_release_assets.sh on a small made-up tree and VPK.  Needs git and python3.  Run from anywhere.
set -e
H=$(cd "$(dirname "$0")" && pwd); ROOT=$(cd "$H/../../.." && pwd); A=$ROOT/port/vita/tools/release/make_release_assets.sh
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
export GIT_CONFIG_GLOBAL=/dev/null GIT_CONFIG_NOSYSTEM=1 LC_ALL=C
fail=0
# a tree with the real guides (placeholder filled), one public commit
mkdir -p "$T/tree/port/vita"; cd "$ROOT"
cp ./*.md START-HERE.txt LICENSE "$T/tree/"; cp -R docs licenses store "$T/tree/"; cp -R port/vita/livearea "$T/tree/port/vita/"
python3 -I - "$T/tree" <<'PY'
import os, sys
for d, _, fs in os.walk(sys.argv[1]):
    for f in fs:
        p = os.path.join(d, f); s = open(p, "rb").read()
        if b"PERF_TBD" in s or b"@@MEASURE@@" in s: open(p, "wb").write(s.replace(b"PERF_TBD", b"made-up text").replace(b"@@MEASURE@@", b"made-up text"))
PY
commit() { git -C "$T/tree" add -A && git -C "$T/tree" -c user.name=CBOC-Vita -c user.email="$1" commit -q --allow-empty -m test; }
git init -q --template= "$T/tree"; PUB=344212538+CBOC-Vita@users.noreply.github.com; commit $PUB
# a VPK: the tree's guides, the generic art, a made-up eboot and param.sfo
mkvpk() { python3 -I - "$ROOT" "$T/tree" "$1" "$2" "$3" <<'PY'
import re, struct, sys, zipfile
root, tree, dest, app_ver, extra = sys.argv[1:]
keys, vals, table = b"", b"", b""
for k, v in (("APP_VER", app_ver), ("TITLE_ID", "MP5V00001")):
    v = v.encode() + b"\0"; pad = v + b"\0" * (-len(v) % 4)
    table += struct.pack("<HHIII", len(keys), 0x0204, len(v), len(pad), len(vals)); keys += k.encode() + b"\0"; vals += pad
keys += b"\0" * (-len(keys) % 4); ko = 20 + len(table)
z = zipfile.ZipFile(dest, "w")
z.writestr("sce_sys/param.sfo", struct.pack("<4sIIII", b"\0PSF", 0x101, ko, ko + len(keys), 2) + table + keys + vals)
z.writestr("eboot.bin", b"made-up")
cm = open(root + "/port/cmake/vita.cmake", encoding="utf-8").read()
for src, dst in re.findall(r"FILE \$\{MP5_ROOT\}/(\S+) (docs/[^\s)]+)", cm):
    z.writestr(dst, open(tree + "/" + src, "rb").read() + (extra.encode() if dst == "docs/INSTALL.md" else b""))
for p in ("icon0.png", "pic0.png", "livearea/contents/bg0.png", "livearea/contents/startup.png", "livearea/contents/template.xml"):
    z.write(root + "/port/vita/livearea/sce_sys/" + p, "sce_sys/" + p)
PY
}
ok() { if "$@" > "$T/log" 2>&1; then echo "$what: PASS"; else echo "$what: FAIL"; cat "$T/log"; fail=1; fi; }
no() { if "$@" > "$T/log" 2>&1; then echo "$what: FAIL (accepted)"; fail=1; else echo "$what: PASS (refused)"; fi; [ ! -e "$T/bad" ] || { echo "$what: FAIL (output left behind)"; fail=1; }; }
mkvpk "$T/ok.vpk" 01.00 ""; mkvpk "$T/ver.vpk" 01.01 ""; mkvpk "$T/doc.vpk" 01.00 changed
what="release files"; ok bash "$A" "$T/tree" "$T/ok.vpk" "$T/out"
what="release files: names"; ok test "$(ls "$T/out" | tr '\n' ' ')" = "Mario-Party-5-Vita-install.zip Mario-Party-5-Vita.vpk SHA256SUMS cboc-release.json "
what="release files: checksums"; ok python3 -I "$ROOT/port/vita/tools/release/check-files.py" --directory "$T/out"
mkdir "$T/x"; (cd "$T/x" && python3 -I -m zipfile -e "$T/out/Mario-Party-5-Vita-install.zip" .)
what="install ZIP: checksums"; ok python3 -I "$T/x/tools/check-files.py"
what="install ZIP: links"; ok python3 -I "$ROOT/port/vita/tools/release/check_links.py" --no-vpk "$T/x"
what="same input, same files"; bash "$A" "$T/tree" "$T/ok.vpk" "$T/out2" >/dev/null; ok cmp "$T/out/SHA256SUMS" "$T/out2/SHA256SUMS"
what="another version"; no bash "$A" "$T/tree" "$T/ver.vpk" "$T/bad"
what="other guides in the VPK"; no bash "$A" "$T/tree" "$T/doc.vpk" "$T/bad"
what="output inside the tree"; no bash "$A" "$T/tree" "$T/ok.vpk" "$T/tree/bad"
echo x >> "$T/tree/README.md"; what="changed tree"; no bash "$A" "$T/tree" "$T/ok.vpk" "$T/bad"
git -C "$T/tree" checkout -q README.md; commit someone@example.com; what="another author"; no bash "$A" "$T/tree" "$T/ok.vpk" "$T/bad"
[ $fail = 0 ] && echo "ALL PASS" || { echo "SOME FAILED"; exit 1; }
