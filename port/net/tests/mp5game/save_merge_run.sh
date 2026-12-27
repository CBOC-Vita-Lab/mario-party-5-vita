#!/usr/bin/env bash
# M2-4 acceptance on the real game (host null build): N consoles play a party for a while (MP5_TEST_END_AT lockstep frames), the party ends back at the mode
# select, every console merges its earnings into ITS OWN save and writes it.  The card file of each console is copied when the session begins and compared
# byte by byte with the file after the write: only the earnings (the common block of the box, its backup copy, the save time stamp, check sums) may differ.
#   save_merge_run.sh <exe> <outdir> [consoles=2] [end_at=1500]
set -u
EXE=$1; OUT=$2; N=${3:-2}; END=${4:-1500}
HERE="$(cd "$(dirname "$0")" && pwd)"
mkdir -p "$OUT"
( for ((i=0;i<N;i++)); do
    ( while ! grep -q "session begins" "$OUT/c$i.log" 2>/dev/null; do sleep 0.2; done; sleep 1; cp "$OUT/save$i/slotA/MARIPA5.gci" "$OUT/c$i.before.gci" ) &
  done; wait ) &
WATCH=$!
"$HERE/run_session.sh" "$EXE" "$OUT" "$N" 60000 env=MP5_TEST_END_AT=$END env=MP5_TEST_END_EARN=1 > "$OUT/run.txt" 2>&1
kill $WATCH 2>/dev/null
cat "$OUT/run.txt"
python3 - "$OUT" "$N" <<'PY'
import sys,re
out,n=sys.argv[1],int(sys.argv[2]); bad=0
for i in range(n):
    log=open(f"{out}/c{i}.log",errors="replace").read()
    m=re.findall(r"MP5NET-SAVE: merged (\d+) field\(s\).*?: (.*?) \((\d+) bytes",log)
    w=re.findall(r"MP5NET-SAVE: (own save written \(\w+\)|saving is off.*)",log)
    try:
        a=open(f"{out}/c{i}.before.gci","rb").read(); b=open(f"{out}/save{i}/slotA/MARIPA5.gci","rb").read()
    except Exception as e:
        print(f"c{i}: FAIL cannot read card files: {e}"); bad+=1; continue
    diff=[j for j in range(min(len(a),len(b))) if a[j]!=b[j]]
    runs=[]
    for j in diff:
        if runs and j-runs[-1][1]<=8: runs[-1][1]=j
        else: runs.append([j,j])
    def region(o):
        o-=64   # .gci = 64-byte directory entry + the 40960-byte save buffer
        if o<0: return "gci header (time stamp)"
        if o<8256: return "banner/comment area (save date text)"
        if 8256<=o<8258: return "icon/banner checksum"
        if 8258<=o<8258+1368: return "box0 GwCommon"
        if 13470<=o<13472: return "box0 check sum"
        if 8258+1368<=o<13470: return "box0 other (board/story data!)"
        if 24576+5212<=o<24576+5214: return "backup check sum"
        if 24576<=o<24576+5214: return "box0 backup copy"
        return "OTHER area (unexpected)"
    kinds={}
    for j in diff: kinds[region(j)]=kinds.get(region(j),0)+1
    print(f"c{i}: bytes by region: {kinds}")
    if any(k.startswith("OTHER") or "board/story" in k for k in kinds): bad+=1
    print(f"c{i}: merge log {m}  write {w}  card size {len(a)}->{len(b)}, {len(diff)} bytes differ in {len(runs)} runs: {[(hex(x),hex(y)) for x,y in runs[:12]]}")
    if not m or not w or len(a)!=len(b) or not diff: bad+=1
sys.exit(1 if bad else 0)
PY
