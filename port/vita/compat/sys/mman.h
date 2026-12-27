/* Vita has no mmap: the host runtime (runtime/os_host.c) only uses it for one anonymous read/write block, MEM1.  A kernel memory block of its own
 * (vita_bigmem.h), outside newlib's heap; zero filled as an anonymous mapping is.  Added to the include path of the Vita build only. */
#ifndef MP5_VITA_COMPAT_SYS_MMAN_H
#define MP5_VITA_COMPAT_SYS_MMAN_H
#include <stddef.h>
#include <sys/types.h>
#include "../../src/vita_bigmem.h"
#define PROT_NONE 0
#define PROT_READ 1
#define PROT_WRITE 2
#define MAP_PRIVATE 2
#define MAP_ANONYMOUS 0x20
#define MAP_FAILED ((void *)-1)
static inline void *mmap(void *addr, size_t len, int prot, int flags, int fd, off_t off) {
    void *p;
    (void)addr; (void)prot; (void)flags; (void)fd; (void)off;
    p = mp5_big_alloc("mp5_mem1", len);
    return p ? p : MAP_FAILED;
}
#endif
