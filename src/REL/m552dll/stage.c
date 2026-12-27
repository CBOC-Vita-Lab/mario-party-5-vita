#define _MATH_H
#include "REL/m552dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "string.h"

void fn_1_B33C(M552Work *work, M552Model *models, s32 *data);
void fn_1_B588(s16 arg0);
void fn_1_B810(s32 *dst, s32 *src);
void fn_1_B834(s16 *dst, s16 *src);
void fn_1_B858(void);
void fn_1_BADC(void);
void fn_1_BF98(void);
void fn_1_C14C(OMOBJ *obj);

// Initial positions of the six stage models.
Vec lbl_1_data_568[6] = {
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -100.0f, 0.0f },
};

// Work block pointer (set by fn_1_B33C; points at lbl_1_bss_4794).
static M552Work *lbl_1_bss_4A28;

#define WK lbl_1_bss_4A28

void fn_1_B33C(M552Work *work, M552Model *models, s32 *data)
{
    s16 j;
    s16 i;
    s16 grp;

    lbl_1_bss_4A28 = work;
    memset(lbl_1_bss_4A28, 0, 0x170);
    lbl_1_bss_4A28->models = models;
    lbl_1_bss_4A28->data = data;
    i = 0;
    do {
        for (j = 0; j < 4; j++) {
            if (i == (grp = GwPlayerConf[j].grp)) {
                WK->rec[i].player = j;
                i++;
                if (i >= 2) {
                    break;
                }
            }
        }
    } while (i < 2);
    for (j = 0; j < 2; j++) {
        WK->rec[j].chr = GwPlayerConf[WK->rec[j].player].charNo;
        WK->rec[j].padNo = GwPlayerConf[WK->rec[j].player].padNo;
        if ((grp = GwPlayerConf[WK->rec[j].player].type) != 0) {
            WK->rec[j].dif = GwPlayerConf[WK->rec[j].player].dif + 1;
        }
    }
}

void fn_1_B588(s16 arg0)
{
    s16 i;
    s16 id;
    s16 j;

    WK->stageArg = arg0;
    for (i = 0; i < 6; i++) {
        j = i + 2;
        id = WK->models[j].mdl = Hu3DModelCreate(HuDataSelHeapReadNum(WK->data[i], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(id, 1);
        Hu3DModelCameraSet(id, 1);
        Hu3DModelPosSetV(id, &lbl_1_data_568[i]);
        Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
        Hu3DMotionSpeedSet(id, 1.0f);
        Hu3DMotionTimeSet(id, 0.0f);
        Hu3DModelAttrSet(id, 0x40000001);
        WK->models[j].pos.x = lbl_1_data_568[i].x;
        WK->models[j].pos.y = lbl_1_data_568[i].y;
        WK->models[j].pos.z = lbl_1_data_568[i].z;
        WK->models[j].rot.x = 0.0f;
        WK->models[j].rot.y = 0.0f;
        WK->models[j].rot.z = 0.0f;
        Hu3DModelAttrReset(id, 1);
    }
}

void fn_1_B810(s32 *dst, s32 *src)
{
    WK->motData[0] = dst;
    WK->motData[1] = src;
}

void fn_1_B834(s16 *dst, s16 *src)
{
    WK->motId[0] = dst;
    WK->motId[1] = src;
}

void fn_1_B858(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        WK->models[i].mdl = CharModelCreate(WK->rec[i].chr, 1);
        Hu3DModelPosSet(WK->models[i].mdl, (f32)(i * 0x1F4 - 0xFA), 0.0f, 0.0f);
        WK->models[i].pos.x = (f32)(i * 0x2BC - 0x15E);
        WK->models[i].pos.y = 0.0f;
        WK->models[i].pos.z = 500.0f;
        WK->models[i].rot.x = 0.0f;
        WK->models[i].rot.y = (f32)(i * 0x1E + 0xA5);
        WK->models[i].rot.z = 0.0f;
        Hu3DModelAttrSet(WK->models[i].mdl, 0x40000001);
        Hu3DModelCameraSet(WK->models[i].mdl, 1);
        Hu3DModelLayerSet(WK->models[i].mdl, 0);
        Hu3DModelAttrReset(WK->models[i].mdl, 1);
    }
}

// Reads pad input for the two human players (CPU slots get cleared input).
void fn_1_BADC(void)
{
    s32 i;
    s32 magX;
    s8 deadX;
    s32 magY;
    s8 deadY;

    for (i = 0; i < 2; i++) {
        if (WK->rec[i].dif != 0) {
            memset(&WK->rec[i].btn, 0, 0x14);
        } else {
            WK->rec[i].btn = HuPadBtn[WK->rec[i].padNo];
            WK->rec[i].btnDown = HuPadBtnDown[WK->rec[i].padNo];
            WK->rec[i].btnRep = HuPadBtnRep[WK->rec[i].padNo];
            WK->rec[i].stkX = HuPadStkX[WK->rec[i].padNo];
            if (WK->rec[i].stkX >= 0) {
                magX = WK->rec[i].stkX;
            } else {
                magX = -WK->rec[i].stkX;
            }
            if (magX < 10) {
                deadX = 0;
            } else {
                deadX = WK->rec[i].stkX;
            }
            WK->rec[i].stkX = deadX;
            WK->rec[i].stkY = HuPadStkY[WK->rec[i].padNo];
            if (WK->rec[i].stkY >= 0) {
                magY = WK->rec[i].stkY;
            } else {
                magY = -WK->rec[i].stkY;
            }
            if (magY < 10) {
                deadY = 0;
            } else {
                deadY = WK->rec[i].stkY;
            }
            WK->rec[i].stkY = deadY;
            WK->rec[i].subStkX = HuPadSubStkX[WK->rec[i].padNo];
            WK->rec[i].subStkY = HuPadSubStkY[WK->rec[i].padNo];
            WK->rec[i].trigL = HuPadTrigL[WK->rec[i].padNo];
            WK->rec[i].trigR = HuPadTrigR[WK->rec[i].padNo];
            WK->rec[i].dStk = HuPadDStk[WK->rec[i].padNo];
            WK->rec[i].dStkRep = HuPadDStkRep[WK->rec[i].padNo];
        }
    }
}

void fn_1_BF98(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            WK->motId[i][j] = CharMotionCreate(WK->rec[i].chr, WK->motData[i][j]);
        }
    }
    for (i = 0; i < 2; i++) {
        WK->plr[i].mot = 0;
        WK->plr[i].motCur = -1;
        WK->plr[i].speed = 0.0f;
        WK->plr[i].speedCur = 0.0f;
        WK->plr[i].attrSet = 0;
        WK->plr[i].attrCur = 0;
    }
}

// VARS OK: the original copies the loop index into a second s16 local (extsh r30,r29) and uses that copy for the
// models[]/motId[] lookups; the value is always equal to i, so using i for both is the same logic.
void fn_1_C14C(OMOBJ *obj)
{
    s16 i;
    M552Plr *anim;

    for (i = 0; i < 2; i++) {
        anim = &WK->plr[i];
        if (anim->mot != anim->motCur) {
            Hu3DMotionSet(WK->models[i].mdl, WK->motId[i][anim->mot]);
            anim->motCur = anim->mot;
            anim->maxTime = Hu3DMotionMaxTimeGet(WK->models[i].mdl);
        }
        if (anim->speed != anim->speedCur) {
            Hu3DMotionSpeedSet(WK->models[i].mdl, anim->speed);
            anim->speedCur = anim->speed;
        }
        if (anim->attrSet != anim->attrCur) {
            Hu3DModelAttrSet(WK->models[i].mdl, anim->attrSet);
            anim->attrCur = anim->attrSet;
        }
        if (anim->attrReset != 0) {
            Hu3DModelAttrReset(WK->models[i].mdl, anim->attrReset);
            anim->attrReset = ~anim->attrReset;
            anim->attrCur = anim->attrSet = anim->attrSet & anim->attrReset;
            anim->attrReset = 0;
        }
        if (anim->time != anim->timeCur) {
            Hu3DMotionTimeSet(WK->models[i].mdl, anim->time);
        }
        switch (anim->shiftState) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(WK->models[i].mdl, WK->motId[i][anim->shiftMot], anim->shiftSpeed, anim->shiftLen,
                    anim->shiftAttr);
                anim->shiftMax = Hu3DMotionShiftMaxTimeGet(WK->models[i].mdl);
                anim->shiftState = 2;
                break;
            case 2:
                anim->shiftTime = Hu3DMotionShiftTimeGet(WK->models[i].mdl);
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
        anim->time = Hu3DMotionTimeGet(WK->models[i].mdl);
        anim->timeCur = anim->time;
        anim->endFlag = Hu3DMotionEndCheck(WK->models[i].mdl);
        if (anim->endFlag != 0 && anim->reqFlag != 0) {
            anim->endFlag = 0;
            anim->reqFlag = 0;
            anim->mot = anim->reqMot;
            anim->time = anim->reqTime;
            anim->attrSet = anim->reqAttr;
            anim->attrReset = anim->reqAttrReset;
        }
    }
}
