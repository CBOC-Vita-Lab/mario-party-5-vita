#!/bin/bash
# Regression test of the damaged-file fixes in the disc readers (review_disc).  Synthetic only (tests/disc_fuzz_seeds.py).  ASan + UBSan, -m32.
#   disc_damage_test.sh [work dir]     default /tmp/mp5_damage_test.  Light job: run it with nice (or through heavy.sh).
set -e
D=$(cd "$(dirname "$0")" && pwd); S=$D/../src/disc; R=$D/../..; V=$R/third_party/discfmt; W=${1:-/tmp/mp5_damage_test}; M=${M:--m32}
mkdir -p $W/obj
python3 -I $R/tests/disc_fuzz_seeds.py $W/seeds >/dev/null
SAN="-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer"
CF="$M -O1 -g -w $SAN -DZSTD_DISABLE_ASM=1 -DZSTD_LEGACY_SUPPORT=0 -DBZ_NO_STDIO -I$V/zstd -I$V/zstd/common -I$V/zstd/decompress -I$V/lzma -I$V/bzip2"
for f in $V/zstd/common/{debug,entropy_common,error_private,fse_decompress,xxhash,zstd_common}.c $V/zstd/decompress/{huf_decompress,zstd_ddict,zstd_decompress,zstd_decompress_block}.c $V/lzma/{LzmaDec,Lzma2Dec}.c \
         $V/bzip2/{blocksort,bzlib,compress,crctable,decompress,huffman,randtable}.c $S/{mp5_dimg,mp5_dcodec,mp5_inflate,mp5_dfind}.c; do
  o=$W/obj/$(basename $f .c).o
  [ $o -nt $f ] && [ $o -nt $S/mp5_dimg.h ] && [ $o -nt $S/mp5_dfind.h ] || gcc $CF -c $f -o $o
done
gcc $CF -I$S -c $D/disc_damage_test.c -o $W/obj/test.o
gcc $M $SAN -o $W/disc_damage_test $W/obj/*.o
$W/disc_damage_test $W/seeds
