#!/bin/sh
# Host test of the hang watch (P5): progress detector, freeze combo, watchdog step, boot controller 45 s / 240 s screens.  No Vita SDK needed.
set -e
D=$(cd "$(dirname "$0")" && pwd); S=$D/../src; O=${TMPDIR:-/tmp}/mp5_watchdog_test; mkdir -p "$O"
INC="-I$D/stubs -I$S -I$S/ui -I$D/../.. -I$D/../../config"
gcc -std=gnu11 -Wall -Wextra -DMP5_WATCHDOG_TEST -DMELEE_HD_ROOT='"'$O'/data"' $INC -c "$S/vita_watchdog.c" -o "$O/wd.o"
gcc -std=gnu11 -Wall $INC -c "$S/ui/boot.c" -o "$O/boot.o"
gcc -std=gnu11 -Wall $INC -c "$S/ui/boot_ctl.c" -o "$O/boot_ctl.o"
gcc -std=gnu11 -Wall -Wno-unused-function $INC -c "$D/watchdog_test.c" -o "$O/test.o"
gcc "$O/test.o" "$O/wd.o" "$O/boot.o" "$O/boot_ctl.o" -o "$O/watchdog_test" -lpthread -lm
"$O/watchdog_test"
