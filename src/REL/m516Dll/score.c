#include "REL/m516Dll.h"

#include "game/data.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/gamemes.h"
#include "game/mg/score.h"
#include "string.h"

typedef struct M516ScorePlayer_s {
    /* 0x0 */ s32 coin;
    /* 0x4 */ s16 winId;
    /* 0x6 */ s16 sprGrp;
    /* 0x8 */ MGSCORE *score;
} M516ScorePlayer; // size 0xC

typedef struct M516ScoreWork_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ float alpha;
    /* 0x08 */ M516ScorePlayer player[4];
} M516ScoreWork; // size 0x38

static void fn_1_7A84(OMOBJ *obj);
static void fn_1_7AC0(OMOBJ *obj);
static void fn_1_7AE8(OMOBJ *obj);
static void fn_1_7E04(OMOBJ *obj);

typedef struct M516ScorePos_s {
    float x;
    float y;
} M516ScorePos;

static M516ScorePos lbl_1_data_2C0[4] = {
    { 71.0f, 59.0f },
    { 191.0f, 59.0f },
    { 385.0f, 59.0f },
    { 505.0f, 59.0f },
};

// character face sprites, indexed by charNo
static s32 lbl_1_data_2E0[15] = {
    0x960020, 0x960021, 0x960022, 0x960023, 0x960024,
    0x960026, 0x960027, 0x960028, 0x960029, 0x96002A,
    0x96002B, 0x96002C, 0x96002D, 0x96002A, 0x96002A,
};

static OMOBJ *lbl_1_bss_48;

void fn_1_79F8(HUPROCESS *proc)
{
    OMOBJ *obj;
    M516ScoreWork *work;

    obj = omAddObjEx(proc, 60, 0, 0, -1, fn_1_7A84);
    lbl_1_bss_48 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M516ScoreWork), 0x10000000);
    obj->data = work;
    memset(work, 0, sizeof(M516ScoreWork));
}

void fn_1_7A80(void)
{
}

static void fn_1_7A84(OMOBJ *obj)
{
    fn_1_7AE8(obj);
    obj->objFunc = fn_1_7AC0;
}

static void fn_1_7AC0(OMOBJ *obj)
{
    fn_1_7E04(obj);
}

static void fn_1_7AE8(OMOBJ *obj)
{
    M516ScoreWork *work;
    ANIMDATA *crossAnim;
    ANIMDATA *faceAnim;
    ANIMDATA *numAnim;
    s32 i;
    s32 j;
    s16 grp;
    s16 win;
    MGSCORE *score;

    work = obj->data;
    crossAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x4A0012, 0x10000000, HEAP_MODEL));
    numAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x960030, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        win = MgScoreWinCreate(0x70, 0x28);
        work->player[i].winId = win;
        MgScoreWinPosSet(win, lbl_1_data_2C0[i].x, lbl_1_data_2C0[i].y);
        MgScoreWinDispSet(win, 0);
        score = MgScoreCreate(0x960031, -1, 1);
        work->player[i].score = score;
        MgScoreMaxDigitSet(score, 2);
        MgScoreDispOff(score);
        MgScorePosSet(score, 22.0f + lbl_1_data_2C0[i].x, lbl_1_data_2C0[i].y);
        MgScoreColorSet(score, 0xFF, 0xD8, 0x15);
        MgScorePriSet(score, 10);
        faceAnim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_2E0[GwPlayerConf[i].charNo], 0x10000000, HEAP_MODEL));
        grp = HuSprGrpCreate(3);
        work->player[i].sprGrp = grp;
        HuSprGrpPosSet(grp, lbl_1_data_2C0[i].x, lbl_1_data_2C0[i].y);
        HuSprGrpMemberSet(grp, 0, HuSprCreate(faceAnim, 50, 0));
        HuSprPosSet(grp, 0, -38.0f, 0.0f);
        HuSprGrpMemberSet(grp, 1, HuSprCreate(crossAnim, 50, 0));
        HuSprPosSet(grp, 1, -15.0f, 0.0f);
        HuSprGrpMemberSet(grp, 2, HuSprCreate(numAnim, 50, 0));
        HuSprPosSet(grp, 2, 4.0f, 0.0f);
        HuSprBankSet(grp, 2, 15);
        HuSprColorSet(grp, 2, 0xFF, 0xFF, 0xFF);
        for (j = 0; j < 3; j++) {
            HuSprAttrSet(grp, j, 1);
            HuSprAttrSet(grp, j, 4);
        }
    }
}

// NONMATCHING: only the .rodata pool labels differ (constants live in a shared pool in the original); code identical
static void fn_1_7E04(OMOBJ *obj)
{
    M516ScoreWork *work;
    s32 i;
    s32 j;
    MGSCORE *score;
    s16 grp;
    s32 coin;
    s16 win;

    work = obj->data;
    switch (work->state) {
        case 0:
            if (fn_1_1850() != 2U) {
                break;
            }
            work->state++;
            work->alpha = 0.0f;
            for (i = 0; i < 4; i++) {
                win = work->player[i].winId;
                MgScoreWinDispSet(win, 1);
                score = work->player[i].score;
                MgScoreDispOn(score);
                grp = work->player[i].sprGrp;
                for (j = 0; j < 3; j++) {
                    HuSprAttrReset(grp, j, 4);
                }
            }
        case 1:
            if ((work->alpha += 0.1) >= 1.0) {
                work->state++;
            }
            for (i = 0; i < 4; i++) {
                win = work->player[i].winId;
                MgScoreWinTPLvlSet(win, 0.7 * work->alpha);
                score = work->player[i].score;
                MgScoreTPLvlSet(score, work->alpha);
                grp = work->player[i].sprGrp;
                for (j = 0; j < 3; j++) {
                    HuSprTPLvlSet(grp, j, work->alpha);
                }
            }
            break;
        case 2:
            break;
    }
    for (i = 0; i < 4; i++) {
        grp = work->player[i].sprGrp;
        coin = work->player[i].coin;
        if (coin > 99) {
            coin = 99;
        }
        score = work->player[i].score;
        MgScoreValueSet(score, coin);
    }
}

void fn_1_800C(void *arg0, s32 arg1)
{
    M516ScoreWork *work = lbl_1_bss_48->data;
    s32 idx;

    if (arg0 != NULL) {
        idx = fn_1_485C(arg0);
        work->player[idx].coin += arg1;
    }
}

s32 fn_1_8088(s32 arg0)
{
    OMOBJ *obj = lbl_1_bss_48;
    M516ScoreWork *work = obj->data;

    return work->player[arg0].coin;
}
