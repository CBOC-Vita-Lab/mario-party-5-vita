#!/bin/bash
# Save format and import test.  Needs clang (PowerPC target) + llvm-objcopy + gcc -m32.   usage: save_format_test.sh [outdir]
set -eu
R=$(cd "$(dirname "$0")/../../.." && pwd); T=${1:-$(mktemp -d)}; mkdir -p "$T"; P=$R/port
command -v clang >/dev/null && command -v llvm-objcopy >/dev/null || { echo "SKIP: needs clang and llvm-objcopy"; exit 0; }
python3 -I "$P/config/tests/save_format_gen.py" "$R/include/game/gamework.h" "$T"
# the reference image: GameCube (PowerPC, big endian) struct layout, one section per array
{ echo 'typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;'
  echo 'typedef long long OSTime;'
  echo '#define FX_SECTION(n) __attribute__((section(".fx." #n)))'
  echo '#include "fx_types.h"'
  echo '#include "fx_data.inc"'; } > "$T/fx_ppc.c"
clang --target=powerpc-unknown-eabi -ffreestanding -w -c "$T/fx_ppc.c" -o "$T/fx_ppc.o"
for n in fx_common fx_system fx_player fx_sd; do llvm-objcopy --dump-section ".fx.$n=$T/$n.bin" "$T/fx_ppc.o"; done
# the port's converters, cut out of the game source so the test runs the shipped code
{ echo '#if 1'; awk '/^#define SL_GC_SIZEOF_GWDECASCORE/{p=1} /^#define SL_CUR_SLOT_MESS/{p=0} p' "$R/src/game/saveload.c"; } > "$T/sl_pack.inc"
INC="-DMP5_NO_HITCH -DTARGET_HOST=1 -DTARGET_PC=1 -DBYTESWAPPING=1 -I$T -I$P/include -I$P/config -I$P/runtime -I$P/gx/sdk-gx/include -I/build/mp5/build/GP5E01_00/include -std=gnu11 -funsigned-char -fno-strict-aliasing -fwrapv -include $P/include/port/pc_compat.h -idirafter $R/include"
gcc -m32 -w $INC "$P/config/tests/test_save_format.c" "$P/runtime/card_host.c" -o "$T/savefmt"
rm -rf "$T/save"; "$T/savefmt" "$T" "$T/save"
