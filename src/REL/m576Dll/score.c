#include "game/object.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/mg/score.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "string.h"

typedef struct M576ScoreEntry_s {
    /* 0x0 */ s32 value;
    /* 0x4 */ s16 winId;
    /* 0x6 */ s16 grpId;
    /* 0x8 */ MGSCORE *score;
} M576ScoreEntry; // size 0xC

typedef struct M576ScoreWork_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ float tpLvl;
    /* 0x08 */ M576ScoreEntry entry[4];
} M576ScoreWork; // size 0x38

void fn_1_EA08(HUPROCESS *arg0);
void fn_1_EA90(OMOBJ *obj);
void fn_1_ECC4(OMOBJ *obj);
void fn_1_EEC0(s32 arg0);
void fn_1_EEF8(s32 arg0);

// TODO(shared header): game/mg/score.h lacks MgScoreWin*; declared here
s16 MgScoreWinCreate(s16 w, s16 h);
void MgScoreWinPosSet(s16 win, float x, float y);
void MgScoreWinDispSet(s16 win, s32 disp);
void MgScoreWinTPLvlSet(s16 win, float tpLvl);

typedef struct M576ScorePos_s {
    float x;
    float y;
} M576ScorePos;

static M576ScorePos lbl_1_data_538[4] = { { 55.0f, 59.0f }, { 175.0f, 59.0f }, { 401.0f, 59.0f }, { 521.0f, 59.0f } };
static s32 lbl_1_data_558[0xF] = {
    0x830011, 0x830012, 0x830013, 0x830014, 0x830015, 0x830016, 0x830017, 0x830018,
    0x830019, 0x83001A, 0x83001B, 0x83001C, 0x83001D, 0x83001A, 0x83001A,
};
static OMOBJ *lbl_1_bss_470;

void fn_1_EA08(HUPROCESS *arg0)
{
    OMOBJ *obj;
    void *data;

    obj = omAddObjEx(arg0, 0x14, 0, 0, -1, fn_1_EA90);
    lbl_1_bss_470 = obj;
    data = HuMemDirectMallocNum(HEAP_HEAP, 0x38, 0x10000000);
    obj->data = data;
    memset(data, 0, 0x38);
}

void fn_1_EA90(OMOBJ *obj)
{
    s32 i;
    M576ScoreWork *work;
    s32 j;
    s16 grp;
    MGSCORE *score;
    ANIMDATA *anim;
    s16 win;

    work = obj->data;
    for (i = 0; i < 4; i++) {
        win = MgScoreWinCreate(0x50, 0x28);
        work->entry[i].winId = win;
        MgScoreWinPosSet(win, lbl_1_data_538[i].x, lbl_1_data_538[i].y);
        MgScoreWinDispSet(win, 0);
        score = MgScoreCreate(0x960031, -1, 0);
        work->entry[i].score = score;
        MgScoreMaxDigitSet(score, 1);
        MgScoreDispOff(score);
        MgScorePosSet(score, 14.0f + lbl_1_data_538[i].x, lbl_1_data_538[i].y);
        MgScoreColorSet(score, 0xFF, 0xD8, 0x15);
        anim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_558[GwPlayerConf[i].charNo], 0x10000000, HEAP_MODEL));
        grp = HuSprGrpCreate(1);
        work->entry[i].grpId = grp;
        HuSprGrpPosSet(grp, lbl_1_data_538[i].x, lbl_1_data_538[i].y);
        HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 0, 0));
        HuSprPosSet(grp, 0, -21.0f, 0.0f);
        for (j = 0; j < 1; j++) {
            HuSprAttrSet(grp, j, 1);
            HuSprAttrSet(grp, j, 4);
        }
    }
    obj->objFunc = fn_1_ECC4;
}

void fn_1_ECC4(OMOBJ *obj)
{
    M576ScoreWork *work;
    s32 i;
    s32 j;
    s16 grp;
    MGSCORE *score;
    s32 val;
    s16 win;

    work = obj->data;
    switch (work->state) {
        case 0:
            work->state++;
            work->tpLvl = 0.0f;
            for (i = 0; i < 4; i++) {
                win = work->entry[i].winId;
                MgScoreWinDispSet(win, 1);
                score = work->entry[i].score;
                MgScoreDispOn(score);
                grp = work->entry[i].grpId;
                for (j = 0; j < 1; j++) {
                    HuSprAttrReset(grp, j, 4);
                }
            }
        case 1:
            if ((work->tpLvl += 0.1) >= 1.0) {
                work->state++;
            }
            for (i = 0; i < 4; i++) {
                win = work->entry[i].winId;
                MgScoreWinTPLvlSet(win, 0.7 * work->tpLvl);
                score = work->entry[i].score;
                MgScoreTPLvlSet(score, work->tpLvl);
                grp = work->entry[i].grpId;
                for (j = 0; j < 1; j++) {
                    HuSprTPLvlSet(grp, j, work->tpLvl);
                }
            }
            break;
        case 2:
            break;
    }
    for (i = 0; i < 4; i++) {
        grp = work->entry[i].grpId;
        val = work->entry[i].value;
        if (val > 99) {
            val = 99;
        }
        score = work->entry[i].score;
        MgScoreValueSet(score, val);
    }
}

void fn_1_EEC0(s32 arg0)
{
    M576ScoreWork *work = lbl_1_bss_470->data;
    work->entry[arg0].value++;
}

void fn_1_EEF8(s32 arg0)
{
    M576ScoreWork *work = lbl_1_bss_470->data;
    work->entry[arg0].value--;
}
