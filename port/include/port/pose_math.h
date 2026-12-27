/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Matrices of the picture's poses (bones, model nodes): sine and cosine of three angles at once, and matrix times node.
 * For what is only drawn.  Positions the game asks for (Hu3DModelObjMtxGet ...) keep the C library's functions.
 * Largest error of the sines against the C library's: 1.2e-7 (port/tests/pose_math_test.c). */
#ifndef PORT_POSE_MATH_H
#define PORT_POSE_MATH_H

#include <math.h>
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#define POSE_NEON 1
#endif

/* deg[0..3] in degrees (deg[3] is any finite number): the turns are taken off in degrees, where a quarter is exact */
static inline void PoseSinCos4(const float deg[4], float s[4], float c[4])
{
#ifdef POSE_NEON
    const uint32x4_t signBit = vdupq_n_u32(0x80000000u);
    const float32x4_t d = vld1q_f32(deg);
    const float32x4_t half = vreinterpretq_f32_u32(vorrq_u32(vandq_u32(vreinterpretq_u32_f32(d), signBit), vreinterpretq_u32_f32(vdupq_n_f32(0.5f))));
    const int32x4_t q = vcvtq_s32_f32(vmlaq_n_f32(half, d, 1.0f / 90.0f));
    const float32x4_t x = vmulq_n_f32(vmlsq_n_f32(d, vcvtq_f32_s32(q), 90.0f), 0.017453292519943295f);
    const float32x4_t z = vmulq_f32(x, x);
    float32x4_t ps = vmlaq_f32(vdupq_n_f32(8.3321608736e-3f), z, vdupq_n_f32(-1.9515295891e-4f));
    float32x4_t pc = vmlaq_f32(vdupq_n_f32(-1.388731625493765e-3f), z, vdupq_n_f32(2.443315711809948e-5f));
    uint32x4_t swap = vtstq_s32(q, vdupq_n_s32(1));
    uint32x4_t ns = vandq_u32(vshlq_n_u32(vreinterpretq_u32_s32(q), 30), signBit);
    uint32x4_t nc = vandq_u32(vshlq_n_u32(vreinterpretq_u32_s32(vaddq_s32(q, vdupq_n_s32(1))), 30), signBit);
    ps = vmlaq_f32(vdupq_n_f32(-1.6666654611e-1f), z, ps);
    ps = vmlaq_f32(x, vmulq_f32(z, x), ps);
    pc = vmlaq_f32(vdupq_n_f32(4.166664568298827e-2f), z, pc);
    pc = vmlaq_f32(vmlsq_n_f32(vdupq_n_f32(1.0f), z, 0.5f), vmulq_f32(z, z), pc);
    vst1q_f32(s, vreinterpretq_f32_u32(veorq_u32(vreinterpretq_u32_f32(vbslq_f32(swap, pc, ps)), ns)));
    vst1q_f32(c, vreinterpretq_f32_u32(veorq_u32(vreinterpretq_u32_f32(vbslq_f32(swap, ps, pc)), nc)));
#else
    int i;
    for (i = 0; i < 4; i++) {
        const int q = (int)(deg[i] * (1.0f / 90.0f) + (deg[i] < 0.0f ? -0.5f : 0.5f));
        const float x = (deg[i] - (float)q * 90.0f) * 0.017453292519943295f, z = x * x;
        const float ps = x + z * x * (-1.6666654611e-1f + z * (8.3321608736e-3f + z * -1.9515295891e-4f));
        const float pc = 1.0f - 0.5f * z + z * z * (4.166664568298827e-2f + z * (-1.388731625493765e-3f + z * 2.443315711809948e-5f));
        const float a = (q & 1) ? pc : ps, b = (q & 1) ? ps : pc;
        s[i] = (q & 2) ? -a : a;
        c[i] = ((q + 1) & 2) ? -b : b;
    }
#endif
}

/* out = a node's own matrix: turned about x, then y, then z, after scaling; then moved (rot in degrees) */
static inline void PoseTrs(float out[3][4], const float pos[3], const float rot[3], const float scale[3])
{
    float deg[4] __attribute__((aligned(16))), s[4] __attribute__((aligned(16))), c[4] __attribute__((aligned(16)));
    float a, b;
    deg[0] = rot[0];
    deg[1] = rot[1];
    deg[2] = rot[2];
    deg[3] = 0.0f;
    PoseSinCos4(deg, s, c);
    a = s[1] * s[0];
    b = s[1] * c[0];
    out[0][0] = c[2] * c[1] * scale[0];
    out[1][0] = s[2] * c[1] * scale[0];
    out[2][0] = -s[1] * scale[0];
    out[0][1] = (c[2] * a - s[2] * c[0]) * scale[1];
    out[1][1] = (s[2] * a + c[2] * c[0]) * scale[1];
    out[2][1] = c[1] * s[0] * scale[1];
    out[0][2] = (c[2] * b + s[2] * s[0]) * scale[2];
    out[1][2] = (s[2] * b - c[2] * s[0]) * scale[2];
    out[2][2] = c[1] * c[0] * scale[2];
    out[0][3] = pos[0];
    out[1][3] = pos[1];
    out[2][3] = pos[2];
}

/* out = a * b (3x4, the last row being 0 0 0 1); out may be a or b */
static inline void PoseConcat(const float a[3][4], const float b[3][4], float out[3][4])
{
#ifdef POSE_NEON
    const float32x4_t b0 = vld1q_f32(b[0]), b1 = vld1q_f32(b[1]), b2 = vld1q_f32(b[2]);
    const uint32x4_t last = vsetq_lane_u32(0xFFFFFFFFu, vdupq_n_u32(0), 3);
    const float32x4_t a0 = vld1q_f32(a[0]), a1 = vld1q_f32(a[1]), a2 = vld1q_f32(a[2]);
    float32x4_t r0 = vmulq_lane_f32(b0, vget_low_f32(a0), 0);
    float32x4_t r1 = vmulq_lane_f32(b0, vget_low_f32(a1), 0);
    float32x4_t r2 = vmulq_lane_f32(b0, vget_low_f32(a2), 0);
    r0 = vmlaq_lane_f32(r0, b1, vget_low_f32(a0), 1);
    r1 = vmlaq_lane_f32(r1, b1, vget_low_f32(a1), 1);
    r2 = vmlaq_lane_f32(r2, b1, vget_low_f32(a2), 1);
    r0 = vmlaq_lane_f32(r0, b2, vget_high_f32(a0), 0);
    r1 = vmlaq_lane_f32(r1, b2, vget_high_f32(a1), 0);
    r2 = vmlaq_lane_f32(r2, b2, vget_high_f32(a2), 0);
    vst1q_f32(out[0], vaddq_f32(r0, vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(a0), last))));
    vst1q_f32(out[1], vaddq_f32(r1, vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(a1), last))));
    vst1q_f32(out[2], vaddq_f32(r2, vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(a2), last))));
#else
    float t[3][4];
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            t[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + (j == 3 ? a[i][3] : 0.0f);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            out[i][j] = t[i][j];
        }
    }
#endif
}

#endif
