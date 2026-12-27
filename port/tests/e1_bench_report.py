# E1 benchmark report: front-end ms/frame per overlay class from a host log with GXV_FEPROF=3 lines.  usage: e1_bench_report.py LOG SCENE TAG
import re, sys
log, scene, tag = sys.argv[1:4]
ovl = ''; reports = []; skip = 0; last_ovl = ''
rx_fe = re.compile(r'feprof: EXACT ([\d.]+) s, (\d+) frames .*front end in ProcessStream ([\d.]+) ms/frame \(([\d.]+) KB.*profiler: [\d.]+ clock reads/frame x [\d.]+ us = ([\d.]+) ms/frame')
rx_hit = re.compile(r'display-list cache per frame: geometry calls ([\d.]+) = hit ([\d.]+)')
for l in open(log, errors='replace'):
    m = re.search(r'\[ovl\] frame \d+: enter (\S+)', l)
    if m: ovl = m.group(1).lower(); skip = 2; continue
    m = rx_fe.search(l)
    if m:
        if skip: skip -= 1; continue
        fr = int(m.group(2)); ms = float(m.group(3)); prof = float(m.group(5))
        reports.append([ovl, fr, ms, prof, float(m.group(4)), None])
        continue
    m = rx_hit.search(l)
    if m and reports: reports[-1][5] = (float(m.group(2)), float(m.group(1)))
def sel(o): return o.startswith('w0') or o.startswith('w1') or o.startswith('w2') if scene == 'board' else (o.startswith('m5') or o.startswith('decathlon'))
rows = [r for r in reports if sel(r[0])]
if not rows: print('%-10s %-9s no samples (overlay never reached; see %s)' % (tag, scene, log)); sys.exit(0)
fr = sum(r[1] for r in rows)
fe = sum(r[1] * r[2] for r in rows) / fr; prof = sum(r[1] * r[3] for r in rows) / fr; kb = sum(r[1] * r[4] for r in rows) / fr
hit = [r[5] for r in rows if r[5]]
hr = (sum(h[0] for h in hit) / max(1e-9, sum(h[1] for h in hit))) if hit else 0
print('%-10s %-9s overlay %-12s frames %6d  front end %6.2f ms/frame (profiler overhead inside it %.2f ms; net %.2f)  FIFO %5.0f KB/frame  DL-cache hit %.0f%%'
      % (tag, scene, rows[-1][0], fr, fe, prof, fe - prof, kb, 100 * hr))
