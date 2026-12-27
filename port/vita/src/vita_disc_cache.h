/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Whole-file LRU cache over the disc image reads (portable C: no Vita calls, so the host test and the console run the same code).
 * Model: Melee HD's disc_cache.c (byte budget, pinned set, LRU eviction), simplified for Mario Party 5's synchronous reads:
 *   - the key is the FST entry index; a cached file is a malloc'd copy of the whole file;
 *   - files the game reads front to back (it does, in 128 KiB pieces) are collected from those very reads, at no extra card traffic, and kept once complete
 *     (a first version that loaded the whole file on the 2nd partial read cost 10% MORE card traffic on a real trace: measured, see port/reports/p9.md);
 *   - files read in any other pattern are not cached, except preloaded (pinned) ones;
 *   - pinned files (first board / minigame data, preloaded) are never evicted; pins may use at most half of the budget;
 *   - budget MP5_CACHE_MB (default 32); 0 switches the cache off; a failed malloc just means "not cached".
 * Reads of a cached file are copied out of the lock's way: the entry holds a reference while it is copied, an eviction meanwhile only marks it dead. */
#ifndef MP5_VITA_DISC_CACHE_H
#define MP5_VITA_DISC_CACHE_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Mp5DiscCacheStats {
    unsigned hits, misses, loads, evictions, inserts, bypass;   /* bypass: misses that are never cached (file larger than max_file) */
    uint64_t hit_bytes, miss_bytes, loaded_bytes;
    unsigned files, pinned;
    uint64_t used, budget;
} Mp5DiscCacheStats;

/* loads the whole file `entry` (len bytes) into out: 0 = ok */
typedef int (*Mp5DiscCacheLoadFn)(void* ctx, uint32_t entry, void* out, uint32_t len);

void mp5_disc_cache_init(uint64_t budget_bytes, uint32_t max_file_bytes);    /* budget 0 = off; may be called again to reset */
void mp5_disc_cache_shutdown(void);
int mp5_disc_cache_enabled(void);
/* 1 = served from memory (counts a hit), 0 = not cached (the caller reads the card, then calls mp5_disc_cache_miss) */
int mp5_disc_cache_lookup(uint32_t entry, uint32_t off, uint32_t len, void* out);
/* the caller read [off, off+len) of file `entry` (size flen) from the card into data: sequential pieces from offset 0 are collected into a cache entry */
void mp5_disc_cache_miss(uint32_t entry, uint32_t flen, uint32_t off, uint32_t len, const void* data);
/* load and pin a whole file now (preload); 0 = pinned, -1 = not (too big for the pin share, no memory, load failed) */
int mp5_disc_cache_pin(uint32_t entry, uint32_t flen, Mp5DiscCacheLoadFn load, void* ctx);
int mp5_disc_cache_contains(uint32_t entry);
void mp5_disc_cache_stats(Mp5DiscCacheStats* out);
uint64_t mp5_disc_cache_trim(void);   /* drop what is not pinned or in use; returns the bytes freed (0 if the cache is busy); any thread */

#ifdef __cplusplus
}
#endif
#endif
