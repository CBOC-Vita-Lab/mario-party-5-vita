/* MP5 host runtime: DVD on an extracted disc (Dolphin layout: <disc>/files, <disc>/sys).
 * Entry numbers are handed out per path on first lookup (the game never walks the FST). Asynchronous reads copy at once,
 * the command block stays BUSY and the callback is delivered from host_dvd_deliver() (called once per retrace),
 * because the game finishes its own bookkeeping after posting a read. */
#define _GNU_SOURCE
#include "port/test_env.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <dirent.h>
#include <strings.h>
#include <sys/stat.h>
#include <errno.h>
#include <dolphin.h>
#include "host.h"
#include "hitch.h"
extern int host_card_session_active(void);   /* card_host.c: a network session is running */
#ifdef __vita__
#include <malloc.h>
#include <psp2/io/fcntl.h>
#include <psp2/kernel/threadmgr.h>
#include "../vita/src/vita_disc_cache.h"
#include "../vita/src/vita_disc_retry.h"
#include "../vita/src/vita_lang.h"
#include "../vita/src/ui/boot.h"
#include <psp2/kernel/processmgr.h>
#ifdef __vita__
#include "../vita/src/vita_bigmem.h"
#endif
extern int melee_cores_place_self(int role) __attribute__((weak));
extern int melee_cores_mask(int role) __attribute__((weak));
extern int melee_cores_priority(int role) __attribute__((weak));
extern int melee_cfg_int(const char *key, int fallback) __attribute__((weak));
extern unsigned int _get_vita_heap_size(void) __attribute__((weak));
extern unsigned int _newlib_heap_size_user __attribute__((weak));
#define DVD_ROLE_DVD 6 /* MeleeRole MELEE_ROLE_DVD (vita_cores.h) */
#endif

static char s_disc[PATH_MAX];
const char *host_disc_path(void) { return s_disc; }
void host_set_disc_path(const char *p) { snprintf(s_disc, sizeof s_disc, "%s", p); }

int (*host_dol_reader)(unsigned off, void *dst, unsigned n);
int host_disc_read_dol(unsigned off, void *dst, unsigned n) {
    if (host_dol_reader) return host_dol_reader(off, dst, n);
    char p[PATH_MAX];
    snprintf(p, sizeof p, "%s/sys/main.dol", s_disc);
    FILE *f = fopen(p, "rb");
    if (!f) return -1;
    int rc = (fseek(f, off, SEEK_SET) == 0 && fread(dst, 1, n, f) == n) ? 0 : -1;
    fclose(f);
    return rc;
}

#define MAX_ENTRIES 4096
static char *s_entry[MAX_ENTRIES];
static u32 s_entry_size[MAX_ENTRIES];
static u8 s_entry_size_valid[MAX_ENTRIES];
static int s_nentry;

/* An error is not "not there": a card that has just woken up refuses the look at a file as it refuses a read, and the game stops with "File Open Error" when a file is
 * missing.  1 = there, 0 = not there, -1 = the card does not answer (ask again: disc_again, which keeps to the policy of the reads). */
static int disc_look(const char *path, struct stat *st) {
    if (stat(path, st) == 0) return 1;
    return errno == ENOENT || errno == ENOTDIR ? 0 : -1;
}
#ifdef __vita__
static int disc_again(unsigned *tries, const char *path);
#else
static int disc_again(unsigned *tries, const char *path) { (void)path; return ++*tries <= 24u; }
#endif
static int disc_stat(const char *path, struct stat *st) {
    unsigned tries = 0;
    int r;
    while ((r = disc_look(path, st)) < 0) if (!disc_again(&tries, path)) return 0;
    return r;
}
/* the name in folder dir that is tok but for its case */
static int disc_find_name(const char *dir, const char *tok, char *out, size_t n) {
    DIR *d = opendir(dir);
    struct dirent *e;
    if (!d) return errno == ENOENT || errno == ENOTDIR ? 0 : -1;
    while (errno = 0, (e = readdir(d)))
        if (!strcasecmp(e->d_name, tok)) { snprintf(out, n, "%s/%s", dir, e->d_name); closedir(d); return 1; }
    const int err = errno;
    closedir(d);
    return err ? -1 : 0;
}
/* case-insensitive resolution of one path below <disc>/files (discs extracted on case-insensitive systems) */
static int resolve(const char *rel, char *out, size_t n) {
    char cur[PATH_MAX];
    snprintf(cur, sizeof cur, "%s/files", s_disc);
    char tmp[PATH_MAX];
    snprintf(tmp, sizeof tmp, "%s", rel);
    char *save = NULL;
    for (char *tok = strtok_r(tmp, "/", &save); tok; tok = strtok_r(NULL, "/", &save)) {
        char next[PATH_MAX];
        snprintf(next, sizeof next, "%s/%s", cur, tok);
        struct stat st;
        unsigned tries = 0;
        int r;
        while ((r = disc_look(next, &st)) == 0 ? (r = disc_find_name(cur, tok, next, sizeof next)) < 0 : r < 0)
            if (!disc_again(&tries, next)) return 0;
        if (!r) return 0;
        snprintf(cur, sizeof cur, "%s", next);
    }
    snprintf(out, n, "%s", cur);
    return 1;
}

#define DVD_FD_CACHE_SLOTS 8

#ifdef __vita__
#define DVD_ASYNC_SLOTS 32
#define DVD_ASYNC_MASK (DVD_ASYNC_SLOTS - 1)

enum {
    DVD_SLOT_FREE = 0,
    DVD_SLOT_QUEUED = 1,
    DVD_SLOT_RUNNING = 2,
    DVD_SLOT_DONE = 3
};

typedef struct {
    u32 entry_idx;
    u32 last_use;
    SceUID fd;
    int valid;
    int refcnt;
    int stale;
} DvdFdSlot;

typedef struct {
    DVDFileInfo *fi;
    void *addr;
    s32 len;
    s32 off;
    u32 entry_idx;
    DVDCallback cb;
    s32 result;
    int state;
} DvdAsyncSlot;

static DvdFdSlot s_fd_cache[DVD_FD_CACHE_SLOTS];
static u32 s_fd_clock;
static _Alignas(8) SceKernelLwMutexWork s_cache_mtx;
static int s_cache_mtx_ready;

static DvdAsyncSlot s_ring[DVD_ASYNC_SLOTS];
static u32 s_head;
static u32 s_work;
static u32 s_tail;
static _Alignas(8) SceKernelLwMutexWork s_ring_mtx;
static _Alignas(8) SceKernelLwCondWork s_done_cv;
static int s_ring_mtx_ready;
static SceUID s_work_sem = -1;
static SceUID s_worker_tid = -1;
static int s_vita_init_state; /* 0 = uninit, 1 = initializing, 2 = ready */
static int s_disc_cache_state; /* 0 = uninit, 1 = initializing, 2 = ready */
static int s_worker_ready;
static int s_cancel_waiters;

static uint64_t dvd_clamp_cache_budget(int req_mb) {
    if (req_mb <= 0) return 0u;
    const uint64_t reserve = 24u << 20;
    const uint64_t floor_budget = 8u << 20;
    uint64_t budget = (uint64_t)req_mb << 20;
    uint64_t total_heap = 0;
    if (_get_vita_heap_size) {
        total_heap = (uint64_t)_get_vita_heap_size();
    }
    if (total_heap == 0 && &_newlib_heap_size_user) {
        total_heap = (uint64_t)_newlib_heap_size_user;
    }
    const struct mallinfo mi = mallinfo();
    uint64_t avail = 0;
    if (total_heap > (uint64_t)mi.uordblks) {
        avail = total_heap - (uint64_t)mi.uordblks;
    } else {
        avail = (uint64_t)mi.fordblks;
    }
    /* OSInit() (48 MiB MEM1) and ARInit() (16 MiB ARAM) allocate from the newlib heap
     * inside game_main(); account for them when sizing the cache before they run.
     * (Not when they have their own memory blocks: vita_bigmem.h.) */
#ifdef __vita__
    const int in_heap = !mp5_big_blocks_on();
#else
    const int in_heap = 1;
#endif
    if (in_heap && (uint64_t)mi.uordblks < (48u << 20)) {
        const uint64_t unalloc_runtime = 64u << 20;
        avail = (avail > unalloc_runtime) ? (avail - unalloc_runtime) : 0u;
    }
    if (avail <= reserve) return 0u;
    uint64_t max_budget = avail - reserve;
    if (max_budget < floor_budget) max_budget = floor_budget;
    if (budget > max_budget) budget = max_budget;
    return budget;
}

static void dvd_folder_cache_ensure_init(void) {
    int st = __atomic_load_n(&s_disc_cache_state, __ATOMIC_ACQUIRE);
    int zero = 0;
    if (st == 2) return;
    if (st == 0 && __atomic_compare_exchange_n(&s_disc_cache_state, &zero, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        if (!mp5_disc_cache_enabled()) {
            int req_mb = 16;
            if (melee_cfg_int) {
                req_mb = melee_cfg_int("MP5_CACHE_MB", 16);
            } else {
                const char *e = MP5_TEST_ENV("MP5_CACHE_MB");
                if (e && *e) req_mb = atoi(e);
            }
            uint64_t budget = dvd_clamp_cache_budget(req_mb);
            mp5_disc_cache_init(budget, 6u << 20);
            host_log("DVD folder cache: %u MiB (req %d MiB, max file 6 MiB)", (unsigned)(budget >> 20), req_mb);
        }
        __atomic_store_n(&s_disc_cache_state, 2, __ATOMIC_RELEASE);
        return;
    }
    while (__atomic_load_n(&s_disc_cache_state, __ATOMIC_ACQUIRE) == 1) {
        sceKernelDelayThread(100u);
    }
}

static int fd_cache_acquire(u32 entry_idx, SceUID *out_fd) {
    int victim = -1;
    u32 best_age = 0;
    SceUID old_fd = -1;
    SceUID new_fd;
    const char *path = s_entry[entry_idx];

    if (s_cache_mtx_ready) sceKernelLockLwMutex(&s_cache_mtx, 1, NULL);
    for (int i = 0; i < DVD_FD_CACHE_SLOTS; i++) {
        if (s_fd_cache[i].valid && !s_fd_cache[i].stale && s_fd_cache[i].entry_idx == entry_idx) {
            s_fd_cache[i].last_use = ++s_fd_clock;
            s_fd_cache[i].refcnt++;
            *out_fd = s_fd_cache[i].fd;
            if (s_cache_mtx_ready) sceKernelUnlockLwMutex(&s_cache_mtx, 1);
            return i;
        }
    }
    for (int i = 0; i < DVD_FD_CACHE_SLOTS; i++) {
        if (s_fd_cache[i].refcnt != 0) continue;
        if (!s_fd_cache[i].valid || s_fd_cache[i].stale) { victim = i; break; }
        u32 age = s_fd_clock - s_fd_cache[i].last_use;
        if (victim < 0 || age >= best_age) { victim = i; best_age = age; }
    }
    if (victim < 0) {
        if (s_cache_mtx_ready) sceKernelUnlockLwMutex(&s_cache_mtx, 1);
        return -1;
    }
    if (s_fd_cache[victim].valid) {
        old_fd = s_fd_cache[victim].fd;
        s_fd_cache[victim].valid = 0;
        s_fd_cache[victim].fd = -1;
    }
    s_fd_cache[victim].stale = 0;
    s_fd_cache[victim].refcnt = 1;
    if (s_cache_mtx_ready) sceKernelUnlockLwMutex(&s_cache_mtx, 1);

    if (old_fd >= 0) sceIoClose(old_fd);
    new_fd = sceIoOpen(path, SCE_O_RDONLY, 0);

    if (s_cache_mtx_ready) sceKernelLockLwMutex(&s_cache_mtx, 1, NULL);
    if (new_fd < 0) {
        s_fd_cache[victim].refcnt = 0;
        if (s_cache_mtx_ready) sceKernelUnlockLwMutex(&s_cache_mtx, 1);
        return -1;
    }
    s_fd_cache[victim].entry_idx = entry_idx;
    s_fd_cache[victim].fd = new_fd;
    s_fd_cache[victim].valid = 1;
    s_fd_cache[victim].last_use = ++s_fd_clock;
    *out_fd = new_fd;
    if (s_cache_mtx_ready) sceKernelUnlockLwMutex(&s_cache_mtx, 1);
    return victim;
}

static void fd_cache_release(int slot_idx, int invalidate) {
    SceUID close_fd = -1;
    if (slot_idx < 0 || slot_idx >= DVD_FD_CACHE_SLOTS) return;
    if (s_cache_mtx_ready) sceKernelLockLwMutex(&s_cache_mtx, 1, NULL);
    if (invalidate) s_fd_cache[slot_idx].stale = 1;
    if (s_fd_cache[slot_idx].refcnt > 0) s_fd_cache[slot_idx].refcnt--;
    if (s_fd_cache[slot_idx].stale && s_fd_cache[slot_idx].refcnt == 0 && s_fd_cache[slot_idx].valid) {
        close_fd = s_fd_cache[slot_idx].fd;
        s_fd_cache[slot_idx].valid = 0;
        s_fd_cache[slot_idx].fd = -1;
        s_fd_cache[slot_idx].stale = 0;
    }
    if (s_cache_mtx_ready) sceKernelUnlockLwMutex(&s_cache_mtx, 1);
    if (close_fd >= 0) sceIoClose(close_fd);
}

/* Folder installs read with the disc image's retry policy (vita_disc_retry.h): the card refuses reads for a moment after sleep, and the game's loaders do not
 * look at a read's result, so a failed read must be repeated here or end the game. */
extern int mp5_ui_error(int err, const char *detail, int can_continue) __attribute__((weak));   /* ui/boot_vita.c: 1 = Try again, 0 = Exit */
extern void mp5_watchdog_note_progress(void) __attribute__((weak));
extern int port_audio_on_mix_thread(void) __attribute__((weak));
static int dvd_retry_ask(void *ctx, const char *detail);

/* The "Try again / Exit" screen can only be drawn by the game thread: the disc thread posts the question and the game thread answers it from
 * host_dvd_deliver or from the places where it sleeps for a read. */
static int s_ask_state;   /* 0 none, 1 asked, 2 answered */
static int s_ask_answer;

static int dvd_ask_screen(void) {
    return mp5_ui_error ? mp5_ui_error(BUI_ERR_DISC_READ, "game folder: read error (card not answering)", 1) : -1;
}
static void dvd_serve_ask(void) {
    if (__atomic_load_n(&s_ask_state, __ATOMIC_ACQUIRE) != 1) return;
    if (port_audio_on_mix_thread && port_audio_on_mix_thread()) return;
    s_ask_answer = dvd_ask_screen();
    __atomic_store_n(&s_ask_state, 2, __ATOMIC_RELEASE);
}
/* called with s_ring_mtx held */
static void dvd_wait_slot(const DvdAsyncSlot *slot) {
    s_cancel_waiters++;
    while (slot->state != DVD_SLOT_DONE) {
        if (__atomic_load_n(&s_ask_state, __ATOMIC_ACQUIRE) == 1 && !(port_audio_on_mix_thread && port_audio_on_mix_thread())) {
            sceKernelUnlockLwMutex(&s_ring_mtx, 1);
            dvd_serve_ask();
            sceKernelLockLwMutex(&s_ring_mtx, 1, NULL);
            continue;
        }
        unsigned int timeout_us = 20000u;
        sceKernelWaitLwCond(&s_done_cv, &timeout_us);
    }
    s_cancel_waiters--;
}

/* disc_look's next try, by the policy of vita_disc_retry.h: 8.5 s, then the Try again / Exit screen */
static int disc_again(unsigned *tries, const char *path) {
    static const unsigned k_ms[] = { 0u, 40u, 120u, 300u, MP5_DISC_RETRY_MS };
    if (mp5_watchdog_note_progress) mp5_watchdog_note_progress();
    if (*tries >= MP5_DISC_RETRIES) {
        host_log("DVD: the card does not answer for %s", path);
        if (dvd_retry_ask(NULL, "") <= 0) { host_log("DVD: exiting"); sceKernelExitProcess(0); }
        *tries = 0;
        return 1;
    }
    sceKernelDelayThread(k_ms[*tries < 4u ? *tries : 4u] * 1000u + 1u);
    ++*tries;
    return 1;
}

typedef struct {
    u32 entry_idx;
    int have_flen;
    size_t got;
} DvdReadCtx;

/* one try; a failed descriptor is dropped from the cache, so the next try opens the file again */
static int dvd_retry_raw_read(void *ctx, void *out, size_t n, uint64_t off) {
    DvdReadCtx *c = (DvdReadCtx *)ctx;
    SceUID fd = -1;
    if (mp5_watchdog_note_progress) mp5_watchdog_note_progress();
    int slot = fd_cache_acquire(c->entry_idx, &fd);
    if (slot < 0 || fd < 0) return -1;
    int r = sceIoPread(fd, out, (SceSize)n, (SceOff)off);
    if (r == 0 && c->have_flen) r = -1;   /* nothing, inside the file's known length: an error, not the end */
    fd_cache_release(slot, r < 0);
    if (r > 0) c->got += (size_t)r;
    return r;
}
static void dvd_retry_sleep(unsigned ms) { sceKernelDelayThread(ms * 1000u); }
static unsigned dvd_retry_now_ms(void) { return (unsigned)(sceKernelGetProcessTimeWide() / 1000u); }
static void dvd_retry_log(const char *line) { host_log("%s", line); }
static int dvd_retry_ask(void *ctx, const char *detail) {
    (void)ctx;
    (void)detail;
    const int on_worker = sceKernelGetThreadId() == s_worker_tid;
    if (!on_worker && !(port_audio_on_mix_thread && port_audio_on_mix_thread())) return dvd_ask_screen();
    /* the disc thread and the sound stream thread may both ask: one after the other */
    for (int none = 0; !__atomic_compare_exchange_n(&s_ask_state, &none, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE); none = 0) sceKernelDelayThread(10000u);
    while (__atomic_load_n(&s_ask_state, __ATOMIC_ACQUIRE) != 2) sceKernelDelayThread(10000u);
    const int answer = s_ask_answer;
    __atomic_store_n(&s_ask_state, 0, __ATOMIC_RELEASE);
    return answer;
}

static int do_read_entry(u32 entry_idx, void *addr, s32 len, s32 off) {
    int nentry = __atomic_load_n(&s_nentry, __ATOMIC_ACQUIRE);
    if (!addr || len < 0 || off < 0 || entry_idx >= (u32)nentry) return -1;
    if (len == 0) return 0;

    dvd_folder_cache_ensure_init();

    u32 flen = 0;
    int have_flen = __atomic_load_n(&s_entry_size_valid[entry_idx], __ATOMIC_ACQUIRE);
    if (have_flen) {
        flen = s_entry_size[entry_idx];
    } else {
        struct stat st;
        if (disc_stat(s_entry[entry_idx], &st)) {
            flen = (u32)st.st_size;
            s_entry_size[entry_idx] = flen;
            __atomic_store_n(&s_entry_size_valid[entry_idx], 1, __ATOMIC_RELEASE);
            have_flen = 1;
        }
    }

    if (have_flen) {
        if ((u32)off >= flen) {
            memset(addr, 0, (size_t)len);
            return 0;
        }
        u32 avail = flen - (u32)off;
        u32 want = ((u32)len > avail) ? avail : (u32)len;
        if (mp5_disc_cache_lookup(entry_idx | (1u << 31), (u32)off, want, addr)) {
            if (want < (u32)len) memset((char *)addr + want, 0, (size_t)((u32)len - want));
            return (int)want;
        }
    }

    DvdReadCtx ctx = { entry_idx, have_flen, 0 };
    const Mp5DiscRetryOps ops = { &ctx, dvd_retry_raw_read, NULL, dvd_retry_sleep, dvd_retry_now_ms, dvd_retry_ask, dvd_retry_log };
    Mp5DiscRetryStats stats = { 0 };
    size_t want = (size_t)len;
    if (have_flen && want > (size_t)(flen - (u32)off)) want = (size_t)(flen - (u32)off);
    if (mp5_disc_retry_read(&ops, &stats, addr, want, (uint64_t)off) == -1) {
        host_log("DVD: %s unreadable (%u retries, %u screens): exiting", s_entry[entry_idx], stats.retries, stats.screens);
        sceKernelExitProcess(0);
        return -1;
    }
    if (have_flen && ctx.got > 0) mp5_disc_cache_miss(entry_idx | (1u << 31), flen, (u32)off, (u32)ctx.got, addr);
    if (ctx.got < (size_t)len) memset((char *)addr + ctx.got, 0, (size_t)len - ctx.got);
    return (int)ctx.got;
}

static int dvd_worker_entry(SceSize args, void *argp) {
    (void)args;
    (void)argp;
    if (melee_cores_place_self) {
        if (melee_cores_place_self(DVD_ROLE_DVD) == 0 && melee_cores_mask) {
            sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), melee_cores_mask(DVD_ROLE_DVD));
        }
    }
    for (;;) {
        if (sceKernelWaitSema(s_work_sem, 1, NULL) < 0) break;

        sceKernelLockLwMutex(&s_ring_mtx, 1, NULL);
        if (s_work == s_tail) {
            sceKernelUnlockLwMutex(&s_ring_mtx, 1);
            continue;
        }
        DvdAsyncSlot *slot = &s_ring[s_work & DVD_ASYNC_MASK];
        slot->state = DVD_SLOT_RUNNING;
        DVDFileInfo *fi = slot->fi;
        void *addr = slot->addr;
        s32 len = slot->len;
        s32 off = slot->off;
        u32 entry_idx = slot->entry_idx;
        s_work++;
        sceKernelUnlockLwMutex(&s_ring_mtx, 1);

        s32 res;
        if (fi && __atomic_load_n(&fi->cb.state, __ATOMIC_ACQUIRE) == DVD_STATE_CANCELED) {
            res = DVD_RESULT_CANCELED;
        } else {
            int r = do_read_entry(entry_idx, addr, len, off);
            res = (r < 0) ? -1 : len;
        }

        sceKernelLockLwMutex(&s_ring_mtx, 1, NULL);
        slot->result = res;
        slot->state = DVD_SLOT_DONE;
        if (s_cancel_waiters > 0) sceKernelSignalLwCondAll(&s_done_cv);
        sceKernelUnlockLwMutex(&s_ring_mtx, 1);
    }
    return 0;
}

static void dvd_vita_ensure_init(void) {
    int s = __atomic_load_n(&s_vita_init_state, __ATOMIC_ACQUIRE);
    int zero = 0;
    if (s == 2) return;
    if (s == 0 && __atomic_compare_exchange_n(&s_vita_init_state, &zero, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        if (sceKernelCreateLwMutex(&s_cache_mtx, "mp5_dvd_cache", 0, 0, NULL) >= 0) {
            s_cache_mtx_ready = 1;
        }
        if (sceKernelCreateLwMutex(&s_ring_mtx, "mp5_dvd_ring", 0, 0, NULL) >= 0) {
            if (sceKernelCreateLwCond(&s_done_cv, "mp5_dvd_done", 0, &s_ring_mtx, NULL) >= 0) {
                s_ring_mtx_ready = 1;
            } else {
                sceKernelDeleteLwMutex(&s_ring_mtx);
            }
        }
        s_work_sem = sceKernelCreateSema("mp5_dvd_work", 0, 0, DVD_ASYNC_SLOTS * 4, NULL);
        if (s_ring_mtx_ready && s_work_sem >= 0) {
            int prio = melee_cores_priority ? melee_cores_priority(DVD_ROLE_DVD) : 0xA0;
            int aff = melee_cores_mask ? melee_cores_mask(DVD_ROLE_DVD) : 0x40000;
            SceUID tid = sceKernelCreateThread("mp5_dvd_worker", dvd_worker_entry, prio, 64 * 1024, 0, aff, NULL);
            if (tid >= 0 && sceKernelStartThread(tid, 0, NULL) >= 0) {
                s_worker_tid = tid;
                s_worker_ready = 1;
            } else if (tid >= 0) {
                sceKernelDeleteThread(tid);
            }
        }
        __atomic_store_n(&s_vita_init_state, 2, __ATOMIC_RELEASE);
        return;
    }
    while (__atomic_load_n(&s_vita_init_state, __ATOMIC_ACQUIRE) == 1) sceKernelDelayThread(100u);
}
#endif

void DVDInit(void) {
    if (!s_disc[0]) { const char *e = MP5_TEST_ENV("MP5_DISC"); host_set_disc_path(e ? e : "mp5-disc"); }
#ifdef __vita__
    dvd_vita_ensure_init();
#endif
    host_log("DVDInit: disc %s", s_disc);
}

s32 host_dvd_register_file(const char *full) {
    for (int i = 0; i < s_nentry; i++)
        if (!strcmp(s_entry[i], full)) return i;
    if (s_nentry >= MAX_ENTRIES) return -1;
    char *dup = strdup(full);
    if (!dup) return -1;
    int idx = s_nentry;
    s_entry[idx] = dup;
    {
        struct stat st;
        if (disc_stat(full, &st)) {
            s_entry_size[idx] = (u32)st.st_size;
            s_entry_size_valid[idx] = 1;
        } else {
            s_entry_size[idx] = 0;
            s_entry_size_valid[idx] = 0;
        }
    }
    __atomic_store_n(&s_nentry, idx + 1, __ATOMIC_RELEASE);
    return idx;
}

s32 DVDConvertPathToEntrynum(char *path) {
    char full[PATH_MAX];
    if (!path) return -1;
    while (*path == '/') path++;
    if (!resolve(path, full, sizeof full)) {
        host_log("DVDConvertPathToEntrynum: '%s' not found", path);
        return -1;
    }
    return host_dvd_register_file(full);
}

/* DVDFileInfo.startAddr holds entry+1 while open */
BOOL DVDFastOpen(s32 entry, DVDFileInfo *fi) {
    int nentry = __atomic_load_n(&s_nentry, __ATOMIC_ACQUIRE);
    u32 sz;
    if (!fi || entry < 0 || entry >= nentry) return FALSE;
    if (__atomic_load_n(&s_entry_size_valid[entry], __ATOMIC_ACQUIRE)) {
        sz = s_entry_size[entry];
    } else {
        struct stat st;
        if (!disc_stat(s_entry[entry], &st)) return FALSE;
        sz = (u32)st.st_size;
        s_entry_size[entry] = sz;
        __atomic_store_n(&s_entry_size_valid[entry], 1, __ATOMIC_RELEASE);
    }
    memset(fi, 0, sizeof *fi);
    fi->startAddr = (u32)(entry + 1);
    fi->length = sz;
    fi->cb.state = DVD_STATE_END;
    return TRUE;
}
BOOL DVDOpen(char *path, DVDFileInfo *fi) {
    if (!path || !fi) return FALSE;
    s32 e = DVDConvertPathToEntrynum(path);
    if (e < 0) return FALSE;
    return DVDFastOpen(e, fi);
}
BOOL DVDClose(DVDFileInfo *fi) { if (!fi) return FALSE; fi->startAddr = 0; return TRUE; }

#ifdef __vita__
s32 DVDReadPrio(DVDFileInfo *fi, void *addr, s32 len, s32 off, s32 prio) {
    (void)prio;
    if (!fi || !fi->startAddr) return -1;
    dvd_vita_ensure_init();
    const uint64_t t0 = mp5_hitch_t0();
    int r = do_read_entry((fi->startAddr & ~MP5_FRENCH_ENTRY) - 1u, addr, len, off);
    mp5_hitch_add(MP5_HC_DVD, t0, (unsigned)len);
    if (r < 0) return -1;
    host_gx_notify_write(addr, (size_t)len);
    return len;
}
BOOL DVDReadAsyncPrio(DVDFileInfo *fi, void *addr, s32 len, s32 off, DVDCallback cb, s32 prio) {
    (void)prio;
    if (!fi) return FALSE;
    dvd_vita_ensure_init();

    u32 entry_idx = (fi->startAddr & ~MP5_FRENCH_ENTRY) - 1u;
    if (!s_worker_ready) {
        int r = do_read_entry(entry_idx, addr, len, off);
        if (s_ring_mtx_ready) sceKernelLockLwMutex(&s_ring_mtx, 1, NULL);
        if (s_tail - s_head >= DVD_ASYNC_SLOTS) {
            if (s_ring_mtx_ready) sceKernelUnlockLwMutex(&s_ring_mtx, 1);
            host_log("DVD async queue full");
            return FALSE;
        }
        DvdAsyncSlot *slot = &s_ring[s_tail & DVD_ASYNC_MASK];
        slot->fi = fi;
        slot->addr = addr;
        slot->len = len;
        slot->off = off;
        slot->entry_idx = entry_idx;
        slot->cb = cb;
        slot->result = r < 0 ? -1 : len;
        slot->state = DVD_SLOT_DONE;
        __atomic_store_n(&fi->cb.state, DVD_STATE_BUSY, __ATOMIC_RELEASE);
        s_tail++;
        if (s_ring_mtx_ready) sceKernelUnlockLwMutex(&s_ring_mtx, 1);
        return TRUE;
    }

    sceKernelLockLwMutex(&s_ring_mtx, 1, NULL);
    if (s_tail - s_head >= DVD_ASYNC_SLOTS) {
        sceKernelUnlockLwMutex(&s_ring_mtx, 1);
        host_log("DVD async queue full");
        return FALSE;
    }
    DvdAsyncSlot *slot = &s_ring[s_tail & DVD_ASYNC_MASK];
    slot->fi = fi;
    slot->addr = addr;
    slot->len = len;
    slot->off = off;
    slot->entry_idx = entry_idx;
    slot->cb = cb;
    slot->result = 0;
    slot->state = DVD_SLOT_QUEUED;
    __atomic_store_n(&fi->cb.state, DVD_STATE_BUSY, __ATOMIC_RELEASE);
    s_tail++;
    sceKernelUnlockLwMutex(&s_ring_mtx, 1);

    sceKernelSignalSema(s_work_sem, 1);
    return TRUE;
}
/* Delivery rules, shared with the disc-image reader (vita_disc_iso.c).
 *   0: not on this thread.  DVDGetCommandBlockStatus delivers as it is polled, and msmstream polls it on the audio mix thread (MP5_AUDIO_ASYNC):
 *      game-data callbacks must not run there beside the game thread.
 *   1: deliver the reads that are finished.
 *   2: network party: deliver exactly the reads posted so far, waiting for them.  Otherwise the frame a load completes on depends on each card's
 *      speed, and lockstep consoles diverge.  MP5_DVD_NET_SYNC=0 switches the wait off. */
extern void port_audio_frame_join(void) __attribute__((weak));
extern int host_card_session_active(void) __attribute__((weak));
int host_dvd_deliver_mode(void) {
    static int s_netsync = -1;
    if (port_audio_on_mix_thread && port_audio_on_mix_thread()) return 0;
    if (!host_card_session_active || !host_card_session_active()) return 1;
    if (s_netsync < 0) s_netsync = melee_cfg_int ? melee_cfg_int("MP5_DVD_NET_SYNC", 1) != 0 : 1;
    if (!s_netsync) return 1;
    if (port_audio_frame_join) port_audio_frame_join();   /* the mixer posts stream reads: after it, the set of posted reads is the same everywhere */
    return 2;
}
void host_dvd_deliver(void) {
    if (__atomic_load_n(&s_vita_init_state, __ATOMIC_ACQUIRE) != 2 || !s_ring_mtx_ready) return;
    const int mode = host_dvd_deliver_mode();
    if (!mode) return;
    dvd_serve_ask();   /* a "Try again" question from the disc thread */
    sceKernelLockLwMutex(&s_ring_mtx, 1, NULL);
    const u32 end = s_tail;
    sceKernelUnlockLwMutex(&s_ring_mtx, 1);
    for (;;) {
        DvdAsyncSlot local;
        sceKernelLockLwMutex(&s_ring_mtx, 1, NULL);
        if (s_head == s_tail || (mode == 2 && (s32)(s_head - end) >= 0)) {
            sceKernelUnlockLwMutex(&s_ring_mtx, 1);
            break;
        }
        DvdAsyncSlot *slot = &s_ring[s_head & DVD_ASYNC_MASK];
        if (slot->state != DVD_SLOT_DONE) {
            if (mode != 2) {
                sceKernelUnlockLwMutex(&s_ring_mtx, 1);
                break;
            }
            dvd_wait_slot(slot);
        }
        local = *slot;
        slot->state = DVD_SLOT_FREE;
        s_head++;
        sceKernelUnlockLwMutex(&s_ring_mtx, 1);

        if (__atomic_load_n(&local.fi->cb.state, __ATOMIC_ACQUIRE) == DVD_STATE_CANCELED) {
            if (local.cb) local.cb(DVD_RESULT_CANCELED, local.fi);
            continue;
        }
        local.fi->cb.state = DVD_STATE_END;
        if (local.result >= 0) {
            host_gx_notify_write(local.addr, (size_t)local.len);
        }
        if (local.cb) local.cb(local.result, local.fi);
    }
}
int host_dvd_pending(void) {
    if (__atomic_load_n(&s_vita_init_state, __ATOMIC_ACQUIRE) != 2 || !s_ring_mtx_ready) return 0;
    sceKernelLockLwMutex(&s_ring_mtx, 1, NULL);
    int n = (int)(s_tail - s_head);
    sceKernelUnlockLwMutex(&s_ring_mtx, 1);
    return n;
}

s32 DVDGetDriveStatus(void) { host_dvd_deliver(); return DVD_STATE_END; }
s32 DVDGetCommandBlockStatus(const DVDCommandBlock *b) { host_dvd_deliver(); return b ? b->state : DVD_STATE_END; }   /* polled in spin loops: no interrupts on the host */
s32 DVDCancel(DVDCommandBlock *b) {
    if (b) __atomic_store_n(&b->state, DVD_STATE_CANCELED, __ATOMIC_RELEASE);
    if (b && __atomic_load_n(&s_vita_init_state, __ATOMIC_ACQUIRE) == 2 && s_ring_mtx_ready) {
        u32 target = 0;
        int found = 0;
        sceKernelLockLwMutex(&s_ring_mtx, 1, NULL);
        for (u32 i = s_head; i != s_tail; i++) {
            DvdAsyncSlot *slot = &s_ring[i & DVD_ASYNC_MASK];
            if (slot->fi && &slot->fi->cb == b) {
                target = i;
                found = 1;
            }
        }
        if (found) {
            dvd_wait_slot(&s_ring[target & DVD_ASYNC_MASK]);
        }
        sceKernelUnlockLwMutex(&s_ring_mtx, 1);
    }
    host_dvd_deliver();
    return 0;
}
BOOL DVDCancelAsync(DVDCommandBlock *b, DVDCBCallback cb) {
    if (b) __atomic_store_n(&b->state, DVD_STATE_CANCELED, __ATOMIC_RELEASE);
    if (cb) cb(0, b);
    return TRUE;
}
#else
typedef struct {
    u32 entry_idx;
    u32 last_use;
    FILE *fp;
} DvdFpSlot;

static DvdFpSlot s_fp_cache[DVD_FD_CACHE_SLOTS];
static u32 s_fp_clock;

static FILE *fp_cache_get(u32 entry_idx) {
    int victim = -1;
    u32 best_age = 0;
    for (int i = 0; i < DVD_FD_CACHE_SLOTS; i++) {
        if (s_fp_cache[i].fp && s_fp_cache[i].entry_idx == entry_idx) {
            s_fp_cache[i].last_use = ++s_fp_clock;
            return s_fp_cache[i].fp;
        }
        if (!s_fp_cache[i].fp && victim < 0) victim = i;
    }
    if (victim < 0) {
        for (int i = 0; i < DVD_FD_CACHE_SLOTS; i++) {
            u32 age = s_fp_clock - s_fp_cache[i].last_use;
            if (victim < 0 || age >= best_age) { victim = i; best_age = age; }
        }
        if (s_fp_cache[victim].fp) {
            fclose(s_fp_cache[victim].fp);
            s_fp_cache[victim].fp = NULL;
        }
    }
    FILE *f = fopen(s_entry[entry_idx], "rb");
    if (!f) return NULL;
    s_fp_cache[victim].entry_idx = entry_idx;
    s_fp_cache[victim].last_use = ++s_fp_clock;
    s_fp_cache[victim].fp = f;
    return f;
}

static int do_read(DVDFileInfo *fi, void *addr, s32 len, s32 off) {
    if (!fi || !addr || len < 0 || off < 0) return -1;
    if (!fi->startAddr || fi->startAddr > (u32)s_nentry) return -1;
    if (len == 0) return 0;
    FILE *f = fp_cache_get(fi->startAddr - 1u);
    if (!f) return -1;
    clearerr(f);
    if (fseek(f, off, SEEK_SET) != 0) return -1;
    size_t got = fread(addr, 1, (size_t)len, f);
    if (got < (size_t)len) memset((char *)addr + got, 0, (size_t)len - got);
    host_gx_notify_write(addr, (size_t)len);
    return (int)got;
}

typedef struct { DVDFileInfo *fi; DVDCallback cb; s32 result; } Pending;
#define MAXP 256
static Pending s_pend[MAXP];
static int s_np;

s32 DVDReadPrio(DVDFileInfo *fi, void *addr, s32 len, s32 off, s32 prio) {
    (void)prio;
    const uint64_t t0 = mp5_hitch_t0();
    int r = do_read(fi, addr, len, off);
    mp5_hitch_add(MP5_HC_DVD, t0, (unsigned)len);
    return r < 0 ? -1 : (s32)len;
}
BOOL DVDReadAsyncPrio(DVDFileInfo *fi, void *addr, s32 len, s32 off, DVDCallback cb, s32 prio) {
    (void)prio;
    if (!fi) return FALSE;
    if (s_np >= MAXP) { host_log("DVD async queue full"); return FALSE; }
    int r = do_read(fi, addr, len, off);
    fi->cb.state = DVD_STATE_BUSY;
    s_pend[s_np].fi = fi; s_pend[s_np].cb = cb; s_pend[s_np].result = r < 0 ? -1 : len;
    s_np++;
    return TRUE;
}
void host_dvd_deliver(void) {
    extern int port_audio_on_mix_thread(void) __attribute__((weak));
    if (port_audio_on_mix_thread && port_audio_on_mix_thread()) return;   /* game callbacks stay on the game thread */
    if (!s_np) return;
    int n = s_np;
    Pending local[MAXP];
    memcpy(local, s_pend, sizeof(Pending) * n);
    s_np = 0;
    for (int i = 0; i < n; i++) {
        if (local[i].fi->cb.state == DVD_STATE_CANCELED) {
            if (local[i].cb) local[i].cb(DVD_RESULT_CANCELED, local[i].fi);
            continue;
        }
        local[i].fi->cb.state = DVD_STATE_END;
        if (local[i].cb) local[i].cb(local[i].result, local[i].fi);
    }
}
int host_dvd_pending(void) { return s_np; }

s32 DVDGetDriveStatus(void) { host_dvd_deliver(); return DVD_STATE_END; }
s32 DVDGetCommandBlockStatus(const DVDCommandBlock *b) { host_dvd_deliver(); return b ? b->state : DVD_STATE_END; }   /* polled in spin loops: no interrupts on the host */
s32 DVDCancel(DVDCommandBlock *b) { if (b) b->state = DVD_STATE_CANCELED; host_dvd_deliver(); return 0; }
BOOL DVDCancelAsync(DVDCommandBlock *b, DVDCBCallback cb) { if (b) b->state = DVD_STATE_CANCELED; if (cb) cb(0, b); return TRUE; }
#endif

BOOL DVDCheckDisk(void) { return TRUE; }
void DVDReset(void) {}
BOOL DVDSetAutoFatalMessaging(BOOL f) { return f; }
