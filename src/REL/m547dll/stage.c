#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/gamework.h"
#include "game/charman.h"
#include "game/mg/seqman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/hsfex.h"

#include "REL/m547dll.h"

#include <string.h>

#define WB(ofs) ((u8 *) lbl_1_bss_6E8 + (ofs))
#define WS16(ofs) (*(s16 *) WB(ofs))
#define WS32(ofs) (*(s32 *) WB(ofs))
#define WU32(ofs) (*(u32 *) WB(ofs))
#define WF32(ofs) (*(f32 *) WB(ofs))
#define WPTR(ofs) (*(u8 **) WB(ofs))
#define SLOT_F32(n, ofs) (*(f32 *) ((u8 *) &lbl_1_bss_6E8->slots->slot[n] + (ofs)))
#define SLOT_HANDLE(n) (lbl_1_bss_6E8->slots->slot[n].model)
#define SLOT_HANDLE_I(i) (lbl_1_bss_6E8->slots->chara[i].model)
#define CREC_S16(i, ofs) (*(s16 *) (WB((i) * 0x1C) + (ofs)))
#define CREC_S32(i, ofs) (*(s32 *) (WB((i) * 0x1C) + (ofs)))
#define CREC_U8(i, ofs) (*(u8 *) (WB((i) * 0x1C) + (ofs)))

#define STAGE_P(type, i, off) (*(type *) ((u8 *) lbl_1_bss_6E8 + (i) * 0x1C + (off)))

typedef struct M547StageVec {
    f32 x;
    f32 y;
    f32 z;
} M547StageVec;

// Stage start positions for the 13 model slots
// Wrap an angle into [0, 360). The original loop is tested at the top (not rotated), hence the for(;;) form.
#define WRAP360(v)                  \
    for (;;) {                      \
        if ((v) >= 360.0f) {        \
            (v) -= 360.0f;          \
        } else {                    \
            break;                  \
        }                           \
    }

static M547StageVec lbl_1_data_350[0xD] = {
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
    { 0.0f, 0.0f, 0.0f },
};

M547Work *lbl_1_bss_6E8;

static void fn_1_95A0(void);
static void fn_1_9BD8(void);
static void fn_1_A124(void);
static void fn_1_AA08(void);
static void fn_1_B414(void);

static void (*lbl_1_data_3EC[5])(void) = { fn_1_95A0, fn_1_9BD8, fn_1_A124, fn_1_AA08, fn_1_B414 };

void fn_1_86B8(M547Work *arg0, M547Models *arg1, s32 *arg2)
{
    s16 i;
    s16 k;
    s16 grp;

    lbl_1_bss_6E8 = arg0;
    memset(lbl_1_bss_6E8, 0, 0x210);
    lbl_1_bss_6E8->slots = arg1;
    lbl_1_bss_6E8->dataIds = arg2;
    k = 0;
    do {
        for (i = 0; i < 4; i++) {
            if (k == (grp = GwPlayerConf[i].grp)) {
                lbl_1_bss_6E8->chara[k].player = i;
                k++;
                if (k >= 2) {
                    break;
                }
            }
        }
    } while (k < 2);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_6E8->chara[i].charNo = GwPlayerConf[lbl_1_bss_6E8->chara[i].player].charNo;
        lbl_1_bss_6E8->chara[i].padNo = GwPlayerConf[lbl_1_bss_6E8->chara[i].player].padNo;
        if ((grp = GwPlayerConf[lbl_1_bss_6E8->chara[i].player].type) != 0) {
            lbl_1_bss_6E8->chara[i].dif = GwPlayerConf[lbl_1_bss_6E8->chara[i].player].dif + 1;
        }
    }
}

void fn_1_8904(s16 arg0)
{
    s16 i;
    s16 temp_r3;
    s16 slot;

    lbl_1_bss_6E8->unk9C = arg0;
    for (i = 0; i < 0xD; i++) {
        slot = (s16) i;
        temp_r3 = lbl_1_bss_6E8->slots->slot[slot].model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6E8->dataIds[i], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(temp_r3, 1);
        Hu3DModelCameraSet(temp_r3, 1);
        Hu3DModelPosSetV(temp_r3, (HuVecF *) &lbl_1_data_350[i]);
        Hu3DModelRotSet(temp_r3, 0.0f, 0.0f, 0.0f);
        Hu3DMotionSpeedSet(temp_r3, 0.0f);
        Hu3DMotionTimeSet(temp_r3, 0.0f);
        Hu3DModelAttrSet(temp_r3, 0x40000001);
        lbl_1_bss_6E8->slots->slot[slot].pos[0] = lbl_1_data_350[i].x;
        lbl_1_bss_6E8->slots->slot[slot].pos[1] = lbl_1_data_350[i].y;
        lbl_1_bss_6E8->slots->slot[slot].pos[2] = lbl_1_data_350[i].z;
        lbl_1_bss_6E8->slots->slot[slot].rot[0] = 0.0f;
        lbl_1_bss_6E8->slots->slot[slot].rot[1] = 0.0f;
        lbl_1_bss_6E8->slots->slot[slot].rot[2] = 0.0f;
        Hu3DModelAttrReset(temp_r3, 1);
        if (i == 0) {
            Hu3DModelShadowMapSet(temp_r3);
        }
    }
}

void fn_1_8B9C(u32 *arg0, u32 *arg1)
{
    lbl_1_bss_6E8->anims[0] = arg0;
    lbl_1_bss_6E8->anims[1] = arg1;
}

void fn_1_8BC0(s16 *arg0, s16 *arg1)
{
    lbl_1_bss_6E8->motions[0] = arg0;
    lbl_1_bss_6E8->motions[1] = arg1;
}

void fn_1_8BE4(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        SLOT_HANDLE_I(i) = CharModelCreate(lbl_1_bss_6E8->chara[i].charNo, 1);
        Hu3DModelPosSet(SLOT_HANDLE_I(i), (f32) ((i * 0xC8) - 0x64), 100.0f, 0.0f);
        Hu3DModelAttrSet(SLOT_HANDLE_I(i), 0x40000001);
        Hu3DModelCameraSet(SLOT_HANDLE_I(i), 1);
        Hu3DModelLayerSet(SLOT_HANDLE_I(i), 0);
    }
}

void fn_1_8D2C(OMOBJ *obj)
{
    s32 i;
    s32 magX;
    s32 deadX;
    s32 magY;
    s32 deadY;

    for (i = 0; i < 2; i++) {
        if (STAGE_P(s16, i, 8) != 0) {
            memset((u8 *) lbl_1_bss_6E8 + i * 0x1C + 0xC, 0, 0x14);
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

void fn_1_91E8(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            lbl_1_bss_6E8->motions[i][j] = CharMotionCreate(lbl_1_bss_6E8->chara[i].charNo, lbl_1_bss_6E8->anims[i][j]);
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_6E8->rec[i].motionPrev = -1;
        lbl_1_bss_6E8->rec[i].speed = 1.0f;
        lbl_1_bss_6E8->rec[i].speedPrev = 1.0f;
    }
}

void fn_1_933C(OMOBJ *arg0)
{
    s16 i;
    s16 slot;
    M547Rec *rec;

    for (i = 0; i < 2; i++) {
        rec = &lbl_1_bss_6E8->rec[i];
        slot = i + 13;
        if (rec->motion != rec->motionPrev) {
            Hu3DMotionSet(SLOT_HANDLE(slot), lbl_1_bss_6E8->motions[i][rec->motion]);
            rec->motionPrev = rec->motion;
            rec->maxTime = Hu3DMotionMaxTimeGet(SLOT_HANDLE(slot));
        }
        if (rec->speed != rec->speedPrev) {
            Hu3DMotionSpeedSet(SLOT_HANDLE(slot), rec->speed);
            rec->speedPrev = rec->speed;
        }
        if (rec->attr != rec->attrPrev) {
            Hu3DModelAttrSet(SLOT_HANDLE(slot), rec->attr);
            rec->attrPrev = rec->attr;
        }
        if (rec->attrReset != 0) {
            Hu3DModelAttrReset(SLOT_HANDLE(slot), rec->attrReset);
            rec->attrPrev = rec->attr = rec->attrReset = 0;
        }
        if (rec->time != rec->timePrev) {
            Hu3DMotionTimeSet(SLOT_HANDLE(slot), rec->time);
        }
        rec->time = Hu3DMotionTimeGet(SLOT_HANDLE(slot));
        rec->timePrev = rec->time;
    }
}

void fn_1_954C(OMOBJ *arg0)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        lbl_1_data_3EC[i]();
    }
}

static void fn_1_95A0(void)
{
    M547Slot *slot = &lbl_1_bss_6E8->slots->slot[3];

    if (lbl_1_bss_6E8->scen[0].unk0 == 0) {
        switch (lbl_1_bss_6E8->scen[0].state) {
        case 0:
            lbl_1_bss_6E8->scen[0].timer = (rand8() % 120) + 0xB4;
            lbl_1_bss_6E8->scen[0].state = 1;
            lbl_1_bss_6E8->scen[0].f1 = 0.4f;
            Hu3DMotionSpeedSet(slot->model, lbl_1_bss_6E8->scen[0].f1);
            slot->rot[1] = -60.0f;
            return;
        case 1:
            if (lbl_1_bss_6E8->scen[0].timer-- < 0) {
                lbl_1_bss_6E8->scen[0].state++;
                lbl_1_bss_6E8->scen[0].timer = 0;
                lbl_1_bss_6E8->scen[0].f0 = slot->rot[1];
                lbl_1_bss_6E8->scen[0].unk8 = 0x78;
                lbl_1_bss_6E8->scen[0].f1 = (f32) ((rand8() % 10) + 0x1E);
                if (lbl_1_bss_6E8->scen[0].f0 > -45.0f) {
                    lbl_1_bss_6E8->scen[0].f1 = -lbl_1_bss_6E8->scen[0].f1;
                    return;
                }
            }
            break;
        case 2:
            lbl_1_bss_6E8->scen[0].timer++;
            Hu3DMotionSpeedSet(slot->model, 0.4 + (0.5 * sin((3.141592653589793 * (f64) ((lbl_1_bss_6E8->scen[0].timer * 0x5A) / 40)) / 180.0)));
            if (lbl_1_bss_6E8->scen[0].timer == 0x28) {
                lbl_1_bss_6E8->scen[0].timer = 0;
                lbl_1_bss_6E8->scen[0].state++;
                return;
            }
            break;
        case 3:
            lbl_1_bss_6E8->scen[0].timer++;
            Hu3DMotionSpeedSet(slot->model, 0.8 + (0.2 * sin((3.141592653589793 * (f64) ((lbl_1_bss_6E8->scen[0].timer * 0xB4) / lbl_1_bss_6E8->scen[0].unk8)) / 180.0)));
            slot->rot[1] = lbl_1_bss_6E8->scen[0].f0 + (lbl_1_bss_6E8->scen[0].f1 * sin((3.141592653589793 * (f64) ((lbl_1_bss_6E8->scen[0].timer * 0x5A) / lbl_1_bss_6E8->scen[0].unk8)) / 180.0));
            if (lbl_1_bss_6E8->scen[0].timer == lbl_1_bss_6E8->scen[0].unk8) {
                slot->rot[1] = lbl_1_bss_6E8->scen[0].f0 + lbl_1_bss_6E8->scen[0].f1;
                lbl_1_bss_6E8->scen[0].state++;
                lbl_1_bss_6E8->scen[0].timer = 0;
                return;
            }
            break;
        case 4:
            lbl_1_bss_6E8->scen[0].timer++;
            Hu3DMotionSpeedSet(slot->model, 0.8 - (0.4 * sin((3.141592653589793 * (f64) ((lbl_1_bss_6E8->scen[0].timer * 0x5A) / 40)) / 180.0)));
            if (lbl_1_bss_6E8->scen[0].timer == 0x28) {
                lbl_1_bss_6E8->scen[0].timer = (rand8() % 120) + 0xB4;
                lbl_1_bss_6E8->scen[0].state = 1;
            }
            break;
        }
    }
}

static void fn_1_9BD8(void)
{
    M547Slot *slot1 = &lbl_1_bss_6E8->slots->slot[1];
    M547Slot *slot2 = &lbl_1_bss_6E8->slots->slot[2];

    if (lbl_1_bss_6E8->scen[1].unk0 == 0) {
        slot1->rot[1] = 30.0f;
        slot2->rot[1] = 30.0f;
        switch (lbl_1_bss_6E8->scen[1].state) {
        case 0:
            if (lbl_1_bss_6E8->scen[0].state == 2) {
                lbl_1_bss_6E8->scen[1].timer = 0;
                lbl_1_bss_6E8->scen[1].state++;
                lbl_1_bss_6E8->scen[1].f0 = 20.0f;
                lbl_1_bss_6E8->scen[1].f1 = 5.0f;
                lbl_1_bss_6E8->scen[1].f2 = -5.0f;
                return;
            }
            break;
        case 1:
            lbl_1_bss_6E8->scen[1].timer++;
            slot1->rot[1] = (f32) (30.0 + ((f64) lbl_1_bss_6E8->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_6E8->scen[1].timer) * lbl_1_bss_6E8->scen[1].f1)) / 180.0)));
            slot2->rot[1] = (f32) (30.0 + ((f64) lbl_1_bss_6E8->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_6E8->scen[1].timer) * lbl_1_bss_6E8->scen[1].f2)) / 180.0)));
            if (lbl_1_bss_6E8->scen[0].state == 4) {
                lbl_1_bss_6E8->scen[1].state++;
                lbl_1_bss_6E8->scen[1].unk8 = 0;
                return;
            }
            break;
        case 2:
            lbl_1_bss_6E8->scen[1].timer++;
            lbl_1_bss_6E8->scen[1].unk8++;
            if (lbl_1_bss_6E8->scen[1].unk8 > 0x28) {
                lbl_1_bss_6E8->scen[1].unk8 = 0x28;
            }
            lbl_1_bss_6E8->scen[1].f0 = (f32) (20.0 - (20.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_6E8->scen[1].unk8 * 0x5A) / 40)) / 180.0)));
            slot1->rot[1] = (f32) (30.0 + ((f64) lbl_1_bss_6E8->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_6E8->scen[1].timer) * lbl_1_bss_6E8->scen[1].f1)) / 180.0)));
            slot2->rot[1] = (f32) (30.0 + ((f64) lbl_1_bss_6E8->scen[1].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_6E8->scen[1].timer) * lbl_1_bss_6E8->scen[1].f2)) / 180.0)));
            if (lbl_1_bss_6E8->scen[0].state == 1) {
                lbl_1_bss_6E8->scen[1].state = 0;
            }
            break;
        }
    }
}

static void fn_1_A124(void)
{
    M547Slot *slot4 = &lbl_1_bss_6E8->slots->slot[4];
    M547Slot *slot5 = &lbl_1_bss_6E8->slots->slot[5];
    Mtx sp38;
    Mtx sp8;

    if (lbl_1_bss_6E8->scen[2].unk0 == 0) {
        PSMTXIdentity(sp38);
        PSMTXRotRad(sp8, 'y', -0.7853982f);
        PSMTXConcat(sp38, sp8, sp38);
        slot4->rot[1] = 30.0f;
        switch (lbl_1_bss_6E8->scen[2].state) {
        case 0:
            slot5->rot[1] = -45.0f;
            if (lbl_1_bss_6E8->scen[0].state == 2) {
                lbl_1_bss_6E8->scen[2].f0 = 10.0f;
                lbl_1_bss_6E8->scen[2].f1 = 5.0f;
                lbl_1_bss_6E8->scen[2].timer = 0;
                lbl_1_bss_6E8->scen[2].state++;
            }
            break;
        case 1:
            lbl_1_bss_6E8->scen[2].timer++;
            lbl_1_bss_6E8->scen[2].f1 = (f32) (5.0 + (5.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_6E8->scen[2].timer * 0x5A) / 40)) / 180.0)));
            slot4->rot[0] = (f32) ((f64) lbl_1_bss_6E8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_6E8->scen[2].timer) * lbl_1_bss_6E8->scen[2].f1)) / 180.0));
            PSMTXRotRad(sp8, 'z', (f32) (0.01745329238474369 * ((f64) lbl_1_bss_6E8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_6E8->scen[2].timer) * lbl_1_bss_6E8->scen[2].f1)) / 180.0))));
            PSMTXConcat(sp38, sp8, sp38);
            Hu3DMtxRotGet(sp38, (HuVecF *) slot5->rot);
            if (lbl_1_bss_6E8->scen[0].state == 3) {
                lbl_1_bss_6E8->scen[2].f1 = 10.0f;
                lbl_1_bss_6E8->scen[2].state++;
            }
            break;
        case 2:
            lbl_1_bss_6E8->scen[2].timer++;
            slot4->rot[0] = (f32) ((f64) lbl_1_bss_6E8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_6E8->scen[2].timer) * lbl_1_bss_6E8->scen[2].f1)) / 180.0));
            PSMTXRotRad(sp8, 'z', (f32) (0.01745329238474369 * ((f64) lbl_1_bss_6E8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_6E8->scen[2].timer) * lbl_1_bss_6E8->scen[2].f1)) / 180.0))));
            PSMTXConcat(sp38, sp8, sp38);
            Hu3DMtxRotGet(sp38, (HuVecF *) slot5->rot);
            if (lbl_1_bss_6E8->scen[0].state == 4) {
                lbl_1_bss_6E8->scen[2].state++;
                lbl_1_bss_6E8->scen[2].unk8 = 0;
            }
            break;
        case 3:
            lbl_1_bss_6E8->scen[2].unk8++;
            lbl_1_bss_6E8->scen[2].timer++;
            if (lbl_1_bss_6E8->scen[2].unk8 > 0x28) {
                lbl_1_bss_6E8->scen[2].unk8 = 0x28;
            }
            lbl_1_bss_6E8->scen[2].f0 = (f32) (10.0 - (5.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_6E8->scen[2].unk8 * 0x5A) / 40)) / 180.0)));
            slot4->rot[0] = (f32) ((f64) lbl_1_bss_6E8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_6E8->scen[2].timer) * lbl_1_bss_6E8->scen[2].f1)) / 180.0));
            PSMTXRotRad(sp8, 'z', (f32) (0.01745329238474369 * ((f64) lbl_1_bss_6E8->scen[2].f0 * sin((3.141592653589793 * (f64) (((f32) lbl_1_bss_6E8->scen[2].timer) * lbl_1_bss_6E8->scen[2].f1)) / 180.0))));
            PSMTXConcat(sp38, sp8, sp38);
            Hu3DMtxRotGet(sp38, (HuVecF *) slot5->rot);
            WRAP360(slot4->rot[0]);
            if (lbl_1_bss_6E8->scen[0].state == 1 && (slot4->rot[0] >= 359.0f || slot4->rot[0] <= 1.0f)) {
                lbl_1_bss_6E8->scen[2].f0 = 0.0f;
                slot4->rot[0] = 0.0f;
                slot5->rot[0] = 0.0f;
                slot5->rot[1] = -45.0f;
                slot5->rot[2] = 0.0f;
                lbl_1_bss_6E8->scen[2].state = 0;
            }
            break;
        }
        WRAP360(slot4->rot[0]);
    }
}

static void fn_1_AA08(void)
{
    M547Slot *slot6 = &lbl_1_bss_6E8->slots->slot[6];
    M547Slot *slot8 = &lbl_1_bss_6E8->slots->slot[8];

    switch (lbl_1_bss_6E8->scen[3].state) {
    case 0:
        if (lbl_1_bss_6E8->scen[0].state == 2) {
            lbl_1_bss_6E8->scen[3].timer = 0;
            if (lbl_1_bss_6E8->scen[3].f0 == 0.0f) {
                lbl_1_bss_6E8->scen[3].state++;
                lbl_1_bss_6E8->scen[3].timer = 0;
                lbl_1_bss_6E8->scen[3].f0 = 15.0f;
                lbl_1_bss_6E8->scen[3].f2 = (f32) (((rand8() % 16) * 0x19) - 0x28A);
                slot6->rot[2] = 0.0f;
                slot6->pos[0] = -1000.0f;
            } else {
                lbl_1_bss_6E8->scen[3].state = 4;
                lbl_1_bss_6E8->scen[3].f0 = 10.0f;
                lbl_1_bss_6E8->scen[3].f2 = (f32) (((rand8() % 16) * 0x19) - 0x28A);
                slot6->rot[2] = 0.0f;
                slot6->pos[0] = -1000.0f;
            }
            lbl_1_bss_6E8->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_6E8->scen[3].f0) / 360.0f);
        }
        break;
    case 1:
        slot6->rot[2] = (f32) (slot6->rot[2] - lbl_1_bss_6E8->scen[3].f0);
        slot6->pos[0] = (f32) (slot6->pos[0] + lbl_1_bss_6E8->scen[3].f1);
        if (slot6->pos[0] >= lbl_1_bss_6E8->scen[3].f2) {
            lbl_1_bss_6E8->scen[3].state++;
        }
        break;
    case 2:
        lbl_1_bss_6E8->scen[3].timer++;
        lbl_1_bss_6E8->scen[3].f0 = (f32) (7.5 + (7.5 * cos((3.141592653589793 * (f64) lbl_1_bss_6E8->scen[3].timer) / 180.0)));
        lbl_1_bss_6E8->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_6E8->scen[3].f0) / 360.0f);
        slot6->rot[2] = (f32) (slot6->rot[2] - lbl_1_bss_6E8->scen[3].f0);
        slot6->pos[0] = (f32) (slot6->pos[0] + lbl_1_bss_6E8->scen[3].f1);
        if (lbl_1_bss_6E8->scen[3].timer >= 0x5A) {
            lbl_1_bss_6E8->scen[3].state++;
        }
        break;
    case 3:
        lbl_1_bss_6E8->scen[3].timer++;
        if (lbl_1_bss_6E8->scen[3].timer >= 0xB4) {
            lbl_1_bss_6E8->scen[3].timer = 0xB4;
        }
        lbl_1_bss_6E8->scen[3].f0 = (f32) (7.5 - (7.5 * cos((3.141592653589793 * (f64) lbl_1_bss_6E8->scen[3].timer) / 180.0)));
        lbl_1_bss_6E8->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_6E8->scen[3].f0) / 360.0f);
        if (slot6->pos[0] < 1000.0f) {
            slot6->rot[2] = (f32) (slot6->rot[2] - lbl_1_bss_6E8->scen[3].f0);
            slot6->pos[0] = (f32) (slot6->pos[0] + lbl_1_bss_6E8->scen[3].f1);
        } else if (lbl_1_bss_6E8->scen[0].state == 1) {
            lbl_1_bss_6E8->scen[3].state = 0;
        }
        break;
    case 4:
        lbl_1_bss_6E8->scen[3].timer++;
        if (lbl_1_bss_6E8->scen[3].timer >= 0x14) {
            slot6->rot[2] = (f32) (slot6->rot[2] - lbl_1_bss_6E8->scen[3].f0);
            slot6->pos[0] = (f32) (slot6->pos[0] + lbl_1_bss_6E8->scen[3].f1);
            if (slot6->pos[0] >= lbl_1_bss_6E8->scen[3].f2) {
                lbl_1_bss_6E8->scen[3].state++;
                lbl_1_bss_6E8->scen[3].timer = 0;
            }
        }
        break;
    case 5:
        lbl_1_bss_6E8->scen[3].timer++;
        lbl_1_bss_6E8->scen[3].f0 = (f32) (10.0 * cos((3.141592653589793 * (f64) lbl_1_bss_6E8->scen[3].timer) / 180.0));
        lbl_1_bss_6E8->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_6E8->scen[3].f0) / 360.0f);
        slot6->rot[2] = (f32) (slot6->rot[2] - lbl_1_bss_6E8->scen[3].f0);
        slot6->pos[0] = (f32) (slot6->pos[0] + lbl_1_bss_6E8->scen[3].f1);
        if (lbl_1_bss_6E8->scen[3].timer == 0x5A) {
            lbl_1_bss_6E8->scen[3].state++;
            lbl_1_bss_6E8->scen[3].timer = 0;
        }
        break;
    case 6:
        if (lbl_1_bss_6E8->scen[0].state == 2) {
            lbl_1_bss_6E8->scen[3].state++;
        }
        break;
    case 7:
        lbl_1_bss_6E8->scen[3].timer++;
        if (lbl_1_bss_6E8->scen[3].timer >= 0x96) {
            lbl_1_bss_6E8->scen[3].timer = 0x96;
        }
        if (lbl_1_bss_6E8->scen[3].timer >= 0x3C) {
            lbl_1_bss_6E8->scen[3].f0 = (f32) (10.0 * sin((3.141592653589793 * (f64) (lbl_1_bss_6E8->scen[3].timer - 0x3C)) / 180.0));
            lbl_1_bss_6E8->scen[3].f1 = (f32) ((250.0f * lbl_1_bss_6E8->scen[3].f0) / 360.0f);
            if (slot6->pos[0] < 1000.0f) {
                if (lbl_1_bss_6E8->scen[3].timer >= 0x46) {
                    slot6->rot[2] = (f32) (slot6->rot[2] - lbl_1_bss_6E8->scen[3].f0);
                }
                slot6->pos[0] = (f32) (slot6->pos[0] + lbl_1_bss_6E8->scen[3].f1);
            } else if (lbl_1_bss_6E8->scen[0].state == 1) {
                lbl_1_bss_6E8->scen[3].state = 0;
                lbl_1_bss_6E8->scen[3].f0 = 0.0f;
            }
        }
        break;
    }
    slot8->pos[0] = slot6->pos[0];
    slot8->pos[1] = (f32) (slot6->pos[1] - 40.0f);
    slot8->pos[2] = slot6->pos[2];
}

static void fn_1_B414(void)
{
    M547Slot *slot = &lbl_1_bss_6E8->slots->slot[7];

    switch (lbl_1_bss_6E8->scen[4].state) {
    case 0:
        if (lbl_1_bss_6E8->scen[0].state == 2) {
            lbl_1_bss_6E8->scen[4].state++;
            lbl_1_bss_6E8->scen[4].timer = 0;
            Hu3DMotionSpeedSet(slot->model, 0.5f);
            Hu3DMotionTimeSet(slot->model, 0.0f);
        }
        break;
    case 1:
        lbl_1_bss_6E8->scen[4].timer++;
        slot->pos[0] = (f32) (((lbl_1_bss_6E8->scen[4].timer * 0xFA0) / 200) - 0x7D0);
        if (lbl_1_bss_6E8->scen[4].timer == 0xC8) {
            lbl_1_bss_6E8->scen[4].state++;
        }
        break;
    case 2:
        if (lbl_1_bss_6E8->scen[0].state == 1) {
            lbl_1_bss_6E8->scen[4].state = 0;
        }
        break;
    }
}
