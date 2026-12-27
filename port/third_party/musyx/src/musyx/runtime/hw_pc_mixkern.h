/* tk_audio: the voice-mixer inner loops of hw_pc.c, in a header so a host test can compile exactly the code the Vita runs.
 *
 * Contract: bit-exact with the original per-sample code
 *     env = envStart + (envEnd - envStart) * i / n;                 (C division: truncates toward zero)
 *     vol = start + (end - start) * (off + i) / cf;
 *     mixVol = (vol * env) >> 15;  contribution = (src[i] * mixVol) >> 15;  dest[i] += contribution;
 * The two divisions per sample (a library call on the Vita's Cortex-A9, which has no integer divide) are replaced by an exact incremental
 * quotient/remainder walk; the multiply/shift/add part runs four samples at a time with NEON on ARM.  hw_pc_mixkern_test.c checks every
 * function against the original expressions, with the NEON path compiled on the host through a lane-for-lane shim (MUSY_NEON_SHIM). */
#ifndef MUSYX_HW_PC_MIXKERN_H
#define MUSYX_HW_PC_MIXKERN_H
#include <stdint.h>

#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#define MUSY_HAVE_NEON 1
#elif defined(MUSY_NEON_SHIM)
#include "hw_pc_neon_shim.h"
#define MUSY_HAVE_NEON 1
#endif

/* out[i] = start + trunc((end - start) * (k0 + i) / den), i = 0..n-1.  k0 >= 0, den > 0, |end - start| * (k0 + n) < 2^32. */
static inline void musyRampFill(int32_t *out, int n, int32_t start, int32_t end, uint32_t k0, uint32_t den) {
  const int32_t d = end - start;
  int i;
  if (d == 0) {
    for (i = 0; i < n; ++i)
      out[i] = start;
    return;
  }
  const uint32_t ad = d < 0 ? (uint32_t)-d : (uint32_t)d;
  const uint32_t num = ad * k0;
  uint32_t q = num / den, r = num % den;
  const uint32_t sq = ad / den, sr = ad % den;
  if (d > 0) {
    for (i = 0; i < n; ++i) {
      out[i] = start + (int32_t)q;
      q += sq;
      r += sr;
      if (r >= den) { r -= den; ++q; }
    }
  } else {
    for (i = 0; i < n; ++i) {
      out[i] = start - (int32_t)q;
      q += sq;
      r += sr;
      if (r >= den) { r -= den; ++q; }
    }
  }
}

/* dest[i] += (src[i] * ((vol[i] * env[i]) >> 15)) >> 15 */
static inline void musyMixRamp(int32_t *dest, const int32_t *src, const int32_t *vol, const int32_t *env, int n) {
  int i = 0;
#ifdef MUSY_HAVE_NEON
  for (; i + 4 <= n; i += 4) {
    const int32x4_t mv = vshrq_n_s32(vmulq_s32(vld1q_s32(vol + i), vld1q_s32(env + i)), 15);
    const int32x4_t c = vshrq_n_s32(vmulq_s32(vld1q_s32(src + i), mv), 15);
    vst1q_s32(dest + i, vaddq_s32(vld1q_s32(dest + i), c));
  }
#endif
  for (; i < n; ++i) {
    const int32_t mixVol = (vol[i] * env[i]) >> 15;
    dest[i] += (src[i] * mixVol) >> 15;
  }
}

/* dest[i] += (src[i] * ((vol * env[i]) >> 15)) >> 15 for one constant vol with ramping envelope */
static inline void musyMixFlatVol(int32_t *dest, const int32_t *src, int32_t vol, const int32_t *env, int n) {
  int i = 0;
#ifdef MUSY_HAVE_NEON
  const int32x4_t vv = vdupq_n_s32(vol);
  for (; i + 4 <= n; i += 4) {
    const int32x4_t mv = vshrq_n_s32(vmulq_s32(vv, vld1q_s32(env + i)), 15);
    const int32x4_t c = vshrq_n_s32(vmulq_s32(vld1q_s32(src + i), mv), 15);
    vst1q_s32(dest + i, vaddq_s32(vld1q_s32(dest + i), c));
  }
#endif
  for (; i < n; ++i) {
    const int32_t mixVol = (vol * env[i]) >> 15;
    dest[i] += (src[i] * mixVol) >> 15;
  }
}

/* dest[i] += (src[i] * mixVol) >> 15 for one constant mixVol (volume and envelope both flat) */
static inline void musyMixFlat(int32_t *dest, const int32_t *src, int32_t mixVol, int n) {
  int i = 0;
#ifdef MUSY_HAVE_NEON
  const int32x4_t mv = vdupq_n_s32(mixVol);
  for (; i + 4 <= n; i += 4) {
    const int32x4_t c = vshrq_n_s32(vmulq_s32(vld1q_s32(src + i), mv), 15);
    vst1q_s32(dest + i, vaddq_s32(vld1q_s32(dest + i), c));
  }
#endif
  for (; i < n; ++i)
    dest[i] += (src[i] * mixVol) >> 15;
}

#endif
