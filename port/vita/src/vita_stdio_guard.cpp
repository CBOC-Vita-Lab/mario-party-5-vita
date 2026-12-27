// SPDX-License-Identifier: GPL-3.0-or-later
// newlib stdio + pthread hardening on the Vita: bounded recursive lock around opening/closing FILEs and
// newlib's internal __sfp FILE-slot allocator (with arena bypass so FILE buffers stay off owner slabs),
// safe _lseek_r on closed descriptors, remove() rmdir fallback, 128 KiB / 1 MiB pthread_create stack floor,
// and blocking pte_osSemaphoreCancellablePend (eliminates 2,000 Hz semaphore polling).
#include <errno.h>
#include <pthread.h>
#include <reent.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <psp2/io/fcntl.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>

extern "C" {
void* __vita_fd_grab(int fd);
void __vita_fd_drop(void* descriptor);
int __vita_sce_errno_to_errno(int code, int is_net);
void port_vita_arena_bypass_push(void) __attribute__((weak));
void port_vita_arena_bypass_pop(void) __attribute__((weak));
void melee_vita_log_err(const char* format, ...) __attribute__((weak, format(printf, 1, 2)));
}

namespace {

constexpr SceUInt kStdioLockTimeoutUs = 3000000u;
constexpr size_t kMinPthreadStackBytes = 128u * 1024u;
constexpr size_t kDefaultPthreadStackBytes = 1024u * 1024u;

alignas(8) SceKernelLwMutexWork sStdioMutex{};
int sGate = 0;     // 0 = not created, 1 = creating, 2 = ready, 3 = failed
int sOwner = 0;    // thread id of the holder (0 = free)
int sDepth = 0;    // only the holder reads / writes it
bool sKernelLocked = false;
int sBadSeeks = 0;
int sLockTimeouts = 0;

bool LockReady() noexcept {
    const int s = __atomic_load_n(&sGate, __ATOMIC_ACQUIRE);
    if (__builtin_expect(s == 2, 1)) return true;
    if (s == 3) return false;
    int zero = 0;
    if (s == 0 && __atomic_compare_exchange_n(&sGate, &zero, 1, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        // SCE_KERNEL_ATTR_THREAD_PRIO: the highest-priority waiter first (no FIFO priority inversion behind a low-priority writer)
        int rc = sceKernelCreateLwMutex(&sStdioMutex, "mp5_stdio", SCE_KERNEL_ATTR_THREAD_PRIO, 0, nullptr);
        if (rc < 0) rc = sceKernelCreateLwMutex(&sStdioMutex, "mp5_stdio", 0, 0, nullptr);
        __atomic_store_n(&sGate, rc >= 0 ? 2 : 3, __ATOMIC_RELEASE);
        return rc >= 0;
    }
    const SceUInt64 deadline = sceKernelGetProcessTimeWide() + static_cast<SceUInt64>(kStdioLockTimeoutUs);
    while (__atomic_load_n(&sGate, __ATOMIC_ACQUIRE) == 1) {
        if (sceKernelGetProcessTimeWide() >= deadline) return false;
        sceKernelDelayThread(100);
    }
    return __atomic_load_n(&sGate, __ATOMIC_ACQUIRE) == 2;
}

bool Lock() noexcept {
    const int me = sceKernelGetThreadId();
    if (__atomic_load_n(&sOwner, __ATOMIC_ACQUIRE) == me) {
        ++sDepth;
        return true;
    }
    bool locked = false;
    const SceUInt64 startUs = sceKernelGetProcessTimeWide();
    if (LockReady()) {
        if (sceKernelTryLockLwMutex(&sStdioMutex, 1) >= 0) {
            locked = true;
        } else {
            SceUInt timeout = kStdioLockTimeoutUs;
            if (sceKernelLockLwMutex(&sStdioMutex, 1, &timeout) >= 0) {
                locked = true;
            } else {
                __atomic_fetch_add(&sLockTimeouts, 1, __ATOMIC_RELAXED);
                return false;
            }
        }
    }
    // Claim the single atomic owner CAS word (bounded to 3 s) so a failed kernel lock still serialises
    // against active holders without deadlocking if a holder crashed while holding the lock.
    int none = 0;
    while (!__atomic_compare_exchange_n(&sOwner, &none, me, false, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED)) {
        if (sceKernelGetProcessTimeWide() - startUs >= kStdioLockTimeoutUs) {
            if (locked) sceKernelUnlockLwMutex(&sStdioMutex, 1);
            __atomic_fetch_add(&sLockTimeouts, 1, __ATOMIC_RELAXED);
            return false;
        }
        none = 0;
        sceKernelDelayThread(50);
    }
    sKernelLocked = locked;
    sDepth = 1;
    return true;
}

void Unlock() noexcept {
    if (__atomic_load_n(&sOwner, __ATOMIC_RELAXED) != sceKernelGetThreadId()) return;
    if (--sDepth > 0) return;
    const bool locked = sKernelLocked;
    sKernelLocked = false;
    __atomic_store_n(&sOwner, 0, __ATOMIC_RELEASE);
    if (locked) sceKernelUnlockLwMutex(&sStdioMutex, 1);
}

struct Hold {
    bool held = false;
    Hold() noexcept : held(Lock()) {}
    ~Hold() { if (held) Unlock(); }
};

struct ArenaBypassGuard {
    ArenaBypassGuard() noexcept { if (port_vita_arena_bypass_push) port_vita_arena_bypass_push(); }
    ~ArenaBypassGuard() { if (port_vita_arena_bypass_pop) port_vita_arena_bypass_pop(); }
};

void CopyPthreadAttr(const pthread_attr_t* src, pthread_attr_t* dst) noexcept {
    int val = 0;
    if constexpr (requires { pthread_attr_getdetachstate(src, &val); pthread_attr_setdetachstate(dst, val); }) {
        if (pthread_attr_getdetachstate(src, &val) == 0) pthread_attr_setdetachstate(dst, val);
    }
    sched_param sp{};
    if constexpr (requires { pthread_attr_getschedparam(src, &sp); pthread_attr_setschedparam(dst, &sp); }) {
        if (pthread_attr_getschedparam(src, &sp) == 0) pthread_attr_setschedparam(dst, &sp);
    }
    pthread_attr_t* mutSrc = const_cast<pthread_attr_t*>(src);
    if constexpr (requires { pthread_attr_getschedpolicy(mutSrc, &val); pthread_attr_setschedpolicy(dst, val); }) {
        if (pthread_attr_getschedpolicy(mutSrc, &val) == 0) pthread_attr_setschedpolicy(dst, val);
    }
    if constexpr (requires { pthread_attr_getinheritsched(mutSrc, &val); pthread_attr_setinheritsched(dst, val); }) {
        if (pthread_attr_getinheritsched(mutSrc, &val) == 0) pthread_attr_setinheritsched(dst, val);
    }
    if constexpr (requires { pthread_attr_getscope(src, &val); pthread_attr_setscope(dst, val); }) {
        if (pthread_attr_getscope(src, &val) == 0) pthread_attr_setscope(dst, val);
    }
    size_t guardSz = 0u;
    if constexpr (requires { pthread_attr_getguardsize(src, &guardSz); pthread_attr_setguardsize(dst, guardSz); }) {
        if (pthread_attr_getguardsize(src, &guardSz) == 0) pthread_attr_setguardsize(dst, guardSz);
    }
}

}  // namespace

extern "C" {

// For anyone else that must not race fopen / fclose (newlib's FILE table)
void melee_stdio_lock_acquire(void) { (void) Lock(); }
void melee_stdio_lock_release(void) { Unlock(); }
int melee_stdio_guard_bad_seeks(void) { return __atomic_load_n(&sBadSeeks, __ATOMIC_RELAXED); }
int melee_stdio_guard_lock_timeouts(void) { return __atomic_load_n(&sLockTimeouts, __ATOMIC_RELAXED); }

void __wrap___sfp_lock_acquire(void) { (void) Lock(); }
void __wrap___sfp_lock_release(void) { Unlock(); }

FILE* __real___sfp(struct _reent* r);
FILE* __wrap___sfp(struct _reent* r) {
    Hold hold;
    if (!hold.held) {
        if (r) r->_errno = EBUSY;
        errno = EBUSY;
        return nullptr;
    }
    ArenaBypassGuard bypass;
    return __real___sfp(r);
}

off_t __real__lseek_r(struct _reent* reent, int fd, off_t offset, int whence);
off_t __wrap__lseek_r(struct _reent* reent, int fd, off_t offset, int whence) {
    void* descriptor = (fd >= 0) ? __vita_fd_grab(fd) : nullptr;
    if (!descriptor) {
        if (__atomic_fetch_add(&sBadSeeks, 1, __ATOMIC_RELAXED) < 3) sceClibPrintf("[stdio] seek on file handle %d, which is not open: refused (EBADF)\n", fd);
        if (reent) reent->_errno = EBADF;
        else errno = EBADF;
        return static_cast<off_t>(-1);
    }
    // VitaSDK's newlib _lseek_r reads the SceUID at offset 0 of the record and the descriptor type at offset 4.  One grabbed reference is kept
    // across sceIoLseek32, so a close / reopen of the same number on another thread cannot slip in between a drop and a second grab.
    static_assert(sizeof(SceUID) == 4 && sizeof(off_t) == sizeof(long), "newlib descriptor layout");
    const unsigned char* raw = static_cast<const unsigned char*>(descriptor);
    SceUID uid;
    memcpy(&uid, raw, sizeof(uid));
    const bool file = raw[4] == 0;
    const long result = file ? sceIoLseek32(uid, offset, whence) : -1;
    __vita_fd_drop(descriptor);
    if (result >= 0) return static_cast<off_t>(result);
    const int code = file ? __vita_sce_errno_to_errno(static_cast<int>(result), 0) : EBADF;
    if (reent) reent->_errno = code ? code : EBADF;
    else errno = code ? code : EBADF;
    return static_cast<off_t>(-1);
}

FILE* __real_fopen(const char* path, const char* mode);
FILE* __wrap_fopen(const char* path, const char* mode) {
    Hold hold;
    if (!hold.held) {
        errno = EBUSY;
        return nullptr;
    }
    ArenaBypassGuard bypass;
    return __real_fopen(path, mode);
}

FILE* __real_freopen(const char* path, const char* mode, FILE* stream);
FILE* __wrap_freopen(const char* path, const char* mode, FILE* stream) {
    Hold hold;
    if (!hold.held) {
        errno = EBUSY;
        return nullptr;
    }
    ArenaBypassGuard bypass;
    return __real_freopen(path, mode, stream);
}

FILE* __real_fdopen(int fd, const char* mode);
FILE* __wrap_fdopen(int fd, const char* mode) {
    Hold hold;
    if (!hold.held) {
        errno = EBUSY;
        return nullptr;
    }
    ArenaBypassGuard bypass;
    return __real_fdopen(fd, mode);
}

FILE* __real_tmpfile(void);
FILE* __wrap_tmpfile(void) {
    Hold hold;
    if (!hold.held) {
        errno = EBUSY;
        return nullptr;
    }
    ArenaBypassGuard bypass;
    return __real_tmpfile();
}

int __real_fclose(FILE* stream);
int __wrap_fclose(FILE* stream) {
    Hold hold;
    if (!hold.held) {
        errno = EBUSY;
        return EOF;
    }
    ArenaBypassGuard bypass;
    return __real_fclose(stream);
}

int __real_remove(const char* path);
int __wrap_remove(const char* path) {
    if (__real_remove(path) == 0) return 0;
    const int saved = errno;
    struct stat st{};
    if (path && stat(path, &st) == 0 && S_ISDIR(st.st_mode)) {
        if (rmdir(path) == 0) return 0;
        errno = EISDIR;
        return -1;
    }
    errno = saved;
    return -1;
}

// VitaSDK's pthread library waits for a semaphore "cancellably" by polling every 500 us.
// Replace it with a direct blocking sceKernelWaitSema (0 = OK, 2 = failure, 3 = timeout).
int __wrap_pte_osSemaphoreCancellablePend(SceUID semaphore, unsigned int* timeoutMs) {
    int result;
    if (timeoutMs) {
        unsigned int remMs = *timeoutMs;
        for (;;) {
            const unsigned int chunkMs = remMs > 4000000u ? 4000000u : remMs;
            SceUInt us = chunkMs * 1000u;
            result = sceKernelWaitSema(semaphore, 1, &us);
            if (result != static_cast<int>(0x80028005) || remMs <= 4000000u) break;
            remMs -= chunkMs;
        }
    } else {
        result = sceKernelWaitSema(semaphore, 1, nullptr);
    }
    if (result >= 0) return 0;
    return result == static_cast<int>(0x80028005) ? 3 : 2;  // SCE_KERNEL_ERROR_WAIT_TIMEOUT
}

int __real_pthread_create(pthread_t* thread, const pthread_attr_t* attr,
                          void* (*start_routine)(void*), void* arg);
int __wrap_pthread_create(pthread_t* thread, const pthread_attr_t* attr,
                          void* (*start_routine)(void*), void* arg) {
    // Enforce >= 128 KiB pthread stack floor (1 MiB default when attr == nullptr) without altering FPSCR.FZ.
    bool needOverride = (attr == nullptr);
    size_t targetStack = (attr == nullptr) ? kDefaultPthreadStackBytes : kMinPthreadStackBytes;
    size_t stackSz = 0u;
    if (attr != nullptr) {
        void* customAddr = nullptr;
        bool hasCustomStack = false;
        if constexpr (requires { pthread_attr_getstack(attr, &customAddr, &stackSz); }) {
            if (pthread_attr_getstack(attr, &customAddr, &stackSz) == 0 && customAddr != nullptr) {
                hasCustomStack = true;
            }
        }
        if (!hasCustomStack) {
            if (pthread_attr_getstacksize(attr, &stackSz) != 0 || stackSz < kMinPthreadStackBytes) {
                needOverride = true;
            }
        }
    }
    int rc = 0;
    size_t logStack = targetStack;
    if (!needOverride) {
        if (stackSz != 0u) logStack = stackSz;
        rc = __real_pthread_create(thread, attr, start_routine, arg);
    } else {
        pthread_attr_t localAttr;
        if (pthread_attr_init(&localAttr) != 0) {
            if (attr != nullptr && pthread_attr_getstacksize(attr, &stackSz) == 0 && stackSz != 0u) {
                logStack = stackSz;
            }
            rc = __real_pthread_create(thread, attr, start_routine, arg);
        } else {
            if (attr != nullptr) {
                CopyPthreadAttr(attr, &localAttr);
            }
            pthread_attr_setstacksize(&localAttr, targetStack);
            rc = __real_pthread_create(thread, &localAttr, start_routine, arg);
            pthread_attr_destroy(&localAttr);
        }
    }
    if (rc != 0) {
        SceKernelFreeMemorySizeInfo fm{};
        fm.size = sizeof(fm);
        const int krc = sceKernelGetFreeMemorySize(&fm);
        const unsigned userKib = krc >= 0 ? static_cast<unsigned>(fm.size_user >> 10) : 0u;
        const unsigned cdramKib = krc >= 0 ? static_cast<unsigned>(fm.size_cdram >> 10) : 0u;
        if (melee_vita_log_err) {
            melee_vita_log_err("[pthread] create failed r=%d stack=%u kfree(rc=%d u=%uKiB c=%uKiB)",
                               rc, static_cast<unsigned>(logStack), krc, userKib, cdramKib);
        } else {
            sceClibPrintf("[pthread] create failed r=%d stack=%u kfree(rc=%d u=%uKiB c=%uKiB)\n",
                          rc, static_cast<unsigned>(logStack), krc, userKib, cdramKib);
        }
    }
    return rc;
}

}  // extern "C"
