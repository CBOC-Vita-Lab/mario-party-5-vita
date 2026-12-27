#!/usr/bin/env bash
# The way a player goes: two copies of the real game (host null build) meet on the "Same Wi-Fi" page, one opens a room, the other joins from the list, Ready,
# START, and both play into the party.  No MP5_NET_ROLE, no direct call of the hub: menu, hub page, lobby page, VLink transport, handshake, begin barrier.
#   page_case.sh <exe> [open|code] [outdir]     (run it under heavy.sh; one to three minutes)
# PASS: both sessions begin, both reach the board, and the digests of every common lockstep frame are equal.
set -u
EXE=$1; WHAT=${2:-open}; OUT=${3:-/tmp/mp5page_$WHAT}
HERE="$(cd "$(dirname "$0")" && pwd)"; sfx=; [ "$WHAT" = code ] && sfx=_code
rm -rf "$OUT"; mkdir -p "$OUT"
P=$((26000 + (RANDOM % 1000) * 2)); pids=()
for i in 0 1; do
  r=host; [ $i = 1 ] && r=guest; mkdir -p "$OUT/s$i/save"
  ( cd "$OUT" && exec env -u MP5_NET_ROLE MLH_LINK_VIP=10.0.0.$((i+1)) MLH_LINK_PORT=$((P+i)) MLH_LINK_BCAST=127.0.0.1:$((P+1-i)) MP5NET_CK_LOG="$OUT/c$i.ck" \
      MP5_DISC=${MP5_DISC:-/build/mp5-disc} MP5_CONFIG="$OUT/s$i/c.ini" MP5_TEST_SAVE_DIR="$OUT/s$i" MP5_TEST_SAVE_FRESH=1 MP5_TEST_TURNS=2 \
      timeout 420 "$EXE" --frames 1500000 --pad-script "$HERE/page_$r$sfx.pad" --save-dir "$OUT/s$i/save" > "$OUT/$r.log" 2>&1 ) & pids+=($!)
  sleep 0.5
done
wait "${pids[@]}"
python3 -I - "$OUT" "$WHAT" <<'PY'
import sys,re
out,what=sys.argv[1:3]; bad=[]
need=[r"on the Same Wi-Fi page",r"mp5net: lockstep begins",r"mp5net: session begins: Party Mode",r"PAGE: on the board"]
for r in ("host","guest"):
    t=open(f"{out}/{r}.log",errors="replace").read()
    for p in need:
        if not re.search(p,t): bad.append(f"{r}: log lacks /{p}/")
    m=re.search(r"begin barrier failed.*|The network link could not be opened.*",t)
    if m: bad.append(f"{r}: {m.group(0)}")
if not re.search(r"joined as console",open(f"{out}/host.log",errors="replace").read()): bad.append("host: nobody joined")
def ck(i):
    try: return dict(l.split()[:2] for l in open(f"{out}/c{i}.ck") if len(l.split())>1)
    except OSError: return {}
a,b=ck(0),ck(1); c=[f for f in a if f in b]; d=[f for f in c if a[f]!=b[f]]
if len(c)<1000: bad.append(f"only {len(c)} common lockstep frames")
if d: bad.append(f"{len(d)} of {len(c)} common frames differ, first at {d[0]}")
print(("PASS" if not bad else "FAIL")+f" page_case {what}: {len(c)} common lockstep frames")
for x in bad: print("   ",x)
sys.exit(1 if bad else 0)
PY
