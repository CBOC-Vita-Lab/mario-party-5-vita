#include "REL/m580Dll.h"
#ifdef TARGET_PC
extern void Hu3DGpuSkinCpu(HSFOBJECT *obj); /* port/hsfskin.h */
#endif

#include "math.h"
#include "string.h"

// float.h cannot be included together with math.h (conflicting __float_nan), so the
// MSL classification inline is copied here (same as m574Dll/collide.c).
#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

#define __HI(x) (*(int *)&(x))

inline int __fpclassifyf(float __value)
{
    switch (__HI(__value) & 0x7f800000) {
        case 0x7f800000:
            if ((__HI(__value) & 0x7fffff) != 0) {
                return FP_NAN;
            }
            return FP_INFINITE;

        case 0:
            if ((__HI(__value) & 0x7fffff) != 0) {
                return FP_SUBNORMAL;
            }
            return FP_ZERO;
    }

    return FP_NORMAL;
}
#define fpclassify(x) __fpclassifyf(x)
#define isnan(x) ((fpclassify(x) == FP_NAN))

void fn_1_1112C(OMOBJ *obj);
void fn_1_1113C(OMOBJ *obj);
s32 fn_1_11410(M580Collider *a, M580Collider *b);
s32 fn_1_11880(M580Collider *body, M580Collider *wall);

// Quad corner order: 0,1,3,2 walks the quad's outline
static s32 lbl_1_data_8A8[4] = { 0, 1, 3, 2 };

static OMOBJ *lbl_1_bss_258;

void fn_1_110A0(HUPROCESS *process)
{
    OMOBJ *obj;
    M580ColMan *man;

    obj = omAddObjEx(process, 0x46, 0, 0, -1, fn_1_1112C);
    lbl_1_bss_258 = obj;
    man = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M580ColMan), HU_MEMNUM_OVL);
    obj->data = man;
    memset(man, 0, sizeof(M580ColMan));
}

void fn_1_11128(void)
{
}

void fn_1_1112C(OMOBJ *obj)
{
    obj->objFunc = fn_1_1113C;
}

// NONMATCHING: j/b saved-register swap
void fn_1_1113C(OMOBJ *obj)
{
    M580Collider *a;
    M580Collider *b;
    s32 i;
    s32 j;
    M580ColMan *man = obj->data;
    void *ea;
    M580Collider *c;
    void *eb;

    for (i = 0; i < M580_COLLIDER_MAX; i++) {
        ea = man->dyn[i];
        if (ea != NULL && ((a = ea)->flags & 1) != 0 && a->kind == 0) {
            for (j = i + 1; j < M580_COLLIDER_MAX; j++) {
                eb = man->dyn[j];
                if (eb != NULL && ((b = eb)->flags & 1) != 0 && b->kind == 0 && (a->mask & b->mask) != 0) {
                    fn_1_11410(ea, eb);
                }
            }
            if ((a->flags & 2) == 0) {
                for (j = 0; j < M580_COLLIDER_MAX; j++) {
                    eb = man->stat[j];
                    if (eb != NULL && ((b = eb)->flags & 1) != 0 && (a->mask & b->mask) != 0) {
                        switch (b->kind) {
                            case 10:
                                fn_1_11880(ea, eb);
                                break;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < M580_COLLIDER_MAX; i++) {
        ea = man->dyn[i];
        if (ea != NULL) {
            a = ea;
            c = ea;
            if (a->kind == 0) {
                if (fpclassify(c->u.dyn.pos->x) == FP_NAN || fpclassify(c->u.dyn.pos->z) == FP_NAN) {
                    *c->u.dyn.pos = c->u.dyn.prevPos;
                }
            }
            if (a->callback != NULL) {
                a->callback(a->user);
            }
        }
    }
}

s32 fn_1_11410(M580Collider *a, M580Collider *b)
{
    Vec *pa;
    Vec *pb;
    float dx;
    float dz;
    float dist;
    float sum;
    float k;
    Vec mid;

    pa = a->u.dyn.pos;
    pb = b->u.dyn.pos;
    dx = pa->x - pb->x;
    dz = pa->z - pb->z;
    dist = sqrtf(dx * dx + dz * dz);
    sum = a->u.dyn.radius + b->u.dyn.radius;
    if (sum > dist) {
        if (0.0 == dist) {
            dx = 0.0f;
            dz = -1.0f;
        } else {
            dx = dx / dist;
            dz = dz / dist;
        }
        mid.x = pa->x + 0.5 * (pb->x - pa->x);
        mid.z = pa->z + 0.5 * (pb->z - pa->z);
        dist = 0.5 * sum;
        pa->x = mid.x + dx * dist;
        pa->z = mid.z + dz * dist;
        pb->x = mid.x - dx * dist;
        pb->z = mid.z - dz * dist;
        if ((a->shape != 0 || b->shape != 1 || (a->flags & 0x10) == 0)
            && (b->shape != 0 || a->shape != 1 || (b->flags & 0x10) == 0)) {
            k = 0.1f;
            if ((b->flags & 4) != 0 && (a->flags & 8) == 0) {
                k = 0.5f;
            }
            a->u.dyn.vel->x += a->u.dyn.mass * (k * (dx * dist));
            a->u.dyn.vel->z += a->u.dyn.mass * (k * (dz * dist));
            k = 0.1f;
            if ((a->flags & 4) != 0 && (b->flags & 8) == 0) {
                k = 0.5f;
            }
            b->u.dyn.vel->x -= b->u.dyn.mass * (k * (dx * dist));
            b->u.dyn.vel->z -= b->u.dyn.mass * (k * (dz * dist));
        }
        if (a->hitCallback != NULL) {
            a->hitCallback(a, b);
        }
        if (b->hitCallback != NULL) {
            b->hitCallback(b, a);
        }
        return 1;
    }
    return 0;
}

s32 fn_1_11880(M580Collider *body, M580Collider *wall)
{
    Vec *pos;
    float dNew;
    float radius;
    s32 hit;
    s32 i;
    M580Seg *seg;
    Vec *prev;
    float dFront;
    float dOld;
    float fx;
    float fz;
    float gx;
    float gz;
    float speed;
    float scale;
    Vec hitPos;

    hit = 0;
    seg = wall->u.wall.segs;
    prev = &body->u.dyn.prevPos;
    pos = body->u.dyn.pos;
    radius = body->u.dyn.radius;
    for (i = 0; i < wall->u.wall.segCount; i++, seg++) {
        dNew = seg->d + (seg->nrm.x * prev->x + seg->nrm.z * prev->z);
        if (dNew < 0.0f) {
            continue;
        }
        fx = pos->x - seg->nrm.x * radius;
        fz = pos->z - seg->nrm.z * radius;
        dFront = seg->d + (seg->nrm.x * fx + seg->nrm.z * fz);
        dOld = seg->d + (seg->nrm.x * pos->x + seg->nrm.z * pos->z);
        if (dFront >= 0.0f && dOld >= 0.0f) {
            continue;
        }
        dOld = -dOld;
        dFront = dNew + dOld;
        if (0.0 == dFront) {
            continue;
        }
        hitPos.x = pos->x + (dOld * (prev->x - pos->x)) / dFront;
        hitPos.z = pos->z + (dOld * (prev->z - pos->z)) / dFront;
        fx = hitPos.x - seg->p0.x;
        fz = hitPos.z - seg->p0.z;
        gx = hitPos.x - seg->p1.x;
        gz = hitPos.z - seg->p1.z;
        if (fx * gx + fz * gz > 0.0f) {
            continue;
        }
        hitPos.x = pos->x + 100.0 * (3.0 * seg->nrm.x);
        hitPos.z = pos->z + 100.0 * (3.0 * seg->nrm.z);
        dNew = seg->d + (seg->nrm.x * hitPos.x + seg->nrm.z * hitPos.z);
        dFront = dNew + dOld;
        if (0.0 == dFront) {
            continue;
        }
        pos->x = pos->x + ((dOld * (hitPos.x - pos->x)) / dFront + seg->nrm.x * radius);
        pos->z = pos->z + ((dOld * (hitPos.z - pos->z)) / dFront + seg->nrm.z * radius);
        hit = 1;
        if (body->hitCallback != NULL) {
            body->hitCallback(body, wall);
        }
        if (wall->hitCallback != NULL) {
            wall->u.wall.lastSeg = seg;
            if (wall->hitCallback(wall, body) != 0) {
                continue;
            }
        }
        speed = PSVECMag(body->u.dyn.vel);
        if (0.0 != speed) {
            if (speed > 100.00000521540642) {
                speed = 100.00001f;
            }
            C_VECReflect(body->u.dyn.vel, &seg->nrm, &hitPos);
            if (!isnan(hitPos.x) && !isnan(hitPos.z)) {
                scale = 0.8 * speed;
                body->u.dyn.vel->x = hitPos.x * scale;
                body->u.dyn.vel->z = hitPos.z * scale;
            }
        }
    }
    return hit;
}

s32 fn_1_11DC4(M580Collider *collider)
{
    OMOBJ *obj;
    M580ColMan *man;
    M580Collider **slot;
    s32 i;

    obj = lbl_1_bss_258;
    man = obj->data;
    slot = man->dyn;

    for (i = 0; i < M580_COLLIDER_MAX; i++, slot++) {
        if (*slot == NULL) {
            *slot = collider;
            return i;
        }
    }
    return -1;
}

s32 fn_1_11E3C(M580Collider *collider)
{
    OMOBJ *obj;
    M580ColMan *man;
    M580Collider **slot;
    s32 i;

    obj = lbl_1_bss_258;
    man = obj->data;
    slot = man->stat;

    for (i = 0; i < M580_COLLIDER_MAX; i++, slot++) {
        if (*slot == NULL) {
            *slot = collider;
            return i + M580_COLLIDER_MAX;
        }
    }
    return -1;
}

void fn_1_11EB4(s32 id)
{
    OMOBJ *obj;
    M580ColMan *man;

    obj = lbl_1_bss_258;
    man = obj->data;
    if (id >= 0) {
        if (id < M580_COLLIDER_MAX) {
            man->dyn[id] = NULL;
        }
        id -= M580_COLLIDER_MAX;
        if (id < M580_COLLIDER_MAX) {
            man->stat[id] = NULL;
        }
    }
}

M580Collider *fn_1_11F18(s32 id)
{
    OMOBJ *obj;
    M580ColMan *man;

    obj = lbl_1_bss_258;
    man = obj->data;
    if (id < 0) {
        return NULL;
    }
    if (id < M580_COLLIDER_MAX) {
        return man->dyn[id];
    }
    id -= M580_COLLIDER_MAX;
    if (id < M580_COLLIDER_MAX) {
        return man->stat[id];
    }
    return NULL;
}

void fn_1_11F88(M580Collider *wall, HSFOBJECT *objects, s32 objCount)
{
    s32 k;
    s32 total;
    HuVecF *v0;
    HSFOBJECT *obj;
    HuVecF *v1;
    s32 n;
    HSFFACE *face;
    s32 faceNum;
    HSFTRANSFORM **xform;
    s32 next;
    HuVecF *vtx;
    Mtx *mat;
    M580RawSeg *raw;

    total = 0;
    obj = objects;
    n = objCount;
    while (n-- != 0) {
        if (obj->type == HSF_OBJ_MESH) {
            face = obj->mesh.face->data;
            faceNum = obj->mesh.face->count;
            while (faceNum-- != 0) {
                if (face->type == HSF_FACE_QUAD) {
                    total++;
                }
                face++;
            }
        }
        obj++;
    }
    faceNum = total * sizeof(M580RawSeg);
    raw = HuMemDirectMallocNum(HEAP_HEAP, faceNum, HU_MEMNUM_OVL);
    wall->u.wall.raw = raw;
    memset(raw, 0, faceNum);
    faceNum = total * sizeof(M580Seg);
    wall->u.wall.segs = HuMemDirectMallocNum(HEAP_HEAP, faceNum, HU_MEMNUM_OVL);
    memset(wall->u.wall.segs, 0, faceNum);
    wall->u.wall.segsPrev = HuMemDirectMallocNum(HEAP_HEAP, faceNum, HU_MEMNUM_OVL);
    memset(wall->u.wall.segsPrev, 0, faceNum);
    wall->u.wall.objCount = objCount;
    faceNum = wall->u.wall.objCount * 4;
    xform = HuMemDirectMallocNum(HEAP_HEAP, faceNum, HU_MEMNUM_OVL);
    wall->u.wall.xforms = xform;
    memset(xform, 0, faceNum);
    faceNum = wall->u.wall.objCount * 0x30;
    mat = HuMemDirectMallocNum(HEAP_HEAP, faceNum, HU_MEMNUM_OVL);
    wall->u.wall.mats = mat;
    memset(mat, 0, faceNum);
    obj = objects;
    n = objCount;
    wall->u.wall.segCount = 0;
    while (n-- != 0) {
        if (obj->type == HSF_OBJ_MESH) {
#ifdef TARGET_PC
            Hu3DGpuSkinCpu(obj);
#endif
            vtx = obj->mesh.vertex->data;
            face = obj->mesh.face->data;
            faceNum = obj->mesh.face->count;
            while (faceNum-- != 0) {
                if (face->type == HSF_FACE_QUAD) {
                    for (k = 0; k < 4; k++) {
                        next = (k + 1) & 3;
                        v0 = &vtx[face->index[lbl_1_data_8A8[k]].vertex];
                        v1 = &vtx[face->index[lbl_1_data_8A8[next]].vertex];
                        if (v0->y < 50.0 && v1->y < 50.0) {
                            raw->p0.x = v0->x;
                            raw->p0.z = v0->z;
                            raw->p1.x = v1->x;
                            raw->p1.z = v1->z;
                            raw->mtx = (MtxPtr)mat;
                            raw++;
                            wall->u.wall.segCount++;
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

void fn_1_12248(M580Collider *wall, HU3DMODELID mdlId)
{
    HSFDATA *hsf = Hu3DData[mdlId].hsf;

    fn_1_11F88(wall, hsf->object, hsf->objectNum);
}

void fn_1_1229C(M580Collider *wall, HSFOBJECT *obj)
{
    fn_1_11F88(wall, obj, 1);
}

void fn_1_122D0(M580Collider *wall)
{
    HSFTRANSFORM **xform;
    Mtx *mat;
    M580RawSeg *raw;
    M580Seg *seg;
    Mtx mc;
    Mtx mb;
    Mtx ma;
    s32 i;
    double dz;
    double dx;
    double len;

    xform = wall->u.wall.xforms;
    mat = wall->u.wall.mats;
    raw = wall->u.wall.raw;
    seg = wall->u.wall.segsPrev;
    wall->u.wall.segsPrev = wall->u.wall.segs;
    wall->u.wall.segs = seg;
    for (i = 0; i < wall->u.wall.objCount; i++) {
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
    for (i = 0; i < wall->u.wall.segCount; i++) {
        PSMTXMultVec(raw->mtx, &raw->p0, &seg->p0);
        PSMTXMultVec(raw->mtx, &raw->p1, &seg->p1);
        dz = seg->p1.z - seg->p0.z;
        dx = seg->p1.x - seg->p0.x;
        len = sqrt(dz * dz + dx * dx);
        if (0.0 != len) {
            dz = dz / len;
            dx = dx / len;
        }
        seg->nrm.x = -dz;
        seg->nrm.y = 0.0f;
        seg->nrm.z = dx;
        seg->d = -(-dz * seg->p0.x + dx * seg->p0.z);
        seg++;
        raw++;
    }
}

// Is the point inside all segment half-planes?
s32 fn_1_126C8(M580Collider *wall, Vec *pos)
{
    M580Seg *seg = wall->u.wall.segs;
    s32 i;
    float d;

    for (i = 0; i < wall->u.wall.segCount; i++, seg++) {
        d = seg->d + (seg->nrm.x * pos->x + seg->nrm.z * pos->z);
        if (d < 0.0f) {
            return 0;
        }
    }
    return 1;
}
