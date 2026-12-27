#!/bin/bash
# builds and runs ws_hud_test.c (host, 32 bit)
set -e
r=$(cd "$(dirname "$0")/../.." && pwd); o=${TMPDIR:-/tmp}/ws_hud_test
F="-DBYTESWAPPING=1 -DMTX_USE_C=1 -DTARGET_HOST=1 -DTARGET_PC=1 -DVERSION=0 -I$r/port/include -I$r/port/config -I$r/port/vita/src/ui -I$r/port/runtime -I$r/src -O1 -g -std=gnu11 -m32 -fno-pie -no-pie -funsigned-char -fno-strict-aliasing -fwrapv -fpermissive -w -include $r/port/include/port/pc_compat.h -idirafter $r/include -include $r/port/include/port/kr/dol.h"
gcc $F "$r/port/tests/ws_hud_test.c" "$r/src/game/sprman.c" "$r/port/runtime/widescreen.c" "$r/port/runtime/ws_overrides.c" -o "$o" -lm -Wl,--unresolved-symbols=ignore-all
"$o"
