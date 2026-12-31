#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Regex lint for printf-family format strings that break on the Vita's newlib (no C99 %z / %j / %t length modifiers in its nano printf).
usage: check_printf_args.py <dir-or-file> ...   (scans *.c *.cc *.cpp *.h under port/vita and port/net by default when none is given)
Flags, in a string literal used as a format: %zu %zd %zx %ju %tu etc.  Use (unsigned) casts or %u/%lu with a cast.  Exit 1 if any found."""
import os, re, sys

PAT = re.compile(r'%[-+ #0-9.*]*[zjt][diuxXo]')
EXT = (".c", ".cc", ".cpp", ".h", ".hpp")


def scan_file(path):
    hits = []
    for n, line in enumerate(open(path, encoding="utf-8", errors="replace"), 1):
        if "printf" in line or "log_" in line or '"' in line:
            for lit in re.findall(r'"(?:[^"\\]|\\.)*"', line):
                if PAT.search(lit):
                    hits.append((n, line.strip()))
                    break
    return hits


def main(argv):
    base = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
    roots = argv[1:] or [os.path.join(base, "vita"), os.path.join(base, "net")]
    bad = 0
    for r in roots:
        files = [r] if os.path.isfile(r) else [os.path.join(d, f) for d, _, fs in os.walk(r) for f in fs if f.endswith(EXT)]
        for p in sorted(files):
            if "/tests/" in p.replace(os.sep, "/") or p.endswith("_test.c"):
                continue
            for n, l in scan_file(p):
                bad += 1
                print("%s:%d: %s" % (p, n, l))
    print("check_printf_args: %d problem(s)" % bad)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
