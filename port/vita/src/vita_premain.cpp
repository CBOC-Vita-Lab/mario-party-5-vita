// SPDX-License-Identifier: GPL-3.0-or-later
// Pre-main breadcrumb (TEST builds only; compiled out when MELEE_VITA_RELEASE is set).
//
// main() opens log.txt as its first line, so a start that dies before main (a failed load, newlib's heap allocation failing and the first operator new
// then throwing, a static constructor that crashes) leaves NO log at all and nothing says where it stopped.  This file adds two things, using only raw
// Sce calls (no stdio, no malloc, no newlib state), so they work even when the C library's heap is empty:
//   1. a constructor with priority 101: it runs before every other constructor (pthread_setup, the vgx/net globals, ...) and writes
//      ux0:data/mp5/premain.txt with the heap numbers of this start (the 176 MiB request, what newlib really got, free user/CDRAM/phycont memory).
//      premain.txt present + no log.txt: the process loaded and the C library started, and it died in a later constructor / the first malloc.
//      premain.txt missing: the module never got that far (load / import / relocation / memory budget / SELF flags: see the crash dump).
//   2. a std::terminate handler that appends one line (the uncaught-exception / bad_alloc / abort path of a failed constructor) and then aborts as before,
//      so the crash dump is still written (a handler that exits would hide it; main() installs no handler for the same reason).
// Remove the file from MP5_VITA_CXX_SRCS (port/cmake/vita.cmake) when the start-up is proven on a console; it is harmless in the meantime (one small file).
#if defined(__vita__) && !defined(MELEE_VITA_RELEASE)
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>

#include <cstdlib>
#include <exception>

extern "C" {
extern unsigned int _newlib_heap_size_user;
unsigned int _get_vita_heap_size(void);   // newlib (vitasdk): the size of the heap block it really got, 0 when sceKernelAllocMemBlock failed
}

namespace {

struct Line {
    char b[200];
    unsigned n = 0;
    const char* z() { b[n] = 0; return b; }
    void s(const char* t) { while (*t && n + 1 < sizeof b) b[n++] = *t++; }
    void u(unsigned long long v) {
        char t[24];
        unsigned k = 0;
        do { t[k++] = static_cast<char>('0' + v % 10); v /= 10; } while (v && k < sizeof t);
        while (k && n + 1 < sizeof b) b[n++] = t[--k];
    }
    void i(int v) {   // an Sce result code: 0x%08X
        static const char hex[] = "0123456789abcdef";
        s("0x");
        for (int sh = 28; sh >= 0; sh -= 4) if (n + 1 < sizeof b) b[n++] = hex[(static_cast<unsigned>(v) >> sh) & 15u];
    }
    void mib(unsigned bytes) { u(bytes / (1024u * 1024u)); s(" MiB"); }
};

void WriteLine(const Line& l, bool truncate) {
    sceIoMkdir("ux0:data/mp5", 0777);
    const int flags = SCE_O_WRONLY | SCE_O_CREAT | (truncate ? SCE_O_TRUNC : SCE_O_APPEND);
    const SceUID fd = sceIoOpen("ux0:data/mp5/premain.txt", flags, 0777);
    if (fd < 0) return;
    sceIoWrite(fd, l.b, l.n);
    sceIoWrite(fd, "\n", 1);
    sceIoClose(fd);
}

void MemNumbers(Line& l) {
    SceKernelFreeMemorySizeInfo f;
    f.size = sizeof f;
    f.size_user = f.size_cdram = f.size_phycont = -1;
    const int rc = sceKernelGetFreeMemorySize(&f);
    l.s(" free_user="); if (rc >= 0) l.mib(static_cast<unsigned>(f.size_user)); else { l.s("rc="); l.i(rc); }
    l.s(" free_cdram="); if (rc >= 0) l.mib(static_cast<unsigned>(f.size_cdram)); else l.s("?");
    l.s(" free_phycont="); if (rc >= 0) l.mib(static_cast<unsigned>(f.size_phycont)); else l.s("?");
}

volatile int g_inTerminate;

void TerminateNote() {
    if (__atomic_exchange_n(&g_inTerminate, 1, __ATOMIC_ACQ_REL) == 0) {
        Line l;
        l.s("premain: std::terminate called (uncaught exception / bad_alloc / abort) at ");
        l.u(sceKernelGetProcessTimeWide() / 1000u);
        l.s(" ms, heap=");
        l.mib(_get_vita_heap_size());
        MemNumbers(l);
        WriteLine(l, false);
        sceClibPrintf("%s\n", l.z());
    }
    std::abort();
}

__attribute__((constructor(101))) void PremainCrumb() {
    Line l;
    l.s("premain: constructors starting at ");
    l.u(sceKernelGetProcessTimeWide() / 1000u);
    l.s(" ms; newlib heap asked ");
    l.mib(_newlib_heap_size_user);
    l.s(", got ");
    l.mib(_get_vita_heap_size());
    if (_get_vita_heap_size() == 0u) l.s(" (ALLOCATION FAILED: the first malloc / operator new will fail)");
    MemNumbers(l);
    WriteLine(l, true);
    sceClibPrintf("%s\n", l.z());
    std::set_terminate(TerminateNote);
}

}  // namespace
#endif
