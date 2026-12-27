#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Cost traces for skipctl_test.c out of console logs:  pace_traces.py NAME=log.txt ... > port/tests/pace_traces.h
One row per second of the log ([stat] + [perf] + [cadence] lines).  Work of the game thread without its waits; the log has the mean over all steps, the
cost of an undrawn one is taken as logic + motion + 1.5 ms (its walk without draws), the rest belongs to the drawn ones.  A step of more than 20 ms
above the mean drawn one with its wait is kept as a spike."""
import re, sys
print("/* made by pace_traces.py from console logs of 22 Dec 2026 (pics/t22): us per drawn step, undrawn step (both without waiting), front end, back end, finisher\n"
      " * and GPU per picture, the second's longest step (0: nothing unusual), a new scene starts here, and what the panel showed: pictures, even %, step to panel in\n"
      " * tenths of a refresh */")
print("typedef struct PaceRow { unsigned short drawn, undrawn, fe, be, fin, gpu; unsigned spike; unsigned char scene, was_shown, was_even, was_delay; } PaceRow;")
names = []
for a in sys.argv[1:]:
    name, path = a.split("=", 1)
    rows, cur, scene = [], {}, 0
    for l in open(path, errors="replace"):
        if re.search(r"\[ovl\] frame \d+: enter", l): scene = 1
        m = re.search(r"speed (\d+)%  drawn (\d+) undrawn (\d+)", l)
        if m: cur = {"sp": int(m[1]), "nd": int(m[2]), "nu": int(m[3]), "shown": 0, "even": 0, "delay": 0, "ren": 0, "gpu": 0}
        m = re.search(r"\[cadence\] shown ([\d.]+)/s aim \d+ even (\d+)%.*step to panel ([\d.]+) .*renderer ([\d.]+) gpu ([\d.]+)", l)
        if m and cur: cur["shown"], cur["even"], cur["delay"], cur["ren"], cur["gpu"] = float(m[1]), int(m[2]), float(m[3]), float(m[4]), float(m[5])
        m = re.search(r"work ms mean ([\d.]+) max ([\d.]+)", l)
        if m and cur: cur["w"], cur["mx"] = float(m[1]), float(m[2])
        m = re.search(r"\[perf\] ovl.*logic=([\d.]+) motion=([\d.]+).*other=([\d.]+)", l)
        if m and "w" in cur:
            cur["base"] = sum(map(float, m.groups()))
            cur["blk"] = float(re.search(r"blocked=([\d.]+)", l)[1])
        m = re.search(r"back-end-cpu=([\d.]+) vgx-front-end-cpu=([\d.]+) vgx-finishing-cpu=([\d.]+)", l)
        if m and "base" in cur:
            nd, nu = max(cur["nd"], 1), cur["nu"]; n = nd + nu; k = n / nd
            be, fe, fin = (float(x) * k for x in m.groups())
            wait = cur["blk"] * n
            total, mx = cur["w"] * n - wait, cur["mx"]
            und = min(cur["base"] + 1.5, total / n)
            spike = 0
            if mx > 100:                                   # a load: its step apart, and not in the base either
                rest = max((total - mx) / max(n - 1, 1), 0.3)
                und = min(und, rest)
                d = (total - mx - nu * und) / max(nd - 1, 1); spike = mx
            else:
                d = (total - nu * und) / nd
                if mx > d + wait / nd + 20: spike = mx
            rows.append((max(d, und), und, max(fe, cur["ren"]) if cur["ren"] < 2 * fe else fe, be, fin, cur["gpu"], spike, scene, cur))
            scene, cur = 0, {}
    print("static const PaceRow kTrace_%s[] = {" % name)
    for r in rows:
        us = [min(int(v * 1000), 65000) for v in r[:6]]
        c = r[8]
        print("  {%s,%d,%d,%d,%d,%d}," % (",".join(map(str, us)), int(r[6] * 1000), r[7], min(round(c["shown"]), 255), c["even"], min(round(c["delay"] * 10), 255)))
    print("};")
    names.append(name)
print("static const struct { const char* name; const PaceRow* row; int n; } kTraces[] = {")
for n in names: print('  { "%s", kTrace_%s, (int) (sizeof kTrace_%s / sizeof kTrace_%s[0]) },' % (n, n, n, n))
print("};")
