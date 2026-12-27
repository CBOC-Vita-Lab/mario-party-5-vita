#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Write SHA256SUMS for a release folder: every regular file under it (links refused), "<sha256>  <relative path>", sorted.
usage: make_sums.py <folder>   (SHA256SUMS itself is skipped; check with check-files.py --directory <folder>)"""
import hashlib, os, sys


def sums(folder):
    out = []
    for root, dirs, files in os.walk(folder):
        dirs.sort()
        for n in sorted(files):
            p = os.path.join(root, n)
            rel = os.path.relpath(p, folder).replace(os.sep, "/")
            if rel == "SHA256SUMS":
                continue
            if os.path.islink(p):
                raise SystemExit("make_sums: link not allowed: " + rel)
            h = hashlib.sha256()
            with open(p, "rb") as f:
                for b in iter(lambda: f.read(1 << 20), b""):
                    h.update(b)
            out.append("%s  %s" % (h.hexdigest(), rel))
    return out


def main(argv):
    if len(argv) != 2 or not os.path.isdir(argv[1]):
        print(__doc__)
        return 2
    lines = sums(argv[1])
    if not lines:
        print("make_sums: no files")
        return 1
    with open(os.path.join(argv[1], "SHA256SUMS"), "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    print("make_sums: %d file(s) listed" % len(lines))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
