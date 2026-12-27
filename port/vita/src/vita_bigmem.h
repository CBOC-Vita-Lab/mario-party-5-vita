/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The game's large fixed blocks (MEM1 48 MiB, ARAM 16 MiB) as their own kernel memory blocks, outside newlib's heap. */
#ifndef MP5_VITA_BIGMEM_H
#define MP5_VITA_BIGMEM_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Zero-filled, 4 KiB aligned, never freed by the callers.  MP5_BIG_BLOCKS=0 (config.txt) or a refused kernel block: from the newlib heap.  NULL = no memory. */
void* mp5_big_alloc(const char* name, size_t len);
int mp5_big_blocks_on(void);
/* stacks of the game's processes (libco/arm.c): from system memory in blocks of 16, else from the newlib heap */
void* mp5_stack_take(size_t size);
void mp5_stack_give(void* p);
void mp5_stack_numbers(unsigned* stacks, unsigned* kib);
#ifdef __cplusplus
}
#endif
#endif
