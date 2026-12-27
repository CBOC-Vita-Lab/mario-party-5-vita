#include "game/audio.h"
#include "game/data.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "math.h"
#include "string.h"

#include "REL/m574Dll.h"

// TODO(shared header): other m574Dll units
void fn_1_1F9C(s32 arg0);
void fn_1_77D4(s32 arg0, s32 arg1);
void fn_1_8AD0(M574Collider *col);

// One thrown ball (0x6C bytes, 0x50 of them live in the OMOBJ data)
typedef struct M574Ball_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 highFlag;
    /* 0x10 */ s32 inside;
    /* 0x14 */ s16 modelId;
    /* 0x18 */ Vec pos;
    /* 0x24 */ Vec vel;
    /* 0x30 */ char pad30[0xC];
    /* 0x3C */ M574Collider col;
} M574Ball;

void fn_1_66F4(OMOBJ *obj);
void fn_1_6730(OMOBJ *obj);
void fn_1_6758(OMOBJ *obj);
void fn_1_686C(OMOBJ *obj);
s32 fn_1_6B38(M574Ball *ball);
void fn_1_6BD4(M574Ball *ball);
void fn_1_6C2C(Vec *pos, Vec *vel);
s32 fn_1_6CC8(s32 side);
s32 fn_1_6D7C(s32 side, Vec *pos, f32 angle, f32 range, f32 dist);
M574Collider *fn_1_70B0(s32 idx, Vec *pos, Vec *vel);

static OMOBJ *lbl_1_bss_50;

void fn_1_6650(HUPROCESS *process)
{
    OMOBJ *obj;
    void *data;

    obj = omAddObjEx(process, 0x1E, 0x50, 0, -1, fn_1_66F4);
    lbl_1_bss_50 = obj;
    obj->stat |= 0x100;
    data = HuMemDirectMallocNum(HEAP_HEAP, 0x21C0, 0x10000000);
    obj->data = data;
    memset(data, 0, 0x21C0);
    obj->work[0] = 0;
}

void fn_1_66F0(void)
{
}

void fn_1_66F4(OMOBJ *obj)
{
    fn_1_6758(obj);
    obj->objFunc = fn_1_6730;
}

void fn_1_6730(OMOBJ *obj)
{
    fn_1_686C(obj);
}

// NONMATCHING: register allocation only (baseModel/base swap r26/r27)
void fn_1_6758(OMOBJ *obj)
{
    s16 baseModel;
    M574Ball *base;
    s16 model;
    s32 i;
    M574Ball *ball;
    M574Collider *col;

    base = obj->data;
    for (i = 0; i < 0x50; i++) {
        ball = &base[i];
        if (i == 0) {
            baseModel = Hu3DModelCreate(HuDataSelHeapReadNum(0x810007, 0x10000000, HEAP_MODEL));
            model = baseModel;
        } else {
            model = Hu3DModelLink(baseModel);
        }
        ball->modelId = model;
        Hu3DModelLayerSet(model, 4);
        Hu3DModelAttrSet(model, 1);
        col = &ball->col;
        col->flags = 0;
        col->unk4 = 0;
        col->id = i;
        col->type = 0;
        col->user = ball;
        col->callback = (void (*)(void *))fn_1_6BD4;
        col->pos = &ball->pos;
        col->vel = &ball->vel;
        col->prev = ball->pos;
        col->radius = 40.0f;
        fn_1_8AD0(col);
    }
}

void fn_1_686C(OMOBJ *obj)
{
    M574Ball *base;
    s32 inside;
    s16 model;
    s32 i;
    M574Ball *ball;
    s32 side;
    s32 side2;

    base = obj->data;
    for (i = 0; i < 0x50; i++) {
        ball = &base[i];
        model = ball->modelId;
        switch (ball->state) {
            case 0:
                break;
            case 1:
                ball->state++;
                ball->unk8 = 0;
                Hu3DModelAttrReset(model, 1);
                HuAudFXPlay(0x915);
                // fallthrough
            case 2:
                ball->vel.z = ball->vel.z - 20.0;
                if (ball->pos.z + ball->vel.z <= 0.0f) {
                    ball->state++;
                    ball->pos.z = 0.0f;
                    ball->vel.z = 0.0f;
                    ball->col.flags |= 1;
                }
                // fallthrough
            case 3:
                if ((ball->col.flags & 2) == 0) {
                    if (ball->highFlag != 0) {
                        if (ball->pos.y < 1550.0) {
                            ball->highFlag = 0;
                        }
                    } else if (ball->pos.y > 1600.0) {
                        ball->highFlag = 1;
                        if (ball->pos.x < 0.0f) {
                            side = 0;
                        } else {
                            side = 1;
                        }
                        fn_1_77D4(side, 12);
                    }
                    ball->vel.x *= 0.98;
                    ball->vel.y -= 1.666666753590107;
                    if (ball->vel.y < 0.0f && ball->pos.y < -200.0) {
                        if (ball->pos.x < 0.0f) {
                            side2 = 0;
                        } else {
                            side2 = 1;
                        }
                        fn_1_1F9C(side2);
                        ball->state = 0;
                        ball->col.flags = 0;
                        Hu3DModelAttrSet(model, 1);
                        if (ball->vel.x < 0.0f) {
                            HuAudFXPlay(0x92D);
                        } else {
                            HuAudFXPlay(0x92E);
                        }
                    }
                }
                break;
        }
        if (ball->state != 0) {
            PSVECAdd(&ball->pos, &ball->vel, &ball->pos);
            inside = fn_1_6B38(ball);
            if (ball->inside != inside) {
                ball->inside = inside;
                HuAudFXPlay(0x91D);
            }
        }
    }
}

s32 fn_1_6B38(M574Ball *ball)
{
    Vec *p = &ball->pos;

    if (p->x < -170.0) {
        return 0;
    }
    if (p->x > 170.0) {
        return 0;
    }
    if (p->y < 598.0) {
        return 0;
    }
    if (p->y > 817.0) {
        return 0;
    }
    return 1;
}

void fn_1_6BD4(M574Ball *ball)
{
    s16 model = ball->modelId;

    Hu3DModelPosSetV(model, &ball->pos);
    ball->col.prev = ball->pos;
}

void fn_1_6C2C(Vec *pos, Vec *vel)
{
    M574Ball *base = lbl_1_bss_50->data;
    M574Ball *ball;
    s32 i;

    for (i = 0; i < 0x50; i++) {
        ball = &base[i];
        if (ball->state == 0) {
            ball->state++;
            ball->pos = *pos;
            ball->vel = *vel;
            return;
        }
    }
}

s32 fn_1_6CC8(s32 side)
{
    M574Ball *base = lbl_1_bss_50->data;
    s32 count = 0;
    s32 i;
    M574Ball *ball;

    for (i = 0; i < 0x50; i++) {
        ball = &base[i];
        if (ball->state != 0) {
            if (side == 0) {
                if (ball->pos.x < 0.0f) {
                    count++;
                }
            } else if (ball->pos.x >= 0.0f) {
                count++;
            }
        }
    }
    return count;
}

s32 fn_1_6D7C(s32 side, Vec *pos, f32 angle, f32 range, f32 dist)
{
    M574Ball *base = lbl_1_bss_50->data;
    M574Ball *ball;
    f32 best = 100000.0f;
    s32 found = -1;
    s32 i;
    f32 dx;
    f32 dy;
    f32 a;
    f32 mod;

    for (i = 0; i < 0x50; i++) {
        ball = &base[i];
        if (ball->state == 0) {
            continue;
        }
        if (side == 0) {
            if (ball->pos.x >= 0.0f) {
                continue;
            }
        } else if (ball->pos.x < 0.0f) {
            continue;
        }
        dx = ball->pos.x - pos->x;
        dy = ball->pos.y - pos->y;
        if (range < 180.0) {
            a = 180.0 * (atan2(dx, dy) / 3.141592653589793);
            mod = fmod(a - angle, 360.0);
            a = mod;
            if (a < 0.0f) {
                a += 360.0f;
            }
            if (a > range && a < 360.0f - range) {
                continue;
            }
        }
        a = sqrtf(dx * dx + dy * dy);
        if (a > dist) {
            continue;
        }
        if (a < best) {
            best = a;
            found = i;
        }
    }
    return found;
}

M574Collider *fn_1_70B0(s32 idx, Vec *pos, Vec *vel)
{
    M574Ball *base = lbl_1_bss_50->data;
    M574Ball *ball = &base[idx];

    if (pos != NULL) {
        *pos = ball->pos;
    }
    if (vel != NULL) {
        *vel = ball->vel;
    }
    return &ball->col;
}
