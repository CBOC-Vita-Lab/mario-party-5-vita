#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/pad.h"
#include "string.h"

#include "REL/m574Dll.h"

#define RAND16() ((s32)(frand() & 0xFFFF))

// TODO(shared header): other m574Dll units
void fn_1_9FC(s32 idx, s32 side, s32 charNo);
s32 fn_1_928(s32 idx);
void fn_1_AAC();
f32 fn_1_CC8(f32 from, f32 to, f32 rate);
s32 fn_1_6D7C(s32 side, Vec *pos, f32 angle, f32 range, f32 dist);
M574Collider *fn_1_70B0(s32 idx, Vec *pos, Vec *vel);
void fn_1_6478(s32 side, f32 amount);
f32 fn_1_6568(s32 side);

// Work of one player (OMOBJ.data, 0x78 bytes)
typedef struct M574Player_s {
    /* 0x00 */ s32 idx;          // player number
    /* 0x04 */ s32 side;         // 0 = left team, 1 = right team
    /* 0x08 */ s32 team;         // slot 0..3 (side * 2 + position)
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s32 motion;
    /* 0x14 */ u32 padDown;
    /* 0x18 */ u32 padBtn;
    /* 0x1C */ f32 stickX;
    /* 0x20 */ f32 stickY;
    /* 0x24 */ s32 isCpu;
    /* 0x28 */ s32 level;        // CPU difficulty 0..3
    /* 0x2C */ s32 aiState;
    /* 0x30 */ s32 aiTimer;
    /* 0x34 */ s32 aiFast;
    /* 0x38 */ s32 state;
    /* 0x3C */ s32 count;
    /* 0x40 */ s32 frame;
    /* 0x44 */ s32 timer;
    /* 0x48 */ Vec pos;
    /* 0x54 */ Vec vel;
    /* 0x60 */ char pad60[0xC];
    /* 0x6C */ f32 rotY;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
} M574Player;

// CPU skill table entry (0x18 bytes)
typedef struct M574AiLevel_s {
    /* 0x00 */ f32 range;
    /* 0x04 */ s32 waitSlow;
    /* 0x08 */ s32 holdSlow;
    /* 0x0C */ s32 waitFast;
    /* 0x10 */ s32 holdFast;
    /* 0x14 */ f32 chance;
} M574AiLevel;

// Motion table entry (0xC bytes)
typedef struct M574Motion_s {
    /* 0x0 */ u16 id;
    /* 0x4 */ f32 shiftTime;
    /* 0x8 */ u32 attr;
} M574Motion;

void fn_1_1068(OMOBJ *obj);
void fn_1_1264(OMOBJ *obj);
void fn_1_1588(OMOBJ *obj);
void fn_1_17A0(OMOBJ *obj);
void fn_1_182C(OMOBJ *obj);
void fn_1_1830(OMOBJ *obj);
void fn_1_1938(OMOBJ *obj);
void fn_1_19AC(OMOBJ *obj);
OMOBJ *fn_1_1CD4(OMOBJ *obj);
void fn_1_1D54(OMOBJ *obj, u32 motion);
s32 fn_1_1E4C(OMOBJ *obj);

u32 lbl_1_data_B0[5] = { 0x8C0000, 0x8C0001, 0x8C004C, 0x8C0006, 0x8C0031 };
M574Motion lbl_1_data_C4[5] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.1f, 0x40000001 },
    { 2, 0.2f, 0 },
    { 3, 0.2f, 0 },
    { 4, 0.2f, 0 },
};
// Start positions, one per team slot
Vec lbl_1_data_100[4] = {
    { -1100.0f, 0.0f, 0.0f },
    { -220.0f, 0.0f, 0.0f },
    { 220.0f, 0.0f, 0.0f },
    { 1100.0f, 0.0f, 0.0f },
};
// Where the CPU aims from, one per team slot
Vec lbl_1_data_130[4] = {
    { -900.0f, 50.0f, 0.0f },
    { -420.0f, 50.0f, 0.0f },
    { 420.0f, 50.0f, 0.0f },
    { 900.0f, 50.0f, 0.0f },
};
f32 lbl_1_data_160[4] = { 90.0f, 270.0f, 90.0f, 270.0f };
s32 lbl_1_data_1AC[4] = { 0x24, 0x3C, 0x44, 0x5C };
M574AiLevel lbl_1_data_1BC[4] = {
    { 400.0f, 18, 16, 9, 9, 0.7f },
    { 350.0f, 19, 15, 8, 8, 0.75f },
    { 320.0f, 21, 14, 7, 7, 0.8f },
    { 300.0f, 24, 13, 6, 6, 0.85f },
};

static OMOBJ *lbl_1_bss_38[4];

// NONMATCHING: register allocation only (obj/grpNo saved registers swapped)
void fn_1_E98(HUPROCESS *process)
{
    s32 count[2] = { 0, 0 };
    s32 next[2] = { 0, 2 };
    s32 grp[4];
    OMOBJ *obj;
    s32 grpNo;
    s32 invalid;
    s32 i;

    invalid = 0;
    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grp;
        grp[i] = grpNo;
        if (grpNo >= 2) {
            invalid = 1;
        } else {
            count[grpNo]++;
        }
    }
    if (count[0] != 2 || count[1] != 2) {
        invalid = 1;
    }
    if (invalid != 0) {
        for (i = 0; i < 4; i++) {
            grp[i] = i >> 1;
        }
    }
    omMakeGroupEx(process, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_38[i] = omAddObjEx(process, 0x28, 1, 5, 0, fn_1_1068);
        obj->work[0] = i;
        grpNo = grp[i];
        obj->work[1] = grpNo;
        obj->work[2] = next[grpNo]++;
        fn_1_9FC(i, grpNo, GwPlayerConf[i].charNo);
    }
}

void fn_1_1044(void)
{
    CharModelKill(-1);
}

void fn_1_1068(OMOBJ *obj)
{
    M574Player *pl;
    s16 model;
    s16 mot;
    u32 idx;
    s32 charNo;
    s32 i;
    u32 team;

    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x78, 0x10000000);
    pl = obj->data;
    memset(pl, 0, 0x78);
    obj->stat |= 0x100;
    idx = obj->work[0];
    pl->idx = idx;
    pl->side = obj->work[1];
    team = obj->work[2];
    pl->team = team;
    charNo = GwPlayerConf[idx].charNo;
    pl->charNo = charNo;
    pl->level = GwPlayerConf[idx].dif & 3;
    pl->isCpu = GwPlayerConf[idx].type;
    pl->aiState = 0;
    model = CharModelCreate(charNo, 2);
    obj->mdlId[0] = model;
    Hu3DModelLayerSet(model, 6);
    Hu3DModelShadowSet(model);
    CharEffectLayerSet(6);
    for (i = 0; i < 5; i++) {
        mot = CharMotionCreate(charNo, lbl_1_data_B0[i]);
        obj->mtnId[i] = mot;
    }
    CharMotionDataClose(charNo);
    pl->motion = -1;
    fn_1_1D54(obj, 2);
    pl->pos = lbl_1_data_100[team];
    pl->vel.x = pl->vel.y = pl->vel.z = 0.0f;
    Hu3DModelScaleSet(model, 1.2f, 1.2f, 1.2f);
    pl->rotY = lbl_1_data_160[team];
    pl->state = 0;
    obj->objFunc = fn_1_1264;
}

void fn_1_1264(OMOBJ *obj)
{
    M574Player *pl;
    s32 padNo;
    f32 unusedX;
    f32 unusedY;

    pl = obj->data;
    pl->padDown = 0;
    pl->padBtn = 0;
    pl->stickX = 0.0f;
    pl->stickY = 0.0f;
    switch (pl->state) {
        case 0:
            pl->state++;
            pl->timer = 0;
        case 1:
            if (!((f64)++pl->timer < 144.0)) {
                pl->state++;
                pl->timer = 0;
                pl->count = 2;
        // ORIGINAL QUIRK: the following cases are nested inside the previous case's if
        case 2:
                pl->padBtn = 0x100;
                if (!((f64)++pl->timer < 12.0)) {
                    pl->state++;
                    pl->timer = 0;
        case 3:
                    if (!((f64)++pl->timer < 12.0)) {
                        if (--pl->count > 0) {
                            pl->state--;
                            pl->timer = 0;
                        } else {
                            pl->state++;
        case 4:
                            if (MgSeqModeGet() == 5) {
                                pl->state++;
        case 5:
                                if (MgSeqModeGet() != 5) {
                                    pl->state++;
                                    pl->count = 0;
                                    pl->unk70 = 1;
                                } else if (pl->isCpu != 0) {
                                    fn_1_19AC(obj);
                                } else {
                                    padNo = GwPlayerConf[pl->idx].padNo;
                                    unusedX = 0.0f;
                                    unusedY = 0.0f;
                                    pl->padBtn = HuPadBtn[padNo];
                                    pl->padDown = HuPadBtnDown[padNo];
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 6:
            if (++pl->count >= 10) {
                pl->state++;
                fn_1_1D54(obj, 0);
        case 7:
                if (MgSeqModeGet() == 7) {
                    pl->state = 0;
                    obj->objFunc = fn_1_1588;
                }
            }
            break;
    }
    fn_1_1830(obj);
    fn_1_182C(obj);
    PSVECAdd(&pl->pos, &pl->vel, &pl->pos);
    fn_1_17A0(obj);
    fn_1_1938(obj);
}

void fn_1_1588(OMOBJ *obj)
{
    M574Player *pl;

    pl = obj->data;
    pl->padDown = 0;
    pl->padBtn = 0;
    pl->stickX = 0.0f;
    pl->stickY = 0.0f;
    pl->vel.x = pl->vel.y = pl->vel.z = 0.0f;
    switch (pl->state) {
        case 0:
            pl->unk70 = 0;
            pl->unk74 = 0;
            pl->state++;
        case 1:
            fn_1_182C(obj);
            if (MgSeqModeGet() != 7) {
                pl->state++;
                pl->count = 0;
                fn_1_1D54(obj, 1);
            }
            break;
        case 2:
            fn_1_182C(obj);
            pl->rotY = fn_1_CC8(pl->rotY, 0.0f, 0.05f);
            if (++pl->count >= 0x14) {
                pl->state++;
                pl->count = 0;
                fn_1_1D54(obj, 0);
            }
            break;
        case 3:
            fn_1_182C(obj);
            pl->rotY = fn_1_CC8(pl->rotY, 0.0f, 0.05f);
            if (++pl->count >= 0x14) {
                if (fn_1_928(pl->idx) >= 0) {
                    fn_1_1D54(obj, 3);
                } else {
                    fn_1_1D54(obj, 4);
                    fn_1_AAC(pl->idx);
                }
                pl->state++;
            }
            break;
        case 4:
            break;
        case 5:
            if (fn_1_1E4C(obj) != 0) {
                pl->state++;
            }
            break;
        case 6:
            break;
    }
    PSVECAdd(&pl->pos, &pl->vel, &pl->pos);
    fn_1_17A0(obj);
    fn_1_1938(obj);
}

void fn_1_17A0(OMOBJ *obj)
{
    M574Player *pl;

    pl = obj->data;
    pl->frame++;
    CharModelVoicePanSet(pl->charNo, lbl_1_data_1AC[pl->team]);
    if (pl->unk74 != 0 && fn_1_1E4C(obj) != 0) {
        pl->unk74 = 0;
    }
}

void fn_1_182C(OMOBJ *obj)
{
}

void fn_1_1830(OMOBJ *obj)
{
    M574Player *pl;
    f32 t;

    pl = obj->data;
    if ((pl->padBtn & 0x100) != 0) {
        fn_1_6478(pl->team, 1.0f);
    } else if (pl->stickY > 0.0) {
        fn_1_6478(pl->team, pl->stickY);
    } else {
        fn_1_6478(pl->team, 0.0f);
    }
    if (pl->motion == 2 && CharMotionShiftIDGet(pl->charNo) < 0) {
        t = fn_1_6568(pl->team);
        CharMotionTimeSet(pl->charNo, 30.0 * (1.0 - t));
    }
}

void fn_1_1938(OMOBJ *obj)
{
    M574Player *pl;
    s16 model;

    pl = obj->data;
    model = obj->mdlId[0];
    Hu3DModelPosSetV(model, &pl->pos);
    Hu3DModelRotSet(model, 0.0f, pl->rotY, 0.0f);
}

void fn_1_19AC(OMOBJ *obj)
{
    M574Player *pl;
    M574AiLevel *level;
    Vec *spot;
    s32 target;
    Vec vel;

    pl = obj->data;
    level = &lbl_1_data_1BC[pl->level];
    spot = &lbl_1_data_130[pl->team];
    switch (pl->aiState) {
        case 0:
            if (!(0.0000152587890625 * (float)RAND16() > level->chance)) {
                target = fn_1_6D7C(pl->side, spot, 0.0f, 120.0f, level->range);
                if (target >= 0) {
                    fn_1_70B0(target, NULL, &vel);
                    if (PSVECMag(&vel) > 33.33333507180214) {
                        pl->aiFast = 1;
                    } else {
                        pl->aiFast = 0;
                    }
                    pl->aiState++;
                    if (pl->aiFast != 0) {
                        pl->aiTimer = level->waitFast;
                    } else {
                        pl->aiTimer = level->waitSlow;
                    }
                    if (0.0000152587890625 * (float)RAND16() > level->chance) {
                        pl->aiTimer += (s32)(12.0 * (0.0000152587890625 * (float)RAND16()));
                    }
        case 1:
                    pl->padBtn = 0x100;
                    if (--pl->aiTimer <= 0) {
                        pl->aiState++;
                        if (pl->aiFast != 0) {
                            pl->aiTimer = level->holdFast;
                        } else {
                            pl->aiTimer = level->holdSlow;
                        }
                        if (0.0000152587890625 * (float)RAND16() > level->chance) {
                            pl->aiTimer += (s32)(15.0 * (0.0000152587890625 * (float)RAND16()));
                        }
        case 2:
                        if (--pl->aiTimer <= 0) {
                            pl->aiState = 0;
                        }
                    }
                }
            }
            break;
    }
}

OMOBJ *fn_1_1CD4(OMOBJ *obj)
{
    M574Player *pl;
    u32 side;
    OMOBJ *other;
    s32 i;

    pl = obj->data;
    side = pl->side;
    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_38[i];
        if (other != obj) {
            pl = other->data;
            if (pl->side == side) {
                return other;
            }
        }
    }
    return NULL;
}

void fn_1_1D54(OMOBJ *obj, u32 motion)
{
    M574Player *pl;
    f32 time;

    pl = obj->data;
    if (pl->motion != motion && motion < 5) {
        if (pl->motion < 0) {
            time = 0.0f;
        } else {
            time = 60.0f * lbl_1_data_C4[motion].shiftTime;
        }
        pl->motion = motion;
        CharMotionShiftSet(pl->charNo, obj->mtnId[lbl_1_data_C4[motion].id], 0.0f, time, lbl_1_data_C4[motion].attr);
    }
}

s32 fn_1_1E4C(OMOBJ *obj)
{
    M574Player *pl;

    pl = obj->data;
    if (CharMotionEndCheck(pl->charNo) != 0 && CharMotionShiftIDGet(pl->charNo) < 0) {
        return 1;
    }
    return 0;
}

s32 fn_1_1EB8(OMOBJ *obj)
{
    M574Player *pl = obj->data;

    return pl->idx;
}

s32 fn_1_1ED4(OMOBJ *obj, Vec *pos, f32 *rot)
{
    M574Player *pl;

    pl = obj->data;
    if (pos != NULL) {
        *pos = pl->pos;
    }
    if (rot != NULL) {
        *rot = pl->rotY;
    }
    return 1;
}

s32 fn_1_1F28(u32 side)
{
    OMOBJ *obj;
    M574Player *pl;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_38[i];
        pl = obj->data;
        if (pl->side == side && pl->isCpu == 0) {
            return 1;
        }
    }
    return 0;
}

void fn_1_1F9C(u32 side)
{
    OMOBJ *obj;
    M574Player *pl;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_38[i];
        pl = obj->data;
        if (pl->side == side) {
            omVibrate(pl->idx, 15, 6, 6);
        }
    }
}
