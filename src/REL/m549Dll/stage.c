#define _MATH_H
#include "REL/m549Dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/frand.h"
#include "game/pad.h"
#include <string.h>

typedef void (*M549StageFunc)(void);

double sin(double x);
double cos(double x);

void fn_1_12ED4(void);
void fn_1_1328C(void);
void fn_1_139F4(void);
void fn_1_144D8(void);
void fn_1_1476C(void);

s32 lbl_1_data_528[2] = { 0x6F0019, 0x6F001A };

M549StageFunc lbl_1_data_530[5] = {
    fn_1_12ED4,
    fn_1_1328C,
    fn_1_139F4,
    fn_1_144D8,
    fn_1_1476C,
};

// Work struct pointer (set by fn_1_11BC0; points at lbl_1_bss_DD0).
static M549Work *lbl_1_bss_1608;

void fn_1_11BC0(M549Work *work, M549Model *models, M549StageData *data)
{
    s16 j;
    s16 i;
    s16 grp;

    lbl_1_bss_1608 = work;
    memset(lbl_1_bss_1608, 0, 0x804);
    lbl_1_bss_1608->models = models;
    lbl_1_bss_1608->data = data;
    i = 0;
    do {
        for (j = 0; j < 4; j++) {
            if (i == (grp = GwPlayerConf[j].grp)) {
                lbl_1_bss_1608->pl[i].plIdx = j;
                i++;
                if (i >= 2) {
                    break;
                }
            }
        }
    } while (i < 2);
    for (j = 0; j < 2; j++) {
        lbl_1_bss_1608->pl[j].charNo = GwPlayerConf[lbl_1_bss_1608->pl[j].plIdx].charNo;
        lbl_1_bss_1608->pl[j].padNo = GwPlayerConf[lbl_1_bss_1608->pl[j].plIdx].padNo;
        if ((grp = GwPlayerConf[lbl_1_bss_1608->pl[j].plIdx].type) != 0) {
            lbl_1_bss_1608->pl[j].dif = GwPlayerConf[lbl_1_bss_1608->pl[j].plIdx].dif + 1;
        }
    }
}

void fn_1_11E0C(s16 arg0)
{
    s16 mot[2] = { 0, 0 };

    M549Model *mdl;
    s32 i;
    s32 j;
    s16 first;

    for (i = 0; i < 3; i++) {
        mdl = &lbl_1_bss_1608->models[i * 3 + 0x24];
        for (j = 0; j < 3; j++, mdl++) {
            if (j == 0) {
                first = mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1608->data->id[i + 9], HU_MEMNUM_OVL, HEAP_MODEL));
            } else {
                mdl->modelId = Hu3DModelLink(first);
            }
            Hu3DModelAttrSet(mdl->modelId, 1);
            Hu3DMotionTimeSet(mdl->modelId, 50.0f);
            Hu3DMotionSpeedSet(mdl->modelId, 0.5f);
            Hu3DModelCameraSet(mdl->modelId, 1);
            Hu3DModelLayerSet(mdl->modelId, 2);
        }
    }
    for (i = 0; i < 2; i++) {
        mdl = &lbl_1_bss_1608->models[i + 0x2D];
        mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1608->data->grp30[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdl->modelId, 1);
        Hu3DMotionSpeedSet(mdl->modelId, 0.5f);
        Hu3DModelCameraSet(mdl->modelId, 2);
        Hu3DMotionTimeSet(mdl->modelId, 0.0f);
        Hu3DModelLayerSet(mdl->modelId, 7);
        mdl = &lbl_1_bss_1608->models[i * 2 + 0x2F];
        for (j = 0; j < 2; j++, mdl++) {
            if (j == 0) {
                first = mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1608->data->grp38[i], HU_MEMNUM_OVL, HEAP_MODEL));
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
        s32 mdlIdx[2] = { 0x33, 0x34 };
        s32 dataIdx[2] = { 0x10, 0x11 };

        mdl = &lbl_1_bss_1608->models[mdlIdx[i]];
        mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(((s32 *) lbl_1_bss_1608->data)[dataIdx[i]], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdl->modelId, 1);
        Hu3DModelCameraSet(mdl->modelId, 1);
        if (i < 1) {
            Hu3DModelLayerSet(mdl->modelId, 4);
        } else {
            Hu3DModelLayerSet(mdl->modelId, 2);
        }
    }
    for (i = 0; i < 10; i++) {
        mdl = &lbl_1_bss_1608->models[i + 0x35];
        if (i == 0) {
            first = mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1608->data->id48, HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            mdl->modelId = Hu3DModelLink(first);
        }
        Hu3DModelAttrSet(mdl->modelId, 1);
        Hu3DModelCameraSet(mdl->modelId, 1);
        Hu3DModelLayerSet(mdl->modelId, 4);
    }
    for (i = 0; i < 2; i++) {
        mdl = &lbl_1_bss_1608->models[i * 2 + 0x3F];
        for (j = 0; j < 2; j++, mdl++) {
            Hu3DModelAttrSet(mdl->modelId, 1);
            if (j == 0) {
                first = mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1608->data->grp4C[i], HU_MEMNUM_OVL, HEAP_MODEL));
                mot[i] = Hu3DJointMotion(mdl->modelId, HuDataSelHeapReadNum(lbl_1_data_528[i], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelScaleSet(mdl->modelId, 2.2f, 2.2f, 2.2f);
            } else {
                mdl->modelId = Hu3DModelLink(first);
                Hu3DModelScaleSet(mdl->modelId, 1.0f, 1.0f, 1.0f);
            }
            Hu3DMotionSet(mdl->modelId, mot[i]);
            Hu3DMotionSpeedSet(mdl->modelId, 1.0f);
            Hu3DModelAttrSet(mdl->modelId, 0x40000001);
            Hu3DModelCameraSet(mdl->modelId, 1);
            Hu3DModelLayerSet(mdl->modelId, 2);
        }
    }
    mdl = &lbl_1_bss_1608->models[0x43];
    mdl->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1608->data->id54, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(mdl->modelId, 1);
    Hu3DMotionTimeSet(mdl->modelId, 50.0f);
    Hu3DMotionSpeedSet(mdl->modelId, 0.5f);
    Hu3DModelCameraSet(mdl->modelId, 1);
    Hu3DModelLayerSet(mdl->modelId, 4);
}

void fn_1_12450(s16 plNo, s32 *tbl)
{
    lbl_1_bss_1608->motData[plNo] = tbl;
}

void fn_1_12470(s16 plNo, s16 *tbl)
{
    lbl_1_bss_1608->motId[plNo] = tbl;
}

void fn_1_12490(void)
{
}

void fn_1_12494(OMOBJ *obj)
{
    s32 i;
    s32 magX;
    s32 deadX;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1608->pl[i].dif != 0) {
            memset(&lbl_1_bss_1608->pl[i].btn, 0, 0x14);
        } else {
            lbl_1_bss_1608->pl[i].btn = HuPadBtn[lbl_1_bss_1608->pl[i].padNo];
            lbl_1_bss_1608->pl[i].btnDown = HuPadBtnDown[lbl_1_bss_1608->pl[i].padNo];
            lbl_1_bss_1608->pl[i].btnRep = HuPadBtnRep[lbl_1_bss_1608->pl[i].padNo];
            lbl_1_bss_1608->pl[i].stkX = (s32) HuPadStkX[lbl_1_bss_1608->pl[i].padNo];
            if (lbl_1_bss_1608->pl[i].stkX >= 0) {
                magX = lbl_1_bss_1608->pl[i].stkX;
            } else {
                magX = -lbl_1_bss_1608->pl[i].stkX;
            }
            if (magX < 10) {
                deadX = 0;
            } else {
                deadX = lbl_1_bss_1608->pl[i].stkX;
            }
            lbl_1_bss_1608->pl[i].stkX = deadX;
            lbl_1_bss_1608->pl[i].stkY = (s32) HuPadStkY[lbl_1_bss_1608->pl[i].padNo];
            lbl_1_bss_1608->pl[i].subStkX = (s32) HuPadSubStkX[lbl_1_bss_1608->pl[i].padNo];
            lbl_1_bss_1608->pl[i].subStkY = (s32) HuPadSubStkY[lbl_1_bss_1608->pl[i].padNo];
            lbl_1_bss_1608->pl[i].trigL = HuPadTrigL[lbl_1_bss_1608->pl[i].padNo];
            lbl_1_bss_1608->pl[i].trigR = HuPadTrigR[lbl_1_bss_1608->pl[i].padNo];
            lbl_1_bss_1608->pl[i].dStk = HuPadDStk[lbl_1_bss_1608->pl[i].padNo];
            lbl_1_bss_1608->pl[i].dStkRep = HuPadDStkRep[lbl_1_bss_1608->pl[i].padNo];
        }
    }
}

void fn_1_128AC(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 10; j++) {
            lbl_1_bss_1608->motId[i][j] = CharMotionCreate(lbl_1_bss_1608->pl[i].charNo, lbl_1_bss_1608->motData[i][j]);
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1608->anim[i].motNo = 0;
        lbl_1_bss_1608->anim[i].motPrev = 0;
        lbl_1_bss_1608->anim[i].speed = 0.0f;
        lbl_1_bss_1608->anim[i].speedPrev = 0.0f;
        lbl_1_bss_1608->anim[i].attr = 0;
        lbl_1_bss_1608->anim[i].attrPrev = 0;
    }
}

#define STAGE_MDL(k) (lbl_1_bss_1608->models[k].modelId)

void fn_1_12A60(OMOBJ *obj)
{
    s16 i;
    s16 k;
    M549Anim *anim;

    for (i = 0; i < 2; i++) {
        anim = &lbl_1_bss_1608->anim[i];
        k = i + 0x44;
        if (anim->motNo != anim->motPrev) {
            Hu3DMotionSet(STAGE_MDL(k), lbl_1_bss_1608->motId[i][anim->motNo]);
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
                Hu3DMotionShiftSet(STAGE_MDL(k), lbl_1_bss_1608->motId[i][anim->shiftMot], anim->shiftSpeed, anim->shiftLen, anim->shiftAttr);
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

void fn_1_12E18(s32 modelNo, f32 alpha)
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

void fn_1_12E80(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        lbl_1_data_530[i]();
    }
}

void fn_1_12ED4(void)
{
    s32 mdlNo[9] = { 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x43 };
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
    M549Scen *scen;
    M549Model *mdl;

    for (i = 0; i < 9; i++) {
        scen = &lbl_1_bss_1608->scen[i];
        mdl = &lbl_1_bss_1608->models[mdlNo[i]];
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

void fn_1_1328C(void)
{
    s32 mdlNo[4] = { 0x2F, 0x31, 0x30, 0x32 };
    s32 i;
    M549Scen *scen;
    M549Model *mdl;

    for (i = 0; i < 4; i++) {
        scen = &lbl_1_bss_1608->scen[i + 9];
        mdl = &lbl_1_bss_1608->models[mdlNo[i]];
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
    mdl = lbl_1_bss_1608->models;
    mdl->rot.y -= 0.005f;
}

void fn_1_134AC(void)
{
    lbl_1_bss_1608->scen[13].cnt[0] = -1;
}

void fn_1_134C4(void)
{
    s32 mdlNo[1] = { 0x33 };
    M549Scen *scen;
    M549Model *mdl;

    scen = &lbl_1_bss_1608->scen[13];
    mdl = &lbl_1_bss_1608->models[mdlNo[0]];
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
            fn_1_12E18(mdl->modelId, scen->f2C);
            return;
        }
        scen->cnt[0] = (scen->cnt[0] + 1) % 360;
        mdl->rot.z = 2.0 * sin(3.141592653589793 * scen->cnt[0] / 180.0);
        switch (scen->cnt18) {
            case 0:
                scen->cnt[1]++;
                scen->f2C = 1.0 - 0.4 * sin(3.141592653589793 * ((scen->cnt[1] * 0x5A) / 16) / 180.0);
                fn_1_12E18(mdl->modelId, scen->f2C);
                if (scen->cnt[1] == 0x10) {
                    scen->cnt[1] = 0;
                    scen->cnt[2] = (rand8() % 60) + 0x40;
                    scen->cnt18++;
                    return;
                }
                break;
            case 1:
                if (scen->cnt[1]++ >= scen->cnt[2]) {
                    fn_1_12E18(mdl->modelId, 1.0f);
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
                    fn_1_12E18(mdl->modelId, 0.6f);
                    scen->cnt18 = 0;
                    scen->cnt[1] = 0;
                }
                break;
        }
    }
}

void fn_1_139F4(void)
{
    s32 mdlNo[6] = { 0x34, 0x3F, 0x41, 0x40, 0x42, 0x35 };
    f32 radius[5] = { 3000.0f, 700.0f, 700.0f, 500.0f, 500.0f };
    f32 angle[5] = { 90.0f, 180.0f, 0.0f, 90.0f, 270.0f };
    f32 step[5] = { 0.3f, 0.5f, 0.5f, 0.5f, 0.5f };
    f32 base[6] = { 1600.0f, -300.0f, -3900.0f, -1600.0f, -600.0f, -5800.0f };
    s32 i;
    M549Scen *scen;
    M549Model *mdl;
    M549Model *sub;
    f64 tmp;

    for (i = 0; i < 5; i++) {
        scen = &lbl_1_bss_1608->scen[i + 0xE];
        mdl = &lbl_1_bss_1608->models[mdlNo[i]];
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
                    sub = &lbl_1_bss_1608->models[mdlNo[5] + scen->cnt[1]];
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

void fn_1_1448C(void)
{
    lbl_1_bss_1608->scen[19].cnt[0] = -1;
    Hu3DModelAttrSet(lbl_1_bss_1608->models[0x2D].modelId, 1);
}

void fn_1_144D8(void)
{
    s32 mdlNo[1] = { 0x2D };
    M549Scen *scen;
    M549Model *mdl;

    scen = &lbl_1_bss_1608->scen[19];
    mdl = &lbl_1_bss_1608->models[0x2D];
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
                mdl->pos.z = 2800.0f;
                mdl->pos.y = 800.0f;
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

void fn_1_14720(void)
{
    Hu3DModelAttrSet(lbl_1_bss_1608->models[0x2E].modelId, 1);
    lbl_1_bss_1608->scen[20].state = -1;
}

void fn_1_1476C(void)
{
    s32 mdlNo[1] = { 0x2E };
    M549Scen *scen;
    M549Model *mdl;

    scen = &lbl_1_bss_1608->scen[20];
    mdl = &lbl_1_bss_1608->models[mdlNo[0]];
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
