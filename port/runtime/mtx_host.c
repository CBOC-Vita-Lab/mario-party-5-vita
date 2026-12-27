/* MP5 host runtime: portable C versions of the paired-single matrix/vector functions the game calls (PSMTX*, PSVEC*) and of
 * the few C_* variants the game's include/dolphin/mtx.h declares. Same arithmetic as the Dolphin SDK C reference
 * (sdk/dolphin/src/dolphin/mtx, C_MTX*), written against the game's own Mtx/Vec types. */
#include <math.h>
#include <string.h>
#include <dolphin.h>
#ifdef __ARM_NEON
#include <arm_neon.h>
#endif

#ifdef __vita__
#undef PSMTXConcat
#undef PSMTXMultVec
#undef PSMTXMultVecSR
#undef PSMTXMultVecArray
extern void sincosf(float x, float *s, float *c);
#endif

static inline void mtx_sincosf(float rad, float *s, float *c) {
#ifdef __vita__
    sincosf(rad, s, c);
#else
    *s = sinf(rad);
    *c = cosf(rad);
#endif
}

#ifdef TARGET_VITA
#undef MTXMultVecArraySR
extern void MTXMultVecArraySR(const Mtx m, const Vec *srcBase, Vec *dstBase, u32 count);
#endif

void PSMTXIdentity(Mtx m) {
#ifdef __ARM_NEON
    const float32x4_t zero = vdupq_n_f32(0.0f);
    vst1q_f32(&m[0][0], vsetq_lane_f32(1.0f, zero, 0));
    vst1q_f32(&m[1][0], vsetq_lane_f32(1.0f, zero, 1));
    vst1q_f32(&m[2][0], vsetq_lane_f32(1.0f, zero, 2));
#else
    for (int i = 0; i < 3; i++) for (int j = 0; j < 4; j++) m[i][j] = (i == j) ? 1.0f : 0.0f;
#endif
}
void PSMTXCopy(const Mtx s, Mtx d) { if (s != d) memcpy(d, s, sizeof(Mtx)); }
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab) {
#ifdef TARGET_VITA
    C_MTXConcat(a, b, ab);
#else
    Mtx t; float (*m)[4] = (a == ab || b == ab) ? t : ab;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) m[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j];
        m[i][3] = a[i][0] * b[0][3] + a[i][1] * b[1][3] + a[i][2] * b[2][3] + a[i][3];
    }
    if (m != ab) memcpy(ab, t, sizeof(Mtx));
#endif
}
void PSMTXConcatArray(const Mtx a, const Mtx *src, Mtx *dst, u32 n) { for (u32 i = 0; i < n; i++) PSMTXConcat(a, src[i], dst[i]); }
void PSMTXTranspose(const Mtx s, Mtx x) {
    Mtx t;
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) t[i][j] = s[j][i];
    for (int i = 0; i < 3; i++) t[i][3] = 0;
    memcpy(x, t, sizeof(Mtx));
}
u32 PSMTXInverse(const Mtx s, Mtx d) {
    float det = s[0][0] * (s[1][1] * s[2][2] - s[2][1] * s[1][2]) - s[0][1] * (s[1][0] * s[2][2] - s[2][0] * s[1][2])
              + s[0][2] * (s[1][0] * s[2][1] - s[2][0] * s[1][1]);
    if (fabsf(det) < 1e-10f) return 0;
    float id = 1.0f / det; Mtx t;
    t[0][0] = (s[1][1] * s[2][2] - s[2][1] * s[1][2]) * id;
    t[0][1] = -(s[0][1] * s[2][2] - s[2][1] * s[0][2]) * id;
    t[0][2] = (s[0][1] * s[1][2] - s[1][1] * s[0][2]) * id;
    t[1][0] = -(s[1][0] * s[2][2] - s[2][0] * s[1][2]) * id;
    t[1][1] = (s[0][0] * s[2][2] - s[2][0] * s[0][2]) * id;
    t[1][2] = -(s[0][0] * s[1][2] - s[1][0] * s[0][2]) * id;
    t[2][0] = (s[1][0] * s[2][1] - s[2][0] * s[1][1]) * id;
    t[2][1] = -(s[0][0] * s[2][1] - s[2][0] * s[0][1]) * id;
    t[2][2] = (s[0][0] * s[1][1] - s[1][0] * s[0][1]) * id;
    t[0][3] = -t[0][0] * s[0][3] - t[0][1] * s[1][3] - t[0][2] * s[2][3];
    t[1][3] = -t[1][0] * s[0][3] - t[1][1] * s[1][3] - t[1][2] * s[2][3];
    t[2][3] = -t[2][0] * s[0][3] - t[2][1] * s[1][3] - t[2][2] * s[2][3];
    memcpy(d, t, sizeof(Mtx));
    return 1;
}
u32 PSMTXInvXpose(const Mtx s, Mtx d) {
    const float s00 = s[0][0], s01 = s[0][1], s02 = s[0][2];
    const float s10 = s[1][0], s11 = s[1][1], s12 = s[1][2];
    const float s20 = s[2][0], s21 = s[2][1], s22 = s[2][2];

    const float c00 = s11 * s22 - s21 * s12;
    const float c01 = s20 * s12 - s10 * s22;
    const float c02 = s10 * s21 - s20 * s11;

    const float det = s00 * c00 + s01 * c01 + s02 * c02;
    if (det == 0.0f) return 0;

    const float id = 1.0f / det;
    d[0][0] = c00 * id;
    d[0][1] = c01 * id;
    d[0][2] = c02 * id;
    d[0][3] = 0.0f;

    d[1][0] = (s21 * s02 - s01 * s22) * id;
    d[1][1] = (s00 * s22 - s20 * s02) * id;
    d[1][2] = (s20 * s01 - s00 * s21) * id;
    d[1][3] = 0.0f;

    d[2][0] = (s01 * s12 - s11 * s02) * id;
    d[2][1] = (s10 * s02 - s00 * s12) * id;
    d[2][2] = (s00 * s11 - s10 * s01) * id;
    d[2][3] = 0.0f;
    return 1;
}
void PSMTXMultVec(const Mtx m, const Vec *s, Vec *d) {
#ifdef TARGET_VITA
    C_MTXMultVec(m, s, d);
#else
    Vec v;
    v.x = m[0][0] * s->x + m[0][1] * s->y + m[0][2] * s->z + m[0][3];
    v.y = m[1][0] * s->x + m[1][1] * s->y + m[1][2] * s->z + m[1][3];
    v.z = m[2][0] * s->x + m[2][1] * s->y + m[2][2] * s->z + m[2][3];
    *d = v;
#endif
}
void PSMTXMultVecSR(const Mtx m, const Vec *s, Vec *d) {
#ifdef TARGET_VITA
    C_MTXMultVecSR(m, s, d);
#else
    Vec v;
    v.x = m[0][0] * s->x + m[0][1] * s->y + m[0][2] * s->z;
    v.y = m[1][0] * s->x + m[1][1] * s->y + m[1][2] * s->z;
    v.z = m[2][0] * s->x + m[2][1] * s->y + m[2][2] * s->z;
    *d = v;
#endif
}
void PSMTXMultVecArray(const Mtx m, const Vec *s, Vec *d, u32 n) {
#ifdef TARGET_VITA
    if (n) C_MTXMultVecArray(m, s, d, n);
#else
    for (u32 i = 0; i < n; i++) PSMTXMultVec(m, &s[i], &d[i]);
#endif
}
void PSMTXMultVecArraySR(const Mtx m, const Vec *s, Vec *d, u32 n) {
#ifdef TARGET_VITA
    if (n) MTXMultVecArraySR(m, s, d, n);
#else
    for (u32 i = 0; i < n; i++) PSMTXMultVecSR(m, &s[i], &d[i]);
#endif
}
/* ROMtx: the matrix reordered column-major, [4][3] */
void PSMTXReorder(const Mtx s, ROMtx d) { for (int c = 0; c < 4; c++) for (int r = 0; r < 3; r++) d[c][r] = s[r][c]; }
void PSMTXROMultVecArray(const ROMtx m, const Vec *s, Vec *d, u32 n) {
#ifdef __ARM_NEON
    const float m00 = m[0][0], m01 = m[0][1], m02 = m[0][2];
    const float m10 = m[1][0], m11 = m[1][1], m12 = m[1][2];
    const float m20 = m[2][0], m21 = m[2][1], m22 = m[2][2];
    const float m30 = m[3][0], m31 = m[3][1], m32 = m[3][2];
    u32 i = 0;
    if (n >= 4) {
        const float32x4_t t0 = vdupq_n_f32(m30);
        const float32x4_t t1 = vdupq_n_f32(m31);
        const float32x4_t t2 = vdupq_n_f32(m32);
        for (; i + 4 <= n; i += 4) {
            const float32x4x3_t v = vld3q_f32(&s[i].x);
            float32x4x3_t out;
            out.val[0] = vaddq_f32(vmlaq_n_f32(vmlaq_n_f32(vmulq_n_f32(v.val[0], m00), v.val[1], m10), v.val[2], m20), t0);
            out.val[1] = vaddq_f32(vmlaq_n_f32(vmlaq_n_f32(vmulq_n_f32(v.val[0], m01), v.val[1], m11), v.val[2], m21), t1);
            out.val[2] = vaddq_f32(vmlaq_n_f32(vmlaq_n_f32(vmulq_n_f32(v.val[0], m02), v.val[1], m12), v.val[2], m22), t2);
            vst3q_f32(&d[i].x, out);
        }
    }
    for (; i < n; i++) {
        Vec v = s[i];
        d[i].x = m00 * v.x + m10 * v.y + m20 * v.z + m30;
        d[i].y = m01 * v.x + m11 * v.y + m21 * v.z + m31;
        d[i].z = m02 * v.x + m12 * v.y + m22 * v.z + m32;
    }
#else
    for (u32 i = 0; i < n; i++) {
        Vec v = s[i];
        d[i].x = m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0];
        d[i].y = m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1];
        d[i].z = m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z + m[3][2];
    }
#endif
}
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z) { PSMTXIdentity(m); m[0][3] = x; m[1][3] = y; m[2][3] = z; }
void C_MTXTrans(Mtx m, f32 x, f32 y, f32 z) { PSMTXTrans(m, x, y, z); }
void PSMTXTransApply(const Mtx s, Mtx d, f32 x, f32 y, f32 z) {
    if (s != d) { memcpy(d, s, sizeof(Mtx)); }
    d[0][3] = s[0][3] + x; d[1][3] = s[1][3] + y; d[2][3] = s[2][3] + z;
}
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z) { PSMTXIdentity(m); m[0][0] = x; m[1][1] = y; m[2][2] = z; }
void PSMTXScaleApply(const Mtx s, Mtx d, f32 x, f32 y, f32 z) {
#ifdef __ARM_NEON
    float32x4_t r0 = vmulq_n_f32(vld1q_f32(&s[0][0]), x);
    float32x4_t r1 = vmulq_n_f32(vld1q_f32(&s[1][0]), y);
    float32x4_t r2 = vmulq_n_f32(vld1q_f32(&s[2][0]), z);
    vst1q_f32(&d[0][0], r0);
    vst1q_f32(&d[1][0], r1);
    vst1q_f32(&d[2][0], r2);
#else
    for (int j = 0; j < 4; j++) { d[0][j] = s[0][j] * x; d[1][j] = s[1][j] * y; d[2][j] = s[2][j] * z; }
#endif
}
void C_MTXScaleApply(const Mtx s, Mtx d, f32 x, f32 y, f32 z) { PSMTXScaleApply(s, d, x, y, z); }
void PSMTXRotTrig(Mtx m, char axis, f32 s, f32 c) {
    PSMTXIdentity(m);
    switch (axis | 0x20) {
    case 'x': m[1][1] = c; m[1][2] = -s; m[2][1] = s; m[2][2] = c; break;
    case 'y': m[0][0] = c; m[0][2] = s; m[2][0] = -s; m[2][2] = c; break;
    case 'z': m[0][0] = c; m[0][1] = -s; m[1][0] = s; m[1][1] = c; break;
    }
}
void PSMTXRotRad(Mtx m, char axis, f32 rad) {
    float s, c;
    mtx_sincosf(rad, &s, &c);
    PSMTXRotTrig(m, axis, s, c);
}
void C_MTXRotRad(Mtx m, char axis, f32 rad) { PSMTXRotRad(m, axis, rad); }
void PSMTXRotAxisRad(Mtx m, const Vec *axis, f32 rad) {
    Vec a = *axis;
    float l = sqrtf(a.x * a.x + a.y * a.y + a.z * a.z);
    if (l > 0) { a.x /= l; a.y /= l; a.z /= l; }
    float s, c;
    mtx_sincosf(rad, &s, &c);
    float t = 1.0f - c;
    m[0][0] = t * a.x * a.x + c;       m[0][1] = t * a.x * a.y - s * a.z; m[0][2] = t * a.x * a.z + s * a.y; m[0][3] = 0;
    m[1][0] = t * a.x * a.y + s * a.z; m[1][1] = t * a.y * a.y + c;       m[1][2] = t * a.y * a.z - s * a.x; m[1][3] = 0;
    m[2][0] = t * a.x * a.z - s * a.y; m[2][1] = t * a.y * a.z + s * a.x; m[2][2] = t * a.z * a.z + c;       m[2][3] = 0;
}

/* projection */
void C_MTXPerspective(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f) {
    float angle = fovY * 0.5f * (3.14159265358979f / 180.0f);
    float cot = 1.0f / tanf(angle);
    float tmp = 1.0f / (f - n);
    m[0][0] = cot / aspect; m[0][1] = 0; m[0][2] = 0; m[0][3] = 0;
    m[1][0] = 0; m[1][1] = cot; m[1][2] = 0; m[1][3] = 0;
    m[2][0] = 0; m[2][1] = 0; m[2][2] = -n * tmp; m[2][3] = -(f * n) * tmp;
    m[3][0] = 0; m[3][1] = 0; m[3][2] = -1; m[3][3] = 0;
}
void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    float tmp = 1.0f / (r - l);
    m[0][0] = 2 * tmp; m[0][1] = 0; m[0][2] = 0; m[0][3] = -(r + l) * tmp;
    tmp = 1.0f / (t - b);
    m[1][0] = 0; m[1][1] = 2 * tmp; m[1][2] = 0; m[1][3] = -(t + b) * tmp;
    tmp = 1.0f / (f - n);
    m[2][0] = 0; m[2][1] = 0; m[2][2] = -tmp; m[2][3] = -f * tmp;
    m[3][0] = 0; m[3][1] = 0; m[3][2] = 0; m[3][3] = 1;
}
void C_MTXLightPerspective(Mtx m, f32 fovY, f32 aspect, f32 sS, f32 sT, f32 tS, f32 tT) {
    float angle = fovY * 0.5f * (3.14159265358979f / 180.0f);
    float cot = 1.0f / tanf(angle);
    m[0][0] = (cot / aspect) * sS; m[0][1] = 0; m[0][2] = -tS; m[0][3] = 0;
    m[1][0] = 0; m[1][1] = cot * sT; m[1][2] = -tT; m[1][3] = 0;
    m[2][0] = 0; m[2][1] = 0; m[2][2] = -1; m[2][3] = 0;
}

/* vectors */
void PSVECAdd(const Vec *a, const Vec *b, Vec *r) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; }
void C_VECAdd(const Vec *a, const Vec *b, Vec *r) { PSVECAdd(a, b, r); }
void PSVECSubtract(const Vec *a, const Vec *b, Vec *r) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; }
void PSVECScale(const Vec *s, Vec *d, f32 k) { d->x = s->x * k; d->y = s->y * k; d->z = s->z * k; }
f32 PSVECSquareMag(const Vec *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }
f32 PSVECMag(const Vec *v) { return sqrtf(PSVECSquareMag(v)); }
void PSVECNormalize(const Vec *s, Vec *u) {
    float m = PSVECMag(s);
    if (m == 0.0f) { *u = *s; return; }
    m = 1.0f / m; u->x = s->x * m; u->y = s->y * m; u->z = s->z * m;
}
f32 PSVECDotProduct(const Vec *a, const Vec *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
void PSVECCrossProduct(const Vec *a, const Vec *b, Vec *r) {
    Vec t = { a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x };
    *r = t;
}
f32 PSVECSquareDistance(const Vec *a, const Vec *b) {
    float x = a->x - b->x, y = a->y - b->y, z = a->z - b->z; return x * x + y * y + z * z;
}
f32 PSVECDistance(const Vec *a, const Vec *b) { return sqrtf(PSVECSquareDistance(a, b)); }

void C_MTXTransApply(const Mtx s, Mtx d, f32 x, f32 y, f32 z) { PSMTXTransApply(s, d, x, y, z); }
void C_VECHalfAngle(const Vec *a, const Vec *b, Vec *half) {
    Vec aT = { -a->x, -a->y, -a->z }, bT = { -b->x, -b->y, -b->z }, h;
    PSVECNormalize(&aT, &aT); PSVECNormalize(&bT, &bT);
    PSVECAdd(&aT, &bT, &h);
    if (PSVECDotProduct(&h, &h) > 0.0f) { PSVECNormalize(&h, half); return; }
    *half = h;
}

/* ---- quaternions and the few remaining C_* variants (Dolphin SDK reference semantics; the game calls PSMTXQuat/PSQUAT*) ---- */
extern void C_MTXQuat(Mtx m, const Quaternion *q);   /* mp5_sdk (decompiled SDK reference code) */
void PSMTXQuat(Mtx m, const Quaternion *q) { C_MTXQuat(m, q); }

void PSQUATMultiply(const Quaternion *p, const Quaternion *q, Quaternion *pq) {
    Quaternion t;
    t.w = p->w * q->w - p->x * q->x - p->y * q->y - p->z * q->z;
    t.x = p->w * q->x + p->x * q->w + p->y * q->z - p->z * q->y;
    t.y = p->w * q->y + p->y * q->w + p->z * q->x - p->x * q->z;
    t.z = p->w * q->z + p->z * q->w + p->x * q->y - p->y * q->x;
    *pq = t;
}
void PSQUATNormalize(const Quaternion *s, Quaternion *u) {
    float m = s->x * s->x + s->y * s->y + s->z * s->z + s->w * s->w;
    if (m >= 0.00001f) { m = 1.0f / sqrtf(m); u->x = s->x * m; u->y = s->y * m; u->z = s->z * m; u->w = s->w * m; }
    else { u->x = u->y = u->z = u->w = 0.0f; }
}
void PSQUATInverse(const Quaternion *s, Quaternion *inv) {
    float n = s->x * s->x + s->y * s->y + s->z * s->z + s->w * s->w;
    if (n == 0.0f) n = 1.0f;
    n = 1.0f / n;
    inv->x = -s->x * n; inv->y = -s->y * n; inv->z = -s->z * n; inv->w = s->w * n;
}
void C_QUATRotAxisRad(Quaternion *r, const Vec *axis, f32 rad) {
    Vec t; PSVECNormalize(axis, &t);
    float h = rad * 0.5f, sh = sinf(h);
    r->x = sh * t.x; r->y = sh * t.y; r->z = sh * t.z; r->w = cosf(h);
}
void C_QUATMtx(Quaternion *r, const Mtx m) {
    float tr = m[0][0] + m[1][1] + m[2][2];
    if (tr > 0.0f) {
        float s = sqrtf(tr + 1.0f);
        r->w = s * 0.5f; s = 0.5f / s;
        r->x = (m[2][1] - m[1][2]) * s; r->y = (m[0][2] - m[2][0]) * s; r->z = (m[1][0] - m[0][1]) * s;
    } else {
        static const int nxt[3] = { 1, 2, 0 };
        float q[4];
        int i = 0;
        if (m[1][1] > m[0][0]) i = 1;
        if (m[2][2] > m[i][i]) i = 2;
        int j = nxt[i], k = nxt[j];
        float s = sqrtf((m[i][i] - (m[j][j] + m[k][k])) + 1.0f);
        q[i] = s * 0.5f;
        if (s != 0.0f) s = 0.5f / s;
        q[3] = (m[k][j] - m[j][k]) * s;
        q[j] = (m[i][j] + m[j][i]) * s;
        q[k] = (m[i][k] + m[k][i]) * s;
        r->x = q[0]; r->y = q[1]; r->z = q[2]; r->w = q[3];
    }
}
void C_QUATSlerp(const Quaternion *p, const Quaternion *q, Quaternion *r, f32 t) {
    float d = p->x * q->x + p->y * q->y + p->z * q->z + p->w * q->w, sg = 1.0f;
    if (d < 0.0f) { d = -d; sg = -1.0f; }
    float s0, s1;
    if (1.0f - d > 0.00001f) {
        float th = acosf(d > 1.0f ? 1.0f : d), st = sinf(th);
        s0 = sinf((1.0f - t) * th) / st; s1 = sinf(t * th) / st;
    } else { s0 = 1.0f - t; s1 = t; }
    s1 *= sg;
    r->x = s0 * p->x + s1 * q->x; r->y = s0 * p->y + s1 * q->y; r->z = s0 * p->z + s1 * q->z; r->w = s0 * p->w + s1 * q->w;
}
void C_VECReflect(const Vec *src, const Vec *normal, Vec *dst) {
    Vec n; PSVECNormalize(normal, &n);
    float c = -(src->x * n.x + src->y * n.y + src->z * n.z) * 2.0f;
    dst->x = src->x + c * n.x; dst->y = src->y + c * n.y; dst->z = src->z + c * n.z;
}
