#!/usr/bin/env python3
"""Generate module build data for port/CMakeLists.txt.

usage: gen_modules.py <repo root> <out.cmake> <module-dir>...   (a single argument @file reads the names from file)

Parses configure.py (the decomp's own object lists) so every module is built from exactly the sources the
GameCube build links (unity-style `#include "REL/x/y.c"` files are not compiled twice), and include/ovl_table.h
for the runtime module name (the DLL(...) spelling, matched case-insensitively against the directory name).
Writes, per module M:  set(MP5_MOD_<M>_SRCS ...)  set(MP5_MOD_<M>_NAME <ovl name>)  set(MP5_MOD_<M>_CXX 0|1)
"""
import re, sys, os

root, out = sys.argv[1], sys.argv[2]
want = sys.argv[3:]
if len(want) == 1 and want[0].startswith('@'):
    want = open(want[0][1:]).read().split()
cfg = open(os.path.join(root, 'configure.py')).read()
mods = {}
for m in re.finditer(r'\bRel(Cpp)?\(\s*"([^"]+)",\s*objects=\{(.*?)\},\s*\)', cfg, re.S):
    srcs = re.findall(r'Object\(\s*\w+\s*,\s*"(REL/[^"]+)"\s*\)', m.group(3))
    mods[m.group(2)] = (srcs, bool(m.group(1)))
ovl = re.findall(r'DLL\((\w+)\)', open(os.path.join(root, 'include/ovl_table.h')).read())
ovlmap = {n.lower(): n for n in ovl}
lines = []
linked = set()
for w in want:
    key = next((k for k in mods if k.lower() == w.lower()), None)
    if key is None:
        print(f'gen_modules: module {w} not in configure.py', file=sys.stderr)
        continue
    srcs, cxx = mods[key]
    # only files that exist and are not just placeholders
    ok = [s for s in srcs if os.path.exists(os.path.join(root, 'src', s))]
    name = ovlmap.get(key.lower(), key)
    lines.append(f'set(MP5_MOD_{key}_SRCS {" ".join("${MP5_ROOT}/src/" + s for s in ok)})')
    lines.append(f'set(MP5_MOD_{key}_NAME {name})')
    linked.add(name.lower())
    lines.append(f'set(MP5_MOD_{key}_CXX {1 if cxx else 0})')
open(out, 'w').write('\n'.join(lines) + '\n')
# every overlay of ovl_table.h without a linked module gets a generated stub entry (logs, returns to the previous overlay)
lines.append('set(MP5_STUB_NAMES ' + ' '.join(n for n in ovl if n.lower() not in linked) + ')')
open(out, 'w').write('\n'.join(lines) + '\n')
