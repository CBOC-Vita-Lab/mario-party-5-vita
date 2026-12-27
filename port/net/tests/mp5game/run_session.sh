#!/usr/bin/env bash
# M0-7 acceptance harness: N host instances over loopback UDP play one party through the real engine, hub and game hooks.
#   run_session.sh <exe> <outdir> <consoles> <frames> [kill=<c>:<ck-line>[,...]] [killms=<c>:<ms since launch>] [killmatch=<c>:<regex of a line in that console's log>[:<ms later>]] [seats=1,1,1,1] [env=NAME=value ...]
#   env= entries go to every console; per-console variants: env=c1:NAME=value (console 1 only).
# Console 0 hosts (port 24605), the others join 127.0.0.1:24605 (ports 24606..).  Env passed through: MP5_NET_DROP_MS (default 3000 here), MP5_NET_MODE.
# Each console writes <outdir>/c<i>.log, c<i>.ck (the engine's per-frame digest log, MP5NET_CK_LOG) and c<i>.dig (the game's own field log).
# Kill: the console's process gets SIGKILL when its log shows the session ran <frame> lockstep frames (polled on its ck log line count).
# Uses the null build only (about 60 MB each); run the whole script under /build/mptools/heavy.sh.
set -u
EXE=$1; OUT=$2; N=$3; FRAMES=$4; shift 4
KILL=""; SEATS="1,1,1,1"; KILLMS=""; KILLMATCH=""; EXTRA_ENV=()
for a in "$@"; do case $a in kill=*) KILL=${a#kill=};; killms=*) KILLMS=${a#killms=};; killmatch=*) KILLMATCH=${a#killmatch=};; env=*) EXTRA_ENV+=("${a#env=}");; seats=*) SEATS=${a#seats=};; esac; done
HERE="$(cd "$(dirname "$0")" && pwd)"
DISC=${MP5_DISC:-/build/mp5-disc}
mkdir -p "$OUT"; rm -f "$OUT"/c*.log "$OUT"/c*.ck "$OUT"/c*.dig "$OUT"/c*.state
BASE=${MP5_NET_BASEPORT:-24605}
SETARCH=${MP5_SETARCH-}
IFS=, read -ra SE <<< "$SEATS"
pids=()
for ((i=0;i<N;i++)); do
  role=guest; [ $i = 0 ] && role=host
  sd="$OUT/save$i"; rm -rf "$sd"; mkdir -p "$sd"
  pv=PAD_C$i; pad=${!pv:-${PAD:-$HERE/session_party.pad}}   # PAD=<script> for all, PAD_C1=<script> for console 1 only
  ( cd "$OUT" && \
    MP5_NET_ROLE=$role MP5_NET_PORT=$((BASE+i)) MP5_NET_HOST=127.0.0.1:$BASE MP5_NET_SEATS=${SE[$i]:-1} MP5_NET_CONSOLES=$N MP5_NET_NAME=P$i \
    MP5_NET_DROP_MS=${MP5_NET_DROP_MS:-3000} MP5_NET_EXIT=1 MP5_NET_SESSION_SAVE="$OUT/session$i.sav" MP5NET_CK_LOG="$OUT/c$i.ck" MP5_NET_DIGEST_LOG="$OUT/c$i.dig" MP5_NET_STATE_LOG="$OUT/c$i.state" MP5_FRTRACE="$OUT/c$i.fr" \
    MP5_TEST_TURNS=${MP5_TEST_TURNS:-2} MP5_DISC=$DISC \
    exec env $(for e in "${EXTRA_ENV[@]:-}"; do case $e in c$i:*) echo "${e#c$i:}";; c[0-9]:*|'') ;; *) echo "$e";; esac; done) $SETARCH "$EXE" --frames "$FRAMES" ${WATCHDOG:+--watchdog $WATCHDOG} --pad-script "$pad" --save-dir "$sd" > "$OUT/c$i.log" 2>&1 ) &
  pids+=($!)
  [ $i = 0 ] && sleep 1
done
# kill schedule
if [ -n "$KILL" ]; then
  IFS=, read -ra KS <<< "$KILL"
  for k in "${KS[@]}"; do
    c=${k%%:*}; f=${k##*:}
    ( while [ "$(wc -l < "$OUT/c$c.ck" 2>/dev/null || echo 0)" -lt "$f" ]; do sleep 0.2; kill -0 ${pids[$c]} 2>/dev/null || exit 0; done
      echo "killing console $c at ck line $f"; kill -9 ${pids[$c]} ) &
  done
fi
if [ -n "$KILLMS" ]; then
  IFS=, read -ra KS <<< "$KILLMS"
  for k in "${KS[@]}"; do c=${k%%:*}; ms=${k##*:}
    ( sleep $(python3 -c "print($ms/1000)"); echo "killing console $c after $ms ms"; kill -9 ${pids[$c]} 2>/dev/null ) &
  done
fi
if [ -n "$KILLMATCH" ]; then
  IFS=';' read -ra KS <<< "$KILLMATCH"
  for k in "${KS[@]}"; do c=${k%%:*}; rest=${k#*:}; pat=${rest%%:*}; late=0; [ "$rest" != "$pat" ] && late=${rest##*:}
    ( while ! grep -q -E "$pat" "$OUT/c$c.log" 2>/dev/null; do sleep 0.1; kill -0 ${pids[$c]} 2>/dev/null || exit 0; done
      sleep $(python3 -c "print($late/1000)"); echo "killing console $c at /$pat/ +$late ms"; kill -9 ${pids[$c]} 2>/dev/null ) &
  done
fi
codes=()
for ((i=0;i<N;i++)); do wait ${pids[$i]}; codes+=($?); done
echo "exit codes: ${codes[*]}"
for ((i=0;i<N;i++)); do echo "c$i: ck lines $(wc -l < "$OUT/c$i.ck" 2>/dev/null), $(grep -c 'MP5NET-TEST' "$OUT/c$i.log") test lines"; done
