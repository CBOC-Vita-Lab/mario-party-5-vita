#!/usr/bin/env bash
# Builds the mp5svc client test: ./svc_build.sh [outdir] [-m32]   (default outdir /tmp/mp5svc_test). Light job (a few small files, the plain HTTP client of the vendored stack).
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; NET="$HERE/.."; OUT="${1:-/tmp/mp5svc_test}"; ARCH="${2:-}"
mkdir -p "$OUT"
V="$NET/vendor"; VL="$V/vlink"; VO="$VL/online"
INC="-I$NET -I$V -I$VL -I$VO"
CXXF="-std=c++17 -O2 -g -Wall -Wextra -Wno-unused-parameter $ARCH $INC"
# the transport hand-over (NpNetConfigureService) is the vendored vlink_online.cpp's; the test only needs it to link, so it is stubbed (recorded, asserted below)
cat > "$OUT/svc_stubs.cpp" <<'EOF'
#include <string.h>
static char g_cfg[256];
extern "C" void NpNetConfigureService(const char* base, const char* token, const char* app, const char* build) { snprintf(g_cfg, sizeof g_cfg, "%s %zu %s %s", base, token ? strlen(token) : 0, app, build); }
extern "C" const char* svc_test_last_transport_cfg(void) { return g_cfg; }
EOF
sed -i '1i #include <stdio.h>' "$OUT/svc_stubs.cpp"
for f in "$NET/mp5svc.cpp" "$HERE/svc_client_test.cpp" "$OUT/svc_stubs.cpp" "$VO/np_http.cpp" "$VO/np_http_plain.cpp" "$VO/np_net.cpp" "$VL/np_https.cpp" "$VL/np_https_sys.cpp"; do
  case "$f" in */vendor/*) W="-w";; *) W="";; esac
  c++ $CXXF $W -Wno-unused-result -c "$f" -o "$OUT/$(basename "$f" .cpp).o"
done
c++ $ARCH -o "$OUT/svc_client_test" "$OUT"/mp5svc.o "$OUT"/svc_client_test.o "$OUT"/svc_stubs.o "$OUT"/np_http.o "$OUT"/np_http_plain.o "$OUT"/np_net.o "$OUT"/np_https.o "$OUT"/np_https_sys.o -lpthread
echo "built $OUT/svc_client_test"
