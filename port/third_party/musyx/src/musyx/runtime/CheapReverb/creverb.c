/* ---------------------------------------








   ---------------------------------------
*/
#include "musyx/musyx.h"
#include "musyx/sal.h"
#include <float.h>
#include <math.h>
#include <string.h>

#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#endif

static void DLsetdelay(_SND_REVSTD_DELAYLINE *dl, s32 lag) {
  dl->outPoint = dl->inPoint - (lag * sizeof(f32));
  while (dl->outPoint < 0) {
    dl->outPoint += dl->length;
  }
}

static void DLcreate(_SND_REVSTD_DELAYLINE *dl, s32 len) {
  dl->length = (s32)len * sizeof(f32);
  dl->inputs = (f32 *)salMalloc(len * sizeof(f32));
  memset(dl->inputs, 0, len * sizeof(len));
  dl->lastOutput = 0.f;
  DLsetdelay(dl, len >> 1);
  dl->inPoint = 0;
  dl->outPoint = 0;
}

static void DLdelete(_SND_REVSTD_DELAYLINE *dl) { salFree(dl->inputs); }

bool ReverbSTDCreate(_SND_REVSTD_WORK *rv, float coloration, float time, float mix, float damping,
                     float predelay) {
  static u32 lens[4] = {1789, 1999, 433, 149};
  u8 k;
  u8 i;

  if ((coloration < 0.f || coloration > 1.f) || (time < .01f || time > 10.f) ||
      (mix < 0.f || mix > 1.f) || (damping < 0.f || damping > 1.f) ||
      (predelay < 0.f || predelay > 0.1f)) {
    return FALSE;
  }

  memset(rv, 0, sizeof(_SND_REVSTD_WORK));
  for (i = 0; i < 3; ++i) {
    for (k = 0; k < 2; ++k) {
      DLcreate(&rv->C[k + i * 2], lens[k] + 2);
      DLsetdelay(&rv->C[k + i * 2], lens[k]);
      rv->combCoef[k + i * 2] = powf(10.f, (int)(lens[k] * -3) / (time * 32000.f));
    }
    for (k = 0; k < 2; ++k) {
      DLcreate(&rv->AP[k + i * 2], lens[k + 2] + 2);
      DLsetdelay(&rv->AP[k + i * 2], lens[k + 2]);
    }
    rv->lpLastout[i] = 0.f;
  }

  rv->allPassCoeff = coloration;
  rv->level = mix;
  rv->damping = damping;
  if (rv->damping < 0.05f) {
    rv->damping = 0.05f;
  }

  rv->damping = 1.f - (rv->damping * 0.8f + 0.05f);

  if (predelay != 0.f) {
    rv->preDelayTime = (int)(predelay * 32000.f);
    for (k = 0; k < 3; ++k) {
      rv->preDelayLine[k] = salMalloc(rv->preDelayTime << 2);
      memset(rv->preDelayLine[k], 0, rv->preDelayTime << 2);
      rv->preDelayPtr[k] = rv->preDelayLine[k];
    }
  } else {
    rv->preDelayTime = 0;
    for (k = 0; k < 3; ++k) {
      rv->preDelayPtr[k] = NULL;
      rv->preDelayLine[k] = NULL;
    }
  }

  return TRUE;
}

bool ReverbSTDModify(_SND_REVSTD_WORK *rv, float coloration, float time, float mix, float damping,
                     float predelay) {
  unsigned char i; // r31

  if ((coloration < 0.f || coloration > 1.f) || (time < .01f || time > 10.f) ||
      (mix < 0.f || mix > 1.f) || (damping < 0.f || damping > 1.f) ||
      (predelay < 0.f || predelay > 100.f)) {
    return FALSE;
  }

  rv->allPassCoeff = coloration;
  rv->level = mix;
  rv->damping = damping;
  if (rv->damping < 0.05f) {
    rv->damping = 0.05;
  }

  rv->damping = 1.f - (rv->damping * 0.8f + 0.05f);

  for (i = 0; i < 6; ++i) {
    DLdelete(&rv->AP[i]);
  }

  for (i = 0; i < 6; ++i) {
    DLdelete(&rv->C[i]);
  }

  if (rv->preDelayTime != 0) {
    for (i = 0; i < 3; ++i) {
      salFree(rv->preDelayLine[i]);
    }
  }

  return ReverbSTDCreate(rv, coloration, time, mix, damping, predelay);
}

#ifdef __MWERKS__
static const float value0_3 = 0.3f;
static const float value0_6 = 0.6f;
static const double i2fMagic = 4.503601774854144E15;
/* clang-format off */
static asm void HandleReverb(long* sptr, struct _SND_REVSTD_WORK* rv) {
#if 1
  nofralloc
  stwu r1, -0x90(r1)
  stmw r17, 8(r1)
  stfd f14, 0x58(r1)
  stfd f15, 0x60(r1)
  stfd f16, 0x68(r1)
  stfd f17, 0x70(r1)
  stfd f18, 0x78(r1)
  stfd f19, 0x80(r1)
  stfd f20, 0x88(r1)
  lis r31, value0_3@ha
  lfs f6, value0_3@l(r31)
  lis r31, value0_6@ha
  lfs f9, value0_6@l(r31)
  lis r31, i2fMagic@ha
  lfd f5, i2fMagic@l(r31)
  lfs f2, 0xf0(r4)
  lfs f11, 0x11c(r4)
  lfs f8, 0x118(r4)
  fmuls f3, f8, f9
  fsubs f4, f9, f3
  lis r30, 0x4330
  stw r30, 0x50(r1)
  li r5, 0
  
lbl_803B56C8:
  slwi r31, r5, 3
  add r31, r31, r4
  lfs f19, 0xf4(r31)
  lfs f20, 0xf8(r31)
  slwi r31, r5, 2
  add r31, r31, r4
  lfs f7, 0x10c(r31)
  lwz r27, 0x124(r31)
  lwz r28, 0x130(r31)
  lwz r31, 0x120(r4)
  addi r22, r31, -1
  slwi r22, r22, 2
  add r22, r22, r27
  cmpwi cr7, r31, 0
  mulli r31, r5, 0x28
  addi r29, r4, 0x78
  add r29, r29, r31
  addi r30, r4, 0
  add r30, r30, r31
  lwz r21, 0(r29)
  lwz r20, 4(r29)
  lwz r19, 0x14(r29)
  lwz r18, 0x18(r29)
  lfs f15, 0x10(r29)
  lfs f16, 0x24(r29)
  lwz r26, 8(r29)
  lwz r25, 0x1c(r29)
  lwz r7, 0xc(r29)
  lwz r8, 0x20(r29)
  lwz r12, 0(r30)
  lwz r11, 4(r30)
  lwz r10, 0x14(r30)
  lwz r9, 0x18(r30)
  lfs f17, 0x10(r30)
  lfs f18, 0x24(r30)
  lwz r24, 8(r30)
  lwz r23, 0x1c(r30)
  lwz r17, 0xc(r30)
  lwz r6, 0x20(r30)
  lwz r30, 0(r3)
  xoris r30, r30, 0x8000
  stw r30, 0x54(r1)
  lfd f12, 0x50(r1)
  fsubs f12, f12, f5
  li r31, 0x9f
  mtctr r31

lbl_803B5780:
  fmr f13, f12
  beq cr7, lbl_803B57A0
  lfs f13, 0(r28)
  addi r28, r28, 4
  cmpw r28, r22
  stfs f12, -4(r28)
  bne+ lbl_803B57A0
  mr r28, r27
  
lbl_803B57A0:

  fmadds f8, f19, f15, f13
  lwzu r29, 4(r3)
  fmadds f9, f20, f16, f13
  stfsx f8, r7, r21
  addi r21, r21, 4
  stfsx f9, r8, r19
  lfsx f14, r7, r20
  addi r20, r20, 4
  lfsx f16, r8, r18
  cmpw r21, r26
  cmpw cr1, r20, r26
  addi r19, r19, 4
  addi r18, r18, 4
  fmr f15, f14
  cmpw cr5, r19, r25
  fadds f14, f14, f16
  cmpw cr6, r18, r25
  bne+ lbl_803B57EC
  li r21, 0

lbl_803B57EC:
  xoris r29, r29, 0x8000
  fmadds f9, f2, f17, f14
  bne+ cr1, lbl_803B57FC
  li r20, 0

lbl_803B57FC:
  stw r29, 0x54(r1)
  bne+ cr5, lbl_803B5808
  li r19, 0

lbl_803B5808:
  stfsx f9, r17, r12
  fnmsubs f14, f2, f9, f17
  addi r12, r12, 4
  bne+ cr6, lbl_803B581C
  li r18, 0

lbl_803B581C:
  lfsx f17, r17, r11
  cmpw cr5, r12, r24
  addi r11, r11, 4
  cmpw cr6, r11, r24
  bne+ cr5, lbl_803B5834
  li r12, 0

lbl_803B5834:
  bne+ cr6, lbl_803B583C
  li r11, 0

lbl_803B583C:
  fmuls f14, f14, f6
  lfd f10, 0x50(r1)
  fmadds f14, f11, f7, f14
  fmadds f9, f2, f18, f14
  fmr f7, f14
  stfsx f9, r6, r10
  fnmsubs f14, f2, f9, f18
  fmuls f8, f4, f12
  lfsx f18, r6, r9
  addi r10, r10, 4
  addi r9, r9, 4
  fmadds f14, f3, f14, f8
  cmpw cr5, r10, r23
  cmpw cr6, r9, r23
  fctiwz f14, f14
  bne+ cr5, lbl_803B5880
  li r10, 0

lbl_803B5880:
  bne+ cr6, lbl_803B5888
  li r9, 0

lbl_803B5888:
  li r31, -4
  fsubs f12, f10, f5
  stfiwx f14, r3, r31
  bdnz lbl_803B5780
  fmr f13, f12
  beq cr7, lbl_803B58B8
  lfs f13, 0(r28)
  addi r28, r28, 4
  cmpw r28, r22
  stfs f12, -4(r28)
  bne+ lbl_803B58B8
  mr r28, r27

lbl_803B58B8:
  fmadds f8, f19, f15, f13
  fmadds f9, f20, f16, f13
  stfsx f8, r7, r21
  addi r21, r21, 4
  stfsx f9, r8, r19
  lfsx f14, r7, r20
  addi r20, r20, 4
  lfsx f16, r8, r18
  cmpw r21, r26
  cmpw cr1, r20, r26
  addi r19, r19, 4
  addi r18, r18, 4
  fmr f15, f14
  cmpw cr5, r19, r25
  fadds f14, f14, f16
  cmpw cr6, r18, r25
  bne+ lbl_803B5900
  li r21, 0

lbl_803B5900:
  fmadds f9, f2, f17, f14
  bne+ cr1, lbl_803B590C
  li r20, 0

lbl_803B590C:
  bne+ cr5, lbl_803B5914
  li r19, 0

lbl_803B5914:
  stfsx f9, r17, r12
  fnmsubs f14, f2, f9, f17
  addi r12, r12, 4
  bne+ cr6, lbl_803B5928
  li r18, 0

lbl_803B5928:
  lfsx f17, r17, r11
  cmpw cr5, r12, r24
  addi r11, r11, 4
  cmpw cr6, r11, r24
  bne+ cr5, lbl_803B5940
  li r12, 0

lbl_803B5940:
  bne+ cr6, lbl_803B5948
  li r11, 0

lbl_803B5948:

  fmuls f14, f14, f6
  fmadds f14, f11, f7, f14
  mulli r31, r5, 0x28
  fmadds f9, f2, f18, f14
  fmr f7, f14
  addi r29, r4, 0x78
  add r29, r29, r31
  stfsx f9, r6, r10
  fnmsubs f14, f2, f9, f18
  fmuls f8, f4, f12
  lfsx f18, r6, r9
  addi r10, r10, 4
  
  addi r9, r9, 4  
  fmadds f14, f3, f14, f8
  cmpw cr5, r10, r23
  cmpw cr6, r9, r23
  
  fctiwz f14, f14
  bne+ cr5, lbl_803B5994
  li r10, 0

lbl_803B5994:
  bne+ cr6, lbl_803B599C
  li r9, 0

lbl_803B599C:
  addi r30, r4, 0
  add r30, r30, r31
  stfiwx f14, r0, r3
  stw r21, 0(r29)
  stw r20, 4(r29)
  stw r19, 0x14(r29)
  stw r18, 0x18(r29)
  addi r3, r3, 4
  stfs f15, 0x10(r29)
  stfs f16, 0x24(r29)
  slwi r31, r5, 2
  add r31, r31, r4
  addi r5, r5, 1
  stw r12, 0(r30)
  stw r11, 4(r30)
  stw r10, 0x14(r30)
  stw r9, 0x18(r30)
  cmpwi r5, 3
  stfs f17, 0x10(r30)
  stfs f18, 0x24(r30)
  stfs f7, 0x10c(r31)
  stw r28, 0x130(r31)
  bne lbl_803B56C8
  lfd f14, 0x58(r1)
  lfd f15, 0x60(r1)
  lfd f16, 0x68(r1)
  lfd f17, 0x70(r1)
  lfd f18, 0x78(r1)
  lfd f19, 0x80(r1)
  lfd f20, 0x88(r1)
  lmw r17, 8(r1)
  addi r1, r1, 0x90

  blr
#endif
}
/* clang-format on */
#else
/* tk_audio: flush denormals to zero in the reverb feedback state.  A decayed tail otherwise runs through subnormal floats (34x slower per call on the
 * host x87, and subnormal operands are slow on the Vita's VFP too).  The output is truncated to s32 and the dropped values are < 1.2e-38, so the
 * mixed PCM is unchanged (checked by hashing the whole PCM stream before/after).
 * On Vita / ARM NEON, hardware FPSCR.FZ (melee_fpu_thread_init) and NEON flush denormals in hardware, so revFtz is a no-op. */
#if defined(__vita__) || defined(__ARM_NEON) || defined(__ARM_NEON__)
static inline f32 revFtz(f32 v) { return v; }
#else
static inline f32 revFtz(f32 v) { return (v > -1.17549435e-38f && v < 1.17549435e-38f) ? 0.0f : v; }
#endif

static f32 DLreadSample(_SND_REVSTD_DELAYLINE *dl) {
  f32 sample = dl->inputs[dl->outPoint / (s32)sizeof(f32)];
  dl->outPoint += sizeof(f32);
  if (dl->outPoint >= dl->length) {
    dl->outPoint = 0;
  }
  dl->lastOutput = sample;
  return sample;
}

static void DLwriteSample(_SND_REVSTD_DELAYLINE *dl, f32 sample) {
  dl->inputs[dl->inPoint / (s32)sizeof(f32)] = revFtz(sample);
  dl->inPoint += sizeof(f32);
  if (dl->inPoint >= dl->length) {
    dl->inPoint = 0;
  }
}

static f32 HandlePreDelay(_SND_REVSTD_WORK *rv, s32 channel, f32 sample) {
  f32 *ptr;
  f32 *end;
  f32 delayed;

  if (rv->preDelayTime == 0) {
    return sample;
  }

  ptr = rv->preDelayPtr[channel];
  delayed = *ptr;
  *ptr = sample;
  ++ptr;
  end = rv->preDelayLine[channel] + rv->preDelayTime;
  if (ptr >= end) {
    ptr = rv->preDelayLine[channel];
  }
  rv->preDelayPtr[channel] = ptr;
  return delayed;
}

static void HandleReverbChannel(s32 *sptr, _SND_REVSTD_WORK *rv, s32 k) {
  f32 dampWet = rv->level * 0.6f;
  f32 dampDry = 0.6f - dampWet;
  _SND_REVSTD_DELAYLINE *comb0 = &rv->C[k * 2];
  _SND_REVSTD_DELAYLINE *comb1 = &rv->C[k * 2 + 1];
  _SND_REVSTD_DELAYLINE *allpass0 = &rv->AP[k * 2];
  _SND_REVSTD_DELAYLINE *allpass1 = &rv->AP[k * 2 + 1];
  s32 i;

  for (i = 0; i < 160; ++i) {
    f32 sample = (f32)sptr[i];
    f32 delayed = HandlePreDelay(rv, k, sample);
    f32 comb0Last;
    f32 comb1Last;
    f32 allpass0Last;
    f32 allpass1Last;
    f32 combSum;
    f32 allpass0Input;
    f32 allpass1Input;
    f32 lowPass;
    f32 allPass;

    DLwriteSample(comb0, rv->combCoef[k * 2] * comb0->lastOutput + delayed);
    DLwriteSample(comb1, rv->combCoef[k * 2 + 1] * comb1->lastOutput + delayed);
    comb0Last = DLreadSample(comb0);
    comb1Last = DLreadSample(comb1);
    combSum = comb0Last + comb1Last;

    allpass0Last = allpass0->lastOutput;
    allpass0Input = rv->allPassCoeff * allpass0Last + combSum;
    DLwriteSample(allpass0, allpass0Input);
    lowPass = allpass0Last - rv->allPassCoeff * allpass0Input;
    DLreadSample(allpass0);

    lowPass *= 0.3f;
    rv->lpLastout[k] = revFtz(rv->damping * rv->lpLastout[k] + lowPass);

    allpass1Last = allpass1->lastOutput;
    allpass1Input = rv->allPassCoeff * allpass1Last + rv->lpLastout[k];
    DLwriteSample(allpass1, allpass1Input);
    allPass = allpass1Last - rv->allPassCoeff * allpass1Input;
    DLreadSample(allpass1);

    sptr[i] = (s32)(dampDry * sample + dampWet * allPass);
  }
}

#if defined(__ARM_NEON) || defined(__ARM_NEON__)
static inline float32x4_t revstdLoad3f(f32 a, f32 b, f32 c) {
  float32x4_t v = vdupq_n_f32(0.0f);
  v = vsetq_lane_f32(a, v, 0);
  v = vsetq_lane_f32(b, v, 1);
  v = vsetq_lane_f32(c, v, 2);
  return v;
}

#define REVSTD_DL3_WRITE(buf, idx, len, vec) \
  do { \
    (buf)[0][(idx)[0]] = vgetq_lane_f32((vec), 0); \
    if (++(idx)[0] >= (len)[0]) (idx)[0] = 0; \
    (buf)[1][(idx)[1]] = vgetq_lane_f32((vec), 1); \
    if (++(idx)[1] >= (len)[1]) (idx)[1] = 0; \
    (buf)[2][(idx)[2]] = vgetq_lane_f32((vec), 2); \
    if (++(idx)[2] >= (len)[2]) (idx)[2] = 0; \
  } while (0)

#define REVSTD_DL3_READ(buf, idx, len, outVec) \
  do { \
    (outVec) = revstdLoad3f((buf)[0][(idx)[0]], (buf)[1][(idx)[1]], (buf)[2][(idx)[2]]); \
    if (++(idx)[0] >= (len)[0]) (idx)[0] = 0; \
    if (++(idx)[1] >= (len)[1]) (idx)[1] = 0; \
    if (++(idx)[2] >= (len)[2]) (idx)[2] = 0; \
  } while (0)

static void HandleReverb(s32 *sptr, _SND_REVSTD_WORK *rv) {
  s32 *left = sptr;
  s32 *right = sptr + 160;
  s32 *surround = sptr + 320;
  const f32 dampWet = rv->level * 0.6f;
  const f32 dampDry = 0.6f - dampWet;
  const float32x4_t vDampWet = vdupq_n_f32(dampWet);
  const float32x4_t vDampDry = vdupq_n_f32(dampDry);
  const float32x4_t vApCoeff = vdupq_n_f32(rv->allPassCoeff);
  const float32x4_t vDamping = vdupq_n_f32(rv->damping);
  const float32x4_t v0_3 = vdupq_n_f32(0.3f);
  const float32x4_t vCombCoef0 = revstdLoad3f(rv->combCoef[0], rv->combCoef[2], rv->combCoef[4]);
  const float32x4_t vCombCoef1 = revstdLoad3f(rv->combCoef[1], rv->combCoef[3], rv->combCoef[5]);
  const s32 preDelayTime = rv->preDelayTime;
  f32 *c0Buf[3], *c1Buf[3];
  f32 *ap0Buf[3], *ap1Buf[3];
  s32 c0In[3], c0Out[3], c0Len[3];
  s32 c1In[3], c1Out[3], c1Len[3];
  s32 ap0In[3], ap0Out[3], ap0Len[3];
  s32 ap1In[3], ap1Out[3], ap1Len[3];
  f32 *pdPtr[3], *pdEnd[3];
  float32x4_t vC0Last, vC1Last;
  float32x4_t vAp0Last, vAp1Last;
  float32x4_t vLpLast;
  s32 k, i;

  for (k = 0; k < 3; ++k) {
    _SND_REVSTD_DELAYLINE *c0 = &rv->C[k * 2];
    _SND_REVSTD_DELAYLINE *c1 = &rv->C[k * 2 + 1];
    _SND_REVSTD_DELAYLINE *ap0 = &rv->AP[k * 2];
    _SND_REVSTD_DELAYLINE *ap1 = &rv->AP[k * 2 + 1];
    c0Buf[k] = c0->inputs; c0In[k] = c0->inPoint >> 2; c0Out[k] = c0->outPoint >> 2; c0Len[k] = c0->length >> 2;
    c1Buf[k] = c1->inputs; c1In[k] = c1->inPoint >> 2; c1Out[k] = c1->outPoint >> 2; c1Len[k] = c1->length >> 2;
    ap0Buf[k] = ap0->inputs; ap0In[k] = ap0->inPoint >> 2; ap0Out[k] = ap0->outPoint >> 2; ap0Len[k] = ap0->length >> 2;
    ap1Buf[k] = ap1->inputs; ap1In[k] = ap1->inPoint >> 2; ap1Out[k] = ap1->outPoint >> 2; ap1Len[k] = ap1->length >> 2;
    pdPtr[k] = rv->preDelayPtr[k];
    pdEnd[k] = rv->preDelayLine[k] + preDelayTime;
  }

  vC0Last = revstdLoad3f(rv->C[0].lastOutput, rv->C[2].lastOutput, rv->C[4].lastOutput);
  vC1Last = revstdLoad3f(rv->C[1].lastOutput, rv->C[3].lastOutput, rv->C[5].lastOutput);
  vAp0Last = revstdLoad3f(rv->AP[0].lastOutput, rv->AP[2].lastOutput, rv->AP[4].lastOutput);
  vAp1Last = revstdLoad3f(rv->AP[1].lastOutput, rv->AP[3].lastOutput, rv->AP[5].lastOutput);
  vLpLast = revstdLoad3f(rv->lpLastout[0], rv->lpLastout[1], rv->lpLastout[2]);

  for (i = 0; i < 160; ++i) {
    int32x4_t sIn = vdupq_n_s32(0);
    float32x4_t sample, delayed, combSum, apIn, lowPass, allPass, outF;
    int32x4_t outS;

    sIn = vsetq_lane_s32(left[i], sIn, 0);
    sIn = vsetq_lane_s32(right[i], sIn, 1);
    sIn = vsetq_lane_s32(surround[i], sIn, 2);
    sample = vcvtq_f32_s32(sIn);

    if (preDelayTime == 0) {
      delayed = sample;
    } else {
      delayed = revstdLoad3f(*pdPtr[0], *pdPtr[1], *pdPtr[2]);
      *pdPtr[0] = vgetq_lane_f32(sample, 0);
      if (++pdPtr[0] >= pdEnd[0]) pdPtr[0] = rv->preDelayLine[0];
      *pdPtr[1] = vgetq_lane_f32(sample, 1);
      if (++pdPtr[1] >= pdEnd[1]) pdPtr[1] = rv->preDelayLine[1];
      *pdPtr[2] = vgetq_lane_f32(sample, 2);
      if (++pdPtr[2] >= pdEnd[2]) pdPtr[2] = rv->preDelayLine[2];
    }

    REVSTD_DL3_WRITE(c0Buf, c0In, c0Len, vmlaq_f32(delayed, vCombCoef0, vC0Last));
    REVSTD_DL3_WRITE(c1Buf, c1In, c1Len, vmlaq_f32(delayed, vCombCoef1, vC1Last));
    REVSTD_DL3_READ(c0Buf, c0Out, c0Len, vC0Last);
    REVSTD_DL3_READ(c1Buf, c1Out, c1Len, vC1Last);
    combSum = vaddq_f32(vC0Last, vC1Last);

    apIn = vmlaq_f32(combSum, vApCoeff, vAp0Last);
    REVSTD_DL3_WRITE(ap0Buf, ap0In, ap0Len, apIn);
    lowPass = vmlsq_f32(vAp0Last, vApCoeff, apIn);
    REVSTD_DL3_READ(ap0Buf, ap0Out, ap0Len, vAp0Last);

    lowPass = vmulq_f32(lowPass, v0_3);
    vLpLast = vmlaq_f32(lowPass, vDamping, vLpLast);

    apIn = vmlaq_f32(vLpLast, vApCoeff, vAp1Last);
    REVSTD_DL3_WRITE(ap1Buf, ap1In, ap1Len, apIn);
    allPass = vmlsq_f32(vAp1Last, vApCoeff, apIn);
    REVSTD_DL3_READ(ap1Buf, ap1Out, ap1Len, vAp1Last);

    outF = vmlaq_f32(vmulq_f32(vDampDry, sample), vDampWet, allPass);
    outS = vcvtq_s32_f32(outF);
    left[i] = vgetq_lane_s32(outS, 0);
    right[i] = vgetq_lane_s32(outS, 1);
    surround[i] = vgetq_lane_s32(outS, 2);
  }

  rv->C[0].lastOutput = vgetq_lane_f32(vC0Last, 0);
  rv->C[2].lastOutput = vgetq_lane_f32(vC0Last, 1);
  rv->C[4].lastOutput = vgetq_lane_f32(vC0Last, 2);
  rv->C[1].lastOutput = vgetq_lane_f32(vC1Last, 0);
  rv->C[3].lastOutput = vgetq_lane_f32(vC1Last, 1);
  rv->C[5].lastOutput = vgetq_lane_f32(vC1Last, 2);
  rv->AP[0].lastOutput = vgetq_lane_f32(vAp0Last, 0);
  rv->AP[2].lastOutput = vgetq_lane_f32(vAp0Last, 1);
  rv->AP[4].lastOutput = vgetq_lane_f32(vAp0Last, 2);
  rv->AP[1].lastOutput = vgetq_lane_f32(vAp1Last, 0);
  rv->AP[3].lastOutput = vgetq_lane_f32(vAp1Last, 1);
  rv->AP[5].lastOutput = vgetq_lane_f32(vAp1Last, 2);
  rv->lpLastout[0] = vgetq_lane_f32(vLpLast, 0);
  rv->lpLastout[1] = vgetq_lane_f32(vLpLast, 1);
  rv->lpLastout[2] = vgetq_lane_f32(vLpLast, 2);

  for (k = 0; k < 3; ++k) {
    rv->C[k * 2].inPoint = c0In[k] << 2;
    rv->C[k * 2].outPoint = c0Out[k] << 2;
    rv->C[k * 2 + 1].inPoint = c1In[k] << 2;
    rv->C[k * 2 + 1].outPoint = c1Out[k] << 2;
    rv->AP[k * 2].inPoint = ap0In[k] << 2;
    rv->AP[k * 2].outPoint = ap0Out[k] << 2;
    rv->AP[k * 2 + 1].inPoint = ap1In[k] << 2;
    rv->AP[k * 2 + 1].outPoint = ap1Out[k] << 2;
    if (preDelayTime != 0) {
      rv->preDelayPtr[k] = pdPtr[k];
    }
  }
}
#undef REVSTD_DL3_WRITE
#undef REVSTD_DL3_READ
#else
static void HandleReverb(s32 *sptr, _SND_REVSTD_WORK *rv) {
  HandleReverbChannel(sptr, rv, 0);
  HandleReverbChannel(sptr + 160, rv, 1);
  HandleReverbChannel(sptr + 320, rv, 2);
}
#endif
#endif

#if MUSY_TARGET == MUSY_TARGET_DOLPHIN
void ReverbSTDCallback(s32 *left, s32 *, s32 *, _SND_REVSTD_WORK *rv) {
#else
void ReverbSTDCallback(s32 *left, s32 *right, s32 *surround, _SND_REVSTD_WORK *rv) {
  // TODO: i don't know why this is necessary yet...
  u8 i;
  for (i = 0; i < 6; ++i) {
    if (rv->AP[i].inputs == NULL || rv->C[i].inputs == NULL) {
      return;
    }
  }
  (void)right;
  (void)surround;
#endif
  HandleReverb(left, rv);
}

void ReverbSTDFree(_SND_REVSTD_WORK *rv) {
  u8 i; // r31
  for (i = 0; i < 6; ++i) {
    DLdelete(&rv->AP[i]);
  }
  for (i = 0; i < 6; ++i) {
    DLdelete(&rv->C[i]);
  }
  if (rv->preDelayTime != 0) {
    for (i = 0; i < 3; ++i) {
      salFree(rv->preDelayLine[i]);
    }
  }
}
