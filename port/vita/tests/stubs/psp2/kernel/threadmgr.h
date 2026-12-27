#pragma once
/* Host stubs.  The disc tests run on one thread: the light mutexes do nothing. */
typedef struct { int unused; } SceKernelLwMutexWork;
int sceKernelDelayThread(unsigned usec);
static inline int sceKernelCreateLwMutex(SceKernelLwMutexWork* m, const char* name, unsigned attr, int init, const void* opt) { (void) m; (void) name; (void) attr; (void) init; (void) opt; return 0; }
static inline int sceKernelDeleteLwMutex(SceKernelLwMutexWork* m) { (void) m; return 0; }
static inline int sceKernelLockLwMutex(SceKernelLwMutexWork* m, int n, unsigned* tmo) { (void) m; (void) n; (void) tmo; return 0; }
static inline int sceKernelUnlockLwMutex(SceKernelLwMutexWork* m, int n) { (void) m; (void) n; return 0; }
