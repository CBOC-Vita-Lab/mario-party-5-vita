#define _MATH_H
#include "REL/m542dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"

// Work struct pointer (set by fn_1_84D0; points at lbl_1_bss_1954).
// The per-player records (pl[], stride 0x1C) and animation records (anim[], stride 0x24)
// are reached through STAGE_P/STAGE_S with byte offsets, exactly as the original indexes them.
// NOTE: those offsets assume 4-byte pointers (true on GameCube and on the Vita).
static M542Work *lbl_1_bss_1B38;

extern Vec lbl_1_data_3B0[6];

#define STAGE_P(type, i, off) (*(type *) ((u8 *) lbl_1_bss_1B38 + (i) * 0x1C + (off)))
#define STAGE_S(type, i, stride, off) (*(type *) ((u8 *) lbl_1_bss_1B38 + (i) * (stride) + (off)))

void fn_1_84D0(void *work, M542Model *models, s32 *data)
{
    s16 j;
    s16 i;
    s16 grp;

    lbl_1_bss_1B38 = work;
    memset(lbl_1_bss_1B38, 0, 0x154);
    lbl_1_bss_1B38->models = models;
    lbl_1_bss_1B38->data = data;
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

void fn_1_871C(s16 arg0)
{
    s16 i;
    HU3DMODELID modelId;
    s16 k;

    lbl_1_bss_1B38->stageMode = arg0;
    for (i = 0; i < 6; i++) {
        k = (s16) i;
        modelId = lbl_1_bss_1B38->models[k].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1B38->data[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(modelId, 1);
        Hu3DModelCameraSet(modelId, 1);
        Hu3DModelPosSetV(modelId, &lbl_1_data_3B0[i]);
        Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
        if (i != 0) {
            if (i == 4) {
                Hu3DMotionSpeedSet(modelId, 0.5f);
            } else {
                Hu3DMotionSpeedSet(modelId, 1.0f);
            }
            Hu3DMotionTimeSet(modelId, 0.0f);
            Hu3DModelAttrSet(modelId, 0x40000001);
        }
        lbl_1_bss_1B38->models[k].pos.x = lbl_1_data_3B0[i].x;
        lbl_1_bss_1B38->models[k].pos.y = lbl_1_data_3B0[i].y;
        lbl_1_bss_1B38->models[k].pos.z = lbl_1_data_3B0[i].z;
        lbl_1_bss_1B38->models[k].rot.x = 0.0f;
        lbl_1_bss_1B38->models[k].rot.y = 0.0f;
        lbl_1_bss_1B38->models[k].rot.z = 0.0f;
        Hu3DModelLayerSet(modelId, 0);
        Hu3DModelAttrReset(modelId, 1);
    }
}

void fn_1_89DC(void *arg0, void *arg1)
{
    lbl_1_bss_1B38->motData[0] = arg0;
    lbl_1_bss_1B38->motData[1] = arg1;
}

void fn_1_8A00(void *arg0, void *arg1)
{
    lbl_1_bss_1B38->motId[0] = arg0;
    lbl_1_bss_1B38->motId[1] = arg1;
}

#define MDL_ID(i) (*(s16 *) ((u8 *) lbl_1_bss_1B38->models + (i) * 0x1C + 0x380))

void fn_1_8A24(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        MDL_ID(i) = CharModelCreate(STAGE_P(s16, i, 6), 2);
        Hu3DModelPosSet(MDL_ID(i), (f32) ((i * 0x1A4) - 0xD2), 170.0f, 254.0f);
        lbl_1_bss_1B38->models[i + 0x20].pos.x = (f32) ((i * 0x1A4) - 0xD2);
        lbl_1_bss_1B38->models[i + 0x20].pos.y = 170.0f;
        lbl_1_bss_1B38->models[i + 0x20].pos.z = 254.0f;
        lbl_1_bss_1B38->models[i + 0x20].rot.x = 0.0f;
        lbl_1_bss_1B38->models[i + 0x20].rot.y = 0.0f;
        lbl_1_bss_1B38->models[i + 0x20].rot.z = 0.0f;
        Hu3DModelAttrSet(MDL_ID(i), 0x40000001);
        Hu3DModelCameraSet(MDL_ID(i), 1);
        Hu3DModelLayerSet(MDL_ID(i), 0);
    }
}

void fn_1_8C94(OMOBJ *obj)
{
    s32 i;
    s32 magX;
    s32 deadX;
    s32 magY;
    s32 deadY;

    for (i = 0; i < 2; i++) {
        if (STAGE_P(s16, i, 8) != 0) {
            memset((u8 *) lbl_1_bss_1B38 + i * 0x1C + 0xC, 0, 0x14);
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
            STAGE_P(s8, i, 0x15) = (s32) HuPadStkY[STAGE_P(s16, i, 0xA)];
            if (STAGE_P(s8, i, 0x15) >= 0) {
                magY = STAGE_P(s8, i, 0x15);
            } else {
                magY = -STAGE_P(s8, i, 0x15);
            }
            if (magY < 10) {
                deadY = 0;
            } else {
                deadY = STAGE_P(s8, i, 0x15);
            }
            STAGE_P(s8, i, 0x15) = deadY;
            STAGE_P(s8, i, 0x18) = (s32) HuPadSubStkX[STAGE_P(s16, i, 0xA)];
            STAGE_P(s8, i, 0x19) = (s32) HuPadSubStkY[STAGE_P(s16, i, 0xA)];
            STAGE_P(u8, i, 0x1A) = HuPadTrigL[STAGE_P(s16, i, 0xA)];
            STAGE_P(u8, i, 0x1B) = HuPadTrigR[STAGE_P(s16, i, 0xA)];
            STAGE_P(u8, i, 0x1C) = HuPadDStk[STAGE_P(s16, i, 0xA)];
            STAGE_P(u8, i, 0x1D) = HuPadDStkRep[STAGE_P(s16, i, 0xA)];
        }
    }
}

void fn_1_9150(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 9; j++) {
            STAGE_S(s16 *, i, 4, 0x48)[j] = CharMotionCreate(STAGE_P(s16, i, 6), STAGE_S(s32 *, i, 4, 0x40)[j]);
        }
    }
    for (i = 0; i < 2; i++) {
        STAGE_S(s16, i, 0x24, 0x52) = -1;
        STAGE_S(f32, i, 0x24, 0x54) = 1.0f;
        STAGE_S(f32, i, 0x24, 0x58) = 1.0f;
    }
}

#define STAGE_MDL(k) (lbl_1_bss_1B38->models[k].modelId)

void fn_1_92A4(OMOBJ *obj)
{
    s16 i;
    s16 k;
    M542Anim *anim;

    for (i = 0; i < 2; i++) {
        anim = (M542Anim *) ((u8 *) lbl_1_bss_1B38 + i * 0x24 + 0x50);
        k = i + 0x20;
        if (anim->motNo != anim->motPrev) {
            Hu3DMotionSet(STAGE_MDL(k), STAGE_S(s16 *, i, 4, 0x48)[anim->motNo]);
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
        anim->time = Hu3DMotionTimeGet(STAGE_MDL(k));
        anim->timePrev = anim->time;
    }
}

void fn_1_94B4(OMOBJ *obj)
{
}
