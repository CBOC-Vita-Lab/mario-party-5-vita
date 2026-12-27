#define _MATH_H
#include "REL/m544Dll.h"
#include "game/frand.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/hsfex.h"
#include <string.h>

// Work struct pointer (set by fn_1_9EF8; points at lbl_1_bss_12EC).
// The per-player records (pl[], stride 0x1C) and animation records (anim[], stride 0x54)
// are reached through STAGE_P/STAGE_S with byte offsets, exactly as the original indexes them.
// NOTE: those offsets assume 4-byte pointers (true on GameCube and on the Vita).
static M544Work *lbl_1_bss_918;

#define STAGE_P(type, i, off) (*(type *) ((u8 *) lbl_1_bss_918 + (i) * 0x1C + (off)))
#define STAGE_S(type, i, stride, off) (*(type *) ((u8 *) lbl_1_bss_918 + (i) * (stride) + (off)))

typedef struct M544StageVec {
    f32 x;
    f32 y;
    f32 z;
} M544StageVec;

// Stage start positions for the 12 model slots
static M544StageVec lbl_1_data_418[0xC] = {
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

// Engine random generator (src/game/main.c); signed, so % 2 compiles as in the original.
int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration
double sin(double);
double cos(double);

#define WRAP360(v)                  \
    for (;;) {                      \
        if ((v) >= 360.0f) {        \
            (v) -= 360.0f;          \
        } else {                    \
            break;                  \
        }                           \
    }

static void fn_1_B384(void);
static void fn_1_B990(void);
static void fn_1_BEDC(void);
static void fn_1_C7C0(void);
static void fn_1_D1CC(void);

static void (*lbl_1_data_4A8[5])(void) = { fn_1_B384, fn_1_B990, fn_1_BEDC, fn_1_C7C0, fn_1_D1CC };

void fn_1_9EF8(void *work, M544Model *models, s32 *data)
{
    s16 j;
    s16 i;
    s16 grp;

    lbl_1_bss_918 = work;
    memset(lbl_1_bss_918, 0, 0x2E8);
    lbl_1_bss_918->models = models;
    lbl_1_bss_918->data = data;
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

void fn_1_A144(s16 arg0)
{
    s16 i;
    s16 k;
    HU3DMODELID modelId;

    lbl_1_bss_918->stageMode = arg0;
    for (i = 0; i < 0xC; i++) {
        k = i + 0x14;
        modelId = lbl_1_bss_918->models[k].modelId = Hu3DModelCreate(HuDataSelHeapReadNum((lbl_1_bss_918->data + 0xD)[i], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(modelId, 1);
        Hu3DModelCameraSet(modelId, 1);
        Hu3DModelLayerSet(modelId, 0);
        Hu3DModelPosSetV(modelId, (HuVecF *) &lbl_1_data_418[i]);
        Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
        Hu3DMotionSpeedSet(modelId, 0.0f);
        Hu3DMotionTimeSet(modelId, 0.0f);
        Hu3DModelAttrSet(modelId, 0x40000001);
        lbl_1_bss_918->models[k].pos.x = lbl_1_data_418[i].x;
        lbl_1_bss_918->models[k].pos.y = lbl_1_data_418[i].y;
        lbl_1_bss_918->models[k].pos.z = lbl_1_data_418[i].z;
        lbl_1_bss_918->models[k].rot.x = 0.0f;
        lbl_1_bss_918->models[k].rot.y = 0.0f;
        lbl_1_bss_918->models[k].rot.z = 0.0f;
        Hu3DModelAttrReset(modelId, 1);
        if (i == 0) {
            Hu3DModelShadowMapSet(modelId);
        }
    }
}

void fn_1_A3F0(s16 plNo, s32 *tbl)
{
    lbl_1_bss_918->motData[plNo] = tbl;
}

void fn_1_A410(s16 plNo, s16 *tbl)
{
    lbl_1_bss_918->motId[plNo] = tbl;
}

// character models are reached with a byte offset (0x380 = index 0x20)
#define CHM(i) (((M544Model *) ((u8 *) lbl_1_bss_918->models + (i) * 0x1C + 0x380))->modelId)
#define STAGE_MDL(k) (lbl_1_bss_918->models[k].modelId)

void fn_1_A430(void)
{
    s32 i;
    M544Anim *anim;

    for (i = 0; i < 2; i++) {
        CHM(i) = CharModelCreate(STAGE_P(s16, i, 6), 1);
        Hu3DModelPosSet(CHM(i), -150.0f + 300.0f * i, 100.0f, 0.0f);
        CharModelFxFlagSet(STAGE_P(s16, i, 6), 1);
        Hu3DModelLayerSet(lbl_1_bss_918->models[i].modelId, 0);
        Hu3DModelShadowSet(CHM(i));
        CharModelStepFxSet(STAGE_P(s16, i, 6), 1);
        CharModelFxFlagSet(STAGE_P(s16, i, 6), 0);
        anim = &lbl_1_bss_918->anim[i];
        anim->motNo = 4;
        anim->speed = 1.0f;
        anim->attr = 0x40000001;
        anim->attrReset = 0;
        anim->time = 0.0f;
    }
    lbl_1_bss_918->models[0x22].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_918->data[0x19], 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_918->models[0x22].modelId, 1);
    Hu3DModelCameraSet(lbl_1_bss_918->models[0x22].modelId, 1);
    Hu3DModelLayerSet(lbl_1_bss_918->models[0x22].modelId, 2);
    Hu3DModelShadowSet(lbl_1_bss_918->models[0x22].modelId);
    Hu3DModelAmbSet(lbl_1_bss_918->models[0x22].modelId, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(lbl_1_bss_918->models[0x22].modelId, 1);
    anim = &lbl_1_bss_918->anim[2];
    anim->motNo = 0;
    anim->speed = 1.0f;
    anim->attr = 0x40000001;
    anim->attrReset = 0;
    anim->time = 0.0f;
    lbl_1_bss_918->models[0x20].pos.x = -300.0f;
    lbl_1_bss_918->models[0x20].pos.y = 100.0f;
    lbl_1_bss_918->models[0x20].pos.z = -240.0f;
    lbl_1_bss_918->models[0x20].rot.x = 0.0f;
    lbl_1_bss_918->models[0x20].rot.y = 90.0f;
    lbl_1_bss_918->models[0x20].rot.z = 0.0f;
    lbl_1_bss_918->models[0x21].pos.x = 300.0f;
    lbl_1_bss_918->models[0x21].pos.y = 100.0f;
    lbl_1_bss_918->models[0x21].pos.z = -240.0f;
    lbl_1_bss_918->models[0x21].rot.x = 0.0f;
    lbl_1_bss_918->models[0x21].rot.y = -90.0f;
    lbl_1_bss_918->models[0x21].rot.z = 0.0f;
    lbl_1_bss_918->models[0x22].pos.x = -0.0f;
    lbl_1_bss_918->models[0x22].pos.y = 100.0f;
    lbl_1_bss_918->models[0x22].pos.z = -400.0f;
    lbl_1_bss_918->models[0x22].rot.x = 0.0f;
    lbl_1_bss_918->models[0x22].rot.y = 0.0f;
    lbl_1_bss_918->models[0x22].rot.z = 0.0f;
}

void fn_1_A9A4(OMOBJ *obj)
{
    s32 i;
    s32 magX;
    s32 deadX;


    for (i = 0; i < 2; i++) {
        if (STAGE_P(s16, i, 8) != 0) {
            memset((u8 *) lbl_1_bss_918 + i * 0x1C + 0xC, 0, 0x14);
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

void fn_1_ADBC(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            lbl_1_bss_918->motId[i][j] = CharMotionCreate(STAGE_P(s16, i, 6), lbl_1_bss_918->motData[i][j]);
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_918->jointMot[i] = Hu3DJointMotion(lbl_1_bss_918->models[0x22].modelId, HuDataSelHeapReadNum(lbl_1_bss_918->jointData[i], 0x10000000, HEAP_MODEL));
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_918->anim[i].motPrev = -1;
        lbl_1_bss_918->anim[i].speedPrev = -1.0f;
    }
}

void fn_1_AF60(OMOBJ *obj)
{
    s16 i;
    s16 k;
    M544Anim *anim;

    for (i = 0; i < 3; i++) {
        anim = (M544Anim *) ((u8 *) lbl_1_bss_918 + i * 0x54 + 0x74);
        k = i + 0x20;
        if (anim->motNo != anim->motPrev) {
            Hu3DMotionSet(STAGE_MDL(k), STAGE_S(s16 *, i, 4, 0x68)[anim->motNo]);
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
            anim->attrReset = ~anim->attrReset;
            anim->attrPrev = anim->attr = anim->attr & anim->attrReset;
            anim->attrReset = 0;
        }
        if (anim->time != anim->timePrev) {
            Hu3DMotionTimeSet(STAGE_MDL(k), anim->time);
        }
        switch (anim->shiftState) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(STAGE_MDL(k), STAGE_S(s16 *, i, 4, 0x68)[anim->shiftMot], anim->shiftSpeed, anim->shiftLen, anim->shiftAttr);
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
                break;
        }
        anim->time = Hu3DMotionTimeGet(STAGE_MDL(k));
        anim->timePrev = anim->time;
        anim->endFlag = Hu3DMotionEndCheck(STAGE_MDL(k));
        if (anim->endFlag != 0 && anim->reqFlag != 0) {
            anim->endFlag = 0;
            anim->reqFlag = 0;
            anim->motNo = anim->reqMot;
            anim->time = anim->reqTime;
            anim->attr = anim->reqAttr;
            anim->attrReset = anim->reqAttrReset;
        }
    }
}


void fn_1_B318(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        lbl_1_data_4A8[i]();
    }
}

void fn_1_B36C(void);

void fn_1_B36C(void)
{
    lbl_1_bss_918->scen[0].timer = 0;
}

static void fn_1_B384(void)
{
    M544Model *slot = &lbl_1_bss_918->models[0x14 + 3];

    if (lbl_1_bss_918->scen[0].unk0 == 0) {
        switch (lbl_1_bss_918->scen[0].state) {
        case 0:
            lbl_1_bss_918->scen[0].timer = 0x2710;
            lbl_1_bss_918->scen[0].state = 1;
            lbl_1_bss_918->scen[0].f1 = 0.4f;
            Hu3DMotionSpeedSet(slot->modelId, lbl_1_bss_918->scen[0].f1);
            slot->rot.y = -60.0f;
            return;
        case 1:
            if (lbl_1_bss_918->scen[0].timer-- < 0) {
                lbl_1_bss_918->scen[0].state++;
                lbl_1_bss_918->scen[0].timer = 0;
                lbl_1_bss_918->scen[0].f0 = slot->rot.y;
                lbl_1_bss_918->scen[0].unk8 = 0x78;
                lbl_1_bss_918->scen[0].f1 = (f32) ((rand8() % 10) + 0x1E);
                if (lbl_1_bss_918->scen[0].f0 > -45.0f) {
                    lbl_1_bss_918->scen[0].f1 = -lbl_1_bss_918->scen[0].f1;
                    return;
                }
            }
            break;
        case 2:
            lbl_1_bss_918->scen[0].timer++;
            Hu3DMotionSpeedSet(slot->modelId, 0.4 + (0.5 * sin((3.141592653589793 * (f64) ((lbl_1_bss_918->scen[0].timer * 0x5A) / 40)) / 180.0)));
            if (lbl_1_bss_918->scen[0].timer == 0x28) {
                lbl_1_bss_918->scen[0].timer = 0;
                lbl_1_bss_918->scen[0].state++;
                return;
            }
            break;
        case 3:
            lbl_1_bss_918->scen[0].timer++;
            Hu3DMotionSpeedSet(slot->modelId, 0.8 + (0.2 * sin((3.141592653589793 * (f64) ((lbl_1_bss_918->scen[0].timer * 0xB4) / lbl_1_bss_918->scen[0].unk8)) / 180.0)));
            slot->rot.y = lbl_1_bss_918->scen[0].f0 + (lbl_1_bss_918->scen[0].f1 * sin((3.141592653589793 * (f64) ((lbl_1_bss_918->scen[0].timer * 0x5A) / lbl_1_bss_918->scen[0].unk8)) / 180.0));
            if (lbl_1_bss_918->scen[0].timer == lbl_1_bss_918->scen[0].unk8) {
                slot->rot.y = lbl_1_bss_918->scen[0].f0 + lbl_1_bss_918->scen[0].f1;
                lbl_1_bss_918->scen[0].state++;
                lbl_1_bss_918->scen[0].timer = 0;
                return;
            }
            break;
        case 4:
            lbl_1_bss_918->scen[0].timer++;
            Hu3DMotionSpeedSet(slot->modelId, 0.8 - (0.4 * sin((3.141592653589793 * (f64) ((lbl_1_bss_918->scen[0].timer * 0x5A) / 40)) / 180.0)));
            if (lbl_1_bss_918->scen[0].timer == 0x28) {
                lbl_1_bss_918->scen[0].timer = (rand8() % 120) + 0xB4;
                lbl_1_bss_918->scen[0].state = 1;
            }
            break;
        }
    }
}

static void fn_1_B990(void)
{
    M544Model *slot1 = &lbl_1_bss_918->models[0x14 + 1];
    M544Model *slot2 = &lbl_1_bss_918->models[0x14 + 2];

    if (lbl_1_bss_918->scen[1].unk0 == 0) {
        slot1->rot.y = 30.0f;
        slot2->rot.y = 30.0f;
        switch (lbl_1_bss_918->scen[1].state) {
        case 0:
            if (lbl_1_bss_918->scen[0].state == 2) {
                lbl_1_bss_918->scen[1].timer = 0;
                lbl_1_bss_918->scen[1].state++;
                lbl_1_bss_918->scen[1].f0 = 20.0f;
                lbl_1_bss_918->scen[1].f1 = 5.0f;
                lbl_1_bss_918->scen[1].f2 = -5.0f;
                return;
            }
            break;
        case 1:
            lbl_1_bss_918->scen[1].timer++;
            slot1->rot.y = (f32) (30.0 + ((f64) lbl_1_bss_918->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_918->scen[1].timer) * lbl_1_bss_918->scen[1].f1)) / 180.0)));
            slot2->rot.y = (f32) (30.0 + ((f64) lbl_1_bss_918->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_918->scen[1].timer) * lbl_1_bss_918->scen[1].f2)) / 180.0)));
            if (lbl_1_bss_918->scen[0].state == 4) {
                lbl_1_bss_918->scen[1].state++;
                lbl_1_bss_918->scen[1].unk8 = 0;
                return;
            }
            break;
        case 2:
            lbl_1_bss_918->scen[1].timer++;
            lbl_1_bss_918->scen[1].unk8++;
            if (lbl_1_bss_918->scen[1].unk8 > 0x28) {
                lbl_1_bss_918->scen[1].unk8 = 0x28;
            }
            lbl_1_bss_918->scen[1].f0 = (f32) (20.0 - (20.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_918->scen[1].unk8 * 0x5A) / 40)) / 180.0)));
            slot1->rot.y = (f32) (30.0 + ((f64) lbl_1_bss_918->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_918->scen[1].timer) * lbl_1_bss_918->scen[1].f1)) / 180.0)));
            slot2->rot.y = (f32) (30.0 + ((f64) lbl_1_bss_918->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_918->scen[1].timer) * lbl_1_bss_918->scen[1].f2)) / 180.0)));
            if (lbl_1_bss_918->scen[0].state == 1) {
                lbl_1_bss_918->scen[1].state = 0;
            }
            break;
        }
    }
}

static void fn_1_BEDC(void)
{
    M544Model *slot4 = &lbl_1_bss_918->models[0x14 + 4];
    M544Model *slot5 = &lbl_1_bss_918->models[0x14 + 5];
    Mtx sp38;
    Mtx sp8;

    if (lbl_1_bss_918->scen[2].unk0 == 0) {
        PSMTXIdentity(sp38);
        PSMTXRotRad(sp8, 'y', -0.7853982f);
        PSMTXConcat(sp38, sp8, sp38);
        slot4->rot.y = 30.0f;
        switch (lbl_1_bss_918->scen[2].state) {
        case 0:
            slot5->rot.y = -45.0f;
            if (lbl_1_bss_918->scen[0].state == 2) {
                lbl_1_bss_918->scen[2].f0 = 10.0f;
                lbl_1_bss_918->scen[2].f1 = 5.0f;
                lbl_1_bss_918->scen[2].timer = 0;
                lbl_1_bss_918->scen[2].state++;
            }
            break;
        case 1:
            lbl_1_bss_918->scen[2].timer++;
            lbl_1_bss_918->scen[2].f1 = (f32) (5.0 + (5.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_918->scen[2].timer * 0x5A) / 40)) / 180.0)));
            slot4->rot.x = (f32) ((f64) lbl_1_bss_918->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_918->scen[2].timer) * lbl_1_bss_918->scen[2].f1)) / 180.0));
            PSMTXRotRad(sp8, 'z', (f32) (0.01745329238474369 * ((f64) lbl_1_bss_918->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_918->scen[2].timer) * lbl_1_bss_918->scen[2].f1)) / 180.0))));
            PSMTXConcat(sp38, sp8, sp38);
            Hu3DMtxRotGet(sp38, &slot5->rot);
            if (lbl_1_bss_918->scen[0].state == 3) {
                lbl_1_bss_918->scen[2].f1 = 10.0f;
                lbl_1_bss_918->scen[2].state++;
            }
            break;
        case 2:
            lbl_1_bss_918->scen[2].timer++;
            slot4->rot.x = (f32) ((f64) lbl_1_bss_918->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_918->scen[2].timer) * lbl_1_bss_918->scen[2].f1)) / 180.0));
            PSMTXRotRad(sp8, 'z', (f32) (0.01745329238474369 * ((f64) lbl_1_bss_918->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_918->scen[2].timer) * lbl_1_bss_918->scen[2].f1)) / 180.0))));
            PSMTXConcat(sp38, sp8, sp38);
            Hu3DMtxRotGet(sp38, &slot5->rot);
            if (lbl_1_bss_918->scen[0].state == 4) {
                lbl_1_bss_918->scen[2].state++;
                lbl_1_bss_918->scen[2].unk8 = 0;
            }
            break;
        case 3:
            lbl_1_bss_918->scen[2].unk8++;
            lbl_1_bss_918->scen[2].timer++;
            if (lbl_1_bss_918->scen[2].unk8 > 0x28) {
                lbl_1_bss_918->scen[2].unk8 = 0x28;
            }
            lbl_1_bss_918->scen[2].f0 = (f32) (10.0 - (5.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_918->scen[2].unk8 * 0x5A) / 40)) / 180.0)));
            slot4->rot.x = (f32) ((f64) lbl_1_bss_918->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_918->scen[2].timer) * lbl_1_bss_918->scen[2].f1)) / 180.0));
            PSMTXRotRad(sp8, 'z', (f32) (0.01745329238474369 * ((f64) lbl_1_bss_918->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_918->scen[2].timer) * lbl_1_bss_918->scen[2].f1)) / 180.0))));
            PSMTXConcat(sp38, sp8, sp38);
            Hu3DMtxRotGet(sp38, &slot5->rot);
            WRAP360(slot4->rot.x);
            if (lbl_1_bss_918->scen[0].state == 1 && (slot4->rot.x >= 359.0f || slot4->rot.x <= 1.0f)) {
                lbl_1_bss_918->scen[2].f0 = 0.0f;
                slot4->rot.x = 0.0f;
                slot5->rot.x = 0.0f;
                slot5->rot.y = -45.0f;
                slot5->rot.z = 0.0f;
                lbl_1_bss_918->scen[2].state = 0;
            }
            break;
        }
        WRAP360(slot4->rot.x);
    }
}

static void fn_1_C7C0(void)
{
    M544Model *slot6 = &lbl_1_bss_918->models[0x14 + 6];
    M544Model *slot8 = &lbl_1_bss_918->models[0x14 + 8];

    switch (lbl_1_bss_918->scen[3].state) {
    case 0:
        if (lbl_1_bss_918->scen[0].state == 2) {
            lbl_1_bss_918->scen[3].timer = 0;
            if (lbl_1_bss_918->scen[3].f0 == 0.0f) {
                lbl_1_bss_918->scen[3].state++;
                lbl_1_bss_918->scen[3].timer = 0;
                lbl_1_bss_918->scen[3].f0 = 15.0f;
                lbl_1_bss_918->scen[3].f2 = (f32) (((rand8() % 16) * 0x19) - 0x28A);
                slot6->rot.z = 0.0f;
                slot6->pos.x = -1000.0f;
            } else {
                lbl_1_bss_918->scen[3].state = 4;
                lbl_1_bss_918->scen[3].f0 = 10.0f;
                lbl_1_bss_918->scen[3].f2 = (f32) (((rand8() % 16) * 0x19) - 0x28A);
                slot6->rot.z = 0.0f;
                slot6->pos.x = -1000.0f;
            }
            lbl_1_bss_918->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_918->scen[3].f0) / 360.0f);
        }
        break;
    case 1:
        slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_918->scen[3].f0);
        slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_918->scen[3].f1);
        if (slot6->pos.x >= lbl_1_bss_918->scen[3].f2) {
            lbl_1_bss_918->scen[3].state++;
        }
        break;
    case 2:
        lbl_1_bss_918->scen[3].timer++;
        lbl_1_bss_918->scen[3].f0 = (f32) (7.5 + (7.5 * cos((3.141592653589793 * (f64) lbl_1_bss_918->scen[3].timer) / 180.0)));
        lbl_1_bss_918->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_918->scen[3].f0) / 360.0f);
        slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_918->scen[3].f0);
        slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_918->scen[3].f1);
        if (lbl_1_bss_918->scen[3].timer >= 0x5A) {
            lbl_1_bss_918->scen[3].state++;
        }
        break;
    case 3:
        lbl_1_bss_918->scen[3].timer++;
        if (lbl_1_bss_918->scen[3].timer >= 0xB4) {
            lbl_1_bss_918->scen[3].timer = 0xB4;
        }
        lbl_1_bss_918->scen[3].f0 = (f32) (7.5 - (7.5 * cos((3.141592653589793 * (f64) lbl_1_bss_918->scen[3].timer) / 180.0)));
        lbl_1_bss_918->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_918->scen[3].f0) / 360.0f);
        if (slot6->pos.x < 1000.0f) {
            slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_918->scen[3].f0);
            slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_918->scen[3].f1);
        } else if (lbl_1_bss_918->scen[0].state == 1) {
            lbl_1_bss_918->scen[3].state = 0;
        }
        break;
    case 4:
        lbl_1_bss_918->scen[3].timer++;
        if (lbl_1_bss_918->scen[3].timer >= 0x14) {
            slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_918->scen[3].f0);
            slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_918->scen[3].f1);
            if (slot6->pos.x >= lbl_1_bss_918->scen[3].f2) {
                lbl_1_bss_918->scen[3].state++;
                lbl_1_bss_918->scen[3].timer = 0;
            }
        }
        break;
    case 5:
        lbl_1_bss_918->scen[3].timer++;
        lbl_1_bss_918->scen[3].f0 = (f32) (10.0 * cos((3.141592653589793 * (f64) lbl_1_bss_918->scen[3].timer) / 180.0));
        lbl_1_bss_918->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_918->scen[3].f0) / 360.0f);
        slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_918->scen[3].f0);
        slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_918->scen[3].f1);
        if (lbl_1_bss_918->scen[3].timer == 0x5A) {
            lbl_1_bss_918->scen[3].state++;
            lbl_1_bss_918->scen[3].timer = 0;
        }
        break;
    case 6:
        if (lbl_1_bss_918->scen[0].state == 2) {
            lbl_1_bss_918->scen[3].state++;
        }
        break;
    case 7:
        lbl_1_bss_918->scen[3].timer++;
        if (lbl_1_bss_918->scen[3].timer >= 0x96) {
            lbl_1_bss_918->scen[3].timer = 0x96;
        }
        if (lbl_1_bss_918->scen[3].timer >= 0x3C) {
            lbl_1_bss_918->scen[3].f0 = (f32) (10.0 * sin((3.141592653589793 * (f64) (lbl_1_bss_918->scen[3].timer - 0x3C)) / 180.0));
            lbl_1_bss_918->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_918->scen[3].f0) / 360.0f);
            if (slot6->pos.x < 1000.0f) {
                if (lbl_1_bss_918->scen[3].timer >= 0x46) {
                    slot6->rot.z = (f32) (slot6->rot.z - lbl_1_bss_918->scen[3].f0);
                }
                slot6->pos.x = (f32) (slot6->pos.x + lbl_1_bss_918->scen[3].f1);
            } else if (lbl_1_bss_918->scen[0].state == 1) {
                lbl_1_bss_918->scen[3].state = 0;
                lbl_1_bss_918->scen[3].f0 = 0.0f;
            }
        }
        break;
    }
    slot8->pos.x = slot6->pos.x;
    slot8->pos.y = (f32) (slot6->pos.y - 40.0f);
    slot8->pos.z = slot6->pos.z;
}


static void fn_1_D1CC(void)
{
    M544Model *slot = &lbl_1_bss_918->models[0x14 + 7];
    s16 vol;

    switch (lbl_1_bss_918->scen[4].state) {
    case 0:
        if (lbl_1_bss_918->scen[0].state == 2) {
            lbl_1_bss_918->scen[4].state++;
            lbl_1_bss_918->scen[4].timer = 0;
            Hu3DMotionSpeedSet(slot->modelId, 0.5f);
            Hu3DMotionTimeSet(slot->modelId, 0.0f);
            switch (lbl_1_bss_D0.unk38) {
            case 0:
                fn_1_4098(0, 0x7F, 0x24);
                break;
            case 1:
                fn_1_425C(0);
                lbl_1_bss_D0.unk38++;
                break;
            }
        }
        break;
    case 1:
        lbl_1_bss_918->scen[4].timer++;
        if (lbl_1_bss_D0.unk38 != 1) {
            vol = ((lbl_1_bss_918->scen[4].timer << 6) / 200) + 0x20;
            fn_1_4120(0, vol);
        }
        slot->pos.x = (f32) (((lbl_1_bss_918->scen[4].timer * 0xFA0) / 200) - 0x7D0);
        if (lbl_1_bss_918->scen[4].timer == 0xC8) {
            lbl_1_bss_918->scen[4].state++;
        }
        break;
    case 2:
        if (lbl_1_bss_918->scen[0].state == 1) {
            lbl_1_bss_918->scen[4].state = 0;
        }
        break;
    }
}
