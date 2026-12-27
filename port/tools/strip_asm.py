#!/usr/bin/env python3
"""strip_asm.py in.c out.c : drop every top-level function whose body uses inline PPC asm (the PS* paired-single variants
of the Dolphin SDK matrix library); the portable C_* versions remain. Used for the host/Vita build of sdk/dolphin/src/dolphin/mtx."""
import re, sys
src = open(sys.argv[1], encoding='latin-1').read()
out, depth, start, i, n = [], 0, 0, 0, len(src)
seg_start = 0
while i < n:
    c = src[i]
    if src.startswith('//', i):
        i = src.find('\n', i); i = n if i < 0 else i; continue
    if src.startswith('/*', i):
        i = src.find('*/', i) + 2; continue
    if c == '"':
        i += 1
        while src[i] != '"':
            i += 2 if src[i] == '\\' else 1
        i += 1; continue
    if c == '{':
        depth += 1
    elif c == '}':
        depth -= 1
        if depth == 0:
            # segment = text since last top-level boundary
            seg = src[seg_start:i + 1]
            if not re.search(r'\basm\b', seg):
                out.append(seg)
            seg_start = i + 1
    elif c == ';' and depth == 0:
        out.append(src[seg_start:i + 1]); seg_start = i + 1
    elif c == '\n' and depth == 0 and src[seg_start:i].strip().startswith('#') and not src[seg_start:i].rstrip().endswith('\\'):
        out.append(src[seg_start:i + 1]); seg_start = i + 1
    i += 1
out.append(src[seg_start:])
open(sys.argv[2], 'w', encoding='latin-1').write(''.join(out))
