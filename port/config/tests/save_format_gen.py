#!/usr/bin/env python3
"""Fixture generator for save_format_test.sh: reads the save structs of include/game/gamework.h and writes
  fx_types.h   the struct block itself (standalone, for the PowerPC compile)
  fx_data.inc  static initialisers that give every member of every struct its own pseudo-random value
usage: save_format_gen.py gamework.h outdir"""
import hashlib
import re
import sys

SIZE = {'u8': 8, 's8': 8, 'char': 8, 'u16': 16, 's16': 16, 'u32': 32, 's32': 32, 'OSTime': 64}
CONST = {'GW_STAT_LEN': 52}

src = open(sys.argv[1]).read()
block = src[src.index('typedef struct GwPlayer_s'):src.index('} GWSDCOMMON;') + len('} GWSDCOMMON;')]
structs = {}
for m in re.finditer(r'typedef struct \w+ \{(.*?)\} (\w+);', block, re.S):
    members = []
    for line in m.group(1).split('\n'):
        line = line.split('//')[0].strip()
        if not line:
            continue
        mm = re.match(r'^(\w+)\s+(\w+)((?:\[\w+\])*)\s*(?::\s*(\d+))?;$', line)
        if not mm:
            sys.exit('save_format_gen: cannot parse member: ' + line)
        dims = [CONST.get(d) or int(d) for d in re.findall(r'\[(\w+)\]', mm.group(3))]
        members.append((mm.group(1), mm.group(2), dims, int(mm.group(4)) if mm.group(4) else None))
    structs[m.group(2)] = members


def value(path, bits):
    v = int.from_bytes(hashlib.sha256(path.encode()).digest()[:8], 'big')
    return v & ((1 << bits) - 1)


def init(type_, path, dims, width):
    if dims:
        return '{' + ','.join(init(type_, '%s[%d]' % (path, i), dims[1:], width) for i in range(dims[0])) + '}'
    if type_ in structs:
        return '{' + ','.join('.%s=%s' % (n, init(t, path + '.' + n, d, w)) for t, n, d, w in structs[type_]) + '}'
    v = value(path, width or SIZE[type_])
    if type_ in ('s8', 'char', 's16', 's32', 'OSTime') and width is None and v >= 1 << (SIZE[type_] - 1):
        return '(%s)0x%XULL' % (type_, v)
    return '0x%XULL' % v


def array(type_, name, dims):
    total = 1
    for d in dims:
        total *= d
    return '%s %s%s FX_SECTION(%s) = %s;\n' % (type_, name, ''.join('[%d]' % d for d in dims), name, init(type_, name, dims, None))


open(sys.argv[2] + '/fx_types.h', 'w').write('#define GW_STAT_LEN 52\n' + block + '\n')
out = array('GWCOMMON', 'fx_common', [3])
out += array('GWSYSTEM', 'fx_system', [3, 2])          # [slot][0 = party board, 1 = story]
out += array('GWPLAYER', 'fx_player', [3, 2, 4])
out += array('GWSDCOMMON', 'fx_sd', [3])
open(sys.argv[2] + '/fx_data.inc', 'w').write(out)
