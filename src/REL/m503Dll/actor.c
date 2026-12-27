#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "math.h"
#include "humath.h"
#include "string.h"

#include "REL/m503Dll.h"

void fn_1_D83C(OMOBJ *obj);
void fn_1_D84C(OMOBJ *obj);
s32 fn_1_D9C4(M503_ACTOR *a, M503_ACTOR *b);
s32 fn_1_DC6C(M503_ACTOR *a, M503_ACTOR *b);

static OMOBJ *lbl_1_bss_D0;

void fn_1_D7B0(HUPROCESS *volatile process)
{
    OMOBJ *obj;
    void *data;

    obj = omAddObjEx(process, 0x46, 0, 0, -1, fn_1_D83C);
    lbl_1_bss_D0 = obj;
    data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M503_ACTOR_WORK), HU_MEMNUM_OVL);
    obj->data = data;
    memset(data, 0, sizeof(M503_ACTOR_WORK));
}

void fn_1_D838(void)
{
}

void fn_1_D83C(OMOBJ *obj)
{
    obj->objFunc = fn_1_D84C;
}

// NONMATCHING: same logic as the original (structdiff STRUCT OK); only the register assignment of i/b2 differs
void fn_1_D84C(OMOBJ *obj)
{
    M503_ACTOR *a2;
    int i;
    int j;
    M503_ACTOR *b2;
    M503_ACTOR_WORK *work = obj->data;
    M503_ACTOR *actorA;
    M503_ACTOR *actorB;

    for (i = 0; i < 0x28; i++) {
        actorA = work->moving[i];
        if (actorA != NULL) {
            a2 = actorA;
            if ((a2->flags & 1) != 0 && a2->disabled == 0) {
                for (j = i + 1; j < 0x28; j++) {
                    actorB = work->moving[j];
                    if (actorB != NULL) {
                        b2 = actorB;
                        if ((b2->flags & 1) != 0 && b2->disabled == 0) {
                            fn_1_D9C4(actorA, actorB);
                        }
                    }
                }
                for (j = 0; j < 8; j++) {
                    actorB = work->fixed[j];
                    if (actorB != NULL) {
                        b2 = actorB;
                        if ((b2->flags & 1) != 0) {
                            if (b2->disabled != 0) {
                                (void)b2->disabled;
                            } else {
                                fn_1_DC6C(actorA, actorB);
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 0x28; i++) {
        actorA = work->moving[i];
        if (actorA != NULL) {
            a2 = actorA;
            if (a2->callback != NULL) {
                a2->callback(a2->cbArg);
            }
        }
    }
}

s32 fn_1_D9C4(M503_ACTOR *a, M503_ACTOR *b)
{
    HuVecF *posA = a->pos;
    HuVecF *posB = b->pos;
    float dx = posA->x - posB->x;
    float dz = posA->z - posB->z;
    float dist = HuMagPoint2D(dx, dz);
    float sumR = a->radius + b->radius;
    HuVecF mid;

    if (sumR > dist) {
        if (dist == 0.0) {
            dx = 0.0f;
            dz = -1.0f;
        } else {
            dx /= dist;
            dz /= dist;
        }
        mid.x = posA->x + (0.5 * (posB->x - posA->x));
        mid.z = posA->z + (0.5 * (posB->z - posA->z));
        dist = 0.5 * sumR;
        posA->x = mid.x + (dx * dist);
        posA->z = mid.z + (dz * dist);
        posB->x = mid.x - (dx * dist);
        posB->z = mid.z - (dz * dist);
        return 1;
    }
    return 0;
}

s32 fn_1_DC6C(M503_ACTOR *a, M503_ACTOR *b)
{
    float dx = a->pos->x - b->pos->x;
    float dz = a->pos->z - b->pos->z;
    float ang;
    float dist = HuMagPoint2D(dx, dz);
    float sumR = a->radius + b->radius;

    if ((b->inside != 0 && dist > sumR) || (b->inside == 0 && dist < sumR)) {
        ang = HuAtan(dx, dz);
        a->pos->x = b->pos->x + (sumR * HuSin(ang));
        a->pos->z = b->pos->z + (sumR * HuCos(ang));
        return 1;
    }
    return 0;
}

s32 fn_1_DF30(M503_ACTOR *actor)
{
    OMOBJ *obj = lbl_1_bss_D0;
    M503_ACTOR_WORK *work = obj->data;
    M503_ACTOR **slot = work->moving;
    int i;

    for (i = 0; i < 0x28; i++, slot++) {
        if (*slot == NULL) {
            *slot = actor;
            return i;
        }
    }
    return -1;
}

s32 fn_1_DFA8(M503_ACTOR *actor)
{
    OMOBJ *obj = lbl_1_bss_D0;
    M503_ACTOR_WORK *work = obj->data;
    M503_ACTOR **slot = work->fixed;
    int i;

    for (i = 0; i < 8; i++, slot++) {
        if (*slot == NULL) {
            *slot = actor;
            return i + 0x28;
        }
    }
    return -1;
}

void fn_1_E020(s32 id)
{
    OMOBJ *obj = lbl_1_bss_D0;
    M503_ACTOR_WORK *work = obj->data;

    if (id >= 0) {
        if (id < 0x28) {
            work->moving[id] = NULL;
        }
        // ORIGINAL BUG: for id < 0x28 this indexes fixed[] negatively (lands on moving[id], so harmless)
        id -= 0x28;
        if (id < 8) {
            work->fixed[id] = NULL;
        }
    }
}
