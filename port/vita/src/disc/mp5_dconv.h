/* SPDX-License-Identifier: GPL-3.0-or-later */
/* One-time "convert for faster loading": writes the plain disc of an image (RVZ, GCZ, WIA, CISO, ...) as an ISO next to it.  Portable C: file access, free space and the
 * progress report come in through Mp5DConvOps, so the host test drives the code the console runs.
 * Safe by construction: the output is written as <name>.tmp and only renamed into place when every byte is there; a .tmp left by an interrupted run is continued
 * (the last 1 MiB written is written again, the rest is trusted: the source is the same file); an abort (the player cancels, the console sleeps and the game is
 * closed) leaves the .tmp and the source untouched.  The free space is checked before the first byte is written. */
#ifndef MP5_VITA_DCONV_H
#define MP5_VITA_DCONV_H

#include <stddef.h>
#include <stdint.h>
#include "mp5_dimg.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Mp5DConvOps {
    void* ctx;
    uint64_t (*free_bytes)(void* ctx);                                            /* bytes free on the target volume; UINT64_MAX = unknown (then no check) */
    int (*open_tmp)(void* ctx, uint64_t* have, void** h);                         /* creates / opens the .tmp; *have = bytes it already holds (resume point) */
    int (*write)(void* ctx, void* h, const void* data, size_t n, uint64_t off);   /* 0 = ok */
    int (*finish)(void* ctx, void* h);                                            /* flush, close, rename into place: 0 = ok */
    void (*close_keep)(void* ctx, void* h);                                       /* close and keep the .tmp (abort / error: it can be continued) */
    int (*progress)(void* ctx, uint64_t done, uint64_t total);                    /* 1 = abort; may be NULL */
    int (*reset_tmp)(void* ctx, void** h);                                        /* empties the .tmp and reopens it (a .tmp bigger than the whole disc is never a continuation); may be NULL: such a .tmp is a write error */
} Mp5DConvOps;

typedef enum Mp5DConvResult { MP5_CONV_OK = 0, MP5_CONV_NO_SPACE, MP5_CONV_WRITE, MP5_CONV_READ, MP5_CONV_ABORTED, MP5_CONV_ARGS } Mp5DConvResult;

#define MP5_CONV_STEP (1u << 20)
#define MP5_CONV_MARGIN (32ull << 20)      /* free space wanted beyond the image itself */

/* need_bytes (may be NULL) receives the free space the run wants (for the screen text).  Decoding happens on the calling thread: call it from a worker, not the game thread. */
Mp5DConvResult mp5_dconv_run(Mp5DImg* img, const Mp5DConvOps* ops, uint64_t* need_bytes);

/* 1 when reading this image directly is slow on the Vita (LZMA / LZMA2 / bzip2 inside WIA or RVZ, GCZ): measured on the host in tests/disc_formats_test.sh --bench; the plain ISO,
 * CISO, NKit and RVZ / WIA with zstd or no compression are fast and are never offered a conversion. */
int mp5_dconv_recommended(const Mp5DImg* img);

#ifdef __cplusplus
}
#endif
#endif
