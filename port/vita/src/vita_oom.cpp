// SPDX-License-Identifier: GPL-3.0-or-later
// See vita_oom.h.  The C++ parts of the port are built with -fno-exceptions: a std::bad_alloc from operator new cannot be caught anywhere and ends in
// std::terminate.  libstdc++ calls the new handler instead of throwing while one is installed, so this handler either frees memory or never returns.
#include "vita_oom.h"

#include "vita_bigmem.h"
#include "vita_disc_cache.h"
#include "vita_log.h"
#include "ui/ui.h"
#include "ui/boot.h"

#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>

#include <malloc.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

extern "C" unsigned int _newlib_heap_size_user;
extern "C" unsigned int _get_vita_heap_size(void);

namespace {

constexpr size_t kSoftReserve = 4u << 20;    // given back at the first failure; the game goes on
constexpr size_t kScreenReserve = 4u << 20;  // only for the error screen (its picture buffers, the log, a saved report)

void* g_soft = nullptr;
void* g_screen = nullptr;
int g_fatal = 0;
unsigned g_minFreeKib = ~0u;

void Numbers(char* out, unsigned size) {
    unsigned used = 0, freeKib = 0;
    mp5_heap_numbers(&used, &freeKib);
    SceKernelFreeMemorySizeInfo f;
    std::memset(&f, 0, sizeof f);
    f.size = sizeof f;
    sceKernelGetFreeMemorySize(&f);
    std::snprintf(out, size, "heap %u MiB used, %u KiB free; system %u MiB free", used >> 10, freeKib, static_cast<unsigned>(f.size_user >> 20));
}

[[noreturn]] void Fatal() {
    if (__atomic_exchange_n(&g_fatal, 1, __ATOMIC_ACQ_REL)) {   // another thread is already showing the screen
        for (;;) sceKernelDelayThread(1000 * 1000);
    }
    std::free(__atomic_exchange_n(&g_screen, nullptr, __ATOMIC_ACQ_REL));
    char line[128];
    Numbers(line, sizeof line);
    melee_vita_log_err("FATAL: out of memory (%s)", line);
    melee_vita_log_flush();
    (void) mp5_ui_error(BUI_ERR_OUT_OF_MEMORY, line, 0);
    melee_vita_log_stop();
    sceKernelExitProcess(-1);
    for (;;) sceKernelDelayThread(1000 * 1000);
}

void NewHandler() {
    if (mp5_oom_relief(0)) return;   // operator new tries again
    Fatal();
}

}  // namespace

extern "C" {

void mp5_heap_numbers(unsigned* used_kib, unsigned* free_kib) {
    const struct mallinfo mi = mallinfo();
    unsigned total = _get_vita_heap_size();
    if (total == 0u) total = _newlib_heap_size_user;
    const unsigned used = static_cast<unsigned>(mi.uordblks);
    if (used_kib) *used_kib = used >> 10;
    if (free_kib) *free_kib = (total > used ? total - used : 0u) >> 10;
}

void mp5_oom_init(void) {
    if (g_soft || g_screen) return;
    g_soft = std::malloc(kSoftReserve);
    g_screen = std::malloc(kScreenReserve);
    std::set_new_handler(NewHandler);
}

int mp5_oom_relief(size_t want) {
    const unsigned long long cache = mp5_disc_cache_trim();
    void* soft = __atomic_exchange_n(&g_soft, nullptr, __ATOMIC_ACQ_REL);
    std::free(soft);
    if (cache == 0u && !soft) return 0;
    melee_vita_log_err("[mem] C heap full (request %u bytes): gave back %u KiB of disc cache%s", static_cast<unsigned>(want),
                       static_cast<unsigned>(cache >> 10), soft ? " and the reserve" : "");
    return 1;
}

void mp5_mem_tick(long long frame, const char* scene, int force) {
    if (!force && frame % 60 != 0) return;
    unsigned used = 0, freeKib = 0;
    mp5_heap_numbers(&used, &freeKib);
    const bool low = g_minFreeKib == ~0u || freeKib + 4096u < g_minFreeKib;   // a new low by 4 MiB
    if (freeKib < g_minFreeKib) g_minFreeKib = freeKib;
    if (!force && !low && frame % 1800 != 0) return;
    Mp5DiscCacheStats st;
    mp5_disc_cache_stats(&st);
    char line[128];
    Numbers(line, sizeof line);
    unsigned stacks = 0, stackKib = 0;
    mp5_stack_numbers(&stacks, &stackKib);
    melee_vita_log_boot("[mem] frame %lld %s: %s; lowest heap free %u KiB; disc cache %u of %u KiB; %u process stacks in %u KiB of system memory", frame,
                        scene ? scene : "?", line, g_minFreeKib, static_cast<unsigned>(st.used >> 10), static_cast<unsigned>(st.budget >> 10), stacks, stackKib);
}

}  // extern "C"
