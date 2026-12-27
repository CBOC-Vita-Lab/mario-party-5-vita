/* MP5 native port: software THP (GameCube MJPEG) frame decoder. See thp_jpeg.h. Written for this port (public-domain-style
 * baseline JPEG: Huffman fast lookup + the classic jidctint 13-bit integer IDCT). */
#include "thp_jpeg.h"
#include <string.h>

typedef struct {
    uint16_t look[512];  /* (len << 8) | sym for codes of <= 9 bits, 0 = longer */
    int32_t maxcode[18]; /* maxcode[l] = largest code of length l, -1 if none */
    int32_t valoff[18];  /* index into vals = code + valoff[l] */
    uint8_t vals[256];
    uint8_t raw[16 + 256]; /* cached counts + symbols for memcmp skip across frames */
    uint16_t raw_size;
    int valid;
    int fast; /* the short-code AC table below matches this one (cleared when the table is rebuilt) */
} huff_t;

typedef struct {
    int id, h, v, tq, td, ta;
    int pred;
} comp_t;

typedef struct {
    uint16_t q[4][64]; /* zigzag order */
    float qz[4][64 + 16]; /* dequantisation in zigzag order with the AAN scale and the IDCT's 1/8 folded in */
    uint8_t qraw[4][128]; /* cached raw DQT payload bytes for memcmp skip across frames */
    uint16_t qraw_size[4];
    int qvalid[4];
    huff_t dc[4], ac[4];
    comp_t comp[3];
    int ncomp, width, height, hmax, vmax;
    const uint8_t *scan;
    int sof;
} dec_t;

static const uint8_t zz[64] = {
    0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};

static dec_t D;

/* ------------------------------------------------------------------ headers */
static int build_huff(huff_t *h, const uint8_t *counts, const uint8_t *vals, int nvals)
{
    int code = 0, k = 0, l;
    memset(h->look, 0, sizeof(h->look));
    for (l = 1; l <= 16; l++) {
        int n = counts[l - 1], i;
        h->valoff[l] = k - code;
        for (i = 0; i < n; i++, code++, k++) {
            if (l <= 9) {
                int base = code << (9 - l), j;
                if (base + (1 << (9 - l)) > 512) return -1;
                for (j = 0; j < (1 << (9 - l)); j++) h->look[base + j] = (uint16_t)((l << 8) | vals[k]);
            }
        }
        h->maxcode[l] = n ? code - 1 : -1;
        if (code > (1 << l)) return -1;
        code <<= 1;
    }
    memset(h->vals, 0, sizeof(h->vals));
    memcpy(h->vals, vals, (size_t)nvals);
    h->valid = 1;
    h->fast = 0;
    return 0;
}

static int parse(dec_t *d, const uint8_t *p, size_t size)
{
    const uint8_t *end = p + size, *s = p;
    int i;
    /* Reset only per-frame fields; keep cached DQT/DHT tables across frames. */
    memset(d->comp, 0, sizeof(d->comp));
    d->ncomp = d->width = d->height = d->hmax = d->vmax = 0;
    d->scan = NULL;
    d->sof = 0;
    if (size < 4 || p[0] != 0xFF || p[1] != 0xD8) return -1;
    p += 2;
    for (;;) {
        int m, len;
        if (p + 4 > end) return -2;
        if (p[0] != 0xFF) return -3;
        while (p < end && p[0] == 0xFF && p[1] == 0xFF) p++;
        m = p[1];
        len = (p[2] << 8) | p[3];
        if (len < 2 || p + 2 + len > end) return -4;
        {
            const uint8_t *b = p + 4, *be = p + 2 + len;
            switch (m) {
                case 0xDB:
                    while (b < be) {
                        int pq = b[0] >> 4, tq = b[0] & 15;
                        uint16_t bytes = pq ? 128u : 64u;
                        b++;
                        if (tq > 3 || b + bytes > be) return -5;
                        if (!d->qvalid[tq] || d->qraw_size[tq] != bytes || memcmp(d->qraw[tq], b, bytes) != 0) {
                            static const double aan[8] = {1.0, 1.387039845, 1.306562965, 1.175875602, 1.0, 0.785694958, 0.541196100, 0.275899379};
                            int k;
                            d->qvalid[tq] = 0;
                            memcpy(d->qraw[tq], b, bytes);
                            d->qraw_size[tq] = bytes;
                            for (i = 0; i < 64; i++)
                                d->q[tq][i] = pq ? (uint16_t)((b[i * 2] << 8) | b[i * 2 + 1]) : b[i];
                            for (k = 0; k < 64 + 16; k++) {
                                int kk = k < 64 ? k : 63, nat = zz[kk];
                                d->qz[tq][k] = (float)(d->q[tq][kk] * aan[nat >> 3] * aan[nat & 7] * 0.125);
                            }
                            d->qvalid[tq] = 1;
                        }
                        b += bytes;
                    }
                    break;
                case 0xC0:
                case 0xC1:
                    if (b[0] != 8) return -6;
                    d->height = (b[1] << 8) | b[2];
                    d->width = (b[3] << 8) | b[4];
                    d->ncomp = b[5];
                    if (d->ncomp != 1 && d->ncomp != 3) return -6;
                    for (i = 0; i < d->ncomp; i++) {
                        d->comp[i].id = b[6 + i * 3];
                        d->comp[i].h = b[7 + i * 3] >> 4;
                        d->comp[i].v = b[7 + i * 3] & 15;
                        d->comp[i].tq = b[8 + i * 3] & 3;
                        if (d->comp[i].h < 1 || d->comp[i].h > 2 || d->comp[i].v < 1 || d->comp[i].v > 2) return -6;
                        if (d->comp[i].h > d->hmax) d->hmax = d->comp[i].h;
                        if (d->comp[i].v > d->vmax) d->vmax = d->comp[i].v;
                    }
                    d->sof = 1;
                    break;
                case 0xC2: case 0xC3: case 0xC5: case 0xC6: case 0xC7: case 0xC9: case 0xCA: case 0xCB:
                    return -7; /* progressive / lossless / arithmetic */
                case 0xC4:
                    while (b < be) {
                        int tc = b[0] >> 4, th = b[0] & 15, n = 0;
                        const uint8_t *counts = b + 1;
                        huff_t *h;
                        uint16_t raw_size;
                        if (tc > 1 || th > 3 || b + 17 > be) return -8;
                        for (i = 0; i < 16; i++) n += counts[i];
                        if (n > 256 || b + 17 + n > be) return -8;
                        h = tc ? &d->ac[th] : &d->dc[th];
                        raw_size = (uint16_t)(16 + n);
                        if (!h->valid || h->raw_size != raw_size || memcmp(h->raw, counts, raw_size) != 0) {
                            h->valid = 0;
                            if (build_huff(h, counts, b + 17, n)) return -8;
                            memcpy(h->raw, counts, raw_size);
                            h->raw_size = raw_size;
                        }
                        b += 17 + n;
                    }
                    break;
                case 0xDD:
                    if (((b[0] << 8) | b[1]) != 0) return -9; /* restart intervals not used by THP */
                    break;
                case 0xDA: {
                    int ns = b[0];
                    if (!d->sof || ns != d->ncomp) return -10;
                    for (i = 0; i < ns; i++) {
                        int cid = b[1 + i * 2], k;
                        for (k = 0; k < d->ncomp; k++)
                            if (d->comp[k].id == cid) {
                                d->comp[k].td = b[2 + i * 2] >> 4;
                                d->comp[k].ta = b[2 + i * 2] & 15;
                            }
                    }
                    d->scan = p + 2 + len;
                    return (int)(d->scan - s) > 0 ? 0 : -10;
                }
                default: break; /* APPn, COM */
            }
        }
        p += 2 + len;
    }
}

static int check(dec_t *d)
{
    int i;
    if (d->width < 16 || d->height < 8) return -1;
    if (d->ncomp == 3) {
        if (d->comp[1].h != 1 || d->comp[1].v != 1 || d->comp[2].h != 1 || d->comp[2].v != 1) return -2;
        if (d->comp[0].h != d->hmax || d->comp[0].v != d->vmax) return -2;
    } else if (d->comp[0].h != 1 || d->comp[0].v != 1) return -2;
    if (d->width % (8 * d->hmax) || d->height % (8 * d->vmax)) return -3;
    for (i = 0; i < d->ncomp; i++) {
        const comp_t *c = &d->comp[i];
        if (!d->qvalid[c->tq] || c->td > 3 || c->ta > 3 || !d->dc[c->td].valid || !d->ac[c->ta].valid) return -4;
    }
    return 0;
}

int thp_jpeg_probe(const uint8_t *data, size_t size, thp_jpeg_info *info)
{
    dec_t *d = &D;
    int r = parse(d, data, size);
    if (r) return r;
    r = check(d);
    if (r) return 100 + r;
    if (info) {
        info->width = d->width; info->height = d->height; info->ncomp = d->ncomp;
        info->hs = d->comp[0].h; info->vs = d->comp[0].v;
    }
    return 0;
}

/* ------------------------------------------------------------------ entropy decoding
 * The stream has no byte stuffing, so the bit position can index the bytes directly: peek() returns the next >= 25 bits at
 * the top of a 32-bit word with one unaligned load, a byte swap and a shift (the technique of Melee HD's thp_video.cpp). */
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#define THP_NEON 1
#endif

static inline uint32_t peek(const uint8_t *base, uint32_t pos)
{
    uint32_t w;
    memcpy(&w, base + (pos >> 3), 4);
    return __builtin_bswap32(w) << (pos & 7);
}

static inline int extend(uint32_t v, int s) { return v < (1u << (s - 1)) ? (int)v - (1 << s) + 1 : (int)v; }

static int slow_symbol(const huff_t *h, uint32_t w, int *len)
{
    uint32_t code16 = w >> 16;
    int l;
    for (l = 10; l <= 16; l++) {
        int32_t code = (int32_t)(code16 >> (16 - l));
        if (h->maxcode[l] >= 0 && code <= h->maxcode[l]) {
            *len = l;
            return h->vals[(code + h->valoff[l]) & 255];
        }
    }
    *len = 16; /* corrupt data */
    return 0;
}

/* Speed switches (thp_jpeg_fast, MP5_THP_FASTDEC): same pixels, fewer instructions.  A table that gives the run, the length and the value
 * of a short AC code in one load; an inline block clear; the IDCT leaves out the right half of a block that has nothing in it. */
int thp_jpeg_fast = 1;

#define FAST_AC_BITS 10
typedef struct {
    float v;       /* the decoded coefficient, before dequantisation */
    uint32_t info; /* code + value bits (bits 0-7), zero run (8-15); 0 = take the long way */
} fastac_t;
static fastac_t s_fastac[4][1 << FAST_AC_BITS];

static void build_fast_ac(int th, const huff_t *h)
{
    int i;
    for (i = 0; i < (1 << FAST_AC_BITS); i++) {
        unsigned e = h->look[i >> (FAST_AC_BITS - 9)];
        int len = (int)(e >> 8), rs = (int)(e & 255), s = rs & 15;
        s_fastac[th][i].v = 0.0f;
        s_fastac[th][i].info = 0;
        if (!e || !s || len + s > FAST_AC_BITS) continue;
        s_fastac[th][i].v = (float)extend((uint32_t)(i >> (FAST_AC_BITS - len - s)) & ((1u << s) - 1u), s);
        s_fastac[th][i].info = (uint32_t)((rs >> 4) << 8) | (uint32_t)(len + s);
    }
}

/* Decodes one block into blk (natural order, dequantised, AAN-scaled); returns the number of zigzag entries consumed.  *cols gets the OR of
 * the natural positions written (bit 2 clear: nothing in columns 4-7). */
static inline int decode_block(const uint8_t *base, uint32_t *ppos, comp_t *c, const dec_t *d, float *blk, unsigned *cols)
{
    const huff_t *dct = &d->dc[c->td], *act = &d->ac[c->ta];
    const float *qz = d->qz[c->tq];
    uint32_t pos = *ppos, w;
    const fastac_t *fac = thp_jpeg_fast ? s_fastac[c->ta] : NULL;
    unsigned used = 0;
    int k = 1;
#ifdef THP_NEON
    if (fac) {
        const float32x4_t z = vdupq_n_f32(0.0f);
        int i;
        for (i = 0; i < 64; i += 8) { vst1q_f32(blk + i, z); vst1q_f32(blk + i + 4, z); }
    } else
#endif
        memset(blk, 0, 64 * sizeof(float));
    w = peek(base, pos);
    {
        unsigned e = dct->look[w >> 23];
        int len, s;
        if (e) { len = (int)(e >> 8); s = (int)(e & 255); } else s = slow_symbol(dct, w, &len);
        pos += (uint32_t)len;
        if (s) {
            uint32_t v;
            s &= 15;
            v = peek(base, pos) >> (32 - s);
            pos += (uint32_t)s;
            c->pred += extend(v, s);
        }
    }
    blk[0] = (float)c->pred * qz[0];
    while (k < 64) {
        unsigned e;
        int len, rs, s;
        w = peek(base, pos);
        if (fac) {
            const fastac_t *f = &fac[w >> (32 - FAST_AC_BITS)];
            const uint32_t info = f->info;
            if (info) {
                k += (int)(info >> 8);
                pos += info & 255;
                if (k > 63) k = 63; /* corrupt: stay inside the block */
                used |= zz[k];
                blk[zz[k]] = f->v * qz[k];
                k++;
                continue;
            }
        }
        e = act->look[w >> 23];
        if (e) { len = (int)(e >> 8); rs = (int)(e & 255); } else rs = slow_symbol(act, w, &len);
        s = rs & 15;
        if (s) {
            uint32_t v;
            k += rs >> 4;
            if (e) { v = (w << len) >> (32 - s); pos += (uint32_t)(len + s); }
            else { pos += (uint32_t)len; v = peek(base, pos) >> (32 - s); pos += (uint32_t)s; }
            if (k > 63) k = 63; /* corrupt: stay inside the block */
            used |= zz[k];
            blk[zz[k]] = (float)extend(v, s) * qz[k];
            k++;
        } else {
            pos += (uint32_t)len;
            if ((rs >> 4) == 15) k += 16; else break;
        }
    }
    *ppos = pos;
    *cols = fac ? used : 4u;
    return k;
}

/* ------------------------------------------------------------------ IDCT (AAN, as libjpeg jidctflt; 1/8 and AAN scale are in qz) */
static inline uint8_t topix(float v)
{
    v += 128.5f;
    return v <= 0.0f ? 0 : v >= 255.0f ? 255 : (uint8_t)v;
}

#ifdef THP_NEON
#define IDCT_1D_NEON(i0, i1, i2, i3, i4, i5, i6, i7, o0, o1, o2, o3, o4, o5, o6, o7) \
    { \
        float32x4_t t10 = vaddq_f32(i0, i4), t11 = vsubq_f32(i0, i4); \
        float32x4_t t13 = vaddq_f32(i2, i6); \
        float32x4_t t12 = vsubq_f32(vmulq_n_f32(vsubq_f32(i2, i6), 1.414213562f), t13); \
        float32x4_t t0 = vaddq_f32(t10, t13), t3 = vsubq_f32(t10, t13); \
        float32x4_t t1 = vaddq_f32(t11, t12), t2 = vsubq_f32(t11, t12); \
        float32x4_t z13 = vaddq_f32(i5, i3), z10 = vsubq_f32(i5, i3); \
        float32x4_t z11 = vaddq_f32(i1, i7), z12 = vsubq_f32(i1, i7); \
        float32x4_t t7 = vaddq_f32(z11, z13); \
        float32x4_t u11 = vmulq_n_f32(vsubq_f32(z11, z13), 1.414213562f); \
        float32x4_t z5 = vmulq_n_f32(vaddq_f32(z10, z12), 1.847759065f); \
        float32x4_t u10 = vsubq_f32(vmulq_n_f32(z12, 1.082392200f), z5); \
        float32x4_t u12 = vaddq_f32(vmulq_n_f32(z10, -2.613125930f), z5); \
        float32x4_t t6 = vsubq_f32(u12, t7); \
        float32x4_t t5 = vsubq_f32(u11, t6); \
        float32x4_t t4 = vaddq_f32(u10, t5); \
        o0 = vaddq_f32(t0, t7); o7 = vsubq_f32(t0, t7); o1 = vaddq_f32(t1, t6); o6 = vsubq_f32(t1, t6); \
        o2 = vaddq_f32(t2, t5); o5 = vsubq_f32(t2, t5); o4 = vaddq_f32(t3, t4); o3 = vsubq_f32(t3, t4); \
    }

static inline void transpose4(float32x4_t *a, float32x4_t *b, float32x4_t *c, float32x4_t *d)
{
    float32x4x2_t t0 = vtrnq_f32(*a, *b), t1 = vtrnq_f32(*c, *d);
    *a = vcombine_f32(vget_low_f32(t0.val[0]), vget_low_f32(t1.val[0]));
    *b = vcombine_f32(vget_low_f32(t0.val[1]), vget_low_f32(t1.val[1]));
    *c = vcombine_f32(vget_high_f32(t0.val[0]), vget_high_f32(t1.val[0]));
    *d = vcombine_f32(vget_high_f32(t0.val[1]), vget_high_f32(t1.val[1]));
}

/* 8x8 IDCT of blk (row-major floats) into 8 rows of 8 pixels */
static inline void idct8x8_rows(const float *blk, uint8x8_t rows[8], int right)
{
    float32x4_t a[8], b[8], ta[8], tb[8], r0[8], r1[8];
    uint8x8_t c[8];
    const float32x4_t bias = vdupq_n_f32(128.5f);
    int i, x;
    for (i = 0; i < 8; i++) a[i] = vld1q_f32(blk + i * 8);
    IDCT_1D_NEON(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], ta[0], ta[1], ta[2], ta[3], ta[4], ta[5], ta[6], ta[7]);
    transpose4(&ta[0], &ta[1], &ta[2], &ta[3]);
    transpose4(&ta[4], &ta[5], &ta[6], &ta[7]);
    if (right) {
        for (i = 0; i < 8; i++) b[i] = vld1q_f32(blk + i * 8 + 4);
        IDCT_1D_NEON(b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], tb[0], tb[1], tb[2], tb[3], tb[4], tb[5], tb[6], tb[7]);
        transpose4(&tb[0], &tb[1], &tb[2], &tb[3]);
        transpose4(&tb[4], &tb[5], &tb[6], &tb[7]);
    } else {
        for (i = 0; i < 8; i++) tb[i] = vdupq_n_f32(0.0f);
    }
    IDCT_1D_NEON(ta[0], ta[1], ta[2], ta[3], tb[0], tb[1], tb[2], tb[3], r0[0], r0[1], r0[2], r0[3], r0[4], r0[5], r0[6], r0[7]);
    IDCT_1D_NEON(ta[4], ta[5], ta[6], ta[7], tb[4], tb[5], tb[6], tb[7], r1[0], r1[1], r1[2], r1[3], r1[4], r1[5], r1[6], r1[7]);
    for (x = 0; x < 8; x++) {
        uint32x4_t lo = vcvtq_u32_f32(vaddq_f32(r0[x], bias)), hi = vcvtq_u32_f32(vaddq_f32(r1[x], bias));
        c[x] = vqmovn_u16(vcombine_u16(vqmovn_u32(lo), vqmovn_u32(hi)));
    }
    {
        uint8x8x2_t t0 = vtrn_u8(c[0], c[1]), t1 = vtrn_u8(c[2], c[3]), t2 = vtrn_u8(c[4], c[5]), t3 = vtrn_u8(c[6], c[7]);
        uint16x4x2_t u0 = vtrn_u16(vreinterpret_u16_u8(t0.val[0]), vreinterpret_u16_u8(t1.val[0]));
        uint16x4x2_t u1 = vtrn_u16(vreinterpret_u16_u8(t0.val[1]), vreinterpret_u16_u8(t1.val[1]));
        uint16x4x2_t u2 = vtrn_u16(vreinterpret_u16_u8(t2.val[0]), vreinterpret_u16_u8(t3.val[0]));
        uint16x4x2_t u3 = vtrn_u16(vreinterpret_u16_u8(t2.val[1]), vreinterpret_u16_u8(t3.val[1]));
        uint32x2x2_t r04 = vtrn_u32(vreinterpret_u32_u16(u0.val[0]), vreinterpret_u32_u16(u2.val[0]));
        uint32x2x2_t r26 = vtrn_u32(vreinterpret_u32_u16(u0.val[1]), vreinterpret_u32_u16(u2.val[1]));
        uint32x2x2_t r15 = vtrn_u32(vreinterpret_u32_u16(u1.val[0]), vreinterpret_u32_u16(u3.val[0]));
        uint32x2x2_t r37 = vtrn_u32(vreinterpret_u32_u16(u1.val[1]), vreinterpret_u32_u16(u3.val[1]));
        rows[0] = vreinterpret_u8_u32(r04.val[0]); rows[4] = vreinterpret_u8_u32(r04.val[1]);
        rows[2] = vreinterpret_u8_u32(r26.val[0]); rows[6] = vreinterpret_u8_u32(r26.val[1]);
        rows[1] = vreinterpret_u8_u32(r15.val[0]); rows[5] = vreinterpret_u8_u32(r15.val[1]);
        rows[3] = vreinterpret_u8_u32(r37.val[0]); rows[7] = vreinterpret_u8_u32(r37.val[1]);
    }
}
#endif

static void idct_px(const float *in0, int count, uint8_t *out)
{
    float ws[64];
    int col, row;
    if (count <= 1) { memset(out, topix(in0[0]), 64); return; }
    for (col = 0; col < 8; col++) {
        const float *in = in0 + col;
        float *w = ws + col;
        float tmp0 = in[0], tmp1 = in[16], tmp2 = in[32], tmp3 = in[48];
        float tmp10 = tmp0 + tmp2, tmp11 = tmp0 - tmp2;
        float tmp13 = tmp1 + tmp3, tmp12 = (tmp1 - tmp3) * 1.414213562f - tmp13;
        float tmp4, tmp5, tmp6, tmp7, z13, z10, z11, z12, z5;
        tmp0 = tmp10 + tmp13; tmp3 = tmp10 - tmp13; tmp1 = tmp11 + tmp12; tmp2 = tmp11 - tmp12;
        tmp4 = in[8]; tmp5 = in[24]; tmp6 = in[40]; tmp7 = in[56];
        z13 = tmp6 + tmp5; z10 = tmp6 - tmp5; z11 = tmp4 + tmp7; z12 = tmp4 - tmp7;
        tmp7 = z11 + z13;
        tmp11 = (z11 - z13) * 1.414213562f;
        z5 = (z10 + z12) * 1.847759065f;
        tmp10 = 1.082392200f * z12 - z5;
        tmp12 = -2.613125930f * z10 + z5;
        tmp6 = tmp12 - tmp7; tmp5 = tmp11 - tmp6; tmp4 = tmp10 + tmp5;
        w[0] = tmp0 + tmp7; w[56] = tmp0 - tmp7; w[8] = tmp1 + tmp6; w[48] = tmp1 - tmp6;
        w[16] = tmp2 + tmp5; w[40] = tmp2 - tmp5; w[32] = tmp3 + tmp4; w[24] = tmp3 - tmp4;
    }
    for (row = 0; row < 8; row++) {
        const float *w = ws + row * 8;
        uint8_t *o = out + row * 8;
        float tmp10 = w[0] + w[4], tmp11 = w[0] - w[4];
        float tmp13 = w[2] + w[6], tmp12 = (w[2] - w[6]) * 1.414213562f - tmp13;
        float tmp0 = tmp10 + tmp13, tmp3 = tmp10 - tmp13, tmp1 = tmp11 + tmp12, tmp2 = tmp11 - tmp12;
        float z13 = w[5] + w[3], z10 = w[5] - w[3], z11 = w[1] + w[7], z12 = w[1] - w[7];
        float tmp7 = z11 + z13, z5, tmp6, tmp5, tmp4;
        tmp11 = (z11 - z13) * 1.414213562f;
        z5 = (z10 + z12) * 1.847759065f;
        tmp10 = 1.082392200f * z12 - z5;
        tmp12 = -2.613125930f * z10 + z5;
        tmp6 = tmp12 - tmp7; tmp5 = tmp11 - tmp6; tmp4 = tmp10 + tmp5;
        o[0] = topix(tmp0 + tmp7); o[7] = topix(tmp0 - tmp7); o[1] = topix(tmp1 + tmp6); o[6] = topix(tmp1 - tmp6);
        o[2] = topix(tmp2 + tmp5); o[5] = topix(tmp2 - tmp5); o[4] = topix(tmp3 + tmp4); o[3] = topix(tmp3 - tmp4);
    }
}

/* decode the next block and store it as two I8 tiles at block position (bx, by) of a plane with `tpr` tiles per row */
static inline void store_block(const uint8_t *base, uint32_t *pos, comp_t *c, const dec_t *d, uint8_t *plane, int tpr, int bx, int by)
{
    float blk[64] __attribute__((aligned(16)));
    unsigned cols;
    int n = decode_block(base, pos, c, d, blk, &cols);
    uint8_t *t0, *t1;
    if (!plane) return;
    t0 = plane + ((size_t)(by * 2) * tpr + bx) * 32;
    t1 = t0 + (size_t)tpr * 32;
#ifdef THP_NEON
    if (n > 1) {
        uint8x8_t rows[8];
        idct8x8_rows(blk, rows, (cols & 4) != 0);
        vst1_u8(t0, rows[0]); vst1_u8(t0 + 8, rows[1]); vst1_u8(t0 + 16, rows[2]); vst1_u8(t0 + 24, rows[3]);
        vst1_u8(t1, rows[4]); vst1_u8(t1 + 8, rows[5]); vst1_u8(t1 + 16, rows[6]); vst1_u8(t1 + 24, rows[7]);
        return;
    }
    {
        const uint8x8_t p = vdup_n_u8(topix(blk[0]));
        int i;
        for (i = 0; i < 32; i += 8) { vst1_u8(t0 + i, p); vst1_u8(t1 + i, p); }
        return;
    }
#else
    {
        uint8_t px[64];
        idct_px(blk, n, px);
        memcpy(t0, px, 32);
        memcpy(t1, px + 32, 32);
    }
#endif
}

int thp_jpeg_decode_i8(const uint8_t *data, size_t size, uint8_t *tileY, uint8_t *tileU, uint8_t *tileV, thp_jpeg_info *info)
{
    dec_t *d = &D;
    int r, mx, my, mcux, mcuy, i, ytpr, ctpr;
    uint32_t pos, limit_bits;
    r = parse(d, data, size);
    if (r) return r;
    r = check(d);
    if (r) return 100 + r;
    if (info) {
        info->width = d->width; info->height = d->height; info->ncomp = d->ncomp;
        info->hs = d->comp[0].h; info->vs = d->comp[0].v;
    }
    pos = (uint32_t)(d->scan - data) * 8;
    limit_bits = (uint32_t)size * 8;
    mcux = d->width / (8 * d->hmax);
    mcuy = d->height / (8 * d->vmax);
    ytpr = d->width / 8;
    ctpr = d->width / d->hmax / 8;
    for (i = 0; i < 3; i++) d->comp[i].pred = 0;
    if (thp_jpeg_fast)
        for (i = 0; i < d->ncomp; i++) {
            const int ta = d->comp[i].ta;
            if (!d->ac[ta].fast) { build_fast_ac(ta, &d->ac[ta]); d->ac[ta].fast = 1; }
        }
    for (my = 0; my < mcuy; my++) {
        for (mx = 0; mx < mcux; mx++) {
            int hv, vv;
            if (pos + 64 > limit_bits) return 0; /* ran out of data (truncated picture): keep what was decoded */
            for (i = 0; i < d->ncomp; i++) {
                comp_t *c = &d->comp[i];
                for (vv = 0; vv < c->v; vv++)
                    for (hv = 0; hv < c->h; hv++) {
                        if (i == 0) store_block(data, &pos, c, d, tileY, ytpr, mx * c->h + hv, my * c->v + vv);
                        else store_block(data, &pos, c, d, i == 1 ? tileU : tileV, ctpr, mx, my);
                    }
            }
        }
    }
    return 0;
}

size_t thp_jpeg_to_standard(const uint8_t *data, size_t size, uint8_t *out, size_t outcap)
{
    dec_t *d = &D;
    size_t hdr, o, n;
    const uint8_t *p, *e;
    if (parse(d, data, size)) return 0;
    hdr = (size_t)(d->scan - data);
    if (hdr > outcap) return 0;
    memcpy(out, data, hdr);
    o = hdr;
    /* entropy data runs up to the EOI (the last FFD9 before the zero padding) */
    n = size;
    while (n >= 2 && !(data[n - 2] == 0xFF && data[n - 1] == 0xD9)) n--;
    if (n < hdr + 2) return 0;
    p = data + hdr;
    e = data + n - 2;
    while (p < e) {
        const uint8_t *ff = (const uint8_t *)memchr(p, 0xFF, (size_t)(e - p));
        size_t run = ff ? (size_t)(ff - p) : (size_t)(e - p);
        if (o + run + (ff ? 2u : 0u) > outcap) return 0;
        if (run) { memcpy(out + o, p, run); o += run; }
        if (!ff) break;
        out[o++] = 0xFF;
        out[o++] = 0x00;
        p = ff + 1;
    }
    if (o + 2 > outcap) return 0;
    out[o++] = 0xFF; out[o++] = 0xD9;
    return o;
}

void thp_tile_i8(uint8_t *dst, const uint8_t *src, int stride, int w, int h)
{
    int tpr = w / 8, x, y, r;
    for (y = 0; y < h / 4; y++)
        for (x = 0; x < tpr; x++)
            for (r = 0; r < 4; r++) memcpy(dst + ((size_t)y * tpr + x) * 32 + r * 8, src + (size_t)(y * 4 + r) * stride + x * 8, 8);
}
