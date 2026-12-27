#define _MATH_H
#include "REL/m541Dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include <string.h>

// Work struct pointer (set by fn_1_19AB0; points at lbl_1_bss_33B0).
// The per-player records (stride 0x1C) are reached through STAGE_P with byte offsets,
// exactly as the original indexes them.
// NOTE: those offsets assume 4-byte pointers (true on GameCube and on the Vita).
M541Work *lbl_1_bss_3738;

#define STAGE_P(type, i, off) (*(type *) ((u8 *) lbl_1_bss_3738 + (i) * 0x1C + (off)))
#define STAGE_S(type, i, stride, off) (*(type *) ((u8 *) lbl_1_bss_3738 + (i) * (stride) + (off)))

void fn_1_19AB0(M541Work *work, M541Mdl *models, s32 *data)
{
    s16 j;
    s16 i;
    s16 grp;

    lbl_1_bss_3738 = work;
    memset(lbl_1_bss_3738, 0, 0x2E8);
    lbl_1_bss_3738->mdl = models;
    lbl_1_bss_3738->dataNum = data;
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

void fn_1_19CFC(s16 arg0)
{
    lbl_1_bss_3738->unk174 = arg0;
}

void fn_1_19D10(s16 plNo, s32 *tbl)
{
    lbl_1_bss_3738->motData[plNo] = (u32 *) tbl;
}

void fn_1_19D30(s16 plNo, s16 *tbl)
{
    lbl_1_bss_3738->motId[plNo] = tbl;
}

void fn_1_19D50(void)
{
}

void fn_1_19D54(void)
{
    s32 i;
    s32 magX;
    s32 deadX;

    for (i = 0; i < 2; i++) {
        if (STAGE_P(s16, i, 8) != 0) {
            memset((u8 *) lbl_1_bss_3738 + i * 0x1C + 0xC, 0, 0x14);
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

void fn_1_1A16C(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            STAGE_S(s16 *, i, 4, 0x68)[j] = CharMotionCreate(STAGE_P(s16, i, 6), STAGE_S(s32 *, i, 4, 0x5C)[j]);
        }
    }
    for (i = 0; i < 2; i++) {
        STAGE_S(s16, i, 0x54, 0x74) = 0;
        STAGE_S(s16, i, 0x54, 0x76) = 0;
        STAGE_S(f32, i, 0x54, 0x78) = 0.0f;
        STAGE_S(f32, i, 0x54, 0x7C) = 0.0f;
        STAGE_S(s32, i, 0x54, 0x8C) = 0;
        STAGE_S(s32, i, 0x54, 0x90) = 0;
    }
}

#define STAGE_MDL(k) (lbl_1_bss_3738->mdl[k].id)

void fn_1_1A320(OMOBJ *obj)
{
    s16 i;
    s16 k;
    M541MotState *anim;

    for (i = 0; i < 2; i++) {
        anim = (M541MotState *) ((u8 *) lbl_1_bss_3738 + i * 0x54 + 0x74);
        k = i + 0x6A;
        if (anim->motNo != anim->curMotNo) {
            Hu3DMotionSet(STAGE_MDL(k), STAGE_S(s16 *, i, 4, 0x68)[anim->motNo]);
            anim->curMotNo = anim->motNo;
            anim->maxTime = Hu3DMotionMaxTimeGet(STAGE_MDL(k));
        }
        if (anim->speed != anim->curSpeed) {
            Hu3DMotionSpeedSet(STAGE_MDL(k), anim->speed);
            anim->curSpeed = anim->speed;
        }
        if (anim->attrSet != anim->attrCur) {
            Hu3DModelAttrSet(STAGE_MDL(k), anim->attrSet);
            anim->attrCur = anim->attrSet;
        }
        if (anim->attrReset != 0) {
            Hu3DModelAttrReset(STAGE_MDL(k), anim->attrReset);
            anim->attrReset = ~anim->attrReset;
            anim->attrCur = anim->attrSet = anim->attrSet & anim->attrReset;
            anim->attrReset = 0;
        }
        if (anim->time != anim->curTime) {
            Hu3DMotionTimeSet(STAGE_MDL(k), anim->time);
        }
        switch (anim->shiftState) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(STAGE_MDL(k), STAGE_S(s16 *, i, 4, 0x68)[anim->shiftMotNo], anim->shiftTime0, anim->shiftTime1, anim->shiftAttr);
                anim->shiftMax = Hu3DMotionShiftMaxTimeGet(STAGE_MDL(k));
                anim->shiftState = 2;
                break;
            case 2:
                anim->shiftNow = Hu3DMotionShiftTimeGet(STAGE_MDL(k));
                if ((anim->shiftAttr & 0x40000001) == 0) {
                    if (anim->shiftNow >= (anim->shiftTime1 - 1.0f)) {
                        anim->shiftState = 3;
                    }
                }
                break;
            case 3:
                anim->shiftState = 0;
                break;
        }
        anim->time = Hu3DMotionTimeGet(STAGE_MDL(k));
        anim->curTime = anim->time;
        anim->endFlag = Hu3DMotionEndCheck(STAGE_MDL(k));
        if (anim->endFlag != 0 && anim->chainOn != 0) {
            anim->endFlag = 0;
            anim->chainOn = 0;
            anim->motNo = anim->chainMotNo;
            anim->time = anim->chainTime;
            anim->attrSet = anim->chainAttrSet;
            anim->attrReset = anim->chainAttrReset;
        }
    }
}

void fn_1_1A6D8(void)
{
}

void fn_1_1A6DC(void)
{
}

void fn_1_1A6E0(void)
{
}

void fn_1_1A6E4(void)
{
}

void fn_1_1A6E8(void)
{
}

void fn_1_1A6EC(void)
{
}

void fn_1_1A6F0(void)
{
}
