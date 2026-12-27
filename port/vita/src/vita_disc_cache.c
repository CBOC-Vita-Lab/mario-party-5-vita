/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Whole-file LRU cache of the disc image: see vita_disc_cache.h.  Concept and pinned-set / LRU policy from Melee HD's disc_cache.c. */
#include "vita_disc_cache.h"

#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
#endif
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SLOTS 256
#define MAX_ASM 8

typedef struct { uint8_t* data; unsigned refs; int dead; } Blk;
typedef struct { uint32_t entry, size; Blk* blk; int pinned; uint64_t last_use; } Slot;

static Slot s_slot[MAX_SLOTS];
static int s_nslot;
static uint64_t s_budget, s_used, s_pinned_bytes, s_clock;
static uint32_t s_max_file;
typedef struct { uint32_t entry, size, filled; uint8_t* buf; uint64_t born; } Asm;   /* a file being put together from sequential reads (counted in s_used) */
static Asm s_asm[MAX_ASM];
static Mp5DiscCacheStats s_st;
static atomic_flag s_lock = ATOMIC_FLAG_INIT;

/* Spin-wait audit (P-housekeeping): a bare spin here could starve the lock holder when it runs at a lower priority on the same core (the Vita has no
 * time slicing between priorities): after a short spin the waiter sleeps 50 us per try. */
static void lock(void)
{
    unsigned n = 0;
    while (atomic_flag_test_and_set_explicit(&s_lock, memory_order_acquire)) {
#ifdef __vita__
        if (++n > 64u) sceKernelDelayThread(50u);
#else
        (void) n;
#endif
    }
}
static void unlock(void) { atomic_flag_clear_explicit(&s_lock, memory_order_release); }

static void blk_release(Blk* b)   /* lock held */
{
    if (b->dead && b->refs == 0u) { free(b->data); free(b); }
}
static void drop_slot(int i)       /* lock held: frees the slot (the block lives on until its readers are done) */
{
    Slot* s = &s_slot[i];
    s_used -= s->size;
    if (s->pinned) s_pinned_bytes -= s->size;
    s->blk->dead = 1;
    blk_release(s->blk);
    s_slot[i] = s_slot[--s_nslot];
}

void mp5_disc_cache_init(uint64_t budget_bytes, uint32_t max_file_bytes)
{
    mp5_disc_cache_shutdown();
    lock();
    s_budget = budget_bytes; s_max_file = max_file_bytes;
    if (s_max_file > s_budget / 2u) s_max_file = (uint32_t) (s_budget / 2u);
    memset(&s_st, 0, sizeof s_st);
    s_st.budget = budget_bytes;
    unlock();
}

void mp5_disc_cache_shutdown(void)
{
    lock();
    while (s_nslot) drop_slot(s_nslot - 1);
    { int i; for (i = 0; i < MAX_ASM; ++i) if (s_asm[i].buf) { free(s_asm[i].buf); s_asm[i].buf = NULL; } }
    s_used = s_pinned_bytes = 0; s_budget = 0; s_clock = 0;
    unlock();
}

int mp5_disc_cache_enabled(void) { return s_budget != 0u; }

static int find(uint32_t entry)   /* lock held */
{
    int i;
    for (i = 0; i < s_nslot; ++i) if (s_slot[i].entry == entry) return i;
    return -1;
}

int mp5_disc_cache_lookup(uint32_t entry, uint32_t off, uint32_t len, void* out)
{
    Blk* b = NULL;
    uint32_t size = 0;
    int i, ok = 0;
    if (!s_budget) return 0;
    lock();
    i = find(entry);
    if (i >= 0 && (uint64_t) off + len <= s_slot[i].size) {
        b = s_slot[i].blk; size = s_slot[i].size; ++b->refs;
        s_slot[i].last_use = ++s_clock;
        ++s_st.hits; s_st.hit_bytes += len;
        ok = 1;
    } else { ++s_st.misses; s_st.miss_bytes += len; }
    unlock();
    if (!ok) return 0;
    (void) size;
    memcpy(out, b->data + off, len);
    lock(); --b->refs; blk_release(b); unlock();
    return 1;
}

/* make room for `need` bytes by dropping least-recently-used unpinned files; lock held; 1 = room */
static int make_room(uint64_t need)
{
    while (s_used + need > s_budget) {
        int i, victim = -1;
        for (i = 0; i < s_nslot; ++i) if (!s_slot[i].pinned && (victim < 0 || s_slot[i].last_use < s_slot[victim].last_use)) victim = i;
        if (victim < 0) return 0;
        drop_slot(victim); ++s_st.evictions;
    }
    return 1;
}

static int insert(uint32_t entry, uint8_t* data, uint32_t size, int pinned)   /* lock held; takes the buffer on success */
{
    Blk* b;
    if (s_nslot >= MAX_SLOTS) {
        int i, victim = -1;
        for (i = 0; i < s_nslot; ++i) if (!s_slot[i].pinned && (victim < 0 || s_slot[i].last_use < s_slot[victim].last_use)) victim = i;
        if (victim < 0) return 0;
        drop_slot(victim); ++s_st.evictions;
    }
    if (!make_room(size)) return 0;
    b = (Blk*) malloc(sizeof *b);
    if (!b) return 0;
    b->data = data; b->refs = 0; b->dead = 0;
    s_slot[s_nslot].entry = entry; s_slot[s_nslot].size = size; s_slot[s_nslot].blk = b; s_slot[s_nslot].pinned = pinned; s_slot[s_nslot].last_use = ++s_clock;
    ++s_nslot; s_used += size; if (pinned) s_pinned_bytes += size;
    ++s_st.inserts;
    return 1;
}

static void asm_drop(int i)   /* lock held */
{
    if (!s_asm[i].buf) return;
    free(s_asm[i].buf); s_asm[i].buf = NULL; s_used -= s_asm[i].size;
}

/* The game reads most of its data files whole, front to back, in 128 KiB pieces.  Those pieces are collected here at no extra card traffic; when the
 * last one has arrived the file becomes a cache entry.  A read that breaks the sequence drops the partial copy. */
void mp5_disc_cache_miss(uint32_t entry, uint32_t flen, uint32_t off, uint32_t len, const void* data)
{
    int i, a = -1;
    if (!s_budget) return;
    if (flen == 0u || flen > s_max_file) { lock(); ++s_st.bypass; unlock(); return; }
    lock();
    if (find(entry) >= 0) { unlock(); return; }
    for (i = 0; i < MAX_ASM; ++i) if (s_asm[i].buf && s_asm[i].entry == entry) a = i;
    if (a >= 0 && (s_asm[a].size != flen || s_asm[a].filled != off)) { asm_drop(a); a = -1; }          /* not sequential any more (or file length changed) */
    if (a < 0 && off == 0u) {                                                /* a new assembly: reserve its memory now */
        uint64_t oldest = ~0ull;
        for (i = 0; i < MAX_ASM; ++i) { if (!s_asm[i].buf) { a = i; break; } if (s_asm[i].born < oldest) { oldest = s_asm[i].born; a = i; } }
        if (s_asm[a].buf) asm_drop(a);
        if (!make_room(flen)) { unlock(); return; }
        s_asm[a].buf = (uint8_t*) malloc(flen);
        if (!s_asm[a].buf) { unlock(); return; }
        s_asm[a].entry = entry; s_asm[a].size = flen; s_asm[a].filled = 0; s_asm[a].born = ++s_clock;
        s_used += flen;
    }
    if (a >= 0) {
        Asm* s = &s_asm[a];
        uint32_t n = len;
        if (n > s->size - s->filled) n = s->size - s->filled;
        memcpy(s->buf + s->filled, data, n);
        s->filled += n;
        if (s->filled >= s->size) {   /* complete: the buffer becomes the slot (its bytes stay counted) */
            uint8_t* buf = s->buf;
            s->buf = NULL; s_used -= s->size;
            if (!insert(entry, buf, s->size, 0)) free(buf);
        }
    }
    unlock();
}

int mp5_disc_cache_pin(uint32_t entry, uint32_t flen, Mp5DiscCacheLoadFn load, void* ctx)
{
    uint8_t* copy;
    int i;
    if (!s_budget || !load || flen == 0u) return -1;
    lock();
    i = find(entry);
    if (i >= 0) {   /* already cached: just pin it */
        if (!s_slot[i].pinned) {
            if (s_pinned_bytes + s_slot[i].size > s_budget / 2u) { unlock(); return -1; }
            s_slot[i].pinned = 1; s_pinned_bytes += s_slot[i].size;
        }
        unlock();
        return 0;
    }
    if (flen > s_max_file || s_pinned_bytes + flen > s_budget / 2u) { unlock(); return -1; }
    unlock();
    copy = (uint8_t*) malloc(flen);
    if (!copy) return -1;
    if (load(ctx, entry, copy, flen) != 0) { free(copy); return -1; }
    lock();
    ++s_st.loads; s_st.loaded_bytes += flen;
    if (find(entry) >= 0 || s_pinned_bytes + flen > s_budget / 2u || !insert(entry, copy, flen, 1)) { unlock(); free(copy); return -1; }
    unlock();
    return 0;
}

int mp5_disc_cache_contains(uint32_t entry)
{
    int r;
    lock(); r = find(entry) >= 0; unlock();
    return r;
}

void mp5_disc_cache_stats(Mp5DiscCacheStats* out)
{
    lock();
    *out = s_st; out->files = (unsigned) s_nslot; out->used = s_used; out->budget = s_budget;
    { int i; out->pinned = 0; for (i = 0; i < s_nslot; ++i) out->pinned += s_slot[i].pinned ? 1u : 0u; }
    unlock();
}

/* The C heap ran out (vita_oom.cpp): drop every unpinned file and every half-collected one.  Returns the bytes given back; 0 also when the cache's
 * own lock is taken (the failing allocation may be the cache's, on this very thread). */
uint64_t mp5_disc_cache_trim(void)
{
    uint64_t before, freed;
    int i;
    if (atomic_flag_test_and_set_explicit(&s_lock, memory_order_acquire)) return 0;
    before = s_used;
    for (i = s_nslot - 1; i >= 0; --i) if (!s_slot[i].pinned) { drop_slot(i); ++s_st.evictions; }
    for (i = 0; i < MAX_ASM; ++i) asm_drop(i);
    freed = before - s_used;
    unlock();
    return freed;
}
