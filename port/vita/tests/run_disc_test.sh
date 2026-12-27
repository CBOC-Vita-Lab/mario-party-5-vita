#!/bin/bash
# P9 host test (x86-32, no Vita): disc read retries / Try again screen, FST limits, whole-file cache.  usage: port/vita/tests/run_disc_test.sh
set -e
H=$(cd "$(dirname "$0")" && pwd); P=$(cd "$H/../.." && pwd); V=$P/vita/src; T=$(mktemp -d)
INC="-I$H/stubs -I$P/runtime -I$V -I$V/ui -I$P/config -I$P/include -I$P/sdk/dolphin/include -I$P/gx/sdk-gx/include -I$P/audio"
FL="-m32 -O1 -g -std=gnu11 -funsigned-char -fno-strict-aliasing -fwrapv -fpermissive -w -DTARGET_HOST=1 -DTARGET_PC=1 -DBYTESWAPPING=1 -DMTX_USE_C=1 -include $P/include/port/pc_compat.h -idirafter $P/../include"
gcc $FL $INC -c $V/vita_disc_iso.c -o $T/iso.o
D=$P/third_party/discfmt; CF="-m32 -O1 -w -DZSTD_DISABLE_ASM=1 -DZSTD_LEGACY_SUPPORT=0 -DBZ_NO_STDIO -I$D/zstd -I$D/zstd/common -I$D/zstd/decompress -I$D/lzma -I$D/bzip2"
mkdir $T/fmt; (cd $T/fmt && gcc $CF -c $D/zstd/common/{debug,entropy_common,error_private,fse_decompress,xxhash,zstd_common}.c $D/zstd/decompress/{huf_decompress,zstd_ddict,zstd_decompress,zstd_decompress_block}.c \
  $D/lzma/{LzmaDec,Lzma2Dec}.c $D/bzip2/{blocksort,bzlib,compress,crctable,decompress,huffman,randtable}.c $V/disc/{mp5_dimg,mp5_dcodec,mp5_inflate,mp5_dworker}.c)
gcc $FL $INC -c $V/ui/boot.c -o $T/boot.o
gcc $FL $INC -c $V/ui/boot_ctl.c -o $T/boot_ctl.o
gcc $FL $INC -I$H -c $H/disc_resilience_test.c -o $T/test.o
gcc -m32 $T/test.o $T/iso.o $T/boot.o $T/boot_ctl.o $T/fmt/*.o -o $T/disc_test -lpthread -lm
if [ -n "$GDB" ]; then gdb -batch -ex run -ex bt $T/disc_test; else $T/disc_test; fi
