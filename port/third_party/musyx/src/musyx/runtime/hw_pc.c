#include "musyx/platform.h"

#include "hw_pc_decode.h"
#include "hw_pc_internal.h"
#include "hw_pc_mixkern.h"
#include <math.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "musyx/adsr.h"
#include "musyx/assert.h"
#include "musyx/hardware.h"
#include "musyx/musyx.h"
#include "musyx/sal.h"
#include "musyx/synth.h"

/* tk_audio: host-only cycle profile (MP5_AUDIO_STATS=2 prints it at exit); compiled out on ARM. */
#if defined(__i386__) || defined(__x86_64__)
#define MUSY_PROF 1
enum { P_RESAMPLE, P_ITD, P_MIXRAMP, P_DEPOP, P_INPUTS, P_AUXCB, P_OUT, P_TOTAL, P_VOICES, P_N };
static unsigned long long profCyc[P_N], profCnt[P_N];
static int profOn = -1;
static inline unsigned long long profNow(void) { return __builtin_ia32_rdtsc(); }
#define PROF_BEGIN(id) unsigned long long prof_t_##id = profOn > 0 ? profNow() : 0
#define PROF_END(id, n) do { if (profOn > 0) { profCyc[id] += profNow() - prof_t_##id; profCnt[id] += (n); } } while (0)
static unsigned long long cbCyc[5], cbCnt[5], cbSilentCyc[5], cbSilentCnt[5];
static void profReport(void) {
  static const char *cn[5] = {"ReverbHI","ReverbSTD","Chorus","Delay","other"};
  for (int i = 0; i < 5; ++i)
    if (cbCnt[i]) fprintf(stderr, "MUSY_PROF aux %-10s calls=%llu Mcyc=%.1f  of which silent-input calls=%llu Mcyc=%.1f\n", cn[i], cbCnt[i], cbCyc[i] / 1e6, cbSilentCnt[i], cbSilentCyc[i] / 1e6);
  static const char *nm[P_N] = {"resample","itd","mixRamp(11ch)","depop","inputs","auxcb(reverb)","output","salCtrlDsp total","voices"};
  for (int i = 0; i < P_N; ++i)
    if (profCnt[i]) fprintf(stderr, "MUSY_PROF %-18s cycles/call-avg(ctrl)=%9.0f  calls=%llu  total_Mcyc=%.1f\n", nm[i],
                            (double)profCyc[i] / profCnt[P_TOTAL], profCnt[i], profCyc[i] / 1e6);
}
static void profInit(void) {
  const char *e = getenv("MP5_AUDIO_STATS");
  profOn = e && *e == '2';
  if (profOn) atexit(profReport);
}
#else
#define PROF_BEGIN(id)
#define PROF_END(id, n)
#endif

// Audio parameters
#define SAL_SAMPLES_PER_FRAME SAL_PC_MAX_FRAMES
#define SAL_SUBFRAMES 5
static u32 cycleFrames;
static u32 segmentOffset[SAL_SUBFRAMES + 1];
static u64 cycleTick;
static s32 effectHistory[8][2][2][3][32];
static s32 studioHistory[8][7][5][2];
static s32 rearMain[8][2][2][SAL_PC_MAX_FRAMES];
static s32 legacyWork[3][160];
static s32 adaptedWork[5][SAL_PC_MAX_FRAMES];

/* Detached, bounded stop tails: no decoder/sample pointer survives hwOff, and
 * reusing a voice cannot truncate the preceding generation's ramp. */
#define DEPOP_RING 1024
static s32 depop[8][11][DEPOP_RING];
static s32 lastContribution[SYNTH_MAX_VOICES][11];
static u32 depopCursor, renderOffset;
/* Cycles left in which depop[studio] can hold a non-zero entry (entries land at most two cycles ahead); lets the per-cycle drain skip a clean studio. */
static u8 depopPending[8];

void salPCBeginCycle(u64 tick) {
  cycleTick = tick;
  u32 rate = salPCMixRate();
  u64 begin = salPCBoundary(tick, rate);
  for (u32 i = 0; i <= 5; ++i)
    segmentOffset[i] = (u32)(salPCBoundary(tick + i, rate) - begin);
  cycleFrames = segmentOffset[5];
}

static void resetStudioHistory(u8 studio) {
  memset(effectHistory[studio], 0, sizeof(effectHistory[studio]));
  memset(studioHistory[studio], 0, sizeof(studioHistory[studio]));
}
#define POLYPHASE_PHASES 128
#define POLYPHASE_TAPS SAL_PC_RATE_TAPS
#define POLYPHASE_SCALE (1 << 23)
typedef struct VoiceResamplerState {
  MusyPCMReader reader;
  u32 phase;
  s16 history[POLYPHASE_TAPS];
  u32 historyIndex;
  u8 tail;
  u8 adpcmWithin;
  u8 adpcmSafe32;
  u32 adpcmBlockOffset;
  s16 itdHistory[128];
  u32 itdIndex;
  u32 itdDelay[2];
} VoiceResamplerState;

typedef struct AuxBusGate {
  SND_AUX_CALLBACK lastCallback;
  void *lastUser;
  u32 quiet;
  u32 hold;
} AuxBusGate;
static AuxBusGate auxGate[8][2];

static VoiceResamplerState voiceResampler[SYNTH_MAX_VOICES];
static s32 polyphaseTable[POLYPHASE_PHASES][POLYPHASE_TAPS];
static u8 resampleTablesInitialized = 0;

// Mix accumulation buffers
static s32 mixBufferL[SAL_SAMPLES_PER_FRAME];
static s32 mixBufferR[SAL_SAMPLES_PER_FRAME];
static s32 mixBufferRear[2][SAL_SAMPLES_PER_FRAME];
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
static s32 filterState[SYNTH_MAX_VOICES];
#endif

#define SURROUND_DOWNMIX_GAIN 23170

static inline s16 clamp16(s32 v) {
  if (v > 32767)
    return 32767;
  if (v < -32768)
    return -32768;
  return (s16)v;
}

static double sincUnit(double x) {
  if (fabs(x) < 1e-12)
    return 1.0;
  const double pix = x * M_PI;
  return sin(pix) / pix;
}

static double hammingWindow(double x) {
  x = CLAMP(x, -1.0, 1.0) * M_PI;
  return 0.54 + 0.46 * cos(x);
}

static double resampleKernel(double x, double fc) {
  const double wScale = 2.0 / POLYPHASE_TAPS;
  return hammingWindow(x * wScale) * sincUnit(x * fc);
}

static void initResampleTables(void) {
  if (resampleTablesInitialized)
    return;
  const double base = 1.0 - (double)POLYPHASE_TAPS / 2.0;
  for (u32 phase = 0; phase < POLYPHASE_PHASES; ++phase) {
    double coefficients[POLYPHASE_TAPS], sum = 0;
    const double frac = ((double)phase + 0.5) / POLYPHASE_PHASES;
    const double start = base - frac;
    for (u32 tap = 0; tap < POLYPHASE_TAPS; ++tap) {
      const double coeff = resampleKernel(start + tap, 1.0);
      coefficients[tap] = coeff;
      sum += coeff;
    }
    s32 total = 0;
    for (u32 tap = 0; tap < POLYPHASE_TAPS; ++tap) {
      s32 value = (s32)lround(coefficients[tap] / sum * POLYPHASE_SCALE);
      polyphaseTable[phase][tap] = value;
      total += value;
    }
    polyphaseTable[phase][POLYPHASE_TAPS / 2] += POLYPHASE_SCALE - total;
  }
  resampleTablesInitialized = 1;
}

const s32 *salPCRateCoefficients(u32 inputRate, u32 outputRate, u32 fraction) {
  return polyphaseTable[fraction >> 9];
}

/* Envelope of the current segment, shared by the 11 channel mixes (it does not depend on the channel). */
static s32 envBuf[SAL_SAMPLES_PER_FRAME];

/* Same result as the original per-sample loop (see hw_pc_mixkern.h): returns the last sample's contribution. */
static s32 mixRampChannel(s32 *dest, const s32 *src, int nSamples, s16 startVol, s16 endVol, int frameOffset) {
  if (!dest || (!startVol && !endVol) || nSamples <= 0)
    return 0;
  const s32 last = nSamples - 1;
  s32 lastVol;
  if (startVol == endVol) {
    lastVol = startVol;
    if (envBuf[0] == envBuf[last]) { /* a flat envelope has the same value in every sample */
      const s32 mixVol = (lastVol * envBuf[0]) >> 15;
      musyMixFlat(dest, src, mixVol, nSamples);
      return (src[last] * mixVol) >> 15;
    }
    musyMixFlatVol(dest, src, lastVol, envBuf, nSamples);
  } else {
    s32 vol[SAL_SAMPLES_PER_FRAME];
    musyRampFill(vol, nSamples, startVol, endVol, (u32)frameOffset, cycleFrames);
    lastVol = vol[last];
    musyMixRamp(dest, src, vol, envBuf, nSamples);
  }
  return (src[last] * ((lastVol * envBuf[last]) >> 15)) >> 15;
}

static void retireContribution(DSPvoice *voice) {
  s32 *last = lastContribution[voice - dspVoice];
  depopPending[voice->studio] = 3;
  const u32 frames = (salPCMixRate() + 199) / 200;
  for (u32 channel = 0; channel < 11; ++channel) {
    for (u32 frame = 0; frame < frames; ++frame)
      depop[voice->studio][channel][(depopCursor + renderOffset + frame) & (DEPOP_RING - 1)] +=
          (s32)((s64)last[channel] * (frames - frame - 1) / frames);
    last[channel] = 0;
  }
}

static void mixStudioOutput(const s32 *left, const s32 *right, const s32 *surround) {
  for (int i = 0; i < cycleFrames; ++i) {
    mixBufferL[i] += left[i];
    mixBufferR[i] += right[i];
    if (surround != NULL) {
      s32 surroundMix = (s32)((s64)surround[i] * SURROUND_DOWNMIX_GAIN >> 15);
      if (salPCChannels() == 2) {
        mixBufferL[i] += surroundMix;
        mixBufferR[i] += surroundMix;
      } else {
        mixBufferRear[0][i] += surroundMix;
        mixBufferRear[1][i] += surroundMix;
      }
    }
  }
}

static void foldStereoToOutput(const s32 *left, const s32 *right) {
  for (int i = 0; i < cycleFrames; ++i) {
    mixBufferL[i] += left[i];
    mixBufferR[i] += right[i];
  }
}

static inline bool isAdpcmSampleType(u8 compType) {
  return compType == SAMPLE_TYPE_ADPCM || compType == SAMPLE_TYPE_ADPCM_PLUS ||
         compType == SAMPLE_TYPE_ADPCM_STREAM || compType == SAMPLE_TYPE_ADPCM_VIRTUAL;
}

static inline void loadAdpcmPred(u8 ps, const s16 (*coef)[2], s32 *c0, s32 *c1, s32 *scale2048) {
  if (coef) {
    const u32 pred = (ps >> 4) & 7u;
    *c0 = coef[pred][0];
    *c1 = coef[pred][1];
  } else {
    *c0 = 0;
    *c1 = 0;
  }
  *scale2048 = (s32)(1u << (ps & 15u)) * 2048;
}

/* Causal generated polyphase interpolation. Decoder history and sample position
 * advance only as the renderer consumes source samples; there is no speculative
 * decode across a stream refill boundary. */
static int resampleVoice(DSPvoice *voice, u32 voiceIdx, s32 *out, int numSamples, u32 pitch) {
  VoiceResamplerState *state = &voiceResampler[voiceIdx];
  const u32 mode = voice->srcTypeSelect;
  SAMPLE_INFO *source = &voice->smp_info;
  if (mode == SAL_SRC_NONE)
    pitch = 65536; /* SDK SRC_NONE always runs at the mixing rate. */
  if (isAdpcmSampleType(source->compType)) {
    const DSPADPCMplusInfo *adpcm = source->extraData;
    const s16 (*coef)[2] = adpcm ? adpcm->coefTab : NULL;
    const u8 compType = source->compType;
    const bool isVirtual = salPCIsVirtualSample(compType);
    const bool safe32 = state->adpcmSafe32 != 0;
    const u8 *baseAddr = (const u8 *)source->addr;
    u32 end = source->loopLength ? source->loop + source->loopLength : source->length;
    u32 pos = state->reader.position;
    u32 blockOff = state->adpcmBlockOffset;
    u32 within = state->adpcmWithin;
    s32 yn1 = state->reader.yn1;
    s32 yn2 = state->reader.yn2;
    u8 ps = state->reader.predictorScale;
    bool useInitialPS = state->reader.useInitialPS;
    bool ended = state->reader.ended;
    u32 phase = state->phase;
    u32 historyIndex = state->historyIndex;
    u8 tail = state->tail;
    s32 c0, c1, scale2048;
    loadAdpcmPred(ps, coef, &c0, &c1, &scale2048);

    for (int i = 0; i < numSamples; ++i) {
      phase += pitch;
      while (phase >= 65536) {
        s16 sample;
        if (!ended) {
          if (isVirtual && !voice->vSampleInfo.inLoopBuffer && source->loopLength &&
              pos >= source->loop + source->loopLength) {
            source->addr = voice->vSampleInfo.loopBufferAddr;
            source->length = source->loopLength = voice->vSampleInfo.loopBufferLength;
            source->loop = 0;
            voice->vSampleInfo.inLoopBuffer = 1;
            baseAddr = (const u8 *)source->addr;
            end = source->loopLength;
            pos = 0;
            blockOff = 0;
            within = 0;
            ps = voice->streamLoopPS;
            useInitialPS = true;
            loadAdpcmPred(ps, coef, &c0, &c1, &scale2048);
          }
          if (pos >= end) {
            if (!source->loopLength) {
              ended = true;
              sample = 0;
            } else {
              pos = source->loop;
              blockOff = (pos / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES;
              within = pos % SND_STREAM_ADPCM_BLKSIZE;
              if (compType == SAMPLE_TYPE_ADPCM_STREAM || compType == SAMPLE_TYPE_ADPCM_VIRTUAL) {
                ps = voice->streamLoopPS;
              } else if (adpcm) {
                yn1 = adpcm->loopY1;
                yn2 = adpcm->loopY0;
                ps = adpcm->loopPS;
              }
              useInitialPS = true;
              loadAdpcmPred(ps, coef, &c0, &c1, &scale2048);
            }
          }
          if (!ended) {
            const u8 *block = baseAddr + blockOff;
            if (within == 0 && !useInitialPS) {
              ps = block[0];
              loadAdpcmPred(ps, coef, &c0, &c1, &scale2048);
            }
            useInitialPS = false;
            {
              const u8 byte = block[1 + (within >> 1)];
              s32 nibble = (within & 1u) ? (s32)(byte & 15u) : (s32)(byte >> 4);
              s32 q;
              if (nibble >= 8) nibble -= 16;
              if (safe32) {
                q = (nibble * scale2048 + 1024 + c0 * yn1 + c1 * yn2) >> 11;
              } else {
                const s64 sum = (s64)nibble * scale2048 + 1024 + (s64)c0 * yn1 + (s64)c1 * yn2;
                q = (s32)(sum >> 11);
              }
              sample = q < -32768 ? -32768 : q > 32767 ? 32767 : (s16)q;
              yn2 = yn1;
              yn1 = sample;
            }
            ++pos;
            if (++within == SND_STREAM_ADPCM_BLKSIZE) {
              within = 0;
              blockOff += SND_STREAM_ADPCM_BLKBYTES;
            }
          }
        } else {
          sample = 0;
        }
        state->history[historyIndex++ & (POLYPHASE_TAPS - 1)] = sample;
        if (ended && tail < POLYPHASE_TAPS)
          ++tail;
        phase -= 65536;
      }
      if (mode == SAL_SRC_NONE) {
        out[i] = state->history[(historyIndex - 1) & (POLYPHASE_TAPS - 1)];
      } else if (mode == SAL_SRC_LINEAR) {
        s32 older = state->history[(historyIndex - 2) & (POLYPHASE_TAPS - 1)];
        s32 newer = state->history[(historyIndex - 1) & (POLYPHASE_TAPS - 1)];
        out[i] = older + (s32)((s64)(newer - older) * phase / 65536);
      } else {
        const s32 *coefficients = polyphaseTable[phase >> 9];
#if POLYPHASE_TAPS == 4
        const u32 hi = historyIndex;
        const s64 result = (s64)state->history[hi & 3] * coefficients[0] +
                           (s64)state->history[(hi + 1) & 3] * coefficients[1] +
                           (s64)state->history[(hi + 2) & 3] * coefficients[2] +
                           (s64)state->history[(hi + 3) & 3] * coefficients[3];
#else
        s64 result = 0;
        for (u32 tap = 0; tap < POLYPHASE_TAPS; ++tap)
          result += (s64)state->history[(historyIndex + tap) & (POLYPHASE_TAPS - 1)] *
                    coefficients[tap];
#endif
        out[i] = clamp16((s32)(result >> 23));
      }
    }
    state->reader.position = pos;
    state->reader.yn1 = (s16)yn1;
    state->reader.yn2 = (s16)yn2;
    state->reader.predictorScale = ps;
    state->reader.useInitialPS = useInitialPS;
    state->reader.ended = ended;
    state->adpcmBlockOffset = blockOff;
    state->adpcmWithin = (u8)within;
    state->phase = phase;
    state->historyIndex = historyIndex;
    state->tail = tail;
    voice->playInfo.posHi = pos;
    voice->playInfo.posLo = phase;
    return numSamples;
  }

  for (int i = 0; i < numSamples; ++i) {
    state->phase += pitch;
    while (state->phase >= 65536) {
      /* A virtual sample first consumes its uploaded prefix, then continues
       * in the callback-owned ring without resetting ADPCM history. */
      if (salPCIsVirtualSample(source->compType) && !voice->vSampleInfo.inLoopBuffer &&
          source->loopLength && state->reader.position >= source->loop + source->loopLength) {
        source->addr = voice->vSampleInfo.loopBufferAddr;
        source->length = source->loopLength = voice->vSampleInfo.loopBufferLength;
        source->loop = 0;
        voice->vSampleInfo.inLoopBuffer = 1;
        state->reader.position = 0;
        state->reader.predictorScale = voice->streamLoopPS;
        state->reader.useInitialPS = true;
      }
      s16 sample = salPCReadSample(&state->reader, &voice->smp_info, voice->streamLoopPS);
      state->history[state->historyIndex++ & (POLYPHASE_TAPS - 1)] = sample;
      if (state->reader.ended && state->tail < POLYPHASE_TAPS)
        ++state->tail;
      state->phase -= 65536;
    }
    if (mode == SAL_SRC_NONE) {
      out[i] = state->history[(state->historyIndex - 1) & (POLYPHASE_TAPS - 1)];
    } else if (mode == SAL_SRC_LINEAR) {
      s32 older = state->history[(state->historyIndex - 2) & (POLYPHASE_TAPS - 1)];
      s32 newer = state->history[(state->historyIndex - 1) & (POLYPHASE_TAPS - 1)];
      out[i] = older + (s32)((s64)(newer - older) * state->phase / 65536);
    } else {
      const s32 *coefficients = polyphaseTable[state->phase >> 9];
#if POLYPHASE_TAPS == 4
      const u32 hi = state->historyIndex;
      const s64 result = (s64)state->history[hi & 3] * coefficients[0] + (s64)state->history[(hi + 1) & 3] * coefficients[1] +
                         (s64)state->history[(hi + 2) & 3] * coefficients[2] + (s64)state->history[(hi + 3) & 3] * coefficients[3];
#else
      s64 result = 0;
      for (u32 tap = 0; tap < POLYPHASE_TAPS; ++tap)
        result += (s64)state->history[(state->historyIndex + tap) & (POLYPHASE_TAPS - 1)] *
                  coefficients[tap];
#endif
      out[i] = clamp16((s32)(result >> 23));
    }
  }
  voice->playInfo.posHi = state->reader.position;
  voice->playInfo.posLo = state->phase;
  return numSamples;
}

/*
 * Software voice rendering for one frame (SAL_SAMPLES_PER_FRAME samples).
 * Decodes samples, then mixes into main and AUX buffers with per-channel volumes.
 */
static s32 voiceDecodeBuf[SAL_SAMPLES_PER_FRAME];
static s32 itdOutput[2][SAL_SAMPLES_PER_FRAME];

static u32 itdTarget(const DSPvoice *voice, u32 channel) {
  if (!(voice->flags & 0x80000000))
    return 0;
  u32 shift = channel ? voice->itdShiftR : voice->itdShiftL;
  if (shift > 32)
    shift = 32;
  return (u32)(((u64)shift * salPCMixRate() * 65536) / 32000);
}

static void applyITD(const DSPvoice *voice, VoiceResamplerState *state, int frames, int offset) {
  u32 targets[2] = {itdTarget(voice, 0), itdTarget(voice, 1)};
  if (!targets[0] && !targets[1] && !state->itdDelay[0] && !state->itdDelay[1]) {
    /* No delay now and none requested: the interpolation reads the sample just stored with a zero fraction. */
    for (int i = 0; i < frames; ++i) {
      const s16 h = (s16)voiceDecodeBuf[i];
      state->itdHistory[(state->itdIndex + i) & 127] = h;
      itdOutput[0][i] = itdOutput[1][i] = h;
    }
    state->itdIndex += frames;
    return;
  }
  /* delay = d0 + (target - d0) * (offset + i) / cycleFrames, truncating: walked incrementally (no 64-bit division per sample). */
  u32 ad[2], q[2], r[2], sq[2], sr[2];
  s64 neg[2];
  for (u32 channel = 0; channel < 2; ++channel) {
    const s64 diff = (s64)targets[channel] - state->itdDelay[channel];
    neg[channel] = diff < 0;
    ad[channel] = (u32)(diff < 0 ? -diff : diff);
    const u64 num = (u64)ad[channel] * (u32)offset;
    q[channel] = (u32)(num / cycleFrames);
    r[channel] = (u32)(num % cycleFrames);
    sq[channel] = ad[channel] / cycleFrames;
    sr[channel] = ad[channel] % cycleFrames;
  }
  for (int i = 0; i < frames; ++i) {
    state->itdHistory[state->itdIndex & 127] = voiceDecodeBuf[i];
    for (u32 channel = 0; channel < 2; ++channel) {
      s64 delay = (s64)state->itdDelay[channel] + (neg[channel] ? -(s64)q[channel] : (s64)q[channel]);
      q[channel] += sq[channel];
      r[channel] += sr[channel];
      if (r[channel] >= cycleFrames) { r[channel] -= cycleFrames; ++q[channel]; }
      u32 index = state->itdIndex - (u32)(delay >> 16);
      s32 newer = state->itdHistory[index & 127];
      s32 older = state->itdHistory[(index - 1) & 127];
      itdOutput[channel][i] = newer + (s32)((s64)(older - newer) * (delay & 0xffff) / 65536);
    }
    ++state->itdIndex;
  }
}

// Returns 1 if voice finished playing (end of non-looping sample), 0 otherwise.
static int renderVoiceSegment(DSPvoice *vp, s32 *mainL, s32 *mainR, s32 *mainS, s32 *auxAL,
                              s32 *auxAR, s32 *auxAS, s32 *auxBL, s32 *auxBR, s32 *auxBS,
                              u32 voiceIdx, int frameOffset, int frameSamples, u16 adsrStart,
                              u16 adsrEnd) {
  if (vp->state == DSP_VOICE_STATE_INACTIVE)
    return 0;

  const SAMPLE_INFO *smp = &vp->smp_info;
  if (smp->addr == NULL)
    return 0;

  u32 pitch = vp->playInfo.pitch;
  if (pitch == 0)
    pitch = vp->pitch[0];
  if (pitch == 0 && vp->srcTypeSelect != SAL_SRC_NONE)
    return 0;

  /* Decode samples into temp buffer */
  VoiceResamplerState *state = &voiceResampler[voiceIdx];
  PROF_BEGIN(P_RESAMPLE);
  int nSamples = resampleVoice(vp, voiceIdx, voiceDecodeBuf, frameSamples, pitch);
  PROF_END(P_RESAMPLE, nSamples);
  u32 tail = vp->srcTypeSelect == SAL_SRC_NONE     ? 1
             : vp->srcTypeSelect == SAL_SRC_LINEAR ? 2
                                                   : POLYPHASE_TAPS;
  int voiceDone = state->tail >= tail;

#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
  if (vp->filter.on) {
    s32 yn = filterState[voiceIdx];
    for (int i = 0; i < nSamples; ++i) {
      yn = ((s32)vp->filter.coefA * voiceDecodeBuf[i] + (s32)vp->filter.coefB * yn) >> 15;
      voiceDecodeBuf[i] = yn;
    }
    filterState[voiceIdx] = yn;
  }
#endif

  PROF_BEGIN(P_ITD);
  applyITD(vp, state, nSamples, frameOffset);
  PROF_END(P_ITD, nSamples);
  PROF_BEGIN(P_MIXRAMP);
  musyRampFill(envBuf, nSamples, adsrStart, adsrEnd, 0, (u32)nSamples);
  lastContribution[voiceIdx][0] =
      mixRampChannel(mainL ? mainL + frameOffset : NULL, itdOutput[0], nSamples, (s16)vp->lastVolL,
                     (s16)vp->volL, frameOffset);
  lastContribution[voiceIdx][1] =
      mixRampChannel(mainR ? mainR + frameOffset : NULL, itdOutput[1], nSamples, (s16)vp->lastVolR,
                     (s16)vp->volR, frameOffset);
  lastContribution[voiceIdx][2] =
      mixRampChannel(mainS ? mainS + frameOffset : NULL, voiceDecodeBuf, nSamples,
                     (s16)vp->lastVolS, (s16)vp->volS, frameOffset);
  lastContribution[voiceIdx][3] =
      mixRampChannel(auxAL ? auxAL + frameOffset : NULL, itdOutput[0], nSamples, (s16)vp->lastVolLa,
                     (s16)vp->volLa, frameOffset);
  lastContribution[voiceIdx][4] =
      mixRampChannel(auxAR ? auxAR + frameOffset : NULL, itdOutput[1], nSamples, (s16)vp->lastVolRa,
                     (s16)vp->volRa, frameOffset);
  lastContribution[voiceIdx][5] =
      mixRampChannel(auxAS ? auxAS + frameOffset : NULL, voiceDecodeBuf, nSamples,
                     (s16)vp->lastVolSa, (s16)vp->volSa, frameOffset);
  lastContribution[voiceIdx][6] =
      mixRampChannel(auxBL ? auxBL + frameOffset : NULL, itdOutput[0], nSamples, (s16)vp->lastVolLb,
                     (s16)vp->volLb, frameOffset);
  lastContribution[voiceIdx][7] =
      mixRampChannel(auxBR ? auxBR + frameOffset : NULL, itdOutput[1], nSamples, (s16)vp->lastVolRb,
                     (s16)vp->volRb, frameOffset);
  lastContribution[voiceIdx][8] =
      mixRampChannel(auxBS ? auxBS + frameOffset : NULL, voiceDecodeBuf, nSamples,
                     (s16)vp->lastVolSb, (s16)vp->volSb, frameOffset);

  for (u32 channel = 0; channel < 2; ++channel)
    lastContribution[voiceIdx][9 + channel] = mixRampChannel(
        rearMain[vp->studio][salFrame][channel] + frameOffset, itdOutput[channel], nSamples,
        vp->lastVolRear[channel], vp->volRear[channel], frameOffset);
  PROF_END(P_MIXRAMP, nSamples);
  return voiceDone;
}

static u32 auxGateHold(SND_AUX_CALLBACK callback, void *user) {
  if (callback == sndAuxCallbackReverbHI && user) {
    const SND_AUX_REVERBHI *rev = (const SND_AUX_REVERBHI *)user;
    const u32 samples = 2333u + 655u + (rev->rv.preDelayTime > 0 ? (u32)rev->rv.preDelayTime : 0u);
    return (samples + 159u) / 160u + 2u;
  }
  if (callback == sndAuxCallbackReverbSTD && user) {
    const SND_AUX_REVERBSTD *rev = (const SND_AUX_REVERBSTD *)user;
    const u32 samples = 1999u + 582u + (rev->rv.preDelayTime > 0 ? (u32)rev->rv.preDelayTime : 0u);
    return (samples + 159u) / 160u + 2u;
  }
  if (callback == sndAuxCallbackDelay && user) {
    const SND_AUX_DELAY *d = (const SND_AUX_DELAY *)user;
    u32 m = d->currentSize[0];
    if (d->currentSize[1] > m) m = d->currentSize[1];
    if (d->currentSize[2] > m) m = d->currentSize[2];
    return m + 2u;
  }
  if (callback == sndAuxCallbackChorus)
    return 8u;
  return UINT32_MAX;
}

static s32 auxInputNonZero(const s32 *work, u32 frames) {
  s32 acc = 0;
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
  int32x4_t v0 = vdupq_n_s32(0);
  int32x4_t v1 = vdupq_n_s32(0);
  for (u32 ch = 0; ch < 3u; ++ch) {
    const s32 *p = work + ch * SAL_SAMPLES_PER_FRAME;
    u32 i = 0;
    for (; i + 8u <= frames; i += 8u) {
      v0 = vorrq_s32(v0, vld1q_s32(p + i));
      v1 = vorrq_s32(v1, vld1q_s32(p + i + 4u));
    }
    for (; i + 4u <= frames; i += 4u)
      v0 = vorrq_s32(v0, vld1q_s32(p + i));
    for (; i < frames; ++i)
      acc |= p[i];
  }
  v0 = vorrq_s32(v0, v1);
  {
    const int32x2_t lo = vorr_s32(vget_low_s32(v0), vget_high_s32(v0));
    acc |= vget_lane_s32(lo, 0) | vget_lane_s32(lo, 1);
  }
#else
  for (u32 ch = 0; ch < 3u; ++ch) {
    const s32 *p = work + ch * SAL_SAMPLES_PER_FRAME;
    for (u32 i = 0; i < frames; ++i)
      acc |= p[i];
  }
#endif
  return acc;
}

static s32 auxOutputMaxAbs(void) {
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
  int32x4_t vmax = vdupq_n_s32(0);
  const int32_t *p = &legacyWork[0][0];
  for (u32 i = 0; i < 3u * 160u; i += 8u) {
    vmax = vmaxq_s32(vmax, vqabsq_s32(vld1q_s32(p + i)));
    vmax = vmaxq_s32(vmax, vqabsq_s32(vld1q_s32(p + i + 4u)));
  }
  {
    const int32x2_t m2 = vmax_s32(vget_low_s32(vmax), vget_high_s32(vmax));
    const s32 a = vget_lane_s32(m2, 0), b = vget_lane_s32(m2, 1);
    return a > b ? a : b;
  }
#else
  s32 m = 0;
  for (u32 ch = 0; ch < 3u; ++ch) {
    for (u32 i = 0; i < 160u; ++i) {
      const s32 v = legacyWork[ch][i];
      const s32 av = v == INT32_MIN ? INT32_MAX : (v < 0 ? -v : v);
      if (av > m) m = av;
    }
  }
  return m;
#endif
}

void salCtrlDsp(s16 *dest) {
  u8 st;
  DSPstudioinfo *stp;
#ifdef MUSY_PROF
  if (profOn < 0) profInit();
#endif
  PROF_BEGIN(P_TOTAL);

  renderOffset = 0;
  memset(mixBufferL, 0, sizeof(mixBufferL));
  memset(mixBufferR, 0, sizeof(mixBufferR));
  memset(mixBufferRear, 0, sizeof(mixBufferRear));

  for (st = 0, stp = dspStudio; st < salMaxStudioNum; ++st, ++stp) {
    if (stp->state != DSP_STUDIO_STATE_ACTIVE)
      continue;

    memset(rearMain[st][salFrame], 0, sizeof(rearMain[st][salFrame]));

    /* Clear the current frame buffers only. Previous-frame data feeds studio inputs. */
    if (stp->main[salFrame])
      memset(stp->main[salFrame], 0, SAL_SAMPLES_PER_FRAME * 3 * sizeof(s32));

    /* Clear AUX buffers for the current aux frame */
    if (stp->auxA[salAuxFrame])
      memset(stp->auxA[salAuxFrame], 0, SAL_SAMPLES_PER_FRAME * 3 * sizeof(s32));
    if (stp->auxB[salAuxFrame])
      memset(stp->auxB[salAuxFrame], 0, SAL_SAMPLES_PER_FRAME * 3 * sizeof(s32));

    /* Render all voices in this studio */
    DSPvoice *vp = stp->voiceRoot;
    while (vp != NULL) {
      renderOffset = 0;
      DSPvoice *nextVp = vp->next; /* save in case voice is deactivated */
      if (vp->state != DSP_VOICE_STATE_INACTIVE) {
        u32 voiceIdx = (u32)(vp - dspVoice);
        u8 mixStart = 0;

        /* Breaks end the previous generation. Reusing an active voice carries
         * the break bit into a new startup, which must not release the new note. */
        if (vp->postBreak || (vp->changed[0] & 0x20)) {
          if (vp->state != DSP_VOICE_STATE_STARTING
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 2)
              || vp->startupBreak
#endif
          ) {
            salDeactivateVoice(vp);
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 2)
            vp->startupBreak = 0;
#endif
            vp = nextVp;
            continue;
          }
          vp->changed[0] &= ~0x20u;
        }

        /* New voice initialization (mirrors salBuildCommandList startup path) */
        if (vp->state == DSP_VOICE_STATE_STARTING) {
          if (adsrSetup(&vp->adsr) != 0) {
            salSynthSendMessage(vp, HW_MESSAGE_SAMPLE_END);
            salDeactivateVoice(vp);
            vp = nextVp;
            continue;
          }

#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
          vp->virtualSampleID = UINT32_MAX;
          if (salPCIsVirtualSample(vp->smp_info.compType)) {
            vp->vSampleInfo.loopBufferAddr = NULL;
            vp->vSampleInfo.loopBufferLength = 0;
            vp->vSampleInfo.inLoopBuffer = 0;
            vp->virtualSampleID = salSynthSendMessage(vp, HW_MESSAGE_VIRTUAL_SAMPLE_START);
            if (!vp->vSampleInfo.loopBufferAddr || !vp->vSampleInfo.loopBufferLength) {
              salSynthSendMessage(vp, HW_MESSAGE_VOICE_KILL);
              salDeactivateVoice(vp);
              vp = nextVp;
              continue;
            }
          }

#endif
          vp->lastVolL = vp->volL;
          vp->lastVolR = vp->volR;
          vp->lastVolS = vp->volS;
          vp->lastVolLa = vp->volLa;
          vp->lastVolRa = vp->volRa;
          vp->lastVolSa = vp->volSa;
          vp->lastVolLb = vp->volLb;
          vp->lastVolRb = vp->volRb;
          vp->lastVolSb = vp->volSb;
          vp->lastVolRear[0] = vp->volRear[0];
          vp->lastVolRear[1] = vp->volRear[1];

          VoiceResamplerState *native = &voiceResampler[voiceIdx];
          memset(native, 0, sizeof(*native));
          native->itdDelay[0] = itdTarget(vp, 0);
          native->itdDelay[1] = itdTarget(vp, 1);
          if (!salPCInitReader(&native->reader, &vp->smp_info)) {
            salSynthSendMessage(vp, HW_MESSAGE_SAMPLE_END);
            salDeactivateVoice(vp);
            vp = nextVp;
            continue;
          }
          native->adpcmBlockOffset =
              native->reader.position ? (native->reader.position / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES
                                      : 0u;
          native->adpcmWithin = 0;
          native->adpcmSafe32 = 1;
          if (vp->smp_info.extraData) {
            const DSPADPCMplusInfo *adpcm = vp->smp_info.extraData;
            for (u32 k = 0; k < 8; ++k) {
              const s32 a0 = adpcm->coefTab[k][0];
              const s32 a1 = adpcm->coefTab[k][1];
              const s32 s = (a0 < 0 ? -a0 : a0) + (a1 < 0 ? -a1 : a1);
              if (s > 32000) {
                native->adpcmSafe32 = 0;
                break;
              }
            }
          }
          vp->playInfo.posHi = native->reader.position;
          vp->playInfo.posLo = 0;
          vp->playInfo.pitch = 0;
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
          filterState[voiceIdx] = 0;
#endif
          mixStart = vp->singleOffset;
          vp->state = DSP_VOICE_STATE_PLAYING;
          renderOffset = segmentOffset[mixStart];
        }

        /* Get studio main buffer pointers */
        s32 *studioMain = stp->main[salFrame];
        s32 *studioL = studioMain;
        s32 *studioR = studioMain ? studioMain + SAL_SAMPLES_PER_FRAME : NULL;
        s32 *studioS = studioMain ? studioMain + SAL_SAMPLES_PER_FRAME * 2 : NULL;

        /* Get AUX buffer pointers */
        s32 *auxACur = stp->auxA[salAuxFrame];
        s32 *auxAL = auxACur;
        s32 *auxAR = auxACur ? auxACur + SAL_SAMPLES_PER_FRAME : NULL;
        s32 *auxAS = auxACur ? auxACur + SAL_SAMPLES_PER_FRAME * 2 : NULL;
        s32 *auxBCur = stp->auxB[salAuxFrame];
        s32 *auxBL = auxBCur;
        s32 *auxBR = auxBCur ? auxBCur + SAL_SAMPLES_PER_FRAME : NULL;
        s32 *auxBS = auxBCur ? auxBCur + SAL_SAMPLES_PER_FRAME * 2 : NULL;

        if (studioMain != NULL) {
          int finished = 0;

          for (u8 subframe = mixStart; subframe < SAL_SUBFRAMES; ++subframe) {
            renderOffset = segmentOffset[subframe];
            if ((vp->changed[subframe] & 0x20) != 0) {
              vp->postBreak = 1;
              salDeactivateVoice(vp);
              finished = 1;
              break;
            } else if (vp->postBreak == 0) {
              if ((vp->changed[subframe] & 0x40) != 0) {
                adsrRelease(&vp->adsr);
              }
              if ((vp->changed[subframe] & 8) != 0)
                vp->playInfo.pitch = vp->pitch[subframe];
            }

            if ((vp->changed[subframe] & 0x10) != 0) {
              if (adsrSetup(&vp->adsr) != 0) {
                salSynthSendMessage(vp, HW_MESSAGE_SAMPLE_END);
                salDeactivateVoice(vp);
                finished = 1;
                break;
              }
            }

            u16 adsrStart = 0;
            u16 adsrDelta = 0;
            u32 adsrDone = adsrHandle(&vp->adsr, &adsrStart, &adsrDelta);
            int sampleOffset = segmentOffset[subframe];
            int sampleCount = segmentOffset[subframe + 1] - sampleOffset;
            u16 adsrEnd = CLAMP(vp->adsr.currentVolume >> 16, 0, 0x7fff);

            int sampleDone =
                renderVoiceSegment(vp, studioL, studioR, studioS, auxAL, auxAR, auxAS, auxBL, auxBR,
                                   auxBS, voiceIdx, sampleOffset, sampleCount, adsrStart, adsrEnd);
            renderOffset = segmentOffset[subframe + 1];
            if (sampleDone) {
              salSynthSendMessage(vp, HW_MESSAGE_SAMPLE_END);
              salDeactivateVoice(vp);
              finished = 1;
              break;
            }

            if (adsrDone) {
              salSynthSendMessage(vp, HW_MESSAGE_SAMPLE_END);
              salDeactivateVoice(vp);
              finished = 1;
              break;
            }
          }

          vp->lastVolL = vp->volL;
          vp->lastVolR = vp->volR;
          vp->lastVolS = vp->volS;
          vp->lastVolLa = vp->volLa;
          vp->lastVolRa = vp->volRa;
          vp->lastVolSa = vp->volSa;
          vp->lastVolLb = vp->volLb;
          vp->lastVolRb = vp->volRb;
          vp->lastVolSb = vp->volSb;
          vp->lastVolRear[0] = vp->volRear[0];
          vp->lastVolRear[1] = vp->volRear[1];

          voiceResampler[voiceIdx].itdDelay[0] = itdTarget(vp, 0);
          voiceResampler[voiceIdx].itdDelay[1] = itdTarget(vp, 1);

          if (finished) {
            vp = nextVp;
            continue;
          }
        }
      }
      vp = nextVp;
    }

    PROF_BEGIN(P_DEPOP);
    if (depopPending[st]) {
    --depopPending[st];
    for (u32 channel = 0; channel < 11; ++channel) {
      s32 *buffer = channel < 3   ? stp->main[salFrame]
                    : channel < 6 ? stp->auxA[salAuxFrame]
                                  : stp->auxB[salAuxFrame];
      if (channel >= 9)
        buffer = rearMain[st][salFrame][channel - 9];
      else
        buffer += (channel % 3) * SAL_PC_MAX_FRAMES;
      for (u32 frame = 0; frame < cycleFrames; ++frame) {
        u32 index = (depopCursor + frame) & (DEPOP_RING - 1);
        buffer[frame] += depop[st][channel][index];
        depop[st][channel][index] = 0;
      }
    }
    }

    PROF_END(P_DEPOP, 1);
    PROF_BEGIN(P_INPUTS);
    if (stp->main[salFrame] != NULL) {
      s32 *studioMain = stp->main[salFrame];
      s32 *auxACur = stp->auxA[salAuxFrame];
      s32 *auxBCur = stp->auxB[salAuxFrame];
      for (u8 inputIdx = 0; inputIdx < stp->numInputs; ++inputIdx) {
        DSPinput *input = &stp->in[inputIdx];
        DSPstudioinfo *srcStudio = &dspStudio[input->studio];
        s32 *srcMain = srcStudio->main[salFrame ^ 1];
        if (srcMain == NULL)
          continue;

        u32 rate = salPCMixRate();
        u64 previousTick = cycleTick >= 5 ? cycleTick - 5 : 0;
        u32 previousFrames =
            cycleTick ? (u32)(salPCBoundary(cycleTick, rate) - salPCBoundary(previousTick, rate))
                      : cycleFrames;
        for (u32 channel = 0; channel < 5; ++channel) {
          const s32 *source = channel < 3 ? srcMain + channel * SAL_SAMPLES_PER_FRAME
                                          : rearMain[input->studio][salFrame ^ 1][channel - 3];
          if (previousFrames == cycleFrames && rate % 200 == 0) {
            memcpy(adaptedWork[channel], source, cycleFrames * sizeof(s32));
          } else {
            salPCConvertStudioCycle(adaptedWork[channel], cycleFrames, rate, cycleTick, source,
                                    previousFrames, rate, previousTick,
                                    studioHistory[st][inputIdx][channel]);
          }
          u32 base = channel * SAL_SAMPLES_PER_FRAME;
          for (u32 frame = 0; frame < cycleFrames; ++frame) {
            s32 value = adaptedWork[channel][frame];
            if (channel < 3) {
              studioMain[base + frame] += (s32)((s64)value * input->vol >> 15);
            } else {
              rearMain[st][salFrame][channel - 3][frame] += (s32)((s64)value * input->vol >> 15);
              value = (s32)((s64)value * SURROUND_DOWNMIX_GAIN >> 15);
              base = 2 * SAL_PC_MAX_FRAMES;
            }
            auxACur[base + frame] += (s32)((s64)value * input->volA >> 15);
            auxBCur[base + frame] += (s32)((s64)value * input->volB >> 15);
          }
        }
      }
    }

    PROF_END(P_INPUTS, 1);
    PROF_BEGIN(P_AUXCB);
    /* Legacy callbacks always receive three 160-sample, 32 kHz buffers. The
     * previous cycle is processed, preserving the existing triple rotation. */
    for (u32 bus = 0; bus < 2; ++bus) {
      SND_AUX_CALLBACK callback = bus ? stp->auxBHandler : stp->auxAHandler;
      if (!callback || (bus && stp->type == SND_STUDIO_TYPE_DPL2))
        continue;
      s32 *work = (bus ? stp->auxB : stp->auxA)[(salAuxFrame + 2) % 3];
      if (!work)
        continue;
      void *user = bus ? stp->auxBUser : stp->auxAUser;
      AuxBusGate *gate = &auxGate[st][bus];
      if (gate->lastCallback != callback || gate->lastUser != user) {
        gate->lastCallback = callback;
        gate->lastUser = user;
        gate->quiet = 0;
      }
      gate->hold = auxGateHold(callback, user);
      u32 rate = salPCMixRate();
      u64 previousTick = cycleTick >= 5 ? cycleTick - 5 : 0;
      u32 previousFrames =
          cycleTick ? (u32)(salPCBoundary(cycleTick, rate) - salPCBoundary(previousTick, rate))
                    : cycleFrames;
      const s32 inputNonZero = auxInputNonZero(work, previousFrames);
      if (inputNonZero == 0 && gate->quiet >= gate->hold)
        continue;
      for (u32 channel = 0; channel < 3; ++channel) {
        const s32 *source = work + channel * SAL_SAMPLES_PER_FRAME;
        if (rate == 32000)
          memcpy(legacyWork[channel], source, sizeof(legacyWork[channel]));
        else
          salPCConvertCycle(legacyWork[channel], 160, 32000, previousTick, source, previousFrames,
                            rate, previousTick, effectHistory[st][bus][0][channel]);
      }
      SND_AUX_INFO info;
      info.data.bufferUpdate.left = legacyWork[0];
      info.data.bufferUpdate.right = legacyWork[1];
      info.data.bufferUpdate.surround = legacyWork[2];
#ifdef MUSY_PROF
      unsigned long long cbT = profOn > 0 ? profNow() : 0;
      int silent = inputNonZero == 0;
#endif
      callback(SND_AUX_REASON_BUFFERUPDATE, &info, user);
#ifdef MUSY_PROF
      if (profOn > 0) {
        int k = callback == sndAuxCallbackReverbHI ? 0 : callback == sndAuxCallbackReverbSTD ? 1 : callback == sndAuxCallbackChorus ? 2 : callback == sndAuxCallbackDelay ? 3 : 4;
        unsigned long long d = profNow() - cbT;
        cbCyc[k] += d; cbCnt[k]++;
        if (silent) { cbSilentCyc[k] += d; cbSilentCnt[k]++; }
      }
#endif
      if (inputNonZero != 0)
        gate->quiet = 0;
      else
        gate->quiet = auxOutputMaxAbs() <= 3 ? gate->quiet + 1u : 0u;
      for (u32 channel = 0; channel < 3; ++channel) {
        if (rate == 32000)
          memcpy(adaptedWork[channel], legacyWork[channel], sizeof(legacyWork[channel]));
        else
          salPCConvertCycle(adaptedWork[channel], cycleFrames, rate, cycleTick, legacyWork[channel],
                            160, 32000, cycleTick, effectHistory[st][bus][1][channel]);
        s32 *main = stp->main[salFrame] + channel * SAL_SAMPLES_PER_FRAME;
        for (u32 frame = 0; frame < cycleFrames; ++frame)
          main[frame] += adaptedWork[channel][frame];
      }
    }

    PROF_END(P_AUXCB, 1);
    /* Accumulate master studio into final mix */
    if (stp->isMaster) {
      s32 *studioMain = stp->main[salFrame];
      if (studioMain != NULL) {
        s32 *studioL = studioMain;
        s32 *studioR = studioMain + SAL_SAMPLES_PER_FRAME;
        s32 *studioS = studioMain + SAL_SAMPLES_PER_FRAME * 2;
        mixStudioOutput(studioL, studioR,
                        stp->type == SND_STUDIO_TYPE_DPL2 && salPCChannels() == 2 ? NULL : studioS);
        for (u32 channel = 0; channel < 2; ++channel)
          for (u32 frame = 0; frame < cycleFrames; ++frame)
            mixBufferRear[channel][frame] += rearMain[st][salFrame][channel][frame];
      }

      if (stp->type == SND_STUDIO_TYPE_DPL2 && salPCChannels() == 2) {
        s32 *dpl2Rear = stp->auxB[salAuxFrame];
        if (dpl2Rear != NULL)
          foldStereoToOutput(dpl2Rear, dpl2Rear + SAL_SAMPLES_PER_FRAME);
      }
    }
  }

  depopCursor = (depopCursor + cycleFrames) & (DEPOP_RING - 1);
  renderOffset = 0;

  PROF_BEGIN(P_OUT);
  PROF_END(P_TOTAL, 1);
  if (dest) {
    u32 channels = salPCChannels();
    if (channels == 2) {
      u32 i = 0;
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
      for (; i + 4u <= cycleFrames; i += 4u) {
        const int16x4_t l = vqmovn_s32(vld1q_s32(mixBufferL + i));
        const int16x4_t r = vqmovn_s32(vld1q_s32(mixBufferR + i));
        const int16x4x2_t lr = {{l, r}};
        vst2_s16(dest + i * 2u, lr);
      }
#endif
      for (; i < cycleFrames; ++i) {
        dest[i * 2u] = clamp16(mixBufferL[i]);
        dest[i * 2u + 1u] = clamp16(mixBufferR[i]);
      }
    } else {
      for (u32 i = 0; i < cycleFrames; ++i) {
        s16 *frame = dest + i * channels;
        frame[0] = clamp16(mixBufferL[i]);
        frame[1] = clamp16(mixBufferR[i]);
        u32 rear = channels == 4 ? 2 : 4;
        s32 left = mixBufferRear[0][i], right = mixBufferRear[1][i];
        if (channels >= 6)
          frame[2] = frame[3] = 0;
        if (channels == 8) {
          left = (s32)((s64)left * SURROUND_DOWNMIX_GAIN >> 15);
          right = (s32)((s64)right * SURROUND_DOWNMIX_GAIN >> 15);
          frame[6] = clamp16(left);
          frame[7] = clamp16(right);
        }
        frame[rear] = clamp16(left);
        frame[rear + 1] = clamp16(right);
      }
    }
  }
}

bool salInitAi(SND_SOME_CALLBACK callback, u32 flags, u32 *outFreq) {
  (void)flags;
  salPCResetOutput(callback);
  memset(voiceResampler, 0, sizeof(voiceResampler));
  memset(auxGate, 0, sizeof(auxGate));
  memset(lastContribution, 0, sizeof(lastContribution));
  memset(depop, 0, sizeof(depop));
  memset(depopPending, 0, sizeof(depopPending));
  depopCursor = renderOffset = 0;
  initResampleTables();
  synthInfo.numSamples = 32;
  *outFreq = salPCMixRate();
  return true;
}

bool salInitDsp(u32 flags) {
  (void)flags;
  return true;
}
bool salExitDsp(void) { return true; }
void salStartDsp(u16 *cmdList) { (void)cmdList; }

#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 1)
bool salInitDspCtrl(u8 voices, u8 studios, u32 dpl2) {
#else
bool salInitDspCtrl(u8 voices, u32 dpl2) {
  u8 studios = SAL_MAX_STUDIONUM;
#endif
  salNumVoices = voices;
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 1)
  salMaxStudioNum = studios;
#endif
  memset(dspStudio, 0, sizeof(dspStudio));
  dspVoice = salMalloc(voices * sizeof(*dspVoice));
  if (!dspVoice)
    return false;
  memset(dspVoice, 0, voices * sizeof(*dspVoice));
  for (u32 i = 0; i < voices; ++i) {
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
    dspVoice[i].virtualSampleID = 0xffffffff;
#endif
    memset(&dspVoice[i].lastUpdate, 0xff, sizeof(dspVoice[i].lastUpdate));
  }
  for (u32 i = 0; i < studios; ++i) {
    DSPstudioinfo *studio = &dspStudio[i];
    studio->main[0] = salMalloc(SAL_PC_STUDIO_BYTES);
    if (!studio->main[0]) {
      salExitDspCtrl();
      return false;
    }
    memset(studio->main[0], 0, SAL_PC_STUDIO_BYTES);
    studio->main[1] = studio->main[0] + 3 * SAL_SAMPLES_PER_FRAME;
    for (u32 j = 0; j < 3; ++j) {
      studio->auxA[j] = studio->main[0] + (2 + j) * 3 * SAL_SAMPLES_PER_FRAME;
      studio->auxB[j] = studio->main[0] + (5 + j) * 3 * SAL_SAMPLES_PER_FRAME;
    }
  }
  salActivateStudio(0, 1, dpl2 ? SND_STUDIO_TYPE_DPL2 : SND_STUDIO_TYPE_STD);
  return true;
}

bool salExitDspCtrl(void) {
  for (u32 i = 0; i < salMaxStudioNum; ++i) {
    if (dspStudio[i].main[0])
      salFree(dspStudio[i].main[0]);
  }
  memset(dspStudio, 0, sizeof(dspStudio));
  if (dspVoice)
    salFree(dspVoice);
  dspVoice = NULL;
  return true;
}

/* The native renderer owns studio storage and rate-adapter history. Keep the
 * shared sal* boundary, with each backend defining its own implementation. */
void salActivateStudio(u8 studio, u32 isMaster, SND_STUDIO_TYPE type) {
  DSPstudioinfo *state = &dspStudio[studio];
  memset(state->main[0], 0, SAL_PC_STUDIO_BYTES);
  resetStudioHistory(studio);
  memset(rearMain[studio], 0, sizeof(rearMain[studio]));
  memset(depop[studio], 0, sizeof(depop[studio]));
  memset(auxGate[studio], 0, sizeof(auxGate[studio]));
  depopPending[studio] = 0;
  state->voiceRoot = NULL;
  state->alienVoiceRoot = NULL;
  state->state = DSP_STUDIO_STATE_ACTIVE;
  state->isMaster = isMaster;
  state->numInputs = 0;
  state->type = type;
  state->auxAHandler = state->auxBHandler = NULL;
  state->auxAUser = state->auxBUser = NULL;
}

/* Hardware HRTF storage is not used by the native panner. */
void salInitHRTFBuffer(void) {}

/* Native teardown also retires virtual instances, including voice stealing and
 * explicit hwOff. Unlink first so a STOP callback can safely reenter APIs. */
void salDeactivateVoice(DSPvoice *voice) {
  if (voice->state == DSP_VOICE_STATE_INACTIVE)
    return;
  retireContribution(voice);
  if (voice->prev)
    voice->prev->next = voice->next;
  else
    dspStudio[voice->studio].voiceRoot = voice->next;
  if (voice->next)
    voice->next->prev = voice->prev;
  voice->state = DSP_VOICE_STATE_INACTIVE;
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
  if (voice->virtualSampleID != UINT32_MAX) {
    salSynthSendMessage(voice, HW_MESSAGE_VIRTUAL_SAMPLE_END);
    voice->virtualSampleID = UINT32_MAX;
  }
#endif
  voice->vSampleInfo.inLoopBuffer = 0;
}

void salReconnectVoice(DSPvoice *voice, u8 studio) {
  if (voice->studio == studio)
    return;
  if (voice->state != DSP_VOICE_STATE_INACTIVE) {
    if (voice->state == DSP_VOICE_STATE_PLAYING) {
      /* The old studio owns its detached tail. The live decoder, envelope and
       * virtual instance continue in the new studio with a 5 ms gain ramp. */
      retireContribution(voice);
      voice->lastVolL = voice->lastVolR = voice->lastVolS = 0;
      voice->lastVolLa = voice->lastVolRa = voice->lastVolSa = 0;
      voice->lastVolLb = voice->lastVolRb = voice->lastVolSb = 0;
      voice->lastVolRear[0] = voice->lastVolRear[1] = 0;
    }
    if (voice->prev)
      voice->prev->next = voice->next;
    else
      dspStudio[voice->studio].voiceRoot = voice->next;
    if (voice->next)
      voice->next->prev = voice->prev;
    voice->next = dspStudio[studio].voiceRoot;
    if (voice->next)
      voice->next->prev = voice;
    voice->prev = NULL;
    dspStudio[studio].voiceRoot = voice;
  }
  voice->studio = studio;
}
