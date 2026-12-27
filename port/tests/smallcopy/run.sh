#!/bin/sh
# smallcopy brute force under qemu-arm.  Needs vitasdk (compiler), arm-linux-gnueabihf-ld (or MP5_ARM_LD) and qemu-arm.
set -e
here=$(cd "$(dirname "$0")" && pwd)
port="$here/../.."
sdk=${VITASDK:-/usr/local/vitasdk}
out=${SC_OUT:-$(mktemp -d)}
[ -n "$SC_OUT" ] || trap 'rm -rf "$out"' EXIT
flags="-mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard -mthumb -O3 -fno-strict-aliasing -fno-builtin -fno-tree-loop-distribute-patterns -fno-exceptions -fno-rtti -fno-unwind-tables -fno-asynchronous-unwind-tables -munaligned-access -fno-stack-protector -fno-threadsafe-statics -I$port/gx/vgx/include"
"$sdk/bin/arm-vita-eabi-g++" $flags -c "$port/vita/src/smallcopy_wrap.cpp" -o "$out/wrap.o"
"$sdk/bin/arm-vita-eabi-gcc" $flags -c "$port/vita/src/smallcopy_aeabi.S" -o "$out/asm.o"
"$sdk/bin/arm-vita-eabi-g++" $flags -c "$here/sc_test.cpp" -o "$out/test.o"
"${MP5_ARM_LD:-arm-linux-gnueabihf-ld}" -static -e _start "$out/test.o" "$out/wrap.o" "$out/asm.o" "$("$sdk/bin/arm-vita-eabi-gcc" $flags -print-libgcc-file-name)" -o "$out/t"
[ -n "$SC_BUILD_ONLY" ] || qemu-arm -cpu cortex-a9 "$out/t"
