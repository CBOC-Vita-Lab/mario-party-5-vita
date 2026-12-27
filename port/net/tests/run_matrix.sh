#!/usr/bin/env bash
# M0-6 acceptance matrix for the mp5net engine with the toy game (design section 9, task M0-6). Light job (tiny processes, loopback UDP).
#   ./run_matrix.sh [frames=10000]        env: SEED (random kill frames; default = pid), JOBS (parallel cases, default 3), PORT0 (first port, default 22000),
#                                          ONLY=<regex> (run only matching case names), OUT=/tmp/mp5net_matrix
# Cells: consoles {2,3,4} x {clean, 2% loss, 10% loss, 150 ms RTT, 30 ms jitter (+reorder)} x FRAMES frames: every console ends with the same toy
#        hash and the same per-frame digest log. Then kills at random frames (non-host, two consoles, the HOST, host then the next host, a
#        graceful Leave, a kill with forwarding forced by the deaf hook), and three version-mismatch refusals.
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
#   QUICK=1 : a small subset (clean/loss/jitter cells, one kill, one host kill, a Leave, the refusals) at 3000 frames unless FRAMES is given as $1 (run_all.sh uses it)
if [ "${QUICK:-0}" = 1 ]; then FR=${1:-3000}; ONLY=${ONLY:-^(m_n2_clean|m_n3_loss2|m_n4_jit|m_n4_lat150|k_n3_|k_n4_two|h_n3|h_n4_loss10|l_host_n3|v_)}; else FR=${1:-10000}; ONLY=${ONLY:-.}; fi
JOBS=${JOBS:-3}; OUT=${OUT:-/tmp/mp5net_matrix}; PORT0=${PORT0:-22000}
RANDOM=${SEED:-$$}
rm -rf "$OUT"; mkdir -p "$OUT"
[ -x "${MP5NET_TOY:-/tmp/mp5net_test/mp5net_toy}" ] || "$HERE/build.sh" >/dev/null
export MP5NET_TOY=${MP5NET_TOY:-/tmp/mp5net_test/mp5net_toy}
port=$PORT0
declare -a LAYOUT=([2]="2,2" [3]="2,1,1" [4]="1,1,1,1")
rnd() { echo $(( $1 + RANDOM % ($2 - $1 + 1) )); }   # random int in [a,b]
run() { # name consoles frames sim extra...
  local name=$1; shift
  [[ $name =~ $ONLY ]] || return 0
  while [ "$(jobs -rp | wc -l)" -ge "$JOBS" ]; do sleep 0.5; done
  local p=$port; port=$((port+10))
  ( BASEPORT=$p OUT=$OUT/$name "$HERE/run_case.sh" "$name" "$@" > "$OUT/$name.txt" 2>&1 ) &
}
# ---- 1. the impairment matrix
declare -A SIM=([clean]="" [loss2]="loss=2" [loss10]="loss=10" [lat150]="delay=75" [jit30]="delay=5,jitter=30,reorder=3,dup=1")
for n in 2 3 4; do for c in clean loss2 loss10 lat150 jit30; do
  run "m_n${n}_$c" $n $FR "${SIM[$c]}" seats=${LAYOUT[$n]}
done; done
# ---- 2. kills at random frames (the killed process dies by SIGKILL: no goodbye)
lo=$((FR/10)); hi=$((FR*8/10))
k=$(rnd $lo $hi); run "k_n2_lone" 2 $FR "loss=2" seats=${LAYOUT[2]} kill=1:$k
k=$(rnd $lo $hi); run "k_n3_c$((1+RANDOM%2))" 3 $FR "loss=2" seats=${LAYOUT[3]} kill=$((1+RANDOM%2)):$k
k=$(rnd $lo $hi); run "k_n4_loss10" 4 $FR "loss=10" seats=${LAYOUT[4]} kill=$((1+RANDOM%3)):$k
k=$(rnd $lo $hi); run "k_n4_jit" 4 $FR "delay=20,jitter=10" seats=${LAYOUT[4]} kill=$((1+RANDOM%3)):$k
k=$(rnd $lo $((hi/2))); k2=$(rnd $((hi/2+200)) $hi); run "k_n4_two" 4 $FR "loss=2" seats=${LAYOUT[4]} kill=2:$k kill=3:$k2
k=$(rnd $lo $hi); run "k_n4_simul" 4 $FR "" seats=${LAYOUT[4]} kill=2:$k kill=3:$k
k=$(rnd $lo $hi); run "k_n4_fwd" 4 $FR "" seats=${LAYOUT[4]} kill=1:$((k+1)) deaf=3,1:$k deaf=2,1:$((k-2))
# ---- 3. the HOST killed: the next console takes over and the party goes on
k=$(rnd $lo $hi); run "h_n3" 3 $FR "loss=2" seats=${LAYOUT[3]} kill=0:$k
k=$(rnd $lo $hi); run "h_n4_loss10" 4 $FR "loss=10" seats=${LAYOUT[4]} kill=0:$k
k=$(rnd $lo $hi); run "h_n4_jit" 4 $FR "delay=20,jitter=10" seats=${LAYOUT[4]} kill=0:$k
k=$(rnd $lo $((hi/2))); k2=$(rnd $((hi/2+200)) $hi); run "h_n4_cascade" 4 $FR "" seats=${LAYOUT[4]} kill=0:$k kill=1:$k2
k=$(rnd $lo $hi); run "h_n4_fwd" 4 $FR "" seats=${LAYOUT[4]} kill=0:$((k+1)) deaf=3,0:$k deaf=1,0:$((k-2))
# ---- 4. graceful Leave
k=$(rnd $lo $hi); run "l_n3" 3 $FR "loss=2" seats=${LAYOUT[3]} leave=2:$k
k=$(rnd $lo $hi); run "l_host_n3" 3 $FR "" seats=${LAYOUT[3]} leave=0:$k
wait
# ---- 5. version / build / disc mismatch: a bad console is refused with a sentence, the good one still plays
mm() { # name  host-args  bad-args  expect-text-regex
  local name=$1 hargs=$2 bargs=$3 rx=$4
  [[ $name =~ $ONLY ]] || return 0
  local p=$port d=$OUT/$name; port=$((port+10)); mkdir -p "$d"
  (
    T=$MP5NET_TOY
    $T --role host --port $p --consoles 2 --max-consoles 3 --frames 300 --name host $hargs > $d/out.0 2> $d/err.0 &
    h=$!; sleep 0.4
    $T --role join --host 127.0.0.1:$((p)) --port $((p+1)) --frames 300 --name bad $bargs > $d/out.1 2> $d/err.1; rcb=$?
    $T --role join --host 127.0.0.1:$((p)) --port $((p+2)) --frames 300 --name good $hargs > $d/out.2 2> $d/err.2; rcg=$?
    wait $h; rch=$?
    txt=$(grep -h REFUSED $d/out.1 | head -1)
    ok=1; [ $rcb -eq 3 ] || ok=0; [ $rcg -eq 0 ] || ok=0; [ $rch -eq 0 ] || ok=0; echo "$txt" | grep -Eq "$rx" || ok=0
    [ $ok -eq 1 ] && echo "PASS $name refused: $txt" || echo "FAIL $name rc(bad,good,host)=$rcb,$rcg,$rch text: $txt"
  ) > $OUT/$name.txt 2>&1 &
}
H="--version 1.2 --fp 4d503501"
mm "v_version" "$H" "--version 1.3 --fp 4d503502" "This console has Mario Party 5 port 1\.3, the host has 1\.2\. Update both to the same version"
mm "v_build"   "$H" "--version 1.2 --fp 4d503599" "different builds of Mario Party 5 port 1\.2"
mm "v_disc"    "$H" "--version 1.2 --fp 4d503501 --disc 99999999" "different version or region"
wait
cat "$OUT"/*.txt | grep -v '^$' | sort -k2 > "$OUT/summary.txt"
cat "$OUT/summary.txt"
pass=$(grep -c '^PASS' "$OUT/summary.txt"); fail=$(grep -c '^FAIL' "$OUT/summary.txt")
echo "== $pass passed, $fail failed (frames=$FR, SEED=${SEED:-pid}); logs in $OUT"
[ "$fail" -eq 0 ]
