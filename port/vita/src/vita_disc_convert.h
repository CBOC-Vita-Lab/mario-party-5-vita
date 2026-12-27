/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The Vita side of the one-time "convert for faster loading" (disc/mp5_dconv.c): converts a compressed dump into a plain ISO next to it, on the Vita itself.
 * Offered only for dumps that read slowly (mp5_dconv_recommended: LZMA / LZMA2 / bzip2 WIA or RVZ, GCZ).  Driven by vita_disc_prep.c (the "Prepare the disc" screen). */
#ifndef MP5_VITA_DISC_CONVERT_H
#define MP5_VITA_DISC_CONVERT_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* What a conversion of a dump would be (opens it briefly): the format, whether reading it directly is slow, the plain disc's size, the .tmp a stopped run left
 * (partial_bytes), the free bytes of the target volume (UINT64_MAX = unknown) and the ISO's path. */
typedef struct Mp5DiscConvProbe {
    int fmt, method, slow;
    uint64_t disc_size, file_size, partial_bytes, free_bytes;
    char out_path[300];
} Mp5DiscConvProbe;
int mp5_disc_convert_probe(const char* path, Mp5DiscConvProbe* out);     /* 0 = ok */
int mp5_disc_convert_discard_partial(const char* path);                  /* removes the .tmp a stopped run left: 0 = removed */
/* 1 when the dump at path would read slowly and a conversion is worth offering (opens it briefly). */
int mp5_disc_convert_recommended(const char* path);
/* Converts path to "<same folder>/<same name>.iso" (or "... (converted).iso" if that exists).  progress(done, total, user) returns 1 to abort (the .tmp stays and is continued
 * next time).  Returns a Mp5DConvResult (0 = ok); out_path (cap bytes) receives the ISO's path; need_bytes the free space the run wanted. */
int mp5_disc_convert(const char* path, int (*progress)(uint64_t done, uint64_t total, void* user), void* user, char* out_path, unsigned cap, uint64_t* need_bytes);
#ifdef __cplusplus
}
#endif
#endif
