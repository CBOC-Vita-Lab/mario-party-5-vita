#!/usr/bin/env python3
"""sync_modules.py: bring the decomp's committed module state (branch vita-port of /build/mp5) into this tree and
regenerate the list of linkable modules.

  1. files  src/REL/**, include/REL/**, include/datanum/**, include/messnum/**, configure.py, include/ovl_table.h and
     config/GP5E01_00/rels/*/symbols.txt are read with `git show vita-port:<path>` (committed state only).
     3-way merge against the previously synced commit (port/generated/sync_base; first run: merge-base of the port branch):
     our file unchanged since base -> take theirs; theirs unchanged -> keep ours (port edits such as TARGET_PC ifdefs survive);
     both changed -> git merge-file, conflicts reported (file left with markers only with --force; else ours is kept).
     Symbol lists go to port/generated/syms/<module>.txt (not into config/).
  2. each module is probed: every unit is compiled with the port flags (gcc -m32, g++ for C++ modules) and the defined
     function symbols are compared with the module's symbols.txt (type:function).  Module is OK when all units compile and
     no function is missing.  Result -> port/generated/modules_ok.txt  (+ modules_status.txt with the reason per module).
     Probe results are cached by content hash of the module's sources + headers dir stamp.
usage: sync_modules.py [--no-sync] [--no-probe] [--only M,M] [--jobs N] [--force]
"""
import os, re, subprocess, sys, hashlib, json, tempfile, shutil
from concurrent.futures import ThreadPoolExecutor

PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DECOMP = os.environ.get('MP5_DECOMP', '/build/mp5')
BRANCH = os.environ.get('MP5_DECOMP_BRANCH', 'vita-port')
GEN = os.path.join(PORT, 'port', 'generated')
args = sys.argv[1:]
def opt(n): return n in args
def optv(n, d=None):
    return args[args.index(n) + 1] if n in args else d

def git(*a, text=True):
    return subprocess.run(['git', '-C', DECOMP] + list(a), capture_output=True, text=text)

_cf = None
def show(rev, path):
    """content of <rev>:<path> via one persistent `git cat-file --batch` (committed state only), None if absent"""
    global _cf
    if _cf is None:
        _cf = subprocess.Popen(['git', '-C', DECOMP, 'cat-file', '--batch'], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    _cf.stdin.write(f'{rev}:{path}\n'.encode()); _cf.stdin.flush()
    hdr = _cf.stdout.readline().split()
    if len(hdr) < 3 or hdr[1] != b'blob':
        return None
    n = int(hdr[2]); data = _cf.stdout.read(n); _cf.stdout.read(1)
    return data

SYNC_DIRS = ['src/REL', 'include/REL', 'include/datanum', 'include/messnum']
SYNC_FILES = ['configure.py', 'include/ovl_table.h']

def sync():
    os.makedirs(GEN, exist_ok=True)
    head = git('rev-parse', BRANCH).stdout.strip()
    bf = os.path.join(GEN, 'sync_base')
    if os.path.exists(bf):
        base = open(bf).read().strip()
    else:
        base = git('merge-base', 'port', BRANCH).stdout.strip()
    print(f'sync: {BRANCH}={head[:10]} base={base[:10]}')
    paths = list(SYNC_FILES)
    for d in SYNC_DIRS:
        paths += git('ls-tree', '-r', '--name-only', head, d).stdout.split('\n')
    paths = [p for p in paths if p]
    stats = {'new': 0, 'updated': 0, 'merged': 0, 'kept': 0, 'conflict': 0, 'same': 0}
    conflicts = []
    for p in paths:
        theirs = show(head, p)
        if theirs is None: continue
        dst = os.path.join(PORT, p)
        ours = open(dst, 'rb').read() if os.path.exists(dst) else None
        basec = show(base, p)
        if ours is None:
            os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(theirs); stats['new'] += 1; continue
        if ours == theirs: stats['same'] += 1; continue
        if basec is not None and ours == basec:
            open(dst, 'wb').write(theirs); stats['updated'] += 1; continue
        if basec is not None and theirs == basec:
            stats['kept'] += 1; continue
        # both changed (or no base): 3-way merge
        with tempfile.TemporaryDirectory() as td:
            fo, fb, ft = (os.path.join(td, n) for n in 'obt')
            open(fo, 'wb').write(ours); open(fb, 'wb').write(basec or b''); open(ft, 'wb').write(theirs)
            r = subprocess.run(['git', 'merge-file', '-p', fo, fb, ft], capture_output=True)
            if r.returncode == 0:
                open(dst, 'wb').write(r.stdout); stats['merged'] += 1
            else:
                stats['conflict'] += 1; conflicts.append(p)
                if opt('--force'): open(dst, 'wb').write(r.stdout)
    # files removed upstream (and unchanged here) are left alone: harmless.
    # symbol lists
    os.makedirs(os.path.join(GEN, 'syms'), exist_ok=True)
    for l in git('ls-tree', '-r', '--name-only', head, 'config/GP5E01_00/rels').stdout.split('\n'):
        m = re.match(r'config/GP5E01_00/rels/([^/]+)/symbols\.txt$', l)
        if m:
            open(os.path.join(GEN, 'syms', m.group(1) + '.txt'), 'wb').write(show(head, l))
    if not conflicts:
        open(bf, 'w').write(head + '\n')
    print('sync:', stats)
    for c in conflicts: print('  CONFLICT (ours kept):', c)
    return conflicts

# ---------------------------------------------------------------------------------------------------------------------
def parse_configure():
    cfg = open(os.path.join(PORT, 'configure.py')).read()
    mods = {}
    for m in re.finditer(r'\bRel(Cpp)?\(\s*"([^"]+)",\s*objects=\{(.*?)\},\s*\)', cfg, re.S):
        srcs = re.findall(r'Object\(\s*\w+\s*,\s*"(REL/[^"]+)"\s*\)', m.group(3))
        mods[m.group(2)] = (srcs, bool(m.group(1)))
    return mods

def casefix():
    """directory with REL/<name> in every spelling of the case-insensitive module directory names (as port/CMakeLists.txt)"""
    base = os.path.join(GEN, 'casefix', 'REL'); os.makedirs(base, exist_ok=True)
    rel = os.path.join(PORT, 'src', 'REL')
    for d in os.listdir(rel):
        if not os.path.isdir(os.path.join(rel, d)): continue
        names = {d, d.lower(), re.sub(r'(?i)dll$', 'Dll', d), re.sub(r'(?i)dll$', 'dll', d), re.sub(r'(?i)dll$', 'DLL', d)}
        for n in names:
            l = os.path.join(base, n)
            if not os.path.lexists(l): os.symlink(os.path.join(rel, d), l)
    return os.path.join(GEN, 'casefix')

def flags():
    """compile flags of the port build, taken from the configured build tree's compile_commands if present"""
    inc = [f'-I{PORT}/port/include', f'-I{PORT}/port/config', f'-I{PORT}/port/vita/src/ui', f'-I{PORT}/port/net/ui', f'-I{PORT}/port/third_party', f'-I{PORT}/src', '-I' + casefix()]  # same dirs as MP5_INCS in port/CMakeLists.txt
    for a in ('/build/mp5/build/GP5E01_00/include', f'{PORT}/build/GP5E01_00/include'):
        if os.path.exists(a + '/ank8x8_4b.inc'): inc.append('-I' + a); break
    # audio include dirs (musyx) come first
    inc = [f'-I{PORT}/port/audio'] + inc
    mus = subprocess.run(['sh', '-c', f"grep -o '\\-I[^ ]*musyx[^ ]*' {PORT}/build/host32/build.ninja | sort -u | head -5"], capture_output=True, text=True).stdout.split()
    inc = mus + inc
    d = ['MUSY_TARGET=MUSY_TARGET_PC', 'TARGET_PC=1', 'BYTESWAPPING=1', 'TARGET_HOST=1', 'VERSION=0', 'MUSY_VERSION_MAJOR=1',
         'MUSY_VERSION_MINOR=5', 'MUSY_VERSION_PATCH=4', 'GXSetArray=port_GXSetArray', 'MTX_USE_C=1']
    return ['-m32', '-fno-pie', '-funsigned-char', '-fno-strict-aliasing', '-fwrapv', '-ffp-contract=off', '-fpermissive', '-w',
            '-include', f'{PORT}/port/include/port/pc_compat.h', '-idirafter', f'{PORT}/include'] + inc + ['-D' + x for x in d]

def probe_module(name, srcs, cxx, fl, tmp):
    """returns (ok, reason)"""
    files = [s for s in srcs]
    if not files: return False, 'no sources in configure.py'
    syms = set()
    symf = os.path.join(GEN, 'syms', name + '.txt')
    want = []
    if os.path.exists(symf):
        for l in open(symf):
            m = re.match(r'^(\S+)\s*=\s*\.text:\S+;\s*//\s*type:function', l)
            if m and not re.search(r'[$@<>]|^lbl_', m.group(1)): want.append(m.group(1))
    missing_units, placeholder = [], []
    for s in files:
        p = os.path.join(PORT, 'src', s)
        if not os.path.exists(p): missing_units.append(s); continue
        txt = open(p, errors='replace').read()
        if 'Placeholder: not decompiled' in txt and len(txt.strip().splitlines()) <= 2: placeholder.append(s); continue
        out = os.path.join(tmp, name + '_' + os.path.basename(s) + '.o')
        # casefix-style includes: the build's casefix dir covers REL/<x>; use it
        cc = ['g++', '-std=gnu++20', '-fno-access-control', '-x', 'c++'] if cxx else ['gcc', '-std=gnu11', '-x', 'c']
        r = subprocess.run(cc + fl + ['-c', p, '-o', out], capture_output=True, text=True)
        if r.returncode != 0:
            err = [l for l in r.stderr.splitlines() if 'error' in l][:1]
            return False, f'compile error in {s}: {err[0][:160] if err else "?"}'
        nm = subprocess.run(['nm', '--defined-only', out], capture_output=True, text=True).stdout
        for l in nm.splitlines():
            q = l.split()
            if len(q) == 3 and q[1] in 'TtWw': syms.add(q[2])
    if placeholder: return False, f'{len(placeholder)} placeholder unit(s) ({os.path.basename(placeholder[0])}...)'
    if missing_units: return False, f'missing source file {missing_units[0]}'
    if cxx:
        # C++ modules: symbols.txt has MWCC-mangled and fn_1_X names; GCC mangles differently, so only C-linkage names can be compared.
        want = [w for w in want if not re.match(r'^fn_\d+_[0-9A-F]+$', w) and '__' not in w]
    want = [w for w in want if w not in ('fabs', 'fabsf', 'sqrt', 'sqrtf', 'sinf', 'cosf', 'atan2f')]  # MWCC out-of-line libm copies; GCC inlines or uses libm
    miss = [w for w in want if w not in syms]
    if miss: return False, f'{len(miss)}/{len(want)} functions missing (e.g. {miss[0]})'
    return True, f'ok ({len(want)} functions)'

def probe():
    mods = parse_configure()
    only = optv('--only')
    if only: mods = {k: v for k, v in mods.items() if k.lower() in [x.lower() for x in only.split(',')]}
    fl = flags()
    tmp = tempfile.mkdtemp(prefix='mp5probe')
    cache_f = os.path.join(GEN, 'probe_cache.json')
    cache = json.load(open(cache_f)) if os.path.exists(cache_f) and not only else {}
    def key(name, srcs):
        h = hashlib.sha1()
        for s in sorted(srcs):
            p = os.path.join(PORT, 'src', s)
            if os.path.exists(p): h.update(open(p, 'rb').read())
        h.update(hashlib.sha1(subprocess.run(['sh', '-c', f'cat {PORT}/include/*.h {PORT}/include/game/*.h {PORT}/include/datanum/*.h {PORT}/include/REL/*.h 2>/dev/null | sha1sum'], capture_output=True, text=True).stdout.encode()).digest())
        sf = os.path.join(GEN, 'syms', name + '.txt')
        if os.path.exists(sf): h.update(open(sf, 'rb').read())
        h.update(b'probe-v2')
        return h.hexdigest()
    res = {}
    def one(item):
        name, (srcs, cxx) = item
        k = key(name, srcs)
        if cache.get(name, {}).get('key') == k and not opt('--reprobe'):
            return name, cache[name]['ok'], cache[name]['why'], k
        ok, why = probe_module(name, srcs, cxx, fl, tmp)
        return name, ok, why, k
    with ThreadPoolExecutor(int(optv('--jobs', os.cpu_count() or 4))) as ex:
        for name, ok, why, k in ex.map(one, sorted(mods.items())):
            res[name] = {'ok': ok, 'why': why, 'key': k}
    shutil.rmtree(tmp, ignore_errors=True)
    if not only:
        json.dump(res, open(cache_f, 'w'), indent=0)
        okl = sorted(n for n, v in res.items() if v['ok'])
        open(os.path.join(GEN, 'modules_ok.txt'), 'w').write('\n'.join(okl) + '\n')
        with open(os.path.join(GEN, 'modules_status.txt'), 'w') as f:
            for n in sorted(res): f.write(f"{n:20s} {'OK  ' if res[n]['ok'] else 'STUB'} {res[n]['why']}\n")
        print(f'probe: {len(okl)} of {len(res)} modules complete -> port/generated/modules_ok.txt')
    else:
        for n, v in res.items(): print(n, v['ok'], v['why'])

if __name__ == '__main__':
    if not opt('--no-sync'):
        c = sync()
    if not opt('--no-probe'):
        probe()
