#!/bin/sh
# Builds and runs port/tests/envelope_test.c twice: x86-32 (scalar paths) and, when an ARM cross toolchain and qemu-arm are present,
# ARMv7 NEON (the paths the Vita runs). usage: envelope_test.sh [builddir-with-casefix] [outdir]
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
bd=${1:-$root/build/host32}
out=${2:-/tmp/envtest}
mkdir -p "$out"
flags="-DBYTESWAPPING=1 -DMTX_USE_C=1 -DTARGET_HOST=1 -DTARGET_PC=1 -DVERSION=0 -I$root/port/include -I$root/port/config -I$root/src \
 -I$root/port/include -I$bd/casefix -O2 -std=gnu11 -funsigned-char -fno-strict-aliasing -fwrapv -ffp-contract=off -w -Wno-implicit-function-declaration -Wno-int-conversion -ffunction-sections -fdata-sections \
 -include $root/port/include/port/pc_compat.h -idirafter $root/include -include $root/port/include/port/kr/dol.h"
src="$root/port/tests/envelope_test.c $root/port/runtime/mtx_host.c $root/port/runtime/skin_thread.c $root/src/game/hsfex.c"
echo "== x86-32"
gcc -m32 -fpermissive $flags $src -Wl,--gc-sections -lm -pthread -o "$out/env_x86"
"$out/env_x86"
if command -v clang >/dev/null && command -v qemu-arm >/dev/null && [ -d /usr/arm-linux-gnueabihf ]; then
    echo "== ARMv7 NEON"
    clang --target=arm-linux-gnueabihf -march=armv7-a -mfpu=neon -mfloat-abi=hard -fuse-ld=lld -static $flags $src -Wl,--gc-sections -lm -pthread -o "$out/env_arm"
    qemu-arm "$out/env_arm"
fi
