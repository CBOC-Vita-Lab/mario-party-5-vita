#!/bin/bash
# V2b unit tests (host gcc, no game build needed):  port/config/tests/run_tests.sh [path to extracted disc]
set -e
D=$(cd "$(dirname "$0")/.." && pwd); V=$D/../vita/src; T=$(mktemp -d)
gcc -Wall -I$D $D/tests/test_settings.c $D/mp5_settings.c -o $T/settings && $T/settings
gcc -Wall -I$V -I$V/ui $D/tests/test_pad.c $V/pad_map_core.c $V/ui/controls_layout.c -o $T/pad && $T/pad
gcc -Wall -I$V $D/tests/test_plan.c $V/pad_plan_core.c -o $T/plan && $T/plan
gcc -Wall -I$V $D/tests/test_seats.c $V/pad_seats.c -o $T/seats && $T/seats
gcc -Wall -I$D/tests/stubs -I$V -I$D -I$V/ui $D/tests/test_seat_pads.c $V/pad_map.c $V/pad_seats.c $V/pad_plan_core.c $V/pad_map_core.c $V/ui/controls_layout.c $D/mp5_settings.c -o $T/seatpads && $T/seatpads
python3 -I $D/tests/audit_settings_keys.py --quiet
DISC=${1:-/build/mp5-disc}
if [ -f $DISC/files/mess/messdata_eng.bin ]; then
  gcc -w -O1 -I$D -I$D/../include $D/tests/test_msgfix.c $D/mp5_msgfix.c -o $T/msgfix && $T/msgfix $DISC/files/mess/messdata_eng.bin
fi
python3 -I $V/ui/gen_glyphs.py $T/g.inc && cmp $T/g.inc $V/ui/glyphs_data.inc && echo "glyphs_data.inc is current"
bash "$(dirname "$0")/unread_test.sh" | tail -1
