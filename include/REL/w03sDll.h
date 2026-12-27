#ifndef REL_W03SDLL_H
#define REL_W03SDLL_H

#include "game/board/main.h"
#include "game/board/model.h"
#include "game/board/masu.h"

// Mario Party 5 Story Mode world 3 board (w03sDll)
// Work struct (0x1C8 bytes) with offsets taken from the asm.
typedef struct MB3_Work_s {
    int objMdlId[2]; //0x00
    ANIMDATA *animId[4]; //0x08
    int unk18[2]; //0x18 (unused)
    s16 splash1EffId[3]; //0x20
    s16 splash2EffId[3]; //0x26
    s16 eff2C; //0x2C
    s16 eff2E; //0x2E
    s16 eff30; //0x30 impact effect
    s16 eff32; //0x32
    u8 unk34[0x1C8 - 0x34]; //0x34 (unused)
} MB3_WORK;

#endif
