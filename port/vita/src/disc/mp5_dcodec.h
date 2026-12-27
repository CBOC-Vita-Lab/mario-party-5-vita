/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Decompressors for the disc image formats, behind one call.  Portable C (no Vita calls): the console and the host test run the same code.
 * zstd (BSD), the LZMA SDK (public domain) and bzip2 (BSD-like) are the vendored copies in port/third_party/discfmt (licences: licenses);
 * the deflate reader for GCZ is our own (mp5_inflate.c).  One Mp5DCodec holds the reusable decoder state of one image; it is used by ONE thread
 * (the disc thread; see mp5_dworker.h). */
#ifndef MP5_VITA_DCODEC_H
#define MP5_VITA_DCODEC_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Mp5DMethod {
    MP5_DM_NONE = 0, MP5_DM_PURGE = 1, MP5_DM_BZIP2 = 2, MP5_DM_LZMA = 3, MP5_DM_LZMA2 = 4, MP5_DM_ZSTD = 5,   /* the numbers WIA / RVZ files use */
    MP5_DM_ZLIB = 16                                                                                              /* GCZ blocks (zlib wrapper) */
} Mp5DMethod;

typedef struct Mp5DCodec Mp5DCodec;

/* props: the compressor data of the file header (LZMA: 5 bytes, LZMA2: 1 byte, others none). */
Mp5DCodec* mp5_dcodec_new(int method, const uint8_t* props, unsigned nprops);
void mp5_dcodec_free(Mp5DCodec* c);
/* Decompresses exactly dst_len bytes from src.  0 = ok, -1 = damaged or short data. */
int mp5_dcodec_run(Mp5DCodec* c, const void* src, size_t src_len, void* dst, size_t dst_len);

/* deflate with a zlib wrapper (RFC 1950 / 1951).  Returns the bytes written, or -1. */
long mp5_inflate_zlib(const void* src, size_t src_len, void* dst, size_t dst_cap);

#ifdef __cplusplus
}
#endif
#endif
