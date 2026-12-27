#!/bin/sh
# usage: run_copy_test.sh     copy_test.cpp on x86 and, when vitasdk + arm-linux-gnueabihf-ld + qemu-arm are there, the NEON code on an emulated Cortex-A9
set -e
D=$(cd "$(dirname "$0")" && pwd); sdk=${VITASDK:-/usr/local/vitasdk}; out=$(mktemp -d); trap 'rm -rf "$out"' EXIT
g++ -std=gnu++17 -O2 -I"$D/.." "$D/copy_test.cpp" -o "$out/x86" && "$out/x86"
command -v qemu-arm >/dev/null && command -v arm-linux-gnueabihf-ld >/dev/null && [ -x "$sdk/bin/arm-vita-eabi-g++" ] || exit 0
f="-mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard -mthumb -O3 -std=gnu++17 -fno-exceptions -fno-rtti -fno-unwind-tables -fno-threadsafe-statics -munaligned-access -fno-short-enums"
"$sdk/bin/arm-vita-eabi-g++" $f -I"$D/.." -c "$D/copy_test.cpp" -o "$out/t.o"
L=/usr/arm-linux-gnueabihf/lib; g=$("$sdk/bin/arm-vita-eabi-gcc" -mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard -mthumb -print-libgcc-file-name)
arm-linux-gnueabihf-ld -static --unresolved-symbols=ignore-all --no-warn-mismatch "$L/crt1.o" "$L/crti.o" "$out/t.o" --start-group "$L/libc.a" "$g" --end-group "$L/crtn.o" -o "$out/arm" 2>"$out/err" || { cat "$out/err"; exit 1; }
echo "qemu-arm:"; qemu-arm -cpu cortex-a9 "$out/arm"
