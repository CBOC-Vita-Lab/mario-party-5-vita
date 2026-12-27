#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Audits the Vita wording: applies port/config/mp5_msgfix.c (through ctypes, built to a .so) to every message of a message file and
prints before/after for the changed ones, and the messages that still mention GameCube hardware words after the rewrite.
usage: audit_mess.py messdata_eng.bin [--all]   (builds /tmp/libmsgfix.so if missing)"""
import sys, os, ctypes, subprocess, re
sys.path.insert(0, os.path.dirname(__file__))
from dump_mess import msgs, dec
here = os.path.dirname(os.path.abspath(__file__)); cfg = os.path.join(here, '..', '..', 'config', 'mp5_msgfix.c')
so = '/tmp/libmsgfix.so'
if not os.path.exists(so): subprocess.check_call(['gcc', '-shared', '-fPIC', '-O1', '-o', so, cfg])
L = ctypes.CDLL(so); L.mp5_msgfix.restype = ctypes.c_void_p; L.mp5_msgfix.argtypes = [ctypes.c_char_p, ctypes.c_uint]
BAD = re.compile(r'memory card|gamecube|game cube|controller|control stick|c.stick|rumble|nintendo|power button|slot [ab]|socket|control pad|joystick|\bz button|\bl button|\br button|trigger|analog', re.I)
d = open(sys.argv[1], 'rb').read(); allm = '--all' in sys.argv
chg = rem = 0
for dr, n, b in msgs(d):
    key = (dr << 16) | n
    p = L.mp5_msgfix(b + b'\0', key)
    t0 = dec(b)
    if p:
        t1 = dec(ctypes.string_at(p)); chg += 1
        if allm: print('%04d:%04d  - %s\n           + %s' % (dr, n, t0, t1))
    else: t1 = t0
    if BAD.search(t1) and not (dr == 0 and n in (68, 90)):
        rem += 1; print('REMAINS %04d:%04d  %s' % (dr, n, t1))
print('changed %d, remaining %d' % (chg, rem), file=sys.stderr)

# line length check: a rewritten line longer than the longest original line of the same message may overflow its window
if '--lines' in sys.argv:
    def lines(t): return [len(re.sub(r'\{\d+:\d+\}|<\d+>', 'x', l)) for l in re.split(r'\\n|<255>', t)]
    for dr, n, b in msgs(d):
        p = L.mp5_msgfix(b + b'\0', (dr << 16) | n)
        if not p: continue
        a, c = max(lines(dec(b))), max(lines(dec(ctypes.string_at(p))))
        if c > a: print('LONGER %04d:%04d  %d -> %d   %s' % (dr, n, a, c, dec(ctypes.string_at(p))))
    # a page with more lines than before may not fit the window height
    def pages(t): return [len(pg.split('\\n')) for pg in t.split('<255>')]
    for dr, n, b in msgs(d):
        p = L.mp5_msgfix(b + b'\0', (dr << 16) | n)
        if not p: continue
        a, c = pages(dec(b)), pages(dec(ctypes.string_at(p)))
        if max(c) > max(a): print('TALLER %04d:%04d  %s -> %s   %s' % (dr, n, a, c, dec(ctypes.string_at(p))))
