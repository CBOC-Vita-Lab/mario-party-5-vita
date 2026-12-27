#!/bin/sh
# Host test of the sleep/resume logic with stubbed kernel calls (no Vita SDK needed).
set -e
D=$(cd "$(dirname "$0")" && pwd); S=$D/../src; O=${TMPDIR:-/tmp}/mp5_power_test
gcc -std=gnu11 -Wall -Wextra -DMP5_POWER_TEST -I"$D/stubs" -I"$S" -I"$D/../.." -I"$D/../../runtime" -o "$O" "$D/power_test.c" "$S/vita_power.c"
"$O"
