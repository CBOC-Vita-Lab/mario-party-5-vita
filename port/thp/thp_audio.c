/* MP5 native port: THP audio (4-bit GameCube DSP ADPCM, 32 kHz or 48 kHz stereo) -> interleaved native-endian S16. */
#include "thp_port.h"
#include <string.h>

static inline uint32_t be32(const uint8_t *p) { return ((uint32_t)p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3]; }
static inline int16_t be16s(const uint8_t *p) { return (int16_t)((p[0] << 8) | p[1]); }

static inline int16_t clamp16(int v) { return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); }

/* Decodes `count` samples of one channel from 8-byte ADPCM frames (14 samples each) into out[0], out[2], out[4]... */
static void adpcm_channel(const uint8_t *src, uint32_t count, const int16_t coef[8][2], int yn1, int yn2, int16_t *out)
{
    uint32_t n = 0;
    while (n < count) {
        int ps = src[0], scale = ps & 15, pred = (ps >> 4) & 7, i;
        int c1 = coef[pred][0], c2 = coef[pred][1];
        for (i = 0; i < 14 && n < count; i++, n++) {
            int nib = (src[1 + (i >> 1)] >> ((i & 1) ? 0 : 4)) & 15, v;
            if (nib >= 8) nib -= 16;
            v = (((nib << scale) << 11) + 1024 + c1 * yn1 + c2 * yn2) >> 11;
            v = clamp16(v);
            yn2 = yn1; yn1 = v;
            out[n * 2] = (int16_t)v;
        }
        src += 8;
    }
}

/* audioFrame: THPAudioRecordHeader {u32 offsetNextChannel, u32 sampleSize, s16 lCoef[8][2], s16 rCoef[8][2], s16 lYn1, lYn2, rYn1, rYn2}
 * (big endian), left ADPCM at +0x50, right at +0x50 + offsetNextChannel. Returns the number of sample frames written. */
uint32_t thp_audio_decode(int16_t *out, const uint8_t *audioFrame)
{
    uint32_t off = be32(audioFrame), n = be32(audioFrame + 4), i;
    int16_t lc[8][2], rc[8][2];
    int16_t hist[4];
    for (i = 0; i < 16; i++) ((int16_t *)lc)[i] = be16s(audioFrame + 8 + i * 2);
    for (i = 0; i < 16; i++) ((int16_t *)rc)[i] = be16s(audioFrame + 40 + i * 2);
    for (i = 0; i < 4; i++) hist[i] = be16s(audioFrame + 72 + i * 2);
    adpcm_channel(audioFrame + 0x50, n, lc, hist[0], hist[1], out);
    adpcm_channel(audioFrame + 0x50 + off, n, rc, hist[2], hist[3], out + 1);
    return n;
}
