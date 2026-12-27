#!/usr/bin/env bash
# P6 host test: the problem-report queue and send path against the server's local fake.  ./report_run.sh [outdir] [server repo]
#   builds vita/src/vita_report.c (-DMP5_REPORT_HOST) twice: Online live (sends) and Online not live (never contacts the service), the core test (scrub, queue file)
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; PORTD="$HERE/../.."; OUT="${1:-/tmp/mp5_report_test}"; REPO="${2:-/build/mp5-online}"
NET="$HERE/.."; V="$NET/vendor"; VL="$V/vlink"; VO="$VL/online"
mkdir -p "$OUT"
gcc -std=gnu11 -Wall -Wextra -fsanitize=address,undefined -o "$OUT/report_core_test" "$PORTD/vita/tests/report_core_test.c"
"$OUT/report_core_test"
INC="-I$NET -I$V -I$VL -I$VO"
CXXF="-std=c++17 -O1 -g -Wall -Wextra -Wno-unused-parameter $INC"
cat > "$OUT/stubs.cpp" <<'EOS'
#include <stdio.h>
#include <string.h>
extern "C" void NpNetConfigureService(const char*, const char*, const char*, const char*) {}
EOS
for f in "$NET/mp5svc.cpp" "$HERE/report_send_test.cpp" "$OUT/stubs.cpp" "$VO/np_http.cpp" "$VO/np_http_plain.cpp" "$VO/np_net.cpp" "$VL/np_https.cpp" "$VL/np_https_sys.cpp"; do
  case "$f" in */vendor/*) W="-w";; *) W="";; esac
  [ -f "$OUT/$(basename "$f" .cpp).o" ] && [ "$OUT/$(basename "$f" .cpp).o" -nt "$f" ] || c++ $CXXF $W -Wno-unused-result -c "$f" -o "$OUT/$(basename "$f" .cpp).o"
done
CF="-std=gnu11 -O1 -g -Wall -Wextra -I$PORTD/vita/src -I$PORTD/config -I$PORTD/net -DMP5_REPORT_HOST"
gcc $CF -c "$PORTD/config/mp5_settings.c" -o "$OUT/settings.o"
for v in 0 1; do gcc $CF -DMP5_REPORT_ONLINE_LIVE=$v -c "$PORTD/vita/src/vita_report.c" -o "$OUT/report$v.o"
  c++ -o "$OUT/report_send_test$v" "$OUT/report_send_test.o" "$OUT/report$v.o" "$OUT/settings.o" "$OUT"/mp5svc.o "$OUT"/stubs.o "$OUT"/np_http.o "$OUT"/np_http_plain.o "$OUT"/np_net.o "$OUT"/np_https.o "$OUT"/np_https_sys.o -lpthread; done
rc=0
for v in 1 0; do
  PORT=$((20000 + RANDOM % 20000)); W="$(mktemp -d /tmp/mp5_report_run.XXXXXX)"
  export NO_PROXY=127.0.0.1 no_proxy=127.0.0.1 MP5SVC_URL=
  ( cd "$REPO" && ADMIN_TOKEN=test-admin-token-0123456789 exec node fake/server.mjs --http-port "$PORT" --https-port $((PORT + 1)) ) >"$W/fake.log" 2>&1 &
  SRV=$!
  for i in $(seq 1 50); do curl -s --noproxy '*' -o /dev/null "http://127.0.0.1:$PORT/v1/time" && break; sleep 0.2; done
  unset MP5SVC_URL
  if [ $v = 1 ]; then M=live; else M=dead; fi
  "$OUT/report_send_test$v" "http://127.0.0.1:$PORT" "$W/work" $M || rc=1
  kill $SRV 2>/dev/null; wait $SRV 2>/dev/null || true; rm -rf "$W"
done
echo "REPORT TEST: exit $rc"
exit $rc
