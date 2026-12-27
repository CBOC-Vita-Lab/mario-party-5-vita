#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "math.h"
#include <string.h>

#include "REL/m550dll.h"

typedef struct M550Vec3_s {
    f32 x;
    f32 y;
    f32 z;
} M550Vec3;

static M550Work *lbl_1_bss_1FC0;

static M550Vec3 lbl_1_data_3D8[6] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
static s16 lbl_1_data_420[2] = { 0, 0 };
extern s32 lbl_1_data_0[2];

static void fn_1_6600(void);
static void fn_1_6B6C(void);
static void fn_1_6DA4(void);
static void fn_1_719C(void);
static void fn_1_7C4C(void);
static void fn_1_7EE0(void);
static void fn_1_8350(void);

static void (*lbl_1_data_424[7])(void) = { fn_1_6600, fn_1_6B6C, fn_1_6DA4, fn_1_719C, fn_1_7C4C, fn_1_7EE0, fn_1_8350 };

// Leading groups of the slot table: slots 0-1 stage, slots 2-3 characters.
typedef struct M550SlotGroups_s {
    M550Slot stage[2];
    M550Slot chr[2];
} M550SlotGroups;
#define M550_CHR(n) (((M550SlotGroups *) lbl_1_bss_1FC0->slots)->chr[n])

// Model data id at byte offset OFF of the model id table, index N of that group.
#define M550_MODELID_OFF(off, n) (*(s32 *) ((u8 *) lbl_1_bss_1FC0->modelIds + (n) * 4 + (off)))

void fn_1_4E8C(M550Work *work, M550Slot *slots, s32 *modelIds)
{
    s16 i;
    s16 p;
    s16 tmp;

    lbl_1_bss_1FC0 = work;
    memset(lbl_1_bss_1FC0, 0, 0xA14);
    lbl_1_bss_1FC0->slots = slots;
    lbl_1_bss_1FC0->modelIds = modelIds;
    p = 0;
    do {
        for (i = 0; i < 4; i++) {
            if (p == (tmp = GwPlayerConf[i].grp)) {
                lbl_1_bss_1FC0->player[p].idx = i;
                p++;
                if (p >= 2) {
                    break;
                }
            }
        }
    } while (p < 2);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1FC0->player[i].charNo = GwPlayerConf[lbl_1_bss_1FC0->player[i].idx].charNo;
        lbl_1_bss_1FC0->player[i].padNo = GwPlayerConf[lbl_1_bss_1FC0->player[i].idx].padNo;
        tmp = GwPlayerConf[lbl_1_bss_1FC0->player[i].idx].type;
        if (tmp != 0) {
            lbl_1_bss_1FC0->player[i].cpuLvl = GwPlayerConf[lbl_1_bss_1FC0->player[i].idx].dif + 1;
        }
    }
}

void fn_1_50D8(s16 arg0)
{
    M550Slot *s;
    s32 i;
    s16 last;
    s32 j;
    s16 k;
    s16 m;

    lbl_1_bss_1FC0->unkFC = arg0;
    for (k = 0; k < 2; k++) {
        m = (s32) k;
        last = lbl_1_bss_1FC0->slots[m].model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1FC0->modelIds[k], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(last, 1U);
        Hu3DModelCameraSet(last, 1U);
        Hu3DModelPosSetV(last, (Point3d *) &lbl_1_data_3D8[k]);
        Hu3DModelRotSet(last, 0.0f, -22.5f, 0.0f);
        lbl_1_bss_1FC0->slots[m].pos.x = lbl_1_data_3D8[k].x;
        lbl_1_bss_1FC0->slots[m].pos.y = lbl_1_data_3D8[k].y;
        lbl_1_bss_1FC0->slots[m].pos.z = lbl_1_data_3D8[k].z;
        lbl_1_bss_1FC0->slots[m].rot.x = 0.0f;
        lbl_1_bss_1FC0->slots[m].rot.y = 22.5f;
        lbl_1_bss_1FC0->slots[m].rot.z = 0.0f;
        Hu3DMotionTimeSet(last, 0.0f);
        Hu3DMotionSpeedSet(last, 0.25f);
        Hu3DModelAttrSet(last, 0x40000001U);
        Hu3DModelLayerSet(last, 1);
        Hu3DModelAttrReset(last, 1U);
    }
    for (i = 0; i < 3; i++) {
        s = &lbl_1_bss_1FC0->slots[(i * 3) + 0x97];
        for (j = 0; j < 3; j++, s++) {
            if (j == 0) {
                last = s->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1FC0->modelIds[i + 0x2F], 0x10000000, HEAP_MODEL));
            } else {
                s->model = Hu3DModelLink(last);
            }
            Hu3DModelAttrSet(s->model, 1U);
            Hu3DMotionTimeSet(s->model, 50.0f);
            Hu3DMotionSpeedSet(s->model, 0.5f);
            Hu3DModelCameraSet(s->model, 1U);
            Hu3DModelLayerSet(s->model, 1);
        }
    }
    for (i = 0; i < 2; i++) {
        s = &lbl_1_bss_1FC0->slots[i + 0xA1];
        s->model = Hu3DModelCreate(HuDataSelHeapReadNum(M550_MODELID_OFF(0xCC, i), 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(s->model, 1U);
        Hu3DMotionSpeedSet(s->model, 0.5f);
        Hu3DModelCameraSet(s->model, 1U);
        Hu3DMotionTimeSet(s->model, 0.0f);
        Hu3DModelLayerSet(s->model, 7);
        s = &lbl_1_bss_1FC0->slots[(i * 2) + 0xA3];
        for (j = 0; j < 2; j++, s++) {
            if (j == 0) {
                last = s->model = Hu3DModelCreate(HuDataSelHeapReadNum(M550_MODELID_OFF(0xD4, i), 0x10000000, HEAP_MODEL));
            } else {
                s->model = Hu3DModelLink(last);
            }
            Hu3DModelAttrSet(s->model, 1U);
            Hu3DMotionSpeedSet(s->model, 0.5f);
            Hu3DModelCameraSet(s->model, 1U);
            Hu3DMotionTimeSet(s->model, 0.0f);
            Hu3DModelAttrSet(s->model, 0x40000001U);
            Hu3DModelLayerSet(s->model, 3);
        }
    }
    for (i = 0; i < 3; i++) {
        // NONMATCHING: harmless - the original reads these two init tables from lbl_1_rodata_158/164, which the split puts
        // in game.s's rodata (same values 0xA0,0xA7,0xA8 / 0x32,0x37,0x38); here they are local rodata.
        s32 slotNo[3] = { 0xA0, 0xA7, 0xA8 };
        s32 modelNo[3] = { 0x32, 0x37, 0x38 };

        s = &lbl_1_bss_1FC0->slots[slotNo[i]];
        s->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1FC0->modelIds[modelNo[i]], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(s->model, 1U);
        Hu3DModelCameraSet(s->model, 1U);
        if (i < 2) {
            Hu3DModelLayerSet(s->model, 4);
        } else {
            Hu3DModelLayerSet(s->model, 1);
        }
    }
    for (i = 0; i < 10; i++) {
        s = &lbl_1_bss_1FC0->slots[i + 0xA9];
        if (i == 0) {
            last = s->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1FC0->modelIds[0x39], 0x10000000, HEAP_MODEL));
        } else {
            s->model = Hu3DModelLink(last);
        }
        Hu3DModelAttrSet(s->model, 1U);
        Hu3DModelCameraSet(s->model, 1U);
        Hu3DModelLayerSet(s->model, 4);
    }
    for (i = 0; i < 2; i++) {
        s = &lbl_1_bss_1FC0->slots[(i * 2) + 0xB3];
        for (j = 0; j < 2; j++, s++) {
            Hu3DModelAttrSet(s->model, 1U);
            if (j == 0) {
                last = s->model = Hu3DModelCreate(HuDataSelHeapReadNum(M550_MODELID_OFF(0xE8, i), 0x10000000, HEAP_MODEL));
                lbl_1_data_420[i] = Hu3DJointMotion(s->model, HuDataSelHeapReadNum(lbl_1_data_0[i], 0x10000000, HEAP_MODEL));
                Hu3DModelScaleSet(s->model, 2.2f, 2.2f, 2.2f);
            } else {
                s->model = Hu3DModelLink(last);
                Hu3DModelScaleSet(s->model, 1.0f, 1.0f, 1.0f);
            }
            Hu3DMotionSet(s->model, lbl_1_data_420[i]);
            Hu3DMotionSpeedSet(s->model, 1.0f);
            Hu3DModelAttrSet(s->model, 0x40000001U);
            Hu3DModelCameraSet(s->model, 1U);
            Hu3DModelLayerSet(s->model, 1);
        }
    }
}

void fn_1_58F4(M550F8 *arg0, M550F8 *arg1)
{
    lbl_1_bss_1FC0->dataIds[0] = arg0->dataNum;
    lbl_1_bss_1FC0->dataIds[1] = arg1->dataNum;
}

void fn_1_5918(void *arg0, void *arg1)
{
    lbl_1_bss_1FC0->motIds[0] = (s16 *) arg0;
    lbl_1_bss_1FC0->motIds[1] = (s16 *) arg1;
}

void fn_1_593C(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        M550_CHR(i).model = CharModelCreate(lbl_1_bss_1FC0->player[i].charNo, 1);
        Hu3DModelPosSet(M550_CHR(i).model, (f32) ((i * 0x1A4) - 0xD2), 1000.0f, 0.0f);
        lbl_1_bss_1FC0->slots[i + 2].pos.x = (f32) ((i * 0x1A4) - 0xD2);
        lbl_1_bss_1FC0->slots[i + 2].pos.y = 1000.0f;
        lbl_1_bss_1FC0->slots[i + 2].pos.z = 0.0f;
        lbl_1_bss_1FC0->slots[i + 2].rot.x = 0.0f;
        lbl_1_bss_1FC0->slots[i + 2].rot.y = 90.0f + (f32) (i * 0xB4);
        lbl_1_bss_1FC0->slots[i + 2].rot.z = 0.0f;
        Hu3DModelAttrSet(M550_CHR(i).model, 0x40000001U);
        Hu3DModelCameraSet(M550_CHR(i).model, 1U);
        Hu3DModelLayerSet(M550_CHR(i).model, 4);
    }
}

void fn_1_5BD8(OMOBJ *obj)
{
    s32 i;
    s32 ax;
    s32 outX;
    s32 ay;
    s32 outY;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1FC0->player[i].cpuLvl != 0) {
            memset(&lbl_1_bss_1FC0->player[i].btn, 0, 0x14);
        } else {
            lbl_1_bss_1FC0->player[i].btn = HuPadBtn[lbl_1_bss_1FC0->player[i].padNo];
            lbl_1_bss_1FC0->player[i].btnDown = HuPadBtnDown[lbl_1_bss_1FC0->player[i].padNo];
            lbl_1_bss_1FC0->player[i].btnRep = HuPadBtnRep[lbl_1_bss_1FC0->player[i].padNo];
            lbl_1_bss_1FC0->player[i].stkX = (s8) HuPadStkX[lbl_1_bss_1FC0->player[i].padNo];
            if (lbl_1_bss_1FC0->player[i].stkX >= 0) {
                ax = lbl_1_bss_1FC0->player[i].stkX;
            } else {
                ax = -lbl_1_bss_1FC0->player[i].stkX;
            }
            if (ax < 10) {
                outX = 0;
            } else {
                outX = lbl_1_bss_1FC0->player[i].stkX;
            }
            lbl_1_bss_1FC0->player[i].stkX = outX;
            lbl_1_bss_1FC0->player[i].stkY = (s8) HuPadStkY[lbl_1_bss_1FC0->player[i].padNo];
            if (lbl_1_bss_1FC0->player[i].stkY >= 0) {
                ay = lbl_1_bss_1FC0->player[i].stkY;
            } else {
                ay = -lbl_1_bss_1FC0->player[i].stkY;
            }
            if (ay < 10) {
                outY = 0;
            } else {
                outY = lbl_1_bss_1FC0->player[i].stkY;
            }
            lbl_1_bss_1FC0->player[i].stkY = outY;
            lbl_1_bss_1FC0->player[i].subStkX = (s8) HuPadSubStkX[lbl_1_bss_1FC0->player[i].padNo];
            lbl_1_bss_1FC0->player[i].subStkY = (s8) HuPadSubStkY[lbl_1_bss_1FC0->player[i].padNo];
            lbl_1_bss_1FC0->player[i].trigL = HuPadTrigL[lbl_1_bss_1FC0->player[i].padNo];
            lbl_1_bss_1FC0->player[i].trigR = HuPadTrigR[lbl_1_bss_1FC0->player[i].padNo];
            lbl_1_bss_1FC0->player[i].dStk = HuPadDStk[lbl_1_bss_1FC0->player[i].padNo];
            lbl_1_bss_1FC0->player[i].dStkRep = HuPadDStkRep[lbl_1_bss_1FC0->player[i].padNo];
        }
    }
}

void fn_1_6094(void)
{
    s16 p;
    s16 k;

    for (p = 0; p < 2; p++) {
        for (k = 0; k < 5; k++) {
            lbl_1_bss_1FC0->motIds[p][k] = CharMotionCreate(lbl_1_bss_1FC0->player[p].charNo, lbl_1_bss_1FC0->dataIds[p][k]);
        }
    }
    for (p = 0; p < 2; p++) {
        lbl_1_bss_1FC0->mot[p].motCur = -1;
        lbl_1_bss_1FC0->mot[p].speedReq = 1.0f;
        lbl_1_bss_1FC0->mot[p].speedCur = 1.0f;
    }
}

void fn_1_61E8(OMOBJ *obj)
{
    s16 p;
    M550MotState *st;
    s16 slot;

    for (p = 0; p < 2; p++) {
        st = &lbl_1_bss_1FC0->mot[p];
        slot = p + 2;
        if (st->motReq != st->motCur) {
            Hu3DMotionSet(lbl_1_bss_1FC0->slots[slot].model, lbl_1_bss_1FC0->motIds[p][st->motReq]);
            st->motCur = st->motReq;
            st->maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_1FC0->slots[slot].model);
        }
        if (st->speedReq != st->speedCur) {
            Hu3DMotionSpeedSet(lbl_1_bss_1FC0->slots[slot].model, st->speedReq);
            st->speedCur = st->speedReq;
        }
        if (st->attrReq != st->attrCur) {
            Hu3DModelAttrSet(lbl_1_bss_1FC0->slots[slot].model, st->attrReq);
            st->attrCur = st->attrReq;
        }
        if (st->attrReset != 0) {
            Hu3DModelAttrReset(lbl_1_bss_1FC0->slots[slot].model, st->attrReset);
            st->attrReset = ~st->attrReset;
            st->attrCur = st->attrReq = st->attrReq & st->attrReset;
            st->attrReset = 0;
        }
        if (st->timeReq != st->timeCur) {
            Hu3DMotionTimeSet(lbl_1_bss_1FC0->slots[slot].model, st->timeReq);
        }
        switch (st->shiftState) {
        case 0:
            break;
        case 1:
            Hu3DMotionShiftSet(lbl_1_bss_1FC0->slots[slot].model, lbl_1_bss_1FC0->motIds[p][st->shiftMot], st->shiftTime, st->shiftFrames, st->shiftAttr);
            st->shiftMaxTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_1FC0->slots[slot].model);
            st->shiftState = 2;
            break;
        case 2:
            st->shiftTime -= 1.0f;
            if (st->shiftTime <= 0.0f) {
                st->shiftState = 3;
            }
            break;
        case 3:
            st->maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_1FC0->slots[slot].model);
            st->timeCur = st->timeReq;
            st->shiftState = 0;
            st->motReq = st->motCur = st->shiftMot;
            break;
        }
        st->timeReq = Hu3DMotionTimeGet(lbl_1_bss_1FC0->slots[slot].model);
        st->timeCur = st->timeReq;
        st->endFlag = Hu3DMotionEndCheck(lbl_1_bss_1FC0->slots[slot].model);
        if (st->endFlag != 0 && st->chainOn != 0) {
            st->endFlag = 0;
            st->chainOn = 0;
            st->motReq = st->chainMot;
            st->timeReq = st->chainTime;
            st->attrReq = st->chainAttr;
            st->attrReset = st->chainReset;
        }
    }
}

void fn_1_65AC(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        lbl_1_data_424[i]();
    }
}

static void fn_1_6600(void)
{
    s32 slotNo[5] = { 0x97, 0x9A, 0x9D, 0x98, 0x9E };
    f32 ang[5] = { 152.0f, 191.0f, 207.0f, 176.0f, 170.0f };
    f32 radius[5] = { 5000.0f, 3200.0f, 5500.0f, 7000.0f, 6800.0f };
    f32 yOff[5] = { -800.0f, -900.0f, -800.0f, -300.0f, -400.0f };
    M550StageRec *r;
    M550Slot *s;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        r = &lbl_1_bss_1FC0->stage[i];
        s = &lbl_1_bss_1FC0->slots[slotNo[i]];
        if (r->init == 0) {
            r->init = 1;
            r->cnt[0] = 0;
            r->cnt[1] = 0;
            r->cnt[2] = 0;
            r->unk2C = ang[i];
            r->unk30 = radius[i];
            r->unk34 = i * 0x2D;
            r->unk38 = yOff[i];
            s->pos.x = r->unk30 * sin((3.141592653589793 * r->unk2C) / 180.0);
            s->pos.z = r->unk30 * cos((3.141592653589793 * r->unk2C) / 180.0);
            s->pos.y = (1000.0f - (f32) (i * 0xC8)) + (200.0 * sin((3.141592653589793 * r->unk34) / 180.0));
            Hu3DModelAttrReset(s->model, 1U);
            Hu3DMotionTimeSet(s->model, 50.0f);
            Hu3DMotionSpeedSet(s->model, 0.5f);
            Hu3DModelPosSetV(s->model, &s->pos);
            if (i == 3) {
                Hu3DModelScaleSet(s->model, 0.75f, 0.75f, 0.75f);
            } else if (i == 4) {
                Hu3DModelScaleSet(s->model, 1.8f, 1.8f, 1.8f);
            } else {
                Hu3DModelScaleSet(s->model, 0.9f, 0.9f, 0.9f);
            }
        }
        for (j = 0; j < 3; j++) {
            r->cnt[j] += 1;
            switch (j) {
            case 0:
                if (r->cnt[j] >= 0x10) {
                    r->cnt[j] = 0;
                    r->unk2C += 0.001;
                }
                break;
            case 1:
                if (r->cnt[j] >= 0x64) {
                    r->cnt[j] = 0;
                    Hu3DMotionTimeSet(s->model, 50.0f);
                }
                break;
            case 2:
                if (r->cnt[j] >= 4) {
                    r->cnt[j] = 0;
                    r->unk34 += 1.0f;
                }
                break;
            }
        }
        s->pos.x = r->unk30 * sin((3.141592653589793 * r->unk2C) / 180.0);
        s->pos.z = r->unk30 * cos((3.141592653589793 * r->unk2C) / 180.0);
        s->pos.y = (1000.0f + r->unk38) + (200.0 * sin((3.141592653589793 * r->unk34) / 180.0));
    }
}

static void fn_1_6B6C(void)
{
    s32 slotNo[4] = { 0xA3, 0xA5, 0xA4, 0xA6 };
    M550StageRec *r;
    M550Slot *s;
    s32 i;

    for (i = 0; i < 4; i++) {
        r = &lbl_1_bss_1FC0->stage[5 + i];
        s = &lbl_1_bss_1FC0->slots[slotNo[i]];
        if (r->init == 0) {
            r->init = 1;
            r->cnt[0] = 0;
            s->pos.x = 0.0f;
            s->pos.y = 0.0f;
            s->pos.z = 0.0f;
            s->rot.y = (i * 0x1E) - 0xF;
            Hu3DModelAttrReset(s->model, 1U);
            Hu3DMotionTimeSet(s->model, i * 0x19);
            Hu3DMotionSpeedSet(s->model, 0.5f);
            Hu3DModelPosSetV(s->model, &s->pos);
            Hu3DModelRotSetV(s->model, &s->rot);
            Hu3DModelAttrSet(s->model, 0x40000001U);
        }
        r->cnt[0] += 1;
        s->rot.y -= 0.01;
        if (s->rot.y <= -45.0f) {
            s->rot.y = 75.0f;
        }
    }
    s = &lbl_1_bss_1FC0->slots[0];
    s->rot.y -= 0.005f;
}

void fn_1_6D8C(void)
{
    lbl_1_bss_1FC0->stage[9].cnt[0] = -1;
}

static void fn_1_6DA4(void)
{
    s32 slotNo[1] = { 0xA7 };
    M550StageRec *r;
    M550Slot *s;

    r = &lbl_1_bss_1FC0->stage[9];
    s = &lbl_1_bss_1FC0->slots[slotNo[0]];
    if (r->cnt[0] >= -1) {
        if (r->cnt[0] == -1) {
            Hu3DModelAttrSet(s->model, 1U);
            r->cnt[0] -= 1;
            return;
        }
        if (r->init == 0) {
            r->init = 1;
            r->cnt[0] = 0;
            r->cnt[1] = 0;
            r->cnt[2] = 0;
            r->unk10 = 0;
            r->unk18 = 0;
            s->pos.x = -1100.0f;
            s->pos.y = 1850.0f;
            s->pos.z = -2800.0f;
            s->rot.x = 0.0f;
            s->rot.z = 0.0f;
            Hu3DModelPosSetV(s->model, &s->pos);
            Hu3DModelAttrReset(s->model, 1U);
            Hu3DMotionTimeSet(s->model, 0.0f);
            Hu3DMotionSpeedSet(s->model, 1.0f);
            r->unk2C = 1.0f;
            fn_1_984(0xA7, r->unk2C);
            return;
        }
        r->cnt[0] = (r->cnt[0] + 1) % 360;
        s->rot.z = 2.0 * sin((3.141592653589793 * r->cnt[0]) / 180.0);
        switch (r->unk18) {
        case 0:
            r->cnt[1] += 1;
            r->unk2C = 1.0 - (0.4 * sin((3.141592653589793 * ((r->cnt[1] * 0x5A) / 16)) / 180.0));
            fn_1_984(0xA7, r->unk2C);
            if (r->cnt[1] == 0x10) {
                r->cnt[1] = 0;
                r->cnt[2] = (rand8() % 60) + 0x40;
                r->unk18 += 1;
                return;
            }
            break;
        case 1:
            if (r->cnt[1]++ >= r->cnt[2]) {
                fn_1_984(0xA7, 1.0f);
                r->unk10 = (r->unk10 + 1) % 6;
                if (r->unk10 == 1 || r->unk10 == 4) {
                    r->unk18 = 0;
                } else {
                    r->unk18 += 1;
                }
                r->cnt[1] = 0;
                return;
            }
            break;
        case 2:
            if (r->cnt[1]++ >= 6) {
                fn_1_984(0xA7, 0.6f);
                r->unk18 = 0;
                r->cnt[1] = 0;
            }
            break;
        }
    }
}

// NONMATCHING: two commutative fmul operand orders (pos.y sine product) differ in fn_1_719C
static void fn_1_719C(void)
{
    s32 slotNo[6] = { 0xA8, 0xB3, 0xB5, 0xB4, 0xB6, 0xA9 };
    f32 radius[5] = { 2900.0f, 700.0f, 700.0f, 300.0f, 300.0f };
    f32 ang[5] = { 90.0f, 180.0f, 0.0f, 90.0f, 270.0f };
    f32 spd[5] = { 0.3f, 0.5f, 0.5f, 0.5f, 0.5f };
    f32 base[6] = { 1000.0f, 1200.0f, -6600.0f, -550.0f, 550.0f, -3120.0f };
    f64 v;
    M550StageRec *r;
    M550Slot *s;
    M550Slot *t;
    s32 i;

    for (i = 0; i < 5; i++) {
        r = &lbl_1_bss_1FC0->stage[i + 0xA];
        s = &lbl_1_bss_1FC0->slots[slotNo[i]];
        if (r->init == 0) {
            r->init = 1;
            r->cnt[0] = 0;
            Hu3DModelAttrReset(s->model, 1U);
            Hu3DMotionTimeSet(s->model, 0.0f);
            if (i == 0) {
                Hu3DMotionSpeedSet(s->model, 4.0f);
            } else {
                Hu3DMotionSpeedSet(s->model, 1.0f);
            }
            Hu3DModelAttrSet(s->model, 0x40000001U);
            r->unk2C = radius[i];
            r->unk30 = ang[i];
            r->unk34 = spd[i];
        }
        r->unk30 += r->unk34;
        if (i == 0) {
            if (r->unk30 > 270.0f) {
                r->unk30 = 0.0f;
                r->unk1C = 0;
            }
            if (r->unk30 > 0.0f) {
                if (r->unk30 <= 90.0f) {
                    r->unk30 -= 3.0f * r->unk34 / 4.0f;
                }
            }
        }
        if (r->unk34 >= 0.0f) {
            s->rot.y = 90.0f + r->unk30;
        } else {
            s->rot.y = 270.0f + r->unk30;
        }
        switch (i) {
        case 0:
            if (r->unk18 == 0) {
                s->pos.x = r->unk2C * sin((3.141592653589793 * r->unk30) / 180.0);
                s->pos.z = r->unk2C * cos((3.141592653589793 * r->unk30) / 180.0);
                v = sin((3.141592653589793 * (180.0f + r->unk30)) / 180.0);
                s->pos.y = 400.0 + ((5000.0 * sin(0.20943951023931953)) * v);
                s->rot.x = 12.0 * sin((3.141592653589793 * (90.0f + r->unk30)) / 180.0);
                if (r->unk1C == 0 && r->unk30 > 180.0f) {
                    r->unk18 += 1;
                    r->unk3C = s->pos.x + (600.0 * cos((3.141592653589793 * (90.0f + s->rot.x)) / 180.0));
                    r->unk40 = s->pos.y + (600.0 * sin((3.141592653589793 * (90.0f + s->rot.x)) / 180.0));
                    r->unk44 = (90.0f + s->rot.x) - 180.0f;
                    r->unk10 = 0;
                    r->unk34 = 0.0f;
                    r->unk1C = 1;
                }
            } else {
                r->unk44 -= 1.5;
                s->rot.x -= 1.5;
                s->pos.x = r->unk3C + (600.0 * cos((3.141592653589793 * r->unk44) / 180.0));
                s->pos.y = r->unk40 + (600.0 * sin((3.141592653589793 * r->unk44) / 180.0));
                if (r->unk10++ >= 0xEF) {
                    r->unk34 = 0.3f;
                    r->unk18 = 0;
                }
            }
            r->cnt[0] += 1;
            if (r->cnt[0] >= 0xF) {
                r->cnt[0] = 0;
                t = &lbl_1_bss_1FC0->slots[slotNo[5] + r->cnt[1]];
                Hu3DModelAttrReset(t->model, 1U);
                Hu3DMotionTimeSet(t->model, 0.0f);
                Hu3DMotionSpeedSet(t->model, 1.0f);
                if (r->unk18 == 0) {
                    t->pos.x = r->unk2C * sin((3.141592653589793 * (r->unk30 - r->unk34)) / 180.0);
                    t->pos.z = r->unk2C * cos((3.141592653589793 * (r->unk30 - r->unk34)) / 180.0);
                    v = sin((3.141592653589793 * (180.0f + (r->unk30 - r->unk34))) / 180.0);
                    t->pos.y = 400.0 + ((5000.0 * sin(0.20943951023931953)) * v);
                } else {
                    t->pos.x = r->unk3C + (600.0 * cos((3.141592653589793 * (1.5f + r->unk44)) / 180.0));
                    t->pos.y = r->unk40 + (600.0 * sin((3.141592653589793 * (1.5f + r->unk44)) / 180.0));
                    t->pos.z = s->pos.z;
                }
                Hu3DModelPosSetV(t->model, &t->pos);
                r->cnt[1] = (r->cnt[1] + 1) % 10;
            }
            break;
        case 1:
        case 2:
            s->pos.x = base[0] + (r->unk2C * sin((3.141592653589793 * r->unk30) / 180.0));
            s->pos.z = base[2] + (r->unk2C * cos((3.141592653589793 * r->unk30) / 180.0));
            s->pos.y = base[1];
            break;
        case 3:
        case 4:
            s->pos.x = base[3] + (r->unk2C * sin((3.141592653589793 * r->unk30) / 180.0));
            s->pos.z = base[5] + (r->unk2C * cos((3.141592653589793 * r->unk30) / 180.0));
            s->pos.y = base[4];
            break;
        }
    }
}

void fn_1_7C00(void)
{
    lbl_1_bss_1FC0->stage[15].cnt[0] = -1;
    Hu3DModelAttrSet(lbl_1_bss_1FC0->slots[161].model, 1U);
}

static void fn_1_7C4C(void)
{
    s32 slotNo[1] = { 0xA1 };
    M550StageRec *r;
    M550Slot *slot;

    r = &lbl_1_bss_1FC0->stage[15];
    slot = &lbl_1_bss_1FC0->slots[161];
    if (r->cnt[0] >= -1) {
        if (r->cnt[0] == -1) {
            Hu3DModelAttrSet(slot->model, 1U);
            r->cnt[0] = r->cnt[0] - 1;
        }
        if (r->init == 0) {
            if (r->cnt[0]++ > 0x320) {
                r->init = 1;
                r->cnt[0] = 0;
                Hu3DModelAttrReset(slot->model, 1U);
                Hu3DMotionTimeSet(slot->model, 50.0f);
                Hu3DMotionSpeedSet(slot->model, 0.5f);
                Hu3DModelScaleSet(slot->model, 2.0f, 2.0f, 2.0f);
                slot->pos.x = -2000.0f;
                slot->pos.z = 2000.0f;
                slot->pos.y = 1200.0f;
                Hu3DModelPosSetV(slot->model, &slot->pos);
            }
        }
        if (r->init == 1) {
            r->cnt[0] = r->cnt[0] + 1;
            if (r->cnt[0] >= 0x63) {
                Hu3DMotionTimeSet(slot->model, 51.0f);
                r->cnt[0] = 0;
            }
            slot->pos.x += 5.0f;
            if (slot->pos.x > 4000.0f) {
                r->init = 2;
                r->cnt[0] = 0;
                r->cnt[1] = ((rand8() % 5) * 0x1E) + 0x258;
            }
        }
        if (r->init == 2) {
            if (r->cnt[0]++ >= r->cnt[1]) {
                slot->pos.x = -2000.0f;
                r->init = 1;
            }
        }
    }
}

void fn_1_7E94(void)
{
    Hu3DModelAttrSet(lbl_1_bss_1FC0->slots[162].model, 1U);
    lbl_1_bss_1FC0->stage[16].init = -1;
}

static void fn_1_7EE0(void)
{
    s32 slotNo[1] = { 0xA2 };
    M550StageRec *r;
    M550Slot *slot;

    r = &lbl_1_bss_1FC0->stage[16];
    slot = &lbl_1_bss_1FC0->slots[slotNo[0]];
    if (r->init >= 0) {
        switch (r->init) {
        case 0:
            if (r->cnt[0]++ > 0x12C) {
                r->cnt[0] = -0xC8;
                r->init = 1;
                Hu3DModelAttrReset(slot->model, 1U);
                Hu3DMotionTimeSet(slot->model, 0.0f);
                Hu3DMotionSpeedSet(slot->model, 0.25f);
                slot->pos.x = -4356.0f;
                slot->pos.z = -13000.0f;
                slot->pos.y = 0.0f;
                Hu3DModelPosSetV(slot->model, &slot->pos);
                return;
            }
            break;
        case 1:
            r->cnt[0] = r->cnt[0] + 1;
            if (r->cnt[0] >= 0xC8) {
                r->cnt[0] = 0;
                Hu3DMotionTimeSet(slot->model, 51.0f);
            }
            slot->pos.x += 14.85 * sin(0.39269908169872414);
            slot->pos.z += 14.85 * cos(0.39269908169872414);
            if (slot->pos.z >= 2000.0f) {
                r->init = 2;
                r->cnt[0] = 0;
                r->cnt[1] = ((rand8() % 8) * 0x1E) + 0x12C;
                return;
            }
            break;
        case 2:
            if (r->cnt[0]++ >= r->cnt[1]) {
                r->init = 1;
                Hu3DMotionTimeSet(slot->model, 0.0f);
                slot->pos.x = ((rand8() % 4) * 0x1F4) - 0x1104;
                slot->pos.z = -13000.0f;
                r->cnt[0] = -0xC8;
            }
            break;
        }
    }
}

void fn_1_8190(void)
{
    Point3d pos[4] = { { -700.0f, -1600.0f, 1100.0f }, { 1100.0f, -1100.0f, -500.0f }, { 800.0f, -2700.0f, 1200.0f }, { -800.0f, -500.0f, -600.0f } };
    f32 scale[4] = { 1.0f, 1.2f, 0.7f, 1.5f };
    s32 ids[4] = { 0x99, 0x9B, 0x9C, 0x9F };
    s32 i;
    M550Slot *s;

    for (i = 0; i < 4; i++) {
        s = &lbl_1_bss_1FC0->slots[ids[i]];
        Hu3DModelAttrReset(s->model, 1U);
        Hu3DMotionSpeedSet(s->model, 1.0f);
        Hu3DMotionTimeSet(s->model, 50.0f);
        s->pos.x = pos[i].x;
        s->pos.y = pos[i].y;
        s->pos.z = pos[i].z;
        Hu3DModelPosSetV(s->model, &s->pos);
        Hu3DModelScaleSet(s->model, scale[i], scale[i], scale[i]);
    }
}

static void fn_1_8350(void)
{
    s32 ids[4] = { 0x99, 0x9B, 0x9C, 0x9F };
    s32 i;
    M550Slot *s;
    f32 t;

    for (i = 0; i < 4; i++) {
        s = &lbl_1_bss_1FC0->slots[ids[i]];
        t = Hu3DMotionTimeGet(s->model);
        if (t >= 99.0f) {
            Hu3DMotionTimeSet(s->model, 50.0f);
        }
    }
}
