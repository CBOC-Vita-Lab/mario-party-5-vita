#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#ifdef TARGET_PC
extern void Hu3DGpuSkinCpu(HSFOBJECT *obj); /* port/hsfskin.h */
#endif
#include "math.h"
#include "string.h"

#include "REL/m574Dll.h"

// float.h cannot be included together with math.h (conflicting __float_nan), so the
// MSL classification inline is copied here.
#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

inline int __fpclassifyf(float __value)
{
    switch (*(s32 *)&__value & 0x7f800000) {
        case 0x7f800000:
            if ((*(s32 *)&__value & 0x7fffff) != 0) {
                return FP_NAN;
            }
            return FP_INFINITE;

        case 0:
            if ((*(s32 *)&__value & 0x7fffff) != 0) {
                return FP_SUBNORMAL;
            }
            return FP_ZERO;
    }

    return FP_NORMAL;
}
#define fpclassify(x) __fpclassifyf(x)
#define isnan(x) ((fpclassify(x) == FP_NAN))

// Bodies: 0x52 dynamic circles (M574Collider) followed by 0x14 static bodies (circle or wall).
// OMOBJ data is a table of pointers: [0x52] dynamic, [0x14] static (at +0x148).
void fn_1_7AD4(OMOBJ *obj);
void fn_1_7AE4(OMOBJ *obj);
s32 fn_1_7C88(M574Collider *a, M574Collider *b);
s32 fn_1_7FD8(M574Collider *body, M574Circle *circle);
s32 fn_1_82AC(M574Collider *body, M574Wall *wall, M574Seg *seg, Vec *newPos);
s32 fn_1_87B8(M574Collider *body, M574Wall *wall);
s32 fn_1_8AD0(M574Collider *col);
s32 fn_1_8B48(void *body);
void fn_1_8BC0(s32 id);
void *fn_1_8C24(s32 id);
void fn_1_8C94(M574Wall *wall, HSFOBJECT *objects, s32 objCount);
void fn_1_8F54(M574Wall *wall, s16 model);
void fn_1_8FA8(M574Wall *wall, HSFOBJECT *object);
void fn_1_8FDC(M574Wall *wall);

typedef struct M574ColMan_s {
    /* 0x000 */ void *dyn[0x52];
    /* 0x148 */ void *stat[0x14];
} M574ColMan;

// Quad corner order: 0,1,3,2 walks the quad's outline
s32 lbl_1_data_5D8[4] = { 0, 1, 3, 2 };

static OMOBJ *lbl_1_bss_60;

void fn_1_7A48(HUPROCESS *process)
{
    OMOBJ *obj;
    void *data;

    obj = omAddObjEx(process, 0x32, 0, 0, -1, fn_1_7AD4);
    lbl_1_bss_60 = obj;
    data = HuMemDirectMallocNum(HEAP_HEAP, 0x198, 0x10000000);
    obj->data = data;
    memset(data, 0, 0x198);
}

void fn_1_7AD0(void)
{
}

void fn_1_7AD4(OMOBJ *obj)
{
    obj->objFunc = fn_1_7AE4;
}

// NONMATCHING: register allocation only (j and b are assigned swapped saved registers)
void fn_1_7AE4(OMOBJ *obj)
{
    M574Collider *b;
    M574ColMan *man;
    void *ea;
    void *eb;
    M574Collider *a;
    s32 i;
    s32 j;

    man = obj->data;
    for (i = 0; i < 0x52; i++) {
        ea = man->dyn[i];
        if (ea != NULL) {
            a = ea;
            if ((a->flags & 1) != 0 && a->type == 0) {
                for (j = i + 1; j < 0x52; j++) {
                    eb = man->dyn[j];
                    if (eb != NULL) {
                        b = eb;
                        if ((b->flags & 1) != 0 && b->type == 0) {
                            fn_1_7C88(ea, eb);
                        }
                    }
                }
                if ((a->flags & 2) == 0) {
                    for (j = 0; j < 0x14; j++) {
                        eb = man->stat[j];
                        if (eb != NULL) {
                            b = eb;
                            if ((b->flags & 1) != 0) {
                                switch (((M574Circle *)b)->type) {
                                    case 0:
                                        fn_1_7FD8(ea, eb);
                                        break;
                                    case 1:
                                        fn_1_87B8(ea, eb);
                                        break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 0x52; i++) {
        ea = man->dyn[i];
        if (ea != NULL) {
            a = ea;
            if (a->callback != NULL) {
                a->callback(a->user);
            }
        }
    }
}

// Circle against circle: push both apart and kick them
s32 fn_1_7C88(M574Collider *a, M574Collider *b)
{
    Vec *pa;
    Vec *pb;
    f32 dx;
    f32 dy;
    f32 dist;
    f32 sum;
    Vec mid;

    pa = a->pos;
    pb = b->pos;
    dx = pa->x - pb->x;
    dy = pa->y - pb->y;
    dist = sqrtf(dx * dx + dy * dy);
    sum = a->radius + b->radius;
    if (sum > dist) {
        if (0.0 == dist) {
            dx = 0.0f;
            dy = -1.0f;
        } else {
            dx = dx / dist;
            dy = dy / dist;
        }
        mid.x = pa->x + 0.5 * (pb->x - pa->x);
        mid.y = pa->y + 0.5 * (pb->y - pa->y);
        dist = 0.5 * sum;
        pa->x = mid.x + dx * dist;
        pa->y = mid.y + dy * dist;
        pb->x = mid.x - dx * dist;
        pb->y = mid.y - dy * dist;
        a->vel->x += 0.3 * (dx * dist);
        a->vel->y += 0.3 * (dy * dist);
        b->vel->x += -0.3 * (dx * dist);
        b->vel->y += -0.3 * (dy * dist);
        return 1;
    }
    return 0;
}

// Circle against static circle
s32 fn_1_7FD8(M574Collider *body, M574Circle *circle)
{
    Vec *pa;
    Vec *pb;
    f32 dx;
    f32 dy;
    f32 dist;
    f32 sum;

    pa = body->pos;
    pb = circle->pos;
    dx = pa->x - pb->x;
    dy = pa->y - pb->y;
    dist = sqrtf(dx * dx + dy * dy);
    sum = body->radius + circle->radius;
    if (sum > dist) {
        if (circle->callback != NULL) {
            circle->callback(circle, body);
        }
        if (0.0 == dist) {
            dx = 0.0f;
            dy = -1.0f;
        } else {
            dx = dx / dist;
            dy = dy / dist;
        }
        pa->x = pb->x + dx * sum;
        pa->y = pb->y + dy * sum;
        body->vel->x += 100.0 * (0.5 * dx);
        body->vel->y += 100.0 * (0.5 * dy);
        return 1;
    }
    return 0;
}

// Circle moving to newPos against a list of wall segments: push it back out and reflect its velocity
// NONMATCHING: branch polarity of the dFront/dOld side test (same logic)
s32 fn_1_82AC(M574Collider *body, M574Wall *wall, M574Seg *seg, Vec *newPos)
{
    Vec *pos;
    f32 dNew;
    s32 hit;
    s32 i;
    f32 radius;
    f32 dFront;
    f32 dOld;
    f32 fx;
    f32 fy;
    f32 gx;
    f32 gy;
    f32 speed;
    f32 scale;
    Vec hitPos;

    hit = 0;
    pos = body->pos;
    radius = body->radius;
    for (i = 0; i < wall->segCount; i++, seg++) {
        dNew = seg->d + (seg->nrm.x * newPos->x + seg->nrm.y * newPos->y);
        if (dNew < 0.0f) {
            continue;
        }
        fx = pos->x - seg->nrm.x * radius;
        fy = pos->y - seg->nrm.y * radius;
        dFront = seg->d + (seg->nrm.x * fx + seg->nrm.y * fy);
        dOld = seg->d + (seg->nrm.x * pos->x + seg->nrm.y * pos->y);
        if (dFront >= 0.0f && dOld >= 0.0f) {
            continue;
        }
        dOld = -dOld;
        dFront = dNew + dOld;
        if (0.0f == dFront) {
            continue;
        }
        hitPos.x = pos->x + (dOld * (newPos->x - pos->x)) / dFront;
        hitPos.y = pos->y + (dOld * (newPos->y - pos->y)) / dFront;
        fx = hitPos.x - seg->p0.x;
        fy = hitPos.y - seg->p0.y;
        gx = hitPos.x - seg->p1.x;
        gy = hitPos.y - seg->p1.y;
        if (fx * gx + fy * gy > 0.0f) {
            continue;
        }
        hitPos.x = pos->x + 100.0 * (3.0 * seg->nrm.x);
        hitPos.y = pos->y + 100.0 * (3.0 * seg->nrm.y);
        dNew = seg->d + (seg->nrm.x * hitPos.x + seg->nrm.y * hitPos.y);
        dFront = dNew + dOld;
        if (0.0f == dFront) {
            continue;
        }
        pos->x = pos->x + ((dOld * (hitPos.x - pos->x)) / dFront + seg->nrm.x * radius);
        pos->y = pos->y + ((dOld * (hitPos.y - pos->y)) / dFront + seg->nrm.y * radius);
        hit = 1;
        if (wall->callback != NULL) {
            wall->lastSeg = seg;
            if (wall->callback(wall, body) != 0) {
                continue;
            }
        }
        speed = PSVECMag(body->vel);
        if (speed > 100.00000521540642) {
            speed = 100.00001f;
        }
        C_VECReflect(body->vel, &seg->nrm, &hitPos);
        if (!isnan(hitPos.x) && !isnan(hitPos.y)) {
            scale = 0.8 * speed;
            body->vel->x = hitPos.x * scale;
            body->vel->y = hitPos.y * scale;
        }
    }
    return hit;
}

// NONMATCHING: the 0.5f constant is hoisted before the segment end point loads (same result)
s32 fn_1_87B8(M574Collider *body, M574Wall *wall)
{
    Vec probe;
    M574Seg *seg;
    s32 side;
    s32 i;
    f32 fx;
    f32 fy;
    f32 d;

    if (wall->kind == 6) {
        if (body->pos->x < 0.0f) {
            side = 0;
        } else {
            side = 1;
        }
        if ((wall->id >> 1) == side) {
            seg = wall->segs;
            probe.x = body->prev.x;
            probe.y = body->prev.y;
            probe.z = 0.0f;
            for (i = 0; i < wall->segCount; i++, seg++) {
                d = seg->d + (seg->nrm.x * probe.x + seg->nrm.y * probe.y);
                if (d < 0.0f) {
                    break;
                }
            }
            if (i < wall->segCount) {
                fx = (seg->p0.x + seg->p1.x) * 0.5f - probe.x;
                fy = (seg->p0.y + seg->p1.y) * 0.5f - probe.y;
                if (sqrtf(fx * fx + fy * fy) < 300.0) {
                    probe.y += 40.0;
                    if (fn_1_82AC(body, wall, wall->segs, &probe) == 0) {
                        return fn_1_82AC(body, wall, wall->segsPrev, &probe);
                    }
                    return 1;
                }
            }
        }
    }
    return fn_1_82AC(body, wall, wall->segs, &body->prev);
}

s32 fn_1_8AD0(M574Collider *col)
{
    OMOBJ *obj;
    M574ColMan *man;
    void **slot;
    s32 i;

    obj = lbl_1_bss_60;
    man = obj->data;
    slot = man->dyn;
    for (i = 0; i < 0x52; i++, slot++) {
        if (*slot == NULL) {
            *slot = col;
            return i;
        }
    }
    return -1;
}

s32 fn_1_8B48(void *body)
{
    OMOBJ *obj;
    M574ColMan *man;
    void **slot;
    s32 i;

    obj = lbl_1_bss_60;
    man = obj->data;
    slot = man->stat;
    for (i = 0; i < 0x14; i++, slot++) {
        if (*slot == NULL) {
            *slot = body;
            return i + 0x52;
        }
    }
    return -1;
}

void fn_1_8BC0(s32 id)
{
    OMOBJ *obj;
    M574ColMan *man;

    obj = lbl_1_bss_60;
    man = obj->data;
    if (id >= 0) {
        if (id < 0x52) {
            man->dyn[id] = NULL;
        }
        id -= 0x52;
        if (id < 0x14) {
            man->stat[id] = NULL;
        }
    }
}

void *fn_1_8C24(s32 id)
{
    OMOBJ *obj;
    M574ColMan *man;

    obj = lbl_1_bss_60;
    man = obj->data;
    if (id < 0) {
        return NULL;
    }
    if (id < 0x52) {
        return man->dyn[id];
    }
    id -= 0x52;
    if (id < 0x14) {
        return man->stat[id];
    }
    return NULL;
}

// Build the wall segment tables from the quads (face type 3) of the given model objects.
// Only the first outline edge of each quad that lies in front of z = -50 is used.
void fn_1_8C94(M574Wall *wall, HSFOBJECT *objects, s32 objCount)
{
    s32 k;
    s32 total;
    Vec *v0;
    HSFOBJECT *obj;
    Vec *v1;
    s32 n;
    HSFFACE *face;
    s32 faceNum;
    HSFTRANSFORM **xform;
    s32 next;
    Vec *vtx;
    Mtx *mat;
    M574RawSeg *raw;

    total = 0;
    obj = objects;
    n = objCount;
    while (n-- != 0) {
        if (obj->type == 2) {
            face = obj->mesh.face->data;
            faceNum = obj->mesh.face->count;
            while (faceNum-- != 0) {
                if (face->type == 3) {
                    total++;
                }
                face++;
            }
        }
        obj++;
    }
    faceNum = total * 0x1C;
    raw = HuMemDirectMallocNum(HEAP_HEAP, faceNum, 0x10000000);
    wall->raw = raw;
    memset(raw, 0, faceNum);
    faceNum = total * 0x28;
    wall->segs = HuMemDirectMallocNum(HEAP_HEAP, faceNum, 0x10000000);
    memset(wall->segs, 0, faceNum);
    wall->segsPrev = HuMemDirectMallocNum(HEAP_HEAP, faceNum, 0x10000000);
    memset(wall->segsPrev, 0, faceNum);
    wall->objCount = objCount;
    faceNum = wall->objCount * 4;
    xform = HuMemDirectMallocNum(HEAP_HEAP, faceNum, 0x10000000);
    wall->xforms = xform;
    memset(xform, 0, faceNum);
    faceNum = wall->objCount * 0x30;
    mat = HuMemDirectMallocNum(HEAP_HEAP, faceNum, 0x10000000);
    wall->mats = mat;
    memset(mat, 0, faceNum);
    obj = objects;
    n = objCount;
    wall->segCount = 0;
    while (n-- != 0) {
        if (obj->type == 2) {
#ifdef TARGET_PC
            Hu3DGpuSkinCpu(obj);
#endif
            vtx = obj->mesh.vertex->data;
            face = obj->mesh.face->data;
            faceNum = obj->mesh.face->count;
            while (faceNum-- != 0) {
                if (face->type == 3) {
                    for (k = 0; k < 4; k++) {
                        next = (k + 1) & 3;
                        v0 = &vtx[face->index[lbl_1_data_5D8[k]].vertex];
                        v1 = &vtx[face->index[lbl_1_data_5D8[next]].vertex];
                        if (v0->z > -50.0 && v1->z > -50.0) {
                            raw->p0.x = v0->x;
                            raw->p0.y = v0->y;
                            raw->p1.x = v1->x;
                            raw->p1.y = v1->y;
                            raw->mtx = (MtxPtr)mat;
                            raw++;
                            wall->segCount++;
                            break;
                        }
                    }
                }
                face++;
            }
        }
        *xform = &obj->mesh.base;
        xform++;
        mat++;
        obj++;
    }
}

void fn_1_8F54(M574Wall *wall, s16 model)
{
    HSFDATA *hsf = Hu3DData[model].hsf;

    fn_1_8C94(wall, hsf->object, hsf->objectNum);
}

void fn_1_8FA8(M574Wall *wall, HSFOBJECT *object)
{
    fn_1_8C94(wall, object, 1);
}

// Recompute the wall: build each object's matrix, then transform the segments and their planes.
// The segment buffers are swapped first, so segsPrev keeps last frame's segments.
void fn_1_8FDC(M574Wall *wall)
{
    HSFTRANSFORM **xform;
    Mtx *mat;
    M574RawSeg *raw;
    M574Seg *seg;
    Mtx mc;
    Mtx mb;
    Mtx ma;
    s32 i;
    double dy;
    double dx;
    double len;

    xform = wall->xforms;
    mat = wall->mats;
    raw = wall->raw;
    seg = wall->segsPrev;
    wall->segsPrev = wall->segs;
    wall->segs = seg;
    for (i = 0; i < wall->objCount; i++) {
        PSMTXRotRad(mb, 'z', 0.017453292f * (*xform)->rot.z);
        PSMTXRotRad(mc, 'y', 0.017453292f * (*xform)->rot.y);
        PSMTXConcat(mb, mc, ma);
        PSMTXRotRad(mb, 'x', 0.017453292f * (*xform)->rot.x);
        PSMTXConcat(ma, mb, mc);
        PSMTXTrans(mb, (*xform)->pos.x, (*xform)->pos.y, (*xform)->pos.z);
        PSMTXConcat(mb, mc, ma);
        PSMTXScale(mb, (*xform)->scale.x, (*xform)->scale.y, (*xform)->scale.z);
        PSMTXConcat(ma, mb, *mat);
        xform++;
        mat++;
    }
    for (i = 0; i < wall->segCount; i++) {
        PSMTXMultVec(raw->mtx, &raw->p0, &seg->p0);
        PSMTXMultVec(raw->mtx, &raw->p1, &seg->p1);
        dy = seg->p1.y - seg->p0.y;
        dx = seg->p1.x - seg->p0.x;
        len = sqrt(dy * dy + dx * dx);
        if (0.0 != len) {
            dy = dy / len;
            dx = dx / len;
        }
        seg->nrm.x = -dy;
        seg->nrm.y = dx;
        seg->nrm.z = 0.0f;
        seg->d = -(-dy * seg->p0.x + dx * seg->p0.y);
        seg++;
        raw++;
    }
}
