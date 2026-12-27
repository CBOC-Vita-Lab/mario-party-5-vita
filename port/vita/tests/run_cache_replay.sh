#!/bin/bash
# P9: replays the recorded host DVD read traces through the real cache code.  usage: run_cache_replay.sh [budget_mb ...]   (default 0 8 32)
# Traces were taken with gdb on the null host build (break on do_read in runtime/dvd_host.c, print "R <entry> <len> <off> <path>"):
#   MP5_DISC=/build/mp5-disc gdb -batch -x cmds --args build/host32/mp5_host32 --frames 12000 --pad-script port/tests/party_toydream.pad
# (the paths in the traces point at the extracted disc, used only to read each file's size)
set -e
H=$(cd "$(dirname "$0")" && pwd); T=$(mktemp -d)
gcc -O1 -Wall -I$H/../src $H/cache_replay.c $H/../src/vita_disc_cache.c -o $T/replay
B=${*:-0 8 32}
for t in $H/traces/*.txt; do echo "== $(basename $t)"; $T/replay $t $B; done
cat $H/traces/*.txt > $T/both.txt; echo "== both traces back to back (a second visit to the same boards / minigames)"; $T/replay $T/both.txt $B
