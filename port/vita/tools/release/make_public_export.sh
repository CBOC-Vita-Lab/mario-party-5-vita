#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Makes the public source tree of a release: the files of one commit without internal notes and working files, build-machine paths rewritten, every
# hygiene gate run, then ONE commit in a new repository (no history).  Publishes nothing and never contacts a network.  Linux and macOS (bash, git,
# tar, python3; no GNU-only options).
#   usage: MP5_PRIVATE_PATTERNS=<file> port/vita/tools/release/make_public_export.sh <new output folder> [git-rev]
# MP5_PRIVATE_PATTERNS: a file OUTSIDE this tree, one regular expression per line, case ignored (real names, handles, host names, e-mail addresses
# that must never appear).  It is not part of the tree on purpose: listing them here would publish them.
# Exit 0 = the export is clean.  Any finding: exit 1, the folder is renamed to <folder>.REJECTED.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../../.." && pwd -P)
die() { echo "make_public_export: $*" >&2; exit 2; }
[ $# -ge 1 ] || die "usage: MP5_PRIVATE_PATTERNS=<file> $0 <new output folder> [git-rev]"
out=$1; rev=${2:-HEAD}
pats=${MP5_PRIVATE_PATTERNS:-}
[ -n "$pats" ] && [ -s "$pats" ] || die "set MP5_PRIVATE_PATTERNS to a non-empty pattern file (kept outside the tree)"
pats=$(cd "$(dirname "$pats")" && pwd -P)/$(basename "$pats")
case "$pats" in "$root"/*) die "the pattern file must be outside the tree";; esac
[ ! -e "$out" ] && [ ! -e "$out.REJECTED" ] || die "$out (or $out.REJECTED) already exists"
git -C "$root" rev-parse --verify -q "$rev^{commit}" >/dev/null || die "no such commit: $rev"
[ "$rev" != HEAD ] || [ -z "$(git -C "$root" status --porcelain --untracked-files=no)" ] || die "uncommitted changes: commit them or name a commit"

# ---- 1. the tree ----------------------------------------------------------------------------------------------------------------------------------------
# left out: the upstream project's CI and pictures, decompilation work notes and helpers, internal checklists and test result logs, build leftovers
EXC=(.github .vscode.example assets tools/port port/reports port/vita/RELEASE.md port/vita/README.md 'port/net/tests/RESULTS-*.txt'
     port/third_party/vitagl/out port/tools/ab
     port/generated/casefix port/generated/sync_base port/generated/probe_cache.json port/generated/modules_status.txt
     port/gx/THIRD_PARTY_NOTICES.md)   # (another port's notices file: ours is THIRD_PARTY_NOTICES.md at the top)
spec=(.); for e in "${EXC[@]}"; do spec+=(":(exclude)$e"); done
mkdir -p "$out"; out=$(cd "$out" && pwd -P)
git -C "$root" archive --format=tar "$rev" -- "${spec[@]}" | tar -x -f - -C "$out"

# ---- 2. rewrite build-machine paths, then every gate (all of them run; every finding is printed) ---------------------------------------------------------
if ! python3 -I - "$out" "$pats" <<'PY'
import hashlib, os, re, sys
root, patfile = sys.argv[1], sys.argv[2]
os.chdir(root)
sys.dont_write_bytecode = True
found = {}
def reject(gate, what):
    found.setdefault(gate, []).append(what)

private = [l.rstrip("\r\n") for l in open(patfile, encoding="utf-8")]
private = [l for l in private if l.strip() and not l.startswith("#")]
if not private:
    print("REJECT [pattern file has no patterns]"); sys.exit(1)
try:
    private_re = re.compile("|".join("(?:%s)" % p for p in private).encode(), re.I)
except re.error as e:
    print("REJECT [bad pattern file: %s]" % e); sys.exit(1)

files = []
for d, ds, fs in os.walk("."):
    for f in fs + [x for x in ds if os.path.islink(os.path.join(d, x))]:
        files.append(os.path.join(d, f)[2:])
files.sort()

SELF = "port/vita/tools/release/make_public_export.sh"
# files whose job is to name the forbidden things
RULES = {SELF, "port/vita/tools/release/check_release_elf.py", "port/vita/tools/release/check_vpk.py", "port/vita/tests/rel_gates_test.sh",
         "port/vita/build-release.sh", "port/vita/tools/release/make_release_assets.sh", "port/vita/tests/release_assets_test.sh",
         "port/vita/tests/report_core_test.c"}   # (the last: made-up addresses that the redaction test strips)
THIRD = ("port/third_party/", "licenses/", "port/gx/vgx/vgx/third_party/", "port/net/vendor/vlink/online/third_party/", "port/gxm/shaderc/")
BINARY_OK = re.compile(r"port/vita/livearea/sce_sys/.*\.png|store/screenshots/[a-z0-9-]+\.jpg|port/third_party/vitagl/libs/lib/[A-Za-z_]+\.a|port/vita/shaderpack/(mp5_gxp\.pack|keys\.dump)|"
                       r"port/net/tests/fuzz_regress/[a-z0-9_]+\.bin")
BAD_EXT = (".iso", ".gcm", ".rvz", ".ciso", ".gcz", ".wia", ".dol", ".rel", ".thp", ".hsf", ".bnr", ".gci", ".suprx", ".skprx", ".vpk", ".elf", ".log")
TEXT_GATES = [
    ("home folder path", re.compile(rb"/Users/[A-Za-z]|/home/(?!x/)[a-z][a-z0-9_-]*/|C:\\Users\\")),
    ("session link", re.compile(rb"claude\.ai/(code|chat)|Claude-Session|session_[A-Za-z0-9]{20}")),
    ("secret or token", re.compile(rb"gh[pousr]_[A-Za-z0-9]{30}|github_pat_[A-Za-z0-9_]{30}|AKIA[0-9A-Z]{16}|cfut_[A-Za-z0-9_-]{30}|"
                                   rb"BEGIN (RSA |EC |OPENSSH )?PRIVATE KEY-----\r?\n|\bsk-[A-Za-z0-9_-]{32}")),
    ("unfilled performance placeholder", re.compile(rb"PERF_TBD|@@MEASURE@@")),
]
EMAIL = re.compile(rb"[A-Za-z0-9._+-]+@[A-Za-z0-9-]+(?:\.[A-Za-z0-9-]+)*\.(?:com|net|org|io|dev|ca|co|me|de|uk|home|local|lan)\b")
EMAIL_OK = re.compile(rb"@(example\.(com|co|org)|users\.noreply\.github\.com|anthropic\.com|gzip\.org)$")

sys.path.insert(0, os.path.abspath("port/vita/tools/release"))
import check_release_elf as cre
sigs = cre.load_sigs()

for p in files:
    if private_re.search(p.encode()):
        reject("private pattern in a file name", p)
    if os.path.islink(p):
        t = os.readlink(p)
        if os.path.isabs(t) or private_re.search(t.encode()):
            reject("link that leaves the tree", "%s -> %s" % (p, t))
        continue
    data = open(p, "rb").read()
    binary = b"\0" in data
    # build-machine paths in comments, test scripts and tool defaults
    if not binary and b"/build" in data:
        data = data.replace(b"/build", b"/build")
        with open(p, "wb") as fh:
            fh.write(data)
    if binary and not BINARY_OK.fullmatch(p):
        reject("unexpected binary file", p)
    if p.lower().endswith(BAD_EXT):
        reject("game data, firmware module, package or log", p)
    if p.startswith("orig/") and os.path.basename(p) != ".gitkeep":
        reject("file under orig/", p)
    for off, name, _ in cre.scan_blobs(data, sigs):
        reject("Nintendo data signature", "%s in %s at 0x%x" % (name, p, off))
    m = private_re.search(data)
    if m:
        reject("private pattern in a file", "%s:%d" % (p, data.count(b"\n", 0, m.start()) + 1))
    for gate, rx in TEXT_GATES:
        if p in RULES:
            continue
        m = rx.search(data)
        if m:
            reject(gate, "%s:%d" % (p, data.count(b"\n", 0, m.start()) + 1))
    # e-mail addresses: only the authors named in third-party licence texts, and obvious examples
    if not binary and not p.startswith(THIRD) and p not in RULES:
        for m in EMAIL.finditer(data):
            if not EMAIL_OK.search(m.group()):
                reject("e-mail address", "%s:%d" % (p, data.count(b"\n", 0, m.start()) + 1))

import check_links
for b in check_links.check_tree(os.getcwd()) + check_links.check_vpk_docs(os.getcwd()):
    reject("broken link in a document", b)

art = "port/vita/livearea"
for line in open(art + "/GENERIC_ART.sha256", encoding="utf-8"):
    if line.strip():
        digest, _, name = line.strip().partition("  ")
        q = art + "/" + name
        if not os.path.isfile(q) or hashlib.sha256(open(q, "rb").read()).hexdigest() != digest.lower():
            reject("LiveArea art is not the generic art", name)
for q in ["LICENSE", "README.md", "START-HERE.txt", "INSTALL.md", "CONTROLS.md", "SETTINGS.md", "MULTIPLAYER.md", "CHANGELOG.md", "KNOWN-ISSUES.md", "PRIVACY.md",
          "CREDITS.md", "THIRD_PARTY_NOTICES.md", "docs/BUILDING.md", "docs/TECHNICAL.md", "docs/SOURCE.md", "docs/CHECK-DOWNLOAD.md",
          "licenses/GPL-3.0.txt", "licenses/LGPL-3.0.txt", "licenses/LGPL-2.1.txt", "licenses/Apache-2.0.txt",
          "port/third_party/libco/LICENSE", "port/third_party/musyx/LICENSE"]:
    if not os.path.isfile(q) or not os.path.getsize(q):
        reject("required file missing", q)

for gate, items in found.items():
    print("REJECT [%s] (%d)" % (gate, len(items)))
    for i in items[:40]:
        print("    " + i)
sys.exit(1 if found else 0)
PY
then
  mv "$out" "$out.REJECTED"
  echo "make_public_export: REJECTED. Nothing to publish; the tree is in $out.REJECTED" >&2
  exit 1
fi

# ---- 3. one commit, no history -------------------------------------------------------------------------------------------------------------------------
cd "$out"
export GIT_CONFIG_GLOBAL=/dev/null GIT_CONFIG_NOSYSTEM=1 TZ=UTC
export GIT_AUTHOR_NAME=CBOC-Vita GIT_AUTHOR_EMAIL=344212538+CBOC-Vita@users.noreply.github.com
export GIT_COMMITTER_NAME=$GIT_AUTHOR_NAME GIT_COMMITTER_EMAIL=$GIT_AUTHOR_EMAIL
git init -q --template= .
git symbolic-ref HEAD refs/heads/main
git add -A -f .
git commit -q -m "Mario Party 5 1.0" -m "Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>"
echo "make_public_export: clean. $(git ls-files | wc -l | tr -d ' ') files, commit $(git rev-parse --short HEAD) in $out"
