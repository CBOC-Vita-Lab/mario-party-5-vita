#!/bin/bash
# Host test of the "Prepare the disc for faster loading" flow and the screen controller's setup panel (needs the synthetic images of port/tests/disc_formats_test.sh gen).
#   disc_prep_test.sh [image dir]      default /tmp/disc_setup.  Run it through /build/mptools/heavy.sh.
set -e
D=$(cd "$(dirname "$0")" && pwd); S=$D/../src; R=$D/../..; T=${1:-/tmp/disc_setup}; M=${M:--m32}; O=$T/obj$M; W=${TMPDIR:-/tmp}/mp5_prep_test$M; mkdir -p "$W"
[ -f $O/mp5_dimg.o ] || sh $R/tests/disc_formats_test.sh build
INC="-I$D/stubs -I$S -I$S/ui -I$R -I$R/config"
FL="$M -std=gnu11 -Wall -Wextra -Wno-unused-parameter -O1"
gcc $FL -I$S/disc -c $S/disc/mp5_dprep.c -o $W/dprep.o
gcc $FL $INC -c $S/ui/boot.c -o $W/boot.o
gcc $FL $INC -c $S/ui/boot_ctl.c -o $W/boot_ctl.o
gcc $FL $INC -c $D/disc_prep_test.c -o $W/test.o
gcc $M -o $W/disc_prep_test $W/test.o $W/dprep.o $W/boot.o $W/boot_ctl.o $O/mp5_dconv.o $O/mp5_dimg.o $O/mp5_dcodec.o $O/mp5_inflate.o \
    $O/{debug,entropy_common,error_private,fse_decompress,xxhash,zstd_common,huf_decompress,zstd_ddict,zstd_decompress,zstd_decompress_block,LzmaDec,Lzma2Dec}.o $O/bz_*.o -lpthread -lm
"$W/disc_prep_test" "$T"
