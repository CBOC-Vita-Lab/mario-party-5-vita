#define HU_ORIG_HuAudFXPlayPan // original passes pan as int (no extsh)
#include "REL/mgmatchDll.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/mg/timer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/thpmain.h"
#include "game/window.h"
#include "game/wipe.h"
#include "dolphin.h"

typedef void (*VoidFunc)(void);
extern VoidFunc _ctors[];
extern VoidFunc _dtors[];

typedef MatchGame MatchSndEntry;

#define MATCH_POSE(p, st, motIdx)                                                              \
    if ((p)->state != (st)) {                                                                  \
        CharMotionShiftSet((p)->charNo, (p)->mot[motIdx], 0.0f, 15.0f, 0);                     \
        (p)->state = (st);                                                                     \
    }
#define MATCH_POSE_A(p, st, motIdx, attr)                                                      \
    if ((p)->state != (st)) {                                                                  \
        CharMotionShiftSet((p)->charNo, (p)->mot[motIdx], 0.0f, 15.0f, attr);                  \
        (p)->state = (st);                                                                     \
    }
#define MATCH_PAN(p, col) HuAudFXPlayPan(lbl_1_data_418[(p)->charNo][col], (s32)(24.0f * ((p)->unk28 / 500.0f)) + 0x40)


double sin(double);
double cos(double);
double acos(double);
double fmod(double, double);
#ifndef TARGET_PC
int abort(); // K&R int on purpose (as the implicit declaration the original code was built with); void changes fn_1_85C4 (TODO(shared header))
void *memset(void *, int, unsigned long); // TODO(shared header): MSL string.h is not included here
#else
#include <stdlib.h>
#include <string.h>
#endif
void ObjectSetup(void);
void fn_1_BC0(void);
void fn_1_9FC(void);
void fn_1_2994(void);
void fn_1_2E8(void);
void fn_1_85C4(void);
void fn_1_9984(void);
void fn_1_A524(void);
void fn_1_B2D8(void);
void fn_1_BE50(void);
void fn_1_112B8(void);
void fn_1_11F2C(void);
void fn_1_C638(void);
void fn_1_9844(void);
void fn_1_D184(void);

// Functions of score.c used from this unit
void fn_1_12404(s16 mode, s16 count, MatchPlayer *players, s8 *scores, s16 *models);
void fn_1_12934(void);
void fn_1_12AE4(s32 state);
s32 fn_1_12B08(void);
s32 fn_1_12B4C(void);
#ifdef TARGET_PC
// matches the definition in score.c (mode, div)
void fn_1_138B8(Vec *outPos, Vec *outScale, s32 slot, s32 col, s32 mode, float div, float z);
#else
// Only this arg order reproduces the original call's float-first evaluation; PPC passes the same registers
// either way. score.c defines (mode, div), which TARGET_PC builds use.
void fn_1_138B8(Vec *outPos, Vec *outScale, s32 slot, s32 col, float div, s32 mode, float z);
#endif
void fn_1_13C1C(s16 flag, s32 mode, s32 count, s32 *chars, s32 *scores);
void fn_1_15BC8(void);
void fn_1_15C74(MatchPlayer *players);
void fn_1_15DB8(MatchPlayer *players, Vec *pos);
void fn_1_15460(s16 layerNo);
void fn_1_15690(s32 type, s32 *chars, s32 *scores);
// mess.c
void fn_1_15F24(void);
void fn_1_15F88(void);
void fn_1_16018(void);
void fn_1_16080(void);
void fn_1_160F0(void);
void fn_1_161E8(void);
void fn_1_16250(void);
void fn_1_16574(void);
void fn_1_168A4(void);
void fn_1_169E0(void);
void fn_1_16A48(void);
void fn_1_16AC4(void);
void fn_1_16B20(void);
void fn_1_16B7C(void);
void fn_1_16BFC(void);
void fn_1_16C7C(void);
void fn_1_16CD8(void);
void fn_1_16D34(void);

MatchWork *lbl_1_bss_0;
MatchData *lbl_1_bss_4;
MatchWork lbl_1_bss_8;


s32 lbl_1_data_0[12] = { 0x8C0000, 0x8C0001, 0x8C0002, 0x8C0032, 0x8C0031, 0x8C0003, 0x8C0004, 0x8C0017, 0x8C0018, 0x8C005A, 0x8C0052, 0 };

float lbl_1_data_30[4][3] = {
    { -160.0f, 0.0f, 140.0f },
    { 0.0f, 0.0f, 140.0f },
    { 160.0f, 0.0f, 140.0f },
    { 320.0f, 0.0f, 140.0f }
};

float lbl_1_data_60[4][3] = {
    { 0.0f, 120.0f, 0.0f },
    { -280.0f, 120.0f, 260.0f },
    { -800.0f, 120.0f, 260.0f },
    { -280.0f, 120.0f, 50.0f }
};

float lbl_1_data_90[2][3] = {
    { 0.0f, -630.0f, -550.0f },
    { 0.0f, 580.0f, -550.0f }
};

float lbl_1_data_A8[3] = { 0.0f, 385.0f, 140.0f };

float lbl_1_data_B4[3] = { 0.0f, 250.0f, 140.0f };

MatchSndEntry lbl_1_data_C0[43] = {
    { 0xF, 0x1F5, 0, 0 },
    { 0x10, 0x1F6, 0, 0 },
    { 0x11, 0x1F7, 0, 0 },
    { 0x12, 0x1F8, 0, 0 },
    { 0x13, 0x1F9, 0, 0 },
    { 0x14, 0x1FA, 0, 0 },
    { 0x15, 0x1FB, 0, 0 },
    { 0x16, 0x1FC, 0, 0 },
    { 0x17, 0x1FD, 0, 0 },
    { 0x18, 0x1FE, 0, 0 },
    { 0x19, 0x1FF, 0, 0 },
    { 0x1A, 0x200, 0, 0 },
    { 0x1B, 0x201, 0, 0 },
    { 0x1C, 0x202, 0, 0 },
    { 0x1D, 0x203, 0, 0 },
    { 0x4A, 0x233, 0, 0 },
    { 0x4B, 0x234, 0, 0 },
    { 0x4C, 0x235, 0, 0 },
    { 0x4D, 0x236, 0, 0 },
    { 0x57, 0x240, 0, 0 },
    { 0x59, 0x243, 0, 0 },
    { 0x23, 0x209, 0, 0 },
    { 0x28, 0x20E, 0, 0 },
    { 0x29, 0x20F, 0, 0 },
    { 0x2A, 0x210, 0, 0 },
    { 0x2B, 0x211, 0, 0 },
    { 0x2C, 0x212, 0, 0 },
    { 0x2D, 0x213, 0, 0 },
    { 0x2E, 0x214, 0, 0 },
    { 0x2F, 0x215, 0, 0 },
    { 0x30, 0x216, 0, 0 },
    { 0x55, 0x23E, 0, 0 },
    { 0x1F, 0x205, 0, 0 },
    { 0x20, 0x206, 0, 0 },
    { 0x21, 0x207, 0, 0 },
    { 0x22, 0x208, 0, 0 },
    { 0x24, 0x20A, 0, 0 },
    { 0x25, 0x20B, 0, 0 },
    { 0x27, 0x20D, 0, 0 },
    { 0x4E, 0x237, 0, 0 },
    { 0x4F, 0x238, 0, 0 },
    { 0x51, 0x23A, 0, 0 },
    { 0x58, 0x241, 0, 0 },
};

float lbl_1_data_1C4[3] = { -9000.0f, 32387.902f, 5000.0f };

float lbl_1_data_1D0[9] = { 0.1f, 0.24f, 0.32f, 0.48f, 0.56f, 0.72f, 0.84f, 0.9f, 1.0f };

float lbl_1_data_1F4[9] = { 0.6f, 0.65f, 0.4f, 0.2f, 0.3f, 0.5f, 0.7f, 0.8f, 1.1f };

GXColor lbl_1_data_218[4] = {
    { 0x80, 0x80, 0x80, 0xFF },
    { 0x40, 0x40, 0x40, 0xFF },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x40, 0x40, 0x40, 0x80 },
};

HU3DPARMANPARAM lbl_1_data_228 = {
    0x28,
    0,
    0.3f,
    30.0f,
    10.0f,
    { 0.0f, -0.2f, 0.0f },
    2.0f,
    1.0f,
    40.0f,
    0.98f,
    2,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};

float lbl_1_data_278[14][3] = {
    { 184.0f, 0.0f, 180.0f },
    { 210.0f, 130.0f, 0.0f },
    { 0.0f, 180.0f, 230.0f },
    { 0.0f, 0.0f, 0.0f },
    { -199.0f, 0.0f, -220.0f },
    { 0.0f, -170.0f, 0.0f },
    { -120.0f, -200.0f, -166.0f },
    { 400.0f, 0.0f, 400.0f },
    { 400.0f, 400.0f, 0.0f },
    { 0.0f, 400.0f, 400.0f },
    { 0.0f, 0.0f, 0.0f },
    { -400.0f, 0.0f, -400.0f },
    { -400.0f, -400.0f, 0.0f },
    { 0.0f, -400.0f, -400.0f }
};

float lbl_1_data_320[6] = { 800.0f, 200.0f, 1000.0f, 9450.365f, 14472.124f, 4303.531f };

float lbl_1_data_338[6] = { -7.0f, 3.0f, -10.0f, -30.0f, -20.0f, -10.0f };

float lbl_1_data_350[4][4] = {
    { 2000.0f, 200.0f, 1000.0f, 0.0f },
    { 1300.0f, 280.0f, -2000.0f, 400.0f },
    { -500.0f, 1000.0f, -7000.0f, 800.0f },
    { -8000.0f, 3000.0f, -8000.0f, 1200.0f }
};

float lbl_1_data_390[3] = { -280.0f, 120.0f, 600.0f };

float lbl_1_data_39C[3] = { 1.0f, 580.0f, -2000.0f };

float lbl_1_data_3A8[5][3] = {
    { -160.0f, 270.0f, 350.0f },
    { 160.0f, 270.0f, 350.0f },
    { -210.0f, 270.0f, 350.0f },
    { 0.0f, 270.0f, 350.0f },
    { 210.0f, 270.0f, 350.0f }
};

float lbl_1_data_3E4[13] = { 100.0f, 110.0f, 140.0f, 140.0f, 115.0f, 130.0f, 100.0f, 105.0f, 100.0f, 110.0f, 110.0f, 110.0f, 110.0f };

s32 lbl_1_data_418[10][4] = {
    { 0x1F8, 0x200, 0x1FA, 0x1F9 },
    { 0x1E4, 0x1EC, 0x1E6, 0x1E5 },
    { 0x25C, 0x264, 0x25E, 0x25D },
    { 0x2AC, 0x2B4, 0x2AE, 0x2AD },
    { 0x284, 0x28C, 0x286, 0x285 },
    { 0x1BC, 0x1C4, 0x1BE, 0x1BD },
    { 0x298, 0x2A0, 0x29A, 0x299 },
    { 0x1D0, 0x1D8, 0x1D2, 0x1D1 },
    { 0x270, 0x278, 0x272, 0x271 },
    { 0x234, 0x23C, 0x236, 0x235 }
};

char lbl_1_data_4B8[] = "Load Time:%d\n";

char lbl_1_data_4C6[] = "Finished!\n";

char lbl_1_data_4D1[] = "S3TC_mg_movie";

char lbl_1_data_4DF[] = "Movie = %s\n";

char lbl_1_data_4EB[] = "%3.2f\n";

char lbl_1_data_4F2[] = "mgmatch.c : \202c\202k\202k\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201I\201I\n";

char lbl_1_data_51A[] = "\203o\203g\203\213\203Q\201[\203\200\201I\201I\n";

char lbl_1_data_52C[] = "\t Player %d = Rank %d\n";

char lbl_1_data_543[] = "VS 4 \203Q\201[\203\200\201I\201I\n";

char lbl_1_data_554[] = "\t Player %d = Bounus Coin %d\n";

char lbl_1_data_572[] = "\t          = Coin %d\n";

char lbl_1_data_588[] = "2 VS 2 \203Q\201[\203\200\201I\201I\n";

char lbl_1_data_59B[] = "\t Team %d = Coin %d\n";

char lbl_1_data_5B0[] = "\t        = Coin %d\n";

char lbl_1_data_5C4[] = "1 VS 3 \203Q\201[\203\200\201I\201I\n";

char lbl_1_data_5D7[] = "Player %d  Rank = %d [score : %d]\n";

char lbl_1_data_5FA[] = "Rank : %d Player %d [score : %d]\n";

char lbl_1_data_61C[] = "ALL COM!!\n";

char lbl_1_data_627[] = "%d\n";

char lbl_1_data_62B[] = "\225\227\221D SE Panning : %d\n";

char lbl_1_data_641[] = "\220\224\216\232 SE Panning 1 : %d\n";

char lbl_1_data_659[] = "\220\224\216\232 SE Panning 2 : %d\n";

char lbl_1_data_671[] = "\220\224\216\232 SE Panning 3 : %d\n";

char lbl_1_data_689[] = "Rank %d : Player %d\n";

char lbl_1_data_69E[] = "[No : %d] Rank %d\n";

char lbl_1_data_6B1[] = "%3.3f, %3.3f, %3.3f\n\000\000";


int _prolog(void)
{
    const VoidFunc *ctors = _ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;

    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void fn_1_A0(s8 *arr, s8 *arr2, s8 n)
{
    s32 i;
    s32 j;
    s8 tmp;
    s8 tmp2;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (arr[i] > arr[j]) {
                tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
                if (arr2 != 0) {
                    tmp2 = arr2[i];
                    arr2[i] = arr2[j];
                    arr2[j] = tmp2;
                }
            }
        }
    }
}

void fn_1_140(s8 *arr, s32 n)
{
    s8 buf[0x100];
    s32 i;
    s32 j;
    s32 pick;

    i = n;
    while (i-- != 0) {
        buf[i] = arr[i];
    }
    i = n;
    while (i-- != 0) {
        if (i != 0) {
            pick = frandmod(i + 1);
        } else {
            pick = 0;
        }
        arr[i] = buf[pick];
        for (j = 0; j <= i; j++) {
            if (j != pick && j > pick) {
                buf[j - 1] = buf[j];
            }
        }
    }
}

void fn_1_204(s32 frames)
{
    while (frames-- != 0) {
        HuPrcVSleep();
    }
}

void fn_1_240(s32 type, s32 time)
{
    WipeCreate(1, type, time);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

void fn_1_294(s32 type, s32 time)
{
    WipeCreate(2, type, time);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

void fn_1_2E8(void)
{
    u32 tick;
    s32 stat;

    lbl_1_bss_0->loadDone = 0;
    tick = OSGetTick();
    stat = HuDataDirReadAsync(mgDataTbl[lbl_1_bss_0->dirIdx].dataDir);
    while (!HuDataGetAsyncStat(stat)) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->loadDone = 1;
    OSReport(lbl_1_data_4B8, (OSGetTick() - tick) / (OS_TIMER_CLOCK / 1000));
    OSReport(lbl_1_data_4C6);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_3C4(s32 dirIdx)
{
    lbl_1_bss_0->dirIdx = dirIdx;
    HuDataDirClose(0x980000);
    HuDataDirClose(0x270000);
    CharModelDataClose(-1);
    if (fn_1_8B4(4) == 0) {
        HuPrcChildCreate(fn_1_2E8, 0xC8, 0x3000, 0, HuPrcCurrentGet());
        return;
    }
    lbl_1_bss_0->loadDone = 1;
}

s16 fn_1_458(void)
{
    return lbl_1_bss_0->winId;
}

void fn_1_46C(void)
{
    if (fn_1_8B4(0x20) == 0) {
        fn_1_87C(0x20);
        HuWinExOpen(lbl_1_bss_0->winId);
    }
}

void fn_1_4B4(void)
{
    if (fn_1_8B4(0x20) != 0) {
        fn_1_898(0x20);
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
}

s32 fn_1_510(void)
{
    return lbl_1_bss_4->cols;
}

u32 fn_1_528(void)
{
    return mgDataTbl[lbl_1_bss_4->games[lbl_1_bss_4->gameIdx[lbl_1_bss_4->round]].game].nameMes;
}

s8 fn_1_588(void)
{
    return lbl_1_bss_0->curPlayer;
}

s8 fn_1_59C(void)
{
    return lbl_1_bss_4->mode;
}

s8 fn_1_5B0(s32 i)
{
    return lbl_1_bss_0->players[i].playerNo;
}

void fn_1_5D0(s32 i, s32 time)
{
    omVibrate(lbl_1_bss_0->players[i].vibNo, time, 4, 2);
}

s8 fn_1_624(void)
{
    return lbl_1_bss_4->cur;
}

s32 fn_1_638(void)
{
    return lbl_1_bss_0->unkE00;
}

s32 fn_1_64C(s32 *rank, s32 *tieCnt, s32 *topScore)
{
    s32 i;
    s32 j;
    s32 ties;
    s32 tie;
    s8 cur;

    if (lbl_1_bss_4->mode != 0) {
        return 0;
    }
    ties = 0;
    for (i = 0; i < lbl_1_bss_4->nTeams; i++) {
        for (j = i + 1; j < lbl_1_bss_4->nTeams; j++) {
            if (lbl_1_bss_4->score[i] == lbl_1_bss_4->score[j]) {
                tie = i;
                ties++;
            }
        }
    }
    if (ties == 0) {
        return 0;
    }
    if (tieCnt == 0 || rank == 0) {
        return 1;
    }
    *tieCnt = ties;
    if (*tieCnt == 1) {
        *tieCnt += 1;
        *rank = 1;
        for (i = 0; i < lbl_1_bss_4->nTeams; i++) {
            if (tie != i && lbl_1_bss_4->score[tie] < lbl_1_bss_4->score[i]) {
                *rank += 1;
            }
        }
        if (topScore != 0) {
            *topScore = lbl_1_bss_4->score[tie];
        }
    } else {
        *rank = 2;
        if (topScore != 0) {
            cur = lbl_1_bss_4->cur;
            if (cur == 0) {
                *topScore = lbl_1_bss_4->score[1];
            } else {
                *topScore = lbl_1_bss_4->score[0];
            }
        }
    }
    return 1;
}

void fn_1_87C(s32 mask)
{
    lbl_1_bss_0->flagsB |= mask;
}

void fn_1_898(u32 mask)
{
    lbl_1_bss_0->flagsB &= ~mask;
}

u32 fn_1_8B4(s32 mask)
{
    return lbl_1_bss_0->flagsB & mask;
}

void fn_1_8CC(s32 mask)
{
    lbl_1_bss_4->flags |= mask;
}

void fn_1_8EC(s32 mask)
{
    lbl_1_bss_4->flags &= ~mask;
}

s32 fn_1_90C(s32 mask)
{
    return lbl_1_bss_4->flags & mask;
}

void fn_1_924(s32 mask)
{
    lbl_1_bss_0->flagsA |= mask;
}

void fn_1_940(u32 mask)
{
    lbl_1_bss_0->flagsA &= ~mask;
}

s32 fn_1_95C(s32 mask)
{
    return lbl_1_bss_0->flagsA & mask;
}

void fn_1_974(MatchPlayer *player, s32 idx)
{
    HuAudFXPlayPan(lbl_1_data_418[player->charNo][idx], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
}

void fn_1_9FC(void)
{
    s32 keys[4];
    s32 i;
    s32 t;
    u32 mask;

    HuWinDisablePlayerSet(lbl_1_bss_0->winId, 0xF);
    while (mask = lbl_1_bss_0->syncMask, (lbl_1_bss_0->flagsA & mask) == 0) {
        for (i = 4; i-- != 0;) {
            keys[i] = -1;
            if (GwPlayerConf[i].type != 0) {
                keys[i] = 0x100;
            }
        }
        HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], 10);
        for (t = 30; t-- != 0;) {
            HuPrcVSleep();
        }
    }
    HuWinDisablePlayerReset(lbl_1_bss_0->winId, 0xF);
    HuWinComKeyReset();
    HuPrcEnd();
}

void fn_1_B18(u32 mask)
{
    lbl_1_bss_0->syncMask = mask;
    HuPrcChildCreate(fn_1_9FC, 0xC8, 0x3000, 0, HuPrcCurrentGet());
}

void ObjectSetup(void)
{
    GwSystem.subGameNo = 0;
    _SetFlag(0xB);
    HuPrcChildCreate(fn_1_BC0, 0xC8, 0x3000, 0, HuPrcCurrentGet());
}

void fn_1_BC0(void)
{
    OMOVLHIS *his;
    s32 run;
    s32 doFrame;

    his = omOvlHisGet(0);
    fn_1_85C4();
    run = 1;
    while (run != 0) {
        doFrame = 1;
        switch (his->evtno) {
            case 0:
                fn_1_9984();
                run = 1;
                break;
            case 1:
                fn_1_A524();
                if ((lbl_1_bss_0->flagsB & 8) == 0) {
                    fn_1_B2D8();
                    if (lbl_1_bss_4->cur >= 0) {
                        lbl_1_bss_0->flagsB |= 0x200;
                    }
                    if ((lbl_1_bss_0->flagsB & 0x200) != 0) {
                        fn_1_BE50();
                    }
                }
                if ((u32)(lbl_1_bss_4->flags & 2) != 0) {
                    doFrame = 0;
                }
                break;
            case 2:
                fn_1_112B8();
                doFrame = 0;
                break;
            case 3:
                if ((lbl_1_bss_0->flagsB & 2) != 0) {
                    fn_1_11F2C();
                }
                doFrame = 0;
                run = 0;
                break;
        }
        if (doFrame != 0) {
            fn_1_C638();
        }
    }
    fn_1_9844();
    omOvlReturnEx(1, 1);
    HuPrcEnd();
}

void fn_1_D40(s32 stat)
{
    OMOVLHIS *his = omOvlHisGet(0);

    omOvlHisChg(0, his->ovl, stat, his->stat);
}

void fn_1_D88(void)
{
    s32 i;
    s32 mdl;


    lbl_1_bss_0->modelIds[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980009, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x98000A, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[3] = Hu3DModelCreate(HuDataSelHeapReadNum(0x98000D, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980008, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[4] = Hu3DModelCreate(HuDataSelHeapReadNum(0x98000B, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[5] = Hu3DModelCreate(HuDataSelHeapReadNum(0x98000C, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[7] = Hu3DModelCreate(HuDataSelHeapReadNum(0x98000F, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[8] = Hu3DModelCreate(HuDataSelHeapReadNum(0x98000F, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[37] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980013, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[54] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980019, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[38] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980014, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[39] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980015, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[40] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980015, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[41] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980014, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[42] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980015, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[43] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980014, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[44] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980015, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[45] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980014, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[46] = Hu3DModelCreate(HuDataSelHeapReadNum(0x980015, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_0->modelIds[0], 2);
    Hu3DModelLayerSet(lbl_1_bss_0->modelIds[1], 2);
    Hu3DModelLayerSet(lbl_1_bss_0->modelIds[3], 3);
    Hu3DModelLayerSet(lbl_1_bss_0->modelIds[2], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->modelIds[4], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->modelIds[5], 3);
    Hu3DModelLayerSet(lbl_1_bss_0->modelIds[7], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->modelIds[8], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->modelIds[37], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->modelIds[54], 5);
    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[3], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[3], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[2], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[4], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[5], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[7], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[8], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[37], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[54], 1);
    Hu3DModelCameraSet(lbl_1_bss_0->modelIds[0], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_0->modelIds[1], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_0->modelIds[3], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_0->modelIds[2], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_0->modelIds[4], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_0->modelIds[5], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_0->modelIds[7], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_0->modelIds[8], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_0->modelIds[37], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_0->modelIds[54], 0x10);
    for (i = 9; i-- != 0;) {
        Hu3DModelLayerSet(lbl_1_bss_0->modelIds[i + 0x26], 0);
        Hu3DModelAttrSet(lbl_1_bss_0->modelIds[i + 0x26], 1);
        Hu3DModelCameraSet(lbl_1_bss_0->modelIds[i + 0x26], 0x10);
    }
    for (i = 3; i-- != 0;) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x98001A, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->modelIds[i + 0x37] = mdl;
        Hu3DModelLayerSet(mdl, 5);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000082);
        Hu3DModelCameraSet(mdl, 0x10);
    }
    lbl_1_bss_0->modelIds[58] = Hu3DModelCreate(HuDataSelHeapReadNum(0x98001B, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[59] = Hu3DModelCreate(HuDataSelHeapReadNum(0x98001C, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->modelIds[60] = Hu3DModelCreate(HuDataSelHeapReadNum(0x98001D, 0x10000000, HEAP_MODEL));
    for (i = 3; i-- != 0;) {
        mdl = lbl_1_bss_0->modelIds[i + 0x3A];
        Hu3DModelLayerSet(mdl, 5);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelCameraSet(mdl, 0x10);
    }
    for (i = 7; i-- != 0;) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x980010, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->modelIds[i + 9] = mdl;
        lbl_1_bss_0->objs[i].model = mdl;
        Hu3DModelLayerSet(mdl, 4);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelCameraSet(mdl, 0x10);
    }
    for (i = 0xA; i-- != 0;) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x980011, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->modelIds[i + 0x10] = mdl;
        Hu3DModelLayerSet(mdl, 4);
        Hu3DModelAttrSet(mdl, 0x40000003);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelCameraSet(mdl, 0x10);
    }
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x98000E, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->unk118 = mdl;
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000003);
    Hu3DReflectNoSet(2);
    Hu3DModelReflectTypeSet(mdl, -1);
    Hu3DModelCameraSet(mdl, 0x10);
    for (i = 7; i-- != 0;) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x980002, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->seq[i].model = mdl;
        lbl_1_bss_0->modelIds[i + 0x2F] = mdl;
        lbl_1_bss_0->seq[i].mot0 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x980004, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->seq[i].mot1 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x980007, 0x10000000, HEAP_MODEL));
        Hu3DMotionSet(mdl, lbl_1_bss_0->seq[i].mot0);
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelLayerSet(mdl, 4);
        Hu3DModelCameraSet(mdl, 0x10);
    }
    for (i = 4; i-- != 0;) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x980017, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->modelIds[i + 0x1E] = mdl;
        Hu3DModelLayerSet(mdl, 5);
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelCameraSet(mdl, 0x10);
    }
    for (i = 3; i-- != 0;) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x980012, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->modelIds[i + 0x22] = mdl;
        Hu3DModelLayerSet(mdl, 5);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelCameraSet(mdl, 0x10);
    }
    lbl_1_bss_0->camMot[0] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x98001E, 0x10000000, HEAP_MODEL)), 0x10);
    lbl_1_bss_0->camMot[1] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x98001F, 0x10000000, HEAP_MODEL)), 0x10);
    Hu3DModelAttrSet(lbl_1_bss_0->camMot[0], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->camMot[1], 0x40000002);
    Hu3DCameraMotionOff(lbl_1_bss_0->camMot[0]);
    Hu3DCameraMotionOff(lbl_1_bss_0->camMot[1]);
}

void fn_1_1A24(void (*func)(void))
{
    HuPrcChildCreate(func, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

s32 fn_1_1A64(s32 cam, s32 speed, s32 mode)
{
    HSFMOTION *motion;
    HU3DMODEL *model;
    HU3DMOTION *hmot;
    HSFDATA *hsf;

    if (lbl_1_bss_0->camNo == cam) {
        return 0;
    }
    lbl_1_bss_0->camReq = cam;
    if (speed != 0) {
        CamMotionEx2(lbl_1_bss_0->modelIds[cam], 0x10, speed, mode);
    } else {
        model = &Hu3DData[lbl_1_bss_0->modelIds[cam]];
        hmot = &Hu3DMotion[model->motId];
        hsf = hmot->hsf;
        motion = hsf->motion;
        if (motion->maxTime < 9.0f) {
            CamMotionEx2(lbl_1_bss_0->modelIds[cam], 0x10, motion->maxTime, mode);
        } else {
            CamMotionEx2(lbl_1_bss_0->modelIds[cam], 0x10, 1.0f, mode);
        }
    }
    lbl_1_bss_0->camReq = -1;
    lbl_1_bss_0->camNo = cam;
    return 1;
}

void fn_1_1C08(void)
{
    fn_1_1A64(lbl_1_bss_0->camReq, lbl_1_bss_0->camSpeed, lbl_1_bss_0->camPan);
    lbl_1_bss_0->camReq = -1;
    HuPrcEnd();
}

void fn_1_1DE8(s16 cam, float speed, s32 mode)
{
    lbl_1_bss_0->camReq = cam;
    lbl_1_bss_0->camSpeed = speed;
    lbl_1_bss_0->camPan = mode;
    HuPrcChildCreate(fn_1_1C08, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

s32 fn_1_1E74(void)
{
    return lbl_1_bss_0->camReq == -1;
}

void fn_1_1EA0(void)
{
    CamMotionExPath(0x10, lbl_1_bss_0->path, lbl_1_bss_0->pathCnt);
    lbl_1_bss_0->flagsB |= 0x100;
    HuPrcEnd();
}

void fn_1_1F00(void)
{
    lbl_1_bss_0->flagsB &= 0xFFFFFEFF;
    HuPrcChildCreate(fn_1_1EA0, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

void fn_1_1F58(void)
{
    CAMMOTIONWORK *last;

    last = &lbl_1_bss_0->path[lbl_1_bss_0->pathCnt - 1];
    CamMotionExPath(0x10, lbl_1_bss_0->path, lbl_1_bss_0->pathCnt);
    Hu3DCameraPosSetV(0x10, &last->pos, &last->up, &last->target);
    lbl_1_bss_0->flagsB |= 0x100;
    HuPrcEnd();
}

void fn_1_2000(void)
{
    lbl_1_bss_0->flagsB &= 0xFFFFFEFF;
    HuPrcChildCreate(fn_1_1F58, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

void fn_1_2058(void)
{
    HuAudJinglePlay(0x85);
    HuPrcEnd();
}

void fn_1_2080(void)
{
    HuPrcChildCreate(fn_1_2058, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_20BC(void)
{
    s32 i;

    HuAudJinglePlay(0x86);
    for (i = 0xD2; i-- != 0;) {
        HuPrcVSleep();
    }
    if (lbl_1_bss_0->bgm < 0) {
        lbl_1_bss_0->bgm = HuAudBGMPlay(0x23);
    }
    HuPrcEnd();
}

void fn_1_2134(void)
{
    HuPrcChildCreate(fn_1_20BC, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_2170(void)
{
    float y[4];
    s32 phase[4];
    s32 timer[4];
    float unit;
    float speed;
    s32 landed;
    s32 done;
    s32 i;
    MatchPlayer *player;

    unit = 140.0f;
    landed = 0;
    speed = 10.0f * unit;
    for (i = 4; i-- != 0;) {
        y[i] = frandmod(1000) + 7500;
        phase[i] = 0;
        player = &lbl_1_bss_0->players[i];
        player->unk24 = 0.0f;
        player->unk20 = 0.0f;
        Hu3DModelPosSet(player->model, player->unk28, y[i], player->unk30);
        Hu3DModelAttrReset(player->model, 1);
        if (player->state != 5) {
            CharMotionShiftSet(player->charNo, player->mot[5], 0.0f, 15.0f, 0);
            player->state = 5;
        }
    }
    while (1) {
        done = 0;
        for (i = 4; i-- != 0;) {
            y[i] -= speed / 100.0f;
            player = &lbl_1_bss_0->players[i];
            switch (phase[i]) {
                case 0:
                    if (y[i] > player->unk2C) {
                        Hu3DModelPosSet(player->model, player->unk28, y[i], player->unk30);
                    } else {
                        phase[i] = 1;
                        Hu3DModelPosSet(player->model, player->unk28, player->unk2C, player->unk30);
                        if (player->state != 6) {
                            CharMotionShiftSet(player->charNo, player->mot[6], 0.0f, 15.0f, 0);
                            player->state = 6;
                        }
                        Hu3DModelAttrReset(player->model, 0x40000002);
                        omVibrate(player->playerNo, 0x12, 4, 2);
                    }
                    break;
                case 1:
                    if (Hu3DMotionEndCheck(player->model) != 0) {
                        if (landed == 0) {
                            HuAudFXPlayPan(0x4FF, 0x40);
                            landed = 1;
                        }
                        if (player->state != 7) {
                            CharMotionShiftSet(player->charNo, player->mot[7], 0.0f, 15.0f, 0x40000001);
                            player->state = 7;
                        }
                        Hu3DModelAttrReset(player->model, 0x40000002);
                        timer[i] = 0;
                        phase[i] = 2;
                    }
                    break;
                case 2:
                    timer[i] += 1;
                    if (timer[i] == 0x78) {
                        if (player->state != 8) {
                            CharMotionShiftSet(player->charNo, player->mot[8], 0.0f, 15.0f, 0);
                            player->state = 8;
                        }
                        Hu3DModelAttrReset(player->model, 0x40000002);
                        phase[i] = 3;
                    }
                    break;
                case 3:
                    if (Hu3DMotionEndCheck(player->model) != 0) {
                        if (player->state != 0) {
                            CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 15.0f, 0x40000001);
                            player->state = 0;
                        }
                        Hu3DModelAttrReset(player->model, 0x40000002);
                        phase[i] = 4;
                    }
                    break;
                case 4:
                    done += 1;
                    break;
            }
        }
        if (done == 4) {
            break;
        }
        if (speed != 60.0f * unit) {
            speed += unit;
        }
        HuPrcVSleep();
    }
    lbl_1_bss_0->flagsB |= 0x40;
    HuPrcEnd();
}

void fn_1_2628(void)
{
    lbl_1_bss_0->flagsB &= 0xFFFFFFBF;
    HuPrcChildCreate(fn_1_2170, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_267C(void)
{
    Vec diff;
    Vec scaled;
    float t;
    s32 i;

    i = 0;
loop:
    if (lbl_1_bss_0->posFrames == i) {
        lbl_1_bss_0->posCur = lbl_1_bss_0->posTarget;
        Hu3DModelPosSet(lbl_1_bss_0->posModel, lbl_1_bss_0->posCur.x, lbl_1_bss_0->posCur.y, lbl_1_bss_0->posCur.z);
    } else {
        t = (float)i / (float)lbl_1_bss_0->posFrames;
        t = sin(3.141592653589793 * t / 2);
        t = sin(3.141592653589793 * t / 2);
        PSVECSubtract(&lbl_1_bss_0->posTarget, &lbl_1_bss_0->posStart, &diff);
        PSVECScale(&diff, &scaled, t);
        PSVECAdd(&lbl_1_bss_0->posStart, &scaled, &lbl_1_bss_0->posCur);
        Hu3DModelPosSet(lbl_1_bss_0->posModel, lbl_1_bss_0->posCur.x, lbl_1_bss_0->posCur.y, lbl_1_bss_0->posCur.z);
        HuPrcVSleep();
        i++;
        goto loop;
    }
    lbl_1_bss_0->flagsB |= 0x80;
    HuPrcEnd();
}

void fn_1_28BC(s32 idx, s16 frames)
{
    lbl_1_bss_0->posStart = lbl_1_bss_0->posCur;
    lbl_1_bss_0->posTarget = *(Vec *)&lbl_1_data_60[idx];
    lbl_1_bss_0->posFrames = frames;
    lbl_1_bss_0->flagsB &= 0xFFFFFF7F;
    HuPrcChildCreate(fn_1_267C, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

static inline void MatchShuffle(s8 *arr, s32 n)
{
    s8 buf[0x100];
    s32 i;
    s32 j;
    s32 pick;

    i = n;
    while (i-- != 0) {
        buf[i] = arr[i];
    }
    i = n;
    while (i-- != 0) {
        if (i != 0) {
            pick = frandmod(i + 1);
        } else {
            pick = 0;
        }
        arr[i] = buf[pick];
        for (j = 0; j <= i; j++) {
            if (j != pick && j > pick) {
                buf[j - 1] = buf[j];
            }
        }
    }
}

void fn_1_2994(void)
{
    s8 idxA[0x15];
    Vec sp14;
    Vec sp8;
    s32 j;
    s32 frame;
    s32 cnt;
    s32 dir;
    s32 i;
    s32 timer;
    float amp;
    float t;

    timer = -1;
    i = lbl_1_bss_4->nGames;
    while (i-- != 0) {
        idxA[i] = i;
    }
    MatchShuffle(idxA, lbl_1_bss_4->nGames);
    if (lbl_1_bss_0->movieAnim >= 0) {
        Hu3DAnimKill(lbl_1_bss_0->movieAnim);
    }
    lbl_1_bss_0->movieAnim = Hu3DAnimCreate(lbl_1_bss_0->movieAnims[0], lbl_1_bss_0->modelIds[8], lbl_1_data_4D1);
    while (1) {
        if ((u32)(lbl_1_bss_0->flagsB & 0x800) != 0) {
            lbl_1_bss_0->flagsB &= 0xFFFFF7FF;
            if (lbl_1_bss_4->nGames >= 10) {
                timer = frandmod(lbl_1_bss_4->nGames) + 0x1E;
            } else if (lbl_1_bss_4->nGames >= 7) {
                timer = frandmod(lbl_1_bss_4->nGames) + 0x14;
            } else if (lbl_1_bss_4->nGames >= 4) {
                timer = frandmod(lbl_1_bss_4->nGames) + 0xF;
            } else {
                timer = frandmod(lbl_1_bss_4->nGames) + 0xA;
            }
            cnt = 0;
        }
        if (timer >= 0) {
            cnt++;
            if (cnt >= 3) {
                if (timer == 0) {
                    Hu3DModelAttrReset(lbl_1_bss_0->modelIds[7], 1);
                    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[8], 1);
                    HuAudFXPlay(0x495);
                    lbl_1_bss_0->flagsB |= 0x1000;
                } else {
                    HuAudFXPlay(0x494);
                    if (lbl_1_bss_0->movieAnim >= 0) {
                        Hu3DAnimKill(lbl_1_bss_0->movieAnim);
                    }
                    Hu3DAnimCreate(lbl_1_bss_0->movieAnims[idxA[timer % lbl_1_bss_4->nGames]], lbl_1_bss_0->modelIds[8], lbl_1_data_4D1);
                    cnt = 0;
                }
                timer--;
            }
        }
        switch (lbl_1_bss_0->movieState) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrReset(lbl_1_bss_0->modelIds[8], 1);
            HuAudFXPlay(0x496);
            amp = lbl_1_data_90[1][1] - lbl_1_data_90[0][1];
            sp14 = *(Vec *)lbl_1_data_90[0];
            dir = 0;
            frame = 0;
            lbl_1_bss_0->movieState = 3;
            break;
        case 2:
            amp = lbl_1_data_90[0][1] - lbl_1_data_90[1][1];
            sp14 = *(Vec *)lbl_1_data_90[1];
            dir = 1;
            frame = 0;
            lbl_1_bss_0->movieState = 3;
            break;
        case 3:
            t = (float)frame / 60.0f;
            t = sin(3.141592653589793 * t / 2);
            t = sin(3.141592653589793 * t / 2);
            sp8 = *(Vec *)lbl_1_data_90[0];
            sp8.y += amp * t;
            Hu3DModelPosSet(lbl_1_bss_0->modelIds[7], sp8.x, sp8.y, sp8.z);
            Hu3DModelPosSet(lbl_1_bss_0->modelIds[8], sp8.x, sp8.y, sp8.z);
            frame++;
            if (frame > 0x3C) {
                if (dir != 0) {
                    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[7], 1);
                    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[8], 1);
                }
                lbl_1_bss_0->movieState = 0;
            }
            break;
        }
        HuPrcVSleep();
    }
}

void fn_1_2F78(void)
{
    if ((u32)(lbl_1_bss_0->flagsB & 0x400) == 0) {
        Hu3DModelAttrSet(lbl_1_bss_0->modelIds[7], 1);
        Hu3DModelScaleSet(lbl_1_bss_0->modelIds[7], 3.8f, 3.8f, 3.0f);
        Hu3DModelRotSet(lbl_1_bss_0->modelIds[7], 10.0f, 0.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_0->modelIds[7], lbl_1_data_90[0][0], lbl_1_data_90[0][1], lbl_1_data_90[0][2]);
        Hu3DModelAttrSet(lbl_1_bss_0->modelIds[8], 1);
        Hu3DModelScaleSet(lbl_1_bss_0->modelIds[8], 3.8f, 3.8f, 3.0f);
        Hu3DModelRotSet(lbl_1_bss_0->modelIds[8], 10.0f, 0.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_0->modelIds[8], lbl_1_data_90[0][0], lbl_1_data_90[0][1], lbl_1_data_90[0][2]);
        lbl_1_bss_0->movieState = 0;
        lbl_1_bss_0->flagsB |= 0x400;
        HuPrcChildCreate(fn_1_2994, 0x64, 0x1000, 0, HuPrcCurrentGet());
    }
}

// NONMATCHING: base pointer register differs (orig uses r4 as base; tried unused params and a local, none moves it)
void fn_1_317C(void)
{
    lbl_1_bss_0->flagsB |= 0x800;
    lbl_1_bss_0->flagsB &= 0xFFFFEFFF;
}

void fn_1_31B0(void)
{
    s32 game;
    char *movie;

    game = lbl_1_bss_4->games[lbl_1_bss_4->gameIdx[lbl_1_bss_4->round]].game;
    if (game + 0x1F5 == 0x207) {
        movie = mgDataTbl[game].movie[lbl_1_bss_0->movieIdx];
    } else {
        movie = mgDataTbl[game].movie[0];
    }
    HuTHPSprCreateVol(movie, 1, 0, 0.0f);
    Hu3DModelMatHookSet(lbl_1_bss_0->modelIds[7], HuTHPMatHook);
    OSReport(lbl_1_data_4DF, movie);
}

s32 fn_1_32C0(void)
{
    return lbl_1_bss_0->movieState == 0;
}

void fn_1_32DC(s32 state)
{
    if ((u32)(lbl_1_bss_0->flagsB & 0x400) != 0) {
        lbl_1_bss_0->movieState = state;
        while (lbl_1_bss_0->movieState != 0) {
            HuPrcVSleep();
        }
        if (state == 1) {
            lbl_1_bss_0->flagsB |= 0x800;
            lbl_1_bss_0->flagsB &= 0xFFFFEFFF;
            while ((u32)(lbl_1_bss_0->flagsB & 0x1000) == 0) {
                HuPrcVSleep();
            }
        }
    }
}

void fn_1_33AC(void)
{
    s8 last;

    last = lbl_1_bss_4->gameIdx[lbl_1_bss_4->nGames - 1];
    lbl_1_bss_4->round = 0;
    MatchShuffle(lbl_1_bss_4->gameIdx, lbl_1_bss_4->nGames);
    if (lbl_1_bss_4->gameIdx[0] == last) {
        lbl_1_bss_4->gameIdx[0] = lbl_1_bss_4->gameIdx[lbl_1_bss_4->nGames / 2];
        lbl_1_bss_4->gameIdx[lbl_1_bss_4->nGames / 2] = last;
    }
}

void fn_1_3560(void)
{
    MatchPlayer *player;
    OMOVLHIS *his;
    s32 i;

    i = lbl_1_bss_4->nTeams;
    while (i-- != 0) {
        lbl_1_bss_4->score[i] = 0;
    }
    lbl_1_bss_4->flags = 0;
    lbl_1_bss_4->round = 0;
    lbl_1_bss_4->cur = -1;
    if ((u32)(lbl_1_bss_0->flagsB & 0x20) != 0) {
        lbl_1_bss_0->flagsB &= 0xFFFFFFDF;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
    player = lbl_1_bss_0->players;
    lbl_1_bss_0->posCur = *(Vec *)lbl_1_data_60[0];
    Hu3DModelPosSet(lbl_1_bss_0->posModel, lbl_1_bss_0->posCur.x, lbl_1_bss_0->posCur.y, lbl_1_bss_0->posCur.z);
    Hu3DModelRotSet(lbl_1_bss_0->posModel, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_0->posModel, 1);
    for (i = 0; i < 4; i++, player++) {
        *(Vec *)&player->unk28 = *(Vec *)lbl_1_data_30[i];
        if (player->state != 0) {
            CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 15.0f, 0x40000001);
            player->state = 0;
        }
        Hu3DModelAttrSet(player->model, 1);
        Hu3DModelPosSet(player->model, player->unk28, player->unk2C, player->unk30);
    }
    i = 4;
    while (i-- != 0) {
        Hu3DModelAttrSet(lbl_1_bss_0->modelIds[i + 0x1E], 1);
    }
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 0, his->stat);
    HuTHPClose();
    HuPrcVSleep();
    while (HuTHPProcCheck() != 0) {
        HuPrcVSleep();
    }
}

void fn_1_3850(void)
{
    s32 sp14[4];
    s32 sp10;
    s32 spC;
    s32 sp8;
    MatchPlayer *player;
    s32 i;
    s32 done;
    s32 state;
    s32 timer;

    state = 0;
    done = 0;
    while (done == 0) {
        switch (state) {
        case 0:
            fn_1_64C(&spC, &sp10, &sp8);
            sp10 = 0;
            i = lbl_1_bss_4->nTeams;
            while (i-- != 0) {
                if (lbl_1_bss_4->score[i] == sp8) {
                    sp14[sp10] = i;
                    sp10++;
                }
            }
            i = sp10;
            while (i-- != 0) {
                player = &lbl_1_bss_0->players[sp14[i]];
                if (player->state != 1) {
                    CharMotionShiftSet(player->charNo, player->mot[1], 0.0f, 15.0f, 0x40000001);
                    player->state = 1;
                }
            }
            timer = 0x14;
            state = 1;
            break;
        case 1:
            i = sp10;
            while (i-- != 0) {
                player = &lbl_1_bss_0->players[sp14[i]];
                player->unk30 += 4.0f;
                Hu3DModelPosSet(player->model, player->unk28, player->unk2C, player->unk30);
            }
            timer--;
            if (timer == 0) {
                state = 2;
            }
            break;
        case 2:
            i = sp10;
            while (i-- != 0) {
                player = &lbl_1_bss_0->players[sp14[i]];
                if (player->state != 0) {
                    CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 15.0f, 0x40000001);
                    player->state = 0;
                }
            }
            done = 1;
            break;
        }
        HuPrcVSleep();
    }
    lbl_1_bss_0->flagsB |= 0x2000;
    HuPrcEnd();
}

void fn_1_3AD0(void)
{
    lbl_1_bss_0->flagsB &= 0xFFFFDFFF;
    HuPrcChildCreate(fn_1_3850, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_3B24(void)
{
    float rot;

    rot = (float)frandmod(0x8CA0) / 100.0f;
    Hu3DModelRotSet(lbl_1_bss_0->modelIds[2], 0.0f, rot, 0.0f);
    while (1) {
        rot += 0.06f;
        rot = fmod(rot, 360.0);
        Hu3DModelRotSet(lbl_1_bss_0->modelIds[2], 0.0f, rot, 0.0f);
        HuPrcVSleep();
    }
}

void fn_1_3C04(void)
{
    HuPrcChildCreate(fn_1_3B24, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_3C40(void)
{
    Vec pos;
    float t;
    float ang;
    s32 id;
    s32 i;

    i = 4;
    while (i-- != 0) {
        Hu3DParManAttrSet(lbl_1_bss_0->parman[i], 1);
        lbl_1_bss_0->parTimer[i] = -30.0f * i;
    }
    while ((u32)(lbl_1_bss_0->flagsB & 0x10000) != 0) {
        i = 4;
        while (i-- != 0) {
            id = lbl_1_bss_0->parman[i];
            t = (float)lbl_1_bss_0->parTimer[i] / (float)lbl_1_bss_0->parMaxTime;
            ang = 2.0 * (3.141592653589793 * (3.0f * t));
            pos.x = 150.0 * (t * cos(ang));
            pos.y = lbl_1_data_B4[1] + 300.0f * t;
            pos.z = 150.0 * (t * sin(ang));
            Hu3DParManPosSet(id, pos.x, pos.y, pos.z);
            if (lbl_1_bss_0->parTimer[i] > 0) {
                lbl_1_bss_0->parTimer[i] %= lbl_1_bss_0->parMaxTime;
                if (lbl_1_bss_0->parTimer[i] == 0) {
                    lbl_1_bss_0->parTimer[i] = 10;
                }
            } else if (lbl_1_bss_0->parTimer[i] == 0) {
                Hu3DParManAttrReset(lbl_1_bss_0->parman[i], 1);
                lbl_1_bss_0->parTimer[i] = 10;
            }
            lbl_1_bss_0->parTimer[i]++;
        }
        HuPrcVSleep();
    }
    i = 4;
    while (i-- != 0) {
        Hu3DParManAttrSet(lbl_1_bss_0->parman[i], 1);
    }
    Hu3DParManAttrReset(lbl_1_bss_0->parman[0], 1);
    while ((u32)(lbl_1_bss_0->flagsB & 0x80000) != 0) {
        id = lbl_1_bss_0->parman[0];
        pos = lbl_1_bss_0->parPos;
        Hu3DParManPosSet(id, pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    Hu3DParManAttrSet(lbl_1_bss_0->parman[0], 1);
    HuPrcEnd();
}

void fn_1_4090(void)
{
    lbl_1_bss_0->parMaxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_0->modelIds[0x10]);
    lbl_1_bss_0->flagsB |= 0x90000;
    HuPrcChildCreate(fn_1_3C40, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

// NONMATCHING: register allocation (original keeps ~14 float temporaries in f18-f31); logic follows the asm, not yet verified instruction by instruction
// VARS OK: flagged spot is the sprite-group id (orig re-extends it with extsh r26,r4; ours already has an s16 from the
// callee) plus `anim`, which the original spills to 0x10(r1) while ours keeps it in a callee-saved register.
void fn_1_4114(void)
{
    Vec sp5C;
    Vec sp50;
    Vec sp44;
    Vec sp38;
    Vec sp2C;
    Vec sp20;
    Vec sp14;
    ANIMDATA *anim;
    float ang[3];
    float spC;
    s32 sp8;
    MatchPlayer *player;
    float f22;
    float f21;
    float f23;
    float f24;
    float f26;
    float f27;
    float f28;
    float f29;
    float f31;
    float f25;
    float h;
    s16 mdl;
    s32 fxId;
    s32 fxId2;
    s32 flag;
    s32 cnt;
    s32 i;
    s32 frame;
    s32 timer;
    s32 mv;
    s32 pan;
    s32 state;
    s32 phase;
    s32 idx;
    s16 grp;

    flag = 0;
    fxId2 = -1;
    state = 0;
    frame = 0;
    do {
        cnt = 0;
        i = lbl_1_bss_4->cols;
        while (i-- != 0) {
            switch (lbl_1_bss_0->objs[i].state) {
            case 0:
                lbl_1_bss_0->objs[i].sx = 1.0f + (((float)frandmod(0x8C) / 120.0f) - 0.5833333f);
                lbl_1_bss_0->objs[i].sy = 1.0f + (((float)frandmod(0x8C) / 120.0f) - 0.5833333f);
                lbl_1_bss_0->objs[i].state = 1;
                break;
            case 1:
                sp50 = *(Vec *)lbl_1_data_A8;
                sp50.y = (20.0f + sp50.y) - (20.0f * lbl_1_bss_0->objs[i].sy);
                PSVECSubtract(&sp50, &lbl_1_bss_0->objs[i].pos, &sp5C);
                if (PSVECSquareMag(&sp5C) < 900.0f) {
                    lbl_1_bss_0->objs[i].timer = 0x5A;
                    lbl_1_bss_0->objs[i].state = 2;
                } else {
                    PSVECNormalize(&sp5C, &sp5C);
                    PSVECScale(&sp5C, &sp5C, 4.0f);
                    PSVECAdd(&lbl_1_bss_0->objs[i].pos, &sp5C, &lbl_1_bss_0->objs[i].pos);
                    Hu3DModelPosSetV(lbl_1_bss_0->objs[i].model, &lbl_1_bss_0->objs[i].pos);
                }
                break;
            case 2:
                f27 = (float)lbl_1_bss_0->objs[i].timer / 120.0f;
                f27 = 2.0 * (3.141592653589793 * f27);
                f23 = lbl_1_bss_0->objs[i].sx * (20.0 * cos(f27));
                f22 = lbl_1_bss_0->objs[i].sy * (20.0 * sin(f27));
                sp44 = lbl_1_bss_0->objs[i].pos;
                sp44.x += f23;
                sp44.y += f22 + (20.0f * lbl_1_bss_0->objs[i].sy);
                Hu3DModelPosSetV(lbl_1_bss_0->objs[i].model, &sp44);
                lbl_1_bss_0->objs[i].timer++;
                lbl_1_bss_0->objs[i].timer %= 120;
                cnt++;
                break;
            }
            if (state == 0) {
                sp38 = lbl_1_bss_0->objs[i].scale;
                f26 = 0.3f * ((float)frame / 60.0f);
                sp38.x += f26;
                sp38.y += f26;
                sp38.z += f26;
                Hu3DModelScaleSetV(lbl_1_bss_0->objs[i].model, &sp38);
            }
        }
        if (frame < 0x3C) {
            frame++;
        } else if (state == 0 && cnt == lbl_1_bss_4->cols) {
            state = 1;
        }
        if (flag != 0) {
            f29 = (float)phase / 300.0f;
            f29 = 2.0 * (3.141592653589793 * f29);
            f29 = 15.0 * sin(f29);
            sp2C = lbl_1_bss_0->camCur;
            sp2C.y += f29 - 15.0f;
            lbl_1_bss_0->parPos = sp2C;
            Hu3DModelPosSetV(lbl_1_bss_0->unk118, &sp2C);
            phase = (phase + 1) % 300;
        }
        switch (state) {
        case 0:
            break;
        case 1:
            fxId = HuAudFXPlay(0x492);
            mdl = lbl_1_bss_0->modelIds[0x10];
            Hu3DModelAttrReset(mdl, 0x40000002);
            Hu3DModelAttrReset(mdl, 1);
            Hu3DModelPosSetV(mdl, (Vec *)lbl_1_data_B4);
            Hu3DModelScaleSet(mdl, 2.0f, 1.5f, 2.0f);
            Hu3DParManAttrReset(lbl_1_bss_0->parman[0], 1);
            lbl_1_bss_0->parTimer[0] = 0;
            timer = 0;
            idx = 1;
            state = 2;
            break;
        case 2:
            timer++;
            if (timer > 0xA) {
                mdl = lbl_1_bss_0->modelIds[idx + 0x10];
                Hu3DModelAttrReset(mdl, 0x40000002);
                Hu3DModelAttrReset(mdl, 1);
                Hu3DModelPosSetV(mdl, (Vec *)lbl_1_data_B4);
                Hu3DModelScaleSet(mdl, 2.0f, 1.5f, 2.0f);
                if ((s32)(idx % 2) != 0) {
                    Hu3DModelRotSet(mdl, 0.0f, 180.0f, 0.0f);
                }
                timer = 0;
                idx++;
                if ((s32)idx >= 0xA) {
                    state = 3;
                }
            }
            break;
        case 3:
            timer++;
            if (timer > 0x3C) {
                mdl = lbl_1_bss_0->unk118;
                Hu3DModelAttrReset(mdl, 0x40000002);
                Hu3DModelAttrReset(mdl, 1);
                Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
                Hu3DModelTPLvlSet(mdl, 0.0f);
                lbl_1_bss_0->camCur = *(Vec *)lbl_1_data_A8;
                flag = 1;
                phase = 0;
                timer = 0;
                state = 6;
                anim = HuSprAnimRead(HuDataSelHeapReadNum(0x98004D, 0x10000000, HEAP_MODEL));
                grp = HuSprGrpCreate(3);
                i = 3;
                while (i-- != 0) {
                    ang[i] = (float)frandmod(0x168);
                    HuSprGrpMemberSet(grp, i, HuSprCreate(anim, 0x64, 0));
                    HuSprScaleSet(grp, i, 0.0f, 0.0f);
                    HuSprZRotSet(grp, i, ang[i]);
                    HuSprAttrSet(grp, i, 0x80);
                }
                HuSprGrpPosSet(grp, 290.0f, 120.0f);
                HuSprGrpDrawNoSet(grp, 0);
            }
            break;
        case 6:
            f31 = ((float)timer - 22.5f) / 5.0f;
            spC = ((float)timer - 45.0f) / 60.0f;
            f24 = 1.0f - ((float)timer / 60.0f);
            if (f24 >= 0.0f && f31 <= 1.0f) {
                i = lbl_1_bss_4->cols;
                while (i-- != 0) {
                    Hu3DModelTPLvlSet(lbl_1_bss_0->objs[i].model, f24);
                }
            }
            if (0.0f <= f31 && f31 <= 2.0f) {
                if (fxId2 < 0) {
                    fxId2 = HuAudFXPlay(0x493);
                }
                if (f31 >= 1.0f) {
                    i = lbl_1_bss_4->cols;
                    while (i-- != 0) {
                        Hu3DModelTPLvlSet(lbl_1_bss_0->objs[i].model, 0.0f);
                    }
                    Hu3DModelTPLvlSet(lbl_1_bss_0->unk118, 1.0f);
                    f31 = 2.0f - f31;
                }
                f28 = f31 * 5.0f;
                i = 3;
                while (i-- != 0) {
                    if ((i & 1) != 0) {
                        ang[i] += 10.0f;
                    } else {
                        ang[i] -= 10.0f;
                    }
                    ang[i] = fmodf(ang[i], 360.0f);
                    HuSprScaleSet(grp, i, f28, f28);
                    HuSprZRotSet(grp, i, ang[i]);
                }
            } else {
                i = 3;
                while (i-- != 0) {
                    HuSprScaleSet(grp, i, 0.0f, 0.0f);
                }
            }
            timer++;
            if (timer > 0x2D) {
                i = lbl_1_bss_4->cols;
                while (i-- != 0) {
                    Hu3DModelTPLvlSet(lbl_1_bss_0->objs[i].model, 0.0f);
                }
                Hu3DModelTPLvlSet(lbl_1_bss_0->unk118, 1.0f);
                HuAudFXStop(fxId);
                timer = 0;
                state = 7;
            }
            break;
        case 7:
            f21 = 1.0f - ((float)timer / 120.0f);
            i = 0xA;
            while (i-- != 0) {
                mdl = lbl_1_bss_0->modelIds[i + 0x10];
                Hu3DModelTPLvlSet(mdl, f21);
            }
            timer++;
            if (timer > 0x78) {
                i = 0xA;
                while (i-- != 0) {
                    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[i + 0x10], 1);
                }
                lbl_1_bss_0->flagsB &= 0xFFFEFFFF;
                HuAudFXStop(lbl_1_bss_0->sfxId);
                lbl_1_bss_0->camStart = lbl_1_bss_0->camCur;
                mv = 0;
                state = 0x64;
            }
            break;
        case 0x64:
            f28 = (float)mv / 60.0f;
            switch (lbl_1_bss_4->mode) {
            case 0:
                sp20 = *(Vec *)lbl_1_data_30[lbl_1_bss_4->cur];
                sp20.y += 40.0f + CharModelHeightGet(lbl_1_bss_0->players[lbl_1_bss_4->cur].charNo);
                break;
            case 2:
                if (lbl_1_bss_4->cur == 0) {
                    PSVECAdd((Vec *)lbl_1_data_30[0], (Vec *)lbl_1_data_30[1], &sp20);
                    PSVECScale(&sp20, &sp20, 0.5f);
                    h = CharModelHeightGet(lbl_1_bss_0->players[0].charNo);
                    if (h < CharModelHeightGet(lbl_1_bss_0->players[1].charNo)) {
                        h = CharModelHeightGet(lbl_1_bss_0->players[1].charNo);
                    }
                    sp20.y += 40.0f + h;
                } else {
                    PSVECAdd((Vec *)lbl_1_data_30[2], (Vec *)lbl_1_data_30[3], &sp20);
                    PSVECScale(&sp20, &sp20, 0.5f);
                    h = CharModelHeightGet(lbl_1_bss_0->players[2].charNo);
                    if (h < CharModelHeightGet(lbl_1_bss_0->players[3].charNo)) {
                        h = CharModelHeightGet(lbl_1_bss_0->players[3].charNo);
                    }
                    sp20.y += 40.0f + h;
                }
                break;
            case 1:
                if (lbl_1_bss_4->cur == 0) {
                    sp20 = *(Vec *)lbl_1_data_30[0];
                    sp20.y += 40.0f + CharModelHeightGet(lbl_1_bss_0->players[0].charNo);
                } else {
                    sp20 = *(Vec *)lbl_1_data_30[2];
                    sp20.y += 240.0f;
                }
                break;
            }
            sp20.z -= 30.0f;
            f28 = sin((3.141592653589793 * f28) / 2);
            f28 = sin((3.141592653589793 * f28) / 2);
            PSVECSubtract(&sp20, &lbl_1_bss_0->camStart, &sp14);
            PSVECScale(&sp14, &sp14, f28);
            PSVECAdd(&lbl_1_bss_0->camStart, &sp14, &lbl_1_bss_0->camCur);
            mv++;
            if ((float)mv > 60.0f) {
                lbl_1_bss_0->path[0].time = 0.0f;
                lbl_1_bss_0->path[0].fov = lbl_1_bss_4->camFov;
                *(Vec *)&lbl_1_bss_0->path[0].pos = lbl_1_bss_4->camPos;
                *(Vec *)&lbl_1_bss_0->path[0].up = lbl_1_bss_4->camUp;
                *(Vec *)&lbl_1_bss_0->path[0].target = lbl_1_bss_4->camTarget;
                lbl_1_bss_0->path[1].time = 30.0f;
                lbl_1_bss_0->path[1].fov = 40.0f;
                *(Vec *)&lbl_1_bss_0->path[1].up = lbl_1_bss_4->camUp;
                lbl_1_bss_0->path[1].pos.x = sp20.x;
                lbl_1_bss_0->path[1].pos.y = 100.0f + sp20.y;
                lbl_1_bss_0->path[1].pos.z = 500.0f + sp20.z;
                lbl_1_bss_0->path[1].target.x = sp20.x;
                lbl_1_bss_0->path[1].target.y = sp20.y - 40.0f;
                lbl_1_bss_0->path[1].target.z = sp20.z;
                switch (lbl_1_bss_4->mode) {
                case 0:
                    sp8 = lbl_1_bss_4->cur;
                    omVibrate(lbl_1_bss_0->players[sp8].vibNo, 0x14, 4, 2);
                    break;
                case 2:
                    if (lbl_1_bss_4->cur == 0) {
                        omVibrate(lbl_1_bss_0->players[0].vibNo, 0xF, 4, 2);
                        omVibrate(lbl_1_bss_0->players[1].vibNo, 0xF, 4, 2);
                    } else {
                        omVibrate(lbl_1_bss_0->players[2].vibNo, 0xF, 4, 2);
                        omVibrate(lbl_1_bss_0->players[3].vibNo, 0xF, 4, 2);
                    }
                    break;
                case 1:
                    if (lbl_1_bss_4->cur == 0) {
                        omVibrate(lbl_1_bss_0->players[0].vibNo, 0xF, 4, 2);
                    } else {
                        omVibrate(lbl_1_bss_0->players[1].vibNo, 0xF, 4, 2);
                        omVibrate(lbl_1_bss_0->players[2].vibNo, 0xF, 4, 2);
                        omVibrate(lbl_1_bss_0->players[3].vibNo, 0xF, 4, 2);
                    }
                    if (lbl_1_bss_4->cur != 0) {
                        lbl_1_bss_0->path[1].target.y -= 30.0f;
                    }
                    break;
                }
                lbl_1_bss_0->pathCnt = 2;
                f25 = 0.0f;
                lbl_1_bss_0->flagsB &= 0xFFFFFEFF;
                HuPrcChildCreate(fn_1_1EA0, 0x64, 0x1000, 0, HuPrcCurrentGet());
                HuPrcVSleep();
                HuAudSStreamFadeOut(lbl_1_bss_0->bgm, 0x3E8);
                lbl_1_bss_0->bgm = -1;
                state = 0x65;
            }
            break;
        case 0x65:
            f25 += 1.0f;
            lbl_1_data_228.scaleBase = 40.0f - (15.0f * (f25 / 30.0f));
            OSReport(lbl_1_data_4EB, lbl_1_data_228.scaleBase);
            if ((u32)(lbl_1_bss_0->flagsB & 0x100) != 0) {
                state = 0x66;
            }
            break;
        case 0x66:
            switch (lbl_1_bss_4->mode) {
            case 0:
                GameMesCreate(4, 3, lbl_1_bss_0->players[lbl_1_bss_4->cur].charNo, -1, -1, -1);
                i = 4;
                while (i-- != 0) {
                    player = &lbl_1_bss_0->players[i];
                    if (i == lbl_1_bss_4->cur) {
                        HuAudFXPlayPan(lbl_1_data_418[player->charNo][2], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
                        if (player->state != 3) {
                            CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 15.0f, 0);
                            player->state = 3;
                        }
                    } else if (player->state != 4) {
                        CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 15.0f, 0);
                        player->state = 4;
                    }
                }
                break;
            case 2:
                player = &lbl_1_bss_0->players[0];
                if (lbl_1_bss_4->cur == 0) {
                    if (player->state != 3) {
                        CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 15.0f, 0);
                        player->state = 3;
                    }
                    HuAudFXPlayPan(lbl_1_data_418[player->charNo][2], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
                    player++;
                    if (player->state != 3) {
                        CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 15.0f, 0);
                        player->state = 3;
                    }
                    HuAudFXPlayPan(lbl_1_data_418[player->charNo][2], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
                    player++;
                    if (player->state != 4) {
                        CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 15.0f, 0);
                        player->state = 4;
                    }
                    player++;
                    if (player->state != 4) {
                        CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 15.0f, 0);
                        player->state = 4;
                    }
                    GameMesCreate(4, 3, lbl_1_bss_0->players[0].charNo, lbl_1_bss_0->players[1].charNo, -1, -1);
                } else {
                    if (player->state != 4) {
                        CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 15.0f, 0);
                        player->state = 4;
                    }
                    player++;
                    if (player->state != 4) {
                        CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 15.0f, 0);
                        player->state = 4;
                    }
                    player++;
                    if (player->state != 3) {
                        CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 15.0f, 0);
                        player->state = 3;
                    }
                    HuAudFXPlayPan(lbl_1_data_418[player->charNo][2], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
                    player++;
                    if (player->state != 3) {
                        CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 15.0f, 0);
                        player->state = 3;
                    }
                    HuAudFXPlayPan(lbl_1_data_418[player->charNo][2], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
                    player++;
                    GameMesCreate(4, 3, lbl_1_bss_0->players[2].charNo, lbl_1_bss_0->players[3].charNo, -1, -1);
                }
                break;
            case 1:
                player = &lbl_1_bss_0->players[0];
                if (lbl_1_bss_4->cur == 0) {
                    if (player->state != 3) {
                        CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 15.0f, 0);
                        player->state = 3;
                    }
                    HuAudFXPlayPan(lbl_1_data_418[player->charNo][2], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
                    player++;
                    if (player->state != 4) {
                        CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 15.0f, 0);
                        player->state = 4;
                    }
                    player++;
                    if (player->state != 4) {
                        CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 15.0f, 0);
                        player->state = 4;
                    }
                    player++;
                    if (player->state != 4) {
                        CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 15.0f, 0);
                        player->state = 4;
                    }
                    GameMesCreate(4, 3, lbl_1_bss_0->players[0].charNo, -1, -1, -1);
                } else {
                    if (player->state != 4) {
                        CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 15.0f, 0);
                        player->state = 4;
                    }
                    player++;
                    if (player->state != 3) {
                        CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 15.0f, 0);
                        player->state = 3;
                    }
                    HuAudFXPlayPan(lbl_1_data_418[player->charNo][2], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
                    player++;
                    if (player->state != 3) {
                        CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 15.0f, 0);
                        player->state = 3;
                    }
                    HuAudFXPlayPan(lbl_1_data_418[player->charNo][2], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
                    player++;
                    if (player->state != 3) {
                        CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 15.0f, 0);
                        player->state = 3;
                    }
                    HuAudFXPlayPan(lbl_1_data_418[player->charNo][2], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
                    player++;
                    GameMesCreate(4, 3, lbl_1_bss_0->players[1].charNo, lbl_1_bss_0->players[2].charNo, lbl_1_bss_0->players[3].charNo, -1);
                }
                break;
            }
            HuAudJinglePlay(0x81);
            timer = 0;
            state = 0x3E8;
            break;
        case 0x3E8:
            timer++;
            if (timer > 0xF0) {
                lbl_1_bss_0->flagsB |= 0x4000;
                state = 0x2710;
            }
            break;
        }
        HuPrcVSleep();
    } while (state != 0x2710);
    HuPrcEnd();
}

void fn_1_64B0(void)
{
    lbl_1_bss_0->flagsB &= 0xFFFFBFFF;
    HuPrcChildCreate(fn_1_4114, 0x64, 0x1500, 0, HuPrcCurrentGet());
}

void fn_1_6504(void)
{
    Vec sp2C;
    Vec sp20;
    Vec sp14;
    Vec sp8;
    s32 mdl;
    s32 i;

    Hu3DModelAttrReset(lbl_1_bss_0->modelIds[37], 1);
    i = 9;
    while (i-- != 0) {
        Hu3DModelAttrReset(lbl_1_bss_0->modelIds[i + 0x26], 1);
    }
    while ((u32)(lbl_1_bss_0->flagsB & 0x8000) != 0) {
        Hu3D3Dto2D((Vec *)lbl_1_data_1C4, 0x10, &sp2C);
        sp20 = sp2C;
        sp20.z = lbl_1_bss_4->camPos.z;
        Hu3D2Dto3D(&sp20, 0x10, &sp20);
        Hu3DModelPosSetV(lbl_1_bss_0->modelIds[37], &sp20);
        sp8.x = 288.0f - sp2C.x;
        sp8.y = 240.0f - sp2C.y;
        i = 9;
        while (i-- != 0) {
            sp14 = sp2C;
            sp14.x += 2.0f * (sp8.x * lbl_1_data_1D0[i]);
            sp14.y += 2.0f * (sp8.y * lbl_1_data_1D0[i]);
            sp14.z = lbl_1_bss_4->camPos.z - lbl_1_data_1D0[i];
            Hu3D2Dto3D(&sp14, 0x10, &sp14);
            mdl = lbl_1_bss_0->modelIds[i + 0x26];
            Hu3DModelPosSetV(mdl, &sp14);
            sp14.x = sp14.y = sp14.z = lbl_1_data_1F4[i];
            Hu3DModelScaleSetV(mdl, &sp14);
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

void fn_1_676C(void)
{
    lbl_1_bss_0->flagsB |= 0x8000;
    HuPrcChildCreate(fn_1_6504, 0x64, 0x1500, 0, HuPrcCurrentGet());
}

void fn_1_67C0(void)
{
    s32 mdl;
    s32 i;
    s32 frame;
    s32 n;

    frame = 0;
    n = 0xF;
    while (n-- != 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->flagsB &= 0xFFEFFFFF;
    HuPrcVSleep();
    i = 7;
    while (i-- != 0) {
        Hu3DModelAttrReset(lbl_1_bss_0->seq[i].model, 1);
        lbl_1_bss_0->seq[i].target = *(Vec *)&lbl_1_data_320[3];
        PSVECAdd(&lbl_1_bss_0->seq[i].target, (Vec *)(lbl_1_data_278[i] + 21), &lbl_1_bss_0->seq[i].target);
        lbl_1_bss_0->seq[i].pos = lbl_1_bss_0->seq[i].target;
        Hu3DModelPosSet(lbl_1_bss_0->seq[i].model, lbl_1_bss_0->seq[i].pos.x, lbl_1_bss_0->seq[i].pos.y, lbl_1_bss_0->seq[i].pos.z);
    }
    while ((u32)(lbl_1_bss_0->flagsB & 0x40000) == 0) {
        i = 7;
        while (i-- != 0) {
            mdl = lbl_1_bss_0->seq[i].model;
            PSVECAdd(&lbl_1_bss_0->seq[i].pos, (Vec *)&lbl_1_data_338[3], &lbl_1_bss_0->seq[i].pos);
            Hu3DModelPosSet(mdl, lbl_1_bss_0->seq[i].pos.x, lbl_1_bss_0->seq[i].pos.y, lbl_1_bss_0->seq[i].pos.z);
        }
        frame++;
        if ((float)frame >= 1200.0f) {
            frame = 0;
            i = 7;
            while (i-- != 0) {
                lbl_1_bss_0->seq[i].pos = lbl_1_bss_0->seq[i].target;
            }
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

void fn_1_6B18(void)
{
    s32 i;

    i = 7;
    while (i-- != 0) {
        Hu3DModelAttrReset(lbl_1_bss_0->seq[i].model, 1);
        Hu3DModelLayerSet(lbl_1_bss_0->seq[i].model, 4);
        Hu3DModelCameraSet(lbl_1_bss_0->seq[i].model, 0x10);
    }
    lbl_1_bss_0->flagsB &= 0xFFFBFFFF;
    HuPrcChildCreate(fn_1_67C0, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

// exact (19 Dec mu_07): acosf/fmodf are the inline float wrappers of math.h; seg and i are one variable (s16 i).
void fn_1_6BE8(void)
{
    float *out[3];
    float *axis[3];
    float vals[4];
    float knots[4];
    Vec sp20;
    Vec prev;
    Vec dir;
    float wob[7];
    float *row;
    float t;
    float ang;
    float maxT;
    float wy;
    s32 stride;
    s32 n;
    s32 mdl;
    s32 wait;
    s32 k;
    s16 a;
    s16 i;

    stride = 4;
    n = 4;
    wait = frandmod(0x4B0);
    while (wait-- != 0) {
        HuPrcVSleep();
    }
    i = 7;
    while (i-- != 0) {
        wob[i] = (float)frandmod(0x168);
    }
loop6:
    maxT = 1200.0f;
    prev.x = prev.y = prev.z = 0.0f;
    out[0] = &sp20.x;
    out[1] = &sp20.y;
    out[2] = &sp20.z;
    i = 7;
    while (i-- != 0) {
        Hu3DModelAttrReset(lbl_1_bss_0->seq[i].model, 1);
    }
    t = 0.0f;
    while (t <= maxT) {
        if ((u32)(lbl_1_bss_0->flagsB & 0x100000) == 0) {
            break;
        }
        row = lbl_1_data_350[0];
        i = 0;
        while (i < n) {
#ifdef TARGET_PC /* behind the last point the next variable was taken for a time */
            if (i < n - 1 && row[3] <= t && t < row[7]) {
#else
            if (row[3] <= t && t < row[7]) {
#endif
                break;
            }
            i++;
            row += 4;
        }
        if (i == n) {
            break;
        }
        axis[0] = &row[0];
        axis[1] = &row[1];
        axis[2] = &row[2];
        if (i == 0) {
            knots[0] = -1.0f;
        } else {
            knots[0] = row[-1];
        }
        knots[1] = row[3];
        if (i >= n - 1) {
            knots[2] = 1.0f + knots[1];
        } else {
            knots[2] = row[7];
        }
        if (i >= n - 2) {
            knots[3] = 1.0f + knots[2];
        } else {
            knots[3] = row[0xB];
        }
        a = 3;
        while (a-- != 0) {
            if (i == 0) {
                vals[0] = axis[a][0];
            } else {
                vals[0] = *(axis[a] - stride);
            }
            vals[1] = axis[a][0];
            if (i >= n - 1) {
                vals[2] = vals[1];
            } else {
                vals[2] = axis[a][stride];
            }
            if (i >= n - 2) {
                vals[3] = vals[2];
            } else {
                vals[3] = axis[a][2 * stride];
            }
            *out[a] = InterpolateBMLine(vals, knots, t);
        }
        PSVECSubtract(&sp20, &prev, &dir);
        PSVECNormalize(&dir, &dir);
        prev = sp20;
        if (dir.z > 1.0f) {
            dir.z = 1.0f;
        } else if (dir.z < -1.0f) {
            dir.z = -1.0f;
        }
        ang = acosf(dir.z);
        if (dir.x < 0.0f) {
            ang = -ang;
        }
        ang = (180.0f * ang) / 3.141592653589793;
        i = 7;
        while (i-- != 0) {
            mdl = lbl_1_bss_0->seq[i].model;
            wy = 50.0 * sin((3.141592653589793 * wob[i]) / 180.0);
            PSVECAdd(&sp20, (Vec *)lbl_1_data_278[i], &lbl_1_bss_0->seq[i].pos);
            Hu3DModelPosSet(mdl, lbl_1_bss_0->seq[i].pos.x, lbl_1_bss_0->seq[i].pos.y + wy, lbl_1_bss_0->seq[i].pos.z);
            Hu3DModelRotSet(mdl, 0.0f, ang, 0.0f);
            wob[i] += 3.0f;
            wob[i] = fmodf(wob[i], 360.0f);
        }
        HuPrcVSleep();
        t += 1.0f;
    }
    i = 7;
    while (i-- != 0) {
        Hu3DModelAttrSet(lbl_1_bss_0->seq[i].model, 1);
    }
    if ((u32)(lbl_1_bss_0->flagsB & 0x100000) != 0) {
        k = 0x4B0;
        while (k-- != 0) {
            HuPrcVSleep();
        }
        goto loop6;
    }
    HuPrcEnd();
}

void fn_1_72E8(void)
{
    s32 i;

    if ((u32)(lbl_1_bss_0->flagsB & 0x100000) == 0) {
        i = 7;
        while (i-- != 0) {
            Hu3DModelAttrReset(lbl_1_bss_0->seq[i].model, 1);
            lbl_1_bss_0->seq[i].target = *(Vec *)lbl_1_data_320;
            PSVECAdd(&lbl_1_bss_0->seq[i].target, (Vec *)lbl_1_data_278[i], &lbl_1_bss_0->seq[i].target);
            lbl_1_bss_0->seq[i].pos = lbl_1_bss_0->seq[i].target;
            Hu3DModelPosSet(lbl_1_bss_0->seq[i].model, lbl_1_bss_0->seq[i].pos.x, lbl_1_bss_0->seq[i].pos.y, lbl_1_bss_0->seq[i].pos.z);
            Hu3DModelLayerSet(lbl_1_bss_0->seq[i].model, 0);
            Hu3DModelCameraSet(lbl_1_bss_0->seq[i].model, 0x10);
        }
        lbl_1_bss_0->flagsB |= 0x100000;
        HuPrcChildCreate(fn_1_6BE8, 0x64, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_74FC(MatchPlayer *player, Vec *dest)
{
    struct {
        Vec p;
        float t;
    } pts[4];
    float *out[3];
    float *axis[3];
    float vals[4];
    float knots[4];
    Vec cur;
    Vec prev;
    Vec dir;
    float t;
    float ang;
    float *row;
    s32 n;
    s32 m;
    s16 a;
    s16 i;

    n = 4;
    m = 4;
    dest->y = 0.0f;
    pts[0].p = *(Vec *)&player->unk28;
    pts[1].p = *(Vec *)&player->unk28;
    pts[1].p.z += 30.0f;
    pts[2].p = *dest;
    pts[2].p.z -= 30.0f;
    pts[3].p = *dest;
    pts[3].p.z += 30.0f;
    pts[0].t = 0.0f;
    for (i = 1; i < m; i++) {
        PSVECSubtract(&pts[i].p, &pts[i - 1].p, &cur);
        pts[i].t = pts[i - 1].t + (PSVECMag(&cur) / 6.0f);
    }
    if (player->state != 2) {
        CharMotionShiftSet(player->charNo, player->mot[2], 0.0f, 15.0f, 0x40000001);
        player->state = 2;
    }
    prev = *(Vec *)&player->unk28;
    prev.z -= 10.0f;
    out[0] = &cur.x;
    out[1] = &cur.y;
    out[2] = &cur.z;
    t = 0.0f;
    while (1) {
        row = (float *)pts;
        i = 0;
        while (i < m) {
#ifdef TARGET_PC /* behind the last point: the stack was asked for a time (a negative number on the console: the way ends) */
            if (i < m - 1 && row[3] <= t && t < row[7]) {
#else
            if (row[3] <= t && t < row[7]) {
#endif
                break;
            }
            i++;
            row += 4;
        }
        if (i == m) {
            break;
        }
        axis[0] = &row[0];
        axis[1] = &row[1];
        axis[2] = &row[2];
        if (i == 0) {
            knots[0] = -1.0f;
        } else {
            knots[0] = row[-1];
        }
        knots[1] = row[3];
        if (i >= m - 1) {
            knots[2] = 1.0f + knots[1];
        } else {
            knots[2] = row[7];
        }
        if (i >= m - 2) {
            knots[3] = 1.0f + knots[2];
        } else {
            knots[3] = row[0xB];
        }
        a = 3;
        while (a-- != 0) {
            if (i == 0) {
                vals[0] = axis[a][0];
            } else {
                vals[0] = *(axis[a] - n);
            }
            vals[1] = axis[a][0];
            if (i >= m - 1) {
                vals[2] = vals[1];
            } else {
                vals[2] = axis[a][n];
            }
            if (i >= m - 2) {
                vals[3] = vals[2];
            } else {
                vals[3] = axis[a][2 * n];
            }
            *out[a] = InterpolateBMLine(vals, knots, t);
        }
        PSVECSubtract(&cur, &prev, &dir);
        PSVECNormalize(&dir, &dir);
        prev = cur;
        if (dir.z > 1.0f) {
            dir.z = 1.0f;
        } else if (dir.z < -1.0f) {
            dir.z = -1.0f;
        }
        ang = acosf(dir.z);
        if (dir.x < 0.0f) {
            ang = -ang;
        }
        ang = (180.0f * ang) / 3.141592653589793;
        *(Vec *)&player->unk28 = cur;
        Hu3DModelPosSet(player->model, player->unk28, player->unk2C, player->unk30);
        Hu3DModelRotSet(player->model, 0.0f, ang, 0.0f);
        HuPrcVSleep();
        t += 1.0f;
    }
    *(Vec *)&player->unk28 = pts[m - 1].p;
    Hu3DModelPosSet(player->model, player->unk28, player->unk2C, player->unk30);
    Hu3DModelRotSet(player->model, 0.0f, 0.0f, 0.0f);
    if (player->state != 0) {
        CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 15.0f, 0x40000001);
        player->state = 0;
    }
}

s32 fn_1_7B6C(float *angle, float target, float step)
{
    float diff;
    float v;
    float t;

    diff = *angle - target;
    v = fmodf(diff, 180.0f);
    t = fmodf(diff, 360.0f);
    if (fabsf(t) > 180.0f) {
        if (v > 0.0f) {
            v = -(180.0f - fabsf(v));
        } else {
            v = 180.0f - fabsf(v);
        }
    }
    if (fabsf(v) < step) {
        *angle = target;
        return 1;
    }
    if (v > 0.0f) {
        v = v - step;
    } else {
        v = v + step;
    }
    *angle = target + v;
    return 0;
}

static inline s32 MatchTurn(float *angle, float target, float step)
{
    float diff;
    float v;
    float t;

    diff = *angle - target;
    v = fmodf(diff, 180.0f);
    t = fmodf(diff, 360.0f);
    if (fabsf(t) > 180.0f) {
        if (v > 0.0f) {
            v = -(180.0f - fabsf(v));
        } else {
            v = 180.0f - fabsf(v);
        }
    }
    if (fabsf(v) < step) {
        *angle = target;
        return 1;
    }
    if (v > 0.0f) {
        v = v - step;
    } else {
        v = v + step;
    }
    *angle = target + v;
    return 0;
}

void fn_1_7D74(void)
{
    MatchPlayer *player;
    Vec sp_ec;
    Vec sp_e0;
    float ang;
    s32 doneCnt;
    s32 i;

    player = lbl_1_bss_0->players;
    for (i = 0; i < 4; i++, player++) {
        switch (lbl_1_bss_0->turnMode) {
        case 0:
            player->unk20 = 0.0f;
            break;
        case 1:
            PSVECSubtract((Vec *)lbl_1_data_390, (Vec *)&player->unk28, &sp_e0);
            sp_e0.y = 0.0f;
            PSVECNormalize(&sp_e0, &sp_ec);
            if (sp_ec.z > 1.0f) {
                sp_ec.z = 1.0f;
            } else if (sp_ec.z < -1.0f) {
                sp_ec.z = -1.0f;
            }
            ang = acosf(sp_ec.z);
            if (sp_ec.x < 0.0f) {
                ang = -ang;
            }
            player->unk20 = (180.0f * ang) / 3.141592653589793;
            break;
        case 2:
            PSVECSubtract((Vec *)lbl_1_data_39C, (Vec *)&player->unk28, &sp_e0);
            sp_e0.y = 0.0f;
            PSVECNormalize(&sp_e0, &sp_ec);
            if (sp_ec.z > 1.0f) {
                sp_ec.z = 1.0f;
            } else if (sp_ec.z < -1.0f) {
                sp_ec.z = -1.0f;
            }
            ang = acosf(sp_ec.z);
            if (sp_ec.x < 0.0f) {
                ang = -ang;
            }
            player->unk20 = (180.0f * ang) / 3.141592653589793;
            break;
        }
        if (MatchTurn(&player->unk24, player->unk20, 0.01f) == 0 && player->state != 1) {
            CharMotionShiftSet(player->charNo, player->mot[1], 0.0f, 15.0f, 0x40000001);
            player->state = 1;
        }
    }
    do {
        doneCnt = 0;
        player = lbl_1_bss_0->players;
        i = 4;
        while (i-- != 0) {
            if (MatchTurn(&player->unk24, player->unk20, lbl_1_bss_0->turnSpeed) != 0) {
                if (player->state != 0) {
                    CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 15.0f, 0x40000001);
                    player->state = 0;
                }
                doneCnt++;
            }
            Hu3DModelRotSet(player->model, 0.0f, player->unk24, 0.0f);
            player++;
        }
        if (doneCnt == 4) {
            break;
        }
        HuPrcVSleep();
    } while (1);
    lbl_1_bss_0->flagsB |= 0x200000;
    HuPrcEnd();
}

void fn_1_8538(s32 mode, float speed)
{
    lbl_1_bss_0->flagsB &= 0xFFDFFFFF;
    lbl_1_bss_0->turnMode = mode;
    lbl_1_bss_0->turnSpeed = speed;
    HuPrcChildCreate(fn_1_7D74, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

// NONMATCHING: local Vec constant copies / register allocation differ (logic follows the asm)
void fn_1_85C4(void)
{
    s8 sp8[4];
    s8 spC[4];
    Vec sp18;
    HuVec2f sp10;
    OMOVLHIS *his;
    ANIMDATA *parAnim;
    ANIMDATA *instAnim;
    MatchPlayer *player;
    s16 light;
    s16 mdl;
    s32 i;
    s32 j;
    s32 k;
    s32 g;
    s32 teams;

    his = omOvlHisGet(0);
    lbl_1_bss_4 = (MatchData *)mgModeWork;
    lbl_1_bss_0 = &lbl_1_bss_8;
    {
        Vec sp24 = { 0.0f, 0.0f, -1.0f };
        Vec sp30 = { 0.0f, 50.0f, 700.0f };
        Vec sp3C = { 0.0f, -1.0f, 0.0f };
        Vec sp48 = { 0.0f, 0.0f, 0.0f };
        Vec sp54 = { 0.0f, 0.0f, 1.0f };
        Vec sp60 = { 0.0f, 8000.0f, 0.0f };
    lbl_1_bss_0->objman = omInitObjMan(0xC8, 0x3E8);
    HuDataSelHeapReadNum(0x270000, 0x10000000, HEAP_MODEL);
    Hu3DCameraCreate(0x10);
    Hu3DCameraPerspectiveSet(0x10, 60.0f, 20.0f, 60000.0f, 1.2f);
    Hu3DCameraViewportSet(0x10, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(0x10, 0, 0, 0x280, 0x1E0);
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0xFF, 0xFF, 0xFF);
    Hu3DGLightStaticSet(light, 1);
    Hu3DGLightPosSetV(light, &sp60, &sp3C);
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0x80, 0x80, 0x80);
    lbl_1_bss_0->light = light;
    Hu3DGLightStaticSet(light, 1);
    Hu3DGLightPosSetV(light, &sp30, &sp24);
    Hu3DGLightSpotSet(light, GX_SP_FLAT, 150.0f);
    Hu3DShadowCreate(15.0f, 20.0f, 8000.0f);
    Hu3DShadowTPLvlSet(0.3f);
    Hu3DShadowPosSet(&sp60, &sp54, &sp48);
    Hu3DShadowSizeSet(0xF0);
    Hu3DParManInit();
    for (i = 0; i < 0x2B; i++) {
        g = 0;
        while ((u16)mgDataTbl[g].ovl != lbl_1_data_C0[i].ovl) {
            if (mgDataTbl[g].ovl == 0xFFFF) {
                OSReport(lbl_1_data_4F2);
                abort();
            }
            g++;
        }
        lbl_1_data_C0[i].game = (s8)g;
    }
    for (i = 0; i < 0x2B; i++) {
        lbl_1_data_C0[i].isFinal = mgDataTbl[lbl_1_data_C0[i].game].type == 3;
    }
    lbl_1_bss_0->camNo = -1;
    lbl_1_bss_0->winId = 0;
    lbl_1_bss_0->curPlayer = -1;
    lbl_1_bss_0->flagsA = 0;
    lbl_1_bss_0->flagsB = 0;
    lbl_1_bss_0->camReq = -1;
    lbl_1_bss_0->camSpeed = 0.0f;
    lbl_1_bss_0->camPan = 0;
    lbl_1_bss_0->movieAnim = -1;
    lbl_1_bss_0->bgm = -1;
    lbl_1_bss_0->movieState = 0;
    HuWinInit(1);
    HuWinMesMaxSizeBetGet(&sp10, 0xF0000, 0xF0012);
    lbl_1_bss_0->winId = HuWinExCreate(-10000.0f, 360.0f, sp10.x, sp10.y, -1);
    fn_1_D88();
    parAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x98004A, 0x10000000, HEAP_MODEL));
    lbl_1_data_228.colorStart[0] = lbl_1_data_218[0];
    lbl_1_data_228.colorStart[1] = lbl_1_data_218[1];
    lbl_1_data_228.colorEnd[0] = lbl_1_data_218[2];
    lbl_1_data_228.colorEnd[1] = lbl_1_data_218[3];
    i = 4;
    while (i-- != 0) {
        mdl = Hu3DParManCreate(parAnim, 0x64, &lbl_1_data_228);
        lbl_1_bss_0->parman[i] = mdl;
        Hu3DParManAttrSet(mdl, 0x55);
        Hu3DParManLayerSet(mdl, 4);
        Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(mdl), 1);
    }
    if ((u32)(lbl_1_bss_0->flagsB & 0x400) == 0) {
        Hu3DModelAttrSet(lbl_1_bss_0->modelIds[7], 1);
        Hu3DModelScaleSet(lbl_1_bss_0->modelIds[7], 3.8f, 3.8f, 3.0f);
        Hu3DModelRotSet(lbl_1_bss_0->modelIds[7], 10.0f, 0.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_0->modelIds[7], lbl_1_data_90[0][0], lbl_1_data_90[0][1], lbl_1_data_90[0][2]);
        Hu3DModelAttrSet(lbl_1_bss_0->modelIds[8], 1);
        Hu3DModelScaleSet(lbl_1_bss_0->modelIds[8], 3.8f, 3.8f, 3.0f);
        Hu3DModelRotSet(lbl_1_bss_0->modelIds[8], 10.0f, 0.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_0->modelIds[8], lbl_1_data_90[0][0], lbl_1_data_90[0][1], lbl_1_data_90[0][2]);
        lbl_1_bss_0->movieState = 0;
        lbl_1_bss_0->flagsB |= 0x400;
        HuPrcChildCreate(fn_1_2994, 0x64, 0x1000, 0, HuPrcCurrentGet());
    }
    if (his->evtno == 0) {
        _SetFlag(0x30003);
        _SetFlag(0x30001);
        lbl_1_bss_4->mode = mgMatchGameType;
        lbl_1_bss_4->cols = mgMatchMaxScore;
        switch (mgMatchGameType) {
        case 0:
            lbl_1_bss_4->nGames = 0;
            for (i = 0; i < 0x15; i++) {
                if (GWMgUnlockGet(lbl_1_data_C0[i].snd) != 0) {
                    lbl_1_bss_4->games[lbl_1_bss_4->nGames] = lbl_1_data_C0[i];
                    lbl_1_bss_4->nGames++;
                }
            }
            for (k = 0; k < 4; k++) {
                GwPlayerConf[k].grp = k;
            }
            break;
        case 2:
            lbl_1_bss_4->nGames = 0;
            for (i = 0x15; i < 0x20; i++) {
                if (GWMgUnlockGet(lbl_1_data_C0[i].snd) != 0) {
                    lbl_1_bss_4->games[lbl_1_bss_4->nGames] = lbl_1_data_C0[i];
                    lbl_1_bss_4->nGames++;
                }
            }
            break;
        case 1:
            lbl_1_bss_4->nGames = 0;
            for (i = 0x20; i < 0x2B; i++) {
                if (GWMgUnlockGet(lbl_1_data_C0[i].snd) != 0) {
                    lbl_1_bss_4->games[lbl_1_bss_4->nGames] = lbl_1_data_C0[i];
                    lbl_1_bss_4->nGames++;
                }
            }
            break;
        }
        if (lbl_1_bss_4->mode == 0) {
            teams = 4;
        } else {
            teams = 2;
        }
        lbl_1_bss_4->nTeams = teams;
        i = lbl_1_bss_4->nTeams;
        while (i-- != 0) {
            lbl_1_bss_4->score[i] = 0;
        }
    } else {
        Hu3DCameraPosSetV(0x10, &lbl_1_bss_4->camPos, &lbl_1_bss_4->camUp, &lbl_1_bss_4->camTarget);
        Hu3DCameraPerspectiveSet(0x10, lbl_1_bss_4->camFov, 20.0f, 60000.0f, 1.2f);
    }
    player = lbl_1_bss_0->players;
    for (g = 0; g < 4; g++) {
        spC[g] = g;
        sp8[g] = GwPlayerConf[g].grp;
    }
    for (j = 0; j < 3; j++) {
        for (k = j + 1; k < 4; k++) {
            if (sp8[j] > sp8[k]) {
                s8 tmp = sp8[j];
                sp8[j] = sp8[k];
                sp8[k] = tmp;
                tmp = spC[j];
                spC[j] = spC[k];
                spC[k] = tmp;
            }
        }
    }
    for (g = 0; g < 4; g++, player++) {
        player->playerNo = spC[g];
        player->unk1E = sp8[g];
        player->charNo = GwPlayerConf[spC[g]].charNo;
        player->vibNo = GwPlayerConf[spC[g]].padNo;
        player->model = CharModelMotListCreate(player->charNo, 2, (unsigned int *)lbl_1_data_0, player->mot);
        player->state = -1;
        *(Vec *)&player->unk28 = *(Vec *)lbl_1_data_30[g];
        CharMotionVoiceOnSet(player->charNo, lbl_1_data_0[3], 0);
        CharMotionVoiceOnSet(player->charNo, lbl_1_data_0[4], 0);
        CharMotionVoiceOnSet(player->charNo, lbl_1_data_0[5], 0);
        if (player->state != 0) {
            CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 15.0f, 0x40000001);
            player->state = 0;
        }
        Hu3DModelAttrSet(player->model, 1);
        Hu3DModelPosSet(player->model, player->unk28, player->unk2C, player->unk30);
        Hu3DModelLayerSet(player->model, 4);
        Hu3DModelCameraSet(player->model, 0x10);
        lbl_1_bss_0->modelIds[g + 0x1A] = player->model;
    }
    CharEffectLayerSet(5);
    sp18 = *(Vec *)lbl_1_data_60[0];
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x980000, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->posModel = mdl;
    lbl_1_bss_0->posCur = sp18;
    Hu3DMotionSet(mdl, Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x980001, 0x10000000, HEAP_MODEL)));
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelCameraSet(mdl, 0x10);
    Hu3DModelPosSet(mdl, sp18.x, sp18.y, sp18.z);
    fn_1_12404(lbl_1_bss_4->mode, lbl_1_bss_4->cols, lbl_1_bss_0->players, lbl_1_bss_4->score, lbl_1_bss_0->modelIds);
    HuPrcChildCreate(fn_1_3B24, 0x64, 0x1000, 0, HuPrcCurrentGet());
    g = lbl_1_bss_4->nGames;
    while (g-- != 0) {
        if (lbl_1_bss_4->games[g].game + 0x1F5 == 0x207) {
            lbl_1_bss_0->movieIdx = frandmod(3);
            instAnim = HuSprAnimRead(HuDataSelHeapReadNum(mgDataTbl[lbl_1_bss_4->games[g].game].instPic[lbl_1_bss_0->movieIdx], 0x10000000, HEAP_MODEL));
        } else {
            instAnim = HuSprAnimRead(HuDataSelHeapReadNum(mgDataTbl[lbl_1_bss_4->games[g].game].instPic[0], 0x10000000, HEAP_MODEL));
        }
        HuSprAnimLock(instAnim);
        lbl_1_bss_0->movieAnims[g] = instAnim;
    }
    Hu3DModelShadowMapSet(lbl_1_bss_0->modelIds[0]);
    for (i = 0; i < 4; i++) {
        Hu3DModelShadowSet(lbl_1_bss_0->players[i].model);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelShadowSet(lbl_1_bss_0->seq[i].model);
    }
    Hu3DModelShadowSet(lbl_1_bss_0->posModel);
    }
}

void fn_1_9844(void)
{
    OMOVLHIS *his;

    HuDataDirClose(0x980000);
    HuDataDirClose(0x270000);
    CharModelDataClose(-1);
    HuPrcVSleep();
    HuTHPClose();
    if (lbl_1_bss_0->bgm >= 0) {
        HuAudSStreamFadeOut(lbl_1_bss_0->bgm, 0x3E8);
        lbl_1_bss_0->bgm = -1;
    }
    GwSystem.mgInstF = 1;
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 0, his->stat);
    HuWinExClose(lbl_1_bss_0->winId);
    HuWinExKill(lbl_1_bss_0->winId);
    WipeCreate(2, 6, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    _ClearFlag(0x30003);
    _ClearFlag(0x30001);
    memset(lbl_1_bss_4, 0, 0xD8);
}

void fn_1_9984(void)
{
    Vec campos;
    Vec camtgt;
    CAMMOTIONWORK *pathp;
    int stepMax;
    MatchPlayer *player;
    s32 i;
    OMOVLHIS *his;
    CAMMOTIONWORK *cam;
    s8 last;
    s32 n1;
    s32 n2;
    float fov;
    float t;

    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 1, his->stat);
    lbl_1_bss_4->cur = -1;
    lbl_1_bss_0->flagsB &= 0xFFFFFFE0;
    lbl_1_bss_0->flagsA = 0;
    lbl_1_bss_0->flagsB |= 1;
    i = lbl_1_bss_4->nGames;
    while (i-- != 0) {
        lbl_1_bss_4->gameIdx[i] = i;
    }
    lbl_1_bss_4->round = lbl_1_bss_4->nGames;
    last = lbl_1_bss_4->gameIdx[lbl_1_bss_4->nGames - 1];
    lbl_1_bss_4->round = 0;
    MatchShuffle(lbl_1_bss_4->gameIdx, lbl_1_bss_4->nGames);
    if (lbl_1_bss_4->gameIdx[0] == last) {
        lbl_1_bss_4->gameIdx[0] = lbl_1_bss_4->gameIdx[lbl_1_bss_4->nGames / 2];
        lbl_1_bss_4->gameIdx[lbl_1_bss_4->nGames / 2] = last;
    }
    fn_1_31B0();
    fn_1_12934();
    fn_1_15BC8();
    Hu3DModelAttrSet(lbl_1_bss_0->modelIds[5], 0x40000002);
    Hu3DMotionTimeSet(lbl_1_bss_0->modelIds[5], 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_0->modelIds[3], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_0->modelIds[3], 1);
    Hu3DMotionTimeSet(lbl_1_bss_0->modelIds[3], 0.0f);
    player = lbl_1_bss_0->players;
    for (i = 0; i < 4; i++, player++) {
        if (player->state != 5) {
            CharMotionShiftSet(player->charNo, player->mot[5], 0.0f, 15.0f, 0);
            player->state = 5;
        }
        Hu3DModelAttrSet(player->model, 1);
        Hu3DModelPosSet(player->model, player->unk28, player->unk2C, player->unk30);
        Hu3DModelLayerSet(player->model, 4);
        Hu3DModelCameraSet(player->model, 0x10);
    }
    HuPrcChildCreate(fn_1_2058, 0x64, 0x1000, 0, HuPrcCurrentGet());
    pathp = lbl_1_bss_0->path;
    stepMax = 0x32;
    lbl_1_bss_0->pathCnt = CamMotionExPathGet(lbl_1_bss_0->camMot[0], 6, 240.0f, 0, &pathp, &stepMax);
    i = lbl_1_bss_0->pathCnt;
    while (i-- != 0) {
        pathp[i].pos.y -= 100.0f;
    }
    lbl_1_bss_0->flagsB &= 0xFFFFFEFF;
    HuPrcChildCreate(fn_1_1EA0, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    WipeCreate(1, 5, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    n1 = 0xAA;
    while (n1-- != 0) {
        HuPrcVSleep();
    }
    Hu3DModelAttrReset(lbl_1_bss_0->modelIds[5], 0x40000002);
    while ((u32)(lbl_1_bss_0->flagsB & 0x100) == 0) {
        HuPrcVSleep();
    }
    cam = &lbl_1_bss_0->path[lbl_1_bss_0->pathCnt - 1];
    Hu3DCameraPosGet(0x10, &lbl_1_bss_4->camPos, &lbl_1_bss_4->camUp, &lbl_1_bss_4->camTarget);
    lbl_1_bss_4->camFov = cam->fov;
    campos = lbl_1_bss_4->camPos;
    camtgt = lbl_1_bss_4->camTarget;
    fov = lbl_1_bss_4->camFov;
    i = 0x3C;
    while (i-- != 0) {
        fov -= 0.2f;
        campos.y += 2.0f;
        camtgt.z += 2.0f;
        Hu3DCameraPosSetV(0x10, &campos, &lbl_1_bss_4->camUp, &camtgt);
        Hu3DCameraPerspectiveSet(0x10, fov, 20.0f, 60000.0f, 1.2f);
        HuPrcVSleep();
    }
    lbl_1_bss_0->bgm = HuAudBGMPlay(0x23);
    HuPrcChildCreate(fn_1_15F24, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((u32)(lbl_1_bss_0->flagsA & 1) == 0) {
        HuPrcVSleep();
    }
    if ((u32)(lbl_1_bss_0->flagsB & 0x20) != 0) {
        lbl_1_bss_0->flagsB &= 0xFFFFFFDF;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
    lbl_1_bss_0->posStart = lbl_1_bss_0->posCur;
    lbl_1_bss_0->posTarget = *(Vec *)lbl_1_data_60[1];
    lbl_1_bss_0->posFrames = 0x5A;
    lbl_1_bss_0->flagsB &= 0xFFFFFF7F;
    HuPrcChildCreate(fn_1_267C, 0x64, 0x1000, 0, HuPrcCurrentGet());
    for (i = 0; (float)i < 60.0f; i++) {
        t = (float)i / 60.0f;
        fov += 0.2f;
        campos.y -= 2.0f;
        camtgt.z -= 2.0f;
        Hu3DCameraPosSetV(0x10, &campos, &lbl_1_bss_4->camUp, &camtgt);
        Hu3DCameraPerspectiveSet(0x10, fov, 20.0f, 60000.0f, 1.2f);
        Hu3DModelRotSet(lbl_1_bss_0->posModel, 0.0f, 45.0f * t, 0.0f);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(lbl_1_bss_0->posModel, 0.0f, 45.0f, 0.0f);
    n2 = 0x1E;
    while (n2-- != 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->flagsB &= 0xFFFFFFBF;
    HuPrcChildCreate(fn_1_2170, 0x64, 0x1000, 0, HuPrcCurrentGet());
    while ((u32)(lbl_1_bss_0->flagsB & 0x40) == 0 || (u32)(lbl_1_bss_0->flagsB & 0x80) == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->flagsB &= 0xFFDFFFFF;
    lbl_1_bss_0->turnMode = 1;
    lbl_1_bss_0->turnSpeed = 2.0f;
    HuPrcChildCreate(fn_1_7D74, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

// NONMATCHING: register allocation and stack layout (original spills each OSReport argument to its own local)
// VARS OK: the original keeps the copied player count in a stack slot (0x34(r1)) and reloads it into the loop
// counter; ours keeps that copy in r19. Same values (counter = count, then counts down), only spill vs register differs.
void fn_1_A524(void)
{
    Vec target;
    MatchPlayer *player;
    s32 i;
    s32 count;
    s8 last;
    s32 k;
    s32 winner;

    player = lbl_1_bss_0->players;
    target = *(Vec *)lbl_1_data_60[1];
    for (i = 0; i < 4; i++, player++) {
        player->state = -1;
        if (player->state != 0) {
            CharMotionSet(player->charNo, player->mot[0]);
            player->state = 0;
        }
        Hu3DModelAttrSet(player->model, 0x40000001);
        Hu3DModelAttrReset(player->model, 1);
        Hu3DModelPosSet(player->model, lbl_1_data_30[i][0], lbl_1_data_30[i][1], lbl_1_data_30[i][2]);
    }
    lbl_1_bss_0->posCur = target;
    Hu3DModelPosSet(lbl_1_bss_0->posModel, target.x, target.y, target.z);
    Hu3DModelRotSet(lbl_1_bss_0->posModel, 0.0f, 45.0f, 0.0f);
    if (lbl_1_bss_4->round == lbl_1_bss_4->nGames) {
        last = lbl_1_bss_4->gameIdx[lbl_1_bss_4->nGames - 1];
        lbl_1_bss_4->round = 0;
        MatchShuffle(lbl_1_bss_4->gameIdx, lbl_1_bss_4->nGames);
        if (lbl_1_bss_4->gameIdx[0] == last) {
            lbl_1_bss_4->gameIdx[0] = lbl_1_bss_4->gameIdx[lbl_1_bss_4->nGames / 2];
            lbl_1_bss_4->gameIdx[lbl_1_bss_4->nGames / 2] = last;
        }
    }
    {
        s32 game;
        char *movie;

        game = lbl_1_bss_4->games[lbl_1_bss_4->gameIdx[lbl_1_bss_4->round]].game;
        if (game + 0x1F5 == 0x207) {
            movie = mgDataTbl[game].movie[lbl_1_bss_0->movieIdx];
        } else {
            movie = mgDataTbl[game].movie[0];
        }
        HuTHPSprCreateVol(movie, 1, 0, 0.0f);
        Hu3DModelMatHookSet(lbl_1_bss_0->modelIds[7], HuTHPMatHook);
        OSReport(lbl_1_data_4DF, movie);
    }
    Hu3DMotionTimeSet(lbl_1_bss_0->modelIds[0], 240.0f);
    Hu3DMotionTimeSet(lbl_1_bss_0->modelIds[1], 240.0f);
    Hu3DMotionTimeSet(lbl_1_bss_0->modelIds[5], Hu3DMotionMaxTimeGet(lbl_1_bss_0->modelIds[5]));
    count = 0;
    switch (lbl_1_bss_4->mode) {
    case 0:
        if ((u32)(lbl_1_bss_4->flags & 1) != 0) {
            OSReport(lbl_1_data_51A);
            k = 4;
            while (k-- != 0) {
                OSReport(lbl_1_data_52C, k, GWMgCoinBonusGet(k));
                if (GWMgCoinBonusGet(k) == 0) {
                    winner = k;
                    count++;
                }
            }
        } else {
            OSReport(lbl_1_data_543);
            k = 4;
            while (k-- != 0) {
                OSReport(lbl_1_data_554, k, GWMgCoinBonusGet(k));
                OSReport(lbl_1_data_572, GWMgCoinGet(k));
                if (GWMgCoinBonusGet(k) >= 0xA || GWMgCoinGet(k) >= 0xA) {
                    winner = k;
                    count++;
                }
            }
        }
        break;
    case 2:
        player = lbl_1_bss_0->players;
        OSReport(lbl_1_data_588);
        for (i = 0; i < 4; i++, player++) {
            OSReport(lbl_1_data_59B, i, GWMgCoinBonusGet(player->playerNo));
            OSReport(lbl_1_data_5B0, GWMgCoinGet(player->playerNo));
            if (GWMgCoinBonusGet(player->playerNo) >= 0xA || GWMgCoinGet(player->playerNo) >= 0xA) {
                switch (i) {
                case 0:
                case 1:
                    winner = 0;
                    break;
                case 2:
                case 3:
                    winner = 1;
                    break;
                }
                count++;
            }
        }
        if (count == 2) {
            count = 1;
        }
        break;
    case 1:
        player = lbl_1_bss_0->players;
        OSReport(lbl_1_data_5C4);
        for (i = 0; i < 4; i++, player++) {
            OSReport(lbl_1_data_59B, i, GWMgCoinBonusGet(player->playerNo));
            OSReport(lbl_1_data_5B0, GWMgCoinGet(player->playerNo));
            if (GWMgCoinBonusGet(player->playerNo) >= 0xA || GWMgCoinGet(player->playerNo) >= 0xA) {
                switch (i) {
                case 0:
                    winner = 0;
                    count = 3;
                    break;
                case 1:
                case 2:
                case 3:
                    winner = 1;
                    count++;
                    break;
                }
            }
        }
        if (count == 3) {
            count = 1;
        }
        break;
    }
    if (count != 1) {
        if (lbl_1_bss_0->bgm < 0) {
            lbl_1_bss_0->bgm = HuAudBGMPlay(0x23);
        }
        WipeCreate(1, 5, 0x3C);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        lbl_1_bss_0->flagsB |= 8;
        lbl_1_bss_0->curPlayer = -1;
        k = 4;
        while (k-- != 0) {
            player = &lbl_1_bss_0->players[k];
            HuAudFXPlayPan(lbl_1_data_418[player->charNo][1], (s32)(24.0f * (player->unk28 / 500.0f)) + 0x40);
            if (player->state != 4) {
                CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 15.0f, 0);
                player->state = 4;
            }
        }
        count = 0xB4;
        HuPrcChildCreate(fn_1_161E8, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        while ((u32)(lbl_1_bss_0->flagsA & 0x20) == 0 || count >= 0) {
            count--;
            HuPrcVSleep();
        }
        k = 4;
        while (k-- != 0) {
            player = &lbl_1_bss_0->players[k];
            if (player->state != 0) {
                CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 15.0f, 0x40000001);
                player->state = 0;
            }
        }
    } else {
        WipeCreate(1, 5, 0x3C);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        lbl_1_bss_0->curPlayer = (s8)winner;
    }
    if ((count != 1 || lbl_1_bss_4->score[winner] + 1 < lbl_1_bss_4->cols) && (u32)(lbl_1_bss_4->flags & 4) == 0 && (u32)(lbl_1_bss_0->flagsB & 0x100000) == 0) {
        i = 7;
        while (i-- != 0) {
            Hu3DModelAttrReset(lbl_1_bss_0->seq[i].model, 1);
            lbl_1_bss_0->seq[i].target = *(Vec *)lbl_1_data_320;
            PSVECAdd(&lbl_1_bss_0->seq[i].target, (Vec *)lbl_1_data_278[i], &lbl_1_bss_0->seq[i].target);
            lbl_1_bss_0->seq[i].pos = lbl_1_bss_0->seq[i].target;
            Hu3DModelPosSet(lbl_1_bss_0->seq[i].model, lbl_1_bss_0->seq[i].pos.x, lbl_1_bss_0->seq[i].pos.y, lbl_1_bss_0->seq[i].pos.z);
            Hu3DModelLayerSet(lbl_1_bss_0->seq[i].model, 0);
            Hu3DModelCameraSet(lbl_1_bss_0->seq[i].model, 0x10);
        }
        lbl_1_bss_0->flagsB |= 0x100000;
        HuPrcChildCreate(fn_1_6BE8, 0x64, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_B2D8(void)
{
    MatchPlayer *p;
    s32 i;
    s32 cont;
    s32 n1;
    s32 n2;
    s32 n3;

    cont = 1;
    HuPrcChildCreate(fn_1_20BC, 0x64, 0x1000, 0, HuPrcCurrentGet());
    p = lbl_1_bss_0->players;
    switch (lbl_1_bss_4->mode) {
    case 0:
        for (i = 0; i < 4; i++, p++) {
            if (lbl_1_bss_0->curPlayer == p->playerNo) {
                MATCH_PAN(p, 0);
                MATCH_POSE(p, 3, 3);
            } else {
                MATCH_POSE(p, 4, 4);
            }
        }
        break;
    case 2:
        if (lbl_1_bss_0->curPlayer == 0) {
            MATCH_POSE(p, 3, 3);
            MATCH_PAN(p, 0);
            p++;
            MATCH_POSE(p, 3, 3);
            MATCH_PAN(p, 0);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
        } else {
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 3, 3);
            MATCH_PAN(p, 0);
            p++;
            MATCH_POSE(p, 3, 3);
            MATCH_PAN(p, 0);
            p++; // dead (original)
        }
        break;
    case 1:
        if (lbl_1_bss_0->curPlayer == 0) {
            MATCH_POSE(p, 3, 3);
            MATCH_PAN(p, 0);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
        } else {
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 3, 3);
            MATCH_PAN(p, 0);
            p++;
            MATCH_POSE(p, 3, 3);
            MATCH_PAN(p, 0);
            p++;
            MATCH_POSE(p, 3, 3);
            MATCH_PAN(p, 0);
            p++; // dead (original)
        }
        break;
    }
    HuPrcChildCreate(fn_1_16250, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((u32)(lbl_1_bss_0->flagsA & 0x40) == 0) {
        HuPrcVSleep();
    }
    fn_1_12AE4(1);
    while (fn_1_12B08() == 0) {
        HuPrcVSleep();
    }
    n1 = 0x1E;
    while (n1-- != 0) {
        HuPrcVSleep();
    }
    fn_1_12AE4(4);
    while (fn_1_12B08() == 0) {
        HuPrcVSleep();
    }
    n2 = 0x3C;
    while (n2-- != 0) {
        HuPrcVSleep();
    }
    if ((u32)(lbl_1_bss_0->flagsB & 0x20) != 0) {
        lbl_1_bss_0->flagsB &= 0xFFFFFFDF;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
    HuPrcChildCreate(fn_1_16D34, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((u32)(lbl_1_bss_0->flagsA & 0x1000) == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_4->score[lbl_1_bss_0->curPlayer]++;
    if (lbl_1_bss_4->score[lbl_1_bss_0->curPlayer] == lbl_1_bss_4->cols) {
        lbl_1_bss_4->cur = lbl_1_bss_0->curPlayer;
        if (fn_1_64C(NULL, NULL, NULL) == 0 || (u32)(lbl_1_bss_4->flags & 4) != 0) {
            cont = 0;
        }
    }
    if (cont != 0) {
        fn_1_12AE4(2);
    }
    i = 4;
    while (i-- != 0) {
        p = &lbl_1_bss_0->players[i];
        MATCH_POSE_A(p, 0, 0, 0x40000001);
    }
    n3 = 0x5A;
    while (n3-- != 0) {
        HuPrcVSleep();
    }
}

void fn_1_BE50(void)
{
    s8 order[4];
    s8 scores[4];
    Vec pos;
    Vec scale;
    s32 k;
    s32 i;
    s32 j;
    s32 mdl;
    OMOVLHIS *his;
    s8 n;
    s32 n1;
    s32 n2;
    s8 tmp2;
    s8 tmp;

    if (fn_1_64C(NULL, NULL, NULL) != 0 && (u32)(lbl_1_bss_4->flags & 4) == 0) {
        fn_1_D184();
    } else {
        for (k = 0; k < lbl_1_bss_4->nTeams; k++) {
            order[k] = (s8)k;
            scores[k] = lbl_1_bss_4->score[k];
        }
        n = lbl_1_bss_4->nTeams;
        for (i = 0; i < n - 1; i++) {
            for (j = i + 1; j < n; j++) {
                if (scores[i] > scores[j]) {
                    tmp = scores[i];
                    scores[i] = scores[j];
                    scores[j] = tmp;
                    tmp2 = order[i];
                    order[i] = order[j];
                    order[j] = tmp2;
                }
            }
        }
        for (k = 0; k < lbl_1_bss_4->nTeams; k++) {
            OSReport(lbl_1_data_5D7, order[k], k, scores[k]);
        }
        for (k = 0; k < lbl_1_bss_4->nTeams; k++) {
            lbl_1_bss_4->chars[k] = order[lbl_1_bss_4->nTeams - k - 1];
        }
    }
    for (k = 0; k < lbl_1_bss_4->nTeams; k++) {
        OSReport(lbl_1_data_5FA, k, lbl_1_bss_4->chars[k], lbl_1_bss_4->score[lbl_1_bss_4->chars[k]]);
    }
    if (lbl_1_bss_0->bgm < 0) {
        lbl_1_bss_0->bgm = HuAudBGMPlay(0x23);
    }
    HuPrcChildCreate(fn_1_169E0, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((u32)(lbl_1_bss_0->flagsA & 0x200) == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->flagsB &= 0xFFDFFFFF;
    lbl_1_bss_0->turnMode = 2;
    lbl_1_bss_0->turnSpeed = 2.0f;
    HuPrcChildCreate(fn_1_7D74, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    if (fn_1_12B4C() == 0) {
        fn_1_12AE4(1);
        while (fn_1_12B08() == 0) {
            HuPrcVSleep();
        }
    }
    while ((u32)(lbl_1_bss_0->flagsB & 0x200000) == 0) {
        HuPrcVSleep();
    }
    HuPrcChildCreate(fn_1_16574, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((u32)(lbl_1_bss_0->flagsA & 0x80) == 0) {
        HuPrcVSleep();
    }
    if ((u32)(lbl_1_bss_0->flagsB & 0x20) != 0) {
        lbl_1_bss_0->flagsB &= 0xFFFFFFDF;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
    lbl_1_bss_0->flagsB &= 0xFFDFFFFF;
    lbl_1_bss_0->turnMode = 0;
    lbl_1_bss_0->turnSpeed = 2.0f;
    HuPrcChildCreate(fn_1_7D74, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((u32)(lbl_1_bss_0->flagsB & 0x200000) == 0) {
        HuPrcVSleep();
    }
    n1 = 0x3C;
    while (n1-- != 0) {
        HuPrcVSleep();
    }
    k = lbl_1_bss_4->score[lbl_1_bss_4->cur];
    while (k-- != 0) {
#ifdef TARGET_PC
        fn_1_138B8(&pos, &scale, lbl_1_bss_4->cur, k, lbl_1_bss_4->mode, 40.0f, lbl_1_bss_4->camPos.z - lbl_1_data_30[0][2]);
#else
        fn_1_138B8(&pos, &scale, lbl_1_bss_4->cur, k, 40.0f, lbl_1_bss_4->mode, lbl_1_bss_4->camPos.z - lbl_1_data_30[0][2]);
#endif
        lbl_1_bss_0->objs[k].pos = pos;
        lbl_1_bss_0->objs[k].state = 0;
        lbl_1_bss_0->objs[k].scale = scale;
        mdl = lbl_1_bss_0->objs[k].model;
        Hu3DModelPosSetV(mdl, &pos);
        Hu3DModelScaleSetV(mdl, &scale);
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelTPLvlSet(mdl, 0.0f);
    }
    lbl_1_bss_0->sfxId = HuAudFXPlay(0x491);
    fn_1_12AE4(5);
    while (fn_1_12B08() == 0) {
        HuPrcVSleep();
    }
    n2 = 0x1E;
    while (n2-- != 0) {
        HuPrcVSleep();
    }
    fn_1_12AE4(2);
    while (fn_1_12B08() == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->parMaxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_0->modelIds[0x10]);
    lbl_1_bss_0->flagsB |= 0x90000;
    HuPrcChildCreate(fn_1_3C40, 0x64, 0x1000, 0, HuPrcCurrentGet());
    lbl_1_bss_0->flagsB &= 0xFFFFBFFF;
    HuPrcChildCreate(fn_1_4114, 0x64, 0x1500, 0, HuPrcCurrentGet());
    while ((u32)(lbl_1_bss_0->flagsB & 0x4000) == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_4->flags |= 2;
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 2, his->stat);
}

void fn_1_C638(void)
{
    OMOVLHIS *his;
    s32 snd;
    s32 game;
    s32 sub;
    s32 n;

    if ((u32)(lbl_1_bss_0->flagsB & 1) != 0) {
        HuPrcChildCreate(fn_1_15F88, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        while ((u32)(lbl_1_bss_0->flagsA & 2) == 0) {
            HuPrcVSleep();
        }
    } else {
        HuPrcChildCreate(fn_1_16018, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        while ((u32)(lbl_1_bss_0->flagsA & 4) == 0) {
            HuPrcVSleep();
        }
    }
    lbl_1_bss_0->flagsB &= 0xFFDFFFFF;
    lbl_1_bss_0->turnMode = 2;
    lbl_1_bss_0->turnSpeed = 2.0f;
    HuPrcChildCreate(fn_1_7D74, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    if ((u32)(lbl_1_bss_0->flagsB & 0x400) != 0) {
        lbl_1_bss_0->movieState = 1;
        while (lbl_1_bss_0->movieState != 0) {
            HuPrcVSleep();
        }
        lbl_1_bss_0->flagsB |= 0x800;
        lbl_1_bss_0->flagsB &= 0xFFFFEFFF;
        while ((u32)(lbl_1_bss_0->flagsB & 0x1000) == 0) {
            HuPrcVSleep();
        }
    }
    while (lbl_1_bss_0->movieState != 0) {
        HuPrcVSleep();
    }
    while ((u32)(lbl_1_bss_0->flagsB & 0x1000) == 0) {
        HuPrcVSleep();
    }
    HuPrcChildCreate(fn_1_16080, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((u32)(lbl_1_bss_0->flagsA & 8) == 0) {
        HuPrcVSleep();
    }
    HuPrcChildCreate(fn_1_160F0, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((u32)(lbl_1_bss_0->flagsA & 0x10) == 0) {
        HuPrcVSleep();
    }
    snd = lbl_1_bss_4->games[lbl_1_bss_4->gameIdx[lbl_1_bss_4->round]].snd;
    game = lbl_1_bss_4->games[lbl_1_bss_4->gameIdx[lbl_1_bss_4->round]].game;
    if (game + 0x1F5 == 0x207) {
        sub = lbl_1_bss_0->movieIdx;
        GwSystem.subGameNo = sub;
    }
    lbl_1_bss_4->round++;
    if ((u32)(lbl_1_bss_0->flagsB & 2) != 0) {
        lbl_1_bss_0->flagsB &= 0xFFDFFFFF;
        lbl_1_bss_0->turnMode = 0;
        lbl_1_bss_0->turnSpeed = 2.0f;
        HuPrcChildCreate(fn_1_7D74, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        HuPrcChildCreate(fn_1_16AC4, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        while ((u32)(lbl_1_bss_0->flagsA & 0x800) == 0) {
            HuPrcVSleep();
        }
        if ((u32)(lbl_1_bss_0->flagsB & 0x20) != 0) {
            lbl_1_bss_0->flagsB &= 0xFFFFFFDF;
            HuWinExClose(lbl_1_bss_0->winId);
            HuWinHomeClear(lbl_1_bss_0->winId);
        }
        n = 0x1E;
        while (n-- != 0) {
            HuPrcVSleep();
        }
        his = omOvlHisGet(0);
        omOvlHisChg(0, his->ovl, 3, his->stat);
        return;
    }
    HuAudSStreamFadeOut(lbl_1_bss_0->bgm, 0x3E8);
    lbl_1_bss_0->bgm = -1;
    lbl_1_bss_0->dirIdx = game;
    HuDataDirClose(0x980000);
    HuDataDirClose(0x270000);
    CharModelDataClose(-1);
    if ((u32)(lbl_1_bss_0->flagsB & 4) == 0) {
        HuPrcChildCreate(fn_1_2E8, 0xC8, 0x3000, 0, HuPrcCurrentGet());
    } else {
        lbl_1_bss_0->loadDone = 1;
    }
    WipeCreate(2, 6, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    HuTHPClose();
    HuPrcVSleep();
    while (lbl_1_bss_0->loadDone == 0) {
        HuPrcVSleep();
    }
    while (HuTHPProcCheck() != 0) {
        HuPrcVSleep();
    }
    GwSystem.mgNo = snd - 0x1F5;
    GWMgUnlockSet(snd);
    GwSystem.mgNo = snd - 0x1F5;
    if ((u32)(lbl_1_bss_0->flagsB & 4) != 0) {
        GwSystem.mgInstF = 1;
    } else {
        GwSystem.mgInstF = 0;
    }
    omOvlCallEx(DLL_instdll, 1, 0, 0);
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_CCE4(float *v, s32 n)
{
    v[0] += ((float)frandmod(n * 0x14) / 10.0f) - (float)n;
    v[1] += ((float)frandmod(n * 0x14) / 10.0f) - (float)n;
    v[2] += ((float)frandmod(n * 0x14) / 10.0f) - (float)n;
}

void fn_1_CE5C(void)
{
    Vec tmp;
    float ang[3];
    s32 i;

    i = 3;
    while (i-- != 0) {
        ang[i] = (float)frandmod(0x168);
    }
    while ((u32)(lbl_1_bss_0->flagsB & 0x800000) != 0) {
        i = 3;
        while (i-- != 0) {
            ang[i] += 1.0f;
            if (ang[i] >= 360.0f) {
                ang[i] -= 360.0f;
            }
            tmp = lbl_1_bss_0->seq[i].pos;
            tmp.y = tmp.y + (40.0 * sin((3.141592653589793 * ang[i]) / 180.0));
            Hu3DModelPosSetV(lbl_1_bss_0->seq[i].model, &tmp);
        }
        HuPrcVSleep();
    }
    i = 3;
    while (i-- != 0) {
        ang[i] += 1.0f;
        if (ang[i] >= 360.0f) {
            ang[i] -= 360.0f;
        }
        tmp = lbl_1_bss_0->seq[i].pos;
        tmp.y = tmp.y + (40.0 * sin((3.141592653589793 * ang[i]) / 180.0));
        lbl_1_bss_0->seq[i].pos = tmp;
    }
    HuPrcEnd();
}

void fn_1_D130(void)
{
    lbl_1_bss_0->flagsB |= 0x800000;
    HuPrcChildCreate(fn_1_CE5C, 0x63, 0x1000, 0, HuPrcCurrentGet());
}

// NONMATCHING: register/temp differences
void fn_1_112B8(void)
{
    s32 charNos[4];
    s32 order[4];
    MatchPlayer *p;
    OMOVLHIS *his;
    s32 i;

    WipeCreate(2, 6, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    i = 4;
    while (i-- != 0) {
        charNos[i] = lbl_1_bss_0->players[i].charNo;
    }
    lbl_1_bss_0->flagsB &= 0xFFF7FFFF;
    Hu3DCameraPosSetV(0x10, &lbl_1_bss_4->camPos, &lbl_1_bss_4->camUp, &lbl_1_bss_4->camTarget);
    Hu3DCameraPerspectiveSet(0x10, lbl_1_bss_4->camFov, 20.0f, 60000.0f, 1.2f);
    Hu3DModelAttrSet(lbl_1_bss_0->unk118, 1);
    Hu3DModelAttrSet(lbl_1_bss_0->posModel, 1);
    p = lbl_1_bss_0->players;
    for (i = 0; i < 4; i++, p++) {
        MATCH_POSE_A(p, 0, 0, 0x40000001);
    }
    switch (lbl_1_bss_4->mode) {
    case 0:
        fn_1_13C1C(lbl_1_bss_4->cur, lbl_1_bss_4->mode, lbl_1_bss_4->cols, lbl_1_bss_4->chars, charNos);
        break;
    case 2:
        if (lbl_1_bss_4->cur == 0) {
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
            order[3] = 3;
            fn_1_13C1C(0, lbl_1_bss_4->mode, lbl_1_bss_4->cols, order, charNos);
        } else {
            order[0] = 2;
            order[1] = 3;
            order[2] = 0;
            order[3] = 1;
            fn_1_13C1C(1, lbl_1_bss_4->mode, lbl_1_bss_4->cols, order, charNos);
        }
        break;
    case 1:
        if (lbl_1_bss_4->cur == 0) {
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
            order[3] = 3;
            fn_1_13C1C(0, lbl_1_bss_4->mode, lbl_1_bss_4->cols, order, charNos);
        } else {
            order[0] = 1;
            order[1] = 2;
            order[2] = 3;
            order[3] = 0;
            fn_1_13C1C(1, lbl_1_bss_4->mode, lbl_1_bss_4->cols, order, charNos);
        }
        break;
    }
    p = lbl_1_bss_0->players;
    for (i = 0; i < 4; i++, p++) {
        Hu3DModelAttrSet(p->model, 1);
    }
    if ((lbl_1_bss_0->flagsB & 0x20) != 0) {
        lbl_1_bss_0->flagsB &= 0xFFFFFFDF;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
    if (lbl_1_bss_0->bgm < 0) {
        lbl_1_bss_0->bgm = HuAudBGMPlay(0x48);
    }
    WipeCreate(1, 5, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    p = lbl_1_bss_0->players;
    switch (lbl_1_bss_4->mode) {
    case 0:
        for (i = 0; i < 4; i++) {
            OSReport(lbl_1_data_69E, i, lbl_1_bss_4->chars[i]);
            p = &lbl_1_bss_0->players[lbl_1_bss_4->chars[i]];
            switch (i) {
            case 0:
                MATCH_POSE(p, 3, 3);
                break;
            case 1:
                MATCH_POSE(p, 0, 0);
                break;
            case 2:
                MATCH_POSE(p, 4, 4);
                break;
            case 3:
                MATCH_POSE(p, 4, 4);
                break;
            }
        }
        break;
    case 2:
        if (lbl_1_bss_4->cur == 0) {
            MATCH_POSE(p, 3, 3);
            p++;
            MATCH_POSE(p, 3, 3);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
        } else {
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 3, 3);
            p++;
            MATCH_POSE(p, 3, 3);
            p++;
        }
        break;
    case 1:
        if (lbl_1_bss_4->cur == 0) {
            MATCH_POSE(p, 3, 3);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 4, 4);
            p++;
        } else {
            MATCH_POSE(p, 4, 4);
            p++;
            MATCH_POSE(p, 3, 3);
            p++;
            MATCH_POSE(p, 3, 3);
            p++;
            MATCH_POSE(p, 3, 3);
            p++;
        }
        break;
    }
    while ((u32)(lbl_1_bss_0->flagsB & 0x20000) == 0) {
        HuPrcVSleep();
    }
    HuPrcChildCreate(fn_1_16A48, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((u32)(lbl_1_bss_0->flagsA & 0x400) == 0) {
        HuPrcVSleep();
    }
    if ((u32)(lbl_1_bss_0->flagsB & 0x10) != 0) {
        HuAudSStreamFadeOut(lbl_1_bss_0->bgm, 0x3E8);
        lbl_1_bss_0->bgm = -1;
        WipeCreate(2, 6, 0x3C);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        fn_1_3560();
    } else {
        his = omOvlHisGet(0);
        omOvlHisChg(0, his->ovl, 3, his->stat);
    }
    lbl_1_bss_0->flagsB &= 0xFFBFFFFF;
}

void fn_1_11F2C(void)
{
    Vec sp10;
    CAMMOTIONWORK *pathp;
    int stepMax;
    float f;
    s32 i;
    s32 n;

    pathp = &lbl_1_bss_0->path[1];
    stepMax = 0x32;
    lbl_1_bss_0->pathCnt = CamMotionExPathGet(lbl_1_bss_0->camMot[1], 6, 120.0f, 0, &pathp, &stepMax);
    lbl_1_bss_0->path[0].time = 0.0f;
    *(Vec *)&lbl_1_bss_0->path[0].pos = lbl_1_bss_4->camPos;
    *(Vec *)&lbl_1_bss_0->path[0].up = lbl_1_bss_4->camUp;
    *(Vec *)&lbl_1_bss_0->path[0].target = lbl_1_bss_4->camTarget;
    lbl_1_bss_0->path[0].fov = lbl_1_bss_4->camFov;
    lbl_1_bss_0->path[1].time = 1.0f;
    lbl_1_bss_0->path[2].time = 120.0f;
    lbl_1_bss_0->pathCnt++;
    lbl_1_data_1C4[0] = lbl_1_bss_0->path[2].target.x - 9000.0f;
    lbl_1_data_1C4[1] = 18000.0f + lbl_1_bss_0->path[2].target.y;
    lbl_1_data_1C4[2] = 5000.0f + lbl_1_bss_0->path[2].target.z;
    lbl_1_data_60[2][0] = 0.5f * lbl_1_bss_0->path[2].target.x;
    lbl_1_data_60[2][1] = 0.5f * lbl_1_bss_0->path[2].target.y;
    lbl_1_data_60[2][2] = 0.5f * lbl_1_bss_0->path[2].target.z;
    HuAudFXPlay(0x49D);
    lbl_1_bss_0->flagsB &= 0xFFFFFEFF;
    HuPrcChildCreate(fn_1_1EA0, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    lbl_1_bss_0->flagsB |= 0x8000;
    HuPrcChildCreate(fn_1_6504, 0x64, 0x1500, 0, HuPrcCurrentGet());
    lbl_1_bss_0->posStart = lbl_1_bss_0->posCur;
    lbl_1_bss_0->posTarget = *(Vec *)lbl_1_data_60[2];
    lbl_1_bss_0->posFrames = 0xB4;
    lbl_1_bss_0->flagsB &= 0xFFFFFF7F;
    HuPrcChildCreate(fn_1_267C, 0x64, 0x1000, 0, HuPrcCurrentGet());
    n = 0x1E;
    while (n-- != 0) {
        HuPrcVSleep();
    }
    i = 0x1E;
    while (i-- != 0) {
        f = (float)i / 30.0f;
        Hu3DModelTPLvlSet(lbl_1_bss_0->posModel, f);
        Hu3DModelScaleSet(lbl_1_bss_0->posModel, f, f, f);
        HuPrcVSleep();
    }
    sp10.x = 600.0f;
    sp10.y = 100.0f;
    sp10.z = 14000.0f;
    Hu3D2Dto3D(&sp10, 0x10, &sp10);
    OSReport(lbl_1_data_6B1, sp10.x, sp10.y, sp10.z);
}

// NONMATCHING: very large function; register / stack allocation differs (logic follows the asm)
void fn_1_D184(void)
{
    Vec shotPos[4];
    s32 shadow[4];
    s32 tied[4];
    s8 order[4];
    s8 chosen[4];
    s32 avail[4];
    s32 opts[4];
    s32 delayArr[4];
    s32 modeArr[4];
    s32 rev[4];
    s32 stage[4];
    s32 wait[4];
    s32 vib[4];
    float spd[4];
    float fall[4];
    float ang[4];
    float yTarget[4];
    float yStart[4];
    Vec tmp;
    Vec dust;
    Vec modelPos;
    Vec shadowPos;
    Vec dummy;
    Vec camConst = { 0.0f, 50.0f, 700.0f };
    Vec lightDir = { 0.0f, 0.0f, -1.0f };
    Vec lightPos;
    Vec camPosA;
    Vec camTgtA;
    Vec dest;
    Vec *positions;
    CAMMOTIONWORK *pathp;
    CAMMOTIONWORK *last;
    MGTIMER *timer;
    MatchPlayer *p;
    int stepMax;
    s32 sfx;
    s32 rank;
    s32 tieCnt;
    s32 top;
    s32 allCom;
    s32 secondTop;
    s32 timer5C;
    s32 i;
    s32 j;
    s32 k;
    s32 mdl;
    s32 pan;
    s32 cnt;
    s32 sel;
    s32 delay;
    s32 done;
    s8 sfxPlayed;
    s32 n18;
    s32 n14;
    s32 doneAll;
    s32 doneCnt;
    s32 stage2;
    s32 stage3;
    s32 stage5;
    s32 stage6;
    s32 t2;
    s32 t5;
    s32 t50;
    s32 found;
    s32 cnt38;
    s32 tmpS32;
    s32 unused48;
    float speed;
    float f;
    float f31;
    float f2;

#ifdef TARGET_PC
    speed = 0.0f; // original leaves speed uninitialised until the stage that sets it
#endif
    lbl_1_bss_0->flagsB &= 0xFFEFFFFF;
    HuPrcVSleep();
    HuPrcVSleep();
    fn_1_64C(&rank, &tieCnt, &top);
    tieCnt = 0;
    allCom = 1;
    i = 0;
    while (i < lbl_1_bss_4->nTeams) {
        if (lbl_1_bss_4->score[i] == top) {
            tied[tieCnt] = i;
            if (GwPlayerConf[i].type == 0) {
                allCom = 0;
            }
            tieCnt++;
        }
        i++;
    }
    if (allCom != 0) {
        OSReport(lbl_1_data_61C);
    }
    i = tieCnt;
    while (i-- != 0) {
        order[i] = i;
    }
    fn_1_140(order, tieCnt);
    {
        s16 *ids;

        if (rank == 2) {
            ids = &lbl_1_bss_0->modelIds[0x3A];
        } else {
            ids = &lbl_1_bss_0->modelIds[0x3B];
        }
        for (i = 0; i < tieCnt; i++) {
            shadow[i] = ids[order[i]];
            Hu3DModelShadowSet(shadow[i]);
        }
    }
    fn_1_15C74(lbl_1_bss_0->players);
    p = lbl_1_bss_0->players;
    for (i = 0; i < 4; i++, p++) {
        CharMotionVoiceOnSet(p->charNo, lbl_1_data_0[0xA], 0);
    }
    fn_1_12AE4(2);
    while (fn_1_12B08() == 0) {
        HuPrcVSleep();
    }
    if (lbl_1_bss_0->bgm < 0) {
        lbl_1_bss_0->bgm = HuAudBGMPlay(0x23);
    }
    HuPrcChildCreate(fn_1_168A4, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    if (allCom != 0) {
        lbl_1_bss_0->syncMask = 0x100;
        HuPrcChildCreate(fn_1_9FC, 0xC8, 0x3000, 0, HuPrcCurrentGet());
    }
    while ((u32)(lbl_1_bss_0->flagsA & 0x100) == 0) {
        HuPrcVSleep();
    }
    fn_1_4B4();
    lbl_1_bss_0->flagsB &= 0xFFFFDFFF;
    HuPrcChildCreate(fn_1_3850, 0x64, 0x1000, 0, HuPrcCurrentGet());
    while ((u32)(lbl_1_bss_0->flagsB & 0x2000) == 0) {
        HuPrcVSleep();
    }
#ifdef TARGET_PC
    positions = (Vec *)lbl_1_data_3A8; // ORIGINAL BUG: positions is uninitialised when tieCnt is not 2 or 3
#endif
    switch (tieCnt) {
    case 2:
        positions = (Vec *)lbl_1_data_3A8;
        i = tieCnt;
        while (i-- != 0) {
            Hu3DModelAttrSet(lbl_1_bss_0->seq[i].model, 0x40000001);
            Hu3DModelAttrSet(lbl_1_bss_0->seq[i].model, 1);
            lbl_1_bss_0->seq[i].target2 = ((Vec *)lbl_1_data_3A8)[i];
            lbl_1_bss_0->seq[i].target = ((Vec *)lbl_1_data_3A8)[i];
            lbl_1_bss_0->seq[i].target.x += 1200.0f;
            lbl_1_bss_0->seq[i].pos = lbl_1_bss_0->seq[i].target;
            Hu3DModelRotSet(lbl_1_bss_0->seq[i].model, 0.0f, -90.0f, 0.0f);
        }
        break;
    case 3:
        positions = &((Vec *)lbl_1_data_3A8)[2];
        i = tieCnt;
        while (i-- != 0) {
            Hu3DModelAttrSet(lbl_1_bss_0->seq[i].model, 0x40000001);
            Hu3DModelAttrSet(lbl_1_bss_0->seq[i].model, 1);
            lbl_1_bss_0->seq[i].target2 = ((Vec *)lbl_1_data_3A8)[i + 2];
            lbl_1_bss_0->seq[i].target = ((Vec *)lbl_1_data_3A8)[i + 2];
            lbl_1_bss_0->seq[i].target.x += 1200.0f;
            lbl_1_bss_0->seq[i].pos = lbl_1_bss_0->seq[i].target;
            Hu3DModelRotSet(lbl_1_bss_0->seq[i].model, 0.0f, -90.0f, 0.0f);
        }
        break;
    }
    pathp = lbl_1_bss_0->path;
    stepMax = 0x32;
    lbl_1_bss_0->pathCnt = CamMotionExPathGet(lbl_1_bss_0->camMot[0], 6, 240.0f, 0, &pathp, &stepMax);
    i = lbl_1_bss_0->pathCnt;
    while (i-- != 0) {
        pathp[i].pos.y -= 100.0f;
    }
    last = &lbl_1_bss_0->path[lbl_1_bss_0->pathCnt - 1];
    lbl_1_bss_0->path[0].time = 0.0f;
    lbl_1_bss_0->path[0].fov = lbl_1_bss_4->camFov;
    *(Vec *)&lbl_1_bss_0->path[0].pos = lbl_1_bss_4->camPos;
    *(Vec *)&lbl_1_bss_0->path[0].up = lbl_1_bss_4->camUp;
    *(Vec *)&lbl_1_bss_0->path[0].target = lbl_1_bss_4->camTarget;
    lbl_1_bss_0->path[1].time = 120.0f;
    lbl_1_bss_0->path[1].fov = lbl_1_bss_4->camFov;
    *(Vec *)&lbl_1_bss_0->path[1].pos = *(Vec *)&last->pos;
    *(Vec *)&lbl_1_bss_0->path[1].up = *(Vec *)&last->up;
    *(Vec *)&lbl_1_bss_0->path[1].target = *(Vec *)&last->target;
    lbl_1_bss_0->path[1].pos.y += 350.0f;
    lbl_1_bss_0->path[1].pos.z += 250.0f;
    lbl_1_bss_0->path[1].target.y += -200.0f;
    lbl_1_bss_0->path[1].target.z += -300.0f;
    lbl_1_bss_0->pathCnt = 2;
    lbl_1_bss_0->flagsB &= 0xFFFFFEFF;
    HuPrcChildCreate(fn_1_1F58, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    i = tieCnt;
    while (i-- != 0) {
        tmp = positions[i];
        tmp.y = 1900.0f;
        mdl = lbl_1_bss_0->modelIds[i + 0x37];
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelPosSetV(mdl, &tmp);
        mdl = shadow[i];
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelPosSetV(mdl, &tmp);
    }
    timer5C = 0xF0;
    lbl_1_bss_0->flagsB |= 0x800000;
    HuPrcChildCreate(fn_1_CE5C, 0x63, 0x1000, 0, HuPrcCurrentGet());
    i = tieCnt;
    while (i-- != 0) {
        tmpS32 = frandmod(0x19) * 2;
        j = (s32)((240.0f - (float)tmpS32) - 5.0f);
        opts[i] = j; // sp180
        rev[i] = j; // sp18C
        stage[i] = (frandmod(0x19) * 2) + 0xF; // sp174
        Hu3DModelAttrReset(lbl_1_bss_0->seq[i].model, 1);
    }
    sfx = HuAudFXPlayPan(0x4FD, 0x58);
    HuAudFXVolSet(sfx, 0x6E);
    while (timer5C-- != 0) {
        i = tieCnt;
        while (i-- != 0) {
            if (opts[i] >= 0) {
                if (opts[i] >= stage[i] && (float)(opts[i] - stage[i]) < 120.0f) {
                    f = (float)(opts[i] - stage[i]) / 120.0f;
                    f = sin(3.141592653589793 * f / 2);
                    f = sin(3.141592653589793 * f / 2);
                    Hu3DModelRotSet(lbl_1_bss_0->seq[i].model, 0.0f, -90.0f * f, 0.0f);
                }
                f = 1.0f - ((float)opts[i] / (float)rev[i]);
                f = sin(3.141592653589793 * f / 2);
                f31 = sin(3.141592653589793 * f / 2);
                PSVECSubtract(&lbl_1_bss_0->seq[i].target2, &lbl_1_bss_0->seq[i].target, &tmp);
                PSVECScale(&tmp, &tmp, f31);
                PSVECAdd(&lbl_1_bss_0->seq[i].target, &tmp, &lbl_1_bss_0->seq[i].pos);
                Hu3DModelPosSetV(lbl_1_bss_0->seq[i].model, &lbl_1_bss_0->seq[i].pos);
                opts[i]--;
            }
        }
        if (tieCnt == 2) {
            HuAudFXPanning(sfx, (s32)(24.0f * (((lbl_1_bss_0->seq[0].pos.x + lbl_1_bss_0->seq[1].pos.x) / 2.0f) / 600.0f)) + 0x40);
        } else {
            HuAudFXPanning(sfx, (s32)(24.0f * (lbl_1_bss_0->seq[1].pos.x / 600.0f)) + 0x40);
        }
        if ((float)timer5C == 180.0f) {
            mdl = lbl_1_bss_0->modelIds[5];
            Hu3DMotionTimeSet(mdl, (float)(Hu3DMotionMaxTimeGet(mdl) - 0.01));
            Hu3DMotionShapeTimeSet(mdl, (float)(Hu3DMotionMaxTimeGet(mdl) - 0.01));
            Hu3DMotionOverlayTimeSet(mdl, (float)(Hu3DMotionMaxTimeGet(mdl) - 0.01));
            Hu3DMotionSpeedSet(mdl, 0.1f);
            Hu3DMotionShapeSpeedSet(mdl, 0.1f);
            Hu3DMotionOverlaySpeedSet(mdl, 0.1f);
            Hu3DModelAttrReset(mdl, 0x40000482);
            Hu3DModelAttrSet(mdl, 0x40000904);
        }
        HuPrcVSleep();
    }
    HuPrcChildCreate(fn_1_16B20, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    if (allCom != 0) {
        lbl_1_bss_0->syncMask = 0x800000;
        HuPrcChildCreate(fn_1_9FC, 0xC8, 0x3000, 0, HuPrcCurrentGet());
    }
    while ((u32)(lbl_1_bss_0->flagsA & 0x800000) == 0) {
        HuPrcVSleep();
    }
    if ((u32)(lbl_1_bss_0->flagsB & 2) != 0) {
        return;
    }
    timer = MgTimerCreate(0);
    for (k = 0; k < tieCnt; k++) {
        p = &lbl_1_bss_0->players[tied[k]];
        lbl_1_bss_0->unkE00 = p->charNo;
        j = tieCnt;
        while (j-- != 0) {
            avail[j] = j;
        }
        j = k;
        while (j-- != 0) {
            avail[(s8)chosen[j]] = -1;
        }
        cnt = 0;
        for (j = 0; j < tieCnt; j++) {
            if (avail[j] >= 0) {
                opts[cnt] = j;
                cnt++;
            }
        }
        sel = 0;
        if ((tieCnt != 2 || k != 1) && (tieCnt != 3 || k != 2)) {
            HuPrcChildCreate(fn_1_16B7C, 0x64, 0x1000, 0, HuPrcCurrentGet());
            HuPrcVSleep();
            if (GwPlayerConf[p->playerNo].type != 0) {
                lbl_1_bss_0->syncMask = 0x1000000;
                HuPrcChildCreate(fn_1_9FC, 0xC8, 0x3000, 0, HuPrcCurrentGet());
            }
            while ((u32)(lbl_1_bss_0->flagsA & 0x1000000) == 0) {
                HuPrcVSleep();
            }
            fn_1_4B4();
            MgTimerParamSet(timer, 0x12C, 0, 0);
            MgTimerModeOnSet(timer, 1);
            MgTimerRecordDispOn(timer);
            fn_1_15DB8(p, &positions[opts[sel]]);
            if (GwPlayerConf[p->playerNo].type == 0) {
                delay = 0;
                while (1) {
                    if (MgTimerDoneCheck(timer) != 0 || (HuPadBtnDown[p->vibNo] & 0x100) != 0) {
                        HuAudFXPlay(2);
                        break;
                    }
                    if (delay == 0) {
                        if ((float)HuPadStkX[p->vibNo] > 28.0f) {
                            if (sel < cnt - 1) {
                                sel++;
                                fn_1_15DB8(p, &positions[opts[sel]]);
                                delay = 0xF;
                                HuAudFXPlay(0);
                            }
                        } else if ((float)HuPadStkX[p->vibNo] < -28.0f && sel > 0) {
                            sel--;
                            fn_1_15DB8(p, &positions[opts[sel]]);
                            delay = 0xF;
                            HuAudFXPlay(0);
                        }
                    } else {
                        delay--;
                    }
                    HuPrcVSleep();
                }
            } else {
                done = 0;
                delay = 0x3C;
                while (done == 0) {
                    if (MgTimerDoneCheck(timer) != 0) {
                        HuAudFXPlay(2);
                        break;
                    }
                    if (delay == 0) {
                        tmpS32 = frandmod(frandmod(0xA) + 8);
                        switch (tmpS32) {
                        case 0:
                            HuAudFXPlay(2);
                            done = 1;
                            break;
                        case 1:
                        case 2:
                            if (sel < cnt - 1) {
                                sel++;
                                fn_1_15DB8(p, &positions[opts[sel]]);
                                HuAudFXPlay(0);
                            }
                            break;
                        case 3:
                        case 4:
                            if (sel > 0) {
                                sel--;
                                fn_1_15DB8(p, &positions[opts[sel]]);
                                HuAudFXPlay(0);
                            }
                            break;
                        }
                        delay = 0xF;
                    } else {
                        delay--;
                    }
                    HuPrcVSleep();
                }
            }
            if (MgTimerDoneCheck(timer) == 0) {
                MgTimerRecordDispOff(timer);
            }
        } else {
            MgTimerRecordDispOff(timer);
            fn_1_15DB8(p, &positions[opts[sel]]);
            HuPrcChildCreate(fn_1_16BFC, 0x64, 0x1000, 0, HuPrcCurrentGet());
            HuPrcVSleep();
            if (GwPlayerConf[p->playerNo].type != 0) {
                lbl_1_bss_0->syncMask = 0x2000000;
                HuPrcChildCreate(fn_1_9FC, 0xC8, 0x3000, 0, HuPrcCurrentGet());
            }
            while ((u32)(lbl_1_bss_0->flagsA & 0x2000000) == 0) {
                HuPrcVSleep();
            }
            HuAudFXPlay(2);
            fn_1_4B4();
        }
        fn_1_15DB8(p, NULL);
        chosen[k] = (s8)opts[sel];
        dest = positions[opts[sel]];
        fn_1_74FC(p, &dest);
        n18 = 0x1E;
        while (n18-- != 0) {
            HuPrcVSleep();
        }
    }
    for (k = 0; k < tieCnt; k++) {
        OSReport(lbl_1_data_627, order[k] + 2);
    }
    n14 = 0x3C;
    while (n14-- != 0) {
        HuPrcVSleep();
    }
    sfxPlayed = 0;
    stage3 = stage5 = stage2 = stage6 = 0;
    doneAll = 0;
    i = tieCnt;
    while (i-- != 0) {
        modeArr[i] = 0;
        delayArr[i] = 0;
        j = tieCnt;
        while (j-- != 0) {
            if ((s8)chosen[j] == i) {
                lbl_1_bss_0->seq[j].player = tied[i];
                rev[j] = i;
            }
        }
    }
    lbl_1_bss_0->flagsB &= 0xFF7FFFFF;
    HuPrcVSleep();
    while (doneAll == 0) {
        switch (stage2) {
        case 0:
            i = tieCnt;
            while (i-- != 0) {
                Hu3DMotionShiftSet(lbl_1_bss_0->seq[i].model, lbl_1_bss_0->seq[i].mot1, 0.0f, 15.0f, 0x40000001);
                yTarget[i] = 100.0f;
                yStart[i] = lbl_1_bss_0->seq[i].pos.y;
                p = &lbl_1_bss_0->players[lbl_1_bss_0->seq[i].player];
                if (p->charNo == 6) {
                    yTarget[i] += 30.0f;
                }
            }
            t2 = 0;
            stage2 = 1;
            break;
        case 1:
            f = (float)t2 / 60.0f;
            f = sin(3.141592653589793 * f / 2);
            f31 = sin(3.141592653589793 * f / 2);
            if ((float)t2 == 15.0f) {
                stage3 = 1;
            }
            if ((float)t2 == 60.0f) {
                i = tieCnt;
                while (i-- != 0) {
                    lbl_1_bss_0->seq[i].pos.y = yTarget[i];
                }
                stage2 = 2;
                t2 = 0x3C;
                HuPrcChildCreate(fn_1_16C7C, 0x64, 0x1000, 0, HuPrcCurrentGet());
                HuPrcVSleep();
                if (allCom != 0) {
                    lbl_1_bss_0->syncMask = 0x4000000;
                    HuPrcChildCreate(fn_1_9FC, 0xC8, 0x3000, 0, HuPrcCurrentGet());
                }
            } else {
                i = tieCnt;
                while (i-- != 0) {
                    lbl_1_bss_0->seq[i].pos.y = yStart[i] + (f31 * (yTarget[i] - yStart[i]));
                }
                t2++;
            }
            break;
        case 2:
            if ((u32)(lbl_1_bss_0->flagsA & 0x4000000) != 0) {
                t2--;
                if (t2 == 0) {
                    fn_1_4B4();
                    speed = 5.6666665f;
                    t2 = 0;
                    stage2 = 3;
                    stage5 = 1;
                    HuAudFXPlay(0x2C4);
                }
            }
            break;
        case 3:
            t2++;
            if ((float)t2 == 300.0f) {
                j = 4;
                while (j-- != 0) {
                    found = 0;
                    i = tieCnt;
                    while (i-- != 0) {
                        if (j == tied[i]) {
                            found = 1;
                        }
                    }
                    if (found == 0) {
                        p = &lbl_1_bss_0->players[j];
                        p->unk30 = 0.0f;
                        Hu3DModelPosSetV(p->model, (Vec *)&p->unk28);
                    }
                }
                fn_1_28BC(3, 0xA);
                stage2 = 4;
            }
            i = tieCnt;
            while (i-- != 0) {
                lbl_1_bss_0->seq[i].pos.y += speed;
            }
            lightPos = camConst;
            lightPos.y += lbl_1_bss_0->seq[0].pos.y - 100.0f;
            Hu3DGLightPosSetV(lbl_1_bss_0->light, &lightPos, &lightDir);
            break;
        case 4:
            i = tieCnt;
            while (i-- != 0) {
                lbl_1_bss_0->seq[i].pos.y += speed;
            }
            lightPos = camConst;
            lightPos.y += lbl_1_bss_0->seq[0].pos.y - 100.0f;
            Hu3DGLightPosSetV(lbl_1_bss_0->light, &lightPos, &lightDir);
            break;
        case 5:
            i = tieCnt;
            while (i-- != 0) {
                lbl_1_bss_0->seq[i].pos.y += speed;
            }
            t2--;
            if (t2 == 0) {
                stage5 = 0xB;
                i = tieCnt;
                while (i-- != 0) {
                    Hu3DModelAttrSet(lbl_1_bss_0->seq[i].model, 1);
                }
                HuAudFXStop(sfx);
            }
            break;
        }
        switch (stage3) {
        case 1:
            i = tieCnt;
            while (i-- != 0) {
                p = &lbl_1_bss_0->players[tied[i]];
                if (p->state != 9) {
                    CharMotionShiftSet(p->charNo, p->mot[9], 0.0f, 30.0f, 0x40000001);
                    p->state = 9;
                }
            }
            t50 = 0;
            stage3 = 2;
            break;
        case 2:
            f2 = (float)t50 / 30.0f;
            i = tieCnt;
            while (i-- != 0) {
                p = &lbl_1_bss_0->players[tied[i]];
                if (p->charNo == 6) {
                    p->unk2C = (float)(30.0f * f2);
                }
            }
            t50++;
            if ((float)t50 == 30.0f) {
                i = tieCnt;
                while (i-- != 0) {
                    p = &lbl_1_bss_0->players[tied[i]];
                    if (GwPlayerConf[p->playerNo].type == 0) {
                        omVibrate(p->playerNo, 0xC, 4, 2);
                    }
                }
                stage3 = 0xA;
            }
            break;
        case 10:
            cnt38 = 0;
            i = tieCnt;
            while (i-- != 0) {
                p = &lbl_1_bss_0->players[tied[i]];
                switch (stage[i]) {
                case 0:
                    p->unk2C = lbl_1_bss_0->seq[(s8)chosen[i]].pos.y - 100.0f;
                    break;
                case 1:
                    if (wait[i] < 0) {
                        p->unk2C = p->unk2C - (spd[i] / 100.0f);
                        if (spd[i] <= 8400.0f) {
                            spd[i] += 140.0f;
                        }
                        if (p->unk2C < 0.0f) {
                            stage[i] = 2;
                            p->unk2C = 0.0f;
                            if (sfxPlayed == 0) {
                                HuAudFXPlayPan(0x4FF, 0x40);
                                sfxPlayed = 1;
                            }
                            if (p->state != 7) {
                                CharMotionShiftSet(p->charNo, p->mot[7], 0.0f, 5.0f, 0x40000001);
                                p->state = 7;
                            }
                            if (GwPlayerConf[p->playerNo].type == 0) {
                                omVibrate(p->playerNo, 0x2D, 4, 2);
                            }
                        }
                    } else {
                        wait[i]--;
                    }
                    break;
                case 2:
                    if (stage[i] == 2) {
                        cnt38++;
                    }
                    break;
                }
            }
            if (cnt38 == tieCnt) {
                stage3 = 0xB;
                stage5 = 0xA;
                t5 = 0x1E;
                stage2 = 5;
                t2 = 0x5A;
            }
            break;
        }
        switch (stage5) {
        case 1:
            stage5 = 2;
            t5 = 0x14;
            break;
        case 2:
            t5--;
            if (t5 == 0) {
                stage5 = 3;
            }
            break;
        case 3:
            lbl_1_bss_0->path[0].time = 0.0f;
            lbl_1_bss_0->path[0].fov = lbl_1_bss_4->camFov;
            *(Vec *)&lbl_1_bss_0->path[0].pos = *(Vec *)&lbl_1_bss_0->path[1].pos;
            *(Vec *)&lbl_1_bss_0->path[0].up = *(Vec *)&lbl_1_bss_0->path[1].up;
            *(Vec *)&lbl_1_bss_0->path[0].target = *(Vec *)&lbl_1_bss_0->path[1].target;
            lbl_1_bss_0->path[1].time = 280.0f;
            lbl_1_bss_0->path[1].target.y = 2100.0f;
            lbl_1_bss_0->path[1].pos.y = 1600.0f;
            lbl_1_bss_0->pathCnt = 2;
            lbl_1_bss_0->flagsB &= 0xFFFFFEFF;
            HuPrcChildCreate(fn_1_1F58, 0x64, 0x1000, 0, HuPrcCurrentGet());
            HuPrcVSleep();
            stage5 = 4;
            break;
        case 10:
            camPosA = *(Vec *)&lbl_1_bss_0->path[1].pos;
            camTgtA = *(Vec *)&lbl_1_bss_0->path[1].target;
            if (t5 != 0) {
                t5--;
                fn_1_CCE4(&camPosA.x, 0x1E);
                fn_1_CCE4(&camTgtA.x, 0x1E);
            }
            Hu3DCameraPosSetV(0x10, &camPosA, (Vec *)&lbl_1_bss_0->path[1].up, &camTgtA);
            break;
        case 11:
            lbl_1_bss_0->path[0].time = 0.0f;
            lbl_1_bss_0->path[0].fov = lbl_1_bss_4->camFov;
            *(Vec *)&lbl_1_bss_0->path[0].pos = *(Vec *)&lbl_1_bss_0->path[1].pos;
            *(Vec *)&lbl_1_bss_0->path[0].up = *(Vec *)&lbl_1_bss_0->path[1].up;
            *(Vec *)&lbl_1_bss_0->path[0].target = *(Vec *)&lbl_1_bss_0->path[1].target;
            lbl_1_bss_0->path[1].time = 30.0f;
            lbl_1_bss_0->path[1].target.y = -500.0f;
            lbl_1_bss_0->path[1].pos.y = 800.0f;
            lightPos = camConst;
            Hu3DGLightPosSetV(lbl_1_bss_0->light, &lightPos, &lightDir);
            lbl_1_bss_0->pathCnt = 2;
            lbl_1_bss_0->flagsB &= 0xFFFFFEFF;
            HuPrcChildCreate(fn_1_1F58, 0x64, 0x1000, 0, HuPrcCurrentGet());
            HuPrcVSleep();
            stage5 = 0xC;
            break;
        }
        switch (stage6) {
        case 0:
            i = tieCnt;
            while (i-- != 0) {
                ang[i] = (float)frandmod(0x168);
                delayArr[i] = 0;
                stage[i] = 0;
            }
            stage6 = 1;
            unused48 = 0x14;
            break;
        case 1:
            i = tieCnt;
            while (i-- != 0) {
                if (delayArr[i] < 1) {
                    modelPos = positions[i];
                    modelPos.y = (float)(1900.0 + (40.0 * sin((3.141592653589793 * (double)ang[i]) / 180.0)));
                    shadowPos = modelPos;
                    shadowPos.y -= 40.0f;
                    shadowPos.z += 30.0f;
                    Hu3DModelPosSetV(lbl_1_bss_0->modelIds[i + 0x37], &modelPos);
                    Hu3DModelPosSetV(shadow[i], &shadowPos);
                    switch (delayArr[i]) {
                    case 0:
                        if ((100.0f + (220.0f + lbl_1_bss_0->seq[i].pos.y)) >= modelPos.y) {
                            Hu3DModelAttrReset(lbl_1_bss_0->modelIds[i + 0x37], 0x40000082);
                            delayArr[i] = -1;
                        }
                        break;
                    case -1:
                        if ((220.0f + lbl_1_bss_0->seq[i].pos.y) >= modelPos.y) {
                            p = &lbl_1_bss_0->players[lbl_1_bss_0->seq[i].player];
                            if (p->state != 0xA) {
                                CharMotionShiftSet(p->charNo, p->mot[10], 0.0f, 30.0f, 0x40000001);
                                p->state = 0xA;
                            }
                            Hu3DMotionAttrSet(p->mot[10], 1);
                            MATCH_PAN(p, 3);
                            if (GwPlayerConf[p->playerNo].type == 0) {
                                omVibrate(p->playerNo, 0x17, 4, 2);
                            }
                            stage[rev[i]] = 1;
                            wait[rev[i]] = 0x1E;
                            spd[rev[i]] = 700.0f;
                            Hu3DMotionShiftSet(lbl_1_bss_0->seq[i].model, lbl_1_bss_0->seq[i].mot0, 0.0f, 15.0f, 0x40000001);
                            f2 = 24.0f * (lbl_1_bss_0->seq[i].pos.x / 350.0f);
                            pan = (s32)(64.0f + f2);
                            OSReport(lbl_1_data_62B, pan);
                            HuAudFXPlayPan(0x4FE, (s16)pan);
                            Hu3DModelAttrReset(shadow[i], 1);
                            Hu3DModelScaleSet(shadow[i], 0.0f, 0.0f, 0.0f);
                            vib[i] = 0x14;
                            modeArr[i] = 1;
                            delayArr[i] = 1;
                            shotPos[i] = shadowPos;
                            fall[i] = -2.0f;
                        }
                        break;
                    }
                    ang[i] += 1.0f;
                }
            }
            break;
        }
        doneCnt = 0;
        i = tieCnt;
        while (i-- != 0) {
            switch (modeArr[i]) {
            case 1:
                vib[i]--;
                if (vib[i] == 0) {
                    modeArr[i] = 0xA;
                    vib[i] = 0xA;
                }
                break;
            case 10:
                f31 = sin(3.141592653589793 * ((30.0f - (float)vib[i]) / 30.0f) / 2);
                f31 = f31 * 2.0f;
                vib[i]--;
                if (vib[i] == 0) {
                    modeArr[i] = 0xB;
                    vib[i] = 5;
                }
                Hu3DModelScaleSet(shadow[i], f31, f31, f31);
                break;
            case 11:
                vib[i]--;
                if (vib[i] == 0) {
                    modeArr[i] = 0x14;
                    vib[i] = 0x14;
                }
                break;
            case 20:
                f31 = sin(3.141592653589793 * ((float)vib[i] / 30.0f) / 2);
                f31 = f31 + 1.0f;
                vib[i]--;
                if (vib[i] == 0) {
                    modeArr[i] = 0x1E;
                }
                Hu3DModelScaleSet(shadow[i], f31, f31, f31);
                break;
            }
            switch (delayArr[i]) {
            case 1:
                shotPos[i].y -= fall[i];
                if (fall[i] < 3.0f) {
                    if (shotPos[i].z < 100.0f + positions[i].z) {
                        shotPos[i].z += 1.0f;
                    }
                    fall[i] += 0.03f;
                } else {
                    fall[i] += 1.0f;
                    if (shotPos[i].z > 30.0f + positions[i].z) {
                        shotPos[i].z -= 1.0f;
                    }
                }
                if (fall[i] >= 30.0f) {
                    fall[i] = 30.0f;
                }
                p = &lbl_1_bss_0->players[lbl_1_bss_0->seq[i].player];
                if (shotPos[i].y < lbl_1_data_3E4[p->charNo]) {
                    if (GwPlayerConf[p->playerNo].type == 0) {
                        omVibrate(p->playerNo, 0x17, 4, 2);
                    }
                    pan = (s32)(64.0f + (24.0f * (shotPos[i].x / 350.0f)));
                    OSReport(lbl_1_data_641, pan);
                    HuAudFXPlayPan(0x500, (s16)pan);
                    shotPos[i].y = lbl_1_data_3E4[p->charNo];
                    fall[i] = -5.0f;
                    delayArr[i] = 2;
                    mdl = lbl_1_bss_0->modelIds[i + 0x22];
                    Hu3DModelPosSet(mdl, shotPos[i].x, 30.0f + shotPos[i].y, shotPos[i].z);
                    Hu3DModelAttrReset(mdl, 0x40000002);
                    Hu3DModelAttrReset(mdl, 1);
                }
                Hu3DModelPosSetV(shadow[i], &shotPos[i]);
                break;
            case 2:
                shotPos[i].z -= 1.6f;
                shotPos[i].y -= fall[i];
                if (fall[i] < 0.0f) {
                    fall[i] += 0.2f;
                } else {
                    fall[i] += 0.2f;
                }
                if (fall[i] >= 30.0f) {
                    fall[i] = 30.0f;
                }
                if (shotPos[i].y < 10.0f) {
                    f2 = 24.0f * (shotPos[i].x / 350.0f);
                    pan = (s32)(64.0f + f2);
                    OSReport(lbl_1_data_659, pan);
                    HuAudFXPlayVolPan(0x500, 0x64, (s16)pan);
                    shotPos[i].y = 10.0f;
                    fall[i] = -3.0f;
                    delayArr[i] = 3;
                }
                Hu3DModelPosSetV(shadow[i], &shotPos[i]);
                break;
            case 3:
                shotPos[i].z -= 1.6f;
                shotPos[i].y -= fall[i];
                if (fall[i] < 0.0f) {
                    fall[i] += 0.2f;
                } else {
                    fall[i] += 0.2f;
                }
                if (fall[i] >= 30.0f) {
                    fall[i] = 30.0f;
                }
                Hu3DModelPosSetV(shadow[i], &shotPos[i]);
                if (shotPos[i].y < 10.0f) {
                    f2 = 24.0f * (shotPos[i].x / 350.0f);
                    pan = (s32)(64.0f + f2);
                    OSReport(lbl_1_data_671, pan);
                    HuAudFXPlayVolPan(0x500, 0x50, (s16)pan);
                    shotPos[i].y = 10.0f;
                    delayArr[i] = 0xA;
                    fall[i] = 1.0f;
                    Hu3DModelPosSetV(shadow[i], &shotPos[i]);
                }
                break;
            case 10:
                shotPos[i].y -= fall[i];
                fall[i] += 0.06f;
                if (fall[i] >= 2.0f) {
                    fall[i] = 2.0f;
                }
                if (shotPos[i].y < -90.0f) {
                    dust = shotPos[i];
                    dust.y = 0.0f;
                    CharModelLandDustCreate(0, &dust);
                    shotPos[i].y = -90.0f;
                    delayArr[i] = 0xB;
                }
                Hu3DModelRotSet(shadow[i], shotPos[i].y, 0.0f, 0.0f);
                break;
            case 11:
                doneCnt++;
                break;
            }
        }
        if (doneCnt == tieCnt) {
            doneAll = 1;
        }
        i = tieCnt;
        while (i-- != 0) {
            Hu3DModelPosSetV(lbl_1_bss_0->seq[i].model, &lbl_1_bss_0->seq[i].pos);
            p = &lbl_1_bss_0->players[tied[i]];
            Hu3DModelPosSetV(p->model, (Vec *)&p->unk28);
        }
        HuPrcVSleep();
    }
    HuPrcChildCreate(fn_1_16CD8, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    if (allCom != 0) {
        lbl_1_bss_0->syncMask = 0x8000000;
        HuPrcChildCreate(fn_1_9FC, 0xC8, 0x3000, 0, HuPrcCurrentGet());
    }
    while ((u32)(lbl_1_bss_0->flagsA & 0x8000000) == 0) {
        HuPrcVSleep();
    }
    fn_1_4B4();
    i = 0x3C;
    while (i-- != 0) {
        HuPrcVSleep();
    }
    WipeCreate(2, 6, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    mdl = lbl_1_bss_0->modelIds[5];
    Hu3DMotionTimeSet(mdl, Hu3DMotionMaxTimeGet(mdl));
    Hu3DModelAttrReset(mdl, 0x40000004);
    Hu3DModelAttrReset(mdl, 0x40000002);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    fn_1_64C(&rank, &tieCnt, &top);
    if (tieCnt == 2) {
        if (rank == 2) {
            for (i = 0; i < lbl_1_bss_4->nTeams; i++) {
                if (lbl_1_bss_4->score[i] < top) {
                    lbl_1_bss_4->chars[3] = i;
                } else if (lbl_1_bss_4->score[i] > top) {
                    lbl_1_bss_4->chars[0] = i;
                }
            }
            if (order[(s8)chosen[0]] == 0) {
                lbl_1_bss_4->chars[1] = tied[0];
                lbl_1_bss_4->chars[2] = tied[1];
            } else {
                lbl_1_bss_4->chars[1] = tied[1];
                lbl_1_bss_4->chars[2] = tied[0];
            }
        } else {
            secondTop = top;
            for (i = 0; i < lbl_1_bss_4->nTeams; i++) {
                if (lbl_1_bss_4->score[i] != top) {
                    if (lbl_1_bss_4->score[i] > secondTop) {
                        if (secondTop != top) {
                            lbl_1_bss_4->chars[1] = lbl_1_bss_4->chars[0];
                        }
                        lbl_1_bss_4->chars[0] = i;
                        secondTop = lbl_1_bss_4->score[i];
                    } else {
                        lbl_1_bss_4->chars[1] = i;
                    }
                }
            }
            if (order[(s8)chosen[0]] == 0) {
                lbl_1_bss_4->chars[2] = tied[0];
                lbl_1_bss_4->chars[3] = tied[1];
            } else {
                lbl_1_bss_4->chars[2] = tied[1];
                lbl_1_bss_4->chars[3] = tied[0];
            }
        }
    } else {
        for (i = 0; i < tieCnt; i++) {
            lbl_1_bss_4->chars[order[(s8)chosen[i]] + 1] = tied[i];
        }
        for (i = 0; i < lbl_1_bss_4->nTeams; i++) {
            if (lbl_1_bss_4->score[i] > top) {
                lbl_1_bss_4->chars[0] = i;
                break;
            }
        }
    }
    for (i = 0; i < lbl_1_bss_4->nTeams; i++) {
        OSReport(lbl_1_data_689, i, lbl_1_bss_4->chars[i]);
    }
    Hu3DCameraPosSetV(0x10, &lbl_1_bss_4->camPos, &lbl_1_bss_4->camUp, &lbl_1_bss_4->camTarget);
    Hu3DCameraPerspectiveSet(0x10, lbl_1_bss_4->camFov, 20.0f, 60000.0f, 1.2f);
    p = lbl_1_bss_0->players;
    for (i = 0; i < 4; i++, p++) {
        *(Vec *)&p->unk28 = *(Vec *)lbl_1_data_30[i];
        if (p->state != 0) {
            CharMotionShiftSet(p->charNo, p->mot[0], 0.0f, 1.0f, 0x40000001);
            p->state = 0;
        }
        Hu3DModelPosSet(p->model, p->unk28, p->unk2C, p->unk30);
        CharMotionVoiceOnSet(p->charNo, lbl_1_data_0[0xA], 1);
    }
    lbl_1_bss_0->posCur = *(Vec *)lbl_1_data_60[1];
    Hu3DModelPosSet(lbl_1_bss_0->posModel, lbl_1_bss_0->posCur.x, lbl_1_bss_0->posCur.y, lbl_1_bss_0->posCur.z);
    Hu3DModelRotSet(lbl_1_bss_0->posModel, 0.0f, 45.0f, 0.0f);
    for (i = 0; i < tieCnt; i++) {
        Hu3DModelAttrSet(shadow[i], 1);
    }
    WipeCreate(1, 5, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}
