#!/bin/bash
# M3-4 Online pages tests.   usage: online_test.sh unit | build [host32|host32gl] | run <scenario> [host32|host32gl] | all [host32]
#   unit    the model of the pages (error classification, code / name checks): hardware free, 1 s
#   build   links a PRIVATE game exe (the shared build dir's own objects and libs + online_page.c, lobby_page.c, the driver online_game_test.c and the online net
#           code of online_build.sh: mp5svc, the hub with MP5HUB_ONLINE, the vendored VLink / online transport) into $OUT/mp5_online_<B>.  No shared file is touched.
#   run     starts the service's local fake (node fake/server.mjs in /build/mp5-online: fresh in-memory database), one game process per console, each with its
#           own driver script (scripts/<scenario>.<console>.script), a STUN / TURN simulator for relay cases; prints the [onlinetest] lines and the verdict.
#           Scenarios: quick, code, invite, relay, pages (screenshots of every page: use host32gl)
# Run `run` under /build/mptools/heavy.sh: one slot holds all the consoles of a scenario.
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"; PORT_DIR="$HERE/../.."; NET="$HERE/.."; OUT="${OUT:-/tmp/mp_online}"; D="$(cd "$PORT_DIR/.." && pwd)/build"
V="$NET/vendor"; REPO="${MP5_ONLINE_REPO:-/build/mp5-online}"
case "${1:-}" in
unit)
  gcc -m32 -DMP5_ONLINE_NO_UI -Wall -I"$V" -o /tmp/online_unit "$HERE/online_unit.c" "$NET/ui/online_page.c" && /tmp/online_unit ;;
build)
  B="${2:-host32}"; mkdir -p "$OUT/net"
  [ "${SKIP_NET:-0}" = 1 ] || "$HERE/online_build.sh" "$OUT/net" -m32 >/dev/null || exit 1
  cd "$D/$B" || exit 1
  for f in "$NET/ui/online_page.c" "$NET/ui/lobby_page.c" "$HERE/online_game_test.c"; do
    CMD=$(ninja -t commands mp5_game | grep "net/ui/hub_page.c" | head -1 | sed "s#/usr/bin/ccache ##; s#-o CMakeFiles/mp5_game.dir/net/ui/hub_page.c.o -c [^ ]*hub_page.c#-DMP5HUB_ONLINE=1 -I$V -D_GNU_SOURCE -o $OUT/$B.$(basename "${f%.c}").o -c $f#; s#-MD -MT [^ ]* -MF [^ ]*##")
    eval "$CMD" || exit 1
  done
  ;&
link)
  B="${2:-host32}"; cd "$D/$B" || exit 1
  LINK=$(ninja -t commands mp5_host32 | tail -1 | sed 's#^: && ##; s# && :$##')
  N="$OUT/net"
  EXTRA="$OUT/$B.online_page.o $OUT/$B.lobby_page.o $OUT/$B.online_game_test.o $N/mp5net_hub_online.o $N/mp5svc.o $N/mp5net_core.o $N/hdnet_tx_udp.o $N/hdnet_auth.o $N/np_crypto.o $N/monocypher.o $N/mp5hub_stubs.o"
  for o in hdnet_tx_vlink hdnet_port_log vlink vlink_udp vlink_online np_glue np_https np_https_sys np_keyboard_host np_net np_hash np_turn np_stun np_peer np_online np_fault np_signal_fake np_signal_http np_http np_http_plain np_udp_posix np_upnp np_natpmp; do EXTRA="$EXTRA $N/$o.o"; done
  LINK=$(echo "$LINK" | sed "s#-o mp5_host32#-o $OUT/mp5_online_$B $EXTRA#; s#-Wl,-Map=[^ ]*##; s# -Wl,--allow-multiple-definition# -Wl,--allow-multiple-definition -Wl,--wrap=mp5net_det_frame -Wl,--wrap=host_pad_state#")
  eval "$LINK -lpthread" && echo "built $OUT/mp5_online_$B" ;;
run|all)
  GL=""; case "${3:-host32}" in *gl) GL="--gl";; esac
  exec python3 "$HERE/online_scen.py" --exe "$OUT/mp5_online_${3:-host32}" --out "${SCEN_OUT:-$OUT/scen}" --repo "$REPO" --scen "${2:-quick}" $GL ;;
*) sed -n 2,12p "$0"; exit 64 ;;
esac
