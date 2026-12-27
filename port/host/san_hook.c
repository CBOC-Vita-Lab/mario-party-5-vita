/* SPDX-License-Identifier: GPL-3.0-or-later
 * MP5_SANITIZE host build: the reports of AddressSanitizer's instrumentation.  The library's own handler ends the process after 25 different places;
 * this one names every place once and goes on for ever.  (Reports from inside memcpy and the like still come from the library.) */
#include <stdio.h>
#include <stdint.h>

extern void __sanitizer_print_stack_trace(void);

static void report(uintptr_t addr, unsigned size, int write, void *pc)
{
    static void *seen[4096];
    static int num;
    unsigned h = ((uintptr_t)pc >> 1) & 4095u;
    int8_t sh;
    while (seen[h]) {
        if (seen[h] == pc) return;
        h = (h + 1) & 4095u;
    }
    if (num > 4000) return;
    num++;
    seen[h] = pc;
    if (addr < 4096) {
        fprintf(stderr, "==0==ERROR: AddressSanitizer: near-null\n");
    } else {
        sh = *(int8_t *)((addr >> 3) + 0x20000000u);
        if (sh >= 0) sh = *(int8_t *)(((addr + size - 1) >> 3) + 0x20000000u);
        if (sh >= 0) sh = *(int8_t *)(((addr + 7) >> 3) + 0x20000000u);
        fprintf(stderr, "==0==ERROR: AddressSanitizer: %s\n", (uint8_t)sh == 0xf7 ? "game-heap" : (uint8_t)sh == 0xf9 ? "global-overflow" : (uint8_t)sh == 0xfd ? "use-after-free"
            : (uint8_t)sh == 0xfa ? "heap-overflow" : (uint8_t)(sh & 0xf8) == 0xf0 ? "stack" : (uint8_t)sh == 0xf8 ? "stack-out-of-scope" : "bad-address");
    }
    fprintf(stderr, "%s of size %u at 0x%08x\n", write ? "WRITE" : "READ", size, (unsigned)addr);
    __sanitizer_print_stack_trace();
}

#define ONE(n) \
    void __asan_report_load##n##_noabort(void *a) { report((uintptr_t)a, n, 0, __builtin_return_address(0)); } \
    void __asan_report_store##n##_noabort(void *a) { report((uintptr_t)a, n, 1, __builtin_return_address(0)); }
ONE(1) ONE(2) ONE(4) ONE(8) ONE(16)
void __asan_report_load_n_noabort(void *a, unsigned n) { report((uintptr_t)a, n, 0, __builtin_return_address(0)); }
void __asan_report_store_n_noabort(void *a, unsigned n) { report((uintptr_t)a, n, 1, __builtin_return_address(0)); }
