#!/usr/bin/env bash
# Replays the M5-3 regression inputs (fuzz_regress/<target>_*.bin: the inputs that crashed the unfixed parsers) against the fixed code. Exit 0 = none crashes.
# ./fuzz_regress.sh [outdir=/tmp/mp5fuzz]   (builds the harnesses it needs first)
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"; OUT="${1:-/tmp/mp5fuzz}"
T=$(ls "$HERE"/fuzz_regress/*.bin | sed 's|.*/||; s|_.*||' | sort -u | tr '\n' ' ')
"$HERE/fuzz_build.sh" "$OUT" $T >/dev/null || exit 2
rc=0
for f in "$HERE"/fuzz_regress/*.bin; do
  t=$(basename "$f" | sed 's|_.*||')
  if "$OUT/fuzz_$t" "$f" >/dev/null 2>&1; then echo "ok   $(basename "$f")"; else echo "FAIL $(basename "$f")"; rc=1; fi
done
exit $rc
