#!/usr/bin/env python3
"""Compare a harvested key list with a compiled pack and with the console's own miss logs.

  packcheck.py KEYS.dump PACK [shader_miss.log ...] [--todo OUT.dump]

Prints: texts in the list, how many the pack already holds, how many the console still has to compile (--todo writes only those, same file format), and,
of the shaders consoles asked for and the pack lacks, how many the list covers. "console misses the list does not make" should be near zero for logs of
the pack's own ABI: if it is not, a scene is not toured, or the host's texts differ from the console's and the list must not be used.
A log.txt of the console may be given in place of a shader_miss.log (its "[gxm] pack-miss" lines count).  --prune OUT.pack: write the pack without the
entries no text of the list makes (only with a list that covers every scene; keeps what a log shows the console asking for).
"""
import os, re, struct, sys
try:
    from xxhash import xxh64_intdigest as xxh64          # (argument order: data, seed)
except ImportError:                                       # the release gate's own implementation, checked there against the reference values
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'tools', 'release'))
    from check_gxp_pack import xxh64
SEED = 0x4D503547                                    # gxm_shader.cpp ShaderHash: + 1 for a fragment shader, + (cache version << 8)

def pack_keys(path):
    d = open(path, 'rb').read()
    magic, ver, count, abi = struct.unpack_from('<4I', d, 0)
    keys, pos = set(), 16
    while pos + 16 <= len(d) and len(keys) < count:
        h, n, _ = struct.unpack_from('<QII', d, pos)
        keys.add(h); pos += 16 + ((n + 15) & ~15)
    return ver, abi, keys

def main(argv):
    args, todo, prune = argv[1:], None, None
    if '--prune' in args:
        i = args.index('--prune'); prune = args[i + 1]; del args[i:i + 2]
    if '--todo' in args:
        i = args.index('--todo'); todo = args[i + 1]; del args[i:i + 2]
    if len(args) < 2: print(__doc__); return 64
    ver, abi, have = pack_keys(args[1])
    d = open(args[0], 'rb').read()
    if d[:8] != b'MHSHTXT1': raise SystemExit('not a MHSHTXT1 dump')
    texts, pos = {}, 24
    while pos + 8 <= len(d):
        kind, n = struct.unpack_from('<II', d, pos); pos += 8
        t = d[pos:pos + n]; pos += (n + 3) & ~3
        if kind not in (1, 2): continue
        body = t[13:] if t.startswith(b'#version 100\n') else t
        texts[xxh64(body, SEED + (1 if kind == 2 else 0) + (ver << 8))] = (kind, t)
    inpack = sum(h in have for h in texts)
    print(f'{len(texts)} texts in the list; pack: {len(have)} entries, abi {abi:08x}; in both: {inpack}; to compile: {len(texts) - inpack}')
    if todo:
        with open(todo, 'wb') as f:
            f.write(d[:24])
            for h, (kind, t) in texts.items():
                if h not in have: f.write(struct.pack('<II', kind, len(t)) + t + b'\0' * (-len(t) & 3))
    miss = {}
    for p in args[2:]:
        cur = None
        for l in open(p, errors='replace'):
            w = l.split()
            m = re.search(r'shader abi ([0-9a-f]{8})', l)
            if m and not l.startswith('#'): cur = int(m.group(1), 16); continue
            m = re.search(r'pack-miss ([0-9a-f]{16}) ([VF]) scene=(\S+)', l)
            if m:
                if cur == abi: miss.setdefault(int(m.group(1), 16), (m.group(2), m.group(3)))
                continue
            if l.startswith('#'): cur = int(w[4].strip(';,'), 16) if len(w) > 4 else None
            elif len(w) >= 4 and w[1] in ('V', 'F') and cur == abi: miss.setdefault(int(w[0], 16), (w[1], w[3]))
    if args[2:]:
        lack = {h: v for h, v in miss.items() if h not in have}
        bad = {h: v for h, v in lack.items() if h not in texts}
        print(f'console misses under this abi: {len(miss)}; the pack lacks {len(lack)}; the list makes {len(lack) - len(bad)} of those')
        print(f'console misses (any) the list makes: {sum(h in texts for h in miss)} of {len(miss)}')
        for h, (st, sc) in sorted(bad.items(), key=lambda kv: kv[1][1]): print(f'  not in the list: {h:016x} {st} {sc}')
    if prune:
        keep = set(texts) | set(miss)
        n = rewrite(args[1], prune, keep)
        print(f'{prune}: {n} of {len(have)} entries kept')
    return 0

def rewrite(src, dst, keep):
    d = open(src, 'rb').read()
    magic, ver, count, abi = struct.unpack_from('<4I', d, 0)
    out, pos = [], 16
    while pos + 16 <= len(d):
        h, n, _ = struct.unpack_from('<QII', d, pos)
        size = 16 + ((n + 15) & ~15)
        if h in keep: out.append(d[pos:pos + size])
        pos += size
    with open(dst, 'wb') as f:
        f.write(struct.pack('<4I', magic, ver, len(out), abi) + b''.join(out))
    return len(out)

if __name__ == '__main__': sys.exit(main(sys.argv))
