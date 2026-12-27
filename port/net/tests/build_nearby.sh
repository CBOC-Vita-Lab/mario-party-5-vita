#!/usr/bin/env bash
# Builds the Nearby (ad hoc) simulation: ./build_nearby.sh [outdir] [-m32]  (default outdir /tmp/mp5nearby_test)
# mp5hub_toy_nearby = the hub (-DMP5HUB_VLINK) + the vendored VLink stack + the REAL vendor/vlink/vlink_vita.cpp (compiled with NP_TARGET_VITA against
# fake psp2 headers) + a simulated radio (nearby/sim_radio.cpp: np_vita_radio_* over loopback UDP). So the ad hoc bring-up, the PDP backend, the link
# watch and the hub's Nearby code run unchanged; only the firmware is faked. Light job (small files).
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; NET="$HERE/.."; OUT="${1:-/tmp/mp5nearby_test}"; ARCH="${2:-}"
mkdir -p "$OUT"
V="$NET/vendor"; VL="$V/vlink"; VO="$VL/online"; N="$HERE/nearby"
INC="-I$NET -I$V -I$VL -I$VO"
CXXF="-DMP5NET_TESTHOOKS -std=c++17 -O2 -g -Wall -Wextra -Wno-unused-parameter $ARCH $INC"
cc -O2 -g $ARCH -c "$VO/third_party/monocypher/monocypher.c" -o "$OUT/monocypher.o"
for f in "$NET/mp5net_core.cpp" "$V/hdnet_tx_udp.cpp" "$V/hdnet_auth.cpp" "$VO/np_crypto.cpp"; do c++ $CXXF -c "$f" -o "$OUT/$(basename "$f" .cpp).o"; done
VF="$CXXF -DMP5HUB_VLINK"
# the desktop glue defines the desktop link bring-up under the names the Vita file defines: rename those (and only those) for this one file
GLUE_RENAME="-DNpLanRadioPoll=NpLanRadioPollDesktop -DNpLanRadioStop=NpLanRadioStopDesktop -DNpLanRadioFailKind=NpLanRadioFailKindDesktop -DNpNetFrame=NpNetFrameDesktop -DNpLanPlayerName=NpLanPlayerNameDesktop"
VSRC="$V/hdnet_tx_vlink.cpp $V/hdnet_port_log.cpp $VL/vlink.cpp $VL/vlink_udp.cpp $VL/vlink_online.cpp $VL/np_https.cpp $VL/np_https_sys.cpp $VL/np_keyboard_host.cpp \
 $VO/np_net.cpp $VO/np_hash.cpp $VO/np_turn.cpp $VO/np_stun.cpp $VO/np_peer.cpp $VO/np_online.cpp $VO/np_fault.cpp $VO/np_signal_fake.cpp $VO/np_signal_http.cpp \
 $VO/np_http.cpp $VO/np_http_plain.cpp $VO/np_udp_posix.cpp $VO/np_upnp.cpp $VO/np_natpmp.cpp"
OBJS=""
for f in $VSRC; do o="$OUT/nb_$(basename "$f" .cpp).o"; c++ $VF -w -c "$f" -o "$o"; OBJS="$OBJS $o"; done
c++ $VF $GLUE_RENAME -w -c "$VL/np_glue.cpp" -o "$OUT/nb_np_glue.o"
c++ $VF -DNP_TARGET_VITA -I"$N/psp2_fake" -Wno-unused-function -c "$VL/vlink_vita.cpp" -o "$OUT/nb_vlink_vita.o"
c++ $VF -I"$N" -c "$N/sim_radio.cpp" -o "$OUT/nb_sim_radio.o"
c++ $VF -c "$N/sim_psp2_stubs.cpp" -o "$OUT/nb_sim_psp2_stubs.o"
c++ $VF -c "$NET/mp5net_hub.cpp" -o "$OUT/nb_mp5net_hub.o"
c++ $CXXF -c "$HERE/mp5hub_toy.cpp" -o "$OUT/nb_toy.o"
c++ $CXXF -c "$HERE/mp5hub_stubs.cpp" -o "$OUT/nb_stubs.o"
c++ $ARCH -o "$OUT/mp5hub_toy_nearby" "$OUT"/mp5net_core.o "$OUT"/hdnet_tx_udp.o "$OUT"/hdnet_auth.o "$OUT"/np_crypto.o "$OUT"/nb_mp5net_hub.o "$OUT"/nb_toy.o "$OUT"/nb_stubs.o \
  "$OUT"/monocypher.o "$OUT"/nb_np_glue.o "$OUT"/nb_vlink_vita.o "$OUT"/nb_sim_radio.o "$OUT"/nb_sim_psp2_stubs.o $OBJS -lpthread
echo "built $OUT/mp5hub_toy_nearby"
