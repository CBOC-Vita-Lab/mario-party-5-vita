#include "game/audio.h"
#include "game/charman.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/mg/seqman.h"
#include "humath.h"
#include "math.h"
#include "string.h"

#include "REL/m514Dll.h"

// Per-player work (obj->data), size 0x98
typedef struct M514Player_s {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 grp;
    /* 0x08 */ s32 slot;
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s32 btnDown;
    /* 0x14 */ s32 btn;
    /* 0x18 */ float stickX;
    /* 0x1C */ float stickY;
    /* 0x20 */ s32 type; // 0: human, otherwise CPU
    /* 0x24 */ s32 dif;
    /* 0x28 */ s32 aiState;
    /* 0x2C */ s32 aiTimer;
    /* 0x30 */ u32 state;
    /* 0x34 */ s32 timer;
    /* 0x38 */ s32 frame;
    /* 0x3C */ s32 motNo;
    /* 0x40 */ Vec pos;
    /* 0x4C */ Vec vel;
    /* 0x58 */ float rotY;
    /* 0x5C */ float motSpeed;
    /* 0x60 */ float gravity;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 active;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 moving;
    /* 0x78 */ s32 step;
    /* 0x7C */ u32 jumpState;
    /* 0x80 */ s32 jumpTimer;
    /* 0x84 */ s32 jumpNo;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 done;
    /* 0x90 */ s32 dustId;
    /* 0x94 */ s32 sfxId;
} M514Player; // size 0x98

typedef struct M514PlMot_s {
    /* 0x0 */ u16 dataNum;
    /* 0x4 */ float speed;
    /* 0x8 */ u32 attr;
} M514PlMot; // size 0xC

typedef struct M514Jump_s {
    /* 0x00 */ s32 wait;
    /* 0x04 */ float velX;
    /* 0x08 */ float velY;
    /* 0x0C */ float addX;
    /* 0x10 */ float addYUp;
    /* 0x14 */ float addYDown;
    /* 0x18 */ float border;
} M514Jump; // size 0x1C

typedef struct M514PlAi_s {
    /* 0x0 */ float waitBase;
    /* 0x4 */ float waitRand;
    /* 0x8 */ float pressBase;
    /* 0xC */ float pressRand;
} M514PlAi; // size 0x10

void fn_1_1EC4(OMOBJ *obj);
void fn_1_1ED4(OMOBJ *obj);
void fn_1_20E0(OMOBJ *obj);
void fn_1_22C8(OMOBJ *obj);
void fn_1_2338(OMOBJ *obj);
void fn_1_284C(OMOBJ *obj);
void fn_1_2A88(OMOBJ *obj);
void fn_1_2BC8(OMOBJ *obj, Vec *out, s32 side);
void fn_1_2D10(OMOBJ *obj, s32 side);
void fn_1_2E88(OMOBJ *obj);
void fn_1_2E8C(OMOBJ *obj);
void fn_1_37CC(OMOBJ *obj, s32 type);
s32 fn_1_387C(OMOBJ *obj, Vec *target, float angle, s32 moveX);
void fn_1_3CF8(OMOBJ *obj);
void fn_1_3D6C(OMOBJ *obj);
void fn_1_3EC0(OMOBJ *obj, u32 motNo);
s32 fn_1_3FB8(OMOBJ *obj);
s32 fn_1_4024(OMOBJ *obj);
s32 fn_1_4084(OMOBJ *obj, u32 motNo);

u32 lbl_1_data_B8[8] = {
    0x008C0000,
    0x008C0001,
    0x008C0002,
    0x008C0006,
    0x008C0031,
    0x008C0003,
    0x00870021,
    0x008C0004,
};

M514PlMot lbl_1_data_D8[8] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { 3, 0.2f, 0 },
    { 4, 0.2f, 0 },
    { 5, 0.1f, 0 },
    { 6, 0.2f, 0x40000001 },
    { 7, 0.2f, 0 },
};

Vec lbl_1_data_138[10] = {
    { -2100.0f, 0.0f, -500.0f },
    { -1900.0f, 0.0f, -500.0f },
    { -1700.0f, 0.0f, -500.0f },
    { -1500.0f, 0.0f, -500.0f },
    { -3200.0f, 0.0f, -500.0f },
    { -3000.0f, 0.0f, -500.0f },
    { -2800.0f, 0.0f, -500.0f },
    { -2600.0f, 0.0f, -500.0f },
    { -3100.0f, 0.0f, 0.0f },
    { -2570.0f, 0.0f, 0.0f },
};

float lbl_1_data_1B0[16] = {
    0.98f, 1.06f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

float lbl_1_data_1F0[4] = { 270.0f, 270.0f, 270.0f, 270.0f };

M514Jump lbl_1_data_23C[3] = {
    { 3, 13.333334f, 16.666668f, 0.5833334f, 1.0f, 6.666667f, 1500.0f },
    { 4, 13.333334f, 16.666668f, 0.5833334f, 1.0f, 6.666667f, 3000.0f },
    { 6, 16.666668f, 16.666668f, 0.75000006f, 1.0f, 8.333334f, 5000.0f },
};

s32 lbl_1_data_290[3] = { 0x6DA, 0x6DB, 0x6DC };

// 4 AI difficulty rows + a trailing word (unreferenced, part of the original symbol)
struct {
    M514PlAi ai[4];
    float unused;
} lbl_1_data_2BC = {
    {
        { 6.0f, 1.2f, 9.66f, 0.9f },
        { 4.2f, 3.0f, 6.9f, 3.0f },
        { 3.6f, 3.6f, 6.3f, 3.0f },
        { 3.0f, 4.8f, 5.28f, 3.0f },
    },
    0.0f,
};

OMOBJ *lbl_1_bss_70[4];
OMOBJ *lbl_1_bss_80;

void fn_1_1D9C(HUPROCESS *process)
{
    OMOBJ *obj;
    s32 i;

    obj = omAddObjEx(process, 0x28, 0, 0, 0, fn_1_1EC4);
    lbl_1_bss_80 = obj;
    omMakeGroupEx(process, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_70[i] = omAddObjEx(process, 0x1E, 1, 8, 0, fn_1_20E0);
        obj->work[0] = i;
        obj->work[1] = GwPlayerConf[i].grp;
        obj->work[2] = i;
        fn_1_1838(i, obj->work[1], GwPlayerConf[i].charNo);
    }
}

void fn_1_1EA0(void)
{
    CharModelKill(-1);
}

void fn_1_1EC4(OMOBJ *obj)
{
    obj->objFunc = fn_1_1ED4;
}

void fn_1_1ED4(OMOBJ *obj)
{
    Vec *pa;
    Vec *pb;
    s32 i;
    s32 j;
    M514Player *a;
    M514Player *b;
    s32 aFirst;
    OMOBJ *objA;
    OMOBJ *objB;
    s32 rankA;
    s32 rankB;

    for (i = 0; i < 3; i++) {
        objA = lbl_1_bss_70[i];
        a = objA->data;
        if (a->active == 0) {
            continue;
        }
        pa = &a->pos;
        rankA = fn_1_95BC(i);
        for (j = i + 1; j < 4; j++) {
            objB = lbl_1_bss_70[j];
            b = objB->data;
            if (b->active == 0) {
                continue;
            }
            pb = &b->pos;
            if (!(fabs(pa->z - pb->z) > 200.0) && !(fabs(pa->x - pb->x) > 160.0)) {
                rankB = fn_1_95BC(j);
                aFirst = 0;
                if (rankA < rankB) {
                    aFirst = 1;
                }
                if (rankA == rankB && i > j) {
                    aFirst = 1;
                }
                if (aFirst == 0) {
                    pa->x += 5.0;
                    pb->x -= 5.0;
                } else {
                    pa->x -= 5.0;
                    pb->x += 5.0;
                }
            }
        }
    }
}

void fn_1_20E0(OMOBJ *obj)
{
    M514Player *work;
    s32 i;
    s32 playerNo;
    s32 charNo;
    s16 mdl;
    s32 slot;
    s16 mot;

    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M514Player), 0x10000000);
    work = obj->data;
    memset(work, 0, sizeof(M514Player));
    obj->stat |= 0x100;
    playerNo = obj->work[0];
    work->playerNo = playerNo;
    work->grp = obj->work[1];
    slot = obj->work[2];
    work->slot = slot;
    charNo = GwPlayerConf[playerNo].charNo;
    work->charNo = charNo;
    work->dif = GwPlayerConf[playerNo].dif & 3;
    work->type = GwPlayerConf[playerNo].type;
    work->aiState = 0;
    mdl = CharModelCreate(charNo, 2);
    *obj->mdlId = mdl;
    Hu3DModelLayerSet(mdl, 6);
    Hu3DModelShadowSet(mdl);
    CharEffectLayerSet(6);
    for (i = 0; i < 8; i++) {
        mot = CharMotionCreate(charNo, lbl_1_data_B8[i]);
        obj->mtnId[i] = mot;
    }
    CharMotionDataClose(charNo);
    work->motNo = -1;
    fn_1_3EC0(obj, 0);
    work->pos = lbl_1_data_138[slot];
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    work->rotY = lbl_1_data_1F0[slot];
    work->dustId = -1;
    work->sfxId = -1;
    work->state = 0;
    work->jumpState = 0;
    obj->objFunc = fn_1_2338;
}

void fn_1_22C8(OMOBJ *obj)
{
    M514Player *work = obj->data;
    float x = (double)work->pos.x;

    Center.x += 0.1 * (x - Center.x);
}

void fn_1_2338(OMOBJ *obj)
{
    M514Player *work;
    s32 idx;
    u32 first;
    s32 pad;
    Vec target;

    work = obj->data;
    work->btnDown = 0;
    work->btn = 0;
    work->stickX = 0.0f;
    work->stickY = 0.0f;
    switch (work->state) {
        case 0:
            idx = work->playerNo;
            if (fn_1_387C(obj, &lbl_1_data_138[idx + 4], 0.0f, 1) == 0) {
                break;
            }
            work->state++;
            work->unk6C = 1;
        case 1:
            if (MgSeqModeGet() != 5) {
                break;
            }
            first = fn_1_1814();
            if (first != work->playerNo) {
                idx = (work->playerNo - first) - 1;
                fn_1_387C(obj, &lbl_1_data_138[idx + 4], 0.0f, 1);
                break;
            }
            work->state++;
            work->timer = 0;
            fn_1_37CC(obj, 9);
        case 2:
            fn_1_22C8(obj);
            if (fn_1_387C(obj, &lbl_1_data_138[8], 90.0f, 1) == 0) {
                break;
            }
            if (++work->timer < 30.0) {
                break;
            }
            work->state++;
            work->timer = 0;
            work->unk6C = 0;
            work->active = 1;
        case 3:
            fn_1_22C8(obj);
            if (work->done != 0) {
                work->state++;
                work->timer = 0;
            } else if (work->type != 0) {
                fn_1_3D6C(obj);
            } else {
                pad = GwPlayerConf[work->playerNo].padNo;
                work->btn = HuPadBtn[pad];
                work->btnDown = HuPadBtnDown[pad];
            }
            break;
        case 4:
            fn_1_22C8(obj);
            if (fn_1_50E4() == 0) {
                target.x = work->pos.x;
                target.y = 0.0f;
                target.z = -220.0f;
                work->pos.y = work->vel.y = 0.0f;
                if (fn_1_387C(obj, &target, 0.0f, 0) != 0) {
                    work->state++;
                    work->timer = 0;
                }
            }
            break;
        case 5:
            if (++work->timer < 30.0) {
                break;
            }
            fn_1_1824(work->playerNo);
            work->state++;
            work->timer = 0;
            work->unk6C = 1;
            fn_1_9334();
            break;
        case 6:
            if (++work->timer < 18.0) {
                break;
            }
            work->state++;
        case 7:
            if (MgSeqModeGet() == 7) {
                work->state = 0;
                obj->objFunc = fn_1_284C;
            }
            break;
    }
    fn_1_2E8C(obj);
    fn_1_2E88(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_2A88(obj);
    fn_1_3CF8(obj);
}

void fn_1_284C(OMOBJ *obj)
{
    M514Player *work;
    Vec target;

    work = obj->data;
    work->btnDown = 0;
    work->btn = 0;
    work->stickX = 0.0f;
    work->stickY = 0.0f;
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    switch (work->state) {
        case 0:
            work->unk6C = 0;
            work->unk70 = 0;
            work->state++;
        case 1:
            if ((fn_1_16EC(work->playerNo) < 0
                    || (target.x = work->pos.x, target.y = work->pos.y, target.z = -100.0f, fn_1_387C(obj, &target, 0.0f, 0) != 0))
                && MgSeqModeGet() == 8) {
                work->state++;
                work->timer = 0;
            }
            break;
        case 2:
            work->rotY = fn_1_1BCC(work->rotY, 0.0f, 0.1f);
            if (++work->timer >= 10) {
                work->state++;
                work->timer = 0;
            }
            break;
        case 3:
            work->rotY = fn_1_1BCC(work->rotY, 0.0f, 0.1f);
            if (++work->timer >= 20) {
                if (fn_1_16EC(work->playerNo) >= 0) {
                    fn_1_3EC0(obj, 3);
                } else {
                    fn_1_3EC0(obj, 4);
                    fn_1_1890(work->playerNo);
                }
                work->state++;
            }
            break;
        case 5:
            if (fn_1_3FB8(obj) != 0) {
                work->state++;
            }
            break;
        case 4:
        case 6:
            break;
    }
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_2A88(obj);
    fn_1_3CF8(obj);
}

void fn_1_2A88(OMOBJ *obj)
{
    M514Player *work = obj->data;

    work->frame++;
    fn_1_7C10(work->dustId, &work->pos);
    CharModelVoicePanSet(work->charNo, fn_1_1960(&work->pos));
    CharModelVoiceVolSet(work->charNo, fn_1_19F4(&work->pos));
    if (work->frame % 6 == 0 && work->pos.y == 0.0f && PSVECMag(&work->vel) > 5.000000260770321) {
        fn_1_2D10(obj, work->step = ++work->step & 1);
    }
    if (work->motNo == 5 && fn_1_3FB8(obj) != 0) {
        fn_1_3EC0(obj, 6);
    }
    if (work->unk70 != 0 && fn_1_3FB8(obj) != 0) {
        work->unk70 = 0;
    }
}

void fn_1_2BC8(OMOBJ *obj, Vec *out, s32 side)
{
    M514Player *work = obj->data;
    float ang = work->rotY;
    double d;

    if (side == 0) {
        d = 90.0;
    } else {
        d = -90.0;
    }
    ang += d;
    out->x = work->pos.x + 100.0 * (0.15 * HuSin(ang));
    out->y = work->pos.y;
    out->z = work->pos.z + 100.0 * (0.15 * HuCos(ang));
}

void fn_1_2D10(OMOBJ *obj, s32 side)
{
    M514Player *work = obj->data;
    Vec pos;

    if ((u32)work->charNo != 8) {
        fn_1_2BC8(obj, &pos, side);
        pos.y = 0.0f;
        fn_1_80C0(&pos, 10.0f);
    }
}

void fn_1_2E88(OMOBJ *obj)
{
}

// NONMATCHING: register allocation of the 'mask' local (r26 instead of r24)
void fn_1_2E8C(OMOBJ *obj)
{
    M514Player *work = obj->data;
    M514Jump *jump;
    float dist;
    u32 mask;

    if (work->moving != 0) {
        return;
    }
    switch (work->jumpState) {
        case 0:
            if (work->unk6C != 0) {
                break;
            }
            work->jumpState++;
            work->jumpTimer = 0;
            work->jumpNo = 0;
        case 1:
            if (++work->jumpTimer < 18.0) {
                break;
            }
            work->jumpState++;
            work->jumpTimer = 0;
            work->motSpeed = 0.2f;
        case 2:
            dist = 9.166667f;
            work->vel.x += 0.1 * (dist - work->vel.x);
            if (work->pos.x > lbl_1_data_138[9].x - 100.0) {
                fn_1_8228(0);
                work->unk64 = 1;
            }
            if (work->pos.x < lbl_1_data_138[9].x) {
                fn_1_3EC0(obj, 2);
                work->motSpeed += 0.1 * (1.0 - work->motSpeed);
                dist = work->motSpeed * lbl_1_data_1B0[work->charNo];
                Hu3DMotionSpeedSet(*obj->mdlId, dist);
                break;
            }
            work->jumpState++;
            work->jumpTimer = 0;
        case 3:
            jump = &lbl_1_data_23C[work->jumpNo];
            work->vel.x *= 0.5;
            if (++work->jumpTimer < jump->wait) {
                break;
            }
            work->jumpState++;
            work->unk88 = 1;
            work->vel.x = jump->velX;
            work->vel.y = jump->velY;
            work->gravity = -0.6666667f;
            fn_1_3EC0(obj, 5);
            work->dustId = fn_1_79F8(&work->pos, 20.0f);
            work->sfxId = HuAudFXPlay(lbl_1_data_290[work->jumpNo]);
            fn_1_37CC(obj, 0);
            break;
        case 4:
            jump = &lbl_1_data_23C[work->jumpNo];
            if (work->vel.y >= 0.0f) {
                work->gravity -= 0.00500000026077032;
            } else {
                work->gravity -= 0.01666666753590107;
            }
            work->vel.x *= 0.98;
            work->vel.y += work->gravity;
            if ((work->jumpNo & 1) == 0) {
                mask = 0x100;
            } else {
                mask = 0x200;
            }
            if ((work->btnDown & mask) != 0) {
                work->vel.x += jump->addX;
                if (work->vel.y > 0.0f) {
                    work->vel.y += jump->addYUp;
                } else {
                    work->vel.y += jump->addYDown;
                }
                fn_1_1870(work->playerNo);
            }
            if (!(work->vel.y > 0.0f) && !(work->pos.y > 0.0f)) {
                work->pos.y = 0.0f;
                work->vel.x = work->vel.y = 0.0f;
                work->unk88 = 0;
                CharModelLandDustCreate(work->charNo, &work->pos);
                fn_1_3EC0(obj, 7);
                fn_1_2D10(obj, work->jumpNo & 1);
                fn_1_7B8C(work->dustId);
                work->dustId = -1;
                HuAudFXFadeOut(work->sfxId, 0x7D);
                work->sfxId = -1;
                HuAudFXPlay(0x21);
                if (++work->jumpNo < 3) {
                    fn_1_8228(work->jumpNo & 1);
                    work->jumpState--;
                    work->jumpTimer = 0;
                    break;
                }
                fn_1_37CC(obj, work->jumpNo);
                fn_1_2D10(obj, work->jumpNo & 1);
                fn_1_8228(-1);
                work->jumpState++;
                work->jumpTimer = 0;
            } else {
                break;
            }
        case 5:
            work->vel.x *= 0.5;
            if (++work->jumpTimer >= 10) {
                work->jumpState++;
                work->jumpTimer = 0;
                work->unk64 = 0;
                work->vel.x = 0.0f;
                fn_1_3EC0(obj, 0);
            }
            break;
        case 6:
            if (!(++work->jumpTimer < 48.0)) {
                work->jumpState++;
                work->done = 1;
            }
            break;
        case 7:
            break;
    }
    if (work->pos.y > 400.0) {
        work->gravity -= 0.03333333507180214;
    }
    if (work->pos.y > 500.0) {
        work->gravity -= 0.03333333507180214;
    }
    if (work->unk64 != 0) {
        dist = work->pos.x - -2500.0;
        if (dist < 0.0f) {
            dist = 0.0f;
        }
        fn_1_9570(work->grp, dist);
        if (work->jumpNo < 3 && dist > (jump = &lbl_1_data_23C[work->jumpNo])->border) {
            work->gravity -= 0.3333333507180214;
        }
    }
}

void fn_1_37CC(OMOBJ *obj, s32 type)
{
    M514Player *work = obj->data;
    s32 playerNo = work->playerNo;

    switch (type) {
        case 0:
        case 1:
        case 2:
            omVibrate(playerNo, 10, 6, 6);
            break;
        case 3:
            omVibrate(playerNo, 12, 12, 0);
            break;
        case 9:
            omVibrate(playerNo, 20, 12, 0);
            break;
    }
}

s32 fn_1_387C(OMOBJ *obj, Vec *target, float angle, s32 moveX)
{
    M514Player *work = obj->data;
    float dx;
    float dz;
    float dist;
    float speed;
    float ang;

    work->moving = 1;
    if (moveX != 0) {
        dx = target->x - work->pos.x;
    } else {
        dx = 0.0f;
    }
    dz = target->z - work->pos.z;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist < 10.0) {
        fn_1_3EC0(obj, 0);
        if (moveX != 0) {
            work->pos.x += 0.1 * dx;
        }
        work->pos.z += 0.1 * dz;
        work->vel.x = work->vel.y = work->vel.z = 0.0f;
        work->rotY = fn_1_1BCC(work->rotY, angle, 0.1f);
        if (dist > 1.0) {
            return 0;
        }
        if (fn_1_1CE8(work->rotY, angle) > 2.0) {
            return 0;
        }
        if (moveX != 0) {
            work->pos.x = target->x;
        }
        work->pos.y = target->y;
        work->pos.z = target->z;
        work->rotY = angle;
        work->moving = 0;
        return 1;
    }
    if (dist < 50.0) {
        fn_1_3EC0(obj, 1);
        speed = 0.5f;
    } else {
        fn_1_3EC0(obj, 2);
        speed = 1.0f;
    }
    ang = HuAtan(dx, dz);
    work->rotY = fn_1_1BCC(work->rotY, ang, 0.2f);
    work->vel.x = 0.01666666753590107 * (550.0 * (speed * HuSin(work->rotY)));
    work->vel.z = 0.01666666753590107 * (550.0 * (speed * HuCos(work->rotY)));
    if (moveX == 0) {
        work->vel.x = 0.0f;
    }
    return 0;
}

void fn_1_3CF8(OMOBJ *obj)
{
    M514Player *work = obj->data;
    s16 mdl = *obj->mdlId;

    Hu3DModelPosSetV(mdl, &work->pos);
    Hu3DModelRotSet(mdl, 0.0f, work->rotY, 0.0f);
}

void fn_1_3D6C(OMOBJ *obj)
{
    M514Player *work = obj->data;
    M514PlAi *ai = &lbl_1_data_2BC.ai[work->dif];

    switch (work->aiState) {
        case 0:
            work->aiState++;
            work->aiTimer = ai->waitBase + ai->waitRand * (1.52587890625e-05 * (float)(s32)(frand() & 0xFFFF));
        case 1:
            if (--work->aiTimer <= 0) {
                work->btnDown = 0x300;
                work->btn = 0x300;
                work->aiTimer = ai->pressBase + ai->pressRand * (1.52587890625e-05 * (float)(s32)(frand() & 0xFFFF));
            }
            break;
    }
}

void fn_1_3EC0(OMOBJ *obj, u32 motNo)
{
    M514Player *work = obj->data;
    float shift;

    if (work->motNo != motNo && motNo < 8) {
        if (work->motNo < 0) {
            shift = 0.0f;
        } else {
            shift = 60.0f * lbl_1_data_D8[motNo].speed;
        }
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, obj->mtnId[lbl_1_data_D8[motNo].dataNum], 0.0f, shift, lbl_1_data_D8[motNo].attr);
    }
}

s32 fn_1_3FB8(OMOBJ *obj)
{
    M514Player *work = obj->data;

    if (CharMotionEndCheck(work->charNo) != 0 && CharMotionShiftIDGet(work->charNo) < 0) {
        return 1;
    }
    return 0;
}

s32 fn_1_4024(OMOBJ *obj)
{
    M514Player *work = obj->data;
    s32 ret = 0;

    if (CharMotionShiftIDGet(work->charNo) < 0) {
        ret = 1;
    }
    return ret;
}

s32 fn_1_4084(OMOBJ *obj, u32 motNo)
{
    s32 ret = 0;

    if (fn_1_3FB8(obj)) {
        fn_1_3EC0(obj, motNo);
        ret = 1;
    }
    return ret;
}

s32 fn_1_41C4(u32 charNo)
{
    OMOBJ *obj;
    M514Player *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_70[i];
        work = obj->data;
        if (work->grp == charNo && work->type == 0) {
            return 1;
        }
    }
    return 0;
}

float fn_1_4238(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_70[playerNo];
    M514Player *work = obj->data;

    return work->pos.x;
}
