#!/usr/bin/env python3
"""Compare two MP5_NET_DIGEST_LOG files of consoles that entered a session at different game frames (M0-7).
usage: digest_align.py A.dig B.dig [OVL_FIELD_VALUE_FRAME_A OVL_FRAME_B]
Aligns B to A on the first frame where the 'ovl' field (index 0) changes to the session overlay (the second change after boot), rebuilds the per-field
state from the 'D' lines, and prints the first aligned frame where any field hash differs and the field names. Exit 0 identical over the common range."""
import sys
def load(path):
    D, N, L = {}, {}, {}
    for line in open(path):
        t = line.split()
        if not t: continue
        if t[0] == "N": N[t[1]] = t[2]
        elif t[0] == "D": D[int(t[1])] = dict(x.split(":") for x in t[2:])
        elif t[0] == "L": L[int(t[1])] = t[2]
    return D, N, L
A, NA, LA = load(sys.argv[1]); B, NB, LB = load(sys.argv[2])
def ovl_changes(D): return [f for f in sorted(D) if "0" in D[f]]
ca, cb = ovl_changes(A), ovl_changes(B)
if len(sys.argv) >= 5: fa, fb = int(sys.argv[3]), int(sys.argv[4])
else:
    # the overlay change into mdparty = the change after the one into mdsel (boot, file select, mdsel, mdparty...): use the last common index count
    k = min(len(ca), len(cb)); fa, fb = ca[k - 1], cb[k - 1]
    # find the change index where both consoles first have the same sequence position of mdparty: take the 4th change (boot->filesel->mdsel->mdparty)
    fa, fb = ca[3], cb[3]
off = fa - fb
print("align: A frame %d == B frame %d (offset %d)" % (fa, fb, off))
sa, sb = {}, {}
last = None
ia = sorted(A); ib = sorted(B)
def state_at(D, upto, st, it, pos):
    while pos[0] < len(it) and it[pos[0]] <= upto:
        st.update(D[it[pos[0]]]); pos[0] += 1
pa, pb = [0], [0]
first = None
maxf = min(max(LA), max(LB) + off)
for f in range(fa, maxf + 1):
    state_at(A, f, sa, ia, pa); state_at(B, f - off, sb, ib, pb)
    keys = set(sa) | set(sb)
    diff = [k for k in keys if sa.get(k) != sb.get(k)]
    if diff and f >= fa:
        diff.sort(key=int)
        print("first difference at A frame %d (B frame %d), session frame %d:" % (f, f - off, f - fa))
        for k in diff[:25]:
            print("   field %s %s: A %s B %s" % (k, NA.get(k, "?"), sa.get(k), sb.get(k)))
        if len(diff) > 25: print("   ... %d more" % (len(diff) - 25))
        sys.exit(1)
print("IDENTICAL from the session start over %d frames" % (maxf - fa + 1))
