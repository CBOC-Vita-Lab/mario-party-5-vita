/* MP5 native port: THP frames on the Vita's hardware JPEG decoder (SceJpeg). Compiled only with THP_USE_VITA_JPEG (cmake option
 * MP5_THP_VITA_HW). The frame is made a standard JPEG (byte stuffing put back, thp_jpeg_to_standard), decoded by
 * sceJpegDecodeMJpegYCbCr into physically contiguous memory, and the planar YCbCr 4:2:0 output is re-tiled into GX I8 planes.
 *
 * NOT YET VERIFIED ON HARDWARE (this build host has no Vita). The layout of the codec output is not documented, so the first
 * hardware picture of every movie size is compared against the software decoder (planes Y,U,V then Y,V,U; luma/chroma mean
 * difference); a mismatch makes thp_vita_decode() fail, and thp_port.c then uses the software decoder from there on. The calling
 * convention (argument order, pitch in the return value) follows Melee HD's platforms/vita-hd/src/jpeg_hw.c, which was tested on
 * a console: the vitasdk header psp2/jpeg.h declares sceJpegDecodeMJpegYCbCr with the wrong argument order, so it is not included. */
#include "thp_port.h"
#include <stdlib.h>
#include <string.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/processmgr.h>
#ifdef __ARM_NEON
#include <arm_neon.h>
#endif

struct jpeg_init_param { uint32_t size; int32_t max_split_decoder; int32_t option; };
struct jpeg_pitch { uint32_t x, y; };
struct jpeg_output_info {
    int32_t color_space;
    uint16_t image_width, image_height;
    uint32_t output_buffer_size, temp_buffer_size, coefficient_buffer_size;
    struct jpeg_pitch pitch[4];
};
extern int sceJpegInitMJpegWithParam(const struct jpeg_init_param *p);
extern int sceJpegGetOutputInfo(const uint8_t *jpeg, uint32_t size, int32_t fmt, int32_t mode, struct jpeg_output_info *out);
extern int sceJpegDecodeMJpegYCbCr(const uint8_t *jpeg, uint32_t size, uint8_t *yuv, uint32_t yuv_size, int32_t mode, void *coef, uint32_t coef_size);

#define JPEG_NO_CSC_OUTPUT (-1)
#define JPEG_SAMPLING_MASK 0x0000ffffu
#define JPEG_SAMPLING_H2V2 0x00000202u
#define JPEG_COLOR_SPACE_MASK 0xffff0000u
#define JPEG_COLOR_SPACE_YCBCR 0x00020000u

static struct {
    int inited, failed;
    int vfail;         /* first-picture check failed: software for the rest of THIS movie (thp_vita_close() clears it) */
    SceUID uid;
    uint8_t *in, *coef, *out;
    uint32_t inCap, coefCap, outCap;
    uint8_t *stage;    /* cached RAM staging buffer for byte-stuffing before single memcpy into uncached H.in */
    size_t stageCap;
    struct jpeg_output_info oi; /* cached sceJpegGetOutputInfo result per (oiW, oiH) */
    uint32_t oiW, oiH;
    int oiValid;
    int verified;      /* 0 = layout not checked for this size, 1 = ok */
    int swapUV;
    uint32_t vw, vh;   /* size the layout was verified for */
} H = { .uid = -1 };

static uint32_t up(uint32_t v, uint32_t a) { return (v + a - 1) & ~(a - 1); }

int thp_vita_init(void)
{
    struct jpeg_init_param p;
    int r;
    if (H.inited) return 0;
    if (H.failed) return -1;
    p.size = sizeof(p); p.max_split_decoder = 0; p.option = 0;
    r = sceJpegInitMJpegWithParam(&p);
    if (r < 0) { H.failed = 1; return -1; }
    H.inited = 1;
    H.uid = -1;
    return 0;
}

static int ensure_mem(uint32_t inNeed, uint32_t coefNeed, uint32_t outNeed)
{
    static const struct { SceKernelMemBlockType type; uint64_t align; } kinds[2] = {
        { SCE_KERNEL_MEMBLOCK_TYPE_USER_MAIN_PHYCONT_NC_RW, 1ull << 20 },   /* 1 MiB granules */
        { SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,           256ull << 10 }, /* 256 KiB granules fallback (e.g. 0x80024302) */
    };
    uint64_t total, allocSize;
    uint32_t inCap, coefCap, outCap;
    void *base = NULL;
    SceUID uid = -1;
    int k;
    if (inNeed > (8u << 20) || coefNeed > (8u << 20) || outNeed > (8u << 20)) return -1;
    inNeed = up(inNeed ? inNeed : 256u, 256u);
    coefNeed = up(coefNeed ? coefNeed : 256u, 256u);
    outNeed = up(outNeed ? outNeed : 256u, 256u);
    if (H.uid >= 0 && H.inCap >= inNeed && H.coefCap >= coefNeed && H.outCap >= outNeed) return 0;
    if (H.uid >= 0) {
        sceKernelFreeMemBlock(H.uid);
        H.uid = -1;
        H.in = H.coef = H.out = NULL;
        H.inCap = H.coefCap = H.outCap = 0;
    }
    inCap = inNeed; coefCap = coefNeed; outCap = outNeed;
    total = (uint64_t)inCap + (uint64_t)coefCap + (uint64_t)outCap;
    if (total == 0) return -1;
    for (k = 0; k < 2; k++) {
        allocSize = (total + kinds[k].align - 1ull) & ~(kinds[k].align - 1ull);
        if (allocSize == 0 || allocSize > (16ull << 20)) continue;
        uid = sceKernelAllocMemBlock("thp_jpeg", kinds[k].type, (SceSize)allocSize, NULL);
        if (uid < 0) continue;
        if (sceKernelGetMemBlockBase(uid, &base) < 0 || !base) {
            sceKernelFreeMemBlock(uid);
            uid = -1;
            base = NULL;
            continue;
        }
        break;
    }
    if (k == 2 || uid < 0 || !base) return -1;
    H.uid = uid; H.in = base; H.coef = H.in + inCap; H.out = H.coef + coefCap;
    H.inCap = inCap; H.coefCap = coefCap; H.outCap = outCap;
    return 0;
}

#ifndef __ARM_NEON
/* The decoder output lives in uncached memory: reading it a few bytes at a time, as the scalar tiler does, is slow. Copy four
 * rows at a time with memcpy (bursts) into a small cached band, then tile from the band. Same output bytes as thp_tile_i8(). */
static uint8_t s_band[4 * 1024] __attribute__((aligned(64)));
#endif
uint32_t thp_vita_retile_us, thp_vita_jpeg_us; /* last frame, for the movie statistics */

static void retile(uint8_t *dst, const uint8_t *src, int stride, int w, int h)
{
    int tpr = w / 8, x, y;
#ifdef __ARM_NEON
    if ((w & 7) || (h & 3)) { thp_tile_i8(dst, src, stride, w, h); return; }
    for (y = 0; y < h / 4; y++) {
        const uint8_t *s0 = src + (size_t)(y * 4) * stride;
        uint8_t *d = dst + (size_t)y * tpr * 32;
        for (x = 0; x + 1 < tpr; x += 2, s0 += 16, d += 64) {
            uint8x16_t r0 = vld1q_u8(s0);
            uint8x16_t r1 = vld1q_u8(s0 + stride);
            uint8x16_t r2 = vld1q_u8(s0 + stride * 2);
            uint8x16_t r3 = vld1q_u8(s0 + stride * 3);
            vst1_u8(d +  0, vget_low_u8(r0)); vst1_u8(d + 32, vget_high_u8(r0));
            vst1_u8(d +  8, vget_low_u8(r1)); vst1_u8(d + 40, vget_high_u8(r1));
            vst1_u8(d + 16, vget_low_u8(r2)); vst1_u8(d + 48, vget_high_u8(r2));
            vst1_u8(d + 24, vget_low_u8(r3)); vst1_u8(d + 56, vget_high_u8(r3));
        }
        if (x < tpr) {
            vst1_u8(d +  0, vld1_u8(s0));
            vst1_u8(d +  8, vld1_u8(s0 + stride));
            vst1_u8(d + 16, vld1_u8(s0 + stride * 2));
            vst1_u8(d + 24, vld1_u8(s0 + stride * 3));
        }
    }
#else
    int r;
    if (w > 1024 || stride > 1024 || (w & 7) || (h & 3)) { thp_tile_i8(dst, src, stride, w, h); return; }
    for (y = 0; y < h / 4; y++) {
        for (r = 0; r < 4; r++) memcpy(s_band + r * 1024, src + (size_t)(y * 4 + r) * stride, (size_t)w);
        for (x = 0; x < tpr; x++) {
            uint8_t *d = dst + ((size_t)y * tpr + x) * 32;
            for (r = 0; r < 4; r++) memcpy(d + r * 8, s_band + r * 1024 + x * 8, 8);
        }
    }
#endif
}

/* once per movie (THPSimpleClose): give the contiguous block back and forget the per-movie verdicts */
void thp_vita_close(void)
{
    if (H.inited && H.uid >= 0) { sceKernelFreeMemBlock(H.uid); H.uid = -1; }
    H.in = H.coef = H.out = NULL; H.inCap = H.coefCap = H.outCap = 0;
    free(H.stage); H.stage = NULL; H.stageCap = 0;
    H.oiValid = 0; H.oiW = H.oiH = 0;
    H.verified = 0; H.swapUV = 0; H.vw = H.vh = 0; H.vfail = 0;
}

static int plane_diff(const uint8_t *hw, int stride, const uint8_t *swTiles, int w, int h)
{
    /* mean absolute difference between a linear hardware plane and software I8 tiles, sampled every 5th pixel */
    long sum = 0, n = 0;
    int x, y, tpr = w / 8;
    for (y = 0; y < h; y += 3)
        for (x = 0; x < w; x += 5) {
            int s = swTiles[((size_t)(y >> 2) * tpr + (x >> 3)) * 32 + (y & 3) * 8 + (x & 7)], d = hw[(size_t)y * stride + x];
            sum += s > d ? s - d : d - s; n++;
        }
    return n ? (int)(sum / n) : 255;
}

int thp_vita_decode(const uint8_t *data, size_t size, uint8_t *tileY, uint8_t *tileU, uint8_t *tileV, thp_jpeg_info *infoOut)
{
    struct jpeg_output_info oi;
    thp_jpeg_info info;
    size_t n;
    uint32_t pw, ph, cw, ch, yb, cb;
    int r;
    const uint8_t *py, *pu, *pv;
    uint32_t t0;
    if (!data || size == 0 || size > (4u << 20)) return -1;
    if (H.vfail) return -1;
    if (thp_vita_init() < 0) return -1;
    if (thp_jpeg_probe(data, size, &info) || info.ncomp != 3 || info.hs != 2 || info.vs != 2) return -1;
    if (info.width <= 0 || info.height <= 0 || info.width > 1024 || info.height > 768) return -1;
    {
        uint32_t w16 = up((uint32_t)info.width, 16), h16 = up((uint32_t)info.height, 16);
        uint32_t inNeed = (uint32_t)size * 2u + 4096u;
        uint32_t coefNeed = w16 * h16 * 3u > 262144u ? w16 * h16 * 3u : 262144u;
        uint32_t outNeed = up((uint32_t)info.width, 64) * up((uint32_t)info.height, 32) * 3u / 2u + 4096u;
        int oiHit = H.oiValid && H.oiW == (uint32_t)info.width && H.oiH == (uint32_t)info.height;
        if ((uint64_t)w16 * h16 > 1024ull * 768ull) return -1;
        if (oiHit) {
            if (H.oi.coefficient_buffer_size > coefNeed) coefNeed = H.oi.coefficient_buffer_size;
            if (H.oi.output_buffer_size > outNeed) outNeed = H.oi.output_buffer_size;
        }
        if (H.stageCap < inNeed) {
            size_t cap = up(inNeed, 4096u);
            uint8_t *nb = (uint8_t *)realloc(H.stage, cap);
            if (!nb) return -1;
            H.stage = nb;
            H.stageCap = cap;
        }
        if (ensure_mem(inNeed, coefNeed, outNeed) < 0) return -1;
        n = thp_jpeg_to_standard(data, size, H.stage, H.stageCap);
        if (!n || n > H.inCap) return -1;
        memcpy(H.in, H.stage, n);
        if (!oiHit) {
            memset(&oi, 0, sizeof(oi));
            if (sceJpegGetOutputInfo(H.in, (uint32_t)n, JPEG_NO_CSC_OUTPUT, 0, &oi) < 0) return -1;
            if ((((uint32_t)oi.color_space) & JPEG_COLOR_SPACE_MASK) != JPEG_COLOR_SPACE_YCBCR ||
                (((uint32_t)oi.color_space) & JPEG_SAMPLING_MASK) != JPEG_SAMPLING_H2V2) return -1;
            if ((oi.image_width && oi.image_width != (uint16_t)info.width) ||
                (oi.image_height && oi.image_height != (uint16_t)info.height)) return -1;
            H.oi = oi;
            H.oiW = (uint32_t)info.width;
            H.oiH = (uint32_t)info.height;
            H.oiValid = 1;
            if (oi.output_buffer_size > H.outCap || oi.coefficient_buffer_size > H.coefCap) {
                const uint32_t needCoef = oi.coefficient_buffer_size > H.coefCap ? oi.coefficient_buffer_size : H.coefCap;
                const uint32_t needOut = oi.output_buffer_size > H.outCap ? oi.output_buffer_size : H.outCap;
                if (ensure_mem(inNeed, needCoef, needOut) < 0) return -1;
                if (n > H.inCap) return -1;
                memcpy(H.in, H.stage, n);
            }
        }
    }
    t0 = (uint32_t)sceKernelGetProcessTimeLow();
    r = sceJpegDecodeMJpegYCbCr(H.in, (uint32_t)n, H.out, H.outCap, 0, H.coef, H.coefCap);
    thp_vita_jpeg_us = (uint32_t)sceKernelGetProcessTimeLow() - t0;
    if (r < 0) return -1;
    pw = (uint32_t)r >> 16; ph = (uint32_t)r & 0xffff;
    if (pw < (uint32_t)info.width || ph < (uint32_t)info.height || pw > 4096u || ph > 4096u || pw % 16 || ph % 8) return -1;
    cw = (uint32_t)info.width / 2; ch = (uint32_t)info.height / 2;
    yb = pw * ph; cb = (pw / 2) * (ph / 2);
    if ((uint64_t)yb + 2ull * cb > H.outCap) return -1;
    py = H.out;
    if (!H.verified || H.vw != (uint32_t)info.width || H.vh != (uint32_t)info.height) {
        /* first picture of this size: compare against the software decoder, planes in order Y,U,V or Y,V,U */
        size_t yt = (size_t)info.width * info.height, ct = yt / 4;
        uint8_t *buf = malloc(yt + 2 * ct + 64);
        int ok = 0;
        if (!buf) return -1;
        if (thp_jpeg_decode_i8(data, size, buf, buf + yt, buf + yt + ct, NULL) == 0) {
            int dy = plane_diff(py, (int)pw, buf, info.width, info.height);
            int du = plane_diff(py + yb, (int)(pw / 2), buf + yt, (int)cw, (int)ch), dv = plane_diff(py + yb + cb, (int)(pw / 2), buf + yt + ct, (int)cw, (int)ch);
            int su = plane_diff(py + yb + cb, (int)(pw / 2), buf + yt, (int)cw, (int)ch), sv = plane_diff(py + yb, (int)(pw / 2), buf + yt + ct, (int)cw, (int)ch);
            if (dy <= 4 && du <= 6 && dv <= 6) { ok = 1; H.swapUV = 0; }
            else if (dy <= 4 && su <= 6 && sv <= 6) { ok = 1; H.swapUV = 1; }
        }
        free(buf);
        if (!ok) { H.vfail = 1; return -1; } /* not sticky: the next movie is checked again */
        H.verified = 1; H.vw = (uint32_t)info.width; H.vh = (uint32_t)info.height;
    }
    pu = py + yb + (H.swapUV ? cb : 0);
    pv = py + yb + (H.swapUV ? 0 : cb);
    t0 = (uint32_t)sceKernelGetProcessTimeLow();
    retile(tileY, py, (int)pw, info.width, info.height);
    retile(tileU, pu, (int)(pw / 2), (int)cw, (int)ch);
    retile(tileV, pv, (int)(pw / 2), (int)cw, (int)ch);
    thp_vita_retile_us = (uint32_t)sceKernelGetProcessTimeLow() - t0;
    if (infoOut) *infoOut = info;
    return 0;
}
