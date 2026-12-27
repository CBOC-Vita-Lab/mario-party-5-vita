#!/bin/bash
# Host test of Settings > Game > Unlock Everything against the game's own gamework.c.   usage: unlock_test.sh
set -e
R=$(cd "$(dirname "$0")/../../.." && pwd); T=$(mktemp -d); P=$R/port
INC="-DTARGET_HOST=1 -DTARGET_PC=1 -DBYTESWAPPING=1 -I$P/include -I$P/config -I$P/gx/sdk-gx/include -I/build/mp5/build/GP5E01_00/include -std=gnu11 -funsigned-char -fno-strict-aliasing -fwrapv -fpermissive -include $P/include/port/pc_compat.h -idirafter $R/include"
gcc -m32 -w $INC "$P/config/tests/test_unlock.c" "$R/src/game/gamework.c" "$P/runtime/unlock_all.c" "$P/config/mp5_settings.c" -o "$T/unlock" -lm && "$T/unlock"
rm -rf "$T"
# every read of an unlock flag in the game goes through GW_UNLOCKED / GW_SDPART_FLAG; what is listed here is a write, the save format or an award
bad=$(cd "$R" && grep -rnE '(==|!=|if ?\(|\|\||&&|!) *\(?GwCommon\.(w07Unlock|veryHardUnlock|m562VeryHardUnlock|mgUnlock)' src --include=*.c --include=*.cpp | grep -v GW_UNLOCKED || true)
[ -z "$bad" ] && echo "all unlock flag reads go through the overlay" || { echo "reads that miss the overlay:"; echo "$bad"; exit 1; }
