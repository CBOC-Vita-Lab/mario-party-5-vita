#!/bin/bash
# M2-4: unit test of the end-of-party save merge (no game, no disc).
set -e
R=/build/mp5-port; cd "$R"
FL=$(grep -A4 "runtime/state_probe.c.o:" build/host32/build.ninja | sed -n 's/^  FLAGS = //p')
INC=$(grep -A4 "runtime/state_probe.c.o:" build/host32/build.ninja | sed -n 's/^  INCLUDES = //p')
DEF=$(grep -A4 "runtime/state_probe.c.o:" build/host32/build.ninja | sed -n 's/^  DEFINES = //p')
gcc $DEF $FL $INC -Iport/net -O1 -no-pie port/net/tests/save_merge_test.c port/net/mp5net_save.c -o /tmp/mp_harden/save_merge_test
/tmp/mp_harden/save_merge_test
