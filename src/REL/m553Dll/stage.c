#define _MATH_H
#include "REL/m553Dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/frand.h"
#include "game/pad.h"
#include <string.h>

typedef void (*M553StageFunc)(void);

double sin(double x);
double cos(double x);

void fn_1_ECB8(void);
void fn_1_F070(void);
void fn_1_F2A8(void);
void fn_1_F7D8(void);
void fn_1_102BC(void);
void fn_1_10550(void);

s32 lbl_1_data_3B8[2] = { 0x6F0019, 0x6F001A };

M553StageFunc lbl_1_data_3C0[6] = {
    fn_1_ECB8,
    fn_1_F070,
    fn_1_F2A8,
    fn_1_F7D8,
    fn_1_102BC,
    fn_1_10550,
};

// Work struct pointer (set by fn_1_D9A4; points at lbl_1_bss_16DC).
static M553Work *lbl_1_bss_1F00;

void fn_1_D9A4(M553Work *work, M553Model *models, s32 *data)
{
    s16 j;
    s16 i;
    s16 grp;

    lbl_1_bss_1F00 = work;
    memset(lbl_1_bss_1F00, 0, 0x804);
    lbl_1_bss_1F00->models = models;
    lbl_1_bss_1F00->data = data;
    i = 0;
    do {
        for (j = 0; j < 4; j++) {
            if (i == (grp = GwPlayerConf[j].grp)) {
                lbl_1_bss_1F00->pl[i].plIdx = j;
                i++;
                if (i >= 2) {
                    break;
                }
            }
        }
    } while (i < 2);
    for (j = 0; j < 2; j++) {
        lbl_1_bss_1F00->pl[j].charNo = GwPlayerConf[lbl_1_bss_1F00->pl[j].plIdx].charNo;
        lbl_1_bss_1F00->pl[j].padNo = GwPlayerConf[lbl_1_bss_1F00->pl[j].plIdx].padNo;
        if ((grp = GwPlayerConf[lbl_1_bss_1F00->pl[j].plIdx].type) != 0) {
            lbl_1_bss_1F00->pl[j].dif = GwPlayerConf[lbl_1_bss_1F00->pl[j].plIdx].dif + 1;
        }
    }
}

void fn_1_DBF0(s16 arg0)
{
    s16 mot[2] = { 0, 0 };

    M553Model *mdl;
    s32 i;
    s32 j;
    s16 first;

    for (i = 0; i < 3; i++) {
        mdl = &lbl_1_bss_1F00->models[i * 3 + 0x66];
        for (j = 0; j < 3; j++, mdl++) {
            if (j == 0) {
                first = mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1F00->data[i + 12], HU_MEMNUM_OVL, HEAP_MODEL));
            } else {
                mdl->modelId = Hu3DModelLink(first);
            }
            Hu3DModelAttrSet(mdl->modelId, 1);
            Hu3DMotionTimeSet(mdl->modelId, 50.0f);
            Hu3DMotionSpeedSet(mdl->modelId, 0.5f);
            Hu3DModelCameraSet(mdl->modelId, 1);
            Hu3DModelLayerSet(mdl->modelId, 1);
        }
    }
    for (i = 0; i < 2; i++) {
        mdl = &lbl_1_bss_1F00->models[i + 0x6F];
        mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum((&lbl_1_bss_1F00->data[15])[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdl->modelId, 1);
        Hu3DMotionSpeedSet(mdl->modelId, 0.5f);
        Hu3DModelCameraSet(mdl->modelId, 1);
        Hu3DMotionTimeSet(mdl->modelId, 0.0f);
        Hu3DModelLayerSet(mdl->modelId, 7);
        mdl = &lbl_1_bss_1F00->models[i * 2 + 0x71];
        for (j = 0; j < 2; j++, mdl++) {
            if (j == 0) {
                first = mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum((&lbl_1_bss_1F00->data[17])[i], HU_MEMNUM_OVL, HEAP_MODEL));
            } else {
                mdl->modelId = Hu3DModelLink(first);
            }
            Hu3DModelAttrSet(mdl->modelId, 1);
            Hu3DMotionSpeedSet(mdl->modelId, 0.5f);
            Hu3DModelCameraSet(mdl->modelId, 1);
            Hu3DMotionTimeSet(mdl->modelId, 0.0f);
            Hu3DModelAttrSet(mdl->modelId, 0x40000001);
            Hu3DModelLayerSet(mdl->modelId, 3);
        }
    }
    for (i = 0; i < 2; i++) {
        s32 mdlIdx[2] = { 0x75, 0x76 };
        s32 dataIdx[2] = { 0x13, 0x14 };

        mdl = &lbl_1_bss_1F00->models[mdlIdx[i]];
        mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1F00->data[dataIdx[i]], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdl->modelId, 1);
        Hu3DModelCameraSet(mdl->modelId, 1);
        if (i < 1) {
            Hu3DModelLayerSet(mdl->modelId, 4);
        } else {
            Hu3DModelLayerSet(mdl->modelId, 1);
        }
    }
    for (i = 0; i < 10; i++) {
        mdl = &lbl_1_bss_1F00->models[i + 0x77];
        if (i == 0) {
            first = mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1F00->data[21], HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            mdl->modelId = Hu3DModelLink(first);
        }
        Hu3DModelAttrSet(mdl->modelId, 1);
        Hu3DModelCameraSet(mdl->modelId, 1);
        Hu3DModelLayerSet(mdl->modelId, 4);
    }
    for (i = 0; i < 2; i++) {
        mdl = &lbl_1_bss_1F00->models[i * 2 + 0x81];
        for (j = 0; j < 2; j++, mdl++) {
            Hu3DModelAttrSet(mdl->modelId, 1);
            if (j == 0) {
                first = mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum((&lbl_1_bss_1F00->data[22])[i], HU_MEMNUM_OVL, HEAP_MODEL));
                mot[i] = Hu3DJointMotion(mdl->modelId, HuDataSelHeapReadNum(lbl_1_data_3B8[i], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelScaleSet(mdl->modelId, 2.2f, 2.2f, 2.2f);
            } else {
                mdl->modelId = Hu3DModelLink(first);
                Hu3DModelScaleSet(mdl->modelId, 1.0f, 1.0f, 1.0f);
            }
            Hu3DMotionSet(mdl->modelId, mot[i]);
            Hu3DMotionSpeedSet(mdl->modelId, 1.0f);
            Hu3DModelAttrSet(mdl->modelId, 0x40000001);
            Hu3DModelCameraSet(mdl->modelId, 1);
            Hu3DModelLayerSet(mdl->modelId, 1);
        }
    }
    mdl = &lbl_1_bss_1F00->models[0x85];
    mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1F00->data[24], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(mdl->modelId, 1);
    Hu3DMotionTimeSet(mdl->modelId, 50.0f);
    Hu3DMotionSpeedSet(mdl->modelId, 0.5f);
    Hu3DModelCameraSet(mdl->modelId, 1);
    Hu3DModelLayerSet(mdl->modelId, 4);
}

void fn_1_E234(s16 plNo, s32 *tbl)
{
    lbl_1_bss_1F00->motData[plNo] = tbl;
}

void fn_1_E254(s16 plNo, s16 *tbl)
{
    lbl_1_bss_1F00->motId[plNo] = tbl;
}

void fn_1_E274(void)
{
}

void fn_1_E278(OMOBJ *obj)
{
    s32 i;
    s32 magX;
    s32 deadX;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1F00->pl[i].dif != 0) {
            memset(&lbl_1_bss_1F00->pl[i].btn, 0, 0x14);
        } else {
            lbl_1_bss_1F00->pl[i].btn = HuPadBtn[lbl_1_bss_1F00->pl[i].padNo];
            lbl_1_bss_1F00->pl[i].btnDown = HuPadBtnDown[lbl_1_bss_1F00->pl[i].padNo];
            lbl_1_bss_1F00->pl[i].btnRep = HuPadBtnRep[lbl_1_bss_1F00->pl[i].padNo];
            lbl_1_bss_1F00->pl[i].stkX = (s32) HuPadStkX[lbl_1_bss_1F00->pl[i].padNo];
            if (lbl_1_bss_1F00->pl[i].stkX >= 0) {
                magX = lbl_1_bss_1F00->pl[i].stkX;
            } else {
                magX = -lbl_1_bss_1F00->pl[i].stkX;
            }
            if (magX < 10) {
                deadX = 0;
            } else {
                deadX = lbl_1_bss_1F00->pl[i].stkX;
            }
            lbl_1_bss_1F00->pl[i].stkX = deadX;
            lbl_1_bss_1F00->pl[i].stkY = (s32) HuPadStkY[lbl_1_bss_1F00->pl[i].padNo];
            lbl_1_bss_1F00->pl[i].subStkX = (s32) HuPadSubStkX[lbl_1_bss_1F00->pl[i].padNo];
            lbl_1_bss_1F00->pl[i].subStkY = (s32) HuPadSubStkY[lbl_1_bss_1F00->pl[i].padNo];
            lbl_1_bss_1F00->pl[i].trigL = HuPadTrigL[lbl_1_bss_1F00->pl[i].padNo];
            lbl_1_bss_1F00->pl[i].trigR = HuPadTrigR[lbl_1_bss_1F00->pl[i].padNo];
            lbl_1_bss_1F00->pl[i].dStk = HuPadDStk[lbl_1_bss_1F00->pl[i].padNo];
            lbl_1_bss_1F00->pl[i].dStkRep = HuPadDStkRep[lbl_1_bss_1F00->pl[i].padNo];
        }
    }
}

void fn_1_E690(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            lbl_1_bss_1F00->motId[i][j] = CharMotionCreate(lbl_1_bss_1F00->pl[i].charNo, lbl_1_bss_1F00->motData[i][j]);
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1F00->anim[i].motNo = 0;
        lbl_1_bss_1F00->anim[i].motPrev = 0;
        lbl_1_bss_1F00->anim[i].speed = 0.0f;
        lbl_1_bss_1F00->anim[i].speedPrev = 0.0f;
        lbl_1_bss_1F00->anim[i].attr = 0;
        lbl_1_bss_1F00->anim[i].attrPrev = 0;
    }
}

#define STAGE_MDL(k) (lbl_1_bss_1F00->models[k].modelId)

void fn_1_E844(OMOBJ *obj)
{
    s16 i;
    s16 k;
    M553Anim *anim;

    for (i = 0; i < 2; i++) {
        anim = &lbl_1_bss_1F00->anim[i];
        k = i + 0x86;
        if (anim->motNo != anim->motPrev) {
            Hu3DMotionSet(STAGE_MDL(k), lbl_1_bss_1F00->motId[i][anim->motNo]);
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
                Hu3DMotionShiftSet(STAGE_MDL(k), lbl_1_bss_1F00->motId[i][anim->shiftMot], anim->shiftSpeed, anim->shiftLen, anim->shiftAttr);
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

void fn_1_EBFC(s32 modelNo, f32 alpha)
{
    HU3DMODEL *modelP;
    HSFMATERIAL *material;
    s32 i;
    HSFDATA *hsf;

    modelP = &Hu3DData[modelNo];
    hsf = modelP->hsf;
    material = hsf->material;
    for (i = 0; i < modelP->hsf->materialNum; i++, material++) {
        material->invAlpha = alpha;
    }
}

void fn_1_EC64(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        lbl_1_data_3C0[i]();
    }
}

void fn_1_ECB8(void)
{
    s32 mdlNo[9] = { 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x85 };
    Vec pos[9] = {
        { -2300.0f, -1000.0f, -3200.0f },
        { 4500.0f, -900.0f, -7700.0f },
        { -4100.0f, -500.0f, -7700.0f },
        { 2300.0f, -1000.0f, -2800.0f },
        { 900.0f, -200.0f, -5700.0f },
        { -2400.0f, -1000.0f, -4700.0f },
        { 1600.0f, -700.0f, -3900.0f },
        { -1600.0f, -1000.0f, -5800.0f },
        { -100.0f, -1100.0f, -11200.0f },
    };
    f32 scale[9] = { 2.0f, 1.5f, 1.5f, 1.0f, 1.0f, 1.2f, 1.8f, 1.5f, 1.5f };
    s32 i;
    s32 j;
    M553Scen *scen;
    M553Model *mdl;

    for (i = 0; i < 9; i++) {
        scen = &lbl_1_bss_1F00->scen[i];
        mdl = &lbl_1_bss_1F00->models[mdlNo[i]];
        if (scen->state == 0) {
            scen->state = 1;
            scen->cnt[0] = 0;
            scen->cnt[1] = 0;
            scen->cnt[2] = 0;
            mdl->pos.x = pos[i].x;
            mdl->pos.z = pos[i].z;
            mdl->pos.y = pos[i].y;
            scen->f34 = i * 40;
            Hu3DModelAttrReset(mdl->modelId, 1);
            Hu3DMotionTimeSet(mdl->modelId, 50.0f);
            Hu3DMotionSpeedSet(mdl->modelId, 0.5f);
            Hu3DModelPosSetV(mdl->modelId, &mdl->pos);
            Hu3DModelScaleSet(mdl->modelId, scale[i], scale[i], scale[i]);
        }
        for (j = 0; j < 3; j++) {
            scen->cnt[j]++;
            switch (j) {
                case 0:
                    if (scen->cnt[j] >= 0x10) {
                        scen->cnt[j] = 0;
                        scen->f2C += 0.001;
                    }
                    break;
                case 1:
                    if (scen->cnt[j] >= 0x64) {
                        scen->cnt[j] = 0;
                        Hu3DMotionTimeSet(mdl->modelId, 50.0f);
                    }
                    break;
                case 2:
                    if (scen->cnt[j] >= 4) {
                        scen->cnt[j] = 0;
                        scen->f34 += 1.0f;
                    }
                    break;
            }
        }
        mdl->pos.y = pos[i].y + 200.0 * sin(3.141592653589793 * scen->f34 / 180.0);
    }
}

void fn_1_F070(void)
{
    s32 mdlNo[4] = { 0x71, 0x73, 0x72, 0x74 };
    s32 i;
    M553Scen *scen;
    M553Model *mdl;

    for (i = 0; i < 4; i++) {
        scen = &lbl_1_bss_1F00->scen[i + 9];
        mdl = &lbl_1_bss_1F00->models[mdlNo[i]];
        if (scen->state == 0) {
            scen->state = 1;
            scen->cnt[0] = 0;
            mdl->pos.x = 0.0f;
            mdl->pos.y = 0.0f;
            mdl->pos.z = 0.0f;
            mdl->rot.y = i * 0x1E - 0xF;
            Hu3DModelAttrReset(mdl->modelId, 1);
            Hu3DMotionTimeSet(mdl->modelId, i * 0x19);
            Hu3DMotionSpeedSet(mdl->modelId, 0.5f);
            Hu3DModelPosSetV(mdl->modelId, &mdl->pos);
            Hu3DModelRotSetV(mdl->modelId, &mdl->rot);
            Hu3DModelAttrSet(mdl->modelId, 0x40000001);
        }
        scen->cnt[0]++;
        mdl->rot.y -= 0.01;
        if (mdl->rot.y <= -45.0f) {
            mdl->rot.y = 75.0f;
        }
    }
    mdl = lbl_1_bss_1F00->models;
    mdl->rot.y -= 0.005f;
}

void fn_1_F290(void)
{
    lbl_1_bss_1F00->scen[13].cnt[0] = -1;
}

void fn_1_F2A8(void)
{
    s32 mdlNo[1] = { 0x75 };
    M553Scen *scen;
    M553Model *mdl;

    scen = &lbl_1_bss_1F00->scen[13];
    mdl = &lbl_1_bss_1F00->models[mdlNo[0]];
    if (scen->cnt[0] >= -1) {
        if (scen->cnt[0] == -1) {
            Hu3DModelAttrSet(mdl->modelId, 1);
            scen->cnt[0]--;
            return;
        }
        if (scen->state == 0) {
            scen->state = 1;
            scen->cnt[0] = 0;
            scen->cnt[1] = 0;
            scen->cnt[2] = 0;
            scen->cnt10 = 0;
            scen->cnt18 = 0;
            mdl->pos.x = -1100.0f;
            mdl->pos.y = 1150.0f;
            mdl->pos.z = -800.0f;
            mdl->rot.x = 0.0f;
            mdl->rot.z = 0.0f;
            Hu3DModelPosSetV(mdl->modelId, &mdl->pos);
            Hu3DModelAttrReset(mdl->modelId, 1);
            Hu3DMotionTimeSet(mdl->modelId, 0.0f);
            Hu3DMotionSpeedSet(mdl->modelId, 1.0f);
            scen->f2C = 1.0f;
            fn_1_EBFC(mdl->modelId, scen->f2C);
            return;
        }
        scen->cnt[0] = (scen->cnt[0] + 1) % 360;
        mdl->rot.z = 2.0 * sin(3.141592653589793 * scen->cnt[0] / 180.0);
        switch (scen->cnt18) {
            case 0:
                scen->cnt[1]++;
                scen->f2C = 1.0 - 0.4 * sin(3.141592653589793 * ((scen->cnt[1] * 0x5A) / 16) / 180.0);
                fn_1_EBFC(mdl->modelId, scen->f2C);
                if (scen->cnt[1] == 0x10) {
                    scen->cnt[1] = 0;
                    scen->cnt[2] = (rand8() % 60) + 0x40;
                    scen->cnt18++;
                    return;
                }
                break;
            case 1:
                if (scen->cnt[1]++ >= scen->cnt[2]) {
                    fn_1_EBFC(mdl->modelId, 1.0f);
                    scen->cnt10 = (scen->cnt10 + 1) % 6;
                    if (scen->cnt10 == 1 || scen->cnt10 == 4) {
                        scen->cnt18 = 0;
                    } else {
                        scen->cnt18++;
                    }
                    scen->cnt[1] = 0;
                    return;
                }
                break;
            case 2:
                if (scen->cnt[1]++ >= 6) {
                    fn_1_EBFC(mdl->modelId, 0.6f);
                    scen->cnt18 = 0;
                    scen->cnt[1] = 0;
                }
                break;
        }
    }
}

void fn_1_F7D8(void)
{
    s32 mdlNo[6] = { 0x76, 0x81, 0x83, 0x82, 0x84, 0x77 };
    f32 radius[5] = { 3000.0f, 700.0f, 700.0f, 500.0f, 500.0f };
    f32 angle[5] = { 90.0f, 180.0f, 0.0f, 90.0f, 270.0f };
    f32 step[5] = { 0.3f, 0.5f, 0.5f, 0.5f, 0.5f };
    f32 base[6] = { 1600.0f, -300.0f, -3900.0f, -1600.0f, -600.0f, -5800.0f };
    s32 i;
    M553Scen *scen;
    M553Model *mdl;
    M553Model *sub;
    f64 tmp;

    for (i = 0; i < 5; i++) {
        scen = &lbl_1_bss_1F00->scen[i + 0xE];
        mdl = &lbl_1_bss_1F00->models[mdlNo[i]];
        if (scen->state == 0) {
            scen->state = 1;
            scen->cnt[0] = 0;
            Hu3DModelAttrReset(mdl->modelId, 1);
            Hu3DMotionTimeSet(mdl->modelId, 0.0f);
            if (i == 0) {
                Hu3DMotionSpeedSet(mdl->modelId, 2.0f);
            } else {
                Hu3DMotionSpeedSet(mdl->modelId, 1.0f);
            }
            Hu3DModelAttrSet(mdl->modelId, 0x40000001);
            if (i >= 3) {
                Hu3DModelScaleSet(mdl->modelId, 2.0f, 2.0f, 2.0f);
            }
            scen->f2C = radius[i];
            scen->f30 = angle[i];
            scen->f34 = step[i];
        }
        scen->f30 += scen->f34;
        if (i == 0) {
            if (scen->f30 > 270.0f) {
                scen->f30 = 0.0f;
                scen->cnt1C = 0;
            }
            if (scen->f30 > 0.0f) {
                if (scen->f30 <= 90.0f) {
                    scen->f30 = scen->f30 - (3.0f * scen->f34) * 0.25f;
                }
            }
        }
        if (scen->f34 >= 0.0f) {
            mdl->rot.y = 90.0f + scen->f30;
        } else {
            mdl->rot.y = 270.0f + scen->f30;
        }
        switch (i) {
            case 0:
                if (scen->cnt18 == 0) {
                    mdl->pos.x = scen->f2C * sin(3.141592653589793 * scen->f30 / 180.0);
                    mdl->pos.z = scen->f2C * cos(3.141592653589793 * scen->f30 / 180.0);
                    tmp = sin(3.141592653589793 * (180.0f + scen->f30) / 180.0);
                    mdl->pos.y = -200.0 + 5000.0 * sin(0.2617993877991494) * tmp;
                    mdl->rot.x = 15.0 * sin(3.141592653589793 * (90.0f + scen->f30) / 180.0);
                    if (scen->cnt1C == 0 && scen->f30 > 180.0f) {
                        scen->cnt18++;
                        scen->f3C = mdl->pos.x + 600.0 * cos(3.141592653589793 * (90.0f + mdl->rot.x) / 180.0);
                        scen->f40 = mdl->pos.y + 600.0 * sin(3.141592653589793 * (90.0f + mdl->rot.x) / 180.0);
                        scen->f44 = (90.0f + mdl->rot.x) - 180.0f;
                        scen->cnt10 = 0;
                        scen->f34 = 0.0f;
                        scen->cnt1C = 1;
                    }
                } else {
                    scen->f44 -= 1.5;
                    mdl->rot.x -= 1.5;
                    mdl->pos.x = scen->f3C + 600.0 * cos(3.141592653589793 * scen->f44 / 180.0);
                    mdl->pos.y = scen->f40 + 600.0 * sin(3.141592653589793 * scen->f44 / 180.0);
                    if (scen->cnt10++ >= 0xEF) {
                        scen->f34 = 0.3f;
                        scen->cnt18 = 0;
                    }
                }
                scen->cnt[0]++;
                if (scen->cnt[0] >= 0xF) {
                    scen->cnt[0] = 0;
                    sub = &lbl_1_bss_1F00->models[mdlNo[5] + scen->cnt[1]];
                    Hu3DModelAttrReset(sub->modelId, 1);
                    Hu3DMotionTimeSet(sub->modelId, 0.0f);
                    Hu3DMotionSpeedSet(sub->modelId, 1.0f);
                    if (scen->cnt18 == 0) {
                        sub->pos.x = scen->f2C * sin(3.141592653589793 * (scen->f30 - scen->f34) / 180.0);
                        sub->pos.z = scen->f2C * cos(3.141592653589793 * (scen->f30 - scen->f34) / 180.0);
                        tmp = sin(3.141592653589793 * (180.0f + (scen->f30 - scen->f34)) / 180.0);
                        sub->pos.y = -200.0 + 5000.0 * sin(0.2617993877991494) * tmp;
                    } else {
                        sub->pos.x = scen->f3C + 600.0 * cos(3.141592653589793 * (1.5f + scen->f44) / 180.0);
                        sub->pos.y = scen->f40 + 600.0 * sin(3.141592653589793 * (1.5f + scen->f44) / 180.0);
                        sub->pos.z = mdl->pos.z;
                    }
                    Hu3DModelPosSetV(sub->modelId, &sub->pos);
                    scen->cnt[1] = (scen->cnt[1] + 1) % 10;
                }
                break;
            case 1:
            case 2:
                mdl->pos.x = base[0] + scen->f2C * sin(3.141592653589793 * scen->f30 / 180.0);
                mdl->pos.z = base[2] + scen->f2C * cos(3.141592653589793 * scen->f30 / 180.0);
                mdl->pos.y = base[1];
                break;
            case 3:
            case 4:
                mdl->pos.x = base[3] + scen->f2C * sin(3.141592653589793 * scen->f30 / 180.0);
                mdl->pos.z = base[5] + scen->f2C * cos(3.141592653589793 * scen->f30 / 180.0);
                mdl->pos.y = base[4];
                break;
        }
    }
}

void fn_1_10270(void)
{
    lbl_1_bss_1F00->scen[19].cnt[0] = -1;
    Hu3DModelAttrSet(lbl_1_bss_1F00->models[0x6F].modelId, 1);
}

void fn_1_102BC(void)
{
    s32 mdlNo[1] = { 0x6F };
    M553Scen *scen;
    M553Model *mdl;

    scen = &lbl_1_bss_1F00->scen[19];
    mdl = &lbl_1_bss_1F00->models[0x6F];
    if (scen->cnt[0] >= -1) {
        if (scen->cnt[0] == -1) {
            Hu3DModelAttrSet(mdl->modelId, 1);
            scen->cnt[0]--;
        }
        if (scen->state == 0) {
            if (scen->cnt[0]++ > 0x320) {
                scen->state = 1;
                scen->cnt[0] = 0;
                Hu3DModelAttrReset(mdl->modelId, 1);
                Hu3DMotionTimeSet(mdl->modelId, 50.0f);
                Hu3DMotionSpeedSet(mdl->modelId, 0.5f);
                Hu3DModelScaleSet(mdl->modelId, 2.0f, 2.0f, 2.0f);
                mdl->pos.x = -2000.0f;
                mdl->pos.z = 2500.0f;
                mdl->pos.y = 300.0f;
                Hu3DModelPosSetV(mdl->modelId, &mdl->pos);
            }
        }
        if (scen->state == 1) {
            scen->cnt[0]++;
            if (scen->cnt[0] >= 0x63) {
                Hu3DMotionTimeSet(mdl->modelId, 51.0f);
                scen->cnt[0] = 0;
            }
            mdl->pos.x += 5.0f;
            if (mdl->pos.x > 4000.0f) {
                scen->state = 2;
                scen->cnt[0] = 0;
                scen->cnt[1] = (rand8() % 5) * 0x1E + 0x258;
            }
        }
        if (scen->state == 2) {
            if (scen->cnt[0]++ >= scen->cnt[1]) {
                mdl->pos.x = -2000.0f;
                scen->state = 1;
            }
        }
    }
}

void fn_1_10504(void)
{
    Hu3DModelAttrSet(lbl_1_bss_1F00->models[0x70].modelId, 1);
    lbl_1_bss_1F00->scen[20].state = -1;
}

void fn_1_10550(void)
{
    s32 mdlNo[1] = { 0x70 };
    M553Scen *scen;
    M553Model *mdl;

    scen = &lbl_1_bss_1F00->scen[20];
    mdl = &lbl_1_bss_1F00->models[mdlNo[0]];
    if (scen->state >= 0) {
        switch (scen->state) {
            case 0:
                if (scen->cnt[0]++ > 0x12C) {
                    scen->cnt[0] = -0xC8;
                    scen->state = 1;
                    Hu3DModelAttrReset(mdl->modelId, 1);
                    Hu3DMotionTimeSet(mdl->modelId, 0.0f);
                    Hu3DMotionSpeedSet(mdl->modelId, 0.25f);
                    mdl->pos.x = -4356.0f;
                    mdl->pos.z = -13000.0f;
                    mdl->pos.y = 0.0f;
                    Hu3DModelPosSetV(mdl->modelId, &mdl->pos);
                    return;
                }
                break;
            case 1:
                scen->cnt[0]++;
                if (scen->cnt[0] >= 0xC8) {
                    scen->cnt[0] = 0;
                    Hu3DMotionTimeSet(mdl->modelId, 51.0f);
                }
                mdl->pos.x += 14.85 * sin(0.39269908169872414);
                mdl->pos.z += 14.85 * cos(0.39269908169872414);
                if (mdl->pos.z >= 2000.0f) {
                    scen->state = 2;
                    scen->cnt[0] = 0;
                    scen->cnt[1] = (rand8() % 8) * 0x1E + 0x12C;
                    return;
                }
                break;
            case 2:
                if (scen->cnt[0]++ >= scen->cnt[1]) {
                    scen->state = 1;
                    Hu3DMotionTimeSet(mdl->modelId, 0.0f);
                    mdl->pos.x = (rand8() % 4) * 0x1F4 - 0x1104;
                    mdl->pos.z = -13000.0f;
                    scen->cnt[0] = -0xC8;
                }
                break;
        }
    }
}
