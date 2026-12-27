#!/usr/bin/env bash
# Builds the disc reader fuzz harness: ./fuzz_disc_build.sh [outdir=/tmp/mp5fuzz_disc] [-m32|-m64 (default -m32: the Vita is 32-bit)]
# gcc, ASan + UBSan, edge coverage (trace-pc) on the readers and on the vendored decoders.  Light job (a few small files, nice it).
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"; OUT="${1:-/tmp/mp5fuzz_disc}"; M="${2:--m32}"
S="$HERE/../src/disc"; D="$HERE/../../third_party/discfmt"
mkdir -p "$OUT"
SAN="-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -fno-pie"
COV="-fsanitize-coverage=trace-pc"
INC="-I$D/zstd -I$D/zstd/common -I$D/zstd/decompress -I$D/lzma -I$D/bzip2"
CF="$M -O1 -g -w $SAN $COV -DZSTD_DISABLE_ASM=1 -DZSTD_LEGACY_SUPPORT=0 -DBZ_NO_STDIO $INC"
for f in $D/zstd/common/{debug,entropy_common,error_private,fse_decompress,xxhash,zstd_common}.c $D/zstd/decompress/{huf_decompress,zstd_ddict,zstd_decompress,zstd_decompress_block}.c $D/lzma/LzmaDec.c $D/lzma/Lzma2Dec.c \
         $D/bzip2/{blocksort,bzlib,compress,crctable,decompress,huffman,randtable}.c $S/{mp5_dimg,mp5_dcodec,mp5_inflate,mp5_dfind,mp5_dconv}.c; do
  o="$OUT/$(basename "$f" .c).o"
  [ "$o" -nt "$f" ] && [ "$o" -nt "$S/mp5_dimg.h" ] && [ "$o" -nt "$S/mp5_dconv.h" ] && [ "$o" -nt "$S/mp5_dfind.h" ] || gcc $CF -c "$f" -o "$o"
done
g++ $M -std=c++17 -O1 -g -w $SAN -I"$HERE" -c "$HERE/fuzz_disc.cpp" -o "$OUT/fuzz_disc.o"
g++ $M $SAN -no-pie -o "$OUT/fuzz_disc" "$OUT"/*.o
echo "built $OUT/fuzz_disc ($M)"
