#include "hw_pc_decode.h"
#include <string.h>

static inline s32 abs_s32(s32 x) { return x < 0 ? -x : x; }

static inline s16 decodeNibbleInline(u8 nibble, u8 ps, const s16 coefficients[8][2], s16 *yn1, s16 *yn2) {
  const s32 value = (nibble & 8) ? (s32)(nibble & 15) - 16 : (s32)(nibble & 15);
  const s32 scale2048 = (s32)(1u << (ps & 15)) * 2048;
  s32 q;
  if (!coefficients) {
    q = (value * scale2048 + 1024) >> 11;
  } else {
    const u32 predictor = (ps >> 4) & 7;
    const s32 c0 = coefficients[predictor][0];
    const s32 c1 = coefficients[predictor][1];
    /* Safe 32-bit bound: |value*scale*2048| <= 2^29, + 1024 + (|c0|+|c1|)*32768 < 2^31 when |c0|+|c1| <= 32000. */
    if ((u32)(abs_s32(c0) + abs_s32(c1)) <= 32000u) {
      q = (value * scale2048 + 1024 + c0 * (s32)*yn1 + c1 * (s32)*yn2) >> 11;
    } else {
      const s64 sum = (s64)value * scale2048 + 1024 + (s64)c0 * *yn1 + (s64)c1 * *yn2;
      q = (s32)(sum >> 11);
    }
  }
  const s16 result = q < -32768 ? -32768 : q > 32767 ? 32767 : (s16)q;
  *yn2 = *yn1;
  *yn1 = result;
  return result;
}

s16 salPCDecodeNibble(u8 nibble, u8 ps, const s16 coefficients[8][2], s16 *yn1, s16 *yn2) {
  return decodeNibbleInline(nibble, ps, coefficients, yn1, yn2);
}

bool salPCInitReader(MusyPCMReader *reader, const SAMPLE_INFO *sample) {
  memset(reader, 0, sizeof(*reader));
  if (!sample->addr || !sample->length ||
      (sample->compType > SAMPLE_TYPE_ADPCM_STREAM && !salPCIsVirtualSample(sample->compType)) ||
      !salPCValidSampleLoop(sample->length, sample->loop, sample->loopLength, sample->compType)) {
    reader->ended = true;
    return false;
  }
  const DSPADPCMplusInfo *adpcm = sample->extraData;
  switch (sample->compType) {
  case SAMPLE_TYPE_ADPCM:
  case SAMPLE_TYPE_ADPCM_STREAM:
  case SAMPLE_TYPE_ADPCM_VIRTUAL:
    reader->predictorScale = adpcm ? adpcm->initialPS : ((const u8 *)sample->addr)[0];
    reader->useInitialPS = true;
    break;
  case SAMPLE_TYPE_ADPCM_PLUS: {
    u32 block = (sample->offset + 13) / SND_STREAM_ADPCM_BLKSIZE;
    reader->position = block * SND_STREAM_ADPCM_BLKSIZE;
    if (reader->position >= sample->length || !adpcm) {
      reader->ended = true;
      return false;
    }
    reader->yn1 = adpcm->blk[block].Y1;
    reader->yn2 = adpcm->blk[block].Y0;
    reader->predictorScale = adpcm->blk[block].PS;
    reader->useInitialPS = true;
    break;
  }
  default:
    reader->position = sample->offset;
    break;
  }
  if (reader->position >= sample->length) {
    reader->ended = true;
    return false;
  }
  return true;
}

s16 salPCReadSample(MusyPCMReader *reader, const SAMPLE_INFO *sample, u8 streamLoopPS) {
  if (reader->ended)
    return 0;
  const DSPADPCMplusInfo *adpcm = sample->extraData;
  const u32 end = sample->loopLength ? sample->loop + sample->loopLength : sample->length;
  if (reader->position >= end) {
    if (!sample->loopLength) {
      reader->ended = true;
      return 0;
    }
    reader->position = sample->loop;
    if (sample->compType == SAMPLE_TYPE_ADPCM_STREAM ||
        sample->compType == SAMPLE_TYPE_ADPCM_VIRTUAL) {
      /* Stream rings retain history from the preceding data, unlike static loops. */
      reader->predictorScale = streamLoopPS;
    } else if (adpcm) {
      reader->yn1 = adpcm->loopY1;
      reader->yn2 = adpcm->loopY0;
      reader->predictorScale = adpcm->loopPS;
    }
    reader->useInitialPS = true;
  }
  const u32 position = reader->position++;
  switch (sample->compType) {
  case SAMPLE_TYPE_ADPCM:
  case SAMPLE_TYPE_ADPCM_PLUS:
  case SAMPLE_TYPE_ADPCM_STREAM:
  case SAMPLE_TYPE_ADPCM_VIRTUAL: {
    /* Multiply-shift udiv by 14 (exact for all position < 0xC0000000u) avoids __aeabi_uidivmod on ARM. */
    const u32 blockIdx = position < 0xC0000000u
                             ? (u32)(((u64)position * 0x92492493ull) >> 35)
                             : (position / SND_STREAM_ADPCM_BLKSIZE);
    const u32 within = position - blockIdx * SND_STREAM_ADPCM_BLKSIZE;
    const u8 *block = (const u8 *)sample->addr + blockIdx * SND_STREAM_ADPCM_BLKBYTES;
    if (!reader->useInitialPS && within == 0)
      reader->predictorScale = block[0];
    reader->useInitialPS = false;
    u8 nibble = (block[1 + (within >> 1)] >> ((within & 1u) ? 0 : 4)) & 15;
    return decodeNibbleInline(nibble, reader->predictorScale, adpcm ? adpcm->coefTab : NULL,
                              &reader->yn1, &reader->yn2);
  }
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 2)
  case SAMPLE_TYPE_PCM16_VIRTUAL:
#endif
  case SAMPLE_TYPE_PCM16: {
    /* Static PCM16 is normalized at upload. Native stream PCM16 is already host order. */
    s16 result;
    memcpy(&result, (const u8 *)sample->addr + position * sizeof(result), sizeof(result));
    return result;
  }
  case SAMPLE_TYPE_PCM8:
    return (s16)((s32)((const s8 *)sample->addr)[position] * 256);
  default:
    reader->ended = true;
    return 0;
  }
}
