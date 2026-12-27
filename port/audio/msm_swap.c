/* MP5 native port: byte swapping of the msm file formats (/sound/MP5_SND.msm and the .pdt stream pack).
 *
 * Both files are big-endian as written for the GameCube. The msm library (src/msm, decompiled) reads their headers and
 * tables into structs; under BYTESWAPPING each table is swapped in place right after it is read (Party Board's model:
 * swap once at load, game code then reads native values).
 *
 * Not swapped here: the MusyX project/pool/sdir/song/sample blobs inside the file. AxioDL's musyx reads those raw,
 * big-endian, itself (hw_pc_assets.c), as the GameCube data are; so are the ADPCM nibble streams in the .pdt. */
#define MSM_LIB_INTERNAL
#include <stdlib.h>
#include "dolphin.h"
#include "msm/msmdata.h"
#include "msm/msmsys.h"

#ifdef BYTESWAPPING

static inline u16 bs16(u16 v) { return (u16)((v << 8) | (v >> 8)); }
static inline u32 bs32(u32 v)
{
    return ((v & 0x000000FFu) << 24) | ((v & 0x0000FF00u) << 8) | ((v & 0x00FF0000u) >> 8) | ((v & 0xFF000000u) >> 24);
}
#define S16(x) ((x) = (__typeof__(x))bs16((u16)(x)))
#define S32(x) ((x) = (__typeof__(x))bs32((u32)(x)))

/* float fields are swapped as 32-bit words */
static inline void swapWord(void *p) { u32 *w = p; *w = bs32(*w); }

void msmSwapHeader(MSM_HEADER *h)
{
    s32 *w = (s32 *)h; /* 24 s32 */
    int i;
    for (i = 0; i < 24; i++) {
        S32(w[i]);
    }
}

void msmSwapInfo(MSM_INFO *info)
{
    S16(info->musMax);
    S16(info->seMax);
    S32(info->minMem);
    S32(info->aramSize);
    S32(info->grpBufSizeA);
    S32(info->grpBufSizeB);
    S32(info->dummyMusSize);
    S32(info->unk24);
}

void msmSwapGrpInfo(MSM_GRP_INFO *info, s32 size)
{
    s32 i, n = size / (s32)sizeof(MSM_GRP_INFO);
    for (i = 0; i < n; i++) {
        S16(info[i].gid);
        S32(info[i].dataOfs);
        S32(info[i].dataSize);
        S32(info[i].sampOfs);
        S32(info[i].sampSize);
    }
}

void msmSwapGrpHead(MSM_GRP_HEAD *head)
{
    S32(head->poolOfs);
    S32(head->projOfs);
    S32(head->sdirOfs);
    S32(head->sngOfs);
}

void msmSwapAuxParam(MSM_AUXPARAM *aux, s32 size)
{
    s32 i, j, n = size / (s32)sizeof(MSM_AUXPARAM);
    for (i = 0; i < n; i++) {
        u32 *w = (u32 *)&aux[i].revHi; /* union starts at +4 */
        int words;
        switch (aux[i].type) {
            case MSM_AUX_REVERBHI:
            case MSM_AUX_REVERBSTD: words = 7; break;
            case MSM_AUX_CHORUS: words = 3; break;
            case MSM_AUX_DELAY: words = 9; break;
            default: words = 0; break;
        }
        for (j = 0; j < words; j++) {
            swapWord(&w[j]);
        }
    }
}

void msmSwapMus(MSM_MUS *mus, s32 size)
{
    s32 i, n = size / (s32)sizeof(MSM_MUS);
    for (i = 0; i < n; i++) {
        S16(mus[i].sgid);
        S16(mus[i].sid);
        S32(mus[i].songOfs);
        S32(mus[i].songSize);
    }
}

void msmSwapSe(MSMSE *se, s32 size)
{
    s32 i, n = size / (s32)sizeof(MSMSE);
    for (i = 0; i < n; i++) {
        S16(se[i].groupId);
        S16(se[i].fxId);
        S16(se[i].pitchBend);
    }
}

void msmSwapStreamHeader(MSM_STREAM_HEADER *h)
{
    S16(h->version);
    S16(h->streamMax);
    S32(h->chanMax);
    S32(h->sampleFrq);
    S32(h->maxBufs);
    S32(h->streamPackListOfs);
    S32(h->adpcmParamOfs);
    S32(h->streamPackOfs);
    S32(h->sampleOfs);
}

void msmSwapStreamPackList(u32 *list, s32 count)
{
    s32 i;
    for (i = 0; i < count; i++) {
        S32(list[i]);
    }
}

/* Packs are variable length (mono: 1 stream, stereo: 2) and located through the pack list; several ids may share a
 * pack, so each distinct offset is swapped once. list is already swapped. */
void msmSwapStreamPacks(void *packs, u32 packBase, const u32 *list, s32 streamMax)
{
    s32 i, j, k, done = 0;
    u32 stack_seen[512];
    u32 *heap_seen = NULL;
    u32 *seen;
    if (streamMax <= 0) {
        return;
    }
    if (streamMax <= (s32)(sizeof(stack_seen) / sizeof(stack_seen[0]))) {
        seen = stack_seen;
    } else {
        heap_seen = (u32 *)malloc(sizeof(u32) * (size_t)streamMax);
        if (!heap_seen) {
            return;
        }
        seen = heap_seen;
    }
    for (i = 0; i < streamMax; i++) {
        MSM_STREAM_PACK *p;
        int nstream;
        if (list[i] == 0) {
            continue;
        }
        for (j = 0; j < done; j++) {
            if (seen[j] == list[i]) {
                break;
            }
        }
        if (j != done) {
            continue;
        }
        seen[done++] = list[i];
        p = (MSM_STREAM_PACK *)((u8 *)packs + (list[i] - packBase));
        nstream = (p->flag & MSM_STREAM_FLAG_STEREO) ? 2 : 1;
        S16(p->frq);
        S32(p->loopOfsEnd);
        S32(p->loopOfsStart);
        for (k = 0; k < nstream; k++) {
            S32(p->stream[k].sampleOfs);
            S16(p->stream[k].adpcmParamIdx);
        }
    }
    free(heap_seen);
}

void msmSwapAdpcmParams(SND_ADPCMSTREAM_INFO *info, s32 size)
{
    s16 *w = (s16 *)info;
    s32 i, n = size / 2;
    for (i = 0; i < n; i++) {
        S16(w[i]);
    }
}

#endif /* BYTESWAPPING */

#ifdef BYTESWAPPING
#ifdef TARGET_VITA
#include <malloc.h>
#endif
/* SND_HOOKS allocator for the native MusyX (see msmSysInit): 32-byte aligned like the msm heap blocks */
void *msmPortMalloc(u32 size)
{
    void *p = NULL;
#ifdef TARGET_VITA
    p = memalign(32, size ? size : 1);   /* newlib: no posix_memalign */
#else
    if (posix_memalign(&p, 32, size ? size : 1) != 0) {
        return NULL;
    }
#endif
    return p;
}
void msmPortFree(void *ptr) { free(ptr); }
#endif
