#!/bin/sh
# Builds and runs port/tests/trxptr_test.c (x86-32). usage: trxptr_test.sh [builddir-with-casefix] [outdir]
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
bd=${1:-$root/build/host32}
out=${2:-/tmp/trxtest}
mkdir -p "$out"
gcc -m32 -fpermissive -DBYTESWAPPING=1 -DMTX_USE_C=1 -DTARGET_HOST=1 -DTARGET_PC=1 -DVERSION=0 -I$root/port/include -I$root/port/config -I$root/src \
  -I$bd/casefix -O2 -std=gnu11 -funsigned-char -fno-strict-aliasing -fwrapv -w -ffunction-sections -fdata-sections \
  -include $root/port/include/port/pc_compat.h -idirafter $root/include -include $root/port/include/port/kr/dol.h \
  $root/port/tests/trxptr_test.c -Wl,--gc-sections -lm -o "$out/trx"
"$out/trx"
