/* SPDX-License-Identifier: GPL-3.0-or-later */
/* MP5 log: ux0:data/mp5/log.txt (previous run rotated to log.txt.prev).
 * Release builds (MELEE_VITA_RELEASE) compile verbose melee_vita_log_info() out to a 0-cost inline no-op,
 * while keeping a hard-capped 128 KiB log for boot banner, warnings, errors, resume notices, and fatal crashes. */
#define MELEE_VITA_LOG_IMPL 1
#include "vita_log.h"
#include "vita_paths.h"
#include "vita_io.h"
#ifdef __vita__
#include <psp2/io/fcntl.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#endif
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MELEE_VITA_LOG_RELEASE_CAP (128u * 1024u)
#define MELEE_VITA_LOG_FATAL_RESERVE 2048u

static FILE* s_log;
static volatile int s_lock;
static unsigned s_lines;
static size_t s_bytes;
static int s_capped;

#ifdef __vita__
/* No card writes on the caller's thread (the game thread logs in play, and a flush to the card takes milliseconds): lines go into a buffer and a
 * low-priority thread writes it every 100 ms.  FATAL lines, melee_vita_log_flush() and a full buffer write at once, on the caller.
 * MP5_LOG_SYNC=1 (config.txt): write and flush on the caller, as before. */
#include "../../runtime/hitch.h"
void mp5_hitch_add(int cat, uint64_t t0, unsigned bytes) __attribute__((weak));
#define MELEE_VITA_LOG_RING (16u * 1024u)
static char s_ring[2][MELEE_VITA_LOG_RING];
static unsigned s_ring_fill, s_ring_cur;   /* under lock() */
static _Alignas(8) SceKernelLwMutexWork s_io_mtx;   /* one writer at a time; taken before lock(), never inside it */
static SceUID s_flush_tid = -1;
static int s_async, s_sync_cfg;
static int lock(void);
static void unlock(int token);

static void log_drain(void)
{
    char* buf;
    unsigned n;
    int lk;
    if (!s_async) return;
    {
        unsigned int tmo = 500000u;   /* bounded: a crash handler must not hang on a writer that died */
        if (sceKernelLockLwMutex(&s_io_mtx, 1, &tmo) < 0) return;
    }
    if (!s_async) { sceKernelUnlockLwMutex(&s_io_mtx, 1); return; }   /* stopped while waiting */
    lk = lock();
    if (lk != 0) {
        buf = s_ring[s_ring_cur];
        n = s_ring_fill;
        s_ring_cur ^= 1u;
        s_ring_fill = 0u;
        unlock(lk);
        if (n != 0u && s_log != NULL && (fwrite(buf, 1, n, s_log) != n || fflush(s_log) != 0)) {
            /* the open file died in the console's sleep: every line after a wake was lost.  Open it again and write these lines there. */
            FILE* f = fopen(MELEE_HD_LOG, "ab");
            FILE* old = NULL;
            if (f != NULL) {
                lk = lock();
                if (lk != 0) {
                    old = s_log;
                    __atomic_store_n(&s_log, f, __ATOMIC_RELEASE);
                    unlock(lk);
                    if (old != NULL) fclose(old);
                    fwrite(buf, 1, n, f);
                    fflush(f);
                } else fclose(f);
            }
        }
    }
    sceKernelUnlockLwMutex(&s_io_mtx, 1);
}

static int log_flusher(SceSize args, void* argp)
{
    (void) args; (void) argp;
    for (;;) {
        sceKernelDelayThread(100000);
        log_drain();
    }
    return 0;
}

static void log_async_start(void)
{
    if (s_flush_tid >= 0) return;
    if (sceKernelCreateLwMutex(&s_io_mtx, "mp5_log_io", 0, 0, NULL) < 0) return;
    s_flush_tid = sceKernelCreateThread("mp5_log_write", log_flusher, 0xBF, 32 * 1024, 0, 0x70000, NULL);
    if (s_flush_tid >= 0 && sceKernelStartThread(s_flush_tid, 0, NULL) >= 0) s_async = 1;
}
#endif

#ifdef __vita__
static _Alignas(8) SceKernelLwMutexWork s_lwmutex;
static int s_lwmutex_gate;   /* 0 = uninit, 1 = creating, 2 = ready, 3 = failed */
static int s_kernel_locked;
static SceUID s_owner = -1;
static int s_lock_depth;

static int lwmutex_ready(void)
{
    int s = __atomic_load_n(&s_lwmutex_gate, __ATOMIC_ACQUIRE);
    int zero = 0;
    if (s == 2) return 1;
    if (s == 3) return 0;
    if (s == 0 && __atomic_compare_exchange_n(&s_lwmutex_gate, &zero, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        int rc = sceKernelCreateLwMutex(&s_lwmutex, "mp5_log", SCE_KERNEL_ATTR_THREAD_PRIO, 0, NULL);
        if (rc < 0) rc = sceKernelCreateLwMutex(&s_lwmutex, "mp5_log", 0, 0, NULL);
        __atomic_store_n(&s_lwmutex_gate, rc >= 0 ? 2 : 3, __ATOMIC_RELEASE);
        return rc >= 0;
    }
    while (__atomic_load_n(&s_lwmutex_gate, __ATOMIC_ACQUIRE) == 1) sceKernelDelayThread(100u);
    return __atomic_load_n(&s_lwmutex_gate, __ATOMIC_ACQUIRE) == 2;
}
#endif

static int lock(void)
{
#ifdef __vita__
    const SceUID self = sceKernelGetThreadId();
    SceUInt timeout = 100000u;   /* 100 ms bounded wait so crash/terminate handlers never deadlock */
    unsigned int k_timeout = (unsigned int) timeout;
    uint64_t t0;
    int k = 0;
    if (self >= 0 && __atomic_load_n(&s_owner, __ATOMIC_ACQUIRE) == self) {
        ++s_lock_depth;
        return 2;
    }
    t0 = sceKernelGetProcessTimeWide();
    if (lwmutex_ready()) {
        k = sceKernelLockLwMutex(&s_lwmutex, 1, &k_timeout) >= 0;
    }
    while (__atomic_exchange_n(&s_lock, 1, __ATOMIC_ACQUIRE)) {
        if (sceKernelGetProcessTimeWide() - t0 >= (uint64_t) timeout) {
            if (k) sceKernelUnlockLwMutex(&s_lwmutex, 1);
            return 0;
        }
        sceKernelDelayThread(100u);
    }
    s_kernel_locked = k;
    __atomic_store_n(&s_owner, self, __ATOMIC_RELEASE);
    s_lock_depth = 1;
    return 1;
#else
    while (__atomic_exchange_n(&s_lock, 1, __ATOMIC_ACQUIRE)) { }
    return 1;
#endif
}
static void unlock(int token)
{
#ifdef __vita__
    int k;
    if (token == 0) return;
    if (token == 2) {
        if (s_lock_depth > 0) --s_lock_depth;
        return;
    }
    if (s_lock_depth > 1) {
        --s_lock_depth;
        return;
    }
    s_lock_depth = 0;
    __atomic_store_n(&s_owner, -1, __ATOMIC_RELEASE);
    k = s_kernel_locked;
    s_kernel_locked = 0;
    __atomic_store_n(&s_lock, 0, __ATOMIC_RELEASE);
    if (k) sceKernelUnlockLwMutex(&s_lwmutex, 1);
#else
    (void) token;
    __atomic_store_n(&s_lock, 0, __ATOMIC_RELEASE);
#endif
}

#define MELEE_VITA_LOG_CRASH_KEEP 3
#define MELEE_VITA_LOG_CRASH_COPY_MAX (512u * 1024u)   /* the tail of a long test-build log is what matters */

extern int melee_launch_guard_previous(void) __attribute__((weak));   /* launch_guard.c */
static char s_crash_note[160];

/* 1 when the log at `path` (the previous run's) holds a FATAL line in its last 64 KiB */
static int log_has_fatal(const char* path)
{
    enum { kTailMax = 64u * 1024u, kOverlap = 4u };
    char buf[4096];
    const size_t chunk_max = sizeof(buf) - kOverlap - 1u;
    FILE* f = fopen(path, "rb");
    long size;
    size_t rem, carry = 0u;
    int found = 0;
    if (f == NULL) return 0;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return 0; }
    size = ftell(f);
    if (size <= 0) { fclose(f); return 0; }
    if (size > (long) kTailMax) {
        if (fseek(f, size - (long) kTailMax, SEEK_SET) != 0) { fclose(f); return 0; }
        rem = kTailMax;
    } else {
        if (fseek(f, 0, SEEK_SET) != 0) { fclose(f); return 0; }
        rem = (size_t) size;
    }
    while (rem > 0u) {
        const size_t want = rem < chunk_max ? rem : chunk_max;
        const size_t got = fread(buf + carry, 1, want, f);
        size_t total;
        if (got == 0u) break;
        total = carry + got;
        for (size_t i = carry; i < total; ++i) {
            if (buf[i] == '\0') buf[i] = ' ';
        }
        buf[total] = '\0';
        if (strstr(buf, "FATAL") != NULL) {
            found = 1;
            break;
        }
        rem -= got;
        carry = total >= kOverlap ? kOverlap : total;
        if (carry > 0u) memmove(buf, buf + total - carry, carry);
    }
    fclose(f);
    return found;
}

/* Galaxy 3.2.1 / NHL XPORT-11: one .prev is not enough evidence.  When the previous run crashed (the launch guard was still armed: it never
 * showed its first pictures, or its log has a FATAL line), its log is also kept as log.txt.crash (older ones .crash.1, .crash.2). */
static void keep_crash_log(void)
{
    char from[96], to[96];
    static char chunk[16 * 1024];
    const int guard = melee_launch_guard_previous ? melee_launch_guard_previous() : 0;
    const int fatal = log_has_fatal(MELEE_HD_LOG);
    FILE* in;
    FILE* out;
    long size;
    int i;
    if (guard <= 0 && !fatal) return;
    in = fopen(MELEE_HD_LOG, "rb");
    if (in == NULL) return;
    for (i = MELEE_VITA_LOG_CRASH_KEEP - 1; i >= 1; --i) {
        if (i == 1) snprintf(from, sizeof from, "%s.crash", MELEE_HD_LOG);
        else snprintf(from, sizeof from, "%s.crash.%d", MELEE_HD_LOG, i - 1);
        snprintf(to, sizeof to, "%s.crash.%d", MELEE_HD_LOG, i);
        remove(to);
        rename(from, to);
    }
    snprintf(to, sizeof to, "%s.crash", MELEE_HD_LOG);
    out = fopen(to, "wb");
    if (out == NULL) { fclose(in); return; }
    fseek(in, 0, SEEK_END);
    size = ftell(in);
    fseek(in, size > (long) MELEE_VITA_LOG_CRASH_COPY_MAX ? size - (long) MELEE_VITA_LOG_CRASH_COPY_MAX : 0, SEEK_SET);
    for (;;) {
        const size_t n = fread(chunk, 1, sizeof chunk, in);
        if (n == 0 || fwrite(chunk, 1, n, out) != n) break;
    }
    fclose(in);
    fclose(out);
    snprintf(s_crash_note, sizeof s_crash_note, "[log] the previous run %s: its log is kept as %s",
             fatal ? "ended with a FATAL error" : "did not finish starting (launch guard)", to);
}

static void rotate_previous_log(void)
{
    keep_crash_log();
#ifdef __vita__
    sceIoRemove(MELEE_HD_LOG_PREV);
    sceIoRename(MELEE_HD_LOG, MELEE_HD_LOG_PREV);
#else
    remove(MELEE_HD_LOG_PREV);
    rename(MELEE_HD_LOG, MELEE_HD_LOG_PREV);
#endif
}

int melee_vita_log_start(void)
{
    char crash_note[sizeof s_crash_note];
    int ok, lk;
    mio_mkdir(MELEE_HD_ROOT);
    lk = lock();
    if (lk == 0) return -1;
    if (s_log != NULL) {
        fclose(s_log);
        __atomic_store_n(&s_log, NULL, __ATOMIC_RELEASE);
    }
    rotate_previous_log();
    __atomic_store_n(&s_log, fopen(MELEE_HD_LOG, "wb"), __ATOMIC_RELEASE);
    s_lines = 0u;
    s_bytes = 0u;
    s_capped = 0;
    ok = s_log != NULL;
    memcpy(crash_note, s_crash_note, sizeof crash_note);
    s_crash_note[0] = '\0';
    unlock(lk);
#ifdef __vita__
    if (ok) log_async_start();
#endif
    if (crash_note[0]) melee_vita_log_boot("%s", crash_note);
    return ok ? 0 : -1;
}

static void log_write_v(const char* prefix, const char* format, va_list args,
                        int force_flush, int is_critical)
{
    char message[512];
    size_t plen, mlen, total;
    int lk;
    if (__atomic_load_n(&s_log, __ATOMIC_ACQUIRE) == NULL) return;
    vsnprintf(message, sizeof(message), format, args);
    if (strstr(message, "FATAL") != NULL) is_critical = 1;
    plen = prefix != NULL ? strlen(prefix) : 0u;
    mlen = strlen(message);
    total = plen + mlen + 1u;
#ifdef __vita__
    const uint64_t t0 = sceKernelGetProcessTimeWide();
    if (s_async && s_ring_fill + total >= MELEE_VITA_LOG_RING) log_drain();
#endif
    lk = lock();
    if (lk == 0) return;
    if (s_log == NULL) {
        unlock(lk);
        return;
    }
#if defined(MELEE_VITA_RELEASE) && !defined(MELEE_VITA_RENDER_TRACE)
    {
        const size_t limit = is_critical
            ? MELEE_VITA_LOG_RELEASE_CAP
            : (MELEE_VITA_LOG_RELEASE_CAP - MELEE_VITA_LOG_FATAL_RESERVE);
        if (s_bytes + total > limit) {
            if (!s_capped && !is_critical) {
                static const char kTrunc[] = "[log] 128 KiB cap reached; further warnings omitted\n";
                if (s_bytes + sizeof(kTrunc) - 1u <= MELEE_VITA_LOG_RELEASE_CAP) {
                    fwrite(kTrunc, 1, sizeof(kTrunc) - 1u, s_log);
                    s_bytes += sizeof(kTrunc) - 1u;
                    fflush(s_log);
                }
                s_capped = 1;
            }
            unlock(lk);
            return;
        }
    }
#else
    (void) is_critical;
#endif
    s_bytes += total;
    ++s_lines;
#ifdef __vita__
    if (s_async && s_ring_fill + total <= MELEE_VITA_LOG_RING) {
        char* w = s_ring[s_ring_cur] + s_ring_fill;
        if (plen != 0u) memcpy(w, prefix, plen);
        memcpy(w + plen, message, mlen);
        w[plen + mlen] = '\n';
        s_ring_fill += (unsigned) total;
        unlock(lk);
        if (is_critical || s_sync_cfg) log_drain();
        if (mp5_hitch_add) mp5_hitch_add(MP5_HC_LOG, t0, (unsigned) total);
        return;
    }
#endif
    if (plen != 0u) fwrite(prefix, 1, plen, s_log);
    if (mlen != 0u) fwrite(message, 1, mlen, s_log);
    fputc('\n', s_log);
    if (force_flush || s_lines <= 2048u || (s_lines & 63u) == 0u || is_critical)
        fflush(s_log);
    unlock(lk);
}

void melee_vita_log_boot(const char* format, ...)
{
    va_list args;
    if (__atomic_load_n(&s_log, __ATOMIC_ACQUIRE) == NULL) return;
    va_start(args, format);
    log_write_v(NULL, format, args, 1, 0);
    va_end(args);
}

/* The boot timeline (Melee HD bootui_vita.c): one line per start-up step with the process time, so a slow or hanging start shows where it was. */
void mp5_boot_mark(const char* what)
{
#ifdef __vita__
    melee_vita_log_boot("[boot-t] +%u ms: %s", (unsigned) (sceKernelGetProcessTimeWide() / 1000u), what ? what : "");
#else
    melee_vita_log_boot("[boot-t] %s", what ? what : "");
#endif
}

void melee_vita_log_warn(const char* format, ...)
{
    va_list args;
    if (__atomic_load_n(&s_log, __ATOMIC_ACQUIRE) == NULL) return;
    va_start(args, format);
    log_write_v("[WARN] ", format, args, 1, 0);
    va_end(args);
}

void melee_vita_log_err(const char* format, ...)
{
    va_list args;
    if (__atomic_load_n(&s_log, __ATOMIC_ACQUIRE) == NULL) return;
    va_start(args, format);
    log_write_v("[ERR] ", format, args, 1, 0);
    va_end(args);
}

#if !(defined(MELEE_VITA_RELEASE) && !defined(MELEE_VITA_RENDER_TRACE))
void melee_vita_log_info(const char* format, ...)
{
    va_list args;
    if (__atomic_load_n(&s_log, __ATOMIC_ACQUIRE) == NULL) return;
    va_start(args, format);
    log_write_v(NULL, format, args, 0, 0);
    va_end(args);
}
#else
/* Release-mode out-of-line no-op stub so any TU that forward-declares
 * melee_vita_log_info without including vita_log.h still links cleanly. */
void melee_vita_log_info(const char* format, ...) { (void) format; }
#endif

/* after config.txt is read (vita_main.c): MP5_LOG_SYNC=1 */
void melee_vita_log_set_sync(int sync)
{
#ifdef __vita__
    s_sync_cfg = sync != 0;
#else
    (void) sync;
#endif
}

int melee_vita_debugger_wait(void) { return -1; }

void melee_vita_log_flush(void)
{
#ifdef __vita__
    log_drain();
#endif
    const int lk = lock();
    if (lk == 0) return;
    if (s_log != NULL) fflush(s_log);
    unlock(lk);
}

void melee_vita_log_stop(void)
{
#ifdef __vita__
    log_drain();
    if (s_async && sceKernelLockLwMutex(&s_io_mtx, 1, NULL) >= 0) {   /* no drain is inside fwrite when the file closes */
        s_async = 0;
        sceKernelUnlockLwMutex(&s_io_mtx, 1);
    }
#endif
    const int lk = lock();
    if (lk == 0) return;
    if (s_log != NULL) fclose(s_log);
    __atomic_store_n(&s_log, NULL, __ATOMIC_RELEASE);
    unlock(lk);
}
