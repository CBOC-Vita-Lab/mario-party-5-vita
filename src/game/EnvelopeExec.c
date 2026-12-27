#include "game/EnvelopeExec.h"
#include "game/hsfex.h"

#include "string.h"
#ifdef TARGET_PC
#include <stdlib.h>
#include "port/skin_thread.h"
#include "port/pose_math.h"
extern u32 Hu3DDrawOpt;
#include "port/hsfskin.h"
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#endif
#ifdef __vita__
extern void sincosf(float, float *, float *);
#endif
static void E2PoseCacheInvalidate(const void *key);
#endif

static void SetEnvelopMtx(HSFOBJECT *arg0, HSFOBJECT *arg1, Mtx arg2);
static void SetEnvelopMain(HSFDATA *arg0);
static void SetEnvelop(HSFCENV *arg0);
static void SetMtx(HSFOBJECT *arg0, Mtx arg1);
static void SetRevMtx(void);
static HSFSKELETON *SearchSklenton(char *arg0);

Vec *Vertextop;
Mtx *MtxTop;
static u32 nObj;
static u32 nMesh;
static HSFOBJECT *objtop;
static HSFDATA *CurHsf;
static Vec *vtxenv;
static Vec *normenv;
static Vec *normtop;
static s32 Meshcnt;
static s32 Meshno;

void InitEnvelope(HSFDATA *arg0) {
    HSFBUFFER *spC;
    HSFBUFFER *sp8;
    HSFMATRIX *temp_r28;
    HSFOBJECT *var_r31;
    HSFSKELETON *var_r30;
    Mtx sp10;
    s32 i;
    s32 j;

#ifdef TARGET_PC
    Hu3DSkinJoin();
    if (arg0->matrix) {
        E2PoseCacheInvalidate(arg0->matrix->data);
    }
#endif
    if (arg0->cenvNum != 0) {
        var_r31 = arg0->object;
        for (Meshcnt = i = 0; i < arg0->objectNum; i++, var_r31++) {
            if (var_r31->type == 2) {
                if (var_r31->mesh.vtxtop) {
                    spC = var_r31->mesh.vertex;
                    sp8 = var_r31->mesh.normal;
                    Meshcnt++;
                } else {
                    continue;
                }
            }
            var_r30 = arg0->skeleton;
            for (j = 0; j < arg0->skeletonNum; j++, var_r30++) {
                if (strcmp(var_r31->name, var_r30->name) == 0) {
                    var_r31->mesh.base = var_r30->transform;
                }
            }
            var_r31->mesh.curr = var_r31->mesh.base;
        }
        CurHsf = arg0;
        objtop = arg0->object;
        temp_r28 = CurHsf->matrix;
        if (temp_r28) {
            MtxTop = temp_r28->data;
            nObj = temp_r28->count;
            nMesh = temp_r28->base_idx;
        }
        PSMTXIdentity(sp10);
        SetMtx(arg0->root, sp10);
        SetRevMtx();
    }
}

static void SetEnvelopMtx(HSFOBJECT *arg0, HSFOBJECT *arg1, Mtx arg2) {
#ifdef TARGET_PC
    MtxPtr dst = MtxTop[nMesh + (arg1 - arg0)];
    const float tx = arg1->mesh.curr.pos.x;
    const float ty = arg1->mesh.curr.pos.y;
    const float tz = arg1->mesh.curr.pos.z;
    const float rx = arg1->mesh.curr.rot.x;
    const float ry = arg1->mesh.curr.rot.y;
    const float rz = arg1->mesh.curr.rot.z;
    const float scx = arg1->mesh.curr.scale.x;
    const float scy = arg1->mesh.curr.scale.y;
    const float scz = arg1->mesh.curr.scale.z;
    s32 i;

    for (i = 0; i < arg1->mesh.childNum; i++) { /* the bones lie all over the model: head and curr of the next ones */
        __builtin_prefetch(arg1->mesh.child[i]);
        __builtin_prefetch((const u8 *)arg1->mesh.child[i] + 64);
        if (i == 1) {
            break;
        }
    }
    if (Hu3DDrawOpt & 0x400) {
        Mtx own;
        PoseTrs(own, &arg1->mesh.curr.pos.x, &arg1->mesh.curr.rot.x, &arg1->mesh.curr.scale.x);
        PoseConcat((const float (*)[4])arg2, (const float (*)[4])own, dst);
    } else if (rx == 0.0f && ry == 0.0f && rz == 0.0f) {
        for (i = 0; i < 3; i++) {
            const float a0 = arg2[i][0];
            const float a1 = arg2[i][1];
            const float a2 = arg2[i][2];
            dst[i][0] = (scx != 1.0f) ? a0 * scx : a0;
            dst[i][1] = (scy != 1.0f) ? a1 * scy : a1;
            dst[i][2] = (scz != 1.0f) ? a2 * scz : a2;
            dst[i][3] = a0 * tx + a1 * ty + a2 * tz + arg2[i][3];
        }
    } else {
        float rsz = 0.0f, rcz = 1.0f;
        float rsy = 0.0f, rcy = 1.0f;
        float rsx = 0.0f, rcx = 1.0f;
        float l00, l10, l20, l01, l11, l21, l02, l12, l22;
        if (rz != 0.0f) {
            float rad = MTXDegToRad(rz);
#ifdef __vita__
            sincosf(rad, &rsz, &rcz);
#else
            rsz = sinf(rad);
            rcz = cosf(rad);
#endif
        }
        if (ry != 0.0f) {
            float rad = MTXDegToRad(ry);
#ifdef __vita__
            sincosf(rad, &rsy, &rcy);
#else
            rsy = sinf(rad);
            rcy = cosf(rad);
#endif
        }
        if (rx != 0.0f) {
            float rad = MTXDegToRad(rx);
#ifdef __vita__
            sincosf(rad, &rsx, &rcx);
#else
            rsx = sinf(rad);
            rcx = cosf(rad);
#endif
        }
        l00 = rcz * rcy;
        l10 = rsz * rcy;
        l20 = -rsy;
        l01 = rcz * rsy * rsx - rsz * rcx;
        l11 = rsz * rsy * rsx + rcz * rcx;
        l21 = rcy * rsx;
        l02 = rcz * rsy * rcx + rsz * rsx;
        l12 = rsz * rsy * rcx - rcz * rsx;
        l22 = rcy * rcx;
        if (scx != 1.0f) {
            l00 *= scx;
            l10 *= scx;
            l20 *= scx;
        }
        if (scy != 1.0f) {
            l01 *= scy;
            l11 *= scy;
            l21 *= scy;
        }
        if (scz != 1.0f) {
            l02 *= scz;
            l12 *= scz;
            l22 *= scz;
        }
        for (i = 0; i < 3; i++) {
            const float a0 = arg2[i][0];
            const float a1 = arg2[i][1];
            const float a2 = arg2[i][2];
            dst[i][0] = a0 * l00 + a1 * l10 + a2 * l20;
            dst[i][1] = a0 * l01 + a1 * l11 + a2 * l21;
            dst[i][2] = a0 * l02 + a1 * l12 + a2 * l22;
            dst[i][3] = a0 * tx + a1 * ty + a2 * tz + arg2[i][3];
        }
    }
    for (i = 0; i < arg1->mesh.childNum; i++) {
        SetEnvelopMtx(arg0, arg1->mesh.child[i], dst);
    }
#else
    Mtx sp6C;
    Mtx sp3C;
    Mtx spC;
    s32 var_r29;
    s32 i;

    PSMTXTrans(spC, arg1->mesh.curr.pos.x, arg1->mesh.curr.pos.y, arg1->mesh.curr.pos.z);
    PSMTXConcat(arg2, spC, sp3C);
    if (arg1->mesh.curr.rot.z) {
        PSMTXRotRad(sp6C, 'z', MTXDegToRad(arg1->mesh.curr.rot.z));
        PSMTXConcat(sp3C, sp6C, sp3C);
    }
    if (arg1->mesh.curr.rot.y) {
        PSMTXRotRad(sp6C, 'y', MTXDegToRad(arg1->mesh.curr.rot.y));
        PSMTXConcat(sp3C, sp6C, sp3C);
    }
    if (arg1->mesh.curr.rot.x) {
        PSMTXRotRad(sp6C, 'x', MTXDegToRad(arg1->mesh.curr.rot.x));
        PSMTXConcat(sp3C, sp6C, sp3C);
    }
    if (arg1->mesh.curr.scale.x != 1.0f) {
        sp3C[0][0] *= arg1->mesh.curr.scale.x;
        sp3C[1][0] *= arg1->mesh.curr.scale.x;
        sp3C[2][0] *= arg1->mesh.curr.scale.x;
    }
    if (arg1->mesh.curr.scale.y != 1.0f) {
        sp3C[0][1] *= arg1->mesh.curr.scale.y;
        sp3C[1][1] *= arg1->mesh.curr.scale.y;
        sp3C[2][1] *= arg1->mesh.curr.scale.y;
    }
    if (arg1->mesh.curr.scale.z != 1.0f) {
        sp3C[0][2] *= arg1->mesh.curr.scale.z;
        sp3C[1][2] *= arg1->mesh.curr.scale.z;
        sp3C[2][2] *= arg1->mesh.curr.scale.z;
    }
    var_r29 = arg1 - arg0;
    PSMTXCopy(sp3C, MtxTop[nMesh + var_r29]);
    for (i = 0; i < arg1->mesh.childNum; i++) {
        SetEnvelopMtx(arg0, arg1->mesh.child[i], sp3C);
    }
#endif
}

void EnvelopeProc(HSFDATA *arg0) {
    HSFMATRIX *temp_r31;
    HSFOBJECT *temp_r29;
    Mtx sp8;

#ifdef TARGET_PC
    Hu3DSkinJoinModel(arg0); /* before its matrices are written again */
#endif
    CurHsf = arg0;
    temp_r31 = CurHsf->matrix;
    MtxTop = temp_r31->data;
    nObj = temp_r31->count;
    nMesh = temp_r31->base_idx;
    temp_r29 = arg0->root;
    PSMTXIdentity(sp8);
    SetEnvelopMtx(arg0->object, temp_r29, sp8);
    SetEnvelopMain(arg0);
}

void InitVtxParm(HSFDATA *arg0) {
    HSFOBJECT *var_r31;
    s32 i;

#ifdef TARGET_PC
    Hu3DSkinJoinModel(arg0); /* before writeNum and the vertex buffers change */
#endif
    var_r31 = arg0->object;
    for (i = 0; i < arg0->objectNum; i++, var_r31++) {
        if (var_r31->type == 2) {
            var_r31->mesh.writeNum = 0;
        }
    }
}

#ifdef TARGET_PC
/* E2: palette cache + array transforms for the envelope (skin) pass. Bit-identical to SetEnvelop: same matrices, same operation order.
 * Per mesh, the bone matrix of a target (MtxTop[Meshno] * (bone * inverse-bind)) and its normal matrices are computed once instead of once
 * per group / weight entry / vertex weight. Switch: Hu3DDrawOpt bit 0x10 (MP5_E2), verify with bit 0x100 (MP5_E2_VERIFY). */
extern u32 Hu3DDrawOpt;
extern u32 Hu3DE2Stats[8];
#define E2ENV_MAX 512
void MTXAdd(Mtx *src1, Mtx *src2, Mtx *dst);
/* What one skinning pass works on: [0] the game thread's, [1] the worker's (see the job queue below). */
typedef struct {
    Mtx *top;
    u32 nObj, nMesh;
    s32 meshNo;
    Vec *src, *dst, *nsrc, *ndst;
    u8 flags[E2ENV_MAX]; /* 1: M valid, 2: NS valid, 4: NR valid */
    Mtx palM[E2ENV_MAX], palNS[E2ENV_MAX], palNR[E2ENV_MAX];
} E2Skin;
static E2Skin e2Skin[2];

static BOOL E2EnvOn(HSFDATA *hsf)
{
    return (Hu3DDrawOpt & 0x10) && hsf->objectNum <= E2ENV_MAX && nObj <= E2ENV_MAX;
}

static void E2MultVecArray(const float m[3][4], const Vec *s, Vec *d, u32 n)
{
    u32 i = 0;
    const float m00 = m[0][0], m01 = m[0][1], m02 = m[0][2], m03 = m[0][3];
    const float m10 = m[1][0], m11 = m[1][1], m12 = m[1][2], m13 = m[1][3];
    const float m20 = m[2][0], m21 = m[2][1], m22 = m[2][2], m23 = m[2][3];
#ifdef __ARM_NEON
    {
        float32x4_t a00 = vdupq_n_f32(m00), a01 = vdupq_n_f32(m01), a02 = vdupq_n_f32(m02), a03 = vdupq_n_f32(m03);
        float32x4_t a10 = vdupq_n_f32(m10), a11 = vdupq_n_f32(m11), a12 = vdupq_n_f32(m12), a13 = vdupq_n_f32(m13);
        float32x4_t a20 = vdupq_n_f32(m20), a21 = vdupq_n_f32(m21), a22 = vdupq_n_f32(m22), a23 = vdupq_n_f32(m23);
        for (; i + 4 <= n; i += 4) {
            float32x4x3_t v = vld3q_f32(&s[i].x);
            float32x4x3_t r;
            r.val[0] = vmlaq_f32(vmlaq_f32(vmlaq_f32(a03, a00, v.val[0]), a01, v.val[1]), a02, v.val[2]);
            r.val[1] = vmlaq_f32(vmlaq_f32(vmlaq_f32(a13, a10, v.val[0]), a11, v.val[1]), a12, v.val[2]);
            r.val[2] = vmlaq_f32(vmlaq_f32(vmlaq_f32(a23, a20, v.val[0]), a21, v.val[1]), a22, v.val[2]);
            vst3q_f32(&d[i].x, r);
        }
    }
#endif
    for (; i < n; i++) {
        float x = s[i].x, y = s[i].y, z = s[i].z;
        float rx = m00 * x + m01 * y + m02 * z + m03;
        float ry = m10 * x + m11 * y + m12 * z + m13;
        float rz = m20 * x + m21 * y + m22 * z + m23;
        d[i].x = rx;
        d[i].y = ry;
        d[i].z = rz;
    }
}

static MtxPtr E2PalM(E2Skin *s, s32 t)
{
    if (!(s->flags[t] & 1)) {
        Mtx tmp;
        PSMTXConcat(s->top[s->nMesh + t], s->top[s->nMesh + s->nObj + s->nObj * s->meshNo + t], tmp);
        PSMTXConcat(s->top[s->meshNo], tmp, s->palM[t]);
        s->flags[t] |= 1;
    }
    return s->palM[t];
}

/* normal matrix of a single-bone group (with the scale compensation of SetEnvelop) */
static MtxPtr E2PalNS(E2Skin *s, s32 t)
{
    if (!(s->flags[t] & 2)) {
        MtxPtr m = E2PalM(s, t);
        Vec sc;
        Mtx a, b;

        memset(s->palNS[t], 0, sizeof(Mtx)); /* a singular matrix leaves this: the same whichever context skins it */
        Hu3DMtxScaleGet(&m[0], &sc);
        if (sc.x != 1.0f || sc.y != 1.0f || sc.z != 1.0f) {
            PSMTXScale(a, 1.0f / sc.x, 1.0f / sc.y, 1.0f / sc.z);
            PSMTXConcat(a, m, b);
            PSMTXInvXpose(b, b);
            memcpy(s->palNS[t], b, sizeof(Mtx));
        } else {
            PSMTXInvXpose(m, s->palNS[t]);
        }
        s->flags[t] |= 2;
    }
    return s->palNS[t];
}

/* plain inverse-transpose (multi-weight vertices) */
static MtxPtr E2PalNR(E2Skin *s, s32 t)
{
    if (!(s->flags[t] & 4)) {
        memset(s->palNR[t], 0, sizeof(Mtx));
        PSMTXInvXpose(E2PalM(s, t), s->palNR[t]);
        s->flags[t] |= 4;
    }
    return s->palNR[t];
}

/* Direct inline 3x3 cofactor-transpose inverse with scale compensation:
 * equivalent to Hu3DMtxScaleGet(src, &sc); PSMTXInvXpose(diag(1/sc) * src) = diag(sc) * (1/det) * cof(src). */
static void E2InvXposeScaled(const Mtx src, Mtx dst)
{
    const float a00 = src[0][0], a01 = src[0][1], a02 = src[0][2];
    const float a10 = src[1][0], a11 = src[1][1], a12 = src[1][2];
    const float a20 = src[2][0], a21 = src[2][1], a22 = src[2][2];
    const float c00 = a11 * a22 - a12 * a21;
    const float c01 = a12 * a20 - a10 * a22;
    const float c02 = a10 * a21 - a11 * a20;
    const float det = a00 * c00 + a01 * c01 + a02 * c02;
    if (det == 0.0f) {
        dst[0][0] = 1.0f; dst[0][1] = 0.0f; dst[0][2] = 0.0f; dst[0][3] = 0.0f;
        dst[1][0] = 0.0f; dst[1][1] = 1.0f; dst[1][2] = 0.0f; dst[1][3] = 0.0f;
        dst[2][0] = 0.0f; dst[2][1] = 0.0f; dst[2][2] = 1.0f; dst[2][3] = 0.0f;
        return;
    }
    {
        const float c10 = a21 * a02 - a22 * a01;
        const float c11 = a22 * a00 - a20 * a02;
        const float c12 = a20 * a01 - a21 * a00;
        const float c20 = a01 * a12 - a02 * a11;
        const float c21 = a02 * a10 - a00 * a12;
        const float c22 = a00 * a11 - a01 * a10;
        const float invDet = 1.0f / det;
        const float xx2 = a00 * a00 + a10 * a10 + a20 * a20;
        const float yy2 = a01 * a01 + a11 * a11 + a21 * a21;
        const float zz2 = a02 * a02 + a12 * a12 + a22 * a22;
        float k0 = invDet, k1 = invDet, k2 = invDet;
        if (det <= 0.0f || fabsf(xx2 - 1.0f) > 1e-4f || fabsf(yy2 - 1.0f) > 1e-4f || fabsf(zz2 - 1.0f) > 1e-4f || fabsf(det - 1.0f) > 1e-4f) {
            float sx = 0.0f, sy = 0.0f, sz = 0.0f;
            float xx = a00, xy = a10, xz = a20;
            float yx = a01, yy = a11, yz = a21;
            float zx = a02, zy = a12, zz = a22;
            float dotx, dotz, doty, oyy2, ozz2;
            if (xx2 > 0.0f) {
                float invX;
                sx = sqrtf(xx2);
                invX = 1.0f / sx;
                xx *= invX; xy *= invX; xz *= invX;
            }
            dotx = xx * yx + xy * yy + xz * yz;
            yx -= xx * dotx; yy -= xy * dotx; yz -= xz * dotx;
            oyy2 = yx * yx + yy * yy + yz * yz;
            if (oyy2 > 0.0f) {
                float invY;
                sy = sqrtf(oyy2);
                invY = 1.0f / sy;
                yx *= invY; yy *= invY; yz *= invY;
            }
            dotz = yx * zx + yy * zy + yz * zz;
            zx -= yx * dotz; zy -= yy * dotz; zz -= yz * dotz;
            doty = xx * zx + xy * zy + xz * zz;
            zx -= xx * doty; zy -= xy * doty; zz -= xz * doty;
            ozz2 = zx * zx + zy * zy + zz * zz;
            if (ozz2 > 0.0f) {
                sz = sqrtf(ozz2);
            }
            if (det < 0.0f) {
                sx = -sx; sy = -sy; sz = -sz;
            }
            k0 = sx * invDet;
            k1 = sy * invDet;
            k2 = sz * invDet;
        }
        dst[0][0] = c00 * k0; dst[0][1] = c01 * k0; dst[0][2] = c02 * k0; dst[0][3] = 0.0f;
        dst[1][0] = c10 * k1; dst[1][1] = c11 * k1; dst[1][2] = c12 * k1; dst[1][3] = 0.0f;
        dst[2][0] = c20 * k2; dst[2][1] = c21 * k2; dst[2][2] = c22 * k2; dst[2][3] = 0.0f;
    }
}

static void SetEnvelopFast(E2Skin *s, HSFCENV *arg0)
{
    /* the pass's own pointers (the file's globals of these names are the game thread's) */
    Vec *const vtxenv = s->dst, *const Vertextop = s->src, *const normenv = s->ndst, *const normtop = s->nsrc;
    Vec *temp_r22, *temp_r26, *temp_r28, *temp_r31;
    HSFCENVDUAL *var_r20;
    HSFCENVDUALWEIGHT *var_r30;
    HSFCENVMULTI *var_r19;
    HSFCENVMULTIWEIGHT *var_r25;
    HSFCENVSINGLE *var_r27;
    s32 temp_r18, temp_r21, i, j;
    MtxPtr m1, m2, n1;
#if !defined(__ARM_NEON)
    float temp_f31;
    Mtx w1, w2;
#endif
    Mtx w3, w5;

    var_r27 = arg0->singleData;
    for (i = 0; i < arg0->singleCount; i++, var_r27++) {
        temp_r18 = var_r27->normal;
        temp_r21 = var_r27->pos;
        temp_r28 = &vtxenv[temp_r21];
        temp_r31 = &Vertextop[temp_r21];
        temp_r22 = &normenv[temp_r18];
        temp_r26 = &normtop[temp_r18];
        m1 = E2PalM(s, var_r27->target);
        n1 = E2PalNS(s, var_r27->target);
        E2MultVecArray((const float (*)[4])m1, temp_r31, temp_r28, var_r27->posNum);
        E2MultVecArray((const float (*)[4])n1, temp_r26, temp_r22, (var_r27->posNum == 1) ? 1 : var_r27->normalNum);
    }
    var_r20 = arg0->dualData;
    for (i = 0; i < arg0->dualCount; i++, var_r20++) {
        m1 = E2PalM(s, var_r20->target1);
        m2 = E2PalM(s, var_r20->target2);
        var_r30 = var_r20->weight;
        for (j = 0; j < var_r20->weightNum; j++, var_r30++) {
            temp_r18 = var_r30->normal;
            temp_r21 = var_r30->pos;
            temp_r28 = &vtxenv[temp_r21];
            temp_r31 = &Vertextop[temp_r21];
            temp_r22 = &normenv[temp_r18];
            temp_r26 = &normtop[temp_r18];
#if defined(__ARM_NEON)
            {
                const float w1f = var_r30->weight;
                const float w2f = 1.0f - w1f;
                const float32x4_t vw1 = vdupq_n_f32(w1f);
                const float32x4_t vw2 = vdupq_n_f32(w2f);
                s32 r;
                for (r = 0; r < 3; r++) {
                    float32x4_t r1 = vld1q_f32(m1[r]);
                    float32x4_t r2 = vld1q_f32(m2[r]);
                    vst1q_f32(w3[r], vmlaq_f32(vmulq_f32(r2, vw2), r1, vw1));
                }
            }
#else
            temp_f31 = var_r30->weight;
            w1[0][0] = m1[0][0] * temp_f31; w1[1][0] = m1[1][0] * temp_f31; w1[2][0] = m1[2][0] * temp_f31;
            w1[0][1] = m1[0][1] * temp_f31; w1[1][1] = m1[1][1] * temp_f31; w1[2][1] = m1[2][1] * temp_f31;
            w1[0][2] = m1[0][2] * temp_f31; w1[1][2] = m1[1][2] * temp_f31; w1[2][2] = m1[2][2] * temp_f31;
            w1[0][3] = m1[0][3] * temp_f31; w1[1][3] = m1[1][3] * temp_f31; w1[2][3] = m1[2][3] * temp_f31;
            temp_f31 = 1.0f - var_r30->weight;
            w2[0][0] = m2[0][0] * temp_f31; w2[1][0] = m2[1][0] * temp_f31; w2[2][0] = m2[2][0] * temp_f31;
            w2[0][1] = m2[0][1] * temp_f31; w2[1][1] = m2[1][1] * temp_f31; w2[2][1] = m2[2][1] * temp_f31;
            w2[0][2] = m2[0][2] * temp_f31; w2[1][2] = m2[1][2] * temp_f31; w2[2][2] = m2[2][2] * temp_f31;
            w2[0][3] = m2[0][3] * temp_f31; w2[1][3] = m2[1][3] * temp_f31; w2[2][3] = m2[2][3] * temp_f31;
            MTXAdd(&w2, &w1, &w3);
#endif
            E2MultVecArray((const float (*)[4])w3, temp_r31, temp_r28, var_r30->posNum);
            if (var_r30->normalNum != 0) {
                E2InvXposeScaled(w3, w5);
                E2MultVecArray((const float (*)[4])w5, temp_r26, temp_r22, var_r30->normalNum);
            }
        }
    }
    var_r19 = arg0->multiData;
    for (i = 0; i < arg0->multiCount; i++, var_r19++) {
        var_r25 = var_r19->weight;
        temp_r18 = var_r19->normal;
        temp_r21 = var_r19->pos;
        temp_r28 = &vtxenv[temp_r21];
        temp_r31 = &Vertextop[temp_r21];
        temp_r22 = &normenv[temp_r18];
        temp_r26 = &normtop[temp_r18];
        {
            const float px = temp_r31->x, py = temp_r31->y, pz = temp_r31->z;
            const float nx = temp_r26->x, ny = temp_r26->y, nz = temp_r26->z;
#ifdef __ARM_NEON
            float32x4_t accM0 = vdupq_n_f32(0.0f);
            float32x4_t accM1 = vdupq_n_f32(0.0f);
            float32x4_t accM2 = vdupq_n_f32(0.0f);
            float32x4_t accN0 = vdupq_n_f32(0.0f);
            float32x4_t accN1 = vdupq_n_f32(0.0f);
            float32x4_t accN2 = vdupq_n_f32(0.0f);
            float sumW = 0.0f;
            float remW;
            Mtx bm, bn;
            for (j = 0; j < var_r19->weightNum; j++, var_r25++) {
                const float val = var_r25->value;
                const float32x4_t vval = vdupq_n_f32(val);
                m1 = E2PalM(s, var_r25->target);
                n1 = E2PalNR(s, var_r25->target);
                accM0= vmlaq_f32(accM0, vld1q_f32(m1[0]), vval);
                accM1 = vmlaq_f32(accM1, vld1q_f32(m1[1]), vval);
                accM2 = vmlaq_f32(accM2, vld1q_f32(m1[2]), vval);
                accN0 = vmlaq_f32(accN0, vld1q_f32(n1[0]), vval);
                accN1 = vmlaq_f32(accN1, vld1q_f32(n1[1]), vval);
                accN2 = vmlaq_f32(accN2, vld1q_f32(n1[2]), vval);
                sumW += val;
            }
            vst1q_f32(bm[0], accM0);
            vst1q_f32(bm[1], accM1);
            vst1q_f32(bm[2], accM2);
            vst1q_f32(bn[0], accN0);
            vst1q_f32(bn[1], accN1);
            vst1q_f32(bn[2], accN2);
            remW = 1.0f - sumW;
            temp_r28->x = remW * px + bm[0][0] * px + bm[0][1] * py + bm[0][2] * pz + bm[0][3];
            temp_r28->y = remW * py + bm[1][0] * px + bm[1][1] * py + bm[1][2] * pz + bm[1][3];
            temp_r28->z = remW * pz + bm[2][0] * px + bm[2][1] * py + bm[2][2] * pz + bm[2][3];
            temp_r22->x = remW * nx + bn[0][0] * nx + bn[0][1] * ny + bn[0][2] * nz;
            temp_r22->y = remW * ny + bn[1][0] * nx + bn[1][1] * ny + bn[1][2] * nz;
            temp_r22->z = remW * nz + bn[2][0] * nx + bn[2][1] * ny + bn[2][2] * nz;
#else
            float accVx = 0.0f, accVy = 0.0f, accVz = 0.0f;
            float accNx = 0.0f, accNy = 0.0f, accNz = 0.0f;
            for (j = 0; j < var_r19->weightNum; j++, var_r25++) {
                const float val = var_r25->value;
                float mx, my, mz, rx, ry, rz;
                m1 = E2PalM(s, var_r25->target);
                n1 = E2PalNR(s, var_r25->target);
                mx= m1[0][0] * px + m1[0][1] * py + m1[0][2] * pz + m1[0][3];
                my = m1[1][0] * px + m1[1][1] * py + m1[1][2] * pz + m1[1][3];
                mz = m1[2][0] * px + m1[2][1] * py + m1[2][2] * pz + m1[2][3];
                rx = n1[0][0] * nx + n1[0][1] * ny + n1[0][2] * nz;
                ry = n1[1][0] * nx + n1[1][1] * ny + n1[1][2] * nz;
                rz = n1[2][0] * nx + n1[2][1] * ny + n1[2][2] * nz;
                accVx += val * (mx - px);
                accVy += val * (my - py);
                accVz += val * (mz - pz);
                accNx += val * (rx - nx);
                accNy += val * (ry - ny);
                accNz += val * (rz - nz);
            }
            temp_r28->x = px + accVx;
            temp_r28->y = py + accVy;
            temp_r28->z = pz + accVz;
            temp_r22->x = nx + accNx;
            temp_r22->y = ny + accNy;
            temp_r22->z = nz + accNz;
#endif
        }
    }
    if (arg0->copyCount != 0) {
        temp_r21 = arg0->vtxCount;
        temp_r28 = &vtxenv[temp_r21];
        temp_r31 = &Vertextop[temp_r21];
        if (temp_r28 != temp_r31) {
            memcpy(temp_r28, temp_r31, (size_t)arg0->copyCount * sizeof(Vec));
        }
    }
}

/* verify: redo the mesh with the original SetEnvelop and compare every output word. Skipped when the input aliases the output. */
static void E2EnvVerify(HSFOBJECT *obj, HSFBUFFER *vb, HSFBUFFER *nb)
{
    size_t vn = vb->count * sizeof(Vec), nn = nb->count * sizeof(Vec);
    void *sv, *sn;
    HSFCENV *c;
    s32 j;

    if (Vertextop == vtxenv || normtop == normenv) {
        return;
    }
    sv = malloc(vn + 1);
    sn = malloc(nn + 1);
    memcpy(sv, vtxenv, vn);
    memcpy(sn, normenv, nn);
    c = obj->mesh.cenv;
    for (j = 0; j < obj->mesh.cenvNum; j++, c++) {
        SetEnvelop(c);
    }
    if (memcmp(sv, vtxenv, vn) != 0 || memcmp(sn, normenv, nn) != 0) {
        Hu3DE2Stats[5]++;
    }
    free(sv);
    free(sn);
}
/* The key is the matrix block, not the HSFDATA: a linked model (Hu3DModelLink) has its own HSFDATA and objects but shares the matrices
 * and the skinned vertex buffers, so an entry must describe what is in those buffers, whoever wrote it last. */
#define E2_POSE_CACHE_MAX 64
typedef struct {
    const void *key;
    Mtx prevBoneMtx[E2ENV_MAX];
    u8 valid;
} E2PoseCache;

static E2PoseCache e2PoseCache[E2_POSE_CACHE_MAX];
static u32 e2PoseCacheNext;

static void E2PoseCacheInvalidate(const void *key)
{
    s32 i;
    for (i = 0; i < E2_POSE_CACHE_MAX; i++) {
        if (e2PoseCache[i].key == key) {
            e2PoseCache[i].valid = 0;
            break;
        }
    }
}

static E2PoseCache *E2PoseCacheGet(const void *key)
{
    s32 i;
    s32 empty = -1;
    for (i = 0; i < E2_POSE_CACHE_MAX; i++) {
        if (e2PoseCache[i].key == key) {
            return &e2PoseCache[i];
        }
        if (empty < 0 && e2PoseCache[i].key == NULL) {
            empty = i;
        }
    }
    if (empty >= 0) {
        e2PoseCache[empty].key = key;
        e2PoseCache[empty].valid = 0;
        return &e2PoseCache[empty];
    }
    {
        u32 idx = e2PoseCacheNext;
        e2PoseCacheNext = (e2PoseCacheNext + 1) % E2_POSE_CACHE_MAX;
        e2PoseCache[idx].key = key;
        e2PoseCache[idx].valid = 0;
        return &e2PoseCache[idx];
    }
}

/* The skinning job queue (port/runtime/skin_thread.c, switch MP5_SKIN_WORKER).
 *
 * EnvelopeProc called by Hu3DExec's main model loop (Hu3DSkinAsync) computes the bone matrices on the game thread as before and queues
 * only the vertex pass (the loop of SetEnvelopMain).  Nothing is copied: the job reads the bone matrices, the source vertices and the
 * mesh records where they are, and writes the skinned buffers.  What makes that safe:
 *  - the front end reads those buffers through the FIFO, so a fence marker goes into the stream right after the submit: the front end
 *    waits there until the job is done (Hu3DSkinFenceWait);
 *  - the game thread calls Hu3DSkinJoin before anything on it reads the vertices or changes what a job reads or writes: the next
 *    InitVtxParm / EnvelopeProc of the same matrix block (linked models share it), layer hooks, draw hooks, timing hooks, the tangent
 *    maker, InitEnvelope and the end of Hu3DExec;
 *  - the draw walk's frustum test does not read a mesh with a job outstanding (Hu3DSkinPending: it depends on what was queued and
 *    joined, never on how far the worker is, so it is the same on every run).
 * Slots are filled in order by the game thread and all freed together by a join, which first takes the not yet started jobs itself. */
#define E2JOB_MAX 64
enum { E2JOB_FREE, E2JOB_QUEUED, E2JOB_RUNNING, E2JOB_DONE };
typedef struct {
    HSFDATA *hsf;
    Mtx *top;
    u32 nObj, nMesh;
    int state;
    u32 seq; /* number of the submit, and of its fence in the stream */
} E2Job;

static E2Job e2Job[E2JOB_MAX];
static s32 e2JobNum;      /* game thread only */
static u32 e2Seq;         /* game thread only */
static int e2SkinOn = -1; /* game thread only: -1 not asked yet */
static u32 e2StatJobs, e2StatStolen, e2StatWaits, e2StatWaitUs, e2StatFrames, e2StatBusyUs;
int Hu3DSkinAsync;

extern void host_gx_notify_write_data(const void *p, size_t n);
extern void gxglue_skin_fence(int slot);
extern void gxglue_set_skin_fence_wait(void (*wait)(int slot));
extern int PortCfgInt(const char *key, int def);
extern int gxglue_fe_behind_frame_end(void);

/* MP5_LAZY_SETTLE: skinned buffers are not written while the front end may still read them for the picture before.  Whoever
 * writes waits here (sleeping).  It cannot deadlock: the front end passes the last picture's end without any job of this one. */
static void E2WaitFrontEnd(void)
{
    if (Hu3DLazyOn) {
        while (gxglue_fe_behind_frame_end()) {
            SkinThreadNap();
        }
    }
}

/* MP5_SKIN_VERIFY=1: each queued pass is first run in place on the game thread into a scratch copy of the buffers; the join compares
 * what the real run (worker or game thread) left in the buffers with it, byte for byte. */
static int e2Verify;
static u8 *e2Want[E2JOB_MAX];
static size_t e2WantCap[E2JOB_MAX];
static u32 e2VerJobs, e2VerKB, e2VerBytes, e2VerBad;

/* scratch NULL: the real pass.  Otherwise the outputs go to scratch (vertices then normals of each mesh), starting as copies. */
static void E2JobRun(E2Skin *s, E2Job *job, u8 *scratch)
{
    HSFDATA *hsf = job->hsf;
    HSFOBJECT *obj = hsf->object;
    s32 i, j;

    s->top = job->top;
    s->nObj = job->nObj;
    s->nMesh = job->nMesh;
    for (s->meshNo = i = 0; i < hsf->objectNum; i++, obj++) {
        HSFBUFFER *vb, *nb;
        HSFCENV *c;

        if (obj->type != 2) {
            continue;
        }
        vb = obj->mesh.vertex;
        nb = obj->mesh.normal;
        if (Hu3DGpuSkinSkips(obj)) { /* the GPU's (hsfskin.c) */
            if (scratch) {
                memcpy(scratch, vb->data, vb->count * sizeof(Vec));
                scratch += vb->count * sizeof(Vec);
                memcpy(scratch, nb->data, nb->count * sizeof(Vec));
                scratch += nb->count * sizeof(Vec);
            }
            s->meshNo++;
            continue;
        }
        PSMTXInverse(s->top[s->nMesh + i], s->top[s->meshNo]);
        s->src = obj->mesh.writeNum != 0 ? vb->data : obj->mesh.vtxtop;
        s->dst = vb->data;
        s->nsrc = obj->mesh.normtop;
        s->ndst = nb->data;
        if (scratch) {
            s->dst = (Vec *)scratch;
            memcpy(scratch, vb->data, vb->count * sizeof(Vec));
            scratch += vb->count * sizeof(Vec);
            s->ndst = (Vec *)scratch;
            memcpy(scratch, nb->data, nb->count * sizeof(Vec));
            scratch += nb->count * sizeof(Vec);
        }
        memset(s->flags, 0, hsf->objectNum);
        c = obj->mesh.cenv;
        for (j = 0; j < obj->mesh.cenvNum; j++, c++) {
            SetEnvelopFast(s, c);
        }
        if (!scratch) {
            host_gx_notify_write_data(s->ndst, nb->count * sizeof(Vec));
            host_gx_notify_write_data(s->dst, vb->count * sizeof(Vec));
        }
        s->meshNo++;
    }
}

/* One mesh's pass now, on the game thread: into its buffers, or into vtx / nrm (hsfskin.c: meshes handed back, and its verify mode). */
void Hu3DSkinCpuPass(const HSFSKIN *skin, HSFOBJECT *obj, HuVecF *vtx, HuVecF *nrm)
{
    E2Skin *s = &e2Skin[0];
    HSFCENV *c = obj->mesh.cenv;
    s32 j;

    if (!vtx) {
        Hu3DSettle(HU3D_SETTLE_SKIN);
        E2WaitFrontEnd();
    }
    s->top = skin->mtxP->data;
    s->nObj = skin->mtxP->count;
    s->nMesh = skin->mtxP->base_idx;
    s->meshNo = skin->meshNo;
    PSMTXInverse(s->top[s->nMesh + skin->objNo], s->top[s->meshNo]);
    s->src = obj->mesh.writeNum != 0 ? obj->mesh.vertex->data : obj->mesh.vtxtop;
    s->dst = obj->mesh.vertex->data;
    s->nsrc = obj->mesh.normtop;
    s->ndst = obj->mesh.normal->data;
    if (vtx) {
        memcpy(vtx, s->dst, obj->mesh.vertex->count * sizeof(Vec));
        memcpy(nrm, s->ndst, obj->mesh.normal->count * sizeof(Vec));
        s->dst = vtx;
        s->ndst = nrm;
    }
    memset(s->flags, 0, sizeof s->flags);
    for (j = 0; j < obj->mesh.cenvNum; j++, c++) {
        SetEnvelopFast(s, c);
    }
    if (!vtx) {
        host_gx_notify_write_data(s->ndst, obj->mesh.normal->count * sizeof(Vec));
        host_gx_notify_write_data(s->dst, obj->mesh.vertex->count * sizeof(Vec));
    }
}

static void E2VerifyPrepare(E2Job *job, s32 slot)
{
    HSFOBJECT *obj = job->hsf->object;
    size_t n = 0;
    s32 i;

    for (i = 0; i < job->hsf->objectNum; i++, obj++) {
        if (obj->type == 2) {
            n += (obj->mesh.vertex->count + obj->mesh.normal->count) * sizeof(Vec);
        }
    }
    if (n > e2WantCap[slot]) {
        e2Want[slot] = realloc(e2Want[slot], n);
        e2WantCap[slot] = n;
    }
    if (n) {
        E2JobRun(&e2Skin[0], job, e2Want[slot]);
    }
}

static void E2VerifyCheck(E2Job *job, s32 slot)
{
    HSFOBJECT *obj = job->hsf->object;
    const u8 *want = e2Want[slot];
    u32 bad = 0, total = 0;
    s32 i, k;
    size_t b;

    for (i = 0; i < job->hsf->objectNum; i++, obj++) {
        if (obj->type != 2) {
            continue;
        }
        for (k = 0; k < 2; k++) {
            HSFBUFFER *buf = k ? obj->mesh.normal : obj->mesh.vertex;
            const u8 *got = buf->data;
            size_t n = buf->count * sizeof(Vec);
            for (b = 0; b < n; b++) {
                bad += got[b] != want[b];
            }
            want += n;
            total += n;
        }
    }
    e2VerJobs++;
    e2VerBytes += total;
    e2VerKB += e2VerBytes >> 10;
    e2VerBytes &= 1023;
    if (bad && e2VerBad < 20000) {
        SkinThreadLogVerify(e2VerJobs, e2VerKB, bad);
    }
    e2VerBad += bad;
}

static BOOL E2JobClaim(E2Job *job)
{
    int want = E2JOB_QUEUED;
    return __atomic_compare_exchange_n(&job->state, &want, E2JOB_RUNNING, 0, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED);
}

static void E2JobDo(E2Skin *s, E2Job *job)
{
    u32 t0;
    E2WaitFrontEnd();
    t0 = SkinThreadUs();
    E2JobRun(s, job, NULL);
    __atomic_add_fetch(&e2StatBusyUs, SkinThreadUs() - t0, __ATOMIC_RELAXED); /* what left the game thread (or did not) */
    __atomic_store_n(&job->state, E2JOB_DONE, __ATOMIC_RELEASE);
}

/* the worker: every queued job, oldest first */
static void E2SkinDrain(void)
{
    s32 i;
    for (i = 0; i < E2JOB_MAX; i++) {
        if (E2JobClaim(&e2Job[i])) {
            E2JobDo(&e2Skin[1], &e2Job[i]);
            i = -1;
        }
    }
}

/* the front end's thread, at a job's fence.  A slot already used again only makes it wait for the newer job, which needs nothing from it. */
static void Hu3DSkinFenceWait(int arg)
{
    /* Fences arrive in submit order, one per submit, so the low byte is enough to know which this is.  Slots are used again
     * within a picture (every join starts at slot 0): waiting by slot could wait for a newer job, which may itself be waiting
     * for the front end to finish the picture (MP5_LAZY_SETTLE). */
    static u32 reached; /* the front end's thread only */
    s32 i;

    reached += (u8)(arg - reached);
    for (i = 0; i < E2JOB_MAX; i++) {
        for (;;) {
            int v = __atomic_load_n(&e2Job[i].state, __ATOMIC_ACQUIRE);
            if ((v != E2JOB_QUEUED && v != E2JOB_RUNNING) || __atomic_load_n(&e2Job[i].seq, __ATOMIC_RELAXED) != reached) {
                break;
            }
            SkinThreadNap();
        }
    }
}

void Hu3DSkinJoin(void)
{
    s32 i;
    u32 t0 = 0;

    if (e2JobNum == 0) {
        return;
    }
    for (i = e2JobNum - 1; i >= 0; i--) { /* from the other end than the worker */
        if (E2JobClaim(&e2Job[i])) {
            E2JobDo(&e2Skin[0], &e2Job[i]);
            e2StatStolen++;
        }
    }
    for (i = 0; i < e2JobNum; i++) {
        if (__atomic_load_n(&e2Job[i].state, __ATOMIC_ACQUIRE) != E2JOB_DONE) {
            if (!t0) {
                t0 = SkinThreadUs() | 1;
                e2StatWaits++;
            }
            do {
                SkinThreadNap();
            } while (__atomic_load_n(&e2Job[i].state, __ATOMIC_ACQUIRE) != E2JOB_DONE);
        }
    }
    if (t0) {
        e2StatWaitUs += SkinThreadUs() - t0;
    }
    for (i = 0; i < e2JobNum; i++) {
        if (e2Verify) {
            E2VerifyCheck(&e2Job[i], i);
        }
        __atomic_store_n(&e2Job[i].state, E2JOB_FREE, __ATOMIC_RELAXED);
    }
    e2JobNum = 0;
}

int Hu3DSkinPending(HSFDATA *hsf)
{
    s32 i;
    if (e2JobNum && hsf->matrix) {
        for (i = 0; i < e2JobNum; i++) {
            if (e2Job[i].top == hsf->matrix->data) {
                return 1;
            }
        }
    }
    return 0;
}

void Hu3DSkinJoinModel(HSFDATA *hsf)
{
    if (Hu3DSkinPending(hsf)) {
        Hu3DSkinJoin();
    }
}

static BOOL E2SkinSubmit(HSFDATA *hsf)
{
    E2Job *job;
    s32 slot;

    if (e2SkinOn < 0) {
        e2SkinOn = SkinThreadStart(E2SkinDrain);
        if (e2SkinOn) {
            gxglue_set_skin_fence_wait(Hu3DSkinFenceWait);
            e2Verify = PortCfgInt("MP5_SKIN_VERIFY", 0);
        }
    }
    if (!e2SkinOn) {
        return FALSE;
    }
    if (e2JobNum == E2JOB_MAX) {
        Hu3DSkinJoin();
    }
    slot = e2JobNum++;
    job = &e2Job[slot];
    job->hsf = hsf;
    job->top = MtxTop;
    job->nObj = nObj;
    job->nMesh = nMesh;
    if (e2Verify) {
        E2VerifyPrepare(job, slot);
    }
    __atomic_store_n(&job->seq, ++e2Seq, __ATOMIC_RELAXED);
    __atomic_store_n(&job->state, E2JOB_QUEUED, __ATOMIC_RELEASE);
    e2StatJobs++;
    SkinThreadKick();
    gxglue_skin_fence((int)(e2Seq & 0xFF)); /* before this model's draws */
    return TRUE;
}

void Hu3DSkinFrameEnd(void)
{
    Hu3DSkinJoin();
    if (e2SkinOn > 0 && ++e2StatFrames >= 600) {
        SkinThreadLog(e2StatFrames, e2StatJobs, e2StatStolen, e2StatWaits, e2StatWaitUs,
            __atomic_exchange_n(&e2StatBusyUs, 0, __ATOMIC_RELAXED));
        if (e2Verify) {
            SkinThreadLogVerify(e2VerJobs, e2VerKB, e2VerBad); /* totals since the start */
        }
        e2StatFrames = e2StatJobs = e2StatStolen = e2StatWaits = e2StatWaitUs = 0;
    }
}
#endif

static void SetEnvelopMain(HSFDATA *arg0) {
    void *sp10;
    void *spC;
    void *sp8;
    HSFBUFFER *temp_r28;
    HSFBUFFER *temp_r30;
    HSFOBJECT *var_r31;
    s32 i;
    s32 j;
    HSFCENV *var_r25;
#ifdef TARGET_PC
    E2PoseCache *poseCache = NULL;
    BOOL canCachePose = FALSE;
    if (E2EnvOn(arg0) && arg0->objectNum > 0 && arg0->objectNum <= E2ENV_MAX) {
        BOOL allWriteZero = TRUE;
        HSFOBJECT *obj = arg0->object;
        for (i = 0; i < arg0->objectNum; i++, obj++) {
            if (obj->type == 2 && obj->mesh.writeNum != 0) {
                allWriteZero = FALSE;
                break;
            }
        }
        poseCache = E2PoseCacheGet(MtxTop);
        if (allWriteZero) {
            canCachePose = TRUE;
            if (poseCache->valid && memcmp(poseCache->prevBoneMtx, &MtxTop[nMesh], (size_t)arg0->objectNum * sizeof(Mtx)) == 0) {
                return;
            }
        } else {
            poseCache->valid = 0;
        }
    }
    if (Hu3DGpuSkinPose(arg0) == 0) { /* every mesh is drawn from the bind pose (hsfskin.c): no vertex pass */
        if (canCachePose && poseCache != NULL) {
            memcpy(poseCache->prevBoneMtx, &MtxTop[nMesh], (size_t)arg0->objectNum * sizeof(Mtx));
            poseCache->valid = 1;
        }
        return;
    }
    /* Hu3DExec's main loop: hand the vertex pass to the worker.  The pose test and its record stay here. */
    if (Hu3DSkinAsync && E2EnvOn(arg0) && !(Hu3DDrawOpt & 0x100) && E2SkinSubmit(arg0)) {
        if (canCachePose && poseCache != NULL) {
            memcpy(poseCache->prevBoneMtx, &MtxTop[nMesh], (size_t)arg0->objectNum * sizeof(Mtx));
            poseCache->valid = 1;
        }
        return;
    }
    Hu3DSettle(HU3D_SETTLE_SKIN); /* in place: the last picture may still read these vertices */
    E2WaitFrontEnd();
#endif

    var_r31 = arg0->object;
    for (Meshno = i = 0; i < arg0->objectNum; i++, var_r31++) {
        if (var_r31->type == 2) {
#ifdef TARGET_PC
            if (Hu3DGpuSkinSkips(var_r31)) {
                Meshno++;
                continue;
            }
#endif
            PSMTXInverse(MtxTop[&var_r31[nMesh] - arg0->object], MtxTop[Meshno]);
            temp_r30 = var_r31->mesh.vertex;
            temp_r28 = var_r31->mesh.normal;
            if (var_r31->mesh.writeNum != 0) {
                Vertextop = temp_r30->data;
            } else {
                Vertextop = var_r31->mesh.vtxtop;
            }
            vtxenv = temp_r30->data;
            normtop = var_r31->mesh.normtop;
            normenv = temp_r28->data;
            var_r25 = var_r31->mesh.cenv;
#ifdef TARGET_PC
            if (E2EnvOn(arg0)) {
                E2Skin *s = &e2Skin[0];

                s->top = MtxTop;
                s->nObj = nObj;
                s->nMesh = nMesh;
                s->meshNo = Meshno;
                s->src = Vertextop;
                s->dst = vtxenv;
                s->nsrc = normtop;
                s->ndst = normenv;
                memset(s->flags, 0, arg0->objectNum);
                for (j = 0; j < var_r31->mesh.cenvNum; j++, var_r25++) {
                    SetEnvelopFast(s, var_r25);
                }
                if (Hu3DDrawOpt & 0x100) {
                    E2EnvVerify(var_r31, temp_r30, temp_r28);
                }
            } else {
                for (j = 0; j < var_r31->mesh.cenvNum; j++, var_r25++) {
                    SetEnvelop(var_r25);
                }
            }
#else
            for (j = 0; j < var_r31->mesh.cenvNum; j++, var_r25++) {
                SetEnvelop(var_r25);
            }
#endif
            sp10 = temp_r30->data;
            spC = var_r31->mesh.vtxtop;
            sp8 = temp_r30->data;
            DCStoreRangeNoSync(normenv, temp_r28->count * sizeof(Vec));
            DCStoreRangeNoSync(vtxenv, temp_r30->count * sizeof(Vec));
            Meshno++;
        }
    }
#ifdef TARGET_PC
    if (canCachePose && poseCache != NULL) {
        memcpy(poseCache->prevBoneMtx, &MtxTop[nMesh], (size_t)arg0->objectNum * sizeof(Mtx));
        poseCache->valid = 1;
    }
#endif
}

void MTXAdd(Mtx *src1, Mtx *src2, Mtx *dst)
{
    Mtx temp;
    Mtx *writePtr;
    if(dst == src1 || dst == src2) {
        writePtr = &temp;
    } else {
        writePtr = dst;
    }
    (*writePtr)[0][0] = (*src1)[0][0]+(*src2)[0][0];
    (*writePtr)[0][1] = (*src1)[0][1]+(*src2)[0][1];
    (*writePtr)[0][2] = (*src1)[0][2]+(*src2)[0][2];
    (*writePtr)[0][3] = (*src1)[0][3]+(*src2)[0][3];
    (*writePtr)[1][0] = (*src1)[1][0]+(*src2)[1][0];
    (*writePtr)[1][1] = (*src1)[1][1]+(*src2)[1][1];
    (*writePtr)[1][2] = (*src1)[1][2]+(*src2)[1][2];
    (*writePtr)[1][3] = (*src1)[1][3]+(*src2)[1][3];
    (*writePtr)[2][0] = (*src1)[2][0]+(*src2)[2][0];
    (*writePtr)[2][1] = (*src1)[2][1]+(*src2)[2][1];
    (*writePtr)[2][2] = (*src1)[2][2]+(*src2)[2][2];
    (*writePtr)[2][3] = (*src1)[2][3]+(*src2)[2][3];
    if(writePtr == &temp) {
        MTXCopy(temp, *dst);
    }
}

static void SetEnvelop(HSFCENV *arg0) {
    Vec sp44;
    Vec sp38;
    Vec sp2C;
    Vec sp20;
    Vec sp14;
    s32 sp10;
    u32 spC;
    u32 sp8;
    HSFCENVDUAL *var_r20;
    HSFCENVDUALWEIGHT *var_r30;
    HSFCENVMULTI *var_r19;
    HSFCENVMULTIWEIGHT *var_r25;
    HSFCENVSINGLE *var_r27;
    Vec *temp_r22;
    Vec *temp_r26;
    Vec *temp_r28;
    Vec *temp_r31;
    float temp_f31;
    MtxPtr var_r29;
    s32 temp_r18;
    s32 temp_r21;
    s32 i;
    s32 j;
    Mtx sp1A0;
    Mtx sp170;
    Mtx sp140;
    Mtx sp110;
    Mtx spE0;
    Mtx spB0;
    Mtx sp80;

    var_r27 = arg0->singleData;
    for (i = 0; i < arg0->singleCount; i++, var_r27++) {
        temp_r18 = var_r27->normal;
        temp_r21 = var_r27->pos;
        temp_r28 = &vtxenv[temp_r21];
        temp_r31 = &Vertextop[temp_r21];
        temp_r22 = &normenv[temp_r18];
        temp_r26 = &normtop[temp_r18];
        PSMTXConcat(MtxTop[nMesh + var_r27->target], MtxTop[nMesh + nObj + nObj * Meshno + var_r27->target], sp140);
        PSMTXConcat(MtxTop[Meshno], sp140, sp1A0);
        Hu3DMtxScaleGet(&sp1A0[0], &sp14);
        if (sp14.x != 1.0f || sp14.y != 1.0f || sp14.z != 1.0f) {
            PSMTXScale(spE0, 1.0 / sp14.x, 1.0 / sp14.y, 1.0 / sp14.z);
            PSMTXConcat(spE0, sp1A0, sp170);
            PSMTXInvXpose(sp170, sp170);
        } else {
            PSMTXInvXpose(sp1A0, sp170);
        }
        if (var_r27->posNum == 1) {
            PSMTXMultVec(sp1A0, temp_r31, temp_r28);
            PSMTXMultVec(sp170, temp_r26, temp_r22);
        } else if (var_r27->posNum <= 6) {
            PSMTXMultVecArray(sp1A0, temp_r31, temp_r28, var_r27->posNum);
            PSMTXMultVecArray(sp170, temp_r26, temp_r22, var_r27->normalNum);
        } else {
            PSMTXReorder(sp1A0, (ROMtxPtr) sp140);
            PSMTXReorder(sp170, (ROMtxPtr) sp110);
            PSMTXROMultVecArray((ROMtxPtr) sp140, temp_r31, temp_r28, var_r27->posNum);
            PSMTXROMultVecArray((ROMtxPtr) sp110, temp_r26, temp_r22, var_r27->normalNum);
        }
    }
    var_r20 = arg0->dualData;
    for (i = 0; i < arg0->dualCount; i++, var_r20++) {
        spC = var_r20->target1;
        sp8 = var_r20->target2;
        PSMTXConcat(MtxTop[nMesh + spC], MtxTop[nMesh + nObj + nObj * Meshno + spC], sp140);
        PSMTXConcat(MtxTop[Meshno], sp140, sp1A0);
        PSMTXConcat(MtxTop[nMesh + sp8], MtxTop[nMesh + nObj + nObj * Meshno + sp8], sp140);
        PSMTXConcat(MtxTop[Meshno], sp140, (float (*)[4]) &spB0[0]);
        var_r30 = var_r20->weight;
        for (j = 0; j < var_r20->weightNum; j++, var_r30++) {
            temp_r18 = var_r30->normal;
            temp_r21 = var_r30->pos;
            temp_r28 = &vtxenv[temp_r21];
            temp_r31 = &Vertextop[temp_r21];
            temp_r22 = &normenv[temp_r18];
            temp_r26 = &normtop[temp_r18];
            temp_f31 = var_r30->weight;
            sp140[0][0] = sp1A0[0][0] * temp_f31;
            sp140[1][0] = sp1A0[1][0] * temp_f31;
            sp140[2][0] = sp1A0[2][0] * temp_f31;
            sp140[0][1] = sp1A0[0][1] * temp_f31;
            sp140[1][1] = sp1A0[1][1] * temp_f31;
            sp140[2][1] = sp1A0[2][1] * temp_f31;
            sp140[0][2] = sp1A0[0][2] * temp_f31;
            sp140[1][2] = sp1A0[1][2] * temp_f31;
            sp140[2][2] = sp1A0[2][2] * temp_f31;
            sp140[0][3] = sp1A0[0][3] * temp_f31;
            sp140[1][3] = sp1A0[1][3] * temp_f31;
            sp140[2][3] = sp1A0[2][3] * temp_f31;
            temp_f31 = 1.0f - var_r30->weight;
            sp110[0][0] = spB0[0][0] * temp_f31;
            sp110[1][0] = spB0[1][0] * temp_f31;
            sp110[2][0] = spB0[2][0] * temp_f31;
            sp110[0][1] = spB0[0][1] * temp_f31;
            sp110[1][1] = spB0[1][1] * temp_f31;
            sp110[2][1] = spB0[2][1] * temp_f31;
            sp110[0][2] = spB0[0][2] * temp_f31;
            sp110[1][2] = spB0[1][2] * temp_f31;
            sp110[2][2] = spB0[2][2] * temp_f31;
            sp110[0][3] = spB0[0][3] * temp_f31;
            sp110[1][3] = spB0[1][3] * temp_f31;
            sp110[2][3] = spB0[2][3] * temp_f31;
            MTXAdd(&sp110, &sp140, &sp80);
            Hu3DMtxScaleGet(&sp80[0], &sp14);
            if (sp14.x != 1.0f || sp14.y != 1.0f || sp14.z != 1.0f) {
                PSMTXScale(spE0, 1.0 / sp14.x, 1.0 / sp14.y, 1.0 / sp14.z);
                PSMTXConcat(spE0, sp80, sp110);
                PSMTXInvXpose(sp110, sp110);
            } else {
                PSMTXInvXpose(sp80, sp110);
            }
            if (var_r30->posNum == 1) {
                PSMTXMultVec(sp80, temp_r31, temp_r28);
            } else if (var_r30->posNum <= 6) {
                PSMTXMultVecArray(sp80, temp_r31, temp_r28, var_r30->posNum);
            } else {
                PSMTXReorder(sp80, (ROMtxPtr) sp140);
                PSMTXROMultVecArray((ROMtxPtr) sp140, temp_r31, temp_r28, var_r30->posNum);
            }
            if (var_r30->normalNum != 0) {
                if (var_r30->normalNum == 1) {
                    PSMTXMultVec(sp110, temp_r26, temp_r22);
                } else if (var_r30->normalNum <= 6) {
                    PSMTXMultVecArray(sp110, temp_r26, temp_r22, var_r30->normalNum);
                } else {
                    PSMTXReorder(sp110, (ROMtxPtr) sp140);
                    PSMTXROMultVecArray((ROMtxPtr) sp140, temp_r26, temp_r22, var_r30->normalNum);
                }
            }
        }
    }
    var_r19 = arg0->multiData;
    for (i = 0; i < arg0->multiCount; i++, var_r19++) {
        var_r25 = var_r19->weight;
        temp_r18 = var_r19->normal;
        temp_r21 = var_r19->pos;
        temp_r28 = &vtxenv[temp_r21];
        temp_r31 = &Vertextop[temp_r21];
        temp_r22 = &normenv[temp_r18];
        temp_r26 = &normtop[temp_r18];
        sp38.x = sp38.y = sp38.z = 0.0f;
        sp20.x = sp20.y = sp20.z = 0.0f;
        sp10 = 0;
        for (j = 0; j < var_r19->weightNum; j++, var_r25++) {
            PSMTXConcat(MtxTop[nMesh + var_r25->target], MtxTop[nMesh + nObj + nObj * Meshno + var_r25->target], sp1A0);
            PSMTXConcat(MtxTop[Meshno], sp1A0, sp1A0);
            PSMTXInvXpose(sp1A0, sp170);
            PSMTXMultVec(sp1A0, temp_r31, &sp44);
            PSMTXMultVec(sp170, temp_r26, &sp2C);
            sp44.x = var_r25->value * (sp44.x - temp_r31->x);
            sp44.y = var_r25->value * (sp44.y - temp_r31->y);
            sp44.z = var_r25->value * (sp44.z - temp_r31->z);
            VECAdd(&sp38, &sp44, &sp38);
            sp2C.x = var_r25->value * (sp2C.x - temp_r26->x);
            sp2C.y = var_r25->value * (sp2C.y - temp_r26->y);
            sp2C.z = var_r25->value * (sp2C.z - temp_r26->z);
            VECAdd(&sp20, &sp2C, &sp20);
        }
        temp_r28->x = temp_r31->x + sp38.x;
        temp_r28->y = temp_r31->y + sp38.y;
        temp_r28->z = temp_r31->z + sp38.z;
        temp_r22->x = temp_r26->x + sp20.x;
        temp_r22->y = temp_r26->y + sp20.y;
        temp_r22->z = temp_r26->z + sp20.z;
    }
    temp_r21 = arg0->vtxCount;
    temp_r28 = &vtxenv[temp_r21];
    temp_r31 = &Vertextop[temp_r21];
    for (i = 0; i < arg0->copyCount; i++, temp_r28++, temp_r31++) {
        temp_r28->x = temp_r31->x;
        temp_r28->y = temp_r31->y;
        temp_r28->z = temp_r31->z;
    }
}

static void SetMtx(HSFOBJECT *arg0, Mtx arg1) {
    HSFSKELETON *temp_r3;
    Mtx spFC;
    Mtx spCC;
    Mtx sp9C;
    s32 temp_r25;
    s32 i;

    temp_r3 = SearchSklenton(arg0->name);
    if (temp_r3) {
        arg0->mesh.base = temp_r3->transform;
    }
    PSMTXTrans(spFC, arg0->mesh.base.pos.x, arg0->mesh.base.pos.y, arg0->mesh.base.pos.z);
    
    PSMTXConcat(arg1, spFC, spFC);
    if(arg0->mesh.base.rot.z != 0.0f) {
        MTXRotDeg(sp9C, 'z', arg0->mesh.base.rot.z);
        PSMTXConcat(spFC, sp9C, spFC);
    }
    if(arg0->mesh.base.rot.y != 0.0f) {
        MTXRotDeg(sp9C, 'y', arg0->mesh.base.rot.y);
        PSMTXConcat(spFC, sp9C, spFC);
    }
    if(arg0->mesh.base.rot.x != 0.0f) {
        MTXRotDeg(sp9C, 'x', arg0->mesh.base.rot.x);
        PSMTXConcat(spFC, sp9C, spFC);
    }
    if(arg0->mesh.base.scale.x != 1.0 || arg0->mesh.base.scale.y != 1.0 || arg0->mesh.base.scale.z != 1.0) {
        PSMTXScale(spCC, arg0->mesh.base.scale.x, arg0->mesh.base.scale.y, arg0->mesh.base.scale.z);
        PSMTXConcat(spFC, spCC, spFC);
    }
    
    temp_r25 = arg0 - objtop;
    PSMTXCopy(spFC, MtxTop[nMesh + temp_r25]);
    for (i = 0; i < arg0->mesh.childNum; i++) {
        SetMtx(arg0->mesh.child[i], spFC);
    }
}

static void SetRevMtx(void) {
    HSFOBJECT *var_r29;
    s32 var_r28;
    s32 i;
    s32 var_r30;
    Mtx sp38;
    Mtx sp8;

    var_r29 = CurHsf->object;
    for (var_r28 = i = 0; i < CurHsf->objectNum; i++, var_r29++) {
        if (var_r29->type == 2) {
            PSMTXCopy(MtxTop[nMesh + i], sp8);
            for (var_r30 = 0; var_r30 < CurHsf->objectNum; var_r30++) {
                PSMTXInverse(MtxTop[nMesh + var_r30], sp38);
                PSMTXConcat(sp38, sp8, MtxTop[nMesh + nObj + nObj * var_r28 + var_r30]);
            }
            PSMTXInverse(MtxTop[nMesh + i], sp8);
            var_r28++;
        }
    }
}

static HSFSKELETON *SearchSklenton(char *arg0) {
    HSFSKELETON *var_r31;
    s32 i;

    var_r31 = CurHsf->skeleton;
    for (i = 0; i < CurHsf->skeletonNum; i++, var_r31++) {
        if (strcmp(arg0, var_r31->name) == 0) {
            return var_r31;
        }
    }
    return NULL;
}
