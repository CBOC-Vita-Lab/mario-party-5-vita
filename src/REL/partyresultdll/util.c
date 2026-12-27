#include "game/gamework.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/window.h"

static s8 teamNoTbl[90] = {
    -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, -1, -1,
    9, 10, 11, 12, 13, 14, 15, 16, -1, -1, -1, 17,
    18, 19, 20, 21, 22, 23, -1, -1, -1, -1, 24, 25,
    26, 27, 28, 29, -1, -1, -1, -1, -1, 30, 31, 32,
    33, 34, -1, -1, -1, -1, -1, -1, 35, 36, 37, 38,
    -1, -1, -1, -1, -1, -1, -1, 39, 40, 41, -1, -1,
    -1, -1, -1, -1, -1, -1, 42, 43, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, 44
};

s32 PResTeamNameMesGet(s16 a, s16 b)
{
    s32 no;
    if (a > 9 || b > 9) {
        return 0x8002D;
    }
    if (a < b) {
        no = teamNoTbl[b + a * 10];
    } else {
        no = teamNoTbl[a + b * 10];
    }
    if (no == -1) {
        return 0x8002D;
    }
    return no + 0x80000;
}

void PResBtnAWait(void)
{
    s16 i;
    i = 0;
    while (i < 4) {
        if (GwPlayerConf[i].type == 0) {
            break;
        }
        i++;
    }
    if (i == 4) {
        HuPrcSleep(30);
        return;
    }
    while (1) {
        if (HuPadBtnDown[0] & 0x100) {
            break;
        }
        HuPrcVSleep();
    }
}

void PResComInputWait(s16 winId)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            return;
        }
    }
    HuWinComKeyWait(0x100, 0x100, 0x100, 0x100, 30);
    HuWinComKeyWait(0x100, 0x100, 0x100, 0x100, 30);
    HuWinComKeyWait(0x100, 0x100, 0x100, 0x100, 30);
    HuWinComKeyWait(0x100, 0x100, 0x100, 0x100, 30);
    HuWinComKeyWait(0x100, 0x100, 0x100, 0x100, 30);
}
