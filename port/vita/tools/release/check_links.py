#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check the links between the documents of this repository.  No network access.
usage: check_links.py [--no-vpk] [folder]      (default: the tree that holds this script; --no-vpk leaves the second part out)
Every relative link in a .md file (third-party folders left out) must lead to a file or folder, and a #heading in it must exist.  Documents in the top
folder may also link to ../../releases... and ../../issues: on GitHub these lead to the pages of the repository, whatever its name is.
Then the documents that port/cmake/vita.cmake packs into the VPK (docs/*): the source files must exist, and links between them must work inside the VPK.
Links to the developer documents (docs/...) are the exception: those are only in the repository and the install ZIP.
Exit status 0 = all good, 1 = broken links, 2 = usage."""
import os
import re
import sys

LINK = re.compile(r"\]\(<?([^)\s>]+)>?[^)]*\)")
IMG = re.compile(r"<img\b[^>]*?\bsrc=\"([^\"]+)\"")   # pictures
GITHUB = re.compile(r"\.\./\.\./(releases(/latest(/download/[A-Za-z0-9._-]+)?)?|issues)$")
SKIP_DIRS = {".git", "build", "third_party", "__pycache__", "node_modules"}
CMAKE = "port/cmake/vita.cmake"
NOT_PUBLIC = ("tools/port/", "port/gx/THIRD_PARTY_NOTICES.md")   # make_public_export.sh leaves these out


def read(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        return f.read()


def strip_code(text):
    text = re.sub(r"^(```|~~~).*?^\1", "", text, flags=re.S | re.M)
    return re.sub(r"`[^`\n]*`", lambda m: "" if "](" in m.group() else m.group(), text)


def anchors(path):
    """The #names GitHub gives to the headings of a file."""
    seen, out = {}, set()
    for line in re.sub(r"^(```|~~~).*?^\1", "", read(path), flags=re.S | re.M).splitlines():
        m = re.match(r"#{1,6}\s+(.*?)\s*#*$", line)
        if not m:
            continue
        t = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", m.group(1)).lower()
        t = re.sub(r"[^\w\- ]", "", t).replace(" ", "-")
        n = seen.get(t, 0)
        seen[t] = n + 1
        out.add(t if n == 0 else "%s-%d" % (t, n))
    return out


def links(path, pictures=True):
    text = strip_code(read(path))
    for t in LINK.findall(text) + (IMG.findall(text) if pictures else []):
        if "://" not in t and not t.startswith("mailto:"):
            yield t


def check_tree(root):
    bad = []
    for d, ds, fs in os.walk(root):
        ds[:] = sorted(x for x in ds if x not in SKIP_DIRS)
        for f in sorted(fs):
            if not f.endswith(".md"):
                continue
            p = os.path.join(d, f)
            rel = os.path.relpath(p, root).replace(os.sep, "/")
            if rel.startswith(NOT_PUBLIC):
                continue
            for t in links(p):
                if "/" not in rel and GITHUB.match(t):
                    continue
                name, _, anchor = t.partition("#")
                q = os.path.normpath(os.path.join(d, name)) if name else p
                if os.path.relpath(q, root).startswith("..") or not os.path.exists(q):
                    bad.append("%s -> %s" % (rel, t))
                elif anchor and q.endswith(".md") and anchor not in anchors(q):
                    bad.append("%s -> %s (no such heading)" % (rel, t))
    return bad


def check_vpk_docs(root):
    cm = os.path.join(root, CMAKE)
    if not os.path.isfile(cm):
        return ["missing " + CMAKE]
    pairs = re.findall(r"FILE \$\{(MP5_ROOT|PORTD)\}/(\S+) (docs/[^\s)]+)", read(cm))
    bad, packed = [], set(dst for _, _, dst in pairs)
    if not pairs:
        return ["no documents are packed into the VPK by " + CMAKE]
    for base, src, dst in pairs:
        p = os.path.join(root, "port" if base == "PORTD" else "", src)
        if not os.path.isfile(p):
            bad.append("%s packs a missing file: %s" % (CMAKE, src))
            continue
        if not dst.endswith(".md"):
            continue
        for t in links(p, pictures=False):   # (the pictures of the front page are not packed: nothing on the Vita shows them)
            name = t.partition("#")[0]
            if not name or GITHUB.match(t) or name.startswith("docs/"):
                continue
            q = os.path.normpath(os.path.join(os.path.dirname(dst), name)).replace(os.sep, "/")
            if q not in packed and not any(x.startswith(q + "/") for x in packed):
                bad.append("in the VPK: %s -> %s" % (dst, t))
    return bad


def main(argv):
    vpk = "--no-vpk" not in argv
    argv = [a for a in argv if a != "--no-vpk"]
    if len(argv) > 2 or (len(argv) == 2 and not os.path.isdir(argv[1])):
        print(__doc__)
        return 2
    root = argv[1] if len(argv) == 2 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", "..")
    root = os.path.realpath(root)
    bad = check_tree(root) + (check_vpk_docs(root) if vpk else [])
    for b in bad:
        print("broken link: " + b)
    print("check_links: %s" % ("%d broken" % len(bad) if bad else "ok"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
