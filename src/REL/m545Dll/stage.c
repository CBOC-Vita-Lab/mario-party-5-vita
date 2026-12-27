#define _MATH_H
#include "REL/m545Dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "dolphin/mtx.h"
#include "string.h"

double cos(double x);
double sin(double x);

int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration

#define WRAP360(v)                  \
    for (;;) {                      \
        if ((v) >= 360.0f) {        \
            (v) -= 360.0f;          \
        } else {                    \
            break;                  \
        }                           \
    }

// Work struct pointer (set by fn_1_77EC; points at lbl_1_bss_67C).
static M545Work *lbl_1_bss_9B8;

#define STAGE_P(type, i, off) (*(type *) ((u8 *) lbl_1_bss_9B8 + (i) * 0x1C + (off)))
#define STAGE_S(type, i, stride, off) (*(type *) ((u8 *) lbl_1_bss_9B8 + (i) * (stride) + (off)))

static Vec lbl_1_data_310[0xC] = {
    { 0.0f, 0.0f, 0.0f },
    { 913.0f, 0.0f, -1177.0f },
    { 993.0f, 0.0f, -1038.0f },
    { 550.0f, 1000.0f, -3250.0f },
    { 593.0f, 312.0f, -1119.0f },
    { -462.0f, 330.0f, -1100.0f },
    { -1000.0f, 40.0f, -2100.0f },
    { -2500.0f, 0.0f, -3900.0f },
    { -1000.0f, 0.0f, -2100.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};

static void fn_1_8944(void);
static void fn_1_8F7C(void);
static void fn_1_94C8(void);
static void fn_1_9DAC(void);
static void fn_1_A7B8(void);

static void (*lbl_1_data_3A0[5])(void) = { fn_1_8944, fn_1_8F7C, fn_1_94C8, fn_1_9DAC, fn_1_A7B8 };

void fn_1_77EC(void *work, M545Model *models, s32 *data)
{
    s16 j;
    s16 i;
    s16 grp;

    lbl_1_bss_9B8 = work;
    memset(lbl_1_bss_9B8, 0, 0x250);
    lbl_1_bss_9B8->models = models;
    lbl_1_bss_9B8->data = data;
    i = 0;
    do {
        for (j = 0; j < 4; j++) {
            if (i == (grp = GwPlayerConf[j].grp)) {
                STAGE_P(s16, i, 4) = j;
                i++;
                if (i >= 2) {
                    break;
                }
            }
        }
    } while (i < 2);
    for (j = 0; j < 2; j++) {
        STAGE_P(s16, j, 6) = GwPlayerConf[STAGE_P(s16, j, 4)].charNo;
        STAGE_P(s16, j, 0xA) = GwPlayerConf[STAGE_P(s16, j, 4)].padNo;
        if ((grp = GwPlayerConf[STAGE_P(s16, j, 4)].type) != 0) {
            STAGE_P(s16, j, 8) = GwPlayerConf[STAGE_P(s16, j, 4)].dif + 1;
        }
    }
}

void fn_1_7A38(s16 mode)
{
    s16 i;
    s16 k;
    HU3DMODELID modelId;

    lbl_1_bss_9B8->stageMode = mode;
    for (i = 0; i < 0xC; i++) {
        k = i + 0x18;
        modelId = lbl_1_bss_9B8->models[k].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(*(s32 *) ((u8 *) lbl_1_bss_9B8->data + i * 4 + 0x1C), 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(modelId, 1);
        Hu3DModelCameraSet(modelId, 1);
        Hu3DModelLayerSet(modelId, 0);
        Hu3DModelPosSetV(modelId, &lbl_1_data_310[i]);
        Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
        Hu3DMotionSpeedSet(modelId, 0.0f);
        Hu3DMotionTimeSet(modelId, 0.0f);
        Hu3DModelAttrSet(modelId, 0x40000001);
        lbl_1_bss_9B8->models[k].pos.x = lbl_1_data_310[i].x;
        lbl_1_bss_9B8->models[k].pos.y = lbl_1_data_310[i].y;
        lbl_1_bss_9B8->models[k].pos.z = lbl_1_data_310[i].z;
        lbl_1_bss_9B8->models[k].rot.x = 0.0f;
        lbl_1_bss_9B8->models[k].rot.y = 0.0f;
        lbl_1_bss_9B8->models[k].rot.z = 0.0f;
        Hu3DModelAttrReset(modelId, 1);
        if (i == 0) {
            Hu3DModelShadowMapSet(modelId);
        }
    }
}

void fn_1_7CE4(s32 *tbl0, s32 *tbl1)
{
    lbl_1_bss_9B8->motData[0] = tbl0;
    lbl_1_bss_9B8->motData[1] = tbl1;
}

void fn_1_7D08(s16 *tbl0, s16 *tbl1)
{
    lbl_1_bss_9B8->motId[0] = tbl0;
    lbl_1_bss_9B8->motId[1] = tbl1;
}

#define STAGE_MDL(k) (lbl_1_bss_9B8->models[k].modelId)
#define CHM(i) (*(s16 *) ((u8 *) lbl_1_bss_9B8->models + (i) * 0x1C + 0x3F0))

void fn_1_7D2C(void)
{
    s32 i;
    M545Anim *anim;

    for (i = 0; i < 2; i++) {
        CHM(i) = CharModelCreate(STAGE_P(s16, i, 6), 1);
        Hu3DModelPosSet(CHM(i), -150.0f + 300.0f * i, 100.0f, 0.0f);
        CharModelFxFlagSet(STAGE_P(s16, i, 6), 1);
        Hu3DModelLayerSet(STAGE_MDL(i + 0x24), 2);
        Hu3DModelShadowSet(CHM(i));
        CharModelStepFxSet(STAGE_P(s16, i, 6), 1);
        lbl_1_bss_9B8->models[i + 0x24].pos.x = -150.0f + 300.0f * i;
        lbl_1_bss_9B8->models[i + 0x24].pos.y = 100.0f;
        lbl_1_bss_9B8->models[i + 0x24].pos.z = 0.0f;
        lbl_1_bss_9B8->models[i + 0x24].rot.x = 0.0f;
        lbl_1_bss_9B8->models[i + 0x24].rot.y = 0.0f;
        lbl_1_bss_9B8->models[i + 0x24].rot.z = 0.0f;
        anim = &lbl_1_bss_9B8->anim[i];
        anim->motNo = 0;
        anim->speed = 1.0f;
        anim->attr = 0x40000001;
        anim->attrReset = 0;
        anim->time = 0.0f;
    }
}

void fn_1_803C(OMOBJ *obj)
{
    s32 i;
    s32 magX;
    s32 deadX;

    for (i = 0; i < 2; i++) {
        if (STAGE_P(s16, i, 8) != 0) {
            memset((u8 *) lbl_1_bss_9B8 + i * 0x1C + 0xC, 0, 0x14);
        } else {
            STAGE_P(s32, i, 0xC) = HuPadBtn[STAGE_P(s16, i, 0xA)];
            STAGE_P(s32, i, 0x10) = HuPadBtnDown[STAGE_P(s16, i, 0xA)];
            STAGE_P(u16, i, 0x16) = HuPadBtnRep[STAGE_P(s16, i, 0xA)];
            STAGE_P(s8, i, 0x14) = (s32) HuPadStkX[STAGE_P(s16, i, 0xA)];
            if (STAGE_P(s8, i, 0x14) >= 0) {
                magX = STAGE_P(s8, i, 0x14);
            } else {
                magX = -STAGE_P(s8, i, 0x14);
            }
            if (magX < 10) {
                deadX = 0;
            } else {
                deadX = STAGE_P(s8, i, 0x14);
            }
            STAGE_P(s8, i, 0x14) = deadX;
            STAGE_P(s8, i, 0x18) = (s32) HuPadStkY[STAGE_P(s16, i, 0xA)];
            STAGE_P(s8, i, 0x19) = (s32) HuPadSubStkX[STAGE_P(s16, i, 0xA)];
            STAGE_P(s8, i, 0x1A) = (s32) HuPadSubStkY[STAGE_P(s16, i, 0xA)];
            STAGE_P(u8, i, 0x1B) = HuPadTrigL[STAGE_P(s16, i, 0xA)];
            STAGE_P(u8, i, 0x1C) = HuPadTrigR[STAGE_P(s16, i, 0xA)];
            STAGE_P(u8, i, 0x1D) = HuPadDStk[STAGE_P(s16, i, 0xA)];
            STAGE_P(u8, i, 0x1E) = HuPadDStkRep[STAGE_P(s16, i, 0xA)];
        }
    }
}

void fn_1_8454(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            lbl_1_bss_9B8->motId[i][j] = CharMotionCreate(STAGE_P(s16, i, 6), lbl_1_bss_9B8->motData[i][j]);
        }
    }
    for (i = 0; i < 2; i++) {
        STAGE_S(s16, i, 0x44, 0x52) = -1;
        STAGE_S(f32, i, 0x44, 0x58) = -1.0f;
    }
}

void fn_1_8580(OMOBJ *obj)
{
    s16 i;
    s16 k;
    M545Anim *anim;

    for (i = 0; i < 2; i++) {
        anim = &lbl_1_bss_9B8->anim[i];
        k = i + 0x24;
        if (anim->motNo != anim->motPrev) {
            Hu3DMotionSet(STAGE_MDL(k), lbl_1_bss_9B8->motId[i][anim->motNo]);
            anim->motPrev = anim->motNo;
            anim->maxTime = Hu3DMotionMaxTimeGet(STAGE_MDL(k));
        }
        if (anim->speed != anim->speedPrev) {
            Hu3DMotionSpeedSet(STAGE_MDL(k), anim->speed);
            anim->speedPrev = anim->speed;
        }
        if (anim->attr != anim->attrPrev) {
            Hu3DModelAttrSet(STAGE_MDL(k), anim->attr);
            anim->attrPrev = anim->attr;
        }
        if (anim->attrReset != 0) {
            Hu3DModelAttrReset(STAGE_MDL(k), anim->attrReset);
            anim->attrPrev = anim->attr = anim->attrReset = 0;
        }
        if (anim->time != anim->timePrev) {
            Hu3DMotionTimeSet(STAGE_MDL(k), anim->time);
        }
        switch (anim->shiftState) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(STAGE_MDL(k), lbl_1_bss_9B8->motId[i][anim->shiftMot], anim->shiftSpeed, anim->shiftLen, anim->shiftAttr);
                anim->shiftMax = Hu3DMotionShiftMaxTimeGet(STAGE_MDL(k));
                anim->shiftState = 2;
                break;
            case 2:
                anim->shiftTime = Hu3DMotionShiftTimeGet(STAGE_MDL(k));
                if ((anim->shiftAttr & 0x40000001) == 0) {
                    if (anim->shiftTime >= (anim->shiftLen - 1.0f)) {
                        anim->shiftState = 3;
                    }
                }
                break;
            case 3:
                anim->shiftState = 0;
                anim->motPrev = -1;
                anim->speedPrev = -1.0f;
                break;
        }
        anim->time = Hu3DMotionTimeGet(STAGE_MDL(k));
        anim->timePrev = anim->time;
        anim->endFlag = Hu3DMotionEndCheck(STAGE_MDL(k));
    }
}

void fn_1_88F0(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        lbl_1_data_3A0[i]();
    }
}

static void fn_1_8944(void)
{
    M545Model *slot = &lbl_1_bss_9B8->models[0x18 + 3];

    if (lbl_1_bss_9B8->scen[0].flag == 0) {
        switch (lbl_1_bss_9B8->scen[0].state) {
        case 0:
            lbl_1_bss_9B8->scen[0].timer = (rand8() % 120) + 0xB4;
            lbl_1_bss_9B8->scen[0].state = 1;
            lbl_1_bss_9B8->scen[0].f1 = 0.4f;
            Hu3DMotionSpeedSet(slot->modelId, lbl_1_bss_9B8->scen[0].f1);
            slot->rot.y = -60.0f;
            return;
        case 1:
            if (lbl_1_bss_9B8->scen[0].timer-- < 0) {
                lbl_1_bss_9B8->scen[0].state++;
                lbl_1_bss_9B8->scen[0].timer = 0;
                lbl_1_bss_9B8->scen[0].f0 = slot->rot.y;
                lbl_1_bss_9B8->scen[0].unk8 = 0x78;
                lbl_1_bss_9B8->scen[0].f1 = (f32) ((rand8() % 10) + 0x1E);
                if (lbl_1_bss_9B8->scen[0].f0 > -45.0f) {
                    lbl_1_bss_9B8->scen[0].f1 = -lbl_1_bss_9B8->scen[0].f1;
                    return;
                }
            }
            break;
        case 2:
            lbl_1_bss_9B8->scen[0].timer++;
            Hu3DMotionSpeedSet(slot->modelId, 0.4 + (0.5 * sin((3.141592653589793 * (f64) ((lbl_1_bss_9B8->scen[0].timer * 0x5A) / 40)) / 180.0)));
            if (lbl_1_bss_9B8->scen[0].timer == 0x28) {
                lbl_1_bss_9B8->scen[0].timer = 0;
                lbl_1_bss_9B8->scen[0].state++;
                return;
            }
            break;
        case 3:
            lbl_1_bss_9B8->scen[0].timer++;
            Hu3DMotionSpeedSet(slot->modelId, 0.8 + (0.2 * sin((3.141592653589793 * (f64) ((lbl_1_bss_9B8->scen[0].timer * 0xB4) / lbl_1_bss_9B8->scen[0].unk8)) / 180.0)));
            slot->rot.y = lbl_1_bss_9B8->scen[0].f0 + (lbl_1_bss_9B8->scen[0].f1 * sin((3.141592653589793 * (f64) ((lbl_1_bss_9B8->scen[0].timer * 0x5A) / lbl_1_bss_9B8->scen[0].unk8)) / 180.0));
            if (lbl_1_bss_9B8->scen[0].timer == lbl_1_bss_9B8->scen[0].unk8) {
                slot->rot.y = lbl_1_bss_9B8->scen[0].f0 + lbl_1_bss_9B8->scen[0].f1;
                lbl_1_bss_9B8->scen[0].state++;
                lbl_1_bss_9B8->scen[0].timer = 0;
                return;
            }
            break;
        case 4:
            lbl_1_bss_9B8->scen[0].timer++;
            Hu3DMotionSpeedSet(slot->modelId, 0.8 - (0.4 * sin((3.141592653589793 * (f64) ((lbl_1_bss_9B8->scen[0].timer * 0x5A) / 40)) / 180.0)));
            if (lbl_1_bss_9B8->scen[0].timer == 0x28) {
                lbl_1_bss_9B8->scen[0].timer = (rand8() % 120) + 0xB4;
                lbl_1_bss_9B8->scen[0].state = 1;
            }
            break;
        }
    }
}

static void fn_1_8F7C(void)
{
    M545Model *slot1 = &lbl_1_bss_9B8->models[0x18 + 1];
    M545Model *slot2 = &lbl_1_bss_9B8->models[0x18 + 2];

    if (lbl_1_bss_9B8->scen[1].flag == 0) {
        slot1->rot.y = 30.0f;
        slot2->rot.y = 30.0f;
        switch (lbl_1_bss_9B8->scen[1].state) {
        case 0:
            if (lbl_1_bss_9B8->scen[0].state == 2) {
                lbl_1_bss_9B8->scen[1].timer = 0;
                lbl_1_bss_9B8->scen[1].state++;
                lbl_1_bss_9B8->scen[1].f0 = 20.0f;
                lbl_1_bss_9B8->scen[1].f1 = 5.0f;
                lbl_1_bss_9B8->scen[1].f2 = -5.0f;
                return;
            }
            break;
        case 1:
            lbl_1_bss_9B8->scen[1].timer++;
            slot1->rot.y = (f32) (30.0 + ((f64) lbl_1_bss_9B8->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_9B8->scen[1].timer) * lbl_1_bss_9B8->scen[1].f1)) / 180.0)));
            slot2->rot.y = (f32) (30.0 + ((f64) lbl_1_bss_9B8->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_9B8->scen[1].timer) * lbl_1_bss_9B8->scen[1].f2)) / 180.0)));
            if (lbl_1_bss_9B8->scen[0].state == 4) {
                lbl_1_bss_9B8->scen[1].state++;
                lbl_1_bss_9B8->scen[1].unk8 = 0;
                return;
            }
            break;
        case 2:
            lbl_1_bss_9B8->scen[1].timer++;
            lbl_1_bss_9B8->scen[1].unk8++;
            if (lbl_1_bss_9B8->scen[1].unk8 > 0x28) {
                lbl_1_bss_9B8->scen[1].unk8 = 0x28;
            }
            lbl_1_bss_9B8->scen[1].f0 = (f32) (20.0 - (20.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_9B8->scen[1].unk8 * 0x5A) / 40)) / 180.0)));
            slot1->rot.y = (f32) (30.0 + ((f64) lbl_1_bss_9B8->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_9B8->scen[1].timer) * lbl_1_bss_9B8->scen[1].f1)) / 180.0)));
            slot2->rot.y = (f32) (30.0 + ((f64) lbl_1_bss_9B8->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_9B8->scen[1].timer) * lbl_1_bss_9B8->scen[1].f2)) / 180.0)));
            if (lbl_1_bss_9B8->scen[0].state == 1) {
                lbl_1_bss_9B8->scen[1].state = 0;
            }
            break;
        }
    }
}

static void fn_1_94C8(void)
{
    M545Model *slot4 = &lbl_1_bss_9B8->models[0x18 + 4];
    M545Model *slot5 = &lbl_1_bss_9B8->models[0x18 + 5];
    Mtx sp38;
    Mtx sp8;

    if (lbl_1_bss_9B8->scen[2].flag == 0) {
        PSMTXIdentity(sp38);
        PSMTXRotRad(sp8, 'y', -0.7853982f);
        PSMTXConcat(sp38, sp8, sp38);
        slot4->rot.y = 30.0f;
        switch (lbl_1_bss_9B8->scen[2].state) {
        case 0:
            slot5->rot.y = -45.0f;
            if (lbl_1_bss_9B8->scen[0].state == 2) {
                lbl_1_bss_9B8->scen[2].f0 = 10.0f;
                lbl_1_bss_9B8->scen[2].f1 = 5.0f;
                lbl_1_bss_9B8->scen[2].timer = 0;
                lbl_1_bss_9B8->scen[2].state++;
            }
            break;
        case 1:
            lbl_1_bss_9B8->scen[2].timer++;
            lbl_1_bss_9B8->scen[2].f1 = (f32) (5.0 + (5.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_9B8->scen[2].timer * 0x5A) / 40)) / 180.0)));
            slot4->rot.x = (f32) ((f64) lbl_1_bss_9B8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_9B8->scen[2].timer) * lbl_1_bss_9B8->scen[2].f1)) / 180.0));
            PSMTXRotRad(sp8, 'z', (f32) (0.01745329238474369 * ((f64) lbl_1_bss_9B8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_9B8->scen[2].timer) * lbl_1_bss_9B8->scen[2].f1)) / 180.0))));
            PSMTXConcat(sp38, sp8, sp38);
            Hu3DMtxRotGet(sp38, &slot5->rot);
            if (lbl_1_bss_9B8->scen[0].state == 3) {
                lbl_1_bss_9B8->scen[2].f1 = 10.0f;
                lbl_1_bss_9B8->scen[2].state++;
            }
            break;
        case 2:
            lbl_1_bss_9B8->scen[2].timer++;
            slot4->rot.x = (f32) ((f64) lbl_1_bss_9B8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_9B8->scen[2].timer) * lbl_1_bss_9B8->scen[2].f1)) / 180.0));
            PSMTXRotRad(sp8, 'z', (f32) (0.01745329238474369 * ((f64) lbl_1_bss_9B8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_9B8->scen[2].timer) * lbl_1_bss_9B8->scen[2].f1)) / 180.0))));
            PSMTXConcat(sp38, sp8, sp38);
            Hu3DMtxRotGet(sp38, &slot5->rot);
            if (lbl_1_bss_9B8->scen[0].state == 4) {
                lbl_1_bss_9B8->scen[2].state++;
                lbl_1_bss_9B8->scen[2].unk8 = 0;
            }
            break;
        case 3:
            lbl_1_bss_9B8->scen[2].unk8++;
            lbl_1_bss_9B8->scen[2].timer++;
            if (lbl_1_bss_9B8->scen[2].unk8 > 0x28) {
                lbl_1_bss_9B8->scen[2].unk8 = 0x28;
            }
            lbl_1_bss_9B8->scen[2].f0 = (f32) (10.0 - (5.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_9B8->scen[2].unk8 * 0x5A) / 40)) / 180.0)));
            slot4->rot.x = (f32) ((f64) lbl_1_bss_9B8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_9B8->scen[2].timer) * lbl_1_bss_9B8->scen[2].f1)) / 180.0));
            PSMTXRotRad(sp8, 'z', (f32) (0.01745329238474369 * ((f64) lbl_1_bss_9B8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_9B8->scen[2].timer) * lbl_1_bss_9B8->scen[2].f1)) / 180.0))));
            PSMTXConcat(sp38, sp8, sp38);
            Hu3DMtxRotGet(sp38, &slot5->rot);
            WRAP360(slot4->rot.x);
            if (lbl_1_bss_9B8->scen[0].state == 1 && (slot4->rot.x >= 359.0f || slot4->rot.x <= 1.0f)) {
                lbl_1_bss_9B8->scen[2].f0 = 0.0f;
                slot4->rot.x = 0.0f;
                slot5->rot.x = 0.0f;
                slot5->rot.y = -45.0f;
                slot5->rot.z = 0.0f;
                lbl_1_bss_9B8->scen[2].state = 0;
            }
            break;
        }
        WRAP360(slot4->rot.x);
    }
}

static void fn_1_9DAC(void)
{
    M545Model *slot6 = &lbl_1_bss_9B8->models[0x18 + 6];
    M545Model *slot8 = &lbl_1_bss_9B8->models[0x18 + 8];

    switch (lbl_1_bss_9B8->scen[3].state) {
    case 0:
        if (lbl_1_bss_9B8->scen[0].state == 2) {
            lbl_1_bss_9B8->scen[3].timer = 0;
            if (lbl_1_bss_9B8->scen[3].f0 == 0.0f) {
                lbl_1_bss_9B8->scen[3].state++;
                lbl_1_bss_9B8->scen[3].timer = 0;
                lbl_1_bss_9B8->scen[3].f0 = 15.0f;
                lbl_1_bss_9B8->scen[3].f2 = (f32) (((rand8() % 16) * 0x19) - 0x28A);
                slot6->rot.z = 0.0f;
                slot6->pos.x = -1000.0f;
            } else {
                lbl_1_bss_9B8->scen[3].state = 4;
                lbl_1_bss_9B8->scen[3].f0 = 10.0f;
                lbl_1_bss_9B8->scen[3].f2 = (f32) (((rand8() % 16) * 0x19) - 0x28A);
                slot6->rot.z = 0.0f;
                slot6->pos.x = -1000.0f;
            }
            lbl_1_bss_9B8->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_9B8->scen[3].f0) / 360.0f);
        }
        break;
    case 1:
        slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_9B8->scen[3].f0);
        slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_9B8->scen[3].f1);
        if (slot6->pos.x >= lbl_1_bss_9B8->scen[3].f2) {
            lbl_1_bss_9B8->scen[3].state++;
        }
        break;
    case 2:
        lbl_1_bss_9B8->scen[3].timer++;
        lbl_1_bss_9B8->scen[3].f0 = (f32) (7.5 + (7.5 * cos((3.141592653589793 * (f64) lbl_1_bss_9B8->scen[3].timer) / 180.0)));
        lbl_1_bss_9B8->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_9B8->scen[3].f0) / 360.0f);
        slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_9B8->scen[3].f0);
        slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_9B8->scen[3].f1);
        if (lbl_1_bss_9B8->scen[3].timer >= 0x5A) {
            lbl_1_bss_9B8->scen[3].state++;
        }
        break;
    case 3:
        lbl_1_bss_9B8->scen[3].timer++;
        if (lbl_1_bss_9B8->scen[3].timer >= 0xB4) {
            lbl_1_bss_9B8->scen[3].timer = 0xB4;
        }
        lbl_1_bss_9B8->scen[3].f0 = (f32) (7.5 - (7.5 * cos((3.141592653589793 * (f64) lbl_1_bss_9B8->scen[3].timer) / 180.0)));
        lbl_1_bss_9B8->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_9B8->scen[3].f0) / 360.0f);
        if (slot6->pos.x < 1000.0f) {
            slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_9B8->scen[3].f0);
            slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_9B8->scen[3].f1);
        } else if (lbl_1_bss_9B8->scen[0].state == 1) {
            lbl_1_bss_9B8->scen[3].state = 0;
        }
        break;
    case 4:
        lbl_1_bss_9B8->scen[3].timer++;
        if (lbl_1_bss_9B8->scen[3].timer >= 0x14) {
            slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_9B8->scen[3].f0);
            slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_9B8->scen[3].f1);
            if (slot6->pos.x >= lbl_1_bss_9B8->scen[3].f2) {
                lbl_1_bss_9B8->scen[3].state++;
                lbl_1_bss_9B8->scen[3].timer = 0;
            }
        }
        break;
    case 5:
        lbl_1_bss_9B8->scen[3].timer++;
        lbl_1_bss_9B8->scen[3].f0 = (f32) (10.0 * cos((3.141592653589793 * (f64) lbl_1_bss_9B8->scen[3].timer) / 180.0));
        lbl_1_bss_9B8->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_9B8->scen[3].f0) / 360.0f);
        slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_9B8->scen[3].f0);
        slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_9B8->scen[3].f1);
        if (lbl_1_bss_9B8->scen[3].timer == 0x5A) {
            lbl_1_bss_9B8->scen[3].state++;
            lbl_1_bss_9B8->scen[3].timer = 0;
        }
        break;
    case 6:
        if (lbl_1_bss_9B8->scen[0].state == 2) {
            lbl_1_bss_9B8->scen[3].state++;
        }
        break;
    case 7:
        lbl_1_bss_9B8->scen[3].timer++;
        if (lbl_1_bss_9B8->scen[3].timer >= 0x96) {
            lbl_1_bss_9B8->scen[3].timer = 0x96;
        }
        if (lbl_1_bss_9B8->scen[3].timer >= 0x3C) {
            lbl_1_bss_9B8->scen[3].f0 = (f32) (10.0 * sin((3.141592653589793 * (f64) (lbl_1_bss_9B8->scen[3].timer - 0x3C)) / 180.0));
            lbl_1_bss_9B8->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_9B8->scen[3].f0) / 360.0f);
            if (slot6->pos.x < 1000.0f) {
                if (lbl_1_bss_9B8->scen[3].timer >= 0x46) {
                    slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_9B8->scen[3].f0);
                }
                slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_9B8->scen[3].f1);
            } else if (lbl_1_bss_9B8->scen[0].state == 1) {
                lbl_1_bss_9B8->scen[3].state = 0;
                lbl_1_bss_9B8->scen[3].f0 = 0.0f;
            }
        }
        break;
    }
    slot8->pos.x = slot6->pos.x;
    slot8->pos.y = (f32) (slot6->pos.y - 40.0f);
    slot8->pos.z = slot6->pos.z;
}

static void fn_1_A7B8(void)
{
    M545Model *slot = &lbl_1_bss_9B8->models[0x18 + 7];

    switch (lbl_1_bss_9B8->scen[4].state) {
    case 0:
        if (lbl_1_bss_9B8->scen[0].state == 2) {
            lbl_1_bss_9B8->scen[4].state++;
            lbl_1_bss_9B8->scen[4].timer = 0;
            Hu3DMotionSpeedSet(slot->modelId, 0.5f);
            Hu3DMotionTimeSet(slot->modelId, 0.0f);
        }
        break;
    case 1:
        lbl_1_bss_9B8->scen[4].timer++;
        slot->pos.x = (f32) (((lbl_1_bss_9B8->scen[4].timer * 0xFA0) / 200) - 0x7D0);
        if (lbl_1_bss_9B8->scen[4].timer == 0xC8) {
            lbl_1_bss_9B8->scen[4].state++;
        }
        break;
    case 2:
        if (lbl_1_bss_9B8->scen[0].state == 1) {
            lbl_1_bss_9B8->scen[4].state = 0;
        }
        break;
    }
}
