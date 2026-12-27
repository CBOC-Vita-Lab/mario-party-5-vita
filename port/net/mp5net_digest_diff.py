#!/usr/bin/env python3
"""Compare two MP5_NET_DIGEST_LOG files: prints IDENTICAL, or the first differing frame and the fields that differ there.
usage: mp5net_digest_diff.py A.log B.log        (exit 0 identical, 1 different)
The logs hold "L frame hash" per frame, "D frame idx:tag ..." for the fields that changed that frame, "H" heavy lines and "P" poke notes.
Field names come from the "N idx name" lines in the log header (object slots are obj[idx-objbase])."""
import sys

def load(path):
    L, D, H, P, hdr, N = {}, {}, {}, {}, "", {}
    for line in open(path):
        t = line.split()
        if not t: continue
        if t[0] == "#":
            if "digest v1" in line: hdr = line.strip()
        elif t[0] == "N": N[t[1]] = t[2]
        elif t[0] == "L": L[int(t[1])] = t[2]
        elif t[0] == "D": D[int(t[1])] = dict(x.split(":") for x in t[2:])
        elif t[0] == "H": H[int(t[1])] = " ".join(t[2:])
        elif t[0] == "P": P[int(t[1])] = t[2]
    base = int(hdr.split('objbase=')[1].split()[0]) if 'objbase=' in hdr else 1 << 30
    return L, D, H, P, hdr, N, base

def main():
    if len(sys.argv) != 3:
        print(__doc__); return 2
    A, B = load(sys.argv[1]), load(sys.argv[2])
    la, lb = A[0], B[0]
    def name(i):
        return A[5].get(i) or B[5].get(i) or ('obj[%d]' % (int(i) - A[6]) if int(i) >= A[6] else i)
    for f in sorted(set(la) | set(lb)):
        if la.get(f) != lb.get(f):
            print("DIFFERENT: first differing frame %d (A %s, B %s)" % (f, la.get(f), lb.get(f)))
            da, db = A[1].get(f, {}), B[1].get(f, {})
            idx = sorted((i for i in set(da) | set(db) if da.get(i) != db.get(i)), key=int)
            for p in (A[3], B[3]):
                if f in p: print("  test poke at this frame: %s" % p[f])
            if idx:
                print("  fields that changed differently at this frame (index: A tag / B tag): " + ", ".join("%s (%s): %s / %s" % (i, name(i), da.get(i, "-"), db.get(i, "-")) for i in idx))
            else:
                print("  no changed-field lines differ at this frame (a field changed in both with the same low bits, or a state outside the field list)")
            return 1
    ha, hb = A[2], B[2]
    for f in sorted(set(ha) | set(hb)):
        if ha.get(f) != hb.get(f):
            print("DIFFERENT: heavy digest differs at frame %d (A %s, B %s)" % (f, ha.get(f), hb.get(f))); return 1
    print("IDENTICAL: %d frames, %d heavy digests" % (len(la), len(ha)))
    return 0

sys.exit(main())
