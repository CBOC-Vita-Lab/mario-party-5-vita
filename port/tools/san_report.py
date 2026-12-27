#!/usr/bin/env python3
"""san_report.py <mp5_host32 built with MP5_SANITIZE> <log>...   one list of what the sanitizers and the id guards found.

Reads logs of runs with symbolize=0, looks every address up once (addr2line) and prints each different place with its kind, its trace and how many logs have it."""
import re, subprocess, sys

exe, *logs = [a for a in sys.argv[1:] if a != '-s']
found, seen = [], {}
pcre = re.compile(r'^\s+#(\d+) (0x[0-9a-f]+)')
for lg in logs:
    cur = None
    for l in open(lg, errors='replace'):
        m = re.search(r'ERROR: AddressSanitizer: (\S+)', l)
        u = re.search(r'^(\S+?:\d+:\d+): runtime error: (.*)', l)
        g = re.match(r'^\[id\] (.*): not there', l)
        f = re.search(r'\[host\] (fatal signal .*|HANG.*)', l)
        if m or u or g or f:
            cur = {'kind': 'ASAN ' + m[1] if m else 'UB ' + re.sub(r'.*/src/', 'src/', u[1]) + ' ' + u[2] if u else 'ID ' + g[1] if g else 'DIED ' + f[1], 'st': [], 'n': 0, 'log': lg, 'extra': ''}
            found.append(cur); continue
        if cur is None: continue
        p = pcre.match(l)
        if p:
            if int(p[1]) == 0: cur['n'] += 1
            if cur['n'] <= 1 and len(cur['st']) < 9: cur['st'].append(p[2])
        elif re.match(r'^(READ|WRITE) of size', l) or 'is located' in l:
            cur['extra'] += ' | ' + re.sub(r'( at)? 0x[0-9a-f]+ ?', '', re.sub(r'( at pc| thread).*', '', l.strip()))
pcs = sorted({p for c in found for p in c['st']})
name = {}
if pcs:
    adj = ['0x%x' % (int(p, 16) - 1) for p in pcs]
    out = subprocess.run(['addr2line', '-f', '-C', '-e', exe], input='\n'.join(adj), text=True, capture_output=True).stdout.splitlines()
    for i, p in enumerate(pcs):
        name[p] = out[2 * i] + ' ' + re.sub(r'^.*/(src|port|build)/', '', out[2 * i + 1])
for c in found:
    if any(re.search(r'vgx::|vgx_|gx_glue', name[p]) for p in c['st'][:2]): continue   # the renderer reads a block that is queued to be freed: by design (memory.c)
    st = [name[p] for p in c['st'] if not re.search(r'sanitizer|PortIdBad|__interceptor|^\?\?|asan_|^report ', name[p])]
    k = re.sub(r'index -?\d+', 'index N', c['kind']) + '|' + '|'.join(st[:2])
    if k in seen: seen[k]['logs'].add(c['log'])
    else: seen[k] = dict(c, st=st, logs={c['log']})
short = '-s' in sys.argv
for k, c in seen.items():
    if re.search(r"for type '[^']*\[1\](\[\d+\])*'", c['kind']): continue   # x[1] at the end of a struct: longer in the allocation
    if short:
        print(f"{c['kind']}{re.sub(r'of size ', '', c['extra'])} [{len(c['logs'])}] " + ' < '.join(re.sub(r' \(discriminator.*?\)|^.*\(.*\)(?= )', '', s) for s in c['st'][:4] if 'PrcEntry' not in s and 'san_entry' not in s))
        continue
    print(f"\n## {c['kind']}{c['extra']}   [{len(c['logs'])} logs: {sorted(c['logs'])[0].split('/')[-1]}]")
    for s in c['st'][:7]: print('   ', s)
print(f'\n{len(seen)} places')
