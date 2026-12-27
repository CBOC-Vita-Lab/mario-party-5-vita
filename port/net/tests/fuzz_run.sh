#!/usr/bin/env bash
# Runs the M5-3 fuzz campaign, one target at a time under nice: ./fuzz_run.sh [outdir=/tmp/mp5fuzz] [seconds per target=600] [execs per target=1000000] [targets...]
# Corpora and crash inputs go under <outdir>/corpus-<target> and <outdir>/crash. Exit 0 when every target ran its budget without a crash.
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"; OUT="${1:-/tmp/mp5fuzz}"; SECS="${2:-600}"; EXECS="${3:-1000000}"; shift 3 2>/dev/null || true
TARGETS="${*:-core hub svc auth json}"
"$HERE/fuzz_build.sh" "$OUT" $TARGETS >/dev/null || exit 2
mkdir -p "$OUT/crash"; rc=0
for t in $TARGETS; do
  mkdir -p "$OUT/corpus-$t"
  nice -n 10 "$OUT/fuzz_$t" -n "$EXECS" -t "$SECS" -s 1 -c "$OUT/corpus-$t" -o "$OUT/crash" -q > "$OUT/run-$t.log" 2>&1 || { rc=1; echo "FUZZ $t: CRASH (see $OUT/run-$t.log, $OUT/crash)"; continue; }
  tail -n 2 "$OUT/run-$t.log"
done
exit $rc
