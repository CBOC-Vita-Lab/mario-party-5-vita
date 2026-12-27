#!/usr/bin/env bash
# Checks that the identity constants of port/net/mp5net_ids.h are the ones the vendored transports really use (no Melee string is left on the wire).
# usage: identity_check.sh   (exit 0 = consistent)
set -u
NET="$(cd "$(dirname "$0")/.." && pwd)"; V="$NET/vendor"; IDS="$NET/mp5net_ids.h"; bad=0
def() { sed -n "s/^#define $1 *\"\{0,1\}\([^\" ]*\)\"\{0,1\}.*/\1/p" "$IDS" | head -1; }
PORT=$(def MP5NET_PORT); GROUP=$(def MP5NET_ADHOC_GROUP); ID=$(def MP5NET_ADHOC_ID); UA=$(def MP5NET_USER_AGENT); GH=$(def MP5NET_GAME_HEADER); FP=$(def MP5_VLINK_PROTO_FP); MG=$(def MP5_VLINK_MAGIC); FM=$(def MP5_VLINK_FRAG_MAGIC)
chk() { if grep -q -- "$2" "$1"; then echo "ok   $3"; else echo "FAIL $3 ($1 lacks: $2)"; bad=1; fi; }
none() { # code only: // and one-line /* */ comments are stripped before looking
  hits=$(find "$V" \( -name '*.cpp' -o -name '*.h' -o -name '*.c' \) -not -path '*/deps/*' -not -path '*/third_party/*' | while read -r f; do
    sed 's://.*$::; s:/\*.*\*/::g' "$f" | grep -n -- "$1" | sed "s|^|$f:|"; done)
  if [ -n "$hits" ]; then echo "FAIL $2: still in the vendored code"; echo "$hits" | head -3; bad=1; else echo "ok   no $2"; fi; }
echo "ids: port=$PORT group=$GROUP adhoc_id=$ID ua=$UA game=$GH vlink_fp=$FP"
chk "$V/hdnet.h" "define HDNET_PORT $PORT" "HDNET_PORT == MP5NET_PORT"
chk "$V/vlink/online/np_net.h" "kDefaultPort = $PORT;" "np_net kDefaultPort"
chk "$V/vlink/vlink_udp.cpp" "bindPort : $PORT;" "vlink_udp default port"
chk "$V/vlink/vlink.cpp" "kMagic = $MG" "frame magic MP5K"
chk "$V/vlink/vlink.cpp" "kFragMagic = $FM" "fragment magic MP5F"
chk "$V/vlink/vlink_vita_radio.cpp" "kGroup\[\] = \"$GROUP\"" "ad hoc group"
chk "$V/vlink/vlink_vita_radio.cpp" "kAdhocId\[\] = \"$ID\"" "ad hoc id"
chk "$V/vlink/np_https.cpp" "User-Agent: $UA" "UA np_https"
chk "$V/vlink/online/np_http_plain.cpp" "User-Agent: $UA" "UA np_http_plain"
chk "$V/vlink/online/np_upnp.cpp" "User-Agent: $UA/" "UA np_upnp"
chk "$V/vlink/online/np_signal_http.cpp" "X-Msc-Game: $GH" "X-Msc-Game"
chk "$V/hdnet_tx_vlink.cpp" "kVlinkProtoFp = $(echo "$FP" | tr 'A-F' 'a-f');" "VLink proto fingerprint"
[ "$PORT" -lt 32768 ] && echo "ok   port $PORT < 32768 (the Vita refuses ports from about 32768)" || { echo "FAIL port >= 32768"; bad=1; }
none '41200' 'Melee port 41200'
none 'MLHK\|MLHF\|0x4D4C484B\|0x4D4C4846' 'Melee VLink magic'
none 'MLHD00001\|MLHDMP01' 'Melee ad hoc ids'
none 'MeleeVita' 'Melee user agent'
none 'X-Msc-Game: melee' 'Melee game header'
exit $bad
