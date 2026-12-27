#ifdef TARGET_PC
#include "port/widescreen.h"
#include "port/ws_overrides.h"
#endif
// NOTE: math.h is deliberately not pulled in (inline sqrtf adds weak rodata); sin/cos declared by hand.
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double asin(double x);
double fmod(double x, double y);

#include "REL/mgmatchDll.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/hsfex.h"
#include "game/process.h"
#include "game/sprite.h"
#include "dolphin.h"

void fn_1_12404(s16 mode, s16 count, MatchPlayer *players, s8 *scores, s16 *models);
void fn_1_12934(void);
void fn_1_12AE4(s32 state);
s32 fn_1_12B08(void);
s32 fn_1_12B4C(void);
void fn_1_12B60(void);
void fn_1_138B8(Vec *outPos, Vec *outScale, s32 slot, s32 col, s32 mode, float div, float z);
void fn_1_13C1C(s16 flag, s32 mode, s32 count, s32 *chars, s32 *scores);
void fn_1_14350(void);
void fn_1_15460(s16 layerNo);
void fn_1_15690(s32 type, s32 *chars, s32 *scores);
void fn_1_15BC8(void);
void fn_1_15C74(MatchPlayer *players);
void fn_1_15DB8(MatchPlayer *players, Vec *pos);

typedef struct { float x, y; } Vec2f;
typedef struct { Vec2f pos; float pad; } ScoreFbPos;
typedef struct { s16 grp; u8 pad[10]; } ScoreFace;

typedef struct ScoreWork_s {
    /* 0x00 */ s16 grpId;
    /* 0x04 */ Vec2f pos;
    /* 0x0C */ s32 cnt[4];
    /* 0x1C */ struct {
        s16 model;
        Vec pos;
    } models[2];
    /* 0x3C */ s8 cols;
    /* 0x3D */ s8 rows;
    /* 0x3E */ s8 state;
    /* 0x3F */ s8 step;
    /* 0x40 */ s8 type;
    /* 0x41 */ s8 flag;
    /* 0x44 */ s16 *modelIds;
} ScoreWork;

typedef struct ScoreDisp_s {
    /* 0x00 */ s16 grp[3];
    /* 0x06 */ s8 init;
    /* 0x08 */ s32 unk8[4];
    /* 0x18 */ s16 model[4];
    /* 0x20 */ s16 unk20[4];
    /* 0x28 */ s16 state;
    /* 0x2A */ s16 timer;
    /* 0x2C */ s16 mode;
    /* 0x2E */ s16 flag;
    /* 0x30 */ s16 cur;
    /* 0x34 */ float unk34;
    /* 0x38 */ float unk38;
    /* 0x3C */ ANIMDATA *anim[4];
} ScoreDisp;

float lbl_1_data_6C8[3][4][2] = {
    {
        { -138.0f, -39.0f },
        { -138.0f, 3.0f },
        { -138.0f, 45.0f },
        { -138.0f, 87.0f }
    },
    {
        { -96.0f, -39.0f },
        { -96.0f, 3.0f },
        { -96.0f, 45.0f },
        { -96.0f, 87.0f }
    },
    {
        { -54.0f, -39.0f },
        { -54.0f, 3.0f },
        { -54.0f, 45.0f },
        { -54.0f, 87.0f }
    }
};

float lbl_1_data_728[3][8][2] = {
    {
        { -96.0f, -39.0f },
        { -96.0f, 3.0f },
        { -96.0f, 45.0f },
        { -96.0f, 87.0f },
        { -96.0f, -18.0f },
        { -96.0f, 66.0f },
        { -96.0f, -39.0f },
        { -96.0f, 45.0f }
    },
    {
        { -54.0f, -39.0f },
        { -54.0f, 3.0f },
        { -54.0f, 45.0f },
        { -54.0f, 87.0f },
        { -54.0f, -18.0f },
        { -54.0f, 66.0f },
        { -54.0f, -39.0f },
        { -54.0f, 45.0f }
    },
    {
        { -12.0f, -39.0f },
        { -12.0f, 3.0f },
        { -12.0f, 45.0f },
        { -12.0f, 87.0f },
        { -12.0f, -18.0f },
        { -12.0f, 66.0f },
        { -12.0f, -39.0f },
        { -12.0f, 45.0f }
    }
};

s32 lbl_1_data_7E8[10] = { 0x980040, 0x980041, 0x980042, 0x980043, 0x980044, 0x980045, 0x980046, 0x980047, 0x980048, 0x980049 };

s32 lbl_1_data_810[3][3] = {
    { 0x980020, 0x980021, 0x980022 },
    { 0x980023, 0x980024, 0x980025 },
    { 0x980026, 0x980027, 0x980028 }
};

float lbl_1_data_834[4] = { 288.0f, 600.0f, 288.0f, 150.0f };

float lbl_1_data_844[3][2][2][3] = {
    {
        { { -600.0f, -630.0f, -500.0f }, { -665.0f, 800.0f, -500.0f } },
        { { 600.0f, -630.0f, -500.0f }, { 665.0f, 800.0f, -500.0f } }
    },
    {
        { { -478.0f, -630.0f, -500.0f }, { -528.8f, 800.0f, -500.0f } },
        { { 478.0f, -630.0f, -500.0f }, { 528.8f, 800.0f, -500.0f } }
    },
    {
        { { -356.1f, -630.0f, -500.0f }, { -400.0f, 800.0f, -500.0f } },
        { { 356.1f, -630.0f, -500.0f }, { 400.0f, 800.0f, -500.0f } }
    }
};

s32 lbl_1_data_8D4[3][2][3] = {
    {
        { 0x980029, 0x98002A, 0x98002B },
        { 0, 0, 0 }
    },
    {
        { 0x98002C, 0x98002E, 0x980030 },
        { 0x98002D, 0x98002F, 0x980031 }
    },
    {
        { 0x980032, 0x980034, 0x980036 },
        { 0x980033, 0x980035, 0x980037 }
    }
};

float lbl_1_data_91C[3][10][2] = {
    {
        { -96.0f, -81.0f },
        { -96.0f, -27.0f },
        { -96.0f, 27.0f },
        { -96.0f, 81.0f },
        { -96.0f, -54.0f },
        { -96.0f, 54.0f },
        { -96.0f, -81.0f },
        { -96.0f, 27.0f },
        { -96.0f, -27.0f },
        { -96.0f, 81.0f }
    },
    {
        { -42.0f, -81.0f },
        { -42.0f, -27.0f },
        { -42.0f, 27.0f },
        { -42.0f, 81.0f },
        { -42.0f, -54.0f },
        { -42.0f, 54.0f },
        { -42.0f, -81.0f },
        { -42.0f, 27.0f },
        { -42.0f, -27.0f },
        { -42.0f, 81.0f }
    },
    {
        { 12.0f, -81.0f },
        { 12.0f, -27.0f },
        { 12.0f, 27.0f },
        { 12.0f, 81.0f },
        { 12.0f, -54.0f },
        { 12.0f, 54.0f },
        { 12.0f, -81.0f },
        { 12.0f, 27.0f },
        { 12.0f, -27.0f },
        { 12.0f, 81.0f }
    }
};

float lbl_1_data_A0C[3][8][2] = {
    {
        { -150.0f, -81.0f },
        { -150.0f, -27.0f },
        { -150.0f, 27.0f },
        { -150.0f, 81.0f },
        { 0.0f, 0.0f },
        { 0.0f, 0.0f },
        { 0.0f, 0.0f },
        { 0.0f, 0.0f }
    },
    {
        { -96.0f, -81.0f },
        { -96.0f, -27.0f },
        { -96.0f, 27.0f },
        { -96.0f, 81.0f },
        { 0.0f, 0.0f },
        { 0.0f, 0.0f },
        { 0.0f, 0.0f },
        { 0.0f, 0.0f }
    },
    {
        { -42.0f, -81.0f },
        { -42.0f, -27.0f },
        { -42.0f, 27.0f },
        { -42.0f, 81.0f },
        { 0.0f, 0.0f },
        { 0.0f, 0.0f },
        { 0.0f, 0.0f },
        { 0.0f, 0.0f }
    }
};

float lbl_1_data_ACC[3][10][2] = {
    {
        { -217.0f, -81.0f },
        { -217.0f, -27.0f },
        { -217.0f, 27.0f },
        { -217.0f, 81.0f },
        { -217.0f, -54.0f },
        { -217.0f, 54.0f },
        { -217.0f, -81.0f },
        { -217.0f, 27.0f },
        { -217.0f, -27.0f },
        { -217.0f, 81.0f }
    },
    {
        { -163.0f, -81.0f },
        { -163.0f, -27.0f },
        { -163.0f, 27.0f },
        { -163.0f, 81.0f },
        { -163.0f, -54.0f },
        { -163.0f, 54.0f },
        { -163.0f, -81.0f },
        { -163.0f, 27.0f },
        { -163.0f, -27.0f },
        { -163.0f, 81.0f }
    },
    {
        { -109.0f, -81.0f },
        { -109.0f, -27.0f },
        { -109.0f, 27.0f },
        { -109.0f, 81.0f },
        { -109.0f, -54.0f },
        { -109.0f, 54.0f },
        { -109.0f, -81.0f },
        { -109.0f, 27.0f },
        { -109.0f, -27.0f },
        { -109.0f, 81.0f }
    }
};

float lbl_1_data_BBC[3][4][2] = {
    {
        { -150.0f, -81.0f },
        { -150.0f, -27.0f },
        { -150.0f, 27.0f },
        { -150.0f, 81.0f }
    },
    {
        { -96.0f, -81.0f },
        { -96.0f, -27.0f },
        { -96.0f, 27.0f },
        { -96.0f, 81.0f }
    },
    {
        { -42.0f, -81.0f },
        { -42.0f, -27.0f },
        { -42.0f, 27.0f },
        { -42.0f, 81.0f }
    }
};

float lbl_1_data_C1C[4] = { 288.0f, 800.0f, 288.0f, 240.0f };

float lbl_1_data_C2C[4] = { 288.0f, 800.0f, 288.0f, 240.0f };

float lbl_1_data_C3C[4] = { 288.0f, 800.0f, 288.0f, 240.0f };

float lbl_1_data_C4C[5][3] = {
    { 0.0f, 0.0f, 0.0f },
    { -300.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 300.0f, 0.0f, 0.0f }
};

char lbl_1_data_C88[] = "root_head";
char lbl_1_data_C92[] = "ske_head";

char *lbl_1_data_C9C[15] = {
    lbl_1_data_C88, lbl_1_data_C88,
    lbl_1_data_C92, lbl_1_data_C92, lbl_1_data_C92, lbl_1_data_C92, lbl_1_data_C92,
    lbl_1_data_C92, lbl_1_data_C92, lbl_1_data_C92, lbl_1_data_C92, lbl_1_data_C92,
    lbl_1_data_C92, lbl_1_data_C92, lbl_1_data_C92,
};

float lbl_1_data_CD8[13] = { 15.0f, 18.0f, 12.0f, 20.0f, 15.0f, 6.0f, 0.0f, 20.0f, 90.0f, 15.0f, 15.0f, 15.0f, 15.0f };

float lbl_1_data_D0C[3][4][3] = {
    {
        { -300.0f, 400.0f, 0.0f },
        { -295.0f, 290.0f, 0.0f },
        { -290.0f, 185.0f, 0.0f },
        { -285.0f, 85.0f, 0.0f }
    },
    {
        { -190.0f, 400.0f, 0.0f },
        { -187.0f, 290.0f, 0.0f },
        { -185.0f, 185.0f, 0.0f },
        { -183.0f, 84.0f, 0.0f }
    },
    {
        { -87.0f, 400.0f, 0.0f },
        { -86.0f, 290.0f, 0.0f },
        { -85.0f, 185.0f, 0.0f },
        { -84.0f, 84.0f, 0.0f }
    }
};

float lbl_1_data_D9C[26] = { -35.0f, -35.0f, -35.0f, -45.0f, -50.0f, -35.0f, -40.0f, -35.0f, -60.0f, -80.0f, -80.0f, -80.0f, -80.0f, 550.0f, 600.0f, 500.0f, 600.0f, 700.0f, 550.0f, 500.0f, 600.0f, 900.0f, 800.0f, 800.0f, 800.0f, 800.0f };

s32 lbl_1_data_E04[2] = { 0x980005, 0x980006 };

float lbl_1_data_E0C[2] = { 0.0f, -5.0f };

char lbl_1_data_E14[] = "resrts_window";
// Shift-JIS: "<katakana> %d <kanji>\n"
char lbl_1_data_E22[] = "\x83\x58\x83\x52\x83\x41 %d \x95\x8E\xA6\n";
char lbl_1_data_E31[] = "S3TC_touei";
ScoreFbPos lbl_1_bss_E38[4];
ScoreFace lbl_1_bss_E68;
ScoreDisp lbl_1_bss_E74;
ScoreWork lbl_1_bss_EC0;

// NONMATCHING: register allocation order (model/typeIdx) differs
void fn_1_12404(s16 mode, s16 count, MatchPlayer *players, s8 *scores, s16 *models)
{
    Vec2f pos;
    Vec modelPos;
    s32 i;
    HUSPRGRPID grp;
    s32 typeIdx;
    s32 cols;
    s32 rows;
    s32 j;
    ANIMDATA *cellAnim;
    s32 modeIdx;
    s32 offset;
    s32 member;
    ANIMDATA *anim;
    HU3DMOTID motion;
    HU3DMODELID model;

    switch (mode) {
        case 0:
            modeIdx = 0;
            rows = 4;
            offset = 0;
            break;
        case 2:
            modeIdx = 1;
            rows = 2;
            offset = 4;
            break;
        case 1:
            modeIdx = 2;
            rows = 2;
            offset = 6;
            break;
    }
    switch (count) {
        case 7:
            typeIdx = 0;
            cols = 7;
            break;
        case 5:
            typeIdx = 1;
            cols = 5;
            break;
        case 3:
            typeIdx = 2;
            cols = 3;
            break;
    }
    lbl_1_bss_EC0.rows = rows;
    lbl_1_bss_EC0.cols = cols;
    lbl_1_bss_EC0.type = typeIdx;
    anim = HuSprAnimDataRead(lbl_1_data_810[modeIdx][typeIdx]);
    grp = HuSprGrpCreate(cols * rows + 5);
    lbl_1_bss_EC0.grpId = grp;
    HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 100, 0));
    i = 4;
    while (i-- != 0) {
        HuSprGrpMemberSet(grp, i + 1, HuSprCreate(HuSprAnimDataRead(lbl_1_data_7E8[GwPlayerConf[players[i].playerNo].charNo]), 50, 0));
        HuSprPosSet(grp, i + 1, lbl_1_data_6C8[typeIdx][i][0], lbl_1_data_6C8[typeIdx][i][1]);
        lbl_1_bss_EC0.cnt[i] = scores[i];
    }
    i = rows;
    while (i-- != 0) {
        pos = *(Vec2f *)lbl_1_data_728[lbl_1_bss_EC0.type][offset + i];
        j = 0;
        while (j < cols) {
            member = 5 + i * lbl_1_bss_EC0.cols + j;
            cellAnim = HuSprAnimDataRead(0x98003B);
            HuSprGrpMemberSet(grp, member, HuSprCreate(cellAnim, 10, 0));
            HuSprPosSet(grp, member, pos.x, pos.y);
            HuSprTPLvlSet(grp, member, 0.0f);
            j++;
            pos.x += 42.0f;
        }
    }
    HuSprGrpDrawNoSet(grp, 0x40);
    HuSprExecLayerSet(0x40, 1);
    for (i = 0; i < cols * rows + 5; i++) {
        HuSprAttrSet(grp, i, 1);
        HuSprScaleSet(grp, i, 1.0f, 1.0f);
    }
    i = 2;
    while (i-- != 0) {
        modelPos = *(Vec *)lbl_1_data_844[lbl_1_bss_EC0.type][i];
        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x980002, HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_EC0.models[i].model = model;
        lbl_1_bss_EC0.models[i].pos = modelPos;
        motion = Hu3DJointMotion(model, HuDataSelHeapReadNum(lbl_1_data_E04[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DMotionSet(model, motion);
        Hu3DModelAttrSet(model, 0x40000001);
        Hu3DModelLayerSet(model, 2);
        Hu3DModelCameraSet(model, 0x10);
        Hu3DModelPosSet(model, modelPos.x, modelPos.y, modelPos.z);
    }
    lbl_1_bss_EC0.modelIds = models;
    fn_1_12934();
    lbl_1_bss_E74.init = 0;
    HuPrcChildCreate(fn_1_12B60, 100, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_12934(void)
{
    s32 i;
    s32 j;
    s32 member;

    i = lbl_1_bss_EC0.rows;
    while (i-- != 0) {
        j = lbl_1_bss_EC0.cnt[i];
        while (j-- != 0) {
            member = 5 + i * lbl_1_bss_EC0.cols + j;
            HuSprTPLvlSet(lbl_1_bss_EC0.grpId, member, 1.0f);
        }
    }
    HuSprGrpPosSet(lbl_1_bss_EC0.grpId, lbl_1_data_834[0], lbl_1_data_834[1]);
    lbl_1_bss_EC0.pos = *(Vec2f *)lbl_1_data_834;
    for (i = 0; i < lbl_1_bss_EC0.cols * lbl_1_bss_EC0.rows + 5; i++) {
        HuSprAttrSet(lbl_1_bss_EC0.grpId, i, 4);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrSet(lbl_1_bss_EC0.models[i].model, 1);
    }
    lbl_1_bss_EC0.state = 3;
    lbl_1_bss_EC0.step = 0;
    lbl_1_bss_EC0.flag = 0;
}

void fn_1_12AE4(s32 state)
{
    lbl_1_bss_EC0.state = state;
    lbl_1_bss_EC0.step = 0;
}

s32 fn_1_12B08(void)
{
    switch (lbl_1_bss_EC0.state) {
        case 1:
        case 2:
        case 4:
        case 5:
            return 0;
        case 3:
        default:
            return 1;
    }
}

s32 fn_1_12B4C(void)
{
    return lbl_1_bss_EC0.flag;
}

// NONMATCHING: register/float-register allocation differs
// VARS OK: at the flagged `idx = cols * row + cnt[row] + 5` the original loads cnt[row] into its own callee-saved
// local (r23) first; ours folds it into the expression. Same operands, same sum.
void fn_1_12B60(void)
{
    Vec2f grpPos;
    Vec2f hidePos;
    Vec2f showPos;
    Vec modelPos;
    Vec showDiff[2];
    Vec hideDiff[2];
    s32 i;
    s32 n;
    s32 wobTimer;
    s32 timer;
    s32 row;
    s32 idx;
    s16 k;
    float wob2;
    float wobOfs2;

    wobTimer = 0;
    while (1) {
        switch (lbl_1_bss_EC0.state) {
            case 3:
                break;
            case 1: {
                float showSpan = lbl_1_data_834[3] - lbl_1_data_834[1];
                float f;
                switch (lbl_1_bss_EC0.step) {
                    case 0:
                        for (k = 0; k < lbl_1_bss_EC0.cols * lbl_1_bss_EC0.rows + 5; k++) {
                            HuSprAttrReset(lbl_1_bss_EC0.grpId, k, 4);
                        }
                        for (i = 0; i < 2; i++) {
                            Hu3DModelAttrReset(lbl_1_bss_EC0.models[i].model, 1);
                        }
                        timer = 0;
                        lbl_1_bss_EC0.step = 1;
                        break;
                    case 1:
                        for (i = 2; i-- != 0;) {
                            PSVECSubtract((Vec *)lbl_1_data_844[lbl_1_bss_EC0.type][i][1], (Vec *)lbl_1_data_844[lbl_1_bss_EC0.type][i][0], &showDiff[i]);
                        }
                        if (timer <= 60) {
                            f = timer / 60.0f;
                            f = sin(M_PI * f * 0.5);
                            f = sin(M_PI * f * 0.5);
                            showPos = *(Vec2f *)&lbl_1_data_834[0];
                            showPos.y += showSpan * f;
                            HuSprGrpPosSet(lbl_1_bss_EC0.grpId, showPos.x, showPos.y);
                            lbl_1_bss_EC0.pos = showPos;
                            for (i = 2; i-- != 0;) {
                                PSVECScale(&showDiff[i], &lbl_1_bss_EC0.models[i].pos, f);
                                PSVECAdd((Vec *)lbl_1_data_844[lbl_1_bss_EC0.type][i][0], &lbl_1_bss_EC0.models[i].pos, &lbl_1_bss_EC0.models[i].pos);
                                Hu3DModelPosSet(lbl_1_bss_EC0.models[i].model, lbl_1_bss_EC0.models[i].pos.x, lbl_1_bss_EC0.models[i].pos.y, lbl_1_bss_EC0.models[i].pos.z);
                            }
                            timer++;
                        } else {
                            lbl_1_bss_EC0.step = 2;
                        }
                        break;
                    case 2:
                        lbl_1_bss_EC0.state = 3;
                        lbl_1_bss_EC0.step = 0;
                        lbl_1_bss_EC0.flag = 1;
                        break;
                }
                break;
            }
            case 2: {
                float hideSpan = lbl_1_data_834[1] - lbl_1_data_834[3];
                float f;
                switch (lbl_1_bss_EC0.step) {
                    case 0:
                        timer = 0;
                        lbl_1_bss_EC0.step = 1;
                        break;
                    case 1:
                        for (i = 2; i-- != 0;) {
                            PSVECSubtract((Vec *)lbl_1_data_844[lbl_1_bss_EC0.type][i][0], (Vec *)lbl_1_data_844[lbl_1_bss_EC0.type][i][1], &hideDiff[i]);
                        }
                        if (timer <= 60) {
                            f = timer / 60.0f;
                            f = cos(M_PI * f * 0.5);
                            f = cos(M_PI * f * 0.5);
                            hidePos = *(Vec2f *)&lbl_1_data_834[2];
                            hidePos.y += hideSpan * f;
                            HuSprGrpPosSet(lbl_1_bss_EC0.grpId, hidePos.x, hidePos.y);
                            lbl_1_bss_EC0.pos = hidePos;
                            for (i = 2; i-- != 0;) {
                                PSVECScale(&hideDiff[i], &lbl_1_bss_EC0.models[i].pos, f);
                                PSVECAdd((Vec *)lbl_1_data_844[lbl_1_bss_EC0.type][i][1], &lbl_1_bss_EC0.models[i].pos, &lbl_1_bss_EC0.models[i].pos);
                                Hu3DModelPosSet(lbl_1_bss_EC0.models[i].model, lbl_1_bss_EC0.models[i].pos.x, lbl_1_bss_EC0.models[i].pos.y, lbl_1_bss_EC0.models[i].pos.z);
                            }
                            timer++;
                        } else {
                            lbl_1_bss_EC0.step = 2;
                        }
                        break;
                    case 2:
                        for (k = 0; k < lbl_1_bss_EC0.cols * lbl_1_bss_EC0.rows + 5; k++) {
                            HuSprAttrSet(lbl_1_bss_EC0.grpId, k, 4);
                        }
                        for (i = 0; i < 2; i++) {
                            Hu3DModelAttrSet(lbl_1_bss_EC0.models[i].model, 1);
                        }
                        lbl_1_bss_EC0.state = 3;
                        lbl_1_bss_EC0.step = 0;
                        lbl_1_bss_EC0.flag = 0;
                        break;
                }
                break;
            }
            case 4: {
                float wob;
                float wobOfs;
                float t;
                row = fn_1_588();
                idx = lbl_1_bss_EC0.cols * row + lbl_1_bss_EC0.cnt[row] + 5;
                switch (lbl_1_bss_EC0.step) {
                    case 0:
                        HuAudFXPlay(0x48F);
                        timer = 0;
                        lbl_1_bss_EC0.step = 1;
                        break;
                    case 1:
                        if (timer <= 45) {
                            t = timer / 45.0f;
                            wob = sin(M_PI * (float)sin(M_PI * t * 0.5) * 0.5);
                            wobOfs = 1.0f + 40.0f * (1.0f - wob);
                            HuSprTPLvlSet(lbl_1_bss_EC0.grpId, idx, cos(M_PI * (float)cos(M_PI * t * 0.5) * 0.5));
                            HuSprScaleSet(lbl_1_bss_EC0.grpId, idx, wobOfs, wobOfs);
                            timer++;
                        } else {
                            lbl_1_bss_EC0.step = 2;
                        }
                        break;
                    case 2:
                        switch (fn_1_59C()) {
                            case 0:
                                fn_1_5D0(row, 12);
                                break;
                            case 2:
                                if (row == 0) {
                                    fn_1_5D0(0, 12);
                                    fn_1_5D0(1, 12);
                                } else {
                                    fn_1_5D0(2, 12);
                                    fn_1_5D0(3, 12);
                                }
                                break;
                            case 1:
                                if (row == 0) {
                                    fn_1_5D0(0, 12);
                                } else {
                                    fn_1_5D0(1, 12);
                                    fn_1_5D0(2, 12);
                                    fn_1_5D0(3, 12);
                                }
                                break;
                        }
                        HuAudFXPlay(0x490);
                        lbl_1_bss_EC0.cnt[fn_1_588()]++;
                        lbl_1_bss_EC0.state = 3;
                        lbl_1_bss_EC0.step = 0;
                        break;
                }
                break;
            }
            case 5: {
                float t;
                idx = lbl_1_bss_EC0.cols * fn_1_624() + 5;
                switch (lbl_1_bss_EC0.step) {
                    case 0:
                        timer = 0;
                        lbl_1_bss_EC0.step = 1;
                        break;
                    case 1:
                        if ((float)timer <= 60.0f) {
                            t = timer / 60.0f;
                            n = lbl_1_bss_EC0.cnt[fn_1_624()];
                            while (n-- != 0) {
                                Hu3DModelTPLvlSet(lbl_1_bss_EC0.modelIds[n + 9], t);
                                HuSprTPLvlSet(lbl_1_bss_EC0.grpId, idx + n, 1.0f - t);
                            }
                            timer++;
                        } else {
                            lbl_1_bss_EC0.state = 3;
                            lbl_1_bss_EC0.step = 0;
                        }
                        break;
                }
                break;
            }
        }
        wob2 = sin(2.0 * (M_PI * (float)(wobTimer / 120.0f)));
        wobOfs2 = 30.0f * wob2;
        for (i = 2; i-- != 0;) {
            modelPos = lbl_1_bss_EC0.models[i].pos;
            modelPos.y += wobOfs2;
            Hu3DModelPosSet(lbl_1_bss_EC0.models[i].model, modelPos.x, modelPos.y, modelPos.z);
        }
        grpPos.x = lbl_1_bss_EC0.pos.x;
        grpPos.y = lbl_1_bss_EC0.pos.y;
        grpPos.y -= 10.0f * wob2;
        HuSprGrpPosSet(lbl_1_bss_EC0.grpId, grpPos.x, grpPos.y);
        wobTimer = (wobTimer + 1) % 120;
        HuPrcVSleep();
    }
}

// NONMATCHING: only stw r7 ordering differs
void fn_1_138B8(Vec *outPos, Vec *outScale, s32 slot, s32 col, s32 mode, float div, float z)
{
    Vec p;
    Vec lo;
    Vec hi;
    s32 offset;

    switch (mode) {
        case 0:
            offset = 0;
            break;
        case 2:
            offset = 4;
            break;
        case 1:
            offset = 6;
            break;
    }
    p.x = 288.0f + (col * 42 + lbl_1_data_728[lbl_1_bss_EC0.type][offset + slot][0]);
    p.y = lbl_1_data_834[3] + lbl_1_data_728[lbl_1_bss_EC0.type][offset + slot][1];
    p.z = z;
    lo.x = (288.0f + (col * 42 + lbl_1_data_728[lbl_1_bss_EC0.type][offset + slot][0])) - 21.0f;
    lo.y = (lbl_1_data_834[3] + lbl_1_data_728[lbl_1_bss_EC0.type][offset + slot][1]) - 21.0f;
    lo.z = z;
    hi.x = 21.0f + (288.0f + (col * 42 + lbl_1_data_728[lbl_1_bss_EC0.type][offset + slot][0]));
    hi.y = 21.0f + (lbl_1_data_834[3] + lbl_1_data_728[lbl_1_bss_EC0.type][offset + slot][1]);
    hi.z = z;
    outScale->x = (hi.x - lo.x) / div;
    outScale->y = (hi.y - lo.y) / div;
    outScale->z = 1.0f;
    Hu3D2Dto3D(&p, 0x10, outPos);
}

// NONMATCHING: register spill pattern differs
void fn_1_13C1C(s16 flag, s32 mode, s32 count, s32 *chars, s32 *scores)
{
    Vec2f pos;
    ANIMDATA *anim;
    ANIMDATA *anim2;
    s32 isB;
    s32 modeIdx;
    s32 rows;
    s32 offset;
    s32 typeIdx;
    s32 cols;
    HUSPRGRPID grpA;
    HUSPRGRPID grpB;
    HUSPRGRPID grpC;
    s32 i;
    s32 j;
    s32 member;
    s32 model;

    if (flag != 0) {
        isB = 1;
    } else {
        isB = 0;
    }
    lbl_1_bss_E74.mode = mode;
    lbl_1_bss_E74.flag = flag;
    switch (mode) {
        case 0:
            modeIdx = 0;
            rows = 4;
            offset = 0;
            isB = 0;
            break;
        case 2:
            modeIdx = 1;
            rows = 2;
            offset = 4;
            break;
        case 1:
            modeIdx = 2;
            rows = 2;
            offset = (flag != 0) ? 8 : 6;
            break;
    }
    switch (count) {
        case 7:
            typeIdx = 0;
            cols = 7;
            break;
        case 5:
            typeIdx = 1;
            cols = 5;
            break;
        case 3:
            typeIdx = 2;
            cols = 3;
            break;
    }
    if (lbl_1_bss_E74.init == 0) {
        lbl_1_bss_E74.init = 1;
        anim = HuSprAnimDataRead(0x98003A);
        grpA = HuSprGrpCreate(2);
        HuSprGrpMemberSet(grpA, 0, HuSprCreate(anim, 0x50, 0));
        HuSprPosSet(grpA, 0, 0.0f, -160.0f);
        HuSprGrpMemberSet(grpA, 1, HuSprCreate(HuSprAnimDataRead(0x98004C), 0x7F, 0));
        HuSprScaleSet(grpA, 1, 72.0f, 60.0f);
#ifdef TARGET_PC
        HuSprScaleSet(grpA, 1, 96.0f, 60.0f);              /* 16:9: the dark plate covers the wide picture by itself, */
        HuSprGrpWsSet(grpA, PORT_WSA_CENTRE);              /* what stands on it was stretched with it */
#endif
        HuSprTPLvlSet(grpA, 1, 0.5f);
        grpC = HuSprGrpCreate(4);
        i = 4;
        while (i-- != 0) {
            lbl_1_data_BBC[typeIdx][i][1] -= 23.0f;
            pos = *(Vec2f *)lbl_1_data_BBC[typeIdx][i];
            HuSprGrpMemberSet(grpC, i, HuSprCreate(HuSprAnimDataRead(0x98004B), 10, 0));
            HuSprPosSet(grpC, i, pos.x, pos.y);
            HuSprAttrSet(grpC, i, 4);
            HuSprScaleSet(grpC, i, 0.0f, 0.0f);
        }
        anim2 = HuSprAnimDataRead(lbl_1_data_8D4[modeIdx][isB][typeIdx]);
        grpB = HuSprGrpCreate(cols * rows + 6);
        HuSprGrpMemberSet(grpB, 0, HuSprCreate(anim2, 100, 0));
        i = rows;
        while (i-- != 0) {
            pos = *(Vec2f *)lbl_1_data_ACC[typeIdx][offset + i];
            HuSprGrpMemberSet(grpB, i + 1, HuSprCreate(HuSprAnimDataRead(0x980038), 10, i));
            HuSprPosSet(grpB, i + 1, pos.x, pos.y);
        }
        i = rows;
        while (i-- != 0) {
            pos = *(Vec2f *)lbl_1_data_91C[typeIdx][offset + i];
            j = 0;
            while (j < cols) {
                member = 6 + i * cols + j;
                HuSprGrpMemberSet(grpB, member, HuSprCreate(HuSprAnimDataRead(0x98003C), 10, 0));
                HuSprPosSet(grpB, member, pos.x, pos.y);
                j++;
                pos.x += 54.0f;
            }
        }
        HuSprGrpDrawNoSet(grpB, 0x40);
        HuSprGrpDrawNoSet(grpA, 0x40);
        HuSprGrpDrawNoSet(grpC, 0);
        HuSprExecLayerCameraSet(0x40, 0x10, 0xC);
        lbl_1_bss_E74.grp[0] = grpB;
        lbl_1_bss_E74.grp[1] = grpA;
        lbl_1_bss_E74.grp[2] = grpC;
    } else {
        grpB = lbl_1_bss_E74.grp[0];
        grpA = lbl_1_bss_E74.grp[1];
        grpC = lbl_1_bss_E74.grp[2];
    }
    HuSprGrpPosSet(grpB, 550.0f + lbl_1_data_C1C[2], lbl_1_data_C1C[3]);
    HuSprGrpPosSet(grpA, lbl_1_data_C2C[2], lbl_1_data_C2C[3]);
    HuSprGrpPosSet(grpC, lbl_1_data_C3C[2], lbl_1_data_C3C[3]);
    i = 4;
    while (i-- != 0) {
        lbl_1_bss_E74.unk20[i] = chars[i];
    }
    i = rows;
    while (i-- != 0) {
        j = 0;
        while (j < cols) {
            HuSprTPLvlSet(grpB, 6 + i * cols + j, 0.0f);
            j++;
        }
    }
    for (i = 0; i < 4; i++) {
        model = lbl_1_bss_EC0.modelIds[chars[i] + 0x1A];
        lbl_1_bss_E74.unk8[i] = scores[chars[i]];
        lbl_1_bss_E74.model[i] = model;
    }
    fn_1_898(0x20000);
    fn_1_87C(0x400000);
    lbl_1_bss_E74.state = 0;
    HuPrcChildCreate(fn_1_14350, 100, 0x1000, 0, HuPrcCurrentGet());
}

// NONMATCHING: float local count and sin/cos pi expression form not reproduced
void fn_1_14350(void)
{
    Vec scale;
    float angle;
    float f;
    float f2;
    float sinVal;
    s32 i;
    s32 idx;
    s32 member;
    s16 model;

    while (fn_1_8B4(0x400000) != 0) {
        switch (lbl_1_bss_E74.state) {
            case 0:
                lbl_1_bss_E74.state = 1;
                lbl_1_bss_E74.timer = 0x78;
                break;
            case 1:
                if (lbl_1_bss_E74.timer == 0) {
                    lbl_1_bss_E74.timer = 0x3C;
                    lbl_1_bss_E74.state = 2;
                } else {
                    lbl_1_bss_E74.timer--;
                }
                break;
            case 2:
                f = lbl_1_bss_E74.timer / 60.0f;
                f = sin(M_PI * f * 0.5);
                HuSprGrpPosSet(lbl_1_bss_E74.grp[0], lbl_1_data_C1C[2] + 550.0f * f, lbl_1_data_C1C[3]);
                if (lbl_1_bss_E74.timer == 0) {
                    lbl_1_bss_E74.state = 0x64;
                } else {
                    lbl_1_bss_E74.timer--;
                }
                break;
            case 0x64:
                scale.x = 0.0f;
                scale.y = 0.0f;
                scale.z = 0.01f;
                i = 4;
                while (i-- != 0) {
                    model = lbl_1_bss_EC0.modelIds[i + 0x1E];
                    switch (lbl_1_bss_E74.mode) {
                        case 0:
                            if (i == 0) {
                                HuSprAttrReset(lbl_1_bss_E74.grp[2], i, 4);
                                Hu3DAnimBankSet(Hu3DAnimCreate(HuDataSelHeapReadNum(0x98003D, HU_MEMNUM_OVL, HEAP_MODEL), model, lbl_1_data_E14), (u16)lbl_1_bss_E74.unk8[i]);
                            } else if (i == 1) {
                                Hu3DAnimBankSet(Hu3DAnimCreate(HuDataSelHeapReadNum(0x98003E, HU_MEMNUM_OVL, HEAP_MODEL), model, lbl_1_data_E14), (u16)lbl_1_bss_E74.unk8[i]);
                            } else {
                                Hu3DAnimBankSet(Hu3DAnimCreate(HuDataSelHeapReadNum(0x98003F, HU_MEMNUM_OVL, HEAP_MODEL), model, lbl_1_data_E14), (u16)lbl_1_bss_E74.unk8[i]);
                            }
                            break;
                        case 2:
                            if (i <= 1) {
                                HuSprAttrReset(lbl_1_bss_E74.grp[2], i, 4);
                                Hu3DAnimBankSet(Hu3DAnimCreate(HuDataSelHeapReadNum(0x98003D, HU_MEMNUM_OVL, HEAP_MODEL), model, lbl_1_data_E14), (u16)lbl_1_bss_E74.unk8[i]);
                            } else {
                                Hu3DAnimBankSet(Hu3DAnimCreate(HuDataSelHeapReadNum(0x98003F, HU_MEMNUM_OVL, HEAP_MODEL), model, lbl_1_data_E14), (u16)lbl_1_bss_E74.unk8[i]);
                            }
                            break;
                        case 1:
                            if (lbl_1_bss_E74.flag == 0) {
                                if (i == 0) {
                                    HuSprAttrReset(lbl_1_bss_E74.grp[2], i, 4);
                                    Hu3DAnimBankSet(Hu3DAnimCreate(HuDataSelHeapReadNum(0x98003D, HU_MEMNUM_OVL, HEAP_MODEL), model, lbl_1_data_E14), (u16)lbl_1_bss_E74.unk8[i]);
                                } else {
                                    Hu3DAnimBankSet(Hu3DAnimCreate(HuDataSelHeapReadNum(0x98003F, HU_MEMNUM_OVL, HEAP_MODEL), model, lbl_1_data_E14), (u16)lbl_1_bss_E74.unk8[i]);
                                }
                            } else if (i <= 2) {
                                HuSprAttrReset(lbl_1_bss_E74.grp[2], i, 4);
                                Hu3DAnimBankSet(Hu3DAnimCreate(HuDataSelHeapReadNum(0x98003D, HU_MEMNUM_OVL, HEAP_MODEL), model, lbl_1_data_E14), (u16)lbl_1_bss_E74.unk8[i]);
                            } else {
                                Hu3DAnimBankSet(Hu3DAnimCreate(HuDataSelHeapReadNum(0x98003F, HU_MEMNUM_OVL, HEAP_MODEL), model, lbl_1_data_E14), (u16)lbl_1_bss_E74.unk8[i]);
                            }
                            break;
                    }
                    Hu3DModelPosSetV(model, (Vec *)lbl_1_data_D0C[lbl_1_bss_EC0.type][i]);
                    Hu3DModelAttrReset(model, 1);
                    Hu3DModelScaleSetV(model, &scale);
                }
                i = 4;
                while (i-- != 0) {
                    Hu3DModelAttrReset(lbl_1_bss_EC0.modelIds[i + 0x1E], 1);
                }
                HuAudFXPlay(0x497);
                lbl_1_bss_E74.state = 0x65;
                lbl_1_bss_E74.timer = 0;
                lbl_1_bss_E74.unk34 = 0.8f;
                lbl_1_bss_E74.unk38 = M_PI - (float)asin(lbl_1_bss_E74.unk34);
                break;
            case 0x65:
                f = lbl_1_bss_E74.timer / 30.0f;
                f = sin(M_PI * f * 0.5);
                f = sin(f * lbl_1_bss_E74.unk38);
                f = f * (1.0f / lbl_1_bss_E74.unk34);
                scale.x = 0.45f * f;
                scale.y = 0.45f * f;
                scale.z = 0.01f;
                i = 4;
                while (i-- != 0) {
                    Hu3DModelScaleSetV(lbl_1_bss_EC0.modelIds[i + 0x1E], &scale);
                }
                if ((float)lbl_1_bss_E74.timer >= 30.0f) {
                    lbl_1_bss_E74.state = 0x66;
                    lbl_1_bss_E74.timer = 0x1E;
                } else {
                    lbl_1_bss_E74.timer++;
                }
                break;
            case 0x66:
                if (lbl_1_bss_E74.timer == 0) {
                    lbl_1_bss_E74.unk34 = 0.9f;
                    lbl_1_bss_E74.unk38 = M_PI - (float)asin(lbl_1_bss_E74.unk34);
                    lbl_1_bss_E74.cur = 1;
                    lbl_1_bss_E74.timer = 0;
                    lbl_1_bss_E74.state = 0xC8;
                } else {
                    lbl_1_bss_E74.timer--;
                }
                break;
            case 0xC8:
                idx = lbl_1_bss_E74.cur - 1;
                {
                s32 ids[7] = { 0x498, 0x499, 0x49A, 0x49B, 0x49C, 0x49E, 0x49F };
                f = lbl_1_bss_E74.timer / 20.0f;
                f = sin(M_PI * f * 0.5);
                f2 = sin(f * lbl_1_bss_E74.unk38);
                f2 = f2 * (1.0f / lbl_1_bss_E74.unk34);
                switch (lbl_1_bss_E74.mode) {
                    case 0:
                        i = 4;
                        while (i-- != 0) {
                            if (lbl_1_bss_EC0.cnt[lbl_1_bss_E74.unk20[i]] >= lbl_1_bss_E74.cur) {
                                member = 6 + i * lbl_1_bss_EC0.cols + idx;
                                HuSprTPLvlSet(lbl_1_bss_E74.grp[0], member, f);
                                HuSprScaleSet(lbl_1_bss_E74.grp[0], member, f2, f2);
                            }
                        }
                        break;
                    case 1:
                    case 2:
                        if (lbl_1_bss_E74.flag != 0) {
                            if (lbl_1_bss_EC0.cnt[0] >= lbl_1_bss_E74.cur) {
                                member = 6 + lbl_1_bss_EC0.cols + idx;
                                HuSprTPLvlSet(lbl_1_bss_E74.grp[0], member, f);
                                HuSprScaleSet(lbl_1_bss_E74.grp[0], member, f2, f2);
                            }
                            if (lbl_1_bss_EC0.cnt[1] >= lbl_1_bss_E74.cur) {
                                member = idx + 6;
                                HuSprTPLvlSet(lbl_1_bss_E74.grp[0], member, f);
                                HuSprScaleSet(lbl_1_bss_E74.grp[0], member, f2, f2);
                            }
                        } else {
                            if (lbl_1_bss_EC0.cnt[0] >= lbl_1_bss_E74.cur) {
                                member = idx + 6;
                                HuSprTPLvlSet(lbl_1_bss_E74.grp[0], member, f);
                                HuSprScaleSet(lbl_1_bss_E74.grp[0], member, f2, f2);
                            }
                            if (lbl_1_bss_EC0.cnt[1] >= lbl_1_bss_E74.cur) {
                                member = 6 + lbl_1_bss_EC0.cols + idx;
                                HuSprTPLvlSet(lbl_1_bss_E74.grp[0], member, f);
                                HuSprScaleSet(lbl_1_bss_E74.grp[0], member, f2, f2);
                            }
                        }
                        break;
                }
                if (lbl_1_bss_E74.timer == 0) {
                    HuAudFXPlay(ids[idx]);
                }
                if ((float)lbl_1_bss_E74.timer >= 20.0f) {
                    OSReport(lbl_1_data_E22, lbl_1_bss_E74.cur);
                    if (lbl_1_bss_E74.cur == lbl_1_bss_EC0.cols) {
                        HuAudFXPlay(0x4A0);
                        lbl_1_bss_E74.state = 0x12C;
                        lbl_1_bss_E74.timer = 0;
                        lbl_1_bss_E74.unk34 = 0.8f;
                        lbl_1_bss_E74.unk38 = M_PI - (float)asin(lbl_1_bss_E74.unk34);
                    } else {
                        lbl_1_bss_E74.timer = 0;
                    }
                    lbl_1_bss_E74.cur++;
                } else {
                    lbl_1_bss_E74.timer++;
                }
                break;
            }
            case 0x12C:
                f = lbl_1_bss_E74.timer / 30.0f;
                f = sin(M_PI * f * 0.5);
                f = sin(f * lbl_1_bss_E74.unk38);
                f = f * (1.0f / lbl_1_bss_E74.unk34);
                i = 4;
                while (i-- != 0) {
                    HuSprScaleSet(lbl_1_bss_E74.grp[2], i, 0.7 * f, 0.7 * f);
                }
                if ((float)lbl_1_bss_E74.timer >= 30.0f) {
                    angle = 180.0f;
                    lbl_1_bss_E74.state = 0x12D;
                    fn_1_87C(0x20000);
                } else {
                    lbl_1_bss_E74.timer++;
                }
                break;
            case 0x12D:
                sinVal = 0.05f * sin((M_PI * angle) / 180.0);
                angle = fmod(angle + 3.0f, 360.0);
                i = 4;
                while (i-- != 0) {
                    HuSprScaleSet(lbl_1_bss_E74.grp[2], i, 0.7 + sinVal, 0.7 + sinVal);
                }
                break;
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

void fn_1_15460(s16 layerNo)
{
    Vec pos3D;
    Vec pos2D;
    s32 i;
    s16 posX;
    s16 posY;

    if (Hu3DCameraBit == 1) {
        for (i = 0; i < 4; i++) {
            Hu3DModelObjPosGet(lbl_1_bss_E74.model[i], lbl_1_data_C9C[lbl_1_bss_E74.unk8[i]], &pos3D);
            pos3D.y += lbl_1_data_CD8[lbl_1_bss_E74.unk8[i]];
            Hu3D3Dto2D(&pos3D, 1, &pos2D);
#ifdef TARGET_PC
            posX = PortWsEfbX(pos2D.x);
#else
            posX = 1.1111111111111112 * pos2D.x;
#endif
            posY = pos2D.y;
            posX &= 0xFFFE;
            posY &= 0xFFFE;
            lbl_1_bss_E38[i].pos.x = posX;
            lbl_1_bss_E38[i].pos.y = posY;
            Hu3DFbCopyExec((s16)(lbl_1_bss_E38[i].pos.x - 40.0f), (s16)(lbl_1_bss_E38[i].pos.y - 40.0f), 0x50, 0x50, GX_TF_RGB5A3, 0, lbl_1_bss_E74.anim[i]->bmp->data);
        }
        Hu3DZClear();
    }
}

void fn_1_15690(s32 type, s32 *chars, s32 *scores)
{
    Vec pos3D;
    Vec pos2D;
    Vec scale;
    HU3DMODELID model;
    s32 i;
    s16 posX;
    s16 posY;
    s32 cam;

    model = Hu3DModelCreate(HuDataSelHeapReadNum(0x980018, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(model, 3);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelPosSet(model, lbl_1_data_C4C[0][0], lbl_1_data_C4C[0][1], lbl_1_data_C4C[0][2]);
    cam = 1;
    Hu3DCameraCreate(cam);
    Hu3DCameraPerspectiveSet(cam, 5.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(cam, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(cam, 0, 0, 640, 480);
    Hu3DCameraPosSet(cam, 0.0f, 100.0f, 8000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 100.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        model = lbl_1_bss_EC0.modelIds[chars[i] + 0x1A];
        Hu3DModelPosSet(model, i * 150 - 300, 0.0f, 0.0f);
        Hu3DModelLayerSet(model, 3);
        Hu3DModelCameraSet(model, cam);
        Hu3DModelAttrReset(model, 1);
        lbl_1_bss_E74.unk8[i] = scores[chars[i]];
        lbl_1_bss_E74.model[i] = model;
        Hu3DModelObjPosGet(model, lbl_1_data_C9C[scores[chars[i]]], &pos3D);
        pos3D.y += lbl_1_data_CD8[scores[chars[i]]];
        Hu3D3Dto2D(&pos3D, cam, &pos2D);
#ifdef TARGET_PC
        posX = PortWsEfbX(pos2D.x);
#else
        posX = 1.1111111111111112 * pos2D.x;
#endif
        posY = pos2D.y;
        posX &= 0xFFFE;
        posY &= 0xFFFE;
        lbl_1_bss_E38[i].pos.x = posX;
        lbl_1_bss_E38[i].pos.y = posY;
        lbl_1_bss_E74.anim[i] = HuSprAnimMake(0x50, 0x50, 2);
        lbl_1_bss_E74.anim[i]->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_E74.anim[i]->bmp->dataSize, HU_MEMNUM_OVL);
        memset(lbl_1_bss_E74.anim[i]->bmp->data, 0, lbl_1_bss_E74.anim[i]->bmp->dataSize);
    }
    Hu3DLayerHookSet(6, fn_1_15460);
    HuPrcVSleep();
    scale.x = 0.45f;
    scale.y = 0.45f;
    scale.z = 0.01f;
    i = 4;
    while (i-- != 0) {
        model = lbl_1_bss_EC0.modelIds[i + 0x1E];
        Hu3DModelPosSetV(model, (Vec *)lbl_1_data_D0C[type][i]);
        Hu3DModelAttrReset(model, 1);
        Hu3DAnimCreate(lbl_1_bss_E74.anim[i], model, lbl_1_data_E31);
        Hu3DModelScaleSetV(model, &scale);
    }
}

void fn_1_15BC8(void)
{
    if (lbl_1_bss_E74.init != 0) {
        HuSprGrpPosSet(lbl_1_bss_E74.grp[0], lbl_1_data_C1C[0], lbl_1_data_C1C[1]);
        HuSprGrpPosSet(lbl_1_bss_E74.grp[1], lbl_1_data_C2C[0], lbl_1_data_C2C[1]);
        HuSprGrpPosSet(lbl_1_bss_E74.grp[2], lbl_1_data_C3C[2], lbl_1_data_C3C[1]);
    }
}

void fn_1_15C74(MatchPlayer *players)
{
    s32 grp;
    s32 i;
    ANIMDATA *anim;
    s32 member;

    grp = HuSprGrpCreate(5);
    lbl_1_bss_E68.grp = grp;
    anim = HuSprAnimDataRead(0x98004E);
    HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 10, 0));
    i = 4;
    while (i-- != 0) {
        anim = HuSprAnimDataRead(lbl_1_data_7E8[players[i].charNo]);
        member = i + 1;
        HuSprGrpMemberSet(grp, member, HuSprCreate(anim, 10, 0));
        HuSprPosSet(grp, member, lbl_1_data_E0C[0], lbl_1_data_E0C[1]);
        HuSprAttrSet(grp, member, 4);
    }
    HuSprGrpDrawNoSet(grp, 0);
    HuSprGrpTPLvlSet(grp, 0.0f);
}

void fn_1_15DB8(MatchPlayer *players, Vec *pos)
{
    Vec p;
    ANIMDATA *anim;
    s32 i;
    s32 member;

    if (players == 0 || pos == 0) {
        HuSprGrpTPLvlSet(lbl_1_bss_E68.grp, 0.0f);
        return;
    }
    HuSprGrpTPLvlSet(lbl_1_bss_E68.grp, 1.0f);
    p = *pos;
    p.y += 160.0f;
    Hu3D3Dto2D(&p, 0x10, &p);
    HuSprGrpPosSet(lbl_1_bss_E68.grp, p.x, p.y);
    i = 4;
    while (i-- != 0) {
        anim = HuSprAnimDataRead(lbl_1_data_7E8[players[i].charNo]);
        member = i + 1;
        HuSprAttrSet(lbl_1_bss_E68.grp, member, 4);
    }
    HuSprAttrReset(lbl_1_bss_E68.grp, players->playerNo + 1, 4);
}
