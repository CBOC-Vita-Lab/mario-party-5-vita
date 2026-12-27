#include "REL/m555Dll.h"

#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/pad.h"
#include "game/charman.h"
#include <string.h>

// Player model records start at models + 0x127C (index 0xA9 of the table).
typedef struct M555ModelTbl_s {
    u8 pad[0xA9 * 0x1C]; // 0x00 models 0..0xA8
    M555Model pl[2];     // 0x127C models 0xA9, 0xAA
} M555ModelTbl;
#define PLMODEL(i) (((M555ModelTbl *)lbl_1_bss_3038->models)->pl[(i)])

// Pointer to the stage work struct (set by fn_1_1A9A4).
M555Work *lbl_1_bss_3038;

void fn_1_1A9A4(M555Work *work, M555Model *models, s32 *data)
{
    s16 tmp;
    s16 i;
    s16 j;

    lbl_1_bss_3038 = work;
    memset(lbl_1_bss_3038, 0, 0x2E8);
    lbl_1_bss_3038->models = models;
    lbl_1_bss_3038->data = data;
    i = 0;
    do {
        for (j = 0; j < 4; j++) {
            if (i == (tmp = GwPlayerConf[j].grp)) {
                lbl_1_bss_3038->pl[i].plIdx = j;
                i++;
                if (i >= 2) {
                    break;
                }
            }
        }
    } while (i < 2);
    for (j = 0; j < 2; j++) {
        lbl_1_bss_3038->pl[j].charNo = GwPlayerConf[lbl_1_bss_3038->pl[j].plIdx].charNo;
        lbl_1_bss_3038->pl[j].padNo = GwPlayerConf[lbl_1_bss_3038->pl[j].plIdx].padNo;
        tmp = GwPlayerConf[lbl_1_bss_3038->pl[j].plIdx].type;
        if (tmp != 0) {
            lbl_1_bss_3038->pl[j].dif = GwPlayerConf[lbl_1_bss_3038->pl[j].plIdx].dif + 1;
        }
    }
}

void fn_1_1ABF0(s16 mode)
{
    lbl_1_bss_3038->stageMode = mode;
}

void fn_1_1AC04(s16 idx, s32 *data)
{
    lbl_1_bss_3038->motData[idx] = data;
}

void fn_1_1AC24(s16 idx, s16 *ids)
{
    lbl_1_bss_3038->motId[idx] = ids;
}

void fn_1_1AC44(void)
{
    s32 i;
    M555Anim *anim;

    for (i = 0; i < 2; i++) {
        PLMODEL(i).modelId = CharModelCreate(lbl_1_bss_3038->pl[i].charNo, 2);
        Hu3DModelPosSet(PLMODEL(i).modelId, -150.0f + 300.0f * (f32)i, 100.0f, 0.0f);
        CharEffectLayerSet(0);
        CharModelFxFlagSet(lbl_1_bss_3038->pl[i].charNo, 0);
        anim = &lbl_1_bss_3038->anim[i];
        anim->motNo = 0;
        anim->speed = 1.0f;
        anim->attr = 0x40000001;
        anim->attrReset = 0;
        anim->time = 0.0f;
    }
    lbl_1_bss_3038->models[0xA9].pos.x = -200.0f;
    lbl_1_bss_3038->models[0xA9].pos.y = 0.0f;
    lbl_1_bss_3038->models[0xA9].pos.z = 0.0f;
    lbl_1_bss_3038->models[0xA9].rot.x = 0.0f;
    lbl_1_bss_3038->models[0xA9].rot.y = 180.0f;
    lbl_1_bss_3038->models[0xA9].rot.z = 0.0f;
    lbl_1_bss_3038->models[0xAA].pos.x = 200.0f;
    lbl_1_bss_3038->models[0xAA].pos.y = 0.0f;
    lbl_1_bss_3038->models[0xAA].pos.z = 0.0f;
    lbl_1_bss_3038->models[0xAA].rot.x = 0.0f;
    lbl_1_bss_3038->models[0xAA].rot.y = 180.0f;
    lbl_1_bss_3038->models[0xAA].rot.z = 0.0f;
}

void fn_1_1AF38(void)
{
    s32 i;
    s32 absX;
    s8 stkX;

    for (i = 0; i < 2; i++) {
        lbl_1_bss_3038->pl[i].btn = HuPadBtn[lbl_1_bss_3038->pl[i].padNo];
        lbl_1_bss_3038->pl[i].btnDown = HuPadBtnDown[lbl_1_bss_3038->pl[i].padNo];
        lbl_1_bss_3038->pl[i].btnRep = HuPadBtnRep[lbl_1_bss_3038->pl[i].padNo];
        lbl_1_bss_3038->pl[i].stkX = (s8) HuPadStkX[lbl_1_bss_3038->pl[i].padNo];
        if (lbl_1_bss_3038->pl[i].stkX >= 0) {
            absX = lbl_1_bss_3038->pl[i].stkX;
        } else {
            absX = -lbl_1_bss_3038->pl[i].stkX;
        }
        if (absX < 10) {
            stkX = 0;
        } else {
            stkX = lbl_1_bss_3038->pl[i].stkX;
        }
        lbl_1_bss_3038->pl[i].stkX = (s8) stkX;
        lbl_1_bss_3038->pl[i].stkY = (s8) HuPadStkY[lbl_1_bss_3038->pl[i].padNo];
        lbl_1_bss_3038->pl[i].subStkX = (s8) HuPadSubStkX[lbl_1_bss_3038->pl[i].padNo];
        lbl_1_bss_3038->pl[i].subStkY = (s8) HuPadSubStkY[lbl_1_bss_3038->pl[i].padNo];
        lbl_1_bss_3038->pl[i].trigL = HuPadTrigL[lbl_1_bss_3038->pl[i].padNo];
        lbl_1_bss_3038->pl[i].trigR = HuPadTrigR[lbl_1_bss_3038->pl[i].padNo];
        lbl_1_bss_3038->pl[i].dStk = HuPadDStk[lbl_1_bss_3038->pl[i].padNo];
        lbl_1_bss_3038->pl[i].dStkRep = HuPadDStkRep[lbl_1_bss_3038->pl[i].padNo];
    }
}

void fn_1_1B2F8(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            lbl_1_bss_3038->motId[i][j] = CharMotionCreate(lbl_1_bss_3038->pl[i].charNo, lbl_1_bss_3038->motData[i][j]);
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_3038->anim[i].motNo = 0;
        lbl_1_bss_3038->anim[i].motPrev = -1;
        lbl_1_bss_3038->anim[i].speed = 1.0f;
        lbl_1_bss_3038->anim[i].speedPrev = 0.0f;
        lbl_1_bss_3038->anim[i].attr = 0x40000001;
        lbl_1_bss_3038->anim[i].attrPrev = 0;
    }
}

void fn_1_1B4B0(void)
{
    s16 i;
    s16 id;
    M555Anim *anim;

    for (i = 0; i < 2; i++) {
        anim = &lbl_1_bss_3038->anim[i];
        id = i + 0xA9;
        if (anim->motNo != anim->motPrev) {
            Hu3DMotionSet(lbl_1_bss_3038->models[id].modelId, lbl_1_bss_3038->motId[i][anim->motNo]);
            anim->motPrev = anim->motNo;
            anim->maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_3038->models[id].modelId);
        }
        if (anim->speed != anim->speedPrev) {
            Hu3DMotionSpeedSet(lbl_1_bss_3038->models[id].modelId, anim->speed);
            anim->speedPrev = anim->speed;
        }
        if (anim->attr != anim->attrPrev) {
            Hu3DModelAttrSet(lbl_1_bss_3038->models[id].modelId, anim->attr);
            anim->attrPrev = anim->attr;
        }
        if (anim->attrReset != 0) {
            Hu3DModelAttrReset(lbl_1_bss_3038->models[id].modelId, anim->attrReset);
            anim->attrReset = ~anim->attrReset;
            anim->attrPrev = anim->attr = anim->attr & anim->attrReset;
            anim->attrReset = 0;
        }
        if (anim->time != anim->timePrev) {
            Hu3DMotionTimeSet(lbl_1_bss_3038->models[id].modelId, anim->time);
        }
        switch (anim->shiftState) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(lbl_1_bss_3038->models[id].modelId, lbl_1_bss_3038->motId[i][anim->shiftMot], anim->shiftSpeed, anim->shiftLen, anim->shiftAttr);
                anim->shiftMax = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_3038->models[id].modelId);
                anim->shiftState = 2;
                break;
            case 2:
                anim->shiftTime = Hu3DMotionShiftTimeGet(lbl_1_bss_3038->models[id].modelId);
                if ((anim->shiftAttr & 0x40000001) == 0) {
                    if (anim->shiftTime >= anim->shiftLen - 1.0f) {
                        anim->shiftState = 3;
                    }
                }
                break;
            case 3:
                anim->shiftState = 0;
                break;
        }
        anim->time = Hu3DMotionTimeGet(lbl_1_bss_3038->models[id].modelId);
        anim->timePrev = anim->time;
        anim->endFlag = Hu3DMotionEndCheck(lbl_1_bss_3038->models[id].modelId);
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

void fn_1_1B868(void)
{
}

void fn_1_1B86C(void)
{
}

void fn_1_1B870(void)
{
}

void fn_1_1B874(void)
{
}

void fn_1_1B878(void)
{
}

void fn_1_1B87C(void)
{
}

void fn_1_1B880(void)
{
}
