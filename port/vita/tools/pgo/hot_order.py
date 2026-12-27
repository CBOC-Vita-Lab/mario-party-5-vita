#!/usr/bin/env python3
"""hot_order.txt (one function per line, assembler names, "#" comments) -> a GNU ld --section-ordering-file.

usage: hot_order.py <hot_order.txt> <output>
Each function's section can be .text.<name> (no profile), .text.hot.<name> or .text.unlikely.<name> (a profile said so), and its copies carry a suffix
(.isra.0, .constprop.0, .part.0). Names the link does not have are ignored by ld.
"""
import re
import sys

names, seen = [], set()
for line in open(sys.argv[1]):
    n = line.split("#", 1)[0].strip()
    if not n:
        continue
    if not re.fullmatch(r"[A-Za-z0-9_.$]+", n):
        sys.exit("hot_order.py: not an assembler name: %r" % n)
    if n not in seen:
        seen.add(n)
        names.append(n)
if not names:
    sys.exit("hot_order.py: no names in " + sys.argv[1])
out = [".text : {"]
for n in names:
    out.append("  *(%s)" % " ".join(p + n + s for p in (".text.", ".text.hot.", ".text.unlikely.") for s in ("", ".*")))
out.append("}")
new = "\n".join(out) + "\n"
try:
    old = open(sys.argv[2]).read()
except OSError:
    old = None
if new != old:   # (an unchanged file must not relink)
    open(sys.argv[2], "w").write(new)
print("hot_order: %d functions" % len(names))
