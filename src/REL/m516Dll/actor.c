#include "REL/m516Dll.h"

#include "game/data.h"
#include "game/memory.h"
#include "math.h"
#include "string.h"

typedef struct M516ActorMan_s {
    /* 0x00 */ M516Collider *player[4];
    /* 0x10 */ M516Collider *box[67];
} M516ActorMan; // size 0x11C

static void fn_1_814C(OMOBJ *obj);
static void fn_1_815C(OMOBJ *obj);
static s32 fn_1_8314(M516Collider *a, M516Collider *b);
static s32 fn_1_83FC(M516Collider *a, M516Collider *b, float xOfs);
static s32 fn_1_86E8(M516Collider *a, M516Collider *b);
static s32 fn_1_87DC(M516Collider *a, M516Collider *b, float xOfs);

static OMOBJ *lbl_1_bss_50;

void fn_1_80C0(HUPROCESS *proc)
{
    OMOBJ *obj;
    M516ActorMan *man;

    obj = omAddObjEx(proc, 40, 0, 0, -1, fn_1_814C);
    lbl_1_bss_50 = obj;
    man = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M516ActorMan), 0x10000000);
    obj->data = man;
    memset(man, 0, sizeof(M516ActorMan));
}

void fn_1_8148(void)
{
}

static void fn_1_814C(OMOBJ *obj)
{
    obj->objFunc = fn_1_815C;
}

static void fn_1_815C(OMOBJ *obj)
{
    M516ActorMan *man;
    M516Collider *a;
    M516Collider *b;
    M516Collider *pa;
    M516Collider *pb;
    s32 i;
    s32 j;

    man = obj->data;
    for (i = 0; i < 4; i++) {
        a = man->player[i];
        if (a != NULL && a->disabled == 0) {
            a->u.body.hitTop = 0;
            a->u.body.hitBottom = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        a = man->player[i];
        if (a != NULL) {
            pa = a;
            if ((pa->flags & 1) != 0 && pa->disabled == 0) {
                for (j = i + 1; j < 4; j++) {
                    b = man->player[j];
                    if (b != NULL) {
                        pb = b;
                        if ((pb->flags & 1) != 0 && pb->disabled == 0) {
                            fn_1_8314(a, b);
                        }
                    }
                }
                for (j = 0; j < 67; j++) {
                    b = man->box[j];
                    if (b != NULL) {
                        pb = b;
                        if ((pb->flags & 1) != 0 && pb->disabled == 0) {
                            fn_1_86E8(a, b);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        a = man->player[i];
        if (a != NULL) {
            pa = a;
            if (pa->update != NULL) {
                pa->update(pa->owner);
            }
        }
    }
}

static s32 fn_1_8314(M516Collider *a, M516Collider *b)
{
    if (fn_1_83FC(a, b, 0.0f) != 0) {
        return 1;
    }
    if (b->pos->x < -1000.0 && fn_1_83FC(a, b, 2200.0f) != 0) {
        return 1;
    }
    if (b->pos->x > 1000.0 && fn_1_83FC(a, b, -2200.0f) != 0) {
        return 1;
    }
    return 0;
}

static s32 fn_1_83FC(M516Collider *a, M516Collider *b, float xOfs)
{
    HuVecF bPos;
    HuVecF *aPos;
    float mid;
    float dir;
    s32 sign;

    aPos = a->pos;
    bPos.x = b->pos->x + xOfs;
    bPos.y = b->pos->y;
    bPos.z = b->pos->z;
    if (!((aPos->x - a->u.body.halfWidth) > (bPos.x + b->u.body.halfWidth))
        && !((aPos->x + a->u.body.halfWidth) < (bPos.x - b->u.body.halfWidth))
        && !(aPos->y > (bPos.y + b->u.body.height))
        && !((aPos->y + a->u.body.height) < bPos.y)) {
        mid = aPos->x + (0.5 * (bPos.x - aPos->x));
        if (aPos->x > bPos.x) {
            sign = 1;
        } else {
            sign = -1;
        }
        dir = sign;
        if (fabs(aPos->y - bPos.y) < (0.25 * (a->u.body.height + b->u.body.height))) {
            aPos->x = mid + (dir * a->u.body.halfWidth);
            b->pos->x = b->pos->x + ((mid - (dir * b->u.body.halfWidth)) - bPos.x);
        }
        if (fabs(aPos->x - bPos.x) < (0.5 * (a->u.body.halfWidth + b->u.body.halfWidth))) {
            if (a->vel->y < 0.0f && aPos->y > bPos.y) {
                a->u.body.hitTop = 1;
                a->hitId = (s32)b->owner; // PTR: pointer stored in an s32 (GC 32-bit); widen on Vita
                b->u.body.hitBottom = 1;
                b->hitId = (s32)a->owner;
            }
            if (b->vel->y < 0.0f && bPos.y > aPos->y) {
                b->u.body.hitTop = 1;
                b->hitId = (s32)a->owner;
                a->u.body.hitBottom = 1;
                a->hitId = (s32)b->owner;
            }
        }
        return 1;
    }
    return 0;
}

static s32 fn_1_86E8(M516Collider *a, M516Collider *b)
{
    if (fn_1_87DC(a, b, 0.0f) != 0) {
        return 1;
    }
    if (b->type == 2) {
        if (b->pos->x < -1000.0 && fn_1_87DC(a, b, 2200.0f) != 0) {
            return 1;
        }
        if (b->pos->x > 1000.0 && fn_1_87DC(a, b, -2200.0f) != 0) {
            return 1;
        }
    }
    return 0;
}

static s32 fn_1_87DC(M516Collider *a, M516Collider *b, float xOfs)
{
    HuVecF bPos;
    HuVecF *aPos;
    float halfW;

    aPos = a->pos;
    halfW = 0.7 * a->u.body.halfWidth;
    bPos.x = b->pos->x + xOfs;
    bPos.y = b->pos->y;
    bPos.z = b->pos->z;
    if (!(aPos->y >= (bPos.y + b->u.box.top)
          || (aPos->y + a->u.body.height) <= (bPos.y + b->u.box.bottom)
          || (aPos->x - halfW) >= (bPos.x + b->u.box.right)
          || (aPos->x + halfW) <= (bPos.x + b->u.box.left))) {
        if (a->vel->y < 0.0f && ((bPos.y + b->u.box.top) - aPos->y) < (50.0 - a->vel->y)) {
            aPos->y = bPos.y + b->u.box.top;
            return 1;
        }
        if (a->vel->y > 0.0f && ((aPos->y + a->u.body.height) - (bPos.y + b->u.box.bottom)) < (50.0 + a->vel->y)) {
            aPos->y = (bPos.y + b->u.box.bottom) - a->u.body.height;
            return 1;
        }
        if (aPos->x > bPos.x) {
            aPos->x = halfW + (bPos.x + b->u.box.right);
        } else {
            aPos->x = (bPos.x + b->u.box.left) - halfW;
        }
        return 1;
    }
    return 0;
}

static const HuVecF lbl_1_rodata_5B0 = { 0.0f, -1.0f, 0.0f };

s32 fn_1_89EC(HuVecF *pos, float halfWidth)
{
    M516Collider *p;
    M516Collider *q;
    OMOBJ *obj;
    M516ActorMan *man;
    M516Collider *b;
    M516Collider tmp;
    HuVecF vel;
    s32 i;
    float dist;
    float x;
    float y;
    float savedX;
    float savedY;
    s32 bestIdx;
    s32 bestId;
    s32 id;
    float bestDist;

    obj = lbl_1_bss_50;
    man = obj->data;
    vel = lbl_1_rodata_5B0;
    bestDist = 100000.0f;
    bestIdx = -1;
    bestId = 0;
    x = pos->x;
    savedX = x;
    y = pos->y;
    savedY = y;
    tmp.pos = pos;
    tmp.vel = &vel;
    tmp.u.body.halfWidth = halfWidth;
    tmp.u.body.height = 1.0f;
    for (i = 0; i < 67; i++) {
        b = man->box[i];
        if (b != NULL && (p = b, (p->flags & 1) != 0) && p->disabled == 0 && (q = b, fn_1_86E8(&tmp, q) != 0)) {
            dist = fabs(pos->x - q->pos->x);
            id = q->hitId;
            if (id == bestId) {
                if (dist > bestDist) {
                    goto restore;
                }
            } else if (id == 0) {
                goto restore;
            }
            bestDist = dist;
            bestId = id;
            x = pos->x;
            y = pos->y;
            bestIdx = i + 4;
restore:
            pos->x = savedX;
            pos->y = savedY;
        }
    }
    pos->x = x;
    pos->y = y;
    return bestIdx;
}

void fn_1_8BF0(HuVecF *pos, HuVecF *outPos)
{
    M516Collider *p;
    M516Collider *q;
    OMOBJ *obj;
    M516ActorMan *man;
    M516Collider *b;
    float limit;
    float top;
    float bx;
    s32 i;

    obj = lbl_1_bss_50;
    man = obj->data;
    limit = 10.0 + pos->y;
    outPos->x = pos->x;
    outPos->y = 2.0f;
    outPos->z = pos->z;
    if (fn_1_1838() != 3U) {
        outPos->y = 2.0 + pos->y;
        return;
    }
    for (i = 0; i < 67; i++) {
        b = man->box[i];
        if (b != NULL && (p = b, (p->flags & 1) != 0) && p->disabled == 0) {
            q = b;
            top = q->pos->y + q->u.box.top;
            if (!(top > limit)) {
                bx = q->pos->x;
                if (!(pos->x < (q->pos->x + q->u.box.left)) && !(pos->x > (q->pos->x + q->u.box.right))) {
                    top += 2.0;
                    if (top > outPos->y) {
                        outPos->y = top;
                    }
                }
            }
        }
    }
}

s32 fn_1_8D88(M516Collider *collider)
{
    OMOBJ *obj;
    M516ActorMan *man;
    M516Collider **slot;
    s32 i;

    obj = lbl_1_bss_50;
    man = obj->data;
    slot = man->player;
    for (i = 0; i < 4; i++, slot++) {
        if (*slot == NULL) {
            *slot = collider;
            return i;
        }
    }
    return -1;
}

s32 fn_1_8E00(M516Collider *collider)
{
    OMOBJ *obj;
    M516ActorMan *man;
    M516Collider **slot;
    s32 i;

    obj = lbl_1_bss_50;
    man = obj->data;
    slot = man->box;
    for (i = 0; i < 67; i++, slot++) {
        if (*slot == NULL) {
            *slot = collider;
            return i + 4;
        }
    }
    return -1;
}

M516Collider *fn_1_8E78(s32 idx)
{
    OMOBJ *obj = lbl_1_bss_50;
    M516ActorMan *man = obj->data;

    if (idx < 0) {
        return NULL;
    }
    if (idx < 4) {
        return man->player[idx];
    }
    idx -= 4;
    if (idx < 67) {
        return man->box[idx];
    }
    return NULL;
}

void fn_1_8EE8(s32 idx)
{
    OMOBJ *obj = lbl_1_bss_50;
    M516ActorMan *man = obj->data;

    if (idx >= 0) {
        if (idx < 4) {
            man->player[idx] = NULL;
        }
        idx -= 4;
        if (idx < 67) {
            man->box[idx] = NULL;
        }
    }
}
