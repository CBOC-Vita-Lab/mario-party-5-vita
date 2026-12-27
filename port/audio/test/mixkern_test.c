/* tk_audio: checks hw_pc_mixkern.h against the ORIGINAL per-sample mixer expressions (bit for bit), for the scalar path and, through the lane-for-lane shim,
 * the NEON path.   gcc -O2 -I port/third_party/musyx/src/musyx/runtime [-DMUSY_NEON_SHIM] port/audio/test/mixkern_test.c -o /tmp/mixkern_test && /tmp/mixkern_test */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hw_pc_mixkern.h"

#define N 480
static uint32_t rs = 12345;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

/* the original, verbatim */
static int32_t ref_mix(int32_t *dest, const int32_t *src, int nSamples, int16_t startVol, int16_t endVol, uint16_t envStart, uint16_t envEnd, int frameOffset, uint32_t cycleFrames) {
  if (!dest || (!startVol && !endVol)) return 0;
  int32_t contribution = 0;
  for (int i = 0; i < nSamples; ++i) {
    int32_t env = envStart + ((int32_t)envEnd - envStart) * i / nSamples;
    int32_t vol = startVol + ((int32_t)endVol - startVol) * (frameOffset + i) / (int32_t)cycleFrames;
    int32_t mixVol = (vol * env) >> 15;
    contribution = (src[i] * mixVol) >> 15;
    dest[i] += contribution;
  }
  return contribution;
}
static int32_t envBuf[N];
/* the new pipeline, same structure as hw_pc.c mixRampChannel */
static int32_t new_mix(int32_t *dest, const int32_t *src, int nSamples, int16_t startVol, int16_t endVol, uint16_t envStart, uint16_t envEnd, int frameOffset, uint32_t cycleFrames) {
  musyRampFill(envBuf, nSamples, envStart, envEnd, 0, (uint32_t)nSamples);
  if (!dest || (!startVol && !endVol) || nSamples <= 0) return 0;
  const int32_t last = nSamples - 1;
  int32_t lastVol, vol[N];
  if (startVol == endVol) {
    lastVol = startVol;
    if (envBuf[0] == envBuf[last]) {
      const int32_t mixVol = (lastVol * envBuf[0]) >> 15;
      musyMixFlat(dest, src, mixVol, nSamples);
      return (src[last] * mixVol) >> 15;
    }
    for (int i = 0; i < nSamples; ++i) vol[i] = lastVol;
    musyMixRamp(dest, src, vol, envBuf, nSamples);
  } else {
    musyRampFill(vol, nSamples, startVol, endVol, (uint32_t)frameOffset, cycleFrames);
    lastVol = vol[last];
    musyMixRamp(dest, src, vol, envBuf, nSamples);
  }
  return (src[last] * ((lastVol * envBuf[last]) >> 15)) >> 15;
}

int main(void) {
  static const uint32_t cfs[] = {160, 220, 221, 240, 480, 96, 32};
  long bad = 0, n_t = 0;
  for (long t = 0; t < 400000; ++t) {
    uint32_t cf = cfs[rnd() % 7];
    int n = 1 + rnd() % 33; if (t % 7 == 0) n = 1 + rnd() % 160;
    if ((uint32_t)n > cf) n = cf; int off = rnd() % (cf - n + 1);
    int16_t sv = (int16_t)(rnd() % 4 == 0 ? 0 : (int16_t)rnd()), ev = rnd() % 3 == 0 ? sv : (rnd() % 5 == 0 ? 0 : (int16_t)rnd());
    if (t % 3 == 0) { sv = (int16_t)(rnd() % 32768); ev = (int16_t)(rnd() % 32768); }
    uint16_t es = rnd() % 32768, ee = rnd() % 4 == 0 ? es : rnd() % 32768;
    int32_t src[N], d1[N], d2[N];
    for (int i = 0; i < n; ++i) { src[i] = (int16_t)rnd(); d1[i] = d2[i] = (int32_t)rnd() >> 8; }
    int32_t r1 = ref_mix(d1, src, n, sv, ev, es, ee, off, cf), r2 = new_mix(d2, src, n, sv, ev, es, ee, off, cf);
    n_t++;
    if (r1 != r2 || memcmp(d1, d2, n * 4)) { if (bad++ < 5) printf("MISMATCH t=%ld n=%d cf=%u off=%d sv=%d ev=%d es=%u ee=%u\n", t, n, cf, off, sv, ev, es, ee); }
  }
  printf("mixkern_test: %ld cases, %ld mismatches (%s path)\n", n_t, bad,
#ifdef MUSY_HAVE_NEON
         "NEON(shim)"
#else
         "scalar"
#endif
  );
  return bad != 0;
}
