#include "game/data.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/mg/score.h"
#include "string.h"

#include "REL/m503Dll.h"

typedef struct M503ScoreEntry_s {
    s32 score; //0x00
    s16 winId; //0x04
    s16 sprGrp; //0x06
    MGSCORE *mgScore; //0x08
} M503_SCORE_ENTRY;

typedef struct M503ScoreWork_s {
    s32 mode; //0x00
    float time; //0x04
    M503_SCORE_ENTRY entry[4]; //0x08
} M503_SCORE_WORK;

void fn_1_D240(OMOBJ *obj);
void fn_1_D27C(OMOBJ *obj);
void fn_1_D2A4(OMOBJ *obj);
void fn_1_D4CC(OMOBJ *obj);

static HuVec2f lbl_1_data_640[4] = {
    { 55.0f, 59.0f },
    { 175.0f, 59.0f },
    { 401.0f, 59.0f },
    { 521.0f, 59.0f },
};

static s32 lbl_1_data_660[15] = {
    0x960020, 0x960021, 0x960022, 0x960023, 0x960024, 0x960026, 0x960027, 0x960028,
    0x960029, 0x96002A, 0x96002B, 0x96002C, 0x96002D, 0x96002A, 0x96002A,
};

static OMOBJ *lbl_1_bss_C8;

void fn_1_D1B4(HUPROCESS *volatile process)
{
    OMOBJ *obj;
    void *data;

    obj = omAddObjEx(process, 0x50, 0, 0, -1, fn_1_D240);
    lbl_1_bss_C8 = obj;
    data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M503_SCORE_WORK), HU_MEMNUM_OVL);
    obj->data = data;
    memset(data, 0, sizeof(M503_SCORE_WORK));
}

void fn_1_D23C(void)
{
}

void fn_1_D240(OMOBJ *obj)
{
    fn_1_D2A4(obj);
    obj->objFunc = fn_1_D27C;
}

void fn_1_D27C(OMOBJ *obj)
{
    fn_1_D4CC(obj);
}

void fn_1_D2A4(OMOBJ *obj)
{
    int i;
    M503_SCORE_WORK *work = obj->data;
    HUSPRGRPID grp;
    int j;
    MGSCORE *score;
    s16 win;
    ANIMDATA *anim;

    for (i = 0; i < 4; i++) {
        win = MgScoreWinCreate(0x50, 0x28);
        work->entry[i].winId = win;
        MgScoreWinPosSet(win, lbl_1_data_640[i].x, lbl_1_data_640[i].y);
        MgScoreWinDispSet(win, 0);
        score = MgScoreCreate(0x960031, -1, 1);
        work->entry[i].mgScore = score;
        MgScoreMaxDigitSet(score, 2);
        MgScoreDispOff(score);
        MgScorePosSet(score, 3.0f + lbl_1_data_640[i].x, lbl_1_data_640[i].y);
        MgScoreColorSet(score, 0xFF, 0xD8, 0x15);
        anim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_660[GwPlayerConf[i].charNo], HU_MEMNUM_OVL, HEAP_MODEL));
        grp = HuSprGrpCreate(1);
        work->entry[i].sprGrp = grp;
        HuSprGrpPosSet(grp, lbl_1_data_640[i].x, lbl_1_data_640[i].y);
        HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 0x32, 0));
        HuSprPosSet(grp, 0, -21.0f, 0.0f);
        for (j = 0; j < 1; j++) {
            HuSprAttrSet(grp, j, HUSPR_ATTR_NOANIM);
            HuSprAttrSet(grp, j, HUSPR_ATTR_DISPOFF);
        }
    }
}

void fn_1_D4CC(OMOBJ *obj)
{
    M503_SCORE_WORK *work = obj->data;
    int i;
    int j;
    MGSCORE *score;
    HUSPRGRPID grp;
    int value;
    s16 win;

    switch (work->mode) {
        case 0:
            if (fn_1_1AE0() != 2) {
                break;
            }
            work->mode++;
            work->time = 0.0f;
            for (i = 0; i < 4; i++) {
                win = work->entry[i].winId;
                MgScoreWinDispSet(win, 1);
                score = work->entry[i].mgScore;
                MgScoreDispOn(score);
                grp = work->entry[i].sprGrp;
                for (j = 0; j < 1; j++) {
                    HuSprAttrReset(grp, j, HUSPR_ATTR_DISPOFF);
                }
            }
            // original falls through into case 1 on the same frame
        case 1:
            if ((work->time += 0.1) >= 1.0) {
                work->mode++;
            }
            for (i = 0; i < 4; i++) {
                win = work->entry[i].winId;
                MgScoreWinTPLvlSet(win, 0.7 * work->time);
                score = work->entry[i].mgScore;
                MgScoreTPLvlSet(score, work->time);
                grp = work->entry[i].sprGrp;
                for (j = 0; j < 1; j++) {
                    HuSprTPLvlSet(grp, j, work->time);
                }
            }
            break;
        case 2:
            break;
    }
    for (i = 0; i < 4; i++) {
        grp = work->entry[i].sprGrp;
        value = work->entry[i].score;
        if (value > 99) {
            value = 99;
        }
        score = work->entry[i].mgScore;
        MgScoreValueSet(score, value);
    }
}

void fn_1_D6D4(s32 player, s32 add)
{
    M503_SCORE_WORK *work = lbl_1_bss_C8->data;

    work->entry[player].score += add;
    if (add == 1) {
        fn_1_2260(0x640, lbl_1_data_640[player].x);
    } else {
        fn_1_2260(0x644, lbl_1_data_640[player].x);
    }
}

s32 fn_1_D778(s32 player)
{
    OMOBJ *obj = lbl_1_bss_C8;
    M503_SCORE_WORK *work = obj->data;

    return work->entry[player].score;
}
