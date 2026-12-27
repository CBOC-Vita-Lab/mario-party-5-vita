#!/usr/bin/env python3
"""Merge host harvest runs (GXV_SHADER_DUMP=<file>, which also writes <file>.scenes) into the key list and the compile list.

  mkkeys.py [-o OUTDIR] DUMP [DUMP ...]      (each DUMP has a DUMP.scenes beside it; run.sh tour makes both)
    OUTDIR/keys.txt    one line per distinct shader text:  <xxh3 hex> <V|F> <bytes> <scene,scene,...>   (the scenes that first needed it in some tour)
    OUTDIR/keys.dump   the same texts as one MHSHTXT1 file: what the console reads (MP5_HARVEST_COMPILE=1 -> mp5_gxm_precompile_dump)
  All dumps must carry the same vgx profile word (the GXV_* text switches) and generator version, or the merge is refused:
  a text made under other switches is dead weight in the pack.
Scene = the overlay (module) that was active when the text was first requested in that run: boot, mdseldll, w01dll, m531dll ... A text another scene also needs is
listed under the scene of each run that met it first; counts per scene are "new in that scene of that tour" (tours run in a fixed order, see run.sh).
"""
import struct, sys, os, collections

def read_dump(path):
    d = open(path, 'rb').read()
    if d[:8] != b'MHSHTXT1':
        raise SystemExit(f'{path}: not a MHSHTXT1 dump')
    word, gen, _ = struct.unpack_from('<QII', d, 8)
    recs, pos = [], 24
    while pos + 8 <= len(d):
        kind, n = struct.unpack_from('<II', d, pos)
        pos += 8
        if pos + n > len(d):
            print(f'{path}: torn record dropped', file=sys.stderr); break
        payload = d[pos:pos + n]
        pos += (n + 3) & ~3
        if kind in (1, 2):
            recs.append((kind, payload))
    return word, gen, recs

def read_scenes(path):
    out = []
    for line in open(path):
        h, st, scene = line.rstrip('\n').split(' ', 2)
        out.append((h, st, scene))
    return out

def main(argv):
    outdir = '.'
    args = argv[1:]
    if args[:1] == ['-o']:
        outdir, args = args[1], args[2:]
    if not args:
        print(__doc__); return 1
    os.makedirs(outdir, exist_ok=True)
    word = gen = None
    texts = collections.OrderedDict()          # (kind, text) -> [hash, set of scenes]
    for p in args:
        w, g, recs = read_dump(p)
        if word is None: word, gen = w, g
        if (w, g) != (word, gen):
            raise SystemExit(f'{p}: profile word {w:016x} gen {g} differs from {word:016x} gen {gen}: harvest every tour with the same GXV_* switches')
        sc = read_scenes(p + '.scenes')
        if len(sc) != len(recs):
            raise SystemExit(f'{p}: {len(recs)} texts but {len(sc)} scene lines')
        for (kind, text), (h, st, scene) in zip(recs, sc):
            if (st == 'V') != (kind == 1):
                raise SystemExit(f'{p}: stage mismatch at {h}')
            e = texts.setdefault((kind, text), [h, []])
            if scene not in e[1]: e[1].append(scene)
    with open(os.path.join(outdir, 'keys.dump'), 'wb') as f:
        f.write(b'MHSHTXT1' + struct.pack('<QII', word, gen, 0))
        for (kind, text) in texts:
            f.write(struct.pack('<II', kind, len(text)) + text + b'\0' * (-len(text) & 3))
    warm = set()                               # DUMP.warm (null back end): "scene vs fs layout blend", keys as the GXM back end hashes them; "scene rt w h", sizes of EFB copies
    for p in args:
        if os.path.exists(p + '.warm'):
            warm.update(l for l in open(p + '.warm').read().split('\n') if len(l.split()) == 5 or ' rt ' in l)
    if warm:
        with open(os.path.join(outdir, 'mp5_warm.txt'), 'w') as f:
            f.write('\n'.join(sorted(warm)) + '\n')
        print(f'{len(warm)} program combinations in mp5_warm.txt')
    per = collections.Counter(); perstage = collections.Counter()
    with open(os.path.join(outdir, 'keys.txt'), 'w') as f:
        f.write(f'# MP5 shader keys: one per distinct vgx shader text (GLSL ES 1.0, what the GXM back end hashes after dropping "#version 100").\n')
        f.write(f'# profile word {word:016x}  generator version {gen}  (the GXV_* text switches the tours ran under; the console refuses a list made under another word)\n')
        f.write('# columns: xxh3(text incl. "#version 100\\n")  stage  bytes  scenes (overlay names, in tour order) that first needed it\n')
        for (kind, text), (h, scenes) in sorted(texts.items(), key=lambda kv: (kv[0][0], kv[1][0])):
            f.write(f'{h} {"V" if kind == 1 else "F"} {len(text)} {",".join(scenes)}\n')
            perstage['V' if kind == 1 else 'F'] += 1
            for s in scenes: per[s] += 1
    print(f'{len(texts)} distinct shader texts ({perstage["V"]} vertex, {perstage["F"]} fragment), profile word {word:016x} gen {gen}')
    for s, n in sorted(per.items(), key=lambda kv: -kv[1]): print(f'  {n:5d}  {s}')
    return 0

if __name__ == '__main__':
    sys.exit(main(sys.argv))
