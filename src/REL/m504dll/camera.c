#define _MATH_H
#include "REL/m504dll.h"
#ifdef TARGET_PC
#include "port/play_options.h"
#define MUL_SHAKE *PortShake() // Settings > Screen Shake
#else
#define MUL_SHAKE
#endif

#include "game/hu3d.h"
#include "string.h"

extern double sin(double x);
extern int rand8(void);

u16 fn_1_C3E0(M504Com *com);
void fn_1_C4F4(M504Camera *cam, s32 camIdx, volatile s32 arg2);
void fn_1_C64C(M504Camera *cam, s32 camNo);
void fn_1_C71C(M504Camera *volatile cam);
void fn_1_C74C(M504Camera *cam);
void fn_1_C810(M504Camera *cam);
void fn_1_C99C(M504Camera *cam, u16 axis, s32 time, float amp, float decay, float speed);
void fn_1_C9C4(void);
void fn_1_C9C8(Vec *dst, float t, Vec *a, Vec *b);
void fn_1_CB3C(M504Camera *cam, Vec *pos, Vec *up, Vec *look);
void fn_1_CBE8(M504Camera *cam, Vec *pos, Vec *up, Vec *look, float *rate);
void fn_1_CC3C(M504Camera *cam, Vec *pos, Vec *up, Vec *look);
void fn_1_CC88(M504Camera *cam, Vec *pos, Vec *up, Vec *look);
void fn_1_CCE4(M504Camera *cam, float t);
s32 fn_1_CCEC(M504Camera *cam, volatile float speed, Vec *up);

s32 lbl_1_data_45E0[4] = { 1, 2, 4, 8 };

u16 fn_1_C3E0(M504Com *com)
{
    u16 r = 0;

    switch (com->level) {
        case 0:
            r = rand8() % 3;
            break;
        case 1:
            r = rand8() % 5;
            break;
        case 2:
            r = rand8() % 20 + 30;
            break;
        case 3:
            r = rand8() % 20 + 30;
            break;
    }
    return r;
}

void fn_1_C4F4(M504Camera *cam, s32 camIdx, volatile s32 arg2)
{
    memset(cam, 0, sizeof(M504Camera));
    cam->unk0 = arg2;
    cam->camNo = lbl_1_data_45E0[camIdx];
    fn_1_C64C(cam, cam->camNo);
    {
        Vec up = { 0.0f, 0.0f, -1.0f };
        Vec *p = &up;
        cam->up = *p;
    }
    {
        Vec goal = { 0.0f, 2000.0f, 0.0f };
        Vec *p = &goal;
        cam->posGoal = *p;
    }
    {
        Vec pos = { 0.0f, 500.0f, 0.0f };
        Vec *p = &pos;
        cam->pos = *p;
    }
    cam->rate = 0.4f;
    if (camIdx != 0) {
        Hu3DCameraScissorSet(cam->camNo, 0, 0, 0, 0);
    }
}

void fn_1_C64C(M504Camera *cam, s32 camNo)
{
    Hu3DCameraCreate(camNo);
    Hu3DCameraViewportSet(camNo, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(camNo, 20.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraScissorSet(camNo, 0, 0, 640, 480);
}

void fn_1_C71C(M504Camera *volatile cam)
{
    memset(cam, 0, sizeof(M504Camera));
}

void fn_1_C74C(M504Camera *cam)
{
    Vec posDelta;
    Vec lookDelta;
    Vec posFin;
    Vec lookFin;

    PSVECSubtract(&cam->posGoal, &cam->pos, &posDelta);
    PSVECSubtract(&cam->lookGoal, &cam->look, &lookDelta);
    PSVECScale(&posDelta, &posDelta, cam->rate);
    PSVECScale(&lookDelta, &lookDelta, cam->rate);
    PSVECAdd(&cam->pos, &posDelta, &cam->pos);
    PSVECAdd(&cam->look, &lookDelta, &cam->look);
    fn_1_C810(cam);
    PSVECAdd(&cam->pos, &cam->posOfs, &posFin);
    PSVECAdd(&cam->look, &cam->lookOfs, &lookFin);
    Hu3DCameraPosSetV(cam->camNo, &posFin, &cam->up, &lookFin);
}

void fn_1_C810(M504Camera *cam)
{
    float shake;

    if (cam->shakeTime != 0) {
        shake = cam->shakeAmp * sin(3.141592653589793 * cam->shakePhase / 180.0) MUL_SHAKE;
        cam->shakePhase += cam->shakeSpeed;
        cam->shakeAmp *= cam->shakeDecay;
        if (cam->shakeAxis == 0 || cam->shakeAxis == 3) {
            cam->posOfs.x = shake;
            cam->lookOfs.x = shake;
        } else if (cam->shakeAxis == 1 || cam->shakeAxis == 3) {
            cam->posOfs.y = shake;
            cam->lookOfs.y = shake;
        } else if (cam->shakeAxis == 2 || cam->shakeAxis == 3) {
            cam->posOfs.z = shake;
            cam->lookOfs.z = shake;
        }
        if (--cam->shakeTime == 0) {
            {
                Vec zero = { 0.0f, 0.0f, 0.0f };
                Vec *p = &zero;
                cam->lookOfs = *p;
                cam->posOfs = cam->lookOfs;
            }
            cam->shakeAmp = cam->shakeDecay = cam->shakeSpeed = cam->shakePhase = 0.0f;
        }
    }
}

void fn_1_C99C(M504Camera *cam, u16 axis, s32 time, float amp, float decay, float speed)
{
    cam->shakeAxis = axis;
    cam->shakeTime = time;
    cam->shakeAmp = amp;
    cam->shakeDecay = decay;
    cam->shakeSpeed = speed;
    cam->shakePhase = 90.0f;
}

void fn_1_C9C4(void)
{
}

void fn_1_C9C8(Vec *dst, float t, Vec *a, Vec *b)
{
    Vec r;
    float w;

    if (1.0f < t) {
        t = 1.0f;
    }
    w = sin(3.141592653589793 * (90.0f * t) / 180.0) * sin(3.141592653589793 * (90.0f * t) / 180.0);
    r.x = a->x + w * (b->x - a->x);
    r.y = a->y + w * (b->y - a->y);
    r.z = a->z + w * (b->z - a->z);
    *dst = r;
}

void fn_1_CB3C(M504Camera *cam, Vec *pos, Vec *up, Vec *look)
{
    cam->up = *up;
    cam->pos0 = *pos;
    cam->pos = cam->pos0;
    cam->posGoal = cam->pos;
    cam->look0 = *look;
    cam->look = cam->look0;
    cam->lookGoal = cam->look;
}

void fn_1_CBE8(M504Camera *cam, Vec *pos, Vec *up, Vec *look, float *rate)
{
    cam->up = *up;
    cam->posGoal = *pos;
    cam->lookGoal = *look;
    cam->rate = *rate;
}

void fn_1_CC3C(M504Camera *cam, Vec *pos, Vec *up, Vec *look)
{
    cam->up = *up;
    cam->pos0 = *pos;
    cam->look0 = *look;
}

void fn_1_CC88(M504Camera *cam, Vec *pos, Vec *up, Vec *look)
{
    cam->up = *up;
    cam->pos1 = *pos;
    cam->look1 = *look;
    cam->t = 0.0f;
}

void fn_1_CCE4(M504Camera *cam, float t)
{
    cam->t = t;
}

s32 fn_1_CCEC(M504Camera *cam, volatile float speed, Vec *up)
{
    Vec a;
    Vec b;
    Vec r1;
    Vec r2;
    float w1;
    float w2;
    float t1;
    float t2;

    cam->t += 1.0f / speed;
    t1 = cam->t;
    if (1.0f < t1) {
        t1 = 1.0f;
    }
    w1 = sin(3.141592653589793 * (90.0f * t1) / 180.0) * sin(3.141592653589793 * (90.0f * t1) / 180.0);
    r1.x = cam->pos0.x + w1 * (cam->pos1.x - cam->pos0.x);
    r1.y = cam->pos0.y + w1 * (cam->pos1.y - cam->pos0.y);
    r1.z = cam->pos0.z + w1 * (cam->pos1.z - cam->pos0.z);
    a = r1;
    t2 = cam->t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    w2 = sin(3.141592653589793 * (90.0f * t2) / 180.0) * sin(3.141592653589793 * (90.0f * t2) / 180.0);
    r2.x = cam->look0.x + w2 * (cam->look1.x - cam->look0.x);
    r2.y = cam->look0.y + w2 * (cam->look1.y - cam->look0.y);
    r2.z = cam->look0.z + w2 * (cam->look1.z - cam->look0.z);
    b = r2;
    cam->up = *up;
    cam->pos = a;
    cam->posGoal = cam->pos;
    cam->look = b;
    cam->lookGoal = cam->look;
    if (1.0f <= cam->t) {
        return 1;
    }
    return 0;
}
