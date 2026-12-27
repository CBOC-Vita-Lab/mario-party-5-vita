#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/sprite.h"
#include "string.h"

#include "REL/m574Dll.h"

// TODO(shared header): other m574Dll units
s32 fn_1_940(s32 arg0);
s32 fn_1_1F28(s32 arg0);

// Score of one side (two of them in the OMOBJ data, 0x1C bytes each)
typedef struct M574SideScore_s {
    /* 0x00 */ s32 target;
    /* 0x04 */ s32 shown;
    /* 0x08 */ s32 flashTimer;
    /* 0x0C */ s32 flashValue;
    /* 0x10 */ s16 anim[5];
    /* 0x1A */ s16 pad1A;
} M574SideScore;

// OMOBJ data of the score object (0x4C bytes)
typedef struct M574ScoreWork_s {
    /* 0x00 */ M574SideScore side[2];
    /* 0x38 */ s32 state;
    /* 0x3C */ s32 timer;
    /* 0x40 */ s32 record;
    /* 0x44 */ s16 winId;
    /* 0x46 */ s16 sprGrp;
    /* 0x48 */ MGSCORE *recordScore;
} M574ScoreWork;

void fn_1_71BC(OMOBJ *obj);
void fn_1_7200(OMOBJ *obj);
void fn_1_7238(OMOBJ *obj);
void fn_1_7328(OMOBJ *obj);
void fn_1_7468(OMOBJ *obj);
void fn_1_75EC(OMOBJ *obj);

typedef struct M574Pos2_s {
    f32 x;
    f32 y;
} M574Pos2;

M574Pos2 lbl_1_data_570 = { 288.0f, 58.0f };

// Score added for each kind of event (indexed by fn_1_77D4's second argument)
s32 lbl_1_data_578[13] = { 500, 1000, 2000, 10, 50, 100, 100, 50, 50, 100, 10, 20, 200 };

// Digit texture names: 5 digits for each of the two sides, followed by one zero word
struct {
    char name[2][5][4];
    s32 pad;
} lbl_1_data_5AC = {
    { { "0", "1", "2", "3", "4" }, { "5", "6", "7", "8", "9" } },
    0,
};

static OMOBJ *lbl_1_bss_58;

void fn_1_7130(HUPROCESS *process)
{
    OMOBJ *obj;
    void *data;

    obj = omAddObjEx(process, 0x46, 1, 0, -1, fn_1_71BC);
    lbl_1_bss_58 = obj;
    data = HuMemDirectMallocNum(HEAP_HEAP, 0x4C, 0x10000000);
    obj->data = data;
    memset(data, 0, 0x4C);
}

void fn_1_71B8(void)
{
}

void fn_1_71BC(OMOBJ *obj)
{
    fn_1_7238(obj);
    fn_1_7468(obj);
    obj->objFunc = fn_1_7200;
}

void fn_1_7200(OMOBJ *obj)
{
    fn_1_7328(obj);
    fn_1_75EC(obj);
}

void fn_1_7238(OMOBJ *obj)
{
    M574ScoreWork *work;
    void *digitData;
    s16 model;
    s32 i;
    s32 j;
    M574SideScore *side;

    work = obj->data;
    digitData = HuDataSelHeapReadNum(0x81001F, 0x10000000, HEAP_MODEL);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(0x81001E, 0x10000000, HEAP_MODEL));
    obj->mdlId[0] = model;
    Hu3DModelLayerSet(model, 4);
    for (i = 0; i < 2; i++) {
        side = &work->side[i];
        for (j = 0; j < 5; j++) {
            side->anim[j] = Hu3DAnimCreate(digitData, model, lbl_1_data_5AC.name[i][j]);
            Hu3DAnimAttrSet(side->anim[j], 1);
        }
    }
}

void fn_1_7328(OMOBJ *obj)
{
    M574ScoreWork *work;
    M574SideScore *side;
    s32 i;
    s32 j;
    s32 flash;
    s32 value;
    s32 div;

    work = obj->data;
    for (i = 0; i < 2; i++) {
        side = &work->side[i];
        if (side->flashTimer != 0) {
            side->flashTimer--;
            flash = (side->flashTimer & 0xF) < 6 ? 0 : 1;
            value = side->flashValue;
        } else {
            flash = 0;
            value = side->shown;
            value += side->target - value > 100 ? 40 : 10;
            if (value > side->target) {
                value = side->target;
            }
            side->shown = value;
        }
        if (value > 99999) {
            value = 99999;
        }
        div = 10000;
        for (j = 0; j < 5; j++) {
            Hu3DAnimBankSet(side->anim[j], (u16)(flash + (value / div) * 2));
            value %= div;
            div /= 10;
        }
    }
}

// NONMATCHING: register allocation only (win/anim swap r27/r28)
void fn_1_7468(OMOBJ *obj)
{
    M574ScoreWork *work;
    s16 win;
    s16 grp;
    MGSCORE *score;
    ANIMDATA *anim;

    work = obj->data;
    work->state = 0;
    work->record = GWMgRecordGet(9);
    win = MgScoreWinCreate(0x78, 0x28);
    work->winId = win;
    MgScoreWinPosSet(win, lbl_1_data_570.x, lbl_1_data_570.y);
    score = MgScoreCreate(0x960030, -1, 1);
    work->recordScore = score;
    MgScoreMaxDigitSet(score, 5);
    MgScorePosSet(score, lbl_1_data_570.x - 22.0f, lbl_1_data_570.y);
    MgScoreColorSet(score, 0x42, 0xFF, 0x7A);
    MgScoreValueSet(score, work->record);
    grp = HuSprGrpCreate(1);
    work->sprGrp = grp;
    HuSprGrpPosSet(grp, lbl_1_data_570.x, lbl_1_data_570.y);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x960045, 0x10000000, HEAP_MODEL));
    HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 0x32, 0));
    HuSprPosSet(grp, 0, -42.0f, 0.0f);
}

void fn_1_75EC(OMOBJ *obj)
{
    M574ScoreWork *work;
    f32 scale;

    work = obj->data;
    scale = 1.0f;
    switch (work->state) {
        case 0:
            break;
        case 1:
            if (MgSeqModeGet() == 7) {
                work->state++;
            }
            break;
        case 2:
            if (MgSeqFrameNoGet() >= 0x5A) {
                work->state++;
                work->timer = 0;
                MgScoreValueSet(work->recordScore, work->record);
            }
            break;
        case 3:
            scale = 1.0 + 0.02 * (f32)++work->timer;
            if (work->timer >= 10) {
                work->state++;
                work->timer = 0;
            }
            break;
        case 4:
            scale = 1.2 - 0.04 * (f32)++work->timer;
            if (work->timer >= 5) {
                work->state--;
                work->timer = 0;
            }
            break;
    }
    if (work->state != 0) {
        MgScoreDigitScaleSet(work->recordScore, scale, scale);
        HuSprScaleSet(work->sprGrp, 0, scale, scale);
    }
}

void fn_1_77D4(s32 side, s32 kind)
{
    M574ScoreWork *work;
    s32 *target;
    s32 value;

    if (MgSeqModeGet() == 5) {
        work = lbl_1_bss_58->data;
        target = &work->side[side].target;
        value = lbl_1_data_578[kind];
        value += *target;
        if (value > 99999) {
            value = 99999;
        }
        *target = value;
    }
}

void fn_1_7874(s32 side, s32 kind)
{
    M574ScoreWork *work;
    M574ScoreWork *work2;
    M574SideScore *s;
    s32 *target;
    s32 value;

    if (MgSeqModeGet() == 5) {
        work = lbl_1_bss_58->data;
        s = &work->side[side];
        s->flashValue = lbl_1_data_578[kind];
        s->flashTimer = 0x3C;
        if (MgSeqModeGet() == 5) {
            work2 = lbl_1_bss_58->data;
            target = &work2->side[side].target;
            value = lbl_1_data_578[kind];
        value += *target;
            if (value > 99999) {
                value = 99999;
            }
            *target = value;
        }
    }
}

s32 fn_1_7948(s32 side)
{
    OMOBJ *obj = lbl_1_bss_58;
    M574ScoreWork *work = obj->data;

    return work->side[side].target;
}

s32 fn_1_797C(void)
{
    M574ScoreWork *work;
    s32 best;
    s32 i;

    work = lbl_1_bss_58->data;
    best = 0;
    for (i = 0; i < 2; i++) {
        if (fn_1_940(i) != -1 && fn_1_1F28(i) != 0 && work->side[i].target > best) {
            best = work->side[i].target;
        }
    }
    if (best > work->record) {
        MgSeqRecordSet(best);
        GWMgRecordSet(9, best);
        work->record = best;
        work->state = 1;
        return 1;
    }
    return 0;
}
