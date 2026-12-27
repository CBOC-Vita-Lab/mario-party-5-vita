#!/bin/sh
# Host tests of the vita sources (fake data folder, no kernel calls): port/vita/tests/run_tests.sh
set -e
D=$(cd "$(dirname "$0")" && pwd); S=$D/../src; T=${TMPDIR:-/tmp}/mp5-vita-tests; mkdir -p $T
gcc -Wall -DMELEE_HD_ROOT='"/tmp/mp5-lg-data"' -I$S $D/launch_guard_test.c $S/launch_guard.c $S/vita_log.c $S/vita_config.c -o $T/launch_guard_test
$T/launch_guard_test
# P10 shots / marks: schedule, PPM at the asked second, [mark] lines; and the release build must contain no "shot_at_s"
mkdir -p $T/shots
gcc -Wall -DMELEE_HD_ROOT='"/tmp/mp5-shots-data"' -DMP5_SHOTS_DIR='"'$T'/shots"' -I$S $D/shots_test.c $S/vita_shots.c -o $T/shots_test
$T/shots_test
gcc -Wall -c -DMELEE_VITA_RELEASE=1 -DMELEE_HD_ROOT='"/tmp/mp5-shots-data"' -I$S $S/vita_shots.c -o $T/vita_shots_rel.o
if strings $T/vita_shots_rel.o | grep -q shot_at_s; then echo "FAIL: shot_at_s in the release object"; exit 1; else echo "release object: no shot_at_s (ok)"; fi
sh "$D/watchdog_test.sh"
# two threads wait while the disc thread asks "Try again / Exit"
gcc -O1 -Wall $D/disc_ask_test.c $S/disc/mp5_dworker.c -o $T/disc_ask_test -lpthread
$T/disc_ask_test
