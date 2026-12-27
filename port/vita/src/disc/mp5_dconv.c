/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mp5_dconv.h"
#include "mp5_dcodec.h"

#include <stdlib.h>

int mp5_dconv_recommended(const Mp5DImg* img)
{
    switch (mp5_dimg_format(img)) {
        case MP5_DIMG_GCZ: return 1;
        case MP5_DIMG_WIA: case MP5_DIMG_RVZ: return mp5_dimg_method(img) == MP5_DM_LZMA || mp5_dimg_method(img) == MP5_DM_LZMA2 || mp5_dimg_method(img) == MP5_DM_BZIP2;
        default: return 0;
    }
}

Mp5DConvResult mp5_dconv_run(Mp5DImg* img, const Mp5DConvOps* ops, uint64_t* need_bytes)
{
    const uint64_t total = mp5_dimg_disc_size(img);
    uint64_t have = 0, at, need, freeb;
    void* h = NULL;
    unsigned char* buf;
    Mp5DConvResult res = MP5_CONV_OK;
    if (!img || !ops || !total) return MP5_CONV_ARGS;
    if (ops->open_tmp(ops->ctx, &have, &h) < 0) return MP5_CONV_WRITE;
    if (have > total) {                                /* more than the disc: a leftover of something else, not ours to continue */
        if (!ops->reset_tmp || ops->reset_tmp(ops->ctx, &h) < 0) { ops->close_keep(ops->ctx, h); return MP5_CONV_WRITE; }
        have = 0;
    }
    at = have > MP5_CONV_STEP ? (have - MP5_CONV_STEP) & ~(uint64_t) (MP5_CONV_STEP - 1u) : 0u;   /* continue a little before where the last run stopped */
    need = (total - at) + MP5_CONV_MARGIN;
    if (need_bytes) *need_bytes = need;
    freeb = ops->free_bytes ? ops->free_bytes(ops->ctx) : UINT64_MAX;
    if (freeb != UINT64_MAX && freeb < need) { ops->close_keep(ops->ctx, h); return MP5_CONV_NO_SPACE; }
    buf = (unsigned char*) malloc(MP5_CONV_STEP);
    if (!buf) { ops->close_keep(ops->ctx, h); return MP5_CONV_WRITE; }
    while (at < total) {
        const size_t n = total - at > MP5_CONV_STEP ? MP5_CONV_STEP : (size_t) (total - at);
        if (mp5_dimg_read(img, buf, n, at) < 0) { res = MP5_CONV_READ; break; }
        if (ops->write(ops->ctx, h, buf, n, at) < 0) { res = MP5_CONV_WRITE; break; }
        at += n;
        if (ops->progress && ops->progress(ops->ctx, at, total)) { res = MP5_CONV_ABORTED; break; }
    }
    free(buf);
    if (res != MP5_CONV_OK) { ops->close_keep(ops->ctx, h); return res; }
    return ops->finish(ops->ctx, h) < 0 ? MP5_CONV_WRITE : MP5_CONV_OK;
}
