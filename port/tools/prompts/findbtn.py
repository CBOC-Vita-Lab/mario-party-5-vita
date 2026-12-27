#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Finds Nintendo-pad button imagery in the disc's data: every <=128 px ANIM / HSF bitmap is compared (16x16, alpha-aware) with the window icon
set and the m560 button textures.   usage: findbtn.py DATA_DIR > matches.txt"""
import sys, glob, os
import numpy as np
from mp5data import *
def feat(im):
    im = im.convert('RGBA').resize((16, 16), Image.BILINEAR); a = np.asarray(im, dtype=np.float32) / 255.0
    rgb = a[..., :3] * a[..., 3:4] + 0.0
    return np.concatenate([rgb.ravel(), a[..., 3].ravel()])
D = sys.argv[1]; T = []; names = []
A = Archive(D + '/win.bin'); e, _ = A.entry(2)
for i, im in enumerate(anim_images(e)):
    if i in (2, 3, 4, 5, 6, 8, 10, 11, 12): T.append(feat(im)); names.append('wicon%d' % i)
A = Archive(D + '/m560.bin')
for i in range(6, 12):
    e, _ = A.entry(i)
    for b in hsf_bitmaps(e): T.append(feat(b[4])); names.append(b[0])
T = np.array(T)
for f in sorted(glob.glob(D + '/*.bin')):
    arc = os.path.basename(f)[:-4]
    try: A = Archive(f)
    except Exception: continue
    seen = set()
    for i in range(A.n):
        try: e, t = A.entry(i)
        except Exception: continue
        cands = []
        for k, im in enumerate(anim_images(e)): cands.append(('anim%d.%d' % (i, k), im))
        for b in hsf_bitmaps(e):
            if b[0] not in seen: seen.add(b[0]); cands.append(('hsf%d.%s' % (i, b[0]), b[4]))
        for nm, im in cands:
            if max(im.size) > 128 or min(im.size) < 12: continue
            d = np.abs(T - feat(im)).mean(axis=1); j = int(d.argmin())
            if d[j] < 0.11: print('%.3f %s %s %s %dx%d' % (d[j], arc, nm, names[j], im.width, im.height), flush=True)
