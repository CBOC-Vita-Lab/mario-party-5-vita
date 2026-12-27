#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Makes the files of a release from the exported tree (make_public_export.sh) and the VPK that was built from it.  Publishes nothing and never contacts
# a network.  Linux and macOS (bash 3.2 or newer, git, python3; no GNU-only options).
#   usage: port/vita/tools/release/make_release_assets.sh <exported tree> <vpk> <new output folder>
# Writes into the output folder (which must be outside the tree, so that the VPK is never committed):
#   Mario-Party-5-Vita.vpk           the VPK
#   Mario-Party-5-Vita-install.zip   the VPK, the guides, licence texts, a checker, SHA256SUMS and source/ (git archive of the tree's commit)
#   cboc-release.json                version, release id, title id, checksums
#   SHA256SUMS                       of the three files above
# Refused (exit 1): changed files or a commit by anybody but CBOC-Vita in the tree; a VPK that fails check_vpk.py, has another title id or version, or
# carries guides or licence texts that differ from the tree's (it was built from something else); unfilled placeholders; broken links in the ZIP.
set -euo pipefail
VERSION=1.0
APP_VER=01.00
TITLE_ID=MP5V00001
RELEASE_ID=mario-party-5-v1.0
NAME=Mario-Party-5-Vita
AUTHOR='CBOC-Vita <344212538+CBOC-Vita@users.noreply.github.com>'

here=$(cd "$(dirname "$0")" && pwd -P)
usage() { echo "make_release_assets: $*" >&2; exit 2; }
fail() { echo "make_release_assets: REFUSED: $*" >&2; exit 1; }
[ $# -eq 3 ] || usage "usage: $0 <exported tree> <vpk> <new output folder>"
[ -d "$1" ] || usage "no such folder: $1"
[ -f "$2" ] || usage "no such file: $2"
tree=$(cd "$1" && pwd -P)
vpk=$(cd "$(dirname "$2")" && pwd -P)/$(basename "$2")
[ ! -e "$3" ] || usage "$3 already exists"
mkdir -p "$(dirname "$3")"
out=$(cd "$(dirname "$3")" && pwd -P)/$(basename "$3")
case "$out/" in "$tree"/*) usage "the output folder must be outside the tree";; esac

# ---- the tree: exactly one public commit's files ----------------------------------------------------------------------------------------------------------
export GIT_CONFIG_GLOBAL=/dev/null GIT_CONFIG_NOSYSTEM=1
[ -e "$tree/.git" ] || fail "$tree is not a git tree made by make_public_export.sh"
[ -z "$(git -C "$tree" status --porcelain --untracked-files=no)" ] || fail "files in the tree were changed after its commit"
[ "$(git -C "$tree" log -1 --format='%an <%ae>')" = "$AUTHOR" ] || fail "the commit's author is not $AUTHOR"
[ "$(git -C "$tree" log -1 --format='%cn <%ce>')" = "$AUTHOR" ] || fail "the commit's committer is not $AUTHOR"
[ -z "$(git -C "$tree" ls-files '*.vpk')" ] || fail "a VPK is committed in the tree"
commit=$(git -C "$tree" rev-parse HEAD)

# ---- the package --------------------------------------------------------------------------------------------------------------------------------------------
python3 -I "$here/check_vpk.py" "$vpk" --generic-art "$tree/port/vita/livearea/GENERIC_ART.sha256" || fail "the VPK did not pass check_vpk.py"

work=$(mktemp -d)
finished=0
finish() { rm -rf "$work"; [ "$finished" = 1 ] || rm -rf "$out"; }
trap finish EXIT
mkdir "$out" "$work/zip" "$work/zip/source" "$work/zip/tools"
git -C "$tree" archive --format=zip --prefix="mario-party-5-vita-$VERSION/" -o "$work/zip/source/mario-party-5-vita-$VERSION-source.zip" HEAD
cp "$vpk" "$work/zip/$NAME.vpk"
cp "$here/check-files.py" "$work/zip/tools/check-files.py"

python3 -I - "$tree" "$vpk" "$work/zip" "$out" "$NAME" "$VERSION" "$APP_VER" "$TITLE_ID" "$RELEASE_ID" <<'PY' || fail "see above"
import hashlib, json, os, shutil, struct, sys, zipfile
tree, vpk, stage, out, name, version, app_ver, title_id, release_id = sys.argv[1:]
bad = []

def sfo(data):
    """The entries of a param.sfo."""
    magic, _, keys, vals, count = struct.unpack_from("<4sIIII", data, 0)
    if magic != b"\0PSF":
        raise ValueError("not a param.sfo")
    d = {}
    for i in range(count):
        ko, fmt, size, _, vo = struct.unpack_from("<HHIII", data, 20 + 16 * i)
        k = data[keys + ko:data.index(b"\0", keys + ko)].decode()
        v = data[vals + vo:vals + vo + size]
        d[k] = struct.unpack("<I", v[:4])[0] if fmt == 0x0404 else v.rstrip(b"\0").decode("utf-8", "replace")
    return d

z = zipfile.ZipFile(vpk)
if z.testzip():
    bad.append("the VPK is damaged: " + z.testzip())
try:
    info = sfo(z.read("sce_sys/param.sfo"))
except (ValueError, struct.error) as e:
    bad.append("param.sfo cannot be read: %s" % e)
    info = {}
for key, want in (("TITLE_ID", title_id), ("APP_VER", app_ver)):
    if info.get(key) != want:
        bad.append("the VPK has %s %r, not %r" % (key, info.get(key), want))
for n in z.namelist():
    if n.startswith("docs/") and not n.endswith("/"):
        p = os.path.join(tree, n[len("docs/"):])
        if not os.path.isfile(p) or open(p, "rb").read() != z.read(n):
            bad.append("%s in the VPK is not the tree's %s: build the VPK from this tree" % (n, n[len("docs/"):]))

# the guides: every document in the top folder, docs/ and licenses/
guides = [f for f in sorted(os.listdir(tree)) if f.endswith(".md") or f == "START-HERE.txt"]
for f in guides + ["LICENSE"]:
    shutil.copyfile(os.path.join(tree, f), os.path.join(stage, f))
for d in ("docs", "licenses") + (("store",) if os.path.isdir(os.path.join(tree, "store")) else ()):   # (store: the README's pictures; check_links.py below misses them if they are gone)
    shutil.copytree(os.path.join(tree, d), os.path.join(stage, d))
if "START-HERE.txt" not in guides:
    bad.append("START-HERE.txt is missing")
elif "Version %s\n" % version not in open(os.path.join(stage, "START-HERE.txt"), encoding="utf-8").read():
    bad.append("START-HERE.txt does not say Version " + version)
for d, _, fs in os.walk(stage):
    for f in fs:
        if f.endswith((".md", ".txt")) and any(t in open(os.path.join(d, f), "rb").read() for t in (b"PERF_TBD", b"@@MEASURE@@")):
            bad.append("unfilled performance placeholder in " + os.path.relpath(os.path.join(d, f), stage))
if bad:
    for b in bad:
        print("REFUSED: " + b)
    sys.exit(1)

def sha(data):
    return hashlib.sha256(data).hexdigest()

release = {
    "schemaVersion": 1,
    "releaseId": release_id,
    "titleId": title_id,
    "displayName": "Mario Party 5",
    "version": version,
    "package": {
        "path": name + ".vpk",
        "sha256": sha(open(vpk, "rb").read()),
        "runtimeSha256": sha(z.read("eboot.bin")),
    },
    "destinations": {"data": "ux0:data/mp5"},
    "protectedPaths": ["ux0:data/mp5/save", "ux0:data/mp5/online", "ux0:data/mp5/config.ini", "ux0:data/mp5/config.txt"],
    "appUpdateFrom": [],
}
with open(os.path.join(out, "cboc-release.json"), "w", newline="\n") as f:
    f.write(json.dumps(release, indent=2) + "\n")
shutil.copyfile(os.path.join(out, "cboc-release.json"), os.path.join(stage, "cboc-release.json"))
PY

python3 -I "$here/check_links.py" --no-vpk "$work/zip" || fail "broken links in the install ZIP"
python3 -I "$here/make_sums.py" "$work/zip" >/dev/null
python3 -I "$here/check-files.py" --directory "$work/zip" >/dev/null || fail "the install ZIP's own checksums do not match"

# ---- the install ZIP: sorted, with the commit's date on every file, so that the same input gives the same ZIP ------------------------------------------------
python3 -I - "$work/zip" "$out/$NAME-install.zip" "$(git -C "$tree" log -1 --format=%ct)" <<'PY'
import os, sys, time, zipfile
stage, dest, when = sys.argv[1], sys.argv[2], time.gmtime(int(sys.argv[3]))[:6]
names = []
for d, _, fs in os.walk(stage):
    names += [os.path.relpath(os.path.join(d, f), stage).replace(os.sep, "/") for f in fs]
with zipfile.ZipFile(dest, "w") as z:
    for n in sorted(names):
        i = zipfile.ZipInfo(n, when)
        i.create_system = 3
        i.external_attr = (0o100755 if n.endswith(".py") else 0o100644) << 16
        i.compress_type = zipfile.ZIP_STORED if n.endswith((".vpk", ".zip")) else zipfile.ZIP_DEFLATED
        with open(os.path.join(stage, n), "rb") as f:
            z.writestr(i, f.read())
PY
cp "$vpk" "$out/$NAME.vpk"
python3 -I "$here/make_sums.py" "$out" >/dev/null
finished=1
echo "make_release_assets: $out (source commit $commit)"
cat "$out/SHA256SUMS"
