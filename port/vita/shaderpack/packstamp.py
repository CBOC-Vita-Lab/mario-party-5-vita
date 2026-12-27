#!/usr/bin/env python3
"""Does the shader pack still belong to the shader generator?  mp5_gxp.stamp (beside the pack) records what the pack was made from.

  packstamp.py check    exit 0: nothing changed; 1: says what changed (run by port/cmake/vita.cmake, a warning, and by build-release.sh, an error)
  packstamp.py write    after a new pack (MP5_HARVEST_COMPILE) or after showing with packcheck.py that the pack still covers the console's texts

Three things are recorded.  abi: the word in the pack's header (translator, generator version, compiler options); a pack with another one is refused as
a whole.  profile: the vgx profile word under the console's GXV_* switches; with another one the game writes other texts.  generator: a hash of the
files that write the shader texts, comments left out; an edit there may change texts without either of the other two moving.
The pack is keyed by the text of each shader, so a change anywhere else in the game leaves every entry valid (a new way of drawing only adds misses).
"""
import hashlib, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'port', 'tools', 'release'))
from check_gxp_pack import Cpp, src

GENERATOR = ['port/gx/vgx/vgx/src/vgx_shadergen.cpp', 'port/gx/vgx/vgx/src/vgx_shadergen.h']

def switches():
    host = src('port', 'vita', 'src', 'vgx_host_vita_mp5.cpp')
    env = {}
    glue = src('port', 'gx', 'sdk-gx', 'port', 'gx_glue.cpp')
    for text, table in ((host, 'kGxmShaderCuts2'), (host, 'kGxmShaderCuts'), (glue, 'kGxm')):      # setenv(..., 0): the first one set wins
        body = text[text.index(table + '[][2]'):]
        for k, v in re.findall(r'\{"(GXV_\w+)", "([^"]*)"\}', body[:body.index('};')]):
            env.setdefault(k, v)
    for k in re.findall(r'"(GXV_\w+)"', re.search(r'kOff\[\]\s*=\s*\{([^}]*)\}', host).group(1)):
        env[k] = '0'
    return env

def profile_word():
    gen_h = src('port', 'gx', 'vgx', 'vgx', 'src', 'vgx_shadergen.h')
    env, h = switches(), 14695981039346656037
    def mix(s):
        nonlocal h
        for c in s.encode():
            h = ((h ^ c) * 1099511628211) & ((1 << 64) - 1)
    for macro, always in (('VGX_TEXT_SWITCHES', True), ('VGX_TEXT_SWITCHES_OPT', False)):
        body = re.search(r'#define ' + macro + r'\(X\)((?:.*\\\n)*.*)', gen_h).group(1)
        for name, dflt in re.findall(r'X\("(\w+)", "([^"]*)"\)', body):
            v = env.get(name) or dflt
            if always or v != dflt:
                mix(f'{name}={v}\n')
    mix('gen=%s\n' % re.search(r'kShaderGenVersion\s*=\s*(\d+)', gen_h).group(1))
    return h

def generator_hash():
    h = hashlib.sha256()
    for f in GENERATOR:
        t = re.sub(r'/\*.*?\*/', ' ', src(*f.split('/')), flags=re.S)
        t = re.sub(r'(?m)^((?:[^"\n]|"(?:[^"\\\n]|\\.)*")*?)//.*$', r'\1', t)      # // comments, not the ones inside a string
        h.update(' '.join(t.split()).encode())
    return h.hexdigest()[:16]

def main(argv):
    mode = argv[1] if len(argv) > 1 else 'check'
    pack, stamp = os.path.join(HERE, 'mp5_gxp.pack'), os.path.join(HERE, 'mp5_gxp.stamp')
    now = {'abi': '%08x' % Cpp().abi, 'profile': '%016x' % profile_word(), 'generator': generator_hash()}
    head = struct.unpack('<4I', open(pack, 'rb').read(16))
    packabi = '%08x' % head[3]
    if mode == 'write':
        if packabi != now['abi']:
            print(f'packstamp: the pack has abi {packabi}, the sources {now["abi"]}: make a new pack first'); return 1
        open(stamp, 'w').write(''.join(f'{k} {v}\n' for k, v in now.items()))
        print(f'{stamp}: ' + ', '.join(f'{k} {v}' for k, v in now.items())); return 0
    bad = []
    if packabi != now['abi']:
        bad.append(f'abi: the pack is {packabi}, this build {now["abi"]}: the console REFUSES THE WHOLE PACK')
    rec = dict(l.split() for l in open(stamp)) if os.path.exists(stamp) else {}
    if not rec:
        bad.append('no mp5_gxp.stamp beside the pack')
    elif rec.get('profile') != now['profile']:
        bad.append(f'shader switches / generator version changed (profile {rec.get("profile")} -> {now["profile"]}): pack entries will be missed')
    elif rec.get('generator') != now['generator']:
        bad.append('the shader generator source changed: its texts may differ from the pack\'s (compare with tour.sh + packcheck.py)')
    if bad:
        print('SHADER PACK DOES NOT MATCH:\n  ' + '\n  '.join(bad) + '\n  see port/vita/shaderpack/README.md; "packstamp.py write" once the pack is right')
        return 1
    print(f'packstamp: the pack ({head[2]} programs) matches the generator')
    return 0

if __name__ == '__main__':
    sys.exit(main(sys.argv))
