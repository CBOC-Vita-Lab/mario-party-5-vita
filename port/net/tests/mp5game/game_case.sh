#!/usr/bin/env bash
# M5 hardening on the real game (host null build, loopback UDP, private ports): one scenario, one PASS/FAIL line.
#   game_case.sh <exe> <name> <consoles> <end_at> [run_session.sh args: kill= killms= killmatch= seats= env=NAME=value ...]
# Every console plays the party until MP5_TEST_END_AT lockstep frames (the party then ends at the mode select by itself); consoles that were killed on purpose
# (kill= killms= killmatch=) must not hang anybody: every other console has to exit 0 and its engine digest log (cN.ck) has to equal the other survivors'
# in the last epoch, frame number by frame number (a resync or rejoin begins a new epoch: the frame numbers start again, after a rejoin only where the board
# starts).  Earlier epochs are only reported (NOTE): there a console may have been dropped or put out of sync on purpose.  Output in $OUTROOT/<name>.
# Expect: lines in logs via EXPECT_LOG="<regex>@<console>[,<console>]" (";;" between several; without @: every surviving console) and
# EXPECT_NOT="<regex>" (no console may contain it).
set -u
EXE=$1; NAME=$2; N=$3; END=$4; shift 4
HERE="$(cd "$(dirname "$0")" && pwd)"; ROOT=${OUTROOT:-/tmp/mp5game_cases}; OUT=$ROOT/$NAME; rm -rf "$OUT"; mkdir -p "$OUT"
KILLED=""
for a in "$@"; do case $a in kill=*|killms=*|killmatch=*) v=${a#*=}; IFS=',;' read -ra ks <<< "$v"; for k in "${ks[@]}"; do KILLED="$KILLED ${k%%:*}"; done;; esac; done
BASE=${MP5_NET_BASEPORT:-$((24600 + (RANDOM % 600) * 10))}
MP5_NET_BASEPORT=$BASE timeout ${CASE_TIMEOUT:-1500} "$HERE/run_session.sh" "$EXE" "$OUT" "$N" ${FRAMES:-90000} env=MP5_TEST_END_AT=$END "$@" > "$OUT/run.txt" 2>&1
GC_END=$END python3 - "$OUT" "$N" "$NAME" "$KILLED" <<'PY'
import sys,re,os
out,n,name,killed=sys.argv[1],int(sys.argv[2]),sys.argv[3],set(int(x) for x in sys.argv[4].split())
def lines(i):
    try: return open(f"{out}/c{i}.ck").read().split("\n")[:-1]
    except: return []
def epochs(i):   # [{frame: digest}]: a new one begins where the frame number does not go up
    E=[]; last=None
    for l in lines(i):
        t=l.split()
        if len(t)<2 or not t[0].isdigit(): continue
        f=int(t[0])
        if last is None or f<=last: E.append({})
        E[-1][f]=t[1]; last=f
    return E
bad=[]; notes=[]
run=open(f"{out}/run.txt").read()
m=re.search(r"exit codes: (.*)",run)
codes=m.group(1).split() if m else []
surv=[i for i in range(n) if i not in killed]
for i in surv:
    if i>=len(codes) or codes[i]!="0": bad.append(f"console {i}: exit code {codes[i] if i<len(codes) else 'none (timeout?)'}")
EP={i:epochs(i) for i in surv}
for i in surv[1:]:
    r=surv[0]; A,B=EP[r],EP[i]
    for k in range(1,min(len(A),len(B))+1):   # from the last epoch back
        a,b=A[-k],B[-k]; common=sorted(f for f in a if f in b); d=[f for f in common if a[f]!=b[f]]
        text=f"consoles {r} and {i}, epoch {'last' if k==1 else -k}: {len(d)} of {len(common)} common frames differ"+(f", first at frame {d[0]}" if d else "")
        if k>1:
            if d: notes.append(text)
            continue
        if d: bad.append(text)
        if not common: bad.append(text+" (nothing to compare)")
        elif abs(max(a)-max(b))>2 and min(max(a),max(b))<int(os.environ["GC_END"]): bad.append(f"consoles {r} and {i}: the last epoch ends at frame {max(a)} and {max(b)}")
for i in surv:
    if len(lines(i))<100: bad.append(f"console {i}: only {len(lines(i))} lockstep frames")
for spec in os.environ.get("EXPECT_LOG","").split(";;"):
    if not spec.strip(): continue
    m=re.fullmatch(r"(.*)@([0-9,]+)",spec,re.S); pat=m.group(1) if m else spec; who=[int(x) for x in m.group(2).split(",")] if m else surv
    for i in who:
        txt=open(f"{out}/c{i}.log",errors="replace").read()
        if not re.search(pat,txt): bad.append(f"console {i}: log lacks /{pat}/")
pat=os.environ.get("EXPECT_NOT","")
if pat:
    for i in range(n):
        txt=open(f"{out}/c{i}.log",errors="replace").read()
        if re.search(pat,txt): bad.append(f"console {i}: log has /{pat}/")
info=" ".join(f"c{i}:{len(lines(i))}f" for i in range(n))
print(("PASS " if not bad else "FAIL ")+name+f" exit={codes} lockstep lines: {info}")
for b in bad: print("   ",b)
for t in notes: print("    NOTE",t)
sys.exit(1 if bad else 0)
PY
