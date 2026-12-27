#include "REL/m502dll.h"
#include "game/hu3d.h"
#include "string.h"
#include "humath.h"
#include "math.h"

void fn_1_1830(M502Camera *camera, s32 arg1, s32 arg2);
void fn_1_1990(M502Camera *camera, s32 cameraMask);
void fn_1_1A60(M502Camera *camera);
void fn_1_1A90(M502Camera *camera);
void fn_1_1B40(Vec *dst, float t, Vec *a, Vec *b);
void fn_1_1CB4(M502Camera *camera, Vec *pos, Vec *up, Vec *target);
void fn_1_1D60(M502Camera *camera, Vec *pos, Vec *up, Vec *target, float *follow);
void fn_1_1DB4(M502Camera *camera, Vec *pos, Vec *up, Vec *target);
void fn_1_1E00(M502Camera *camera, Vec *pos, Vec *up, Vec *target);
void fn_1_1E5C(M502Camera *camera, float t);
s32 fn_1_1E64(M502Camera *camera, float speed, Vec *up);
void fn_1_21B4(void);

s32 lbl_1_data_B60[8] = { 1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80 };

void fn_1_1830(M502Camera *camera, s32 arg1, s32 arg2)
{
    memset(camera, 0, sizeof(M502Camera));
    camera->unk00 = arg2;
    camera->mask1 = lbl_1_data_B60[arg1];
    camera->mask2 = lbl_1_data_B60[arg1 + 4];
    fn_1_1990(camera, camera->mask1);
    fn_1_1990(camera, camera->mask2);
    {
        Vec up = { 0.0f, 1.0f, 0.0f };
        Vec *p = &up;
        camera->up = *p;
    }
    {
        Vec posGoal = { 0.0f, 0.0f, 2000.0f };
        Vec *p = &posGoal;
        camera->posGoal = *p;
    }
    {
        Vec pos = { 0.0f, 0.0f, 500.0f };
        Vec *p = &pos;
        camera->pos = *p;
    }
    camera->follow = 0.1f;
}

void fn_1_1990(M502Camera *camera, s32 cameraMask)
{
    Hu3DCameraCreate(cameraMask);
    Hu3DCameraViewportSet(cameraMask, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(cameraMask, 20.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraScissorSet(cameraMask, 0, 0, 640, 480);
}

void fn_1_1A60(M502Camera *camera)
{
    memset(camera, 0, sizeof(M502Camera));
}

void fn_1_1A90(M502Camera *camera)
{
    Vec posDelta;
    Vec targetDelta;

    PSVECSubtract(&camera->posGoal, &camera->pos, &posDelta);
    PSVECSubtract(&camera->targetGoal, &camera->target, &targetDelta);
    PSVECScale(&posDelta, &posDelta, camera->follow);
    PSVECScale(&targetDelta, &targetDelta, camera->follow);
    PSVECAdd(&camera->pos, &posDelta, &camera->pos);
    PSVECAdd(&camera->target, &targetDelta, &camera->target);
    Hu3DCameraPosSetV(camera->mask1, &camera->pos, &camera->up, &camera->target);
    Hu3DCameraPosSetV(camera->mask2, &camera->pos, &camera->up, &camera->target);
}

void fn_1_1B40(Vec *dst, float t, Vec *a, Vec *b)
{
    Vec result;
    float s;

    if (1.0f < t) {
        t = 1.0f;
    }
    s = HuSin(90.0f * t) * HuSin(90.0f * t);
    result.x = a->x + s * (b->x - a->x);
    result.y = a->y + s * (b->y - a->y);
    result.z = a->z + s * (b->z - a->z);
    *dst = result;
}

void fn_1_1CB4(M502Camera *camera, Vec *pos, Vec *up, Vec *target)
{
    camera->up = *up;
    camera->posStart = *pos;
    camera->pos = camera->posStart;
    camera->posGoal = camera->pos;
    camera->targetStart = *target;
    camera->target = camera->targetStart;
    camera->targetGoal = camera->target;
}

void fn_1_1D60(M502Camera *camera, Vec *pos, Vec *up, Vec *target, float *follow)
{
    camera->up = *up;
    camera->posGoal = *pos;
    camera->targetGoal = *target;
    camera->follow = *follow;
}

void fn_1_1DB4(M502Camera *camera, Vec *pos, Vec *up, Vec *target)
{
    camera->up = *up;
    camera->posStart = *pos;
    camera->targetStart = *target;
}

void fn_1_1E00(M502Camera *camera, Vec *pos, Vec *up, Vec *target)
{
    camera->up = *up;
    camera->posEnd = *pos;
    camera->targetEnd = *target;
    camera->t = 0.0f;
}

void fn_1_1E5C(M502Camera *camera, float t)
{
    camera->t = t;
}

s32 fn_1_1E64(M502Camera *camera, float speed, Vec *up)
{
    Vec pos2;
    Vec target2;
    Vec pos;
    Vec target;
    float s1;
    float s2;
    float t1;
    float t2;

    camera->t += 1.0f / speed;
    t1 = camera->t;
    if (1.0f < t1) {
        t1 = 1.0f;
    }
    s1 = HuSin(90.0f * t1) * HuSin(90.0f * t1);
    pos.x = camera->posStart.x + s1 * (camera->posEnd.x - camera->posStart.x);
    pos.y = camera->posStart.y + s1 * (camera->posEnd.y - camera->posStart.y);
    pos.z = camera->posStart.z + s1 * (camera->posEnd.z - camera->posStart.z);
    pos2 = pos;
    t2 = camera->t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    s2 = HuSin(90.0f * t2) * HuSin(90.0f * t2);
    target.x = camera->targetStart.x + s2 * (camera->targetEnd.x - camera->targetStart.x);
    target.y = camera->targetStart.y + s2 * (camera->targetEnd.y - camera->targetStart.y);
    target.z = camera->targetStart.z + s2 * (camera->targetEnd.z - camera->targetStart.z);
    target2 = target;
    camera->up = *up;
    camera->pos = pos2;
    camera->posGoal = camera->pos;
    camera->target = target2;
    camera->targetGoal = camera->target;
    if (1.0f <= camera->t) {
        return 1;
    }
    return 0;
}

void fn_1_21B4(void)
{
}
