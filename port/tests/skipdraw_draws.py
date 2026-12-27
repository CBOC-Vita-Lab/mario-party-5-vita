#!/usr/bin/env python3
# Pictures of a run with undrawn steps against the same run with every step drawn (port/tests/skipdraw_test.sh).
# usage: skipdraw_draws.py <full.draws> <full.steps> <skip.draws> <skip.steps>
#   .draws = MP5_DRAWDIGEST with MP5_DRAWDIGEST_CONTENT=1 ("<n> <draws> <hash>" per picture), .steps = MP5_SKIP_STEP_LOG
# Every drawn step's picture must equal the full run's picture of the same step (so none is empty that should not be).
import sys

def draws(path):
    return [(int(p[1]), p[2]) for p in (l.split() for l in open(path) if not l.startswith(' ')) if len(p) == 3]

def steps(path):
    return [int(l.split()[1]) for l in open(path) if len(l.split()) == 2]

full, fsteps, got, gsteps = draws(sys.argv[1]), steps(sys.argv[2]), draws(sys.argv[3]), steps(sys.argv[4])
undrawn = sum(gsteps)
if not full or not got or not undrawn:
    sys.exit("FAIL: nothing to compare (full %d pictures, skip %d pictures, %d undrawn steps)" % (len(full), len(got), undrawn))
# pictures made before the first step (boot) come first in both runs
lead = len(full) - len(gsteps)
best = None
for b in (lead, lead - 1, lead + 1):
    drop = {b + i for i, s in enumerate(gsteps) if s}
    want = [p for i, p in enumerate(full) if i not in drop]
    if abs(len(want) - len(got)) > 1:      # the run can end between a step and its picture
        continue
    bad = [(i, w, g) for i, (w, g) in enumerate(zip(want, got)) if w != g]
    if best is None or len(bad) < len(best[0]):
        best = (bad, b)
if best is None:
    sys.exit("FAIL: %d pictures, expected about %d (full %d - %d undrawn)" % (len(got), len(full) - undrawn, len(full), undrawn))
bad, _ = best
empty = [i for i, w, g in bad if g[0] == 0 and w[0] > 0]
print("pictures %d/%d, undrawn steps %d, draws in drawn pictures %d, pictures with draws %d, differing %d, wrongly empty %d"
      % (len(got), len(full), undrawn, sum(d for d, _ in got), sum(1 for d, _ in got if d), len(bad), len(empty)))
if bad:
    i, w, g = bad[0]
    sys.exit("FAIL: drawn picture %d differs: full %d draws %s, skip %d draws %s" % (i, w[0], w[1], g[0], g[1]))
if not any(d for d, _ in got):
    sys.exit("FAIL: no drawn picture has any draw")
print("PASS draws")
