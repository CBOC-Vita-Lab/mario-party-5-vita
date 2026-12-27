#!/bin/bash
# M2-2 lobby page tests.   usage: lobby_test.sh unit | build | scen [host32|host32gl] [scenarios]
#   unit   the model (seat rows, Start rule, message codec): hardware free, 1 s
#   build  the scripted console (lobby_toy, -m32) and the test objects into $OUT (default /tmp/m22lobby)
#   scen   links a PRIVATE exe (the shared build dir's own objects and libs, plus lobby_page.o, the net engine and lobby_host_test.o through
#          -Wl,--wrap=mp5net_det_frame, so no shared file is touched) and runs the scenarios host,guest,closed,leave through lobby_scen.py.
#          host32gl gives the PNGs (OUT/scen/<name>/shots); host32 (null back end) only checks behaviour.  The game run goes through heavy.sh
#          (ONE game host, ~2.6 GB: check `free -m` first).  Needs the shared build dir to be linked and healthy (a ninja build of mp5_host32 done).
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"; PORT="$HERE/../.."; NET="$HERE/.."; OUT="${OUT:-/tmp/m22lobby}"; D="$(cd "$PORT/.." && pwd)/build"
V="$NET/vendor"
case "${1:-}" in
unit)
  gcc -DMP5_LOBBY_NO_UI -I"$V" -Wall -o /tmp/lobby_unit "$HERE/lobby_unit.c" "$NET/ui/lobby_page.c" && /tmp/lobby_unit ;;
build)
  mkdir -p "$OUT/net"; NOVLINK=1 "$HERE/build_hub.sh" "$OUT/net" -m32 >/dev/null
  cc -m32 -DMP5_LOBBY_NO_UI -I"$V" -c "$NET/ui/lobby_page.c" -o "$OUT/net/lobby_model.o"
  c++ -m32 -std=c++17 -O2 -Wall -Wextra -Wno-unused-parameter -I"$NET" -I"$V" -c "$HERE/lobby_toy.cpp" -o "$OUT/net/lobby_toy.o"
  c++ -m32 -o "$OUT/net/lobby_toy" "$OUT"/net/{lobby_toy,lobby_model,mp5net_core,hdnet_tx_udp,hdnet_auth,np_crypto,mp5net_hub_udp,monocypher}.o
  echo "built $OUT/net/lobby_toy" ;;
scen)
  B="${2:-host32gl}"; SC="${3:-host,guest,closed,leave}"
  cd "$D/$B"
  # compile lobby_page.c and the driver with the game's own flags (taken from the hub page's compile command)
  for f in "$NET/ui/lobby_page.c" "$HERE/lobby_host_test.c"; do
    CMD=$(ninja -t commands mp5_game | grep "net/ui/hub_page.c" | head -1 | sed "s#-o CMakeFiles/mp5_game.dir/net/ui/hub_page.c.o -c [^ ]*hub_page.c#-I$V -D_GNU_SOURCE -o $OUT/$(basename "${f%.c}").o -c $f#; s#-MD -MT [^ ]* -MF [^ ]*##")
    eval "$CMD"
  done
  LINK=$(ninja -t commands mp5_host32 | tail -1 | sed 's#^: && ##; s# && :$##')
  EXTRA="$OUT/lobby_page.o $OUT/lobby_host_test.o $OUT/net/mp5net_core.o $OUT/net/hdnet_tx_udp.o $OUT/net/hdnet_auth.o $OUT/net/np_crypto.o $OUT/net/monocypher.o $OUT/net/mp5net_hub_udp.o"
  LINK=$(echo "$LINK" | sed "s#-o mp5_host32#-o $OUT/mp5_lobby_$B $EXTRA#; s#-Wl,-Map=[^ ]*##; s# -Wl,--allow-multiple-definition# -Wl,--allow-multiple-definition -Wl,--wrap=mp5net_det_frame#")
  eval "$LINK"
  python3 "$HERE/lobby_scen.py" --exe "$OUT/mp5_lobby_$B" --toy "$OUT/net/lobby_toy" --out "$OUT/scen" --scen "$SC" ;;
*) sed -n 2,9p "$0"; exit 64 ;;
esac
