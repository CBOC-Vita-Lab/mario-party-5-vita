/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The player's disc image behind one read call: whatever container the dump came in, the game sees the plain GameCube disc (byte offsets 0 ..).
 * Portable C (no Vita calls; the file is read through the Mp5DImgIO callback), so the console and the host test run the same code.
 *   ISO / GCM      the file is the disc
 *   NKit ISO       read as an ISO (NKit GameCube images keep every file where the FST puts it; only junk / padding differ)
 *   CISO           Dolphin / wbfs-tools GameCube CISO (block map, 2 MiB blocks)
 *   GCZ            Dolphin's zlib-per-block format
 *   WIA / RVZ      Dolphin's WIA family, written from docs/WiaAndRvz.md of the Dolphin project (NONE, BZIP2, LZMA, LZMA2, zstd; GameCube discs only)
 * Compressed containers are cut into blocks (groups); decoded blocks are kept in a small set-associative cache sized in bytes (Vita: a few MiB).
 * An image is used by ONE thread at a time (on the console: the disc thread, mp5_dworker.h).  Retries and the "Try again" screen belong to the
 * Mp5DImgIO callback (the console passes the retried reader of vita_disc_retry.h). */
#ifndef MP5_VITA_DIMG_H
#define MP5_VITA_DIMG_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Mp5DImgFormat { MP5_DIMG_UNKNOWN = 0, MP5_DIMG_ISO, MP5_DIMG_NKIT, MP5_DIMG_CISO, MP5_DIMG_GCZ, MP5_DIMG_WIA, MP5_DIMG_RVZ } Mp5DImgFormat;

#define MP5_DIMG_EOF (-2)      /* read past the end of the file / disc */
#define MP5_DIMG_IOERR (-1)    /* the card did not answer */
#define MP5_DIMG_CORRUPT (-3)  /* the data does not decode: damaged file */

typedef struct Mp5DImgIO {
    void* ctx;
    int (*read)(void* ctx, void* out, size_t n, uint64_t off);   /* exactly n bytes: 0 = ok, MP5_DIMG_EOF, MP5_DIMG_IOERR */
} Mp5DImgIO;

typedef enum Mp5DImgOpen {
    MP5_DIMG_OK = 0,
    MP5_DIMG_E_IO,            /* the file cannot be read */
    MP5_DIMG_E_NOT_DISC,      /* not a GameCube disc image of any kind we know (another file type) */
    MP5_DIMG_E_UNSUPPORTED,   /* a disc container we do not read (Wii disc, PURGE, a CISO of another system ...); why says what */
    MP5_DIMG_E_DAMAGED,       /* the container's own header is inconsistent */
    MP5_DIMG_E_TRUNCATED,     /* the file is shorter than its header says: a copy that did not finish */
    MP5_DIMG_E_NOMEM
} Mp5DImgOpen;

typedef struct Mp5DImg Mp5DImg;

typedef struct Mp5DImgStats {
    unsigned reads, block_hits, block_loads;
    uint64_t file_bytes;       /* bytes read from the card */
    uint64_t out_bytes;        /* bytes delivered to callers */
    uint64_t decoded_bytes;    /* bytes produced by decompression */
    uint64_t decode_us;        /* time spent decompressing, when an Mp5DImgClock was given */
} Mp5DImgStats;

/* by the first bytes of a file (at least 0x220 for the NKit mark; fewer is fine): the container, or MP5_DIMG_UNKNOWN */
Mp5DImgFormat mp5_dimg_sniff(const unsigned char* head, size_t n);
const char* mp5_dimg_format_name(Mp5DImgFormat f);

/* cache_bytes: budget of the decoded-block cache (0 = a small default).  now_us may be NULL. */
Mp5DImgOpen mp5_dimg_open(Mp5DImg** out, const Mp5DImgIO* io, uint64_t file_size, uint64_t cache_bytes, uint64_t (*now_us)(void), char* why, size_t cap);
void mp5_dimg_close(Mp5DImg* img);

Mp5DImgFormat mp5_dimg_format(const Mp5DImg* img);
uint64_t mp5_dimg_disc_size(const Mp5DImg* img);   /* bytes of the plain disc this image stands for */
uint64_t mp5_dimg_file_size(const Mp5DImg* img);
int mp5_dimg_method(const Mp5DImg* img);          /* WIA / RVZ: the compression method (mp5_dcodec.h Mp5DMethod); 0 for the other formats */
/* Reads exactly n bytes of the plain disc at off.  0 = ok, < 0 = MP5_DIMG_*.  A hole in the image reads as zeros. */
int mp5_dimg_read(Mp5DImg* img, void* out, size_t n, uint64_t off);
/* Read-ahead on the disc thread: end = the disc offset just after the last byte read.  Decodes the next block(s) after the one that read ended in (up to 512 KiB) into the cache.  0 = ok */
int mp5_dimg_prefetch(Mp5DImg* img, uint64_t end);
/* the size of one decoded block (0 for a plain ISO): the unit of read-ahead */
uint32_t mp5_dimg_block_size(const Mp5DImg* img);
void mp5_dimg_stats(const Mp5DImg* img, Mp5DImgStats* out);

#ifdef __cplusplus
}
#endif
#endif
