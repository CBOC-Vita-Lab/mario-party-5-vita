/* tk_audio: host stand-in for the few NEON intrinsics hw_pc_mixkern.h uses (test only; lane-for-lane the ARM semantics:
 * vmulq_s32 = low 32 bits of the product, vshrq_n_s32 = arithmetic shift, vaddq_s32 = wrapping add). */
#ifndef MUSYX_NEON_SHIM_H
#define MUSYX_NEON_SHIM_H
#include <stdint.h>
typedef struct { int32_t v[4]; } int32x4_t;
static inline int32x4_t vld1q_s32(const int32_t *p) { int32x4_t r; for (int i = 0; i < 4; ++i) r.v[i] = p[i]; return r; }
static inline void vst1q_s32(int32_t *p, int32x4_t a) { for (int i = 0; i < 4; ++i) p[i] = a.v[i]; }
static inline int32x4_t vdupq_n_s32(int32_t x) { int32x4_t r; for (int i = 0; i < 4; ++i) r.v[i] = x; return r; }
static inline int32x4_t vmulq_s32(int32x4_t a, int32x4_t b) { int32x4_t r; for (int i = 0; i < 4; ++i) r.v[i] = (int32_t)((uint32_t)a.v[i] * (uint32_t)b.v[i]); return r; }
static inline int32x4_t vaddq_s32(int32x4_t a, int32x4_t b) { int32x4_t r; for (int i = 0; i < 4; ++i) r.v[i] = (int32_t)((uint32_t)a.v[i] + (uint32_t)b.v[i]); return r; }
#define vshrq_n_s32(a, n) ({ int32x4_t _r; for (int _i = 0; _i < 4; ++_i) _r.v[_i] = (a).v[_i] >> (n); _r; })
#endif
