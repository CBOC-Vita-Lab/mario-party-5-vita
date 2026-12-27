#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Release gate: every compiled shader (GXP) of the pack is what the direct GXM back end (port/gxm/gxm_shader.cpp, gxm_draw.cpp) expects.
The host stub cannot check GXM semantics, so a wrong constant there is only seen on the console; this reads the real programs instead.
  usage: check_gxp_pack.py [PACK] [--texts DUMP ...] [--list]     default pack: port/vita/shaderpack/mp5_gxp.pack
  --texts DUMP   GXV_SHADER_DUMP files (tour.sh): also compare each text that is in the pack with its program (array sizes, samplers, varyings)
  --list         print the parameter / interpolant census
Fails on: a stale ABI word, torn or damaged entries, an unknown parameter, a uniform outside the default buffer's container, rows beyond the C++ arrays or
the program's buffer, overlapping uniforms, attribute registers / samplers the C++ would drop, half-float texture coordinates, a missing utility shader.
GXP field offsets: Vita3K vita3k/gxm/include/gxm/types.h (SceGxmProgram, SceGxmProgramParameter, SceGxmProgramVertexVaryings).
"""
import collections, os, re, struct, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'port', 'gxm', 'pack'))
import mkpack

M64 = (1 << 64) - 1
P1, P2, P3, P4, P5 = 0x9E3779B185EBCA87, 0xC2B2AE3D27D4EB4F, 0x165667B19E3779F9, 0x85EBCA77C2B2AE63, 0x27D4EB2F165667C5


def xxh64(data, seed):
    rot = lambda v, r: ((v << r) | (v >> (64 - r))) & M64
    rnd = lambda a, v: rot((a + v * P2) & M64, 31) * P1 & M64
    n, i = len(data), 0
    if n >= 32:
        v = [(seed + P1 + P2) & M64, (seed + P2) & M64, seed & M64, (seed - P1) & M64]
        while i + 32 <= n:
            for k, w in enumerate(struct.unpack_from('<4Q', data, i)):
                v[k] = rnd(v[k], w)
            i += 32
        h = (rot(v[0], 1) + rot(v[1], 7) + rot(v[2], 12) + rot(v[3], 18)) & M64
        for a in v:
            h = ((h ^ rnd(0, a)) * P1 + P4) & M64
    else:
        h = (seed + P5) & M64
    h = (h + n) & M64
    while i + 8 <= n:
        h = (rot(h ^ rnd(0, struct.unpack_from('<Q', data, i)[0]), 27) * P1 + P4) & M64
        i += 8
    if i + 4 <= n:
        h = (rot(h ^ (struct.unpack_from('<I', data, i)[0] * P1 & M64), 23) * P2 + P3) & M64
        i += 4
    while i < n:
        h = rot(h ^ (data[i] * P5 & M64), 11) * P1 & M64
        i += 1
    h = (h ^ (h >> 33)) * P2 & M64
    h = (h ^ (h >> 29)) * P3 & M64
    return h ^ (h >> 32)


# ------------------------------------------------------------------------------------------------ what the C++ says (read from the sources, never copied here)
def src(*p):
    with open(os.path.join(ROOT, *p), encoding='utf-8') as f:
        return f.read()


def must(rx, text, what, flags=0):
    m = re.search(rx, text, flags)
    if not m:
        raise SystemExit(f'check_gxp_pack: cannot find {what} in the sources: update this script with them')
    return m


class Cpp:
    def __init__(s):
        sh, dr = src('port', 'gxm', 'gxm_shader.cpp'), src('port', 'gxm', 'gxm_draw.cpp')
        it, gen = src('port', 'gxm', 'gxm_internal.h'), src('port', 'gx', 'vgx', 'vgx', 'src', 'vgx_shadergen.h')
        cmd = src('port', 'gx', 'vgx', 'vgx', 'src', 'vgx_cmd.h')
        num = lambda rx, t, w: int(must(rx, t, w).group(1), 0)
        s.container = num(r'kDefaultUniformContainer\s*=\s*(\d+)', sh, 'kDefaultUniformContainer')
        s.max_attr = num(r'kMaxAttrRegister\s*=\s*(\d+)', sh, 'kMaxAttrRegister')
        s.cache = num(r'kCacheVersion\s*=\s*(\d+)', it, 'kCacheVersion')
        trans = num(r'kTranslatorVersion\s*=\s*(\d+)', sh, 'kTranslatorVersion')
        genv = num(r'kShaderGenVersion\s*=\s*(\d+)', gen, 'kShaderGenVersion')
        val = {'SHARK_OPT_SLOW': 0, 'SHARK_OPT_SAFE': 1, 'SHARK_OPT_DEFAULT': 2, 'SHARK_OPT_FAST': 3, 'SHARK_OPT_UNSAFE': 4, 'SHARK_DISABLE': 0, 'SHARK_ENABLE': 1}
        o = [val[x.strip()] for x in must(r'kCompilerOpts\s*=\s*\{([^}]*)\}', sh, 'kCompilerOpts').group(1).split(',')]
        s.abi_text = 'translator=%d gen=%d cache=%d opt=%d fastmath=%d vsprec=%d fsprec=%d vsint=%d fsint=%d' % (trans, genv, s.cache, *o)
        s.abi = (xxh64(s.abi_text.encode(), 0x41424921) & 0xFFFFFFFF) | 1
        names = lambda rx, w: re.findall(r'"([^"]+)"', must(rx, sh, w, re.S).group(1))
        s.attrs = names(r'kAt\[AT_COUNT\]\s*=\s*\{(.*?)\}', 'kAt')
        s.unis = names(r'kUni\[US_COUNT\]\s*=\s*\{(.*?)\}', 'kUni')
        ub = [int(x) for x in must(r'kUbSize\[UB_COUNT\]\s*=\s*\{([^}]*)\}', cmd, 'kUbSize').group(1).split(',')]
        # rows (vec4) the front end supplies: PROJ, MV, TEXM (u_tm = first half, u_ptm = second), PAL, LIGHT, TEV
        s.rows = {'u_proj': ub[0] // 4, 'u_mv': ub[1] // 4, 'u_tm': ub[2] // 8, 'u_ptm': ub[2] // 8, 'u_pal': ub[3] // 4, 'u_lt': ub[4] // 4, 'u_tev': ub[5] // 4}
        # a skinned HSF mesh's palette is longer than the front end's block (gxm_draw.cpp uploads as many rows as the program declares): up to 3 rows a bone
        s.rows['u_pal'] = max(s.rows['u_pal'], 3 * int(must(r'kHsfSkinBones\s*=\s*(\d+)', gen, 'kHsfSkinBones').group(1)))
        if set(s.unis) != set(s.rows):
            raise SystemExit(f'check_gxp_pack: uniforms {s.unis} are not the ones this script knows')
        seed = 0x4D503547 + (s.cache << 8)
        s.hash = lambda frag, text: xxh64(text, seed + (1 if frag else 0))
        s.util = {}
        lits = dict(re.findall(r'const char\*\s*(k\w+)\s*=((?:\s|//[^\n]*|"(?:[^"\\]|\\.)*")+);', dr))
        for name, frag, var in re.findall(r'ShaderGetUtility\("([^"]+)",\s*(true|false),\s*(k\w+)\)', dr):
            if var not in lits:
                raise SystemExit(f'check_gxp_pack: text {var} of {name} not found')
            body = re.sub(r'"(?:[^"\\]|\\.)*"|//[^\n]*', lambda m: m.group(0) if m.group(0)[0] == '"' else '', lits[var])
            text = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', body)).encode().decode('unicode_escape').encode()
            s.util[name] = (frag == 'true', text)
        if len(s.util) != len(re.findall(r'ShaderGetUtility\("', dr)) or not s.util:
            raise SystemExit('check_gxp_pack: a ShaderGetUtility call was not understood')


# ------------------------------------------------------------------------------------------------ one GXP
Param = collections.namedtuple('Param', 'name cat type comps container rows index')
F32, F16 = 0, 1


class Gxp:
    def __init__(s, b):
        u32 = lambda o: struct.unpack_from('<I', b, o)[0]
        if b[:4] != b'GXP\0' or b[4] != 1:
            raise ValueError('not a GXP')
        s.size = u32(0x08)
        if s.size > len(b):
            raise ValueError(f'size field {s.size} > entry {len(b)}')
        s.frag = bool(u32(0x14) & 1)
        s.uniform_words = u32(0x64)
        s.params = []
        base = 0x28 + u32(0x28)
        for i in range(u32(0x24)):
            o = base + 16 * i
            no, w, _, _, arr, idx = struct.unpack_from('<iHBBII', b, o)
            e = b.index(b'\0', o + no)
            s.params.append(Param(b[o + no:e].decode('ascii'), w & 15, w >> 4 & 15, w >> 8 & 15, w >> 12 & 15, arr, idx))
        vo = 0x2C + u32(0x2C)
        s.inputs, s.queries, s.coord_types, s.half_tex_out, s.outputs = [], [], [], [], {}
        if s.frag:
            d = vo + 16 + u32(vo + 16)
            for i in range(struct.unpack_from('<H', b, vo + 12)[0]):
                a, res = struct.unpack_from('<II', b, d + 16 * i)
                if a & 0x4000F000 != 0xF000:
                    s.inputs.append((a >> 12 & 15, a & 0x30100000))       # (0..9 TEXCOORDn, 10 / 11 COLOR0 / 1, 12 fog, 13 WPOS), precision bits
                if a & 0x40F != 0xF:
                    s.queries.append((a & 0x40F, res))                    # (TEXCOORDn, sampler) sampled before the program runs
            code = 0x40 + u32(0x40)
            for (q,) in struct.iter_unpack('<Q', b[code:code + 8 * u32(0x3C)]):
                if q >> 59 == 0x1C:                                       # SMP: a texture read inside the program; bits 35-36 = coordinate type
                    s.coord_types.append(q >> 35 & 3)
        else:
            vo2, pack = u32(vo + 20), u32(vo + 24)
            s.outputs = {i: vo2 >> 3 * i & 7 for i in range(10) if vo2 >> 3 * i & 7}
            s.half_tex_out = [i for i in s.outputs if pack >> i & 1]

    def named(s, cat):
        return {p.name: p for p in s.params if p.cat == cat}


def check(g, cpp):
    bad = []
    spans = []
    for p in g.params:
        w = f'{p.name}: '
        if p.cat == 0:
            if p.name not in cpp.attrs: bad.append(w + 'attribute unknown to gxm_shader.cpp (kAt)')
            if p.index >= cpp.max_attr or p.index % 4: bad.append(w + f'register {p.index} (the C++ takes multiples of 4 below {cpp.max_attr})')
            if p.type != F32: bad.append(w + f'attribute type {p.type}, not F32')
        elif p.cat == 1:
            util = re.fullmatch(r'u_[a-h]', p.name)
            if p.name not in cpp.rows and not util: bad.append(w + 'uniform unknown to gxm_shader.cpp (kUni)'); continue
            if p.container != 14 or p.container != cpp.container: bad.append(w + f'container {p.container} (the C++ reads {cpp.container}, the default buffer is 14)')
            if p.type not in (F32, F16) or (p.type == F16 and p.name != 'u_tev'): bad.append(w + f'type {p.type}')
            if p.comps != 4: bad.append(w + f'{p.comps} components: rows are uploaded as vec4')
            top = 1 if util else cpp.rows[p.name]
            if p.rows > top or p.rows < 1 or (p.name == 'u_proj' and p.rows != 4): bad.append(w + f'{p.rows} rows, the front end has {top}')
            end = p.index + p.rows * (4 if p.type == F32 else 2)
            if end > g.uniform_words: bad.append(w + f'ends at word {end} of a {g.uniform_words}-word buffer')
            spans.append((p.index, end, p.name))
        elif p.cat == 2:
            if not re.fullmatch(r'u_tex[0-7]|u_src', p.name): bad.append(w + 'sampler unknown to gxm_shader.cpp')
            if p.index >= 16: bad.append(w + f'texture unit {p.index}')
        else:
            bad.append(w + f'parameter category {p.cat} (uniform buffers / auxiliary surfaces are never bound)')
    spans.sort()
    for a, b in zip(spans, spans[1:]):
        if b[0] < a[1]: bad.append(f'{a[2]} and {b[2]} overlap')
    if g.uniform_words and not spans: bad.append(f'{g.uniform_words} uniform words and no uniform parameter')
    units = {p.index for p in g.params if p.cat == 2}
    for t, res in g.queries:
        if res not in units: bad.append(f'samples unit {res} that has no named sampler')
        if t > 9: bad.append(f'texture coordinate source {t:#x}')
    for i, prec in g.inputs:
        # (input 8, TEXCOORD8, is the fog varying, gxm_shader.cpp SetupTranslator: a value near 0..1, unlike a texture coordinate)
        if i in (12, 14): bad.append(f'fragment input {i} is not one the vertex shaders write')
        if i <= 9 and i != 8 and prec: bad.append(f'TEXCOORD{i} reaches the program at reduced precision')
    if any(t != F32 for t in g.coord_types): bad.append('a texture read inside the program has a half / fixed coordinate')
    if g.half_tex_out: bad.append(f'half-float texture coordinates leave the vertex program: {g.half_tex_out}')
    return bad


def dump_texts(path):
    b = open(path, 'rb').read()
    if b[:8] != b'MHSHTXT1': raise SystemExit(f'{path}: not a GXV_SHADER_DUMP file')
    o = 24
    while o + 8 <= len(b):
        k, n = struct.unpack_from('<II', b, o)
        t = b[o + 8:o + 8 + n]
        o += 8 + (n + 3 & ~3)
        if k in (1, 2): yield k == 2, t[13:] if t.startswith(b'#version 100\n') else t


def check_text(g, frag, text):
    """The program against the text it was made from. The compiler may drop what is not used, never add."""
    t, bad = text.decode(), []
    if g.frag != frag: return ['stage differs from the text']
    dim = {n: int(d) if d else 1 for n, d in re.findall(r'uniform\s+\w+\s+(u_\w+)\s*(?:\[(\d+)\])?\s*;', t)}
    if 'u_proj' in dim: dim['u_proj'] = 4
    for p in g.params:
        if p.cat == 0:
            if not re.search(r'attribute\s+\w+\s+%s\s*;' % p.name, t): bad.append(f'{p.name} is not in the text')
        elif p.name not in dim: bad.append(f'{p.name} is not in the text')
        elif p.cat == 1 and p.rows > dim[p.name]: bad.append(f'{p.name}: {p.rows} rows, the text declares {dim[p.name]}')
    var = {int(n) for n in re.findall(r'varying\s+\w+\s+v_tex(\d)\s*;', t)} | ({8} if re.search(r'varying\s+\w+\s+v_fog\w*\s*;', t) else set())
    got = {i for i, _ in g.inputs if i <= 9} | {i for i, _ in g.queries} if frag else set(g.outputs)
    if got - var: bad.append(f'texture coordinate slots {sorted(got - var)} are not in the text')
    if not frag and var - got: bad.append(f'v_tex{sorted(var - got)} of the text are not written: a fragment program that reads them is refused')
    return bad


def main(argv):
    pack, texts, show, i = None, [], False, 1
    while i < len(argv):
        a = argv[i]
        if a == '--texts': i += 1; texts.append(argv[i])
        elif a == '--list': show = True
        elif a in ('-h', '--help'): print(__doc__); return 0
        else: pack = a
        i += 1
    pack = pack or os.path.join(ROOT, 'port', 'vita', 'shaderpack', 'mp5_gxp.pack')
    if xxh64(b'', 0) != 0xEF46DB3751D8E999 or xxh64(b'abc', 0) != 0x44BC2CF5AD770999: raise SystemExit('check_gxp_pack: xxh64 self test failed')
    cpp, errors = Cpp(), []
    ver, abi, ents = mkpack.read(pack)
    raw = os.path.getsize(pack)
    used = mkpack.HDR.size + sum(mkpack.ENT.size + (len(b) + 15 & ~15) for _, b in ents.values())
    if used != raw: errors.append(f'{raw - used} bytes are not whole, unique entries (torn tail or duplicates)')
    count = struct.unpack_from('<I', open(pack, 'rb').read(16), 8)[0]
    if count != len(ents): errors.append(f'header says {count} entries, {len(ents)} found')
    if ver != cpp.cache or abi != cpp.abi: errors.append(f'pack is version {ver} abi {abi:08x}, the sources make {cpp.cache} abi {cpp.abi:08x} [{cpp.abi_text}]: the console would reject the whole pack')
    progs, census = {}, collections.Counter()
    for h, (_, b) in sorted(ents.items()):
        try:
            g = progs[h] = Gxp(b)
        except (ValueError, struct.error, UnicodeDecodeError) as e:
            errors.append(f'{h:016x}: damaged program: {e}'); continue
        errors += [f'{h:016x} {"F" if g.frag else "V"} {m}' for m in check(g, cpp)]
        for p in g.params: census[('FV'[not g.frag], ('attribute', 'uniform', 'sampler')[p.cat] if p.cat < 3 else p.cat, p.name, 'type %d' % p.type, 'rows %d' % p.rows, 'at %d' % p.index if p.cat != 1 else '')] += 1
        for x in g.inputs: census[('F', 'input', x[0], hex(x[1]))] += 1
    for name, (frag, text) in cpp.util.items():
        h = cpp.hash(frag, text)
        if h not in progs: errors.append(f'utility shader {name} ({h:016x}) is not in the pack: a console without libshacccg cannot start or shows holes')
        else: errors += [f'{h:016x} {name}: {m}' for m in check_text(progs[h], frag, text)]
    if show:
        for k, n in sorted(census.items(), key=str): print(f'{n:5d}  ' + '  '.join(map(str, k)))
    seen = {}
    for path in texts:
        for frag, t in dump_texts(path): seen[cpp.hash(frag, t)] = (frag, t)
    have = [h for h in seen if h in progs]
    for h in have: errors += [f'{h:016x} text: {m}' for m in check_text(progs[h], *seen[h])]
    if texts: print(f'check_gxp_pack: {len(seen)} texts, {len(have)} of them in the pack and compared')
    for e in errors[:60]: print('check_gxp_pack: FAIL ' + e)
    if len(errors) > 60: print(f'check_gxp_pack: ... {len(errors) - 60} more')
    nf = sum(g.frag for g in progs.values())
    print(f'check_gxp_pack: {os.path.relpath(pack)}: {len(progs) - nf} vertex + {nf} fragment programs, {len(cpp.util)} utility shaders: ' + (f'{len(errors)} problems' if errors else 'OK'))
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
