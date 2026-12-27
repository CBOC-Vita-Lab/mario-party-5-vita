/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Boxes against a camera's view (src/game/hsfdraw.c E2RunCull).  A box is its centre and half size, six floats, in the space of the matrix.
 * port/tests/boxcull_test.c compares the two versions with each other and with the corners' own places. */
#ifndef PORT_BOXCULL_H
#define PORT_BOXCULL_H

#include <math.h>
#include <stdint.h>
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#define BOXCULL_NEON 1
#endif

/* six planes, inside >= 0: left, right, top, bottom | near, far */
typedef struct {
#ifdef BOXCULL_NEON
    float32x4_t x, y, z, c;
    float32x2_t x2, y2, z2, c2;
#else
    float x[6], y[6], z[6], c[6];
#endif
} BOXVIEW;

/* m: to the view (looking along -z); tw, th: tangents of half the view; the planes are moved out by the rounding of large numbers */
static inline void BoxViewMake(BOXVIEW *v, const float m[3][4], float tw, float th, float nearZ, float farZ)
{
#ifdef BOXCULL_NEON
    const float32x4_t r0 = vld1q_f32(m[0]), r1 = vld1q_f32(m[1]), d = vnegq_f32(vld1q_f32(m[2]));
    const float32x2x2_t w = vtrn_f32(vget_high_f32(r0), vget_high_f32(r1));
    float32x2_t b = vabs_f32(w.val[1]);
    float32x4_t t, u, p0, p1, p2, p3, off;
    float32x4x2_t a, e;
    float32x2x2_t lo, hi;
    b = vpadd_f32(b, b);
    b = vadd_f32(b, vabs_f32(vdup_lane_f32(vget_high_f32(d), 1)));
    b = vmla_f32(vdup_n_f32(1e-3f), b, vdup_n_f32(1e-5f));
    off = vcombine_f32(vdup_n_f32(0.0f), vreinterpret_f32_u64(vshl_n_u64(vreinterpret_u64_f32(b), 32)));
    t = vaddq_f32(vmulq_n_f32(d, tw), off);
    u = vaddq_f32(vmulq_n_f32(d, th), off);
    p0 = vsubq_f32(t, r0);
    p1 = vaddq_f32(t, r0);
    p2 = vsubq_f32(u, r1);
    p3 = vaddq_f32(u, r1);
    a = vtrnq_f32(p0, p1);
    e = vtrnq_f32(p2, p3);
    v->x = vcombine_f32(vget_low_f32(a.val[0]), vget_low_f32(e.val[0]));
    v->y = vcombine_f32(vget_low_f32(a.val[1]), vget_low_f32(e.val[1]));
    v->z = vcombine_f32(vget_high_f32(a.val[0]), vget_high_f32(e.val[0]));
    v->c = vcombine_f32(vget_high_f32(a.val[1]), vget_high_f32(e.val[1]));
    lo = vtrn_f32(vget_low_f32(d), vneg_f32(vget_low_f32(d)));
    hi = vtrn_f32(vget_high_f32(d), vneg_f32(vget_high_f32(d)));
    v->x2 = lo.val[0];
    v->y2 = lo.val[1];
    v->z2 = hi.val[0];
    v->c2 = vadd_f32(vadd_f32(hi.val[1], b), vset_lane_f32(farZ, vdup_n_f32(-nearZ), 1));
#else
    const float bias = 1e-3f + 1e-5f * (fabsf(m[0][3]) + fabsf(m[1][3]) + fabsf(m[2][3]));
    float *const out[4] = { v->x, v->y, v->z, v->c };
    int k;
    for (k = 0; k < 4; k++) {
        const float a = m[0][k], b = m[1][k], c = -m[2][k], more = k == 3 ? bias : 0.0f;
        out[k][0] = tw * c + more - a;
        out[k][1] = tw * c + more + a;
        out[k][2] = th * c + more - b;
        out[k][3] = th * c + more + b;
        out[k][4] = c + more - (k == 3 ? nearZ : 0.0f);
        out[k][5] = -c + more + (k == 3 ? farZ : 0.0f);
    }
#endif
}

#ifdef BOXCULL_NEON
#define BOXCULL_SUMS_ \
    const float32x2_t cxy = vld1_f32(box), czx = vld1_f32(box + 2), eyz = vld1_f32(box + 4); \
    float32x4_t s = vmlaq_lane_f32(v->c, v->x, cxy, 0), e = vmulq_lane_f32(vabsq_f32(v->x), czx, 1); \
    float32x2_t s2 = vmla_lane_f32(v->c2, v->x2, cxy, 0), e2 = vmul_lane_f32(vabs_f32(v->x2), czx, 1); \
    s = vmlaq_lane_f32(s, v->y, cxy, 1); \
    s2 = vmla_lane_f32(s2, v->y2, cxy, 1); \
    e = vmlaq_lane_f32(e, vabsq_f32(v->y), eyz, 0); \
    e2 = vmla_lane_f32(e2, vabs_f32(v->y2), eyz, 0); \
    s = vmlaq_lane_f32(s, v->z, czx, 0); \
    s2 = vmla_lane_f32(s2, v->z2, czx, 0); \
    e = vmlaq_lane_f32(e, vabsq_f32(v->z), eyz, 1); \
    e2 = vmla_lane_f32(e2, vabs_f32(v->z2), eyz, 1);
/* the sign bits of six sums in one word's top bit */
static inline uint32x2_t BoxSigns_(float32x4_t a, float32x2_t a2)
{
    uint32x2_t r = vorr_u32(vorr_u32(vreinterpret_u32_f32(vget_low_f32(a)), vreinterpret_u32_f32(vget_high_f32(a))), vreinterpret_u32_f32(a2));
    return vshr_n_u32(r, 31);
}
#endif

/* 0: wholly inside every plane, 1: partly, 2: wholly outside one of them */
static inline int BoxInView(const BOXVIEW *v, const float *box)
{
#ifdef BOXCULL_NEON
    BOXCULL_SUMS_
    uint32x2_t out = BoxSigns_(vaddq_f32(s, e), vadd_f32(s2, e2)), cut = BoxSigns_(vsubq_f32(s, e), vsub_f32(s2, e2));
    out = vpmax_u32(out, cut);                                        /* [0] out, [1] cut */
    out = vorr_u32(vadd_u32(out, out), vdup_lane_u32(out, 1));        /* [0] = 2 * out + cut */
    {
        const uint32_t r = vget_lane_u32(out, 0);
        return r & 2 ? 2 : (int)r;
    }
#else
    int i, r = 0;
    for (i = 0; i < 6; i++) {
        const float s = v->c[i] + v->x[i] * box[0] + v->y[i] * box[1] + v->z[i] * box[2];
        const float e = fabsf(v->x[i]) * box[3] + fabsf(v->y[i]) * box[4] + fabsf(v->z[i]) * box[5];
        if (s + e < 0.0f) return 2;
        if (s - e < 0.0f) r = 1;
    }
    return r;
#endif
}

/* out[i] = 1 where box i is wholly outside one plane, else 0 */
static inline void BoxesOutOfView(const BOXVIEW *v, const float *box, int num, uint8_t *out)
{
    int i;
    for (i = 0; i < num; i++, box += 6) {
#ifdef BOXCULL_NEON
        BOXCULL_SUMS_
        uint32x2_t r = BoxSigns_(vaddq_f32(s, e), vadd_f32(s2, e2));
        vst1_lane_u8(&out[i], vreinterpret_u8_u32(vpmax_u32(r, r)), 0);
#else
        out[i] = BoxInView(v, box) == 2;
#endif
    }
}

#endif
