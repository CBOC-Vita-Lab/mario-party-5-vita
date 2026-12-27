#ifndef REL_W05SDLL_H
#define REL_W05SDLL_H

#include "game/board/main.h"
#include "game/board/model.h"
#include "game/board/masu.h"

// Mario Party 5 Story Mode world 5 board (w05sDll)
// Work struct (0x88 bytes) with offsets taken from the asm.
typedef struct MB5S_Work_s {
    int bgMdlId; //0x00
    int areaBaseMdlId; //0x04
    int bgPillarMdlId; //0x08
    int startMdlId; //0x0C
    int rocketPathMdlId[3]; //0x10
    int launchBMdlId[3]; //0x1C
    int rocketMdlId[3]; //0x28
    int warpBaseMdlId[2]; //0x34
    int arrowMdlId[9]; //0x3C
    int warpMdlId[2]; //0x60
    int warpLayerMdlId[2]; //0x68
    int radarBodyMdlId[2]; //0x70
    int treeMdlId[2]; //0x78
    int rocketLightMdlId[2]; //0x80
} MB5S_WORK;

#endif
