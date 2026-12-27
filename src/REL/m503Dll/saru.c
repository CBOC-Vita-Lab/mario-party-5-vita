#pragma inline_max_total_size(200000)

#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "humath.h"
#include "math.h"
#include "string.h"

#include "REL/m503Dll.h"

#define RAND16() ((s32)(frand() & 0xFFFF))

typedef struct M503SaruDef_s {
    s32 dataNum; //0x00 model data
    u16 count; //0x04 number of objects
    u16 motSet; //0x06 index into lbl_1_data_270
    s32 motNum; //0x08 number of motions
    void (*func)(OMOBJ *obj); //0x0C
} M503_SARU_DEF;

typedef struct M503SaruMotInfo_s {
    float shift; //0x00
    u32 attr; //0x04
} M503_SARU_MOTINFO;

// TODO(shared header): include/game/audio.h (HuAudFXStatusGet takes int in the shared header)
void fn_1_5D50(OMOBJ *obj);
void fn_1_5D60(OMOBJ *obj);
void fn_1_5F50(OMOBJ *obj);
void fn_1_5FF0(OMOBJ *obj);
void fn_1_6044(OMOBJ *obj);
void fn_1_60EC(OMOBJ *obj);
s32 fn_1_63C8(OMOBJ *obj);
void fn_1_6458(OMOBJ *obj);
void fn_1_6618(OMOBJ *obj);
void fn_1_6C0C(OMOBJ *obj, s32 state);
void fn_1_6C5C(OMOBJ *obj, float x, float z, float t);
void fn_1_6CA4(OMOBJ *obj, float angle, float mag, float t);
void fn_1_6DBC(OMOBJ *obj, float t);
void fn_1_6E48(OMOBJ *obj, float speed, float t);
s32 fn_1_6F8C(OMOBJ *obj);
s32 fn_1_6F94(OMOBJ *obj);
s32 fn_1_6FC4(OMOBJ *obj);
s32 fn_1_721C(OMOBJ *obj);
s32 fn_1_780C(OMOBJ *obj);
s32 fn_1_7A78(OMOBJ *obj);
s32 fn_1_7C8C(OMOBJ *obj);
s32 fn_1_7D6C(OMOBJ *obj);
s32 fn_1_82B4(OMOBJ *obj);
s32 fn_1_8AD8(OMOBJ *obj);
s32 fn_1_8EA0(OMOBJ *obj);
s32 fn_1_9210(OMOBJ *obj);
s32 fn_1_961C(OMOBJ *obj);
void fn_1_98D0(OMOBJ *obj);
void fn_1_9A04(OMOBJ *obj, s32 motion);
s32 fn_1_9B00(OMOBJ *obj);
s32 fn_1_9B68(OMOBJ *obj);
s32 fn_1_9BC0(OMOBJ *obj, s32 motion);

static M503_SARU_DEF lbl_1_data_1E0[9] = {
    { 0x3D0005, 1, 0, 2, fn_1_6044 },
    { 0x3D0006, 1, 0, 2, fn_1_6044 },
    { 0x3D0007, 1, 0, 2, fn_1_6044 },
    { 0x3D0008, 1, 0, 2, fn_1_6044 },
    { 0x3D0009, 5, 1, 0xB, fn_1_6458 },
    { 0x3D000A, 5, 1, 0xB, fn_1_6458 },
    { 0x3D000B, 5, 1, 0xB, fn_1_6458 },
    { 0x3D000C, 5, 1, 0xB, fn_1_6458 },
    { 0x3D000D, 1, 2, 0xB, fn_1_6458 },
};

static s32 lbl_1_data_270[3][11] = {
    { 0x3D000E, 0x3D000F },
    { 0x3D0010, 0x3D0011, 0x3D0012, 0x3D0013, 0x3D0014, 0x3D0015, 0x3D0016, 0x3D0017, 0x3D0018, 0x3D0019, 0x3D001A },
    { 0x3D001B, 0x3D001C, 0x3D001D, 0x3D001E, 0x3D001F, 0x3D0020, 0x3D0021, 0x3D0022, 0x3D0023, 0x3D0024, 0x3D0025 },
};

static M503_SARU_MOTINFO lbl_1_data_2F4[2] = {
    { 0.2f, 0x40000001 },
    { 0.2f, 0x40000001 },
};

static M503_SARU_MOTINFO lbl_1_data_304[11] = {
    { 0.1f, 0x40000001 },
    { 0.1f, 0x40000001 },
    { 0.1f, 0x40000001 },
    { 0.1f, 0 },
    { 0.1f, 0x40000001 },
    { 0.1f, 0x40000001 },
    { 0.1f, 0 },
    { 0.1f, 0 },
    { 0.1f, 0 },
    { 0.1f, 0x40000001 },
    { 0.1f, 0 },
};

static HuVecF lbl_1_data_35C[4] = {
    { -820.0f, 55.0f, -740.0f },
    { 820.0f, 55.0f, -740.0f },
    { 820.0f, 55.0f, 820.0f },
    { -820.0f, 55.0f, 820.0f },
};

static HuVecF lbl_1_data_38C[4] = {
    { -370.0f, 90.0f, -325.0f },
    { 370.0f, 90.0f, -325.0f },
    { 370.0f, 90.0f, 400.0f },
    { -370.0f, 90.0f, 400.0f },
};

static float lbl_1_data_3BC[4] = { 45.0f, 315.0f, 225.0f, 135.0f };

static HuVecF lbl_1_data_3CC[4] = {
    { -510.0f, 265.0f, -380.0f },
    { 510.0f, 265.0f, -380.0f },
    { 520.0f, 265.0f, 390.0f },
    { -520.0f, 265.0f, 390.0f },
};

static float lbl_1_data_3FC[4] = { 45.0f, 315.0f, 225.0f, 135.0f };

static s32 lbl_1_data_40C[5] = { 1, 1, 1, 1, 3 };

static HuVecF lbl_1_data_420 = { 0.0f, 0.0f, 0.0f };

static HuVecF lbl_1_data_458[4] = {
    { -700.0f, 300.0f, 0.0f },
    { 700.0f, 300.0f, 0.0f },
    { 0.0f, 300.0f, 700.0f },
    { 0.0f, 0.0f, 0.0f },
};

static float lbl_1_data_488[3] = { 90.0f, 270.0f, 180.0f };
static float lbl_1_data_494[5] = { 90.0f, 90.0f, 50.0f, 90.0f, 180.0f };
static float lbl_1_data_4A8[5] = { 320.0f, 320.0f, 200.0f, 320.0f, 350.0f };
static s32 lbl_1_data_4BC[5] = { 0xB4, 0xB4, 0xB4, 0x3C, 0x5A };
static float lbl_1_data_4D0[5] = { 0.2f, 5.0f, 0.2f, 0.2f, -1.0f };
static float lbl_1_data_4E4[5] = { 5.0000005f, 3.3333335f, 2.5000002f, 3.3333335f, 5.8333335f };
static float lbl_1_data_4F8[5] = { 10.000001f, 6.666667f, 5.0000005f, 6.666667f, 10.833334f };
static float lbl_1_data_50C[4] = { 200.0f, 200.0f, 250.0f, 250.0f };

static s32 lbl_1_bss_40;
static OMOBJ *lbl_1_bss_44[0x16];
static OMOBJ *lbl_1_bss_9C[5];
static OMOBJ *lbl_1_bss_B0;

void fn_1_5810(HUPROCESS *process)
{
    M503_SARU_DEF *def = lbl_1_data_1E0;
    OMOBJ *obj;
    M503_SARU_WORK *work;
    s16 slotUsed[4];
    s16 varUsed[5];
    s16 mtnTbl[3][11];
    s16 baseMdl;
    s16 mdl;
    s16 *mtn;
    s32 *dat;
    s32 nPlayer = 0;
    s32 nOther = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 r;
    s32 count;

    lbl_1_bss_B0 = omAddObjEx(process, 0x32, 0, 0, -1, fn_1_5D50);
    for (k = 0; k < 4; k++) {
        slotUsed[k] = 0;
    }
    for (k = 0; k < 5; k++) {
        varUsed[k] = 0;
    }
    for (i = 0; i < 3; i++) {
        for (k = 0; k < 0xB; k++) {
            mtnTbl[i][k] = -1;
        }
    }
    for (i = 0; i < 9; i++, def++) {
        count = def->count;
        if (i >= 4 && i <= 7) {
            count++;
        }
        for (j = 0; j < count; j++) {
            obj = omAddObjEx(process, 0x28, 1, def->motNum, 0, def->func);
            obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0xD8, HU_MEMNUM_OVL);
            work = obj->data;
            memset(work, 0, 0xD8);
            obj->stat |= 0x100;
            work->kind = i;
            work->index = j;
            work->motion = -1;
            work->sfx = -1;
            work->state = 0;
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            if (j == 0) {
                baseMdl = Hu3DModelCreateData(def->dataNum);
                mdl = baseMdl;
            } else {
                mdl = Hu3DModelLink(baseMdl);
            }
            *obj->mdlId = mdl;
            dat = lbl_1_data_270[def->motSet];
            mtn = mtnTbl[def->motSet];
            for (k = 0; k < def->motNum; k++) {
                if (*mtn < 0) {
                    *mtn = Hu3DJointMotionData(mdl, *dat);
                }
                obj->mtnId[k] = *mtn;
                dat++;
                mtn++;
            }
            if (i < 4) {
                work->group = i;
                lbl_1_bss_9C[nPlayer++] = obj;
                Hu3DModelLayerSet(mdl, 7);
                r = (s32)(4.0 * (1.52587890625e-05 * (float)RAND16()));
                for (k = 0; k < 4; k++, r++) {
                    if (r >= 4) {
                        r = 0;
                    }
                    if (slotUsed[r] == 0) {
                        break;
                    }
                }
                slotUsed[r]++;
                work->slot = r;
            } else {
                if (i == 8) {
                    work->variant = 4;
                } else {
                    work->variant = (s32)(4.0 * (1.52587890625e-05 * (float)RAND16()));
                    r = (s32)(3.0 * (1.52587890625e-05 * (float)RAND16()));
                    for (k = 0; k < 4; k++, r++) {
                        if (r >= 4) {
                            r = 0;
                        }
                        if (varUsed[r] < 5) {
                            break;
                        }
                    }
                    varUsed[r]++;
                    work->variant = r;
                }
                work->group = i - 4;
                Hu3DModelScaleSet(mdl, 0.8f, 0.8f, 0.8f);
                Hu3DModelLayerSet(mdl, 7);
                if (work->group < 4 && j == count - 1) {
                    work->index = 0;
                    obj->objFunc = fn_1_5F50;
                } else {
                    lbl_1_bss_44[nOther++] = obj;
                }
            }
        }
    }
    lbl_1_bss_9C[nPlayer] = NULL;
    lbl_1_bss_44[nOther] = NULL;
}

void fn_1_5D4C(void)
{
}

void fn_1_5D50(OMOBJ *obj)
{
    obj->objFunc = fn_1_5D60;
}

void fn_1_5D60(OMOBJ *obj)
{
    float angle[4];
    OMOBJ *other;
    M503_SARU_WORK *work;
    HuVecF *base;
    float a;
    s32 idx;
    s32 i;

    lbl_1_bss_40 = 0;
    for (i = 0; i < 4; i++) {
        angle[i] = lbl_1_data_3BC[i] - 24.0;
    }
    for (i = 0; i < 0x15; i++) {
        other = lbl_1_bss_44[i];
        if (other == NULL) {
            break;
        }
        work = other->data;
        if (work->capturedF == 0) {
            lbl_1_bss_40++;
        } else {
            idx = work->capturedIdx;
            a = angle[idx];
            base = &lbl_1_data_35C[idx];
            work->capturePos.x = base->x + (100.0 * (5.0 * HuSin(a)));
            work->capturePos.y = base->y;
            work->capturePos.z = base->z + (100.0 * (5.0 * HuCos(a)));
            work->jumpF = 1;
            a += 10.0;
            angle[idx] = a;
        }
    }
}

void fn_1_5F50(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;

    obj->trans.x = work->pos.x = lbl_1_data_3CC[work->group].x;
    obj->trans.y = work->pos.y = lbl_1_data_3CC[work->group].y;
    obj->trans.z = work->pos.z = lbl_1_data_3CC[work->group].z;
    work->rotY = lbl_1_data_3FC[work->group];
    obj->objFunc = fn_1_5FF0;
}

void fn_1_5FF0(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;

    fn_1_9A04(obj, 9);
    fn_1_98D0(obj);
    work->frame++;
}

void fn_1_6044(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;

    obj->trans.x = work->pos.x = lbl_1_data_38C[work->kind].x;
    obj->trans.y = work->pos.y = lbl_1_data_38C[work->kind].y;
    obj->trans.z = work->pos.z = lbl_1_data_38C[work->kind].z;
    work->rotY = lbl_1_data_3BC[work->kind];
    work->state = 0;
    obj->objFunc = fn_1_60EC;
}

void fn_1_60EC(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    s16 mdl = *obj->mdlId;
    float t;

    switch (work->state) {
        case 0:
            work->state++;
            fn_1_9A04(obj, 0);
        case 1:
            if (fn_1_1AE0() != 2) {
                break;
            }
            work->state++;
            work->timer = 300.0 + ((180.0 * work->slot) + (s32)(frand() & 0x3F));
        case 2:
            if (fn_1_1AE0() != 2) {
                work->state = 4;
            } else {
                if (--work->timer <= 0) {
                    if (fn_1_63C8(obj) == 0) {
                        work->timer = 0xB4;
                    } else {
                        fn_1_9A04(obj, 1);
                        fn_1_1FD8(0x642, &work->pos);
                        work->bellF = 1;
                        work->bellTime = 100.0f;
                        work->state++;
                        work->timer = 0x78;
                    }
                }
            }
            break;
        case 3:
            if (fn_1_1AE0() != 2) {
                work->state = 4;
            } else {
                if (Hu3DMotionShiftIDGet(mdl) == -1) {
                    t = Hu3DMotionTimeGet(mdl);
                    if (t < work->bellTime) {
                        fn_1_1FD8(0x642, &work->pos);
                    }
                    work->bellTime = t;
                }
                if (--work->timer <= 0) {
                    fn_1_9A04(obj, 0);
                    work->bellF = 0;
                    work->state--;
                    work->timer = 480.0 + (s32)(frand() & 0xFF);
                }
            }
            break;
        case 4:
            fn_1_9A04(obj, 0);
            work->bellF = 0;
            work->state++;
            break;
        case 5:
            break;
    }
    fn_1_98D0(obj);
    work->frame++;
}

s32 fn_1_63C8(OMOBJ *obj)
{
    M503_SARU_WORK *self = obj->data;
    M503_SARU_WORK *work;
    OMOBJ *other;
    s32 count = 0;
    s32 i;
    u32 g;

    for (i = 0; i < 0x15; i++) {
        other = lbl_1_bss_44[i];
        if (other == NULL) {
            break;
        }
        work = other->data;
        if (work->capturedF == 0) {
            g = work->group;
            if (self->kind == g) {
                count++;
            }
        }
    }
    return count;
}

void fn_1_6458(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    M503_ACTOR *actor;
    M503_PUFF *puff;

    obj->trans.x = work->pos.x = 300.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
    obj->trans.y = work->pos.y = 0.0f;
    obj->trans.z = work->pos.z = 300.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
    work->rotY = 0.0f;
    actor = (M503_ACTOR *)work->actor;
    actor->flags = 1;
    actor->unk4 = 1;
    actor->unk8 = 0;
    actor->disabled = 0;
    actor->cbArg = obj;
    actor->callback = (void (*)(void *))fn_1_98D0;
    actor->pos = &work->pos;
    actor->radius = 30.0f;
    fn_1_DF30(actor);
    puff = &work->puff;
    puff->active = 0;
    puff->size = 50.0f;
    puff->pos = &work->pos;
    puff->offset = &lbl_1_data_420;
    fn_1_D134(puff);
    work->state = 0;
    obj->objFunc = fn_1_6618;
}

void fn_1_6618(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    float dx;
    float dz;
    float dist;
    float amb;
    float ground;
    double maxTime;
    M503_SARU_WORK *owner;
    OMOBJ *ownerObj;
    s16 mdl;

    dx = -470.0 - work->pos.x;
    dz = 570.0 - work->pos.z;
    dist = HuMagPoint2D(dx, dz);
    if (dist > 300.0) {
        amb = 1.0f;
    } else {
        amb = 1.0 - ((300.0 - dist) / 150.0);
        if (amb < 0.2) {
            amb = 0.2f;
        }
    }
    Hu3DModelAmbSet(*obj->mdlId, amb, amb, amb);
    if (work->heldF != 0) {
        fn_1_6C0C(obj, 7);
    }
    if (work->capturedF != 0) {
        fn_1_6C0C(obj, 8);
    }
    if (work->heldF == 0 && work->state != 8 && work->airF == 0 && work->kind != 8) {
        ownerObj = lbl_1_bss_9C[work->group];
        owner = ownerObj->data;
        if (owner->bellF != 0) {
            work->actor[0] |= 1;
            fn_1_6C0C(obj, 6);
        }
    }
    switch (work->state) {
        case 0:
            fn_1_9A04(obj, 0);
            mdl = *obj->mdlId;
            maxTime = Hu3DMotionMaxTimeGet(mdl) - 1.0;
            Hu3DMotionTimeSet(mdl, 1.52587890625e-05 * (float)RAND16() * maxTime);
            if (work->kind == 8) {
                fn_1_6C0C(obj, 3);
            } else {
                fn_1_6C0C(obj, 1);
            }
            break;
        case 1:
            if (fn_1_6F8C(obj) != 0) {
                fn_1_6C0C(obj, 2);
            }
            break;
        case 2:
            fn_1_6F94(obj);
            if (fn_1_1AE0() == 2) {
                if ((u32)++work->timer >= (u32)((work->index + 1) * 10)) {
                    fn_1_6C0C(obj, 4);
                }
            }
            break;
        case 3:
            if (fn_1_6FC4(obj) != 0) {
                fn_1_6C0C(obj, 4);
            }
            break;
        case 4:
            if (fn_1_1AE0() != 2) {
                fn_1_6C0C(obj, 9);
            } else if (fn_1_721C(obj) != 0) {
                if ((s32)(frand() & 0x3F) == 0) {
                    fn_1_6C0C(obj, 5);
                } else if ((s32)(frand() & 0x3F) == 0) {
                    fn_1_6C0C(obj, 0xA);
                }
            }
            break;
        case 5:
            if (fn_1_780C(obj) != 0) {
                fn_1_6C0C(obj, 4);
            }
            break;
        case 6:
            if (fn_1_7A78(obj) != 0) {
                fn_1_6C0C(obj, 4);
            }
            break;
        case 7:
            if (fn_1_7C8C(obj) != 0) {
                fn_1_6C0C(obj, 4);
            }
            break;
        case 8:
            if (fn_1_7D6C(obj) != 0) {
                fn_1_6C0C(obj, 4);
            }
            break;
        case 9:
            fn_1_82B4(obj);
            break;
        case 10:
            if (fn_1_8AD8(obj) != 0) {
                fn_1_6C0C(obj, 4);
            }
            break;
    }
    if (work->heldF == 0) {
        if (work->airF == 0 && work->capturedF == 0) {
            ground = fn_1_BFE8(work->pos.x, work->pos.z);
            work->pos.y = work->pos.y + (0.5 * (ground - work->pos.y));
        }
        PSVECAdd(&work->pos, &work->vel, &work->pos);
    }
    work->frame++;
}

void fn_1_6C0C(OMOBJ *obj, s32 state)
{
    M503_SARU_WORK *work = obj->data;

    if (work->state != state) {
        work->state = state;
        work->timer = 0;
        work->step = 0;
        work->stepTime = 0;
        work->step2 = 0;
        work->step2Time = 0;
    }
}

void fn_1_6C5C(OMOBJ *obj, float x, float z, float t)
{
    M503_SARU_WORK *work = obj->data;

    work->vel.x = work->vel.x + (t * (x - work->vel.x));
    work->vel.z = work->vel.z + (t * (z - work->vel.z));
}

void fn_1_6CA4(OMOBJ *obj, float angle, float mag, float t)
{
    M503_SARU_WORK *work;
    float x;
    float z;

    z = mag * HuCos(angle);
    x = mag * HuSin(angle);
    work = obj->data;
    work->vel.x = work->vel.x + (t * (x - work->vel.x));
    work->vel.z = work->vel.z + (t * (z - work->vel.z));
}

void fn_1_6DBC(OMOBJ *obj, float t)
{
    M503_SARU_WORK *work;
    float ang;

    work = obj->data;
    ang = HuAtan(work->vel.x, work->vel.z);
    work->rotY = fn_1_2B7C(work->rotY, ang, t);
}

void fn_1_6E48(OMOBJ *obj, float speed, float t)
{
    M503_SARU_WORK *work2;
    M503_SARU_WORK *work;
    float angle;
    float x;
    float z;

    work = obj->data;
    angle = work->rotY;
    z = (0.016666668f * speed) * HuCos(angle);
    x = (0.016666668f * speed) * HuSin(angle);
    work2 = obj->data;
    work2->vel.x = work2->vel.x + (t * (x - work2->vel.x));
    work2->vel.z = work2->vel.z + (t * (z - work2->vel.z));
}

s32 fn_1_6F8C(OMOBJ *obj)
{
    return 1;
}

s32 fn_1_6F94(OMOBJ *volatile obj)
{
    fn_1_9A04(obj, 0);
    return 0;
}

s32 fn_1_6FC4(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    s32 n;
    s16 mdl = *obj->mdlId;
    float angle;
    float spd;

    switch (work->step) {
        case 0:
            work->step++;
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            work->airF = 1;
            work->actor[0] &= ~1;
            Hu3DModelAttrSet(mdl, 1);
            break;
        case 1:
            if (fn_1_1D30() <= 10) {
                work->step++;
                work->step2 = 0;
                work->step2Time = 0;
                n = (s32)(3.0 * (1.52587890625e-05 * (float)RAND16()));
                angle = lbl_1_data_488[n];
                spd = 26.666668f;
                work->launchVel.y = 28.333334f;
                work->launchVel.x = spd * HuSin(angle);
                work->launchVel.z = spd * HuCos(angle);
                work->pos = lbl_1_data_458[n];
                Hu3DModelAttrReset(mdl, 1);
                work->sfx = fn_1_1FD8(0x643, &work->pos);
            } else {
                break;
            }
        case 2:
            if (fn_1_961C(obj) != 0) {
                work->actor[0] |= 1;
                return 1;
            }
            break;
        default:
            break;
    }
    return 0;
}

s32 fn_1_721C(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    HuVecF p;
    OMOBJ *target;
    float range;
    float dist;
    float dx;
    float dz;
    float ang;

    switch (work->step) {
        case 0:
            if ((target = fn_1_53D4(&work->pos, work->rotY, lbl_1_data_494[work->variant], lbl_1_data_4A8[work->variant])) == NULL
                && (target = fn_1_53D4(&work->pos, work->rotY, 180.0f, 150.0f)) == NULL) {
                fn_1_8EA0(obj);
                return 1;
            }
            work->step++;
            work->step2 = 0;
            work->step2Time = 0;
        case 1:
            range = lbl_1_data_4A8[work->variant];
            target = fn_1_53D4(&work->pos, work->rotY, 180.0f, 30.0 + range);
            if (target == NULL) {
                work->step--;
                return 1;
            }
            dx = work->pos.x;
            dz = work->pos.z;
            dist = HuMagPoint2D(dx, dz);
            if (dist < 50.0 + range) {
                fn_1_5708(target, &p, NULL);
                dx = work->pos.x - p.x;
                dz = work->pos.z - p.z;
                dist = (30.0 + range) - HuMagPoint2D(dx, dz);
                dist = dist / 5.0;
                if ((work->index & 1) != 0) {
                    dist = -dist;
                }
                ang = dist + HuAtan(dx, dz);
                dist = 30.0 + range;
            } else {
                ang = HuAtan(-dx, -dz);
                if ((work->index & 1) != 0) {
                    ang += 90.0f;
                } else {
                    ang -= 90.0f;
                }
                p = work->pos;
                dist = 100.0f;
            }
            work->dest.x = p.x + (dist * HuSin(ang));
            work->dest.z = p.z + (dist * HuCos(ang));
            work->destAngle = 0.0f;
            fn_1_9210(obj);
        default:
            return 0;
    }
}

s32 fn_1_780C(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    float ang;
    s32 dir;

    switch (work->step) {
        case 0:
            work->step++;
            work->stepTime = 0;
            work->flag = frand() & 1;
            fn_1_9A04(obj, 0);
            break;
        case 1:
            if (!(++work->stepTime < 12.0)) {
                work->step++;
                if (work->flag == 0) {
                    fn_1_9A04(obj, 6);
                } else {
                    fn_1_9A04(obj, 7);
                }
            }
            break;
        case 2:
            if (fn_1_9B00(obj) != 0) {
                work->step++;
                work->stepTime = 0;
                fn_1_9A04(obj, 0);
            }
            break;
        case 3:
            if (!(++work->stepTime < 12.0)) {
                return 1;
            }
            break;
    }
    if (work->flag == 0) {
        dir = 0;
    } else {
        dir = 0xB4;
    }
    ang = dir;
    work->rotY = fn_1_2B7C(work->rotY, ang, 0.2f);
    fn_1_6C5C(obj, 0.0f, 0.0f, 0.3f);
    return 0;
}

s32 fn_1_7A78(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    OMOBJ *ownerObj;
    M503_SARU_WORK *owner;
    float ang;
    float dx;
    float dz;

    if (work->kind == 8) {
        return 1;
    }
    ownerObj = lbl_1_bss_9C[work->group];
    owner = ownerObj->data;
    switch (work->step) {
        case 0:
            work->step++;
            fn_1_9A04(obj, 8);
            break;
        case 1:
            if (fn_1_9B00(obj) != 0) {
                work->step++;
                fn_1_9A04(obj, 9);
            }
            break;
        case 2:
            if (owner->bellF == 0) {
                work->step++;
                fn_1_9A04(obj, 0xA);
            }
            break;
        case 3:
            if (fn_1_9B00(obj) != 0) {
                return 1;
            }
            break;
    }
    dx = owner->pos.x - work->pos.x;
    dz = owner->pos.z - work->pos.z;
    ang = HuAtan(dx, dz);
    work->rotY = fn_1_2B7C(work->rotY, ang, 0.2f);
    fn_1_6C5C(obj, 0.0f, 0.0f, 0.3f);
    return 0;
}

s32 fn_1_7C8C(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;

    if (work->heldF == 0) {
        return 1;
    }
    switch (work->step) {
        case 0:
            work->step++;
            work->stepTime = 0;
            fn_1_9A04(obj, 4);
            break;
        case 1:
            if (++work->stepTime >= lbl_1_data_4BC[work->variant]) {
                work->step++;
                work->stepTime = 0;
                fn_1_9A04(obj, 5);
            }
            break;
        case 2:
            break;
    }
    return 0;
}

s32 fn_1_7D6C(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    float ang;
    float spd;
    float dx;
    float dz;

    switch (work->step) {
        case 0:
            if (work->jumpF == 0) {
                break;
            }
            work->step++;
            work->step2 = 0;
            work->step2Time = 0;
            dx = work->capturePos.x - work->pos.x;
            dz = work->capturePos.z - work->pos.z;
            ang = HuAtan(dx, dz);
            spd = 10.000001f;
            work->launchVel.y = 40.000004f;
            work->launchVel.x = spd * HuSin(ang);
            work->launchVel.z = spd * HuCos(ang);
        case 1:
            if (work->airF == 0) {
                work->puff.active = 1;
            }
            if (fn_1_961C(obj) != 0) {
                work->step++;
                work->stepTime = 0;
                work->step2 = 0;
                work->step2Time = 0;
            }
            break;
        case 2:
            work->dest = work->capturePos;
            work->destAngle = lbl_1_data_3BC[work->capturedIdx];
            fn_1_9210(obj);
            if (fn_1_1AE0() == 2 && fn_1_1D30() > 2) {
                if (!(++work->stepTime < 480.0) && lbl_1_bss_40 < 8
                    && (lbl_1_bss_40 < 3 || !(100.0 * (1.52587890625e-05 * (float)RAND16()) > lbl_1_data_4D0[work->variant]))) {
                    work->step++;
                    work->step2 = 0;
                    work->step2Time = 0;
                    work->capturedF = 0;
                    lbl_1_bss_40++;
                    ang = lbl_1_data_3BC[work->capturedIdx] + (20.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000)));
                    spd = 0.01666666753590107 * (1000.0 + (400.0 * (1.52587890625e-05 * (float)RAND16())));
                    work->launchVel.y = 0.01666666753590107 * (2400.0 + (400.0 * (1.52587890625e-05 * (float)RAND16())));
                    work->launchVel.x = spd * HuSin(ang);
                    work->launchVel.z = spd * HuCos(ang);
                    work->sfx = fn_1_1FD8(0x641, &work->pos);
                }
            }
            break;
        case 3:
            if (work->airF != 0) {
                work->puff.active = 0;
            }
            if (fn_1_961C(obj) != 0) {
                work->actor[0] |= 1;
                return 1;
            }
            break;
        default:
            break;
    }
    return 0;
}

s32 fn_1_82B4(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    float px;
    float pz;
    float vx;
    float vz;
    float mv;
    float dist;
    OMOBJ *target;

    if (work->step == 0) {
        if ((u32)++work->stepTime < (u32)(work->index * 10)) {
            fn_1_6C5C(obj, 0.0f, 0.0f, 0.1f);
            return 0;
        }
        work->step++;
        work->dest = work->pos;
        px = work->pos.x;
        pz = work->pos.z;
        if (px < 0.0f) {
            if (px > -250.0 && (work->index & 1) != 0) {
                work->dest.x = 800.0f;
            } else {
                work->dest.x = -800.0f;
            }
        } else if (px < 250.0 && (work->index & 1) != 0) {
            work->dest.x = -800.0f;
        } else {
            work->dest.x = 800.0f;
        }
        if (pz < 0.0f) {
            if (pz < -380.0) {
                work->dest.z = -380.0f;
            }
        } else if (pz > 300.0) {
            work->dest.z = 300.0f;
        }
        px = work->dest.x - work->pos.x;
        pz = work->dest.z - work->pos.z;
        work->destAngle = HuAtan(px, pz);
    }
    vx = vz = 0.0f;
    mv = 6.666667f;
    px = work->pos.x;
    pz = work->pos.z;
    dist = HuMagPoint2D(px, pz);
    if ((target = fn_1_53D4(&work->pos, 0.0f, 180.0f, 120.0f)) != NULL || dist < 300.0) {
        if (fn_1_1BFC(2) == 0) {
            if ((target = fn_1_53D4(&work->pos, work->destAngle, 45.0f, 120.0f)) != NULL) {
                work->destAngle = work->destAngle + 20.0;
            }
            vx = mv * HuSin(work->destAngle);
            vz = mv * HuCos(work->destAngle);
        }
    } else {
        if (px < 0.0f) {
            if (px > -370.0) {
                vx = -mv;
            }
        } else if (px < 370.0) {
            vx = mv;
        }
        if (pz < 0.0f) {
            if (pz < -380.0) {
                vz = mv;
            }
        } else if (pz > 300.0) {
            vz = -mv;
        }
        if (0.0 != vx || 0.0 != vz) {
            work->destAngle = HuAtan(vx, vz);
        }
    }
    fn_1_6C5C(obj, vx, vz, 0.1f);
    px = work->vel.x;
    pz = work->vel.z;
    if (HuMagPoint2D(px, pz) < 0.1666666753590107) {
        work->rotY = fn_1_2B7C(work->rotY, 0.0f, 0.08f);
        fn_1_9A04(obj, 0);
    } else {
        fn_1_6DBC(obj, 0.08f);
        fn_1_9A04(obj, 1);
    }
    return 0;
}

s32 fn_1_8AD8(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    OMOBJ *target;
    HuVecF p;
    float ang;
    float spd;
    float dx;
    float dz;

    switch (work->step) {
        case 0:
            work->step++;
            target = fn_1_53D4(&work->pos, work->rotY, 180.0f, 200.0f);
            if (target != NULL) {
                fn_1_5708(target, &p, NULL);
                dx = work->pos.x - p.x;
                dz = work->pos.z - p.z;
                ang = HuAtan(dx, dz);
                spd = 0.01666666753590107 * (300.0 + (400.0 * (1.52587890625e-05 * (float)RAND16())));
                work->launchVel.y = 0.01666666753590107 * (1600.0 + (400.0 * (1.52587890625e-05 * (float)RAND16())));
            } else {
                ang = 360.0 * (1.52587890625e-05 * (float)RAND16());
                spd = 0.01666666753590107 * (200.0 + (200.0 * (1.52587890625e-05 * (float)RAND16())));
                work->launchVel.y = 0.01666666753590107 * (1500.0 + (400.0 * (1.52587890625e-05 * (float)RAND16())));
            }
            work->launchVel.x = spd * HuSin(ang);
            work->launchVel.z = spd * HuCos(ang);
        case 1:
            if (fn_1_961C(obj) != 0) {
                return 1;
            }
        default:
            return 0;
    }
}

s32 fn_1_8EA0(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    float dx;
    float dz;
    float spd;
    float ang;

    fn_1_9A04(obj, 1);
    dx = work->vel.x;
    dz = work->vel.z;
    spd = HuMagPoint2D(dx, dz);
    dx = work->pos.x;
    dz = work->pos.z;
    ang = HuAtan(dx, dz);
    ang += 80.0f + (5.0f * (float)work->index);
    fn_1_6CA4(obj, ang, 1.3333333730697632, 0.1f);
    fn_1_6DBC(obj, 0.2f);
    return 0;
}

s32 fn_1_9210(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    s32 motion = 0;
    s32 arrived = 0;
    float dx;
    float dz;
    float dist;
    float spd;
    float ang;

    dx = work->dest.x - work->pos.x;
    dz = work->dest.z - work->pos.z;
    dist = HuMagPoint2D(dx, dz);
    if (dist < 10.0) {
        work->vel.x = work->vel.z = 0.0f;
        work->pos.x = work->pos.x + (0.1 * dx);
        work->pos.z = work->pos.z + (0.1 * dz);
        work->rotY = fn_1_2B7C(work->rotY, work->destAngle, 0.1f);
        arrived = 1;
    } else {
        if (dist < 50.0) {
            motion = 1;
            spd = lbl_1_data_4E4[work->variant];
        } else {
            motion = 2;
            spd = lbl_1_data_4F8[work->variant];
        }
        ang = HuAtan(dx, dz);
        fn_1_6CA4(obj, ang, spd, 0.1f);
        fn_1_6DBC(obj, 0.1f);
    }
    fn_1_9A04(obj, motion);
    return arrived;
}

s32 fn_1_961C(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    float ang;
    float floor;

    switch (work->step2) {
        case 0:
            work->step2++;
            work->step2Time = 0;
            fn_1_9A04(obj, 0);
        case 1:
            ang = HuAtan(work->launchVel.x, work->launchVel.z);
            work->rotY = fn_1_2B7C(work->rotY, ang, 0.3f);
            if (!(++work->step2Time < 6.0)) {
                work->step2++;
                work->airF = 1;
                work->vel = work->launchVel;
                fn_1_9A04(obj, 3);
            }
            break;
        case 2:
            work->vel.x *= 0.98;
            work->vel.y -= 2.0000001043081284;
            work->vel.z *= 0.98;
            if (!(work->vel.y > 0.0f)) {
                if (work->capturedF != 0) {
                    floor = lbl_1_data_35C[work->capturedIdx].y;
                } else {
                    floor = fn_1_BFE8(work->pos.x, work->pos.z);
                }
                if (!(work->pos.y > floor)) {
                    work->pos.y = floor;
                    work->vel.x = work->vel.y = work->vel.z = 0.0f;
                    work->airF = 0;
                    work->step2++;
                    work->step2Time = 0;
                    fn_1_9A04(obj, 0);
                }
            }
            break;
        case 3:
            if (!(++work->step2Time < 6.0)) {
                return 1;
            }
            break;
    }
    return 0;
}

void fn_1_98D0(OMOBJ *obj)
{
    M503_SARU_WORK *work = obj->data;
    s16 mdl = *obj->mdlId;
    HuVecF p;

    if (work->heldF != 0) {
        work->sfx = -1;
        return;
    }
    p = work->pos;
    if (work->sfx != -1) {
        if (HuAudFXStatusGet(work->sfx) == 2) {
            fn_1_210C(work->sfx, &p);
        } else {
            work->sfx = -1;
        }
    }
    if (work->kind < 4) {
        (void)work->kind;
    } else {
        p.y += -8.0;
        if (work->capturedF == 0 && work->airF == 0) {
            fn_1_C424(work->pos.x, work->pos.z, 15.0f);
        }
    }
    Hu3DModelPosSetV(mdl, &p);
    Hu3DModelRotSet(mdl, 0.0f, work->rotY, 0.0f);
}

void fn_1_9A04(OMOBJ *obj, s32 motion)
{
    M503_SARU_WORK *work = obj->data;
    M503_SARU_MOTINFO *info;
    s16 mdl = *obj->mdlId;

    if (work->motion != motion) {
        if (work->kind < 4) {
            if (motion < 2) {
                info = lbl_1_data_2F4;
                goto set;
            }
        } else if (motion < 0xB) {
            info = lbl_1_data_304;
set:
            if (work->motion < 0) {
                Hu3DMotionSet(mdl, obj->mtnId[motion]);
                Hu3DModelAttrSet(mdl, info[motion].attr);
            } else {
                Hu3DMotionShiftSet(mdl, obj->mtnId[motion], 0.0f, 60.0f * info[motion].shift, info[motion].attr);
            }
            work->motion = motion;
        }
    }
}

s32 fn_1_9B00(OMOBJ *obj)
{
    s16 mdl = *obj->mdlId;

    if (Hu3DMotionEndCheck(mdl) != 0 && Hu3DMotionShiftIDGet(mdl) < 0) {
        return 1;
    }
    return 0;
}

s32 fn_1_9B68(OMOBJ *obj)
{
    s16 mdl = *obj->mdlId;

    if (Hu3DMotionShiftIDGet(mdl) < 0) {
        return 1;
    }
    return 0;
}

s32 fn_1_9BC0(OMOBJ *obj, s32 motion)
{
    if (fn_1_9B00(obj) != 0) {
        fn_1_9A04(obj, motion);
        return 1;
    }
    return 0;
}

s32 fn_1_9D08(void)
{
    return lbl_1_bss_40;
}

OMOBJ *fn_1_9D18(HuVecF *pos, float volatile angle, float fov, float volatile range)
{
    OMOBJ *best = NULL;
    OMOBJ *other;
    M503_SARU_WORK *work;
    float bestDist = 100000.0f;
    float dx;
    float dy;
    float dz;
    float dist;
    float rem;
    s32 i;

    for (i = 0; i < 0x15; i++) {
        other = lbl_1_bss_44[i];
        if (other == NULL) {
            break;
        }
        work = other->data;
        if (work->capturedF == 0 && work->heldF == 0 && (work->actor[0] & 1) != 0) {
            dx = work->pos.x - pos->x;
            dy = work->pos.y - pos->y;
            dz = work->pos.z - pos->z;
            if (fov < 180.0) {
                dist = HuAtan(dx, dz);
                rem = fmod(dist - angle, 360.0);
                dist = rem;
                if (dist < 0.0f) {
                    dist += 360.0f;
                }
                if (!(dist > fov) || !(dist < (360.0f - fov))) {
                    goto inRange;
                }
            } else {
inRange:
                dist = HuMagPoint3D(dx, dy, dz);
                if (!(dist > range) && dist < bestDist) {
                    bestDist = dist;
                    best = other;
                }
            }
        }
    }
    return best;
}

s32 fn_1_A080(OMOBJ *saru, HuVecF *pos, HuVecF *dest)
{
    M503_SARU_WORK *work = saru->data;
    s32 idx;
    float dist;
    float dx;
    float dz;
    float bestDist;
    s32 i;

    bestDist = 100000.0f;
    idx = -1;
    if (pos != NULL) {
        *pos = work->pos;
    }
    if (dest != NULL) {
        if (work->kind != 8) {
            idx = work->group;
        } else {
            for (i = 0; i < 4; i++) {
                dx = lbl_1_data_38C[i].x - work->pos.x;
                dz = lbl_1_data_38C[i].z - work->pos.z;
                dist = HuMagPoint2D(dx, dz);
                if (dist < bestDist) {
                    bestDist = dist;
                    idx = i;
                }
            }
            if (idx < 0) {
                idx = 0;
            }
        }
        *dest = lbl_1_data_38C[idx];
    }
    if (work->capturedF != 0) {
        return 0;
    }
    if (work->heldF != 0) {
        return 0;
    }
    if ((work->actor[0] & 1) == 0) {
        return 0;
    }
    return 1;
}

void fn_1_A338(s32 n, HuVecF *out)
{
    *out = lbl_1_data_38C[n & 3];
}

s16 fn_1_A368(OMOBJ *saru, OMOBJ *volatile holder)
{
    M503_SARU_WORK *work = saru->data;
    s16 mdl = *saru->mdlId;

    Hu3DModelPosSet(mdl, 0.0f, 0.0f, -1.6f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    work->heldF = 1;
    work->jumpF = 0;
    work->airF = 0;
    work->holder = holder;
    work->actor[0] &= ~1;
    return mdl;
}

void fn_1_A438(OMOBJ *saru, HuVecF *pos, s32 volatile mode)
{
    M503_SARU_WORK *work = saru->data;
    float dx;
    float dz;
    float dist;
    s32 kind;
    s32 g;
    s32 i;
    s16 mdl;

    mdl = *saru->mdlId;
    work->pos = *pos;
    Hu3DModelPosSetV(mdl, &work->pos);
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    fn_1_5708(work->holder, NULL, &work->rotY);
    work->heldF = 0;
    work->actor[0] |= 1;
    if (mode != 0) {
        for (i = 0; i < 4; i++) {
            kind = work->kind;
            g = work->group;
            if (kind == 8 || g == i) {
                dx = lbl_1_data_38C[i].x - work->pos.x;
                dz = lbl_1_data_38C[i].z - work->pos.z;
                dist = HuMagPoint2D(dx, dz);
                if (!(dist > lbl_1_data_50C[i])) {
                    work->capturedF = 1;
                    work->capturedIdx = i;
                    work->actor[0] &= ~1;
                    fn_1_D6D4(fn_1_53B8(work->holder), lbl_1_data_40C[g]);
                    return;
                }
            }
        }
    }
}
