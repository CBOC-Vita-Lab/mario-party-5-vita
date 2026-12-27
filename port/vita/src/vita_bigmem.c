/* SPDX-License-Identifier: GPL-3.0-or-later */
/* See vita_bigmem.h.  Measured reason: with MEM1 and ARAM inside the 144 MiB newlib heap, a minigame left 1.1 MiB of it free while the system had
 * 136 MiB of user memory unused; the next operator new threw std::bad_alloc through code built without exceptions (std::terminate). */
#include "vita_bigmem.h"
#include "vita_log.h"
#include "vita_options.h"

#include <psp2/kernel/sysmem.h>

#include <malloc.h>
#include <stdlib.h>
#include <string.h>

int mp5_big_blocks_on(void)
{
    static int s_on = -1;
    if (s_on < 0) s_on = melee_cfg_int("MP5_BIG_BLOCKS", 1) > 0;
    return s_on;
}

void* mp5_big_alloc(const char* name, size_t len)
{
    void* p = NULL;
    if (mp5_big_blocks_on()) {
        const SceSize size = (SceSize) ((len + 0xFFFu) & ~(size_t) 0xFFFu);
        const SceUID uid = sceKernelAllocMemBlock(name, SCE_KERNEL_MEMBLOCK_TYPE_USER_RW, size, NULL);
        if (uid >= 0 && sceKernelGetMemBlockBase(uid, &p) >= 0 && p) {
            memset(p, 0, len);
            melee_vita_log_boot("[mem] %s: %u KiB in its own memory block at %p", name, (unsigned) (size >> 10), p);
            return p;
        }
        if (uid >= 0) sceKernelFreeMemBlock(uid);
        melee_vita_log_boot("[mem] %s: no memory block (0x%08X): from the C heap", name, (unsigned) uid);
    }
    p = memalign(4096, len);
    if (p) memset(p, 0, len);
    return p;
}

/* ---- coroutine stacks (every game process has one of 256 KiB) ------------------------------------------------------------------------------------------
 * Measured in m518: 144 floor tiles with a process each, 36 MiB of stacks in the newlib heap, "out of memory" while 64 MiB of system memory lay unused.
 * They live in kernel blocks of 16 stacks now, taken when needed; one empty block is kept, further ones go back.  Neighbours are 0x500 bytes more than
 * 256 KiB apart, so that the used ends of many stacks do not share the same cache sets.  Game thread only, like the processes themselves.
 * MP5_STACK_BLOCKS=0, a larger stack, or less than STACK_KEEP of system memory left: the newlib heap as before. */
#define STACK_SIZE 0x40000u
#define STACK_STRIDE 0x40500u
#define STACK_NUM 16u
#define STACK_BLOCK ((STACK_STRIDE * STACK_NUM + 0xFFFu) & ~0xFFFu)
#define STACK_BLOCKS 16
#define STACK_KEEP (16u << 20)

static struct { SceUID uid; unsigned char* base; unsigned used; } s_stk[STACK_BLOCKS];   /* used: one bit a stack */

void* mp5_stack_take(size_t size)
{
    static int s_on = -1, s_told;
    int i, k, hole = -1;
    if (s_on < 0) s_on = melee_cfg_int("MP5_STACK_BLOCKS", 1) > 0;
    if (!s_on || size > STACK_SIZE) return malloc(size);
    for (i = 0; i < STACK_BLOCKS; i++) {
        if (!s_stk[i].base) {
            if (hole < 0) hole = i;
        } else if (s_stk[i].used != (1u << STACK_NUM) - 1u) {
            k = __builtin_ctz(~s_stk[i].used);
            s_stk[i].used |= 1u << k;
            return s_stk[i].base + STACK_STRIDE * (unsigned) k;
        }
    }
    if (hole >= 0) {
        SceKernelFreeMemorySizeInfo f;
        memset(&f, 0, sizeof f);
        f.size = sizeof f;
        if (sceKernelGetFreeMemorySize(&f) >= 0 && (unsigned) f.size_user >= STACK_KEEP + STACK_BLOCK) {
            void* p = NULL;
            const SceUID uid = sceKernelAllocMemBlock("mp5_stacks", SCE_KERNEL_MEMBLOCK_TYPE_USER_RW, STACK_BLOCK, NULL);
            if (uid >= 0 && sceKernelGetMemBlockBase(uid, &p) >= 0 && p) {
                s_stk[hole].uid = uid;
                s_stk[hole].base = p;
                s_stk[hole].used = 1u;
                return p;
            }
            if (uid >= 0) sceKernelFreeMemBlock(uid);
        }
    }
    if (!s_told) {
        s_told = 1;
        melee_vita_log_err("[mem] process stacks: no more system memory for them, from the C heap");
    }
    return malloc(size);
}

void mp5_stack_give(void* p)
{
    int i, j;
    for (i = 0; i < STACK_BLOCKS; i++) {
        if (s_stk[i].base && (unsigned char*) p >= s_stk[i].base && (unsigned char*) p < s_stk[i].base + STACK_BLOCK) {
            s_stk[i].used &= ~(1u << ((unsigned) ((unsigned char*) p - s_stk[i].base) / STACK_STRIDE));
            if (s_stk[i].used) return;
            for (j = 0; j < STACK_BLOCKS; j++) {
                if (j != i && s_stk[j].base && !s_stk[j].used) {   /* one empty block is enough */
                    sceKernelFreeMemBlock(s_stk[i].uid);
                    memset(&s_stk[i], 0, sizeof s_stk[i]);
                    return;
                }
            }
            return;
        }
    }
    free(p);
}

/* how many stacks are in use there, and the system memory they hold (the [mem] line) */
void mp5_stack_numbers(unsigned* stacks, unsigned* kib)
{
    int i;
    *stacks = *kib = 0;
    for (i = 0; i < STACK_BLOCKS; i++) {
        if (s_stk[i].base) {
            *stacks += (unsigned) __builtin_popcount(s_stk[i].used);
            *kib += STACK_BLOCK >> 10;
        }
    }
}
