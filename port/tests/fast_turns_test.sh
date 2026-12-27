#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Settings > Computer Turns against the frame clock, on this computer: port/tests/fast_turns_test.sh
set -e
P=$(cd "$(dirname "$0")/.." && pwd); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
mkdir -p "$T/psp2/kernel"
cat > "$T/psp2/display.h" <<'H'
#include <stdint.h>
int sceDisplayGetVcount(void);
H
cat > "$T/psp2/kernel/processmgr.h" <<'H'
#include <stdint.h>
uint64_t sceKernelGetProcessTimeWide(void);
H
cat > "$T/psp2/kernel/threadmgr.h" <<'H'
typedef unsigned SceUInt;
int sceKernelDelayThread(SceUInt us);
H
cat > "$T/psp2/kernel/sysmem.h" <<'H'
typedef struct { int size, size_user, size_cdram, size_phycont; } SceKernelFreeMemorySizeInfo;
int sceKernelGetFreeMemorySize(SceKernelFreeMemorySizeInfo* p);
H
gcc -O1 -w -I"$T" -I"$P/include" -I"$P/config" -I"$P/vita/src" "$P/tests/fast_turns_test.c" "$P/vita/src/vita_pace.c" "$P/runtime/skip_draw.c" "$P/runtime/play_options.c" -o "$T/t"
"$T/t"; "$T/t" steady
