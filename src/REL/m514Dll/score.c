#include "game/audio.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "string.h"

#include "REL/m514Dll.h"

// Per-player score display (Work + 0xC, 4 of them)
typedef struct M514ScorePlayer_s {
    /* 0x00 */ s32 score;
    /* 0x04 */ s32 rank;
    /* 0x08 */ HUSPRGRPID win;
    /* 0x0A */ HUSPRGRPID grp;
    /* 0x0C */ MGSCORE *digitHi;
    /* 0x10 */ MGSCORE *digitLo;
    /* 0x14 */ HuVec2f pos;
    /* 0x1C */ HuVec2f target;
} M514ScorePlayer; // size 0x24

typedef struct M514ScoreWork_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ float alpha;
    /* 0x0C */ M514ScorePlayer player[4];
    /* 0x9C */ s32 recState;
    /* 0xA0 */ s32 recTimer;
    /* 0xA4 */ s32 record;
    /* 0xA8 */ s32 recordDisp;
    /* 0xAC */ HUSPRGRPID recWin;
    /* 0xAE */ HUSPRGRPID recGrp;
    /* 0xB0 */ MGSCORE *recDigitHi;
    /* 0xB4 */ MGSCORE *recDigitLo;
} M514ScoreWork; // size 0xB8

void fn_1_8304(OMOBJ *obj);
void fn_1_835C(OMOBJ *obj);
void fn_1_83A8(OMOBJ *obj);
void fn_1_879C(OMOBJ *obj);
void fn_1_8C7C(OMOBJ *obj);
void fn_1_8D58(OMOBJ *obj);
void fn_1_900C(OMOBJ *obj);
void fn_1_9258(OMOBJ *obj);
void fn_1_9300(s16 grp, s16 pri);

HuVec2f lbl_1_data_4F8 = { 288.0f, 58.0f };
s32 lbl_1_data_500[15] = {
    0x960020, 0x960021, 0x960022, 0x960023, 0x960024, 0x960026, 0x960027, 0x960028,
    0x960029, 0x96002A, 0x96002B, 0x96002C, 0x96002D, 0x96002A, 0x96002A,
};
HuVec2f lbl_1_data_53C[4] = {
    { 102.0f, 58.0f },
    { 102.0f, 108.0f },
    { 102.0f, 158.0f },
    { 102.0f, 208.0f },
};

OMOBJ *lbl_1_bss_220;

void fn_1_8268(HUPROCESS *process)
{
    OMOBJ *obj;
    M514ScoreWork *work;

    obj = omAddObjEx(process, 0x46, 0, 0, -1, fn_1_8304);
    lbl_1_bss_220 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M514ScoreWork), 0x10000000);
    obj->data = work;
    memset(work, 0, sizeof(M514ScoreWork));
    work->record = work->recordDisp = GWMgRecordGet(5);
}

void fn_1_8300(void)
{
}

void fn_1_8304(OMOBJ *obj)
{
    fn_1_83A8(obj);
    if (_CheckFlag(0x30002) == 0) {
        fn_1_8D58(obj);
    }
    obj->objFunc = fn_1_835C;
}

void fn_1_835C(OMOBJ *obj)
{
    fn_1_879C(obj);
    if (_CheckFlag(0x30002) == 0) {
        fn_1_900C(obj);
    }
}

void fn_1_83A8(OMOBJ *obj)
{
    M514ScoreWork *work;
    s32 i;
    s32 j;
    HUSPRGRPID win;
    HUSPRGRPID grp;
    MGSCORE *score;
    ANIMDATA *anim0;
    ANIMDATA *anim1;

    work = obj->data;
    for (i = 0; i < 4; i++) {
        work->player[i].rank = i;
        work->player[i].pos = lbl_1_data_53C[i];
        work->player[i].target = lbl_1_data_53C[i];
        win = MgScoreWinCreate(0xB0, 0x28);
        work->player[i].win = win;
        MgScoreWinPosSet(win, lbl_1_data_53C[i].x, lbl_1_data_53C[i].y);
        MgScoreWinDispSet(win, 0);
        score = MgScoreCreate(0x960030, -1, 0);
        work->player[i].digitHi = score;
        MgScoreMaxDigitSet(score, 3);
        MgScoreDispOff(score);
        MgScorePosSet(score, -48.0f + lbl_1_data_53C[i].x, lbl_1_data_53C[i].y);
        MgScoreColorSet(score, 0xFF, 0xD8, 0x15);
        score = MgScoreCreate(0x960030, -1, 1);
        work->player[i].digitLo = score;
        MgScoreMaxDigitSet(score, 2);
        MgScoreDispOff(score);
        MgScorePosSet(score, 10.0f + lbl_1_data_53C[i].x, lbl_1_data_53C[i].y);
        MgScoreColorSet(score, 0xFF, 0xD8, 0x15);
        anim0 = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_500[GwPlayerConf[i].charNo], 0x10000000, HEAP_MODEL));
        anim1 = HuSprAnimRead(HuDataSelHeapReadNum(0x480022, 0x10000000, HEAP_MODEL));
        grp = HuSprGrpCreate(3);
        work->player[i].grp = grp;
        HuSprGrpPosSet(grp, lbl_1_data_53C[i].x, lbl_1_data_53C[i].y);
        HuSprGrpMemberSet(grp, 0, HuSprCreate(anim0, 0x32, 0));
        HuSprPosSet(grp, 0, -70.0f, 0.0f);
        HuSprGrpMemberSet(grp, 1, HuSprCreate(score->digitAnim, 0x32, 0xC));
        HuSprPosSet(grp, 1, 0.0f, 0.0f);
        HuSprColorSet(grp, 1, 0xFF, 0xD8, 0x15);
        HuSprGrpMemberSet(grp, 2, HuSprCreate(anim1, 0x32, 2));
        HuSprPosSet(grp, 2, 60.0f, 0.0f);
        HuSprColorSet(grp, 2, 0xFF, 0xD8, 0x15);
        for (j = 0; j < 3; j++) {
            HuSprAttrSet(grp, j, 1);
            HuSprAttrSet(grp, j, 4);
        }
    }
    fn_1_8C7C(obj);
}

void fn_1_879C(OMOBJ *obj)
{
    M514ScoreWork *work;
    s32 i;
    s32 j;
    HUSPRGRPID grp;
    s32 value;
    float x;
    float y;

    work = obj->data;
    switch (work->state) {
        case 0:
            if (MgSeqModeGet() == 5) {
                work->state++;
                work->alpha = 0.0f;
                for (i = 0; i < 4; i++) {
                    MgScoreWinDispSet(work->player[i].win, 1);
                    MgScoreDispOn(work->player[i].digitHi);
                    MgScoreDispOn(work->player[i].digitLo);
                    grp = work->player[i].grp;
                    for (j = 0; j < 3; j++) {
                        HuSprAttrReset(grp, j, 4);
                    }
                }
        case 1:
                if ((work->alpha += 0.1) >= 1.0) {
                    work->alpha = 1.0f;
                    work->state++;
                }
                for (i = 0; i < 4; i++) {
                    MgScoreWinTPLvlSet(work->player[i].win, 0.7 * work->alpha);
                    MgScoreTPLvlSet(work->player[i].digitHi, work->alpha);
                    MgScoreTPLvlSet(work->player[i].digitLo, work->alpha);
                    grp = work->player[i].grp;
                    for (j = 0; j < 3; j++) {
                        HuSprTPLvlSet(grp, j, work->alpha);
                    }
                }
            }
            break;
        case 2:
            break;
    }
    for (i = 0; i < 4; i++) {
        grp = work->player[i].grp;
        value = work->player[i].score / 100;
        if (value > 999) {
            value = 999;
        }
        MgScoreValueSet(work->player[i].digitHi, value);
        value = work->player[i].score % 100;
        MgScoreValueSet(work->player[i].digitLo, value);
        work->player[i].pos.x += 0.2 * (work->player[i].target.x - work->player[i].pos.x);
        work->player[i].pos.y += 0.2 * (work->player[i].target.y - work->player[i].pos.y);
        x = work->player[i].pos.x;
        y = work->player[i].pos.y;
        MgScoreWinPosSet(work->player[i].win, x, y);
        MgScorePosSet(work->player[i].digitHi, -48.0f + x, y);
        MgScorePosSet(work->player[i].digitLo, 10.0f + x, y);
        HuSprGrpPosSet(work->player[i].grp, x, y);
    }
}

void fn_1_8B54(OMOBJ *obj)
{
    M514ScoreWork *work;
    s32 i;
    s32 j;
    s32 a;
    s32 b;
    s32 tmp;
    s32 order[4];

    work = obj->data;
    for (i = 0; i < 4; i++) {
        work->player[i].rank = i;
        order[i] = i;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            a = order[j];
            b = order[j + 1];
            if (work->player[a].score < work->player[b].score) {
                tmp = work->player[a].rank;
                work->player[a].rank = work->player[b].rank;
                work->player[b].rank = tmp;
                tmp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = tmp;
            }
        }
    }
}

void fn_1_8C7C(OMOBJ *obj)
{
    M514ScoreWork *work;
    s32 i;
    s16 pri;
    HUSPRGRPID grp;

    work = obj->data;
    for (i = 0; i < 4; i++) {
        pri = work->player[i].rank * 2 + 0x32;
        fn_1_9300(work->player[i].win, pri + 1);
        MgScorePriSet(work->player[i].digitHi, pri);
        MgScorePriSet(work->player[i].digitLo, pri);
        grp = work->player[i].grp;
        HuSprPriSet(grp, 0, pri);
        HuSprPriSet(grp, 1, pri);
        HuSprPriSet(grp, 2, pri);
    }
}

// NONMATCHING: register allocation of the locals (work/score/grp/win numbering differs)
void fn_1_8D58(OMOBJ *obj)
{
    M514ScoreWork *work;
    ANIMDATA *anim1;
    HUSPRGRPID grp;
    ANIMDATA *anim0;
    MGSCORE *score;
    HUSPRGRPID win;

    work = obj->data;
    work->recState = 0;
    win = MgScoreWinCreate(0xB0, 0x28);
    work->recWin = win;
    MgScoreWinPosSet(win, lbl_1_data_4F8.x, lbl_1_data_4F8.y);
    score = MgScoreCreate(0x960030, -1, 0);
    work->recDigitHi = score;
    MgScoreMaxDigitSet(score, 3);
    MgScorePosSet(score, -48.0f + lbl_1_data_4F8.x, lbl_1_data_4F8.y);
    MgScoreColorSet(score, 0x42, 0xFF, 0x7A);
    score = MgScoreCreate(0x960030, -1, 1);
    work->recDigitLo = score;
    MgScoreMaxDigitSet(score, 2);
    MgScorePosSet(score, 10.0f + lbl_1_data_4F8.x, lbl_1_data_4F8.y);
    MgScoreColorSet(score, 0x42, 0xFF, 0x7A);
    grp = HuSprGrpCreate(3);
    work->recGrp = grp;
    HuSprGrpPosSet(grp, lbl_1_data_4F8.x, lbl_1_data_4F8.y);
    anim0 = HuSprAnimRead(HuDataSelHeapReadNum(0x960045, 0x10000000, HEAP_MODEL));
    HuSprGrpMemberSet(grp, 0, HuSprCreate(anim0, 0x32, 0));
    HuSprPosSet(grp, 0, -70.0f, 0.0f);
    HuSprGrpMemberSet(grp, 1, HuSprCreate(score->digitAnim, 0x32, 0xC));
    HuSprPosSet(grp, 1, 0.0f, 0.0f);
    HuSprColorSet(grp, 1, 0x42, 0xFF, 0x7A);
    anim1 = HuSprAnimRead(HuDataSelHeapReadNum(0x480022, 0x10000000, HEAP_MODEL));
    HuSprGrpMemberSet(grp, 2, HuSprCreate(anim1, 0x32, 2));
    HuSprPosSet(grp, 2, 60.0f, 0.0f);
    HuSprColorSet(grp, 2, 0x42, 0xFF, 0x7A);
    fn_1_9258(obj);
}

void fn_1_900C(OMOBJ *obj)
{
    M514ScoreWork *work;
    float scale;

    work = obj->data;
    scale = 1.0f;
    switch (work->recState) {
        case 0:
            break;
        case 1:
            if (MgSeqModeGet() == 7) {
                work->recState++;
            }
            break;
        case 2:
            if (MgSeqFrameNoGet() >= 0x5A) {
                work->recState++;
                work->recTimer = 0;
                fn_1_9258(obj);
            }
            break;
        case 3:
            scale = 1.0 + 0.02 * (float)++work->recTimer;
            if (work->recTimer >= 10) {
                work->recState++;
                work->recTimer = 0;
            }
            break;
        case 4:
            scale = 1.2 - 0.04 * (float)++work->recTimer;
            if (work->recTimer >= 5) {
                work->recState--;
                work->recTimer = 0;
            }
            break;
    }
    if (work->recState != 0) {
        MgScoreDigitScaleSet(work->recDigitHi, scale, scale);
        MgScoreDigitScaleSet(work->recDigitLo, scale, scale);
        HuSprScaleSet(work->recGrp, 0, scale, scale);
        HuSprScaleSet(work->recGrp, 1, scale, scale);
        HuSprScaleSet(work->recGrp, 2, 1.0 + 0.5 * (scale - 1.0), scale);
    }
}

void fn_1_9258(OMOBJ *obj)
{
    M514ScoreWork *work;
    s32 value;

    work = obj->data;
    value = work->record / 100;
    if (value > 999) {
        value = 999;
    }
    MgScoreValueSet(work->recDigitHi, value);
    value = work->record % 100;
    MgScoreValueSet(work->recDigitLo, value);
    work->recordDisp = work->record;
}

void fn_1_9300(s16 grp, s16 pri)
{
    HuSprPriSet(grp, 0, pri);
}

void fn_1_9334(void)
{
    OMOBJ *obj;
    M514ScoreWork *work;
    s32 i;

    obj = lbl_1_bss_220;
    work = obj->data;
    fn_1_8B54(obj);
    fn_1_8C7C(obj);
    for (i = 0; i < 4; i++) {
        work->player[i].target = lbl_1_data_53C[work->player[i].rank];
    }
}

void fn_1_9570(s32 playerNo, float value)
{
    M514ScoreWork *work;

    work = lbl_1_bss_220->data;
    work->player[playerNo].score = 3.0f * value;
}

s32 fn_1_95BC(s32 playerNo)
{
    OMOBJ *obj;
    M514ScoreWork *work;

    obj = lbl_1_bss_220;
    work = obj->data;
    return work->player[playerNo].score;
}

float fn_1_95F4(s32 playerNo)
{
    OMOBJ *obj;
    M514ScoreWork *work;
    float pos;

    obj = lbl_1_bss_220;
    work = obj->data;
    pos = -2500.0 + work->player[playerNo].score / 3.0f;
    return pos;
}

float fn_1_9688(void)
{
    OMOBJ *obj;
    M514ScoreWork *work;
    s32 maxScore;
    s32 maxNo;
    s32 i;
    float posMax;
    float posAvg;

    obj = lbl_1_bss_220;
    work = obj->data;
    maxScore = 0;
    maxNo = 0;
    for (i = 0; i < 4; i++) {
        if (maxScore < work->player[i].score) {
            maxScore = work->player[i].score;
            maxNo = i;
        }
    }
    posMax = fn_1_4238(maxNo);
    posAvg = -2500.0 + maxScore / 3.0f;
    return posMax + 0.5 * (posAvg - posMax);
}

float fn_1_9794(void)
{
    OMOBJ *obj;
    M514ScoreWork *work;
    float pos;

    obj = lbl_1_bss_220;
    work = obj->data;
    pos = -2500.0 + work->recordDisp / 3.0f;
    return pos;
}

s32 fn_1_9820(void)
{
    M514ScoreWork *work;
    s32 best;
    s32 i;

    work = lbl_1_bss_220->data;
    best = 0;
    for (i = 0; i < 4; i++) {
        if (fn_1_1704(i) != -1 && fn_1_41C4(i) != 0 && work->player[i].score > best) {
            best = work->player[i].score;
        }
    }
    if (best > work->record) {
        MgSeqRecordSet(best);
        GWMgRecordSet(5, best);
        work->record = best;
        work->recState = 1;
        return 1;
    }
    return 0;
}

void fn_1_98F4(void)
{
    M514ScoreWork *work;
    s32 i;

    work = lbl_1_bss_220->data;
    for (i = 0; i < 4; i++) {
        GWMgScoreSet(i, work->player[i].score);
    }
}
