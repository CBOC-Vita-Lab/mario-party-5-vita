#!/usr/bin/env bash
# The real game (null build): consoles that drop out of a party and come back, also while the board waits for exactly their player.  The last epoch has to be the
# same on all consoles, frame by frame.     rejoin_cases.sh <exe>      (one heavy slot, about 10 minutes; logs in $OUTROOT, default /tmp/mp5rejoin)
# Not a pass criterion here: a console that runs into --frames before the others (longer FRAMES=, shorter end mark).
HERE="$(cd "$(dirname "$0")" && pwd)"; X=$1
export OUTROOT=${OUTROOT:-/tmp/mp5rejoin} MP5_NET_DROP_MS=3000 MP5_TEST_TURNS=8 PAD=${PAD:-$HERE/rejoin_party.pad} FRAMES=${FRAMES:-70000} CASE_TIMEOUT=300; rc=0
r() { "$HERE/game_case.sh" "$X" "$@" || rc=1; }
r names 2 24000 env=c0:MP5_NET_NAME=HIPPO env=c1:MP5_NET_NAME=ZEBRA env=c1:MP5_TEST_PAUSE_AT=8000 env=c1:MP5_TEST_PAUSE_MS=3100 env=c1:MP5_TEST_REJOIN=16
# two consoles: the guest, then the host is gone for a moment; the last one keeps the party open
r two_guest 2 24000 env=c1:MP5_TEST_PAUSE_AT=8000 env=c1:MP5_TEST_PAUSE_MS=3100 env=c1:MP5_TEST_REJOIN=16
r two_host 2 24000 env=c0:MP5_TEST_PAUSE_AT=6500 env=c0:MP5_TEST_PAUSE_MS=3300 env=c0:MP5_TEST_REJOIN=16 env=MP5_NET_SEED=777
# gone while the board asks this player something
r two_choice 2 24000 env=c1:MP5_TEST_PAUSE_AT=4000 env=c1:MP5_TEST_PAUSE_ON=choice env=c1:MP5_TEST_PAUSE_MS=3100 env=c1:MP5_TEST_REJOIN=16
# three consoles, the same one twice
r three_choice_twice 3 24000 env=c2:MP5_TEST_PAUSE_AT=4000,2000 env=c2:MP5_TEST_PAUSE_ON=choice env=c2:MP5_TEST_PAUSE_MS=3800 env=c2:MP5_TEST_REJOIN=100
# both guests of three away at the same time: they come back one per turn
r three_two_away 3 24000 env=c1:MP5_TEST_PAUSE_AT=8000 env=c1:MP5_TEST_PAUSE_MS=3800 env=c1:MP5_TEST_REJOIN=16 env=c2:MP5_TEST_PAUSE_AT=8000 env=c2:MP5_TEST_PAUSE_MS=3900 env=c2:MP5_TEST_REJOIN=100
# one console loads longer than the other: the board starts on the same step
EXPECT_LOG="board starts at lockstep frame 2[0-9][0-9]" r two_slow_load 2 24000 env=c1:MP5_TEST_PAUSE_AT=8000 env=c1:MP5_TEST_PAUSE_MS=3300 env=c1:MP5_TEST_REJOIN=16 env=c0:MP5_TEST_SLOW_LOAD=70
# a console that has played a party of its own before (the control, MP5_TEST_PAST=2, is out of sync from step 0)
r past 2 6000 env=c1:MP5_TEST_PAST=1
# nobody's log has another player's name
for c in 0 1; do grep -q "$([ $c = 0 ] && echo ZEBRA || echo HIPPO)" "$OUTROOT/names/c$c.log" 2>/dev/null && { echo "FAIL names: console $c logs the other player's name"; rc=1; }; done
exit $rc
