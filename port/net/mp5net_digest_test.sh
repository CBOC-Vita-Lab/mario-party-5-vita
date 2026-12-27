#!/bin/bash
# Build and run the digest unit test and cost benchmark (host x86-32, same flags as the game runtime). No game, no disc, a few MB.
set -e
R=/build/mp5-port; cd "$R"
FL=$(grep -A4 "runtime/state_probe.c.o:" build/host32/build.ninja | sed -n 's/^  FLAGS = //p')
INC=$(grep -A4 "runtime/state_probe.c.o:" build/host32/build.ninja | sed -n 's/^  INCLUDES = //p')
DEF=$(grep -A4 "runtime/state_probe.c.o:" build/host32/build.ninja | sed -n 's/^  DEFINES = //p')
gcc $DEF $FL $INC -Iport/net -O2 -no-pie port/net/mp5net_digest_test.c port/net/mp5net_digest.c -o /tmp/mp5net_digest_test
T=/tmp/mp5net_digest_test
$T
MP5_NET_DIGEST_LOG=/tmp/m01_a.log MP5_NET_STATE_LOG=/tmp/m01_a.state MP5_NET_DIGEST_STATS=1 $T 6000
MP5_NET_DIGEST_LOG=/tmp/m01_b.log $T 6000
MP5_NET_DIGEST_LOG=/tmp/m01_p.log $T 6000 4321:coin3 2>&1 | grep -v "^$"
cmp /tmp/m01_a.log /tmp/m01_b.log && echo "two runs: digest files byte-identical ($(wc -c < /tmp/m01_a.log) bytes)"
python3 port/net/mp5net_digest_diff.py /tmp/m01_a.log /tmp/m01_b.log
python3 port/net/mp5net_digest_diff.py /tmp/m01_a.log /tmp/m01_p.log || true
