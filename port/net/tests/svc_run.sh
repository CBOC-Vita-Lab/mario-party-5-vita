#!/usr/bin/env bash
# Runs the mp5svc client test against the server's local fake: ./svc_run.sh [builddir] [server repo]
#   starts `node fake/server.mjs` (the mp5-online repo, default /build/mp5-online) on a free port with a fresh in-memory database, runs three consoles
#   (A host, B Quick Join, C join by code) as separate processes that rendezvous through files, prints their lines and exits 0 when all three pass.
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"; OUT="${1:-/tmp/mp5svc_test}"; REPO="${2:-/build/mp5-online}"
[ -x "$OUT/svc_client_test" ] || "$HERE/svc_build.sh" "$OUT" >/dev/null
PORT=$((20000 + RANDOM % 20000)); SYNC="$(mktemp -d /tmp/mp5svc_sync.XXXXXX)"
export NO_PROXY=127.0.0.1 no_proxy=127.0.0.1 MP5SVC_URL=
( cd "$REPO" && exec node fake/server.mjs --http-port "$PORT" --https-port $((PORT + 1)) ) >"$SYNC/fake.log" 2>&1 &
SRV=$!
trap 'kill $SRV 2>/dev/null; wait $SRV 2>/dev/null' EXIT
for i in $(seq 1 50); do curl -s -o /dev/null "http://127.0.0.1:$PORT/v1/time" && break; sleep 0.2; done
unset MP5SVC_URL
pids=""
for r in A B C; do "$OUT/svc_client_test" $r "http://127.0.0.1:$PORT" "$SYNC" >"$SYNC/out_$r.txt" 2>&1 & pids="$pids $!"; done
rc=0; for p in $pids; do wait $p || rc=1; done
cat "$SYNC"/out_A.txt "$SYNC"/out_B.txt "$SYNC"/out_C.txt
n_ok=$(cat "$SYNC"/out_?.txt | grep -c '^ok ' || true); n_fail=$(cat "$SYNC"/out_?.txt | grep -c '^FAIL' || true)
echo "SVC TEST: $n_ok ok, $n_fail failed, exit $rc"
[ "$rc" = 0 ] && [ "$n_fail" = 0 ] && rm -rf "$SYNC" || echo "left $SYNC"
exit $rc
