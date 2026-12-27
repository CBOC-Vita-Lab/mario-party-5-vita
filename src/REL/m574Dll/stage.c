#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/sprite.h"
#include "math.h"
#include "string.h"

#include "REL/m574Dll.h"

#define RAND16() ((s32)(frand() & 0xFFFF))

// TODO(shared header): other m574Dll units
s32 fn_1_918(void);
void fn_1_C10(s32 seId, Vec *pos);
f32 fn_1_CC8(f32 from, f32 to, f32 rate);
void fn_1_6C2C(Vec *pos, Vec *vel);
s32 fn_1_6CC8(s32 side);
void fn_1_77D4(s32 side, s32 kind);
void fn_1_7874(s32 side, s32 kind);
s32 fn_1_8B48(void *body);
void fn_1_8F54(M574Wall *wall, s16 model);
void fn_1_8FA8(M574Wall *wall, HSFOBJECT *object);
void fn_1_8FDC(M574Wall *wall);

// Generic moving object of the stage (0x88 bytes). Only the first 0x70 bytes are used.
typedef struct M574Elem_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;         // side / sound handle
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
    /* 0x28 */ Vec rot;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ s32 hit;
    /* 0x3C */ Vec scale;        // also used as base position
    /* 0x48 */ union {
        HSFOBJECT *obj;
        M574Collider *col;
    } link;
    /* 0x4C */ M574Circle circle;
    /* 0x70 */ char pad70[0x18];
} M574Elem;

// Rotating door (0x50 bytes)
typedef struct M574Door_s {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 target;
    /* 0x10 */ s32 flag;
    /* 0x14 */ M574Wall wall;
} M574Door;

// Slot machine (0x5C bytes)
typedef struct M574Slot_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 wait;
    /* 0x0C */ s32 sndId;
    /* 0x10 */ s32 spinning;
    /* 0x14 */ s32 stopped[3];
    /* 0x20 */ s32 symbol[3];
    /* 0x2C */ f32 angle[3];
    /* 0x38 */ f32 target[3];
    /* 0x44 */ f32 speed[3];
    /* 0x50 */ HSFOBJECT *reel[3];
} M574Slot;

// OMOBJ data of the stage (0x108C bytes)
typedef struct M574Stage_s {
    /* 0x000 */ s32 timer[2];
    /* 0x008 */ s16 scrollId;
    /* 0x00A */ s16 pad00A;
    /* 0x00C */ s32 scrollTarget;
    /* 0x010 */ f32 scrollPos;
    /* 0x014 */ M574Elem bomb;
    /* 0x09C */ s16 particle[5];
    /* 0x0A6 */ s16 pad0A6;
    /* 0x0A8 */ M574Door door[4];
    /* 0x1E8 */ M574Slot slot[2];
    /* 0x2A0 */ M574Elem pusher[2];
    /* 0x3B0 */ M574Elem block[14];
    /* 0xB20 */ M574Elem ball[6];
    /* 0xE50 */ M574Elem kuppa[2];
    /* 0xF60 */ M574Wall floor;
    /* 0xF9C */ M574Wall wall[4];
} M574Stage;

static void fn_1_20CC(OMOBJ *obj);
static void fn_1_23E8(OMOBJ *obj, s16 model, s32 idx);
static void fn_1_2478(OMOBJ *obj, Vec *dst, s32 idx);
static void fn_1_2514(OMOBJ *obj, s32 side, s32 count);
static void fn_1_2364(OMOBJ *obj);
static void fn_1_26F4(OMOBJ *obj);
static void fn_1_2928(OMOBJ *obj);
static void fn_1_2B88(OMOBJ *obj);
static s32 fn_1_2D88(M574Wall *self, M574Collider *body);

typedef s32 (*M574HitFunc)(void *, void *);
static void fn_1_2F8C(OMOBJ *obj);
static void fn_1_3154(OMOBJ *obj);
static s32 fn_1_3240(M574Circle *self, M574Collider *body);
static void fn_1_3374(OMOBJ *obj);
static void fn_1_34B0(OMOBJ *obj);
static s32 fn_1_3704(M574Wall *self, M574Collider *body);
static void fn_1_383C(OMOBJ *obj);
static void fn_1_3A1C(OMOBJ *obj);
static s32 fn_1_4330(f32 angle);
static void fn_1_43E8(OMOBJ *obj, s32 idx);
static s32 fn_1_445C(OMOBJ *obj, s32 idx);
static void fn_1_448C(OMOBJ *obj);
static void fn_1_4660(OMOBJ *obj);
static s32 fn_1_47DC(M574Wall *self, M574Collider *body);
static void fn_1_4D28(OMOBJ *obj);
static void fn_1_4EE8(OMOBJ *obj);
static s32 fn_1_5628(M574Circle *self);
static void fn_1_5680(Vec *pos);
static void fn_1_5750(OMOBJ *obj);
static void fn_1_5934(OMOBJ *obj);
static s32 fn_1_5D64(M574Circle *self, M574Collider *body);
static void fn_1_5E5C(OMOBJ *obj);
static void fn_1_5ECC(OMOBJ *obj);
static void fn_1_6168(OMOBJ *obj);
static void fn_1_629C(OMOBJ *obj);
static void fn_1_62A0(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void fn_1_63B0(Vec *pos, Vec *accel, s32 idx);
f32 fn_1_6568(s32 side);

static s32 lbl_1_data_220[4] = { 0x81000C, 0x81000D, 0x810011, 0x810012 };
static s32 lbl_1_data_230[4] = { 0x810018, 0x810019, 0x810018, 0x810019 };
static s32 lbl_1_data_240[4] = { 0x81000F, 0x810010, 0x810014, 0x810015 };
static Vec lbl_1_data_250[4] = {
    { -875.0f, 100.0f, -40.0f },
    { -445.0f, 100.0f, -40.0f },
    { 445.0f, 100.0f, -40.0f },
    { 875.0f, 100.0f, -40.0f },
};
static f32 lbl_1_data_280[4] = { 60.0f, 300.0f, 60.0f, 300.0f };
static char lbl_1_data_290[4][10] = { "furihan", "furihan", "furihan", "furihan" };
static s32 lbl_1_data_2B8[3] = { 0, 1, 2 };
static u8 lbl_1_data_2C4[20] = { 0, 1, 0, 0, 1, 1, 2, 0, 1, 2, 2, 1, 0, 2, 1, 1, 0, 2, 0, 2 };
static char lbl_1_data_2D8[6][10] = { "slot_L3", "slot_L2", "Slot", "slot_R3", "slot_R2", "slot_R1" };
static s32 lbl_1_data_314[2] = { 0x81000E, 0x810013 };
static char lbl_1_data_31C[14][10] = {
    "block", "blockL2", "blockL3", "blockL4", "blockL5", "blockLLD", "blockLLU",
    "blockR5", "blockR4", "blockR3", "blockR2", "blockR1", "blockRRD", "blockRRU",
};
static char lbl_1_data_3A8[4][10] = { "b_ataLL", "b_ataL", "b_ataR", "b_ataRR" };
static char lbl_1_data_3D0[9][10] = { "kuppa", "10L", "50L", "100L", "10R", "50R", "100R", "baneL", "baneR" };
static s32 lbl_1_data_42C[9] = { 0x810005, 0x810008, 0x810009, 0x81000A, 0x810008, 0x810009, 0x81000A, 0x81000B, 0x81000B };
static s32 lbl_1_data_450[6] = { 0, 0, 0, 1, 1, 1 };
static s32 lbl_1_data_468[6] = { 3, 4, 5, 3, 4, 5 };
static s32 lbl_1_data_480[3] = { 0x81001B, 0x81001C, 0x81001D };
static Vec lbl_1_data_48C[2] = { { -650.0f, 960.0f, 0.0f }, { 650.0f, 960.0f, 0.0f } };
static char lbl_1_data_4A4[12] = "kuppabomb";
static Vec lbl_1_data_4B0[2] = { { -95.0f, 1215.0f, 1000.0f }, { 95.0f, 1215.0f, 1000.0f } };
static Vec lbl_1_data_4C8[2] = { { 3.0f, 3.0f, -1.0f }, { -3.0f, 3.0f, -1.0f } };
static char lbl_1_data_504[12] = "m548time";
static f32 lbl_1_data_510[10][2] = {
    { -0.25f, -0.125f }, { -0.25f, 0.0f }, { -0.25f, 0.125f }, { -0.25f, 0.25f }, { -0.25f, 0.375f },
    { -0.25f, 0.5f }, { -0.25f, 0.625f }, { -0.25f, 0.75f }, { 0.0f, -0.125f }, { 0.0f, 0.0f },
};
static s32 lbl_1_data_560[4] = { 0x923, 0x924, 0x925, 0x926 };

static OMOBJ *lbl_1_bss_48;

void fn_1_2028(HUPROCESS *process)
{
    OMOBJ *obj;
    M574Stage *st;

    obj = omAddObjEx(process, 20, 33, 3, -1, fn_1_20CC);
    lbl_1_bss_48 = obj;
    obj->stat |= 0x100;
    st = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M574Stage), HU_MEMNUM_OVL);
    obj->data = st;
    memset(st, 0, sizeof(M574Stage));
    obj->work[0] = 0;
}

void fn_1_20C8(void) { }

static void fn_1_20CC(OMOBJ *obj)
{
    M574Stage *st;
    M574Wall *wall;
    s16 id;

    st = obj->data;
    id = Hu3DModelCreateData(0x810000);
    obj->mdlId[0] = id;
    Hu3DModelAttrSet(id, 0x40000001);
    Hu3DModelLayerSet(id, 3);
    Hu3DModelShadowMapSet(id);
    id = Hu3DModelCreateData(0x810001);
    obj->mdlId[1] = id;
    Hu3DModelAttrSet(id, 0x40000001);
    Hu3DModelLayerSet(id, 3);
    id = Hu3DModelCreateData(0x810002);
    obj->mdlId[2] = id;
    Hu3DModelAttrSet(id, 0x40000001);
    Hu3DModelLayerSet(id, 7);
    id = Hu3DModelCreateData(0x810003);
    obj->mdlId[3] = id;
    Hu3DModelAttrSet(id, 0x40000001);
    Hu3DModelLayerSet(id, 7);
    id = Hu3DModelCreateData(0x810006);
    obj->mdlId[4] = id;
    Hu3DModelAttrSet(id, 1);
    id = Hu3DModelCreateData(0x810004);
    obj->mdlId[5] = id;
    Hu3DModelAttrSet(id, 0x40000001);
    Hu3DModelLayerSet(id, 3);
    id = Hu3DModelCreateData(0x810016);
    obj->mdlId[6] = id;
    Hu3DModelAttrSet(id, 1);
    wall = &st->floor;
    wall->flags = 1;
    wall->kind = 5;
    wall->id = 0;
    wall->type = 1;
    wall->unk10 = (s32)obj;
    wall->unk14 = 0;
    wall->callback = NULL;
    fn_1_8F54(wall, id);
    fn_1_8FDC(wall);
    fn_1_8B48(wall);
    fn_1_2928(obj);
    fn_1_2F8C(obj);
    fn_1_3374(obj);
    fn_1_383C(obj);
    fn_1_448C(obj);
    fn_1_4D28(obj);
    fn_1_5750(obj);
    fn_1_5E5C(obj);
    fn_1_6168(obj);
    Hu3DZClearLayerSet(5);
    obj->objFunc = fn_1_2364;
}

static void fn_1_2364(OMOBJ *obj)
{
    fn_1_2B88(obj);
    fn_1_3154(obj);
    fn_1_34B0(obj);
    fn_1_3A1C(obj);
    fn_1_4660(obj);
    fn_1_4EE8(obj);
    fn_1_5934(obj);
    fn_1_5ECC(obj);
    fn_1_629C(obj);
    fn_1_26F4(obj);
    obj->work[0]++;
}

static void fn_1_23E8(OMOBJ *obj, s16 model, s32 idx)
{
    M574Stage *st;
    HSFOBJECT *object;
    HU3DMODELID base;

    st = obj->data;
    base = obj->mdlId[4];
    object = Hu3DModelObjPtrGet(base, lbl_1_data_3D0[idx]);
    if (object != NULL) {
        Hu3DModelPosSet(model, object->mesh.base.pos.x, object->mesh.base.pos.y, object->mesh.base.pos.z);
    }
}

static void fn_1_2478(OMOBJ *obj, Vec *dst, s32 idx)
{
    M574Stage *st;
    HSFOBJECT *object;
    HU3DMODELID base;

    st = obj->data;
    base = obj->mdlId[4];
    object = Hu3DModelObjPtrGet(base, lbl_1_data_3D0[idx]);
    if (object != NULL) {
        dst->x = object->mesh.base.pos.x;
        dst->y = object->mesh.base.pos.y;
        dst->z = object->mesh.base.pos.z;
    }
}

static void fn_1_2514(OMOBJ *obj, s32 side, s32 count)
{
    Vec pos;
    Vec vel;
    f32 ang;
    s32 i;
    M574Stage *st;
    M574Elem *bomb;

    st = obj->data;
    bomb = &st->bomb;
    pos.x = bomb->pos.x;
    pos.y = bomb->pos.y - 150.0;
    pos.z = 300.0f;
    vel.z = 80.0f;
    for (i = 0; i < count; i++) {
        if (side == 0) {
            ang = 240.0f;
        } else {
            ang = 120.0f;
        }
        ang = ang + 10.0 * (0.000030517578125 * (f32)(RAND16() - 0x8000));
        vel.x = 100.0 * (0.2 * sin(3.141592653589793 * ang / 180.0));
        vel.y = 100.0 * (0.2 * cos(3.141592653589793 * ang / 180.0));
        fn_1_6C2C(&pos, &vel);
    }
}

static void fn_1_26F4(OMOBJ *obj)
{
    M574Stage *st;
    s32 side;
    s32 i;

    st = obj->data;
    if (MgSeqModeGet() == 5 && fn_1_918() > 1) {
        for (side = 0; side < 2; side++) {
            if (fn_1_6CC8(side) != 0) {
                st->timer[side] = 120;
            } else {
                if (--st->timer[side] < 0) {
                    fn_1_2514(obj, side, 1);
                    st->timer[side] = 120;
                }
            }
        }
    }
}

static void fn_1_2928(OMOBJ *obj)
{
    M574Stage *st;
    M574Wall *wall;
    HSFOBJECT *object;
    HU3DMODELID id;
    s32 i;

    st = obj->data;
    for (i = 0; i < 4; i++) {
        id = Hu3DModelCreateData(lbl_1_data_220[i]);
        obj->mdlId[i + 9] = id;
        Hu3DModelLayerSet(id, 4);
        Hu3DModelShadowSet(id);
        Hu3DModelPosSetV(id, &lbl_1_data_250[i]);
        st->door[i].angle = st->door[i].target = lbl_1_data_280[i];
        id = Hu3DModelCreateData(lbl_1_data_240[i]);
        obj->mdlId[i + 17] = id;
        Hu3DModelLayerSet(id, 6);
        Hu3DModelShadowSet(id);
        Hu3DModelAttrSet(id, 0x40000002);
        Hu3DMotionTimeSet(id, 0.0f);
        id = Hu3DModelCreateData(lbl_1_data_230[i]);
        obj->mdlId[i + 13] = id;
        Hu3DModelAttrSet(id, 1);
        object = Hu3DModelObjPtrGet(id, lbl_1_data_290[i]);
        if (object != NULL) {
            object->mesh.base.pos.x = lbl_1_data_250[i].x;
            object->mesh.base.pos.y = lbl_1_data_250[i].y;
            object->mesh.base.pos.z = lbl_1_data_250[i].z;
        }
        wall = &st->door[i].wall;
        wall->flags = 1;
        wall->kind = 6;
        wall->id = i;
        wall->type = 1;
        wall->unk10 = (s32)obj;
        wall->unk14 = 0;
        wall->callback = (M574HitFunc)fn_1_2D88;
        fn_1_8F54(wall, id);
        fn_1_8FDC(wall);
        fn_1_8FDC(wall);
        fn_1_8B48(wall);
    }
}

static void fn_1_2B88(OMOBJ *obj)
{
    M574Stage *st;
    M574Door *door;
    HSFOBJECT *object;
    HU3DMODELID id;
    f32 ratio;
    s32 i;

    st = obj->data;
    for (i = 0; i < 4; i++) {
        door = &st->door[i];
        door->angle = door->angle + 0.5 * (door->target - door->angle);
        door->unk4 = door->target - door->angle;
        if (i & 1) {
            door->unk4 = -door->unk4;
        }
        if (door->unk4 < 0.0f) {
            door->unk4 = 0.0f;
        }
        door->unk4 = door->unk4 / 60.0;
        id = obj->mdlId[i + 9];
        Hu3DModelRotSet(id, 0.0f, 0.0f, door->angle);
        id = obj->mdlId[i + 17];
        ratio = fn_1_6568(i);
        Hu3DMotionTimeSet(id, 30.0 * (1.0 - ratio));
        if (door->flag == 0 && MgSeqModeGet() == 6) {
            door->flag = 1;
            Hu3DModelLayerSet(id, 3);
            id = obj->mdlId[2];
            Hu3DModelLayerSet(id, 3);
        }
        id = obj->mdlId[i + 13];
        object = Hu3DModelObjPtrGet(id, lbl_1_data_290[i]);
        if (object != NULL) {
            object->mesh.base.rot.z = door->angle;
        }
        fn_1_8FDC(&door->wall);
    }
}

static s32 fn_1_2D88(M574Wall *self, M574Collider *body)
{
    f32 amount;
    s32 idx;
    M574Stage *st;
    M574Door *door;

    st = lbl_1_bss_48->data;
    idx = self->id;
    door = &st->door[idx];
    if (self->lastSeg->nrm.y > 0.3) {
        if (door->unk4 >= 0.1) {
            amount = 100.0 * ((body->pos->x - lbl_1_data_250[idx].x) / 2.0);
            if (idx & 1) {
                amount = -amount;
            }
            if (amount > 0.1) {
                if (amount > 1.0) {
                    amount = 1.0f;
                }
                body->vel->x = body->vel->x - 0.01666666753590107 * (100.0 * (50.0 * self->lastSeg->nrm.x)) * amount;
                body->vel->y -= 0.01666666753590107 * (100.0 * (50.0 * self->lastSeg->nrm.y)) * amount;
                if (idx & 1) {
                    amount = -amount;
                }
                body->vel->x = body->vel->x + 100.0 * (0.1 * amount);
            }
        }
    }
    return 0;
}

static void fn_1_2F8C(OMOBJ *obj)
{
    M574Stage *st;
    M574Elem *ball;
    M574Circle *circle;
    HU3DMODELID id;
    s32 i;

    st = obj->data;
    for (i = 0; i < 6; i++) {
        ball = &st->ball[i];
        id = Hu3DModelCreateData(lbl_1_data_42C[i + 1]);
        obj->mdlId[i + 21] = id;
        Hu3DModelLayerSet(id, 4);
        Hu3DModelAttrSet(id, 0x40000001);
        Hu3DMotionStartEndSet(id, 0.0f, 60.0f);
        fn_1_23E8(obj, id, i + 1);
        fn_1_2478(obj, &ball->pos, i + 1);
        circle = &ball->circle;
        circle->flags = 1;
        circle->kind = 3;
        circle->id = i;
        circle->type = 0;
        circle->unk10 = (s32)obj;
        circle->unk14 = 0;
        circle->callback = (M574HitFunc)fn_1_3240;
        circle->pos = &ball->pos;
        circle->radius = 80.0f;
        fn_1_8B48(circle);
    }
}

static void fn_1_3154(OMOBJ *obj)
{
    s32 i;
    M574Stage *st;
    M574Elem *ball;
    HU3DMODELID id;
    Vec pos;

    st = obj->data;
    for (i = 0; i < 6; i++) {
        ball = &st->ball[i];
        id = obj->mdlId[i + 21];
        if (Hu3DMotionEndCheck(id) != 0) {
            Hu3DModelAttrSet(id, 0x40000001);
            Hu3DMotionStartEndSet(id, 0.0f, 60.0f);
            Hu3DMotionTimeSet(id, 0.0f);
        }
        PSVECScale(&ball->vel, &ball->vel, 0.2f);
        PSVECAdd(&ball->pos, &ball->vel, &pos);
        Hu3DModelPosSetV(id, &pos);
    }
}

static s32 fn_1_3240(M574Circle *self, M574Collider *body)
{
    M574Stage *st;
    s32 idx;
    M574Elem *ball;
    OMOBJ *obj;
    HU3DMODELID id;

    idx = self->id;
    obj = lbl_1_bss_48;
    st = obj->data;
    ball = &st->ball[idx];
    id = obj->mdlId[idx + 21];
    Hu3DModelAttrReset(id, 0x40000001);
    Hu3DMotionStartEndSet(id, 60.0f, Hu3DMotionMaxTimeGet(id));
    Hu3DMotionTimeSet(id, 60.0f);
    PSVECNormalize(body->vel, &ball->vel);
    PSVECScale(&ball->vel, &ball->vel, 50.0f);
    fn_1_77D4(lbl_1_data_450[idx], lbl_1_data_468[idx]);
    if (body->pos->x < 0.0f) {
        fn_1_C10(0x918, body->pos);
    } else {
        fn_1_C10(0x919, body->pos);
    }
    return 0;
}

static void fn_1_3374(OMOBJ *obj)
{
    M574Stage *st;
    M574Elem *p;
    s32 i;
    HU3DMODELID id;

    st = obj->data;
    for (i = 0; i < 2; i++) {
        p = &st->pusher[i];
        p->state = 0;
        id = Hu3DModelCreateData(lbl_1_data_42C[i + 7]);
        obj->mdlId[i + 27] = id;
        Hu3DModelAttrSet(id, 0x40000002);
        Hu3DModelAttrSet(id, 0x40000080);
        Hu3DMotionTimeSet(id, 0.0f);
        Hu3DMotionShapeTimeSet(id, 0.0f);
        Hu3DModelLayerSet(id, 4);
        fn_1_23E8(obj, id, i + 7);
    }
}

static void fn_1_34B0(OMOBJ *obj)
{
    s32 i;
    M574Elem *p;
    M574Collider *col;
    HU3DMODELID id;
    M574Stage *st;

    st = obj->data;
    for (i = 0; i < 2; i++) {
        p = &st->pusher[i];
        id = obj->mdlId[i + 27];
        col = p->link.col;
        switch (p->state) {
        case 0:
            break;
        case 1:
            p->state++;
            Hu3DModelAttrReset(id, 0x40000002);
            Hu3DModelAttrReset(id, 0x40000080);
            Hu3DMotionTimeSet(id, 0.0f);
            Hu3DMotionShapeTimeSet(id, 0.0f);
            if (i == 0) {
                HuAudFXPlay(0x927);
            } else {
                HuAudFXPlay(0x928);
            }
        case 2:
            p->unk34 -= 20.0;
            if (Hu3DMotionTimeGet(id) < 3.0) {
                break;
            }
            p->state++;
            p->unk34 = 0.0f;
        case 3:
            if (Hu3DMotionTimeGet(id) < 19.0) {
                break;
            }
            p->state++;
            col->vel->x = 0.0f;
            col->vel->y = 333.33334f;
            col->flags &= ~2;
            col = NULL;
            p->link.col = col;
            if (i == 0) {
                HuAudFXPlay(0x929);
            } else {
                HuAudFXPlay(0x92A);
            }
        case 4:
            if (!(Hu3DMotionTimeGet(id) < 22.0)) {
                p->state = 0;
            }
            break;
        }
        if (col != NULL) {
            col->vel->x = 0.0f;
            col->vel->y = 0.0f;
            col->pos->x = p->pos.x;
            col->pos->y = p->pos.y + p->unk34;
        }
    }
}

static s32 fn_1_3704(M574Wall *self, M574Collider *body)
{
    OMOBJ *obj;
    M574Elem *p;
    M574Seg *seg;
    M574Stage *st;
    s32 idx;

    if ((body->flags & 2) == 0) {
        obj = lbl_1_bss_48;
        st = obj->data;
        if (self->id == 0) {
            idx = 0;
        } else {
            idx = 1;
        }
        p = &st->pusher[idx];
        if (p->state == 0) {
            p->state++;
            p->link.col = body;
            body->flags |= 2;
            body->vel->x = 0.0f;
            body->vel->y = 0.0f;
            seg = self->lastSeg;
            p->pos.x = seg->p0.x + 0.5 * (seg->p1.x - seg->p0.x);
            p->pos.y = seg->p0.y + 0.5 * (seg->p1.y - seg->p0.y);
            p->unk34 = 80.0f;
            return 1;
        }
    }
    return 0;
}

// NONMATCHING: register allocation only (saved registers of st/rand temp/base swapped)
static void fn_1_383C(OMOBJ *obj)
{
    HSFOBJECT *object;
    M574Stage *st;
    HU3DMODELID id;
    HU3DMODELID base;
    M574Slot *slot;
    s32 i;
    s32 j;
    s32 r;

    st = obj->data;
    base = obj->mdlId[5];
    for (i = 0; i < 2; i++) {
        slot = &st->slot[i];
        slot->sndId = -1;
        for (j = 0; j < 3; j++) {
            object = Hu3DModelObjPtrGet(base, lbl_1_data_2D8[j + i * 3]);
            slot->reel[j] = object;
            r = 20.0 * (0.0000152587890625 * (f32)RAND16());
            slot->symbol[j] = r;
            slot->angle[j] = slot->target[j] = 18.0f * r;
        }
        id = Hu3DModelCreateData(lbl_1_data_314[i]);
        obj->mdlId[i + 29] = id;
        Hu3DModelLayerSet(id, 4);
        Hu3DModelAttrSet(id, 0x40000002);
        Hu3DMotionStartEndSet(id, 0.0f, 60.0f);
        Hu3DMotionTimeSet(id, 0.0f);
    }
}

// NONMATCHING: register allocation only (want/flag swapped saved registers)
// Reel 0 decides the symbol that reels 1 and 2 are forced to (or kept away from when only one player)
static void fn_1_3A1C(OMOBJ *obj)
{
    M574Stage *st;
    M574Slot *slot;
    HU3DMODELID base;
    HU3DMODELID id;
    HSFOBJECT *object;
    f32 ang;
    s32 want;
    s32 j;
    s32 sym;
    s32 flag;
    s32 limit;
    s32 i;

    st = obj->data;
    base = obj->mdlId[5];
    for (i = 0; i < 2; i++) {
        slot = &st->slot[i];
        id = obj->mdlId[i + 29];
        switch (slot->state) {
        case 0:
            break;
        case 1:
            slot->state++;
            slot->timer = 0;
            slot->spinning = 1;
            for (j = 0; j < 3; j++) {
                slot->speed[j] = 4.0 + 0.0000152587890625 * (f32)RAND16();
                slot->stopped[j] = 0;
            }
            Hu3DModelAttrReset(id, 0x40000002);
            Hu3DModelAttrSet(id, 0x40000001);
            Hu3DMotionStartEndSet(id, 0.0f, 60.0f);
            Hu3DMotionTimeSet(id, 0.0f);
            if (i == 0) {
                slot->sndId = HuAudFXPlay(0x91F);
            } else {
                slot->sndId = HuAudFXPlay(0x920);
            }
            break;
        case 2:
            for (j = 0; j < 3; j++) {
                if (slot->stopped[j] != 0) {
                    continue;
                }
                if (MgSeqModeGet() == 5) {
                    limit = (s32)(60.0 * (3.0 + 0.4 * j));
                } else {
                    limit = (s32)(60.0 * (1.0 + 0.4 * j));
                }
                if (slot->timer > limit) {
                    slot->stopped[j] = 1;
                    ang = slot->target[j];
                    sym = ang / 18.0f;
                    slot->target[j] = 18.0f * sym;
                    switch (j) {
                    case 0:
                        flag = 0;
                        break;
                    case 1:
                        flag = (0.0000152587890625 * (f32)RAND16() < 0.5) ? 1 : 0;
                        break;
                    case 2:
                        flag = (0.0000152587890625 * (f32)RAND16() < 0.5) ? 1 : 0;
                        break;
                    }
                    if (j != 0 && flag != 0) {
                        want = fn_1_4330(slot->target[0]);
                        while (1) {
                            if (sym >= 20) {
                                sym = 0;
                            }
                            if (lbl_1_data_2C4[sym] == want) {
                                slot->target[j] = 18.0f * sym;
                                break;
                            }
                            sym++;
                        }
                    }
                    if (j == 2) {
                        slot->state++;
                        slot->timer = 0;
                        if (fn_1_918() <= 1) {
                            want = fn_1_4330(slot->target[0]);
                            while (1) {
                                if (sym >= 20) {
                                    sym = 0;
                                }
                                if (lbl_1_data_2C4[sym] != want) {
                                    slot->target[j] = 18.0f * sym;
                                    break;
                                }
                                sym++;
                            }
                        }
                    }
                } else {
                    if (slot->timer > 60.0 * (0.2 * j)) {
                        slot->target[j] += slot->speed[j];
                    }
                }
            }
            slot->timer++;
            break;
        case 3:
            if (!(++slot->timer < 54.0)) {
                slot->state++;
                slot->spinning = 0;
                if (i == 0) {
                    HuAudFXStop(slot->sndId);
                } else {
                    HuAudFXStop(slot->sndId);
                }
                sym = slot->symbol[0];
                if (sym == slot->symbol[1] && sym == slot->symbol[2]) {
                    fn_1_7874(i, lbl_1_data_2B8[sym]);
                    if (i == 0) {
                        HuAudFXPlay(0x921);
                    } else {
                        HuAudFXPlay(0x922);
                    }
                    slot->wait = 60;
                    Hu3DModelAttrReset(id, 0x40000002);
                    Hu3DModelAttrSet(id, 0x40000001);
                    Hu3DMotionStartEndSet(id, 60.0f, Hu3DMotionMaxTimeGet(id));
                    Hu3DMotionTimeSet(id, 60.0f);
                } else {
                    slot->wait = 30;
                    Hu3DModelAttrSet(id, 0x40000002);
                    Hu3DModelAttrReset(id, 0x40000001);
                    Hu3DMotionStartEndSet(id, 0.0f, 60.0f);
                    Hu3DMotionTimeSet(id, 0.0f);
                }
            }
            break;
        case 4:
            if (--slot->wait <= 0) {
                slot->state = 0;
                Hu3DModelAttrSet(id, 0x40000002);
                Hu3DModelAttrReset(id, 0x40000001);
                Hu3DMotionStartEndSet(id, 0.0f, 60.0f);
                Hu3DMotionTimeSet(id, 0.0f);
            }
            break;
        }
        for (j = 0; j < 3; j++) {
            ang = fmodf(slot->target[j], 360.0f);
            if (ang < 0.0f) {
                ang += 360.0f;
            }
            slot->target[j] = ang;
            ang = fn_1_CC8(slot->angle[j], slot->target[j], 0.1f);
            slot->angle[j] = ang;
            slot->symbol[j] = fn_1_4330(ang);
            object = slot->reel[j];
            if (object != NULL) {
                object->mesh.base.rot.x = slot->angle[j];
            }
        }
    }
}

static s32 fn_1_4330(f32 angle)
{
    s32 idx;

    angle += 9.0;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    idx = angle / 18.0f;
    if (idx < 0) {
        idx = 19;
    }
    if (idx >= 20) {
        idx = 0;
    }
    return lbl_1_data_2C4[idx];
}

static void fn_1_43E8(OMOBJ *obj, s32 idx)
{
    M574Stage *st;
    M574Slot *slot;

    st = obj->data;
    slot = &st->slot[idx];
    if (MgSeqModeGet() == 5 && slot->state == 0) {
        slot->state++;
    }
}

static s32 fn_1_445C(OMOBJ *obj, s32 idx)
{
    M574Stage *st;
    M574Slot *slot;

    st = obj->data;
    slot = &st->slot[idx];
    return slot->spinning;
}

static void fn_1_448C(OMOBJ *obj)
{
    M574Stage *st;
    M574Wall *wall;
    M574Elem *blk;
    HSFOBJECT *object;
    HU3DMODELID id;
    s32 n;
    s32 i;
    s32 j;

    st = obj->data;
    id = Hu3DModelCreateData(0x810017);
    obj->mdlId[7] = id;
    Hu3DModelAttrSet(id, 1);
    for (j = 0; j < 4; j++) {
        object = Hu3DModelObjPtrGet(id, lbl_1_data_3A8[j]);
        if (object != NULL) {
            wall = &st->wall[j];
            wall->flags = 1;
            wall->kind = 4;
            wall->id = j;
            wall->type = 1;
            wall->unk10 = (s32)obj;
            wall->unk14 = 0;
            wall->callback = (M574HitFunc)fn_1_47DC;
            fn_1_8FA8(wall, object);
            fn_1_8FDC(wall);
            fn_1_8B48(wall);
        }
    }
    id = obj->mdlId[5];
    n = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            blk = &st->block[n];
            object = Hu3DModelObjPtrGet(id, lbl_1_data_31C[n]);
            blk->link.obj = object;
            if (object != NULL) {
                blk->pos.x = object->mesh.base.pos.x;
                blk->pos.y = object->mesh.base.pos.y;
                blk->pos.z = 0.0f;
            }
            blk->state = 0;
            blk->unk34 = 0.0f;
            blk->scale.x = blk->scale.y = blk->scale.z = 0.0f;
            blk->vel.x = blk->vel.y = blk->vel.z = 0.0f;
            n++;
        }
    }
}

// ORIGINAL QUIRK: n only advances for blocks that have a model object
static void fn_1_4660(OMOBJ *obj)
{
    M574Stage *st;
    M574Elem *blk;
    HSFOBJECT *object;
    s32 n;
    s32 i;
    s32 j;

    st = obj->data;
    n = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            blk = &st->block[n];
            object = blk->link.obj;
            if (object != NULL) {
                switch (blk->state) {
                case 0:
                    break;
                case 1:
                    blk->vel.y = 8.333334f;
                    blk->state++;
                    break;
                case 2:
                    blk->unk34 = blk->unk34 + blk->vel.y;
                    blk->vel.y = blk->vel.y - 1.666666753590107;
                    if (!(blk->unk34 > 0.0f)) {
                        blk->unk34 = 0.0f;
                        blk->state = 0;
                    }
                    break;
                }
                if (j < 5) {
                    blk->scale.y = blk->unk34;
                } else if (i == 0) {
                    blk->scale.x = -blk->unk34;
                } else {
                    blk->scale.x = blk->unk34;
                }
                object->mesh.base.pos.x = blk->pos.x + blk->scale.x;
                object->mesh.base.pos.y = blk->pos.y + blk->scale.y;
                blk->timer++;
                n++;
            }
        }
    }
}

// NONMATCHING: register allocation only (obj/side saved registers swapped)
static s32 fn_1_47DC(M574Wall *self, M574Collider *body)
{
    M574Elem *blk;
    f32 fb;
    s32 idx;
    s32 hit;
    s32 side;
    M574Stage *st;
    f32 fa;

    st = lbl_1_bss_48->data;
    idx = self->id;
    hit = -1;
    side = (idx < 2) ? 0 : 1;
    if (idx >= 1 && idx <= 2) {
        if (!(self->lastSeg->nrm.y > -0.5)) {
            fa = self->lastSeg->p0.x - body->pos->x;
            hit = fa / 100.0;
            if (hit < 0) {
                hit = 0;
            }
            if (hit > 4) {
                hit = 4;
            }
            fn_1_77D4(side, 10);
            if (body->pos->x < 0.0f) {
                fn_1_C10(0x916, body->pos);
            } else {
                fn_1_C10(0x917, body->pos);
            }
        }
    } else {
        if (self->lastSeg->nrm.y > 0.5) {
            fa = (self->lastSeg->p0.x + self->lastSeg->p1.x) / 2 - body->pos->x;
            fb = (self->lastSeg->p0.y + self->lastSeg->p1.y) / 2 - body->pos->y;
            if (sqrtf(fa * fa + fb * fb) < 300.0) {
                if (fn_1_3704(self, body) != 0) {
                    return 1;
                }
            }
        }
        if ((idx != 0 || !(self->lastSeg->nrm.x < 0.5)) && (idx != 3 || !(self->lastSeg->nrm.x > -0.5))) {
            fa = self->lastSeg->p0.y;
            if (fa > self->lastSeg->p1.y) {
                fa = self->lastSeg->p1.y;
            }
            fa = body->pos->y - fa;
            hit = fa / 100.0;
            if (hit < 0) {
                hit = 0;
            }
            if (hit >= 2) {
                hit = -1;
            } else {
                hit = hit + 5;
                fn_1_77D4(side, 11);
                if (body->pos->x < 0.0f) {
                    fn_1_C10(0x916, body->pos);
                } else {
                    fn_1_C10(0x917, body->pos);
                }
            }
        }
    }
    if (hit >= 0) {
        blk = &st->block[hit + side * 7];
        if (blk->state == 0) {
            blk->state++;
            if (hit < 5) {
                fn_1_5680(&blk->pos);
            }
        }
    }
    return 0;
}

// NONMATCHING: register allocation only (st/base/mtn saved registers swapped)
static void fn_1_4D28(OMOBJ *obj)
{
    M574Stage *st;
    M574Elem *k;
    M574Circle *circle;
    HU3DMODELID id;
    HU3DMODELID base;
    HU3DMOTID mtn;
    s32 i;
    s32 j;

    st = obj->data;
    for (i = 0; i < 2; i++) {
        k = &st->kuppa[i];
        if (i == 0) {
            base = Hu3DModelCreateData(0x81001A);
            id = base;
            for (j = 0; j < 3; j++) {
                mtn = Hu3DJointMotionData(id, lbl_1_data_480[j]);
                obj->mtnId[j] = mtn;
            }
        } else {
            id = Hu3DModelLink(base);
        }
        obj->mdlId[i + 31] = id;
        Hu3DMotionSet(id, obj->mtnId[0]);
        Hu3DModelAttrSet(id, 0x40000001);
        Hu3DModelLayerSet(id, 4);
        Hu3DModelShadowSet(id);
        k->state = 0;
        k->pos = lbl_1_data_48C[i];
        k->scale.x = k->scale.y = k->scale.z = 1.0f;
        circle = &k->circle;
        circle->flags = 1;
        circle->kind = 2;
        circle->id = i;
        circle->type = 0;
        circle->unk10 = (s32)obj;
        circle->unk14 = 0;
        circle->callback = (M574HitFunc)fn_1_5628;
        circle->pos = &k->pos;
        circle->radius = 40.0f;
        fn_1_8B48(circle);
    }
}

// ORIGINAL QUIRK: returns (not breaks) after a hit, so the second kuppa is skipped that frame
static void fn_1_4EE8(OMOBJ *obj)
{
    M574Stage *st;
    M574Elem *k;
    M574Slot *slot;
    Vec *home;
    HU3DMODELID id;
    f32 ang;
    f64 d1;
    f64 d2;
    s32 i;

    st = obj->data;
    for (i = 0; i < 2; i++) {
        k = &st->kuppa[i];
        id = obj->mdlId[i + 31];
        home = &lbl_1_data_48C[i];
        ang = 0.0f;
        switch (k->state) {
        case 0:
            k->state++;
            k->pos.x = k->pos.x + 150.0 * (0.000030517578125 * (f32)(RAND16() - 0x8000));
            k->unk34 = 0.0f;
            Hu3DMotionSet(id, obj->mtnId[0]);
        case 1:
            if (MgSeqModeGet() != 5) {
                break;
            }
            k->state++;
            if ((s32)(frand() & 1) != 0) {
                d1 = -1.0;
            } else {
                d1 = 1.0;
            }
            k->unk34 = d1;
            Hu3DMotionShiftSet(id, obj->mtnId[1], 0.0f, 12.0f, 0x40000001);
        case 2:
            if (MgSeqModeGet() != 5) {
                k->state = 8;
                k->unk34 = 0.0f;
                Hu3DMotionShiftSet(id, obj->mtnId[0], 0.0f, 12.0f, 0x40000001);
            } else if (k->unk34 < 0.0f) {
                if (k->pos.x > home->x - 180.0) {
                    ang = 270.0f;
                } else {
                    k->unk34 = 1.0f;
                }
            } else if (k->pos.x < 180.0 + home->x) {
                ang = 90.0f;
            } else {
                k->unk34 = -1.0f;
            }
            break;
        case 3:
            k->vel.y = k->vel.y - 1.666666753590107;
            if (!((k->pos.y + k->vel.y) > home->y)) {
                k->pos.y = home->y;
                k->vel.y = 0.0f;
                if (!fn_1_445C(obj, i)) {
                    k->state++;
                    k->timer = 0;
                    Hu3DMotionShiftSet(id, obj->mtnId[0], 0.0f, 30.0f, 0x40000001);
                }
            }
            break;
        case 4:
            if (!(++k->timer < 30.0)) {
                k->state = 2;
                if ((s32)(frand() & 1) != 0) {
                    d2 = -1.0;
                } else {
                    d2 = 1.0;
                }
                k->unk34 = d2;
                Hu3DMotionShiftSet(id, obj->mtnId[1], 0.0f, 12.0f, 0x40000001);
            }
            break;
        case 5:
            if ((k->scale.y = k->scale.y - 0.2) > 0.4) {
                break;
            }
            k->scale.y = 0.4f;
            k->state++;
        case 6:
            if (fn_1_445C(obj, i)) {
                break;
            }
            k->state++;
        case 7:
            if ((k->scale.y += 0.1) < 1.0) {
                break;
            }
            k->scale.y = 1.0f;
            k->state = 4;
            k->timer = 0;
            Hu3DMotionShiftSet(id, obj->mtnId[0], 0.0f, 30.0f, 0x40000001);
            break;
        case 8:
            break;
        }
        if ((k->state == 2 || k->state == 4) && k->hit != 0) {
            k->timer = 0;
            k->unk34 = 0.0f;
            fn_1_43E8(obj, i);
            Hu3DMotionShiftSet(id, obj->mtnId[2], 0.0f, 12.0f, 0x40000001);
            if (k->hit == 1) {
                k->state = 5;
                fn_1_77D4(i, 7);
                if (k->pos.x < 0.0f) {
                    fn_1_C10(0x92B, &k->pos);
                    return;
                }
                fn_1_C10(0x92C, &k->pos);
                return;
            }
            k->state = 3;
            k->vel.y = 13.333334f;
            fn_1_77D4(i, 8);
            if (k->pos.x < 0.0f) {
                fn_1_C10(0x91A, &k->pos);
                return;
            }
            fn_1_C10(0x91B, &k->pos);
            return;
        }
        k->hit = 0;
        k->rot.y = fn_1_CC8(k->rot.y, ang, 0.05f);
        k->vel.x = k->vel.x + 0.05 * (0.01666666753590107 * (150.0 * k->unk34) - k->vel.x);
        PSVECAdd(&k->pos, &k->vel, &k->pos);
        Hu3DModelPosSet(id, k->pos.x, k->pos.y - 20.0, k->pos.z);
        Hu3DModelRotSetV(id, &k->rot);
        Hu3DModelScaleSetV(id, &k->scale);
    }
}

static s32 fn_1_5628(M574Circle *self)
{
    OMOBJ *obj;
    M574Elem *k;
    s32 idx;
    M574Stage *st;

    idx = self->id;
    obj = lbl_1_bss_48;
    st = obj->data;
    k = &st->kuppa[idx];
    k->hit = 1;
    return 0;
}

// NONMATCHING: float register allocation of the inlined fabsf only
static void fn_1_5680(Vec *pos)
{
    M574Stage *st;
    M574Elem *k;
    OMOBJ *obj;
    s32 i;

    obj = lbl_1_bss_48;
    st = obj->data;
    for (i = 0; i < 2; i++) {
        k = &st->kuppa[i];
        if (fabsf(k->pos.x - pos->x) < 50.0) {
            k->hit = 2;
        }
    }
}

static void fn_1_5750(OMOBJ *obj)
{
    M574Stage *st;
    M574Elem *bomb;
    M574Circle *circle;
    HSFOBJECT *object;
    HU3DMODELID id;

    st = obj->data;
    bomb = &st->bomb;
    id = Hu3DModelCreateData(0x810005);
    obj->mdlId[8] = id;
    Hu3DModelAttrSet(id, 0x40000001);
    Hu3DMotionStartEndSet(id, 0.0f, 60.0f);
    Hu3DModelLayerSet(id, 4);
    fn_1_23E8(obj, id, 0);
    fn_1_2478(obj, &bomb->pos, 0);
    circle = &bomb->circle;
    circle->flags = 1;
    circle->kind = 1;
    circle->id = 100;
    circle->type = 0;
    circle->unk10 = (s32)obj;
    circle->unk14 = 0;
    circle->callback = (M574HitFunc)fn_1_5D64;
    circle->pos = &bomb->pos;
    circle->radius = 200.0f;
    fn_1_8B48(circle);
    bomb->state = 0;
    bomb->hit = 0;
    bomb->vel.x = bomb->vel.y = bomb->vel.z = 0.0f;
    object = Hu3DModelObjPtrGet(id, lbl_1_data_4A4);
    bomb->link.obj = object;
    if (object != NULL) {
        bomb->scale.x = object->mesh.base.pos.x;
        bomb->scale.y = object->mesh.base.pos.y;
        bomb->scale.z = object->mesh.base.pos.z;
    }
}

static void fn_1_5934(OMOBJ *obj)
{
    M574Stage *st;
    M574Elem *bomb;
    HSFOBJECT *object;
    HU3DMODELID id;

    st = obj->data;
    bomb = &st->bomb;
    id = obj->mdlId[8];
    switch (bomb->state) {
    case 0:
        if (!(bomb->hit != 0 && MgSeqModeGet() == 5)) {
            break;
        }
        bomb->state++;
        bomb->timer = 0;
        fn_1_77D4(bomb->unkC, 6);
        HuAudFXPlay(0x91C);
        HuAudFXPlay(0x91E);
        st->scrollTarget--;
        fn_1_63B0(&lbl_1_data_4B0[0], &lbl_1_data_4C8[0], st->scrollTarget);
        fn_1_63B0(&lbl_1_data_4B0[1], &lbl_1_data_4C8[1], st->scrollTarget);
    case 1:
        if (st->scrollTarget > 0) {
            if (++bomb->timer >= 4) {
                bomb->state--;
                bomb->timer = 0;
            }
            break;
        }
        bomb->state++;
        bomb->timer = 0;
    case 2:
        if (++bomb->timer < 60.0) {
            break;
        }
        fn_1_2514(obj, bomb->unkC, 5);
        bomb->state++;
        bomb->timer = 0;
    case 3:
        if (++bomb->timer < 60.0) {
            break;
        }
        bomb->state = 0;
        bomb->timer = 0;
        st->scrollTarget = 5;
        break;
    }
    if (Hu3DMotionEndCheck(id) != 0) {
        Hu3DModelAttrSet(id, 0x40000001);
        Hu3DMotionStartEndSet(id, 0.0f, 60.0f);
        Hu3DMotionTimeSet(id, 0.0f);
    }
    bomb->hit = 0;
    PSVECScale(&bomb->vel, &bomb->vel, 0.2f);
    object = bomb->link.obj;
    if (object != NULL) {
        object->mesh.base.pos.x = bomb->scale.x + bomb->vel.x;
        object->mesh.base.pos.y = bomb->scale.y + bomb->vel.y;
    }
}

static s32 fn_1_5D64(M574Circle *self, M574Collider *body)
{
    OMOBJ *obj;
    M574Elem *bomb;
    HU3DMODELID id;
    M574Stage *st;
    s32 side;

    obj = lbl_1_bss_48;
    st = obj->data;
    bomb = &st->bomb;
    id = obj->mdlId[8];
    if (bomb->state == 0) {
        bomb->hit = 1;
        if (body->pos->x < 0.0f) {
            side = 0;
        } else {
            side = 1;
        }
        bomb->unkC = side;
        Hu3DModelAttrReset(id, 0x40000001);
        Hu3DMotionStartEndSet(id, 60.0f, Hu3DMotionMaxTimeGet(id));
        Hu3DMotionTimeSet(id, 60.0f);
        PSVECNormalize(body->vel, &bomb->vel);
        PSVECScale(&bomb->vel, &bomb->vel, 50.0f);
    }
    return 0;
}

static void fn_1_5E5C(OMOBJ *obj)
{
    M574Stage *st;
    HU3DMODELID id;

    st = obj->data;
    id = obj->mdlId[8];
    st->scrollId = Hu3DTexScrollCreate(id, lbl_1_data_504);
    st->scrollTarget = 5;
    st->scrollPos = 5.0f;
}

// NONMATCHING: float register allocation only (inlined fmodf temporaries use different registers)
static void fn_1_5ECC(OMOBJ *obj)
{
    M574Stage *st;
    f32 v;
    f32 frac;
    s32 n;

    st = obj->data;
    v = fmodf((f32)st->scrollTarget - st->scrollPos, 10.0f);
    if (v < 0.0) {
        v += 10.0;
    }
    if (v > 5.0) {
        v -= 10.0;
    }
    v = fmodf((f32)(st->scrollPos + 0.1 * v), 10.0f);
    if (v < 0.0) {
        v += 10.0;
    }
    st->scrollPos = v;
    n = 0.5 + v;
    frac = 0.125 * (v - (f32)n);
    if (n > 9) {
        n = 0;
    }
    if (n < 0) {
        n = 0;
    }
    Hu3DTexScrollPosSet(st->scrollId, lbl_1_data_510[n][0], frac + lbl_1_data_510[n][1], 0.0f);
}

// NONMATCHING: register allocation only (id/data saved registers swapped)
static void fn_1_6168(OMOBJ *obj)
{
    HU3DPARTICLEDATA *data;
    M574Stage *st;
    HU3DPARTICLE *particle;
    ANIMDATA *anim;
    HU3DMODELID id;
    s32 i;
    s32 j;

    st = obj->data;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x810020, HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 5; i++) {
        id = Hu3DParticleCreate(anim, 8);
        st->particle[i] = id;
        particle = Hu3DData[id].hookData;
        Hu3DParticleBlendModeSet(id, 0);
        Hu3DParticleHookSet(id, fn_1_62A0);
        Hu3DModelLayerSet(id, 7);
        Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
        Hu3DParticleAnimModeSet(id, 4 - i);
        data = particle->data;
        for (j = 0; j < particle->maxCnt; j++, data++) {
            data->time = -1;
            data->scale = 0.0f;
        }
    }
}

static void fn_1_629C(OMOBJ *obj) { }

static void fn_1_62A0(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
        case 0:
            data->time++;
            data->scale = 200.0f;
            data->color.a = 0xB4;
        case 1:
            data->scale -= 10.0f;
            data->color.a -= 4;
            if (data->scale <= 0.0f || data->color.a > 0xF0) {
                data->time = -1;
                data->scale = 0.0f;
            } else {
                PSVECAdd(&data->pos, &data->accel, &data->pos);
            }
            break;
        }
    }
}

static void fn_1_63B0(Vec *pos, Vec *accel, s32 idx)
{
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    M574Stage *st;
    s32 i;

    st = lbl_1_bss_48->data;
    particle = Hu3DData[st->particle[4 - idx]].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            data->accel = *accel;
            return;
        }
    }
}

void fn_1_6478(s32 side, f32 amount)
{
    M574Stage *st;
    M574Door *door;
    f32 target;

    st = lbl_1_bss_48->data;
    door = &st->door[side];
    if (amount - door->unk0 > 0.2) {
        HuAudFXPlay(lbl_1_data_560[side]);
    }
    door->unk0 = amount;
    target = 60.0 * amount;
    if (side & 1) {
        target = -target;
    }
    door->target = target + lbl_1_data_280[side];
}

f32 fn_1_6568(s32 side)
{
    M574Stage *st;
    M574Door *door;
    f32 ratio;

    st = lbl_1_bss_48->data;
    door = &st->door[side];
    if (side & 1) {
        ratio = lbl_1_data_280[side] - door->angle;
    } else {
        ratio = door->angle - lbl_1_data_280[side];
    }
    ratio = ratio / 60.0;
    if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    return ratio;
}
