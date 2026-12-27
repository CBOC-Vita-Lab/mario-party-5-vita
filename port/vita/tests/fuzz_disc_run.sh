#!/usr/bin/env bash
# Runs the disc reader fuzzers: ./fuzz_disc_run.sh [seconds per format=600] [outdir=/tmp/mp5fuzz_disc] [formats=iso ciso gcz wia rvz]
# Seeds are synthetic (tests/disc_fuzz_seeds.py).  Real-disc-derived seeds (a real RVZ's first megabytes, say) may be added by hand to <outdir>/corp/<format>/ : keep them in /tmp, never in git.
# Everything runs under nice 19 (the machine is shared); a crash is saved to <outdir>/crash/<format>/crash-disc-<pid>.bin (replay: fuzz_disc FILE), and the run stops with exit 1.
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"; SECS="${1:-600}"; OUT="${2:-/tmp/mp5fuzz_disc}"; shift 2 2>/dev/null || shift $# 2>/dev/null
FORMATS="${*:-iso ciso gcz wia rvz}"
nice -n 19 "$HERE/fuzz_disc_build.sh" "$OUT/bin" >/dev/null || exit 2
nice -n 19 python3 -I "$HERE/../../tests/disc_fuzz_seeds.py" "$OUT/seeds" || exit 2
rc=0
for f in $FORMATS; do
  mkdir -p "$OUT/corp/$f" "$OUT/crash/$f"; cp -n "$OUT/seeds/$f"/* "$OUT/corp/$f/"
  UBSAN_OPTIONS=abort_on_error=1:print_stacktrace=1 nice -n 19 "$OUT/bin/fuzz_disc" -t "$SECS" -s 1 -m 200000 -c "$OUT/corp/$f" -o "$OUT/crash/$f" -q || { echo "FUZZ $f: CRASH (see $OUT/crash/$f)"; rc=1; }
done
exit $rc
