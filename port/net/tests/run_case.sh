#!/usr/bin/env bash
# One toy-game session over loopback.
# usage: run_case.sh <name> <consoles> <frames> <sim> [extra spec...]
#   extra: deaf=<console>,<slot>:<frame> (test hook: that console ignores <slot>'s direct inputs from <frame>, so forwarding is needed)  seats=2,1,1   (seats per console, default 1 each)  kill=<console>:<frame>  leave=<console>:<frame>  dropms=N  delay=N
# Env: MP5NET_TOY (binary, default /tmp/mp5net_test/mp5net_toy)  BASEPORT (default random)  OUT (default /tmp/mp5net_cases/<name>)
# Prints one PASS/FAIL line (+ details). Exit 0 = pass.
# Checks: all consoles that were NOT killed/left finish with exit 0 (or 4 = "everybody else left" when it is the lone survivor of a 2-console
# kill), identical final toy hash, identical per-frame digest logs over the common frames, identical drop frames and takeover frames.
set -u
NAME=$1; N=$2; FRAMES=$3; SIM=$4; shift 4
TOY=${MP5NET_TOY:-/tmp/mp5net_test/mp5net_toy}
OUT=${OUT:-/tmp/mp5net_cases/$NAME}; rm -rf "$OUT"; mkdir -p "$OUT"
BASE=${BASEPORT:-$((20000 + (RANDOM % 8000) * 1))}
SEATS=(); DEAF=(); KILL=(); LEAVE=(); DROPMS=3000; DELAY=0; DIEREADY=(); DIELOBBY=(); BEGDELAY=(); LOBBYWAIT=0; RESYNC=0; DIVERGE=(); DIVERGE2=(); BEVERY=250; PAUSEF=(); PAUSEM=(); REJOIN=(); PACE=0; LINGER=0; RSTALL=(); CUT=(); LATE=()
for i in $(seq 0 $((N-1))); do SEATS[$i]=1; KILL[$i]=-1; LEAVE[$i]=-1; done
for a in "$@"; do
  case $a in
    seats=*) IFS=, read -ra S <<<"${a#seats=}"; for i in "${!S[@]}"; do SEATS[$i]=${S[$i]}; done ;;
    kill=*) c=${a#kill=}; KILL[${c%%:*}]=${c##*:} ;;
    leave=*) c=${a#leave=}; LEAVE[${c%%:*}]=${c##*:} ;;
    deaf=*) c=${a#deaf=}; DEAF[${c%%,*}]=${c#*,} ;;   # deaf=<console>,<slot>:<frame>
    diready=*) c=${a#diready=}; KILL[${c%%:*}]=999999999; DIEREADY[${c%%:*}]=${c##*:} ;;   # diready=<console>:<ms after START>
    dielobby=*) c=${a#dielobby=}; KILL[${c%%:*}]=999999999; DIELOBBY[${c%%:*}]=${c##*:} ;;   # dielobby=<console>:<ms in the lobby>
    begdelay=*) c=${a#begdelay=}; BEGDELAY[${c%%:*}]=${c##*:} ;;   # begdelay=<console>:<ms> (slow loader: keeps the begin barrier open)
    resync=*) RESYNC=1 ;;
    diverge=*) c=${a#diverge=}; DIVERGE[${c%%:*}]=${c##*:} ;;   # diverge=<console>:<total frame> (really changes that console's toy state)
    diverge2=*) c=${a#diverge2=}; DIVERGE2[${c%%:*}]=${c##*:} ;;
    late=*) c=${a#late=}; LATE[${c%%:*}]=${c##*:} ;;   # late=<console>:<frames> (after it diverged it reaches the next boundary that much later)
    bevery=*) BEVERY=${a#bevery=} ;;
    pause=*) c=${a#pause=}; IFS=: read -r pc pf pm <<<"$c"; PAUSEF[$pc]=$pf; PAUSEM[$pc]=$pm ;;   # pause=<console>:<toy frame>:<ms> (stops calling the engine: the others drop it)
    rejoin=*) REJOIN[${a#rejoin=}]=1 ;;   # rejoin=<console>: asks to come back when dropped
    rstall=*) c=${a#rstall=}; RSTALL[${c%%:*}]=${c##*:} ;;   # rstall=<console>:<ms> silent again right after asking to rejoin
    cut=*) c=${a#cut=}; CUT[${c%%/*}]=${c#*/} ;;   # cut=<console>/[in:|out:]<console>[+<console>]@<ms>[-<ms>]: no packets between them from then on
    pace=*) PACE=${a#pace=} ;;   # microseconds per frame, all consoles
    linger=*) LINGER=${a#linger=} ;;   # ms every console keeps answering the network after its last frame
    lobbywait=*) LOBBYWAIT=${a#lobbywait=} ;;
    dropms=*) DROPMS=${a#dropms=} ;;
    delay=*) DELAY=${a#delay=} ;;
  esac
done
PIDS=()
cut_env() {   # console numbers -> ports
  local c=${CUT[$1]:-} dir= who; [ -z "$c" ] && return
  case $c in in:*|out:*) dir=${c%%:*}:; c=${c#*:};; esac
  who=; for x in $(echo "${c%%@*}" | tr + ' '); do who=$who+$((BASE+x)); done
  echo "$dir${who#+}@${c#*@}"
}
for i in $(seq 0 $((N-1))); do
  if [ $i -eq 0 ]; then ROLE="--role host --consoles $N --max-consoles $N"; else ROLE="--role join --host 127.0.0.1:$BASE --consoles $N"; fi
  MP5NET_TEST_CUT=$(cut_env $i) MP5NET_TEST_DEAF=${DEAF[$i]:-} MP5NET_CK_LOG=$OUT/ck.$i timeout ${CASE_TIMEOUT:-900} $TOY $ROLE --port $((BASE+i)) --seats ${SEATS[$i]} --frames $FRAMES --name c$i \
     --drop-ms $DROPMS --delay $DELAY --die-at ${KILL[$i]} --leave-at ${LEAVE[$i]} --die-ready-ms ${DIEREADY[$i]:--1} --die-lobby-ms ${DIELOBBY[$i]:--1} --begin-delay-ms ${BEGDELAY[$i]:-0} --lobby-wait-ms $LOBBYWAIT --resync $RESYNC --late ${LATE[$i]:-0} --diverge-at ${DIVERGE[$i]:--1} --diverge-at2 ${DIVERGE2[$i]:--1} --boundary-every $BEVERY --rejoin ${REJOIN[$i]:-0} --pause-at ${PAUSEF[$i]:--1} --pause-ms ${PAUSEM[$i]:-0} --pace-us $PACE --linger-ms $LINGER --rejoin-stall-ms ${RSTALL[$i]:-0} --out $OUT/res.$i ${SIM:+--sim "$SIM,seed=$((i+3))"} \
     > $OUT/out.$i 2> $OUT/err.$i &
  PIDS+=($!)
  [ $i -eq 0 ] && sleep 0.4 || sleep 0.15   # join order = launch order = console slot
done
{ for p in "${PIDS[@]}"; do wait $p; done; } 2>/dev/null
RESYNC_CASE=$([ $RESYNC = 1 ] && echo 1) python3 - "$OUT" "$N" "$FRAMES" "${KILL[*]}" "${LEAVE[*]}" "$NAME" <<'PY'
import sys,re,os
out,n,frames=sys.argv[1],int(sys.argv[2]),int(sys.argv[3])
kill=[int(x) for x in sys.argv[4].split()]; leave=[int(x) for x in sys.argv[5].split()]; name=sys.argv[6]
gone=[i for i in range(n) if kill[i]>=0 or leave[i]>=0]
surv=[i for i in range(n) if i not in gone]
res={}
for i in surv:
    try: txt=open(f"{out}/out.{i}").read()
    except: txt=""
    m=re.search(r"RESULT (\S+) console=(\d+) code=(\d+) frames=(\d+) hash=(\w+) end=(\d+) drops=\[(.*?)\] takeovers=\[(.*?)\] acting=(-?\d+) hostchg=(\d+) delay=(\d+) stalls=(\d+) resent=(\d+)",txt)
    res[i]=m.groups() if m else None
bad=[]
lone = len(surv)==1
for i in surv:
    r=res[i]
    if not r: bad.append(f"console {i}: no RESULT (see {out}/err.{i})"); continue
    code=int(r[2]); fr=int(r[3])
    if lone:
        if code not in (0,4): bad.append(f"console {i}: lone survivor code {code}")
    elif code!=0 or fr!=frames: bad.append(f"console {i}: code {code} frames {fr}/{frames}")
ok=[i for i in surv if res[i]]
if not lone and ok:
    for k in (1,2,3,4,5,6,7,8,9,10,11,12): pass
    base=res[ok[0]]
    for i in ok[1:]:
        r=res[i]
        if r[4]!=base[4]: bad.append(f"hash differs: console {ok[0]}={base[4]} console {i}={r[4]}")
        if r[6]!=base[6]: bad.append(f"drop frames differ: {base[6]!r} vs {r[6]!r}")
        if r[7]!=base[7]: bad.append(f"takeover frames differ: {base[7]!r} vs {r[7]!r}")
        if r[8]!=base[8]: bad.append(f"acting host differs: {base[8]} vs {r[8]}")
    # per-frame digest logs identical over the common frames
    def load(i):
        try: L=open(f"{out}/ck.{i}").read().split("\n")[:-1]
        except: return []
        if os.environ.get("RESYNC_CASE"):   # frames restart at 0 after a resync: compare from the last restart on
            z=[j for j,l in enumerate(L) if l.startswith("0 ")]
            if z: L=L[z[-1]:]
        return L
    ref=load(ok[0])
    for i in ok[1:]:
        o=load(i); m=min(len(ref),len(o))
        d=[j for j in range(m) if ref[j]!=o[j]]
        if d: bad.append(f"digest log differs at line {d[0]+1}: {ref[d[0]]} | {o[d[0]]}")
        if len(ref)!=len(o): bad.append(f"digest log lengths {len(ref)} vs {len(o)}")
# the killed/left consoles must have the same digests as the survivors up to their last frame
for i in (gone if not os.environ.get("NO_GONE_CHECK") else []):
    try: g=open(f"{out}/ck.{i}").read().split("\n")[:-1]
    except: g=[]
    if ok:
        ref=open(f"{out}/ck.{ok[0]}").read().split("\n")[:-1]
        m=min(len(g),len(ref))
        d=[j for j in range(m) if g[j]!=ref[j]]
        if d: bad.append(f"console {i} (gone) digest differs at line {d[0]+1}")
info=f"frames={frames} " + " ".join(f"c{i}:hash={res[i][4]} drops=[{res[i][6]}] tk=[{res[i][7]}] acting={res[i][8]} delay={res[i][10]} stalls={res[i][11]}" for i in ok[:1]) if ok else ""
print(("PASS " if not bad else "FAIL ")+name+" "+info)
for b in bad: print("   ",b)
sys.exit(1 if bad else 0)
PY
