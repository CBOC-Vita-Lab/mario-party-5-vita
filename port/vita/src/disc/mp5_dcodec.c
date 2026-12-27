/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mp5_dcodec.h"

#include <stdlib.h>
#include <string.h>

#include "zstd.h"
#include "bzlib.h"
#include "LzmaDec.h"
#include "Lzma2Dec.h"

struct Mp5DCodec {
    int method;
    ZSTD_DCtx* zstd;
    CLzmaDec lzma;
    CLzma2Dec lzma2;
    int lzma_ready;
    uint8_t props[8];
    unsigned nprops;
};

static void* sz_alloc(ISzAllocPtr p, size_t n) { (void) p; return malloc(n); }
static void sz_free(ISzAllocPtr p, void* a) { (void) p; free(a); }
static const ISzAlloc k_alloc = { sz_alloc, sz_free };

/* bzip2 built with BZ_NO_STDIO asks for this when it finds its own state damaged (never with checked input); stop that one decode instead of the game */
void bz_internal_error(int errcode) { (void) errcode; }

Mp5DCodec* mp5_dcodec_new(int method, const uint8_t* props, unsigned nprops)
{
    Mp5DCodec* c = (Mp5DCodec*) calloc(1, sizeof *c);
    if (!c) return NULL;
    c->method = method;
    if (props && nprops <= sizeof c->props) { memcpy(c->props, props, nprops); c->nprops = nprops; }
    switch (method) {
        case MP5_DM_NONE: case MP5_DM_ZLIB: case MP5_DM_BZIP2: break;
        case MP5_DM_ZSTD:
            c->zstd = ZSTD_createDCtx();
            if (!c->zstd) goto fail;
            break;
        case MP5_DM_LZMA:
            if (c->nprops < 5) goto fail;
            LzmaDec_Construct(&c->lzma);
            if (LzmaDec_AllocateProbs(&c->lzma, c->props, 5, &k_alloc) != SZ_OK) goto fail;
            c->lzma_ready = 1;
            break;
        case MP5_DM_LZMA2:
            if (c->nprops < 1 || c->props[0] > 40) goto fail;
            Lzma2Dec_Construct(&c->lzma2);
            if (Lzma2Dec_AllocateProbs(&c->lzma2, c->props[0], &k_alloc) != SZ_OK) goto fail;
            c->lzma_ready = 1;
            break;
        default: goto fail;     /* PURGE and anything newer */
    }
    return c;
fail:
    mp5_dcodec_free(c);
    return NULL;
}

void mp5_dcodec_free(Mp5DCodec* c)
{
    if (!c) return;
    if (c->zstd) ZSTD_freeDCtx(c->zstd);
    if (c->lzma_ready && c->method == MP5_DM_LZMA) LzmaDec_FreeProbs(&c->lzma, &k_alloc);
    if (c->lzma_ready && c->method == MP5_DM_LZMA2) Lzma2Dec_FreeProbs(&c->lzma2, &k_alloc);
    free(c);
}

int mp5_dcodec_run(Mp5DCodec* c, const void* src, size_t n, void* dst, size_t dst_len)
{
    if (!c) return -1;
    if (dst_len == 0) return 0;
    switch (c->method) {
        case MP5_DM_NONE:
            if (n < dst_len) return -1;
            memcpy(dst, src, dst_len);
            return 0;
        case MP5_DM_ZSTD: {
            const size_t r = ZSTD_decompressDCtx(c->zstd, dst, dst_len, src, n);
            return (!ZSTD_isError(r) && r == dst_len) ? 0 : -1;
        }
        case MP5_DM_BZIP2: {
            unsigned int out = (unsigned int) dst_len;
            const int r = BZ2_bzBuffToBuffDecompress((char*) dst, &out, (char*) (uintptr_t) src, (unsigned int) n, 0, 0);
            return (r == BZ_OK && out == dst_len) ? 0 : -1;
        }
        case MP5_DM_ZLIB:
            return mp5_inflate_zlib(src, n, dst, dst_len) == (long) dst_len ? 0 : -1;
        case MP5_DM_LZMA: {
            /* the whole output buffer is the dictionary: one flat decode, nothing is copied twice */
            CLzmaDec* d = &c->lzma;
            SizeT in = n;
            ELzmaStatus st;
            d->dic = (Byte*) dst; d->dicBufSize = dst_len;
            LzmaDec_Init(d);
            if (LzmaDec_DecodeToDic(d, dst_len, (const Byte*) src, &in, LZMA_FINISH_ANY, &st) != SZ_OK) return -1;
            return d->dicPos == dst_len ? 0 : -1;
        }
        case MP5_DM_LZMA2: {
            CLzma2Dec* d = &c->lzma2;
            SizeT in = n;
            ELzmaStatus st;
            Lzma2Dec_Init(d);
            d->decoder.dic = (Byte*) dst; d->decoder.dicBufSize = dst_len; d->decoder.dicPos = 0;
            if (Lzma2Dec_DecodeToDic(d, dst_len, (const Byte*) src, &in, LZMA_FINISH_ANY, &st) != SZ_OK) return -1;
            return d->decoder.dicPos == dst_len ? 0 : -1;
        }
        default: return -1;
    }
}
