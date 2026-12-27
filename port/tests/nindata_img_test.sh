#!/bin/bash
# Nintendo-data loader on disc images (host).  Run through /build/mptools/heavy.sh.  Needs disc_formats_test.sh build+gen first (objects and images in /tmp/disc_setup),
# the extracted disc (/build/mp5-disc) and the real RVZ.  Nothing game-related is written outside /tmp.
#   nindata_img_test.sh
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
T=${DISC_TMP:-/tmp/disc_setup}; M=${M:--m32}; O=$T/obj$M; D=$ROOT/third_party/discfmt
REPO=$(cd "$ROOT/.." && pwd)
[ -f $O/mp5_dimg.o ] || "$ROOT/tests/disc_formats_test.sh" build
sed 's/static int done;/int done;/' $ROOT/runtime/nindata.c > $T/nindata_copy.c
gcc $M -O1 -w -std=gnu11 -funsigned-char -fno-strict-aliasing -fwrapv -fpermissive -include $ROOT/include/port/pc_compat.h -DBYTESWAPPING=1 -DTARGET_HOST=1 -DTARGET_PC=1 -DVERSION=0 -DNINDATA_SRC='"'$T/nindata_copy.c'"' -I$ROOT/runtime -I$ROOT/include -I$ROOT/config -I$REPO/build/host32/casefix -idirafter $REPO/include -I$D/zstd -I$D/lzma -I$D/bzip2 \
    -c $ROOT/tests/nindata_img_test.c -o $T/nindata_img_test.o
gcc $M -o $T/nindata_img_test$M $T/nindata_img_test.o $O/mp5_dimg.o $O/mp5_dcodec.o $O/mp5_inflate.o $O/{debug,entropy_common,error_private,fse_decompress,xxhash,zstd_common,huf_decompress,zstd_ddict,zstd_decompress,zstd_decompress_block,LzmaDec,Lzma2Dec}.o $O/bz_*.o
REAL="/build/private/mp5/Mario Party 5 (USA).rvz"
ARGS=(real_rvz="$REAL")
for f in iso=mp5.iso gcz=mp5.gcz ciso=mp5.ciso rvz_zstd=mp5_zstd.rvz rvz_lzma=mp5_lzma.rvz wia_lzma=mp5_lzma.wia; do [ -f $T/${f#*=} ] && ARGS+=(${f%%=*}=$T/${f#*=}); done
$T/nindata_img_test$M /build/mp5-disc "${ARGS[@]}"
