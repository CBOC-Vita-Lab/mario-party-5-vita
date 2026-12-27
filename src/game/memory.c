#include "game/memory.h"
#include "dolphin/os.h"
#ifdef TARGET_PC
#include "port/game_main.h"
#include "port/test_env.h"
#include <stdlib.h>
#include <string.h>
#endif

#ifdef TARGET_PC
// The port targets 32-bit pointers only (PS Vita, x86 -m32): the block header (32 bytes) and the (u32) address
// arithmetic below rely on it. Party Board's 64-bit variant (64-byte header, uintptr_t fields) is not carried over.
typedef char port_assert_32bit_pointers[(sizeof(void *) == 4) ? 1 : -1];
#endif

#define DATA_GET_BLOCK(ptr) ((MEMORY_BLOCK *)(((char *)(ptr))-32))
#define BLOCK_GET_DATA(block) (((char *)(block))+32)

#define MEM_ALLOC_SIZE(size) (((size)+63) & 0xFFFFFFE0)

typedef struct MemoryBlock_s MEMORY_BLOCK;

#if defined(TARGET_PC) && defined(MP5_SANITIZE)
/* Host build with AddressSanitizer: a block's header and slack are red zones, free memory is poisoned.  The allocator itself reads the headers unchecked. */
#include <sanitizer/asan_interface.h>
#define SAN_RAW __attribute__((no_sanitize("address")))
#define SAN_HEAP(p, n) ASAN_POISON_MEMORY_REGION(p, n)
#define SAN_ALLOC(p, n) ASAN_UNPOISON_MEMORY_REGION(p, n)
#define SAN_FREE(p, n) ASAN_POISON_MEMORY_REGION(p, n)
#else
#define SAN_RAW
#define SAN_HEAP(p, n)
#define SAN_ALLOC(p, n)
#define SAN_FREE(p, n)
#endif

struct MemoryBlock_s {
    s32 size;
    u8 magic;
    u8 flag;
    MEMORY_BLOCK *prev;
    MEMORY_BLOCK *next;
    u32 num;
    u32 retAddr;
};

static void *HuMemMemoryAlloc2(void *heap, s32 size, u32 num, u32 retAddr);
static void *HuMemTailMemoryAlloc2(void *heap, s32 size, u32 num, u32 retAddr);

#ifdef TARGET_PC
/* MP5_DEFER_FREE (default 1; 0: as before).  A free has to wait until the renderer's front end has read the last picture (it may
 * still read the block).  Between the end of one picture's submission and the end of Hu3DExec (main.c, only with the late settle on):
 *  - a block allocated in that window was never seen by the last picture: it is freed at once, with no wait;
 *  - any other block is queued and really freed, in call order, when the window closes (by then the front end has passed).
 * A queued block keeps flag 1 and gets another magic, so nothing hands it out, frees it twice or counts it by number.
 * What is done when depends only on the game's own calls, never on how far the front end is: net-play consoles keep equal heaps.
 * MP5_DEFER_CHECK=1 (test): fill a queued block with 0xDB as it is really freed. */
#define MEM_DEFER_MAGIC 166
#define MEM_DEFER_MAX 512
#define MEM_NEW_MAX 256

/* Blocks up to this size are handed out cleared.  Five minigames (m511, m528, m531, m533, m536) read fields of their objects that nothing sets: models then stood
 * somewhere else depending on what the memory held before, and two consoles of a network game could go apart.  Larger blocks are files and pictures, which are
 * written in full (all 77 minigames: every model in the same place whatever these held). */
#define MEM_CLEAR_MAX 32768

static struct {
    void *ptr;
    u32 retAddr;
} s_memDefer[MEM_DEFER_MAX];
static MEMORY_BLOCK *s_memNew[MEM_NEW_MAX];
static s32 s_memDeferNum, s_memNewNum;
static int s_memWindow, s_memDeferOn = -1, s_memDeferCheck;
u32 HuMemDeferStats[4]; /* queued, freed at once (new block), flushes for room in the queue, flushes for heap room */

static void mem_free_real(void *ptr, u32 retAddr, int isNew);

SAN_RAW void HuMemDeferFlush(void)
{
    s32 i;
    for(i = 0; i < s_memDeferNum; i++) {
        DATA_GET_BLOCK(s_memDefer[i].ptr)->magic = 165;
        mem_free_real(s_memDefer[i].ptr, s_memDefer[i].retAddr, 0);
    }
    s_memDeferNum = 0;
}

SAN_RAW void HuMemDeferOpen(void)
{
    if(s_memDeferOn < 0) {
        const char *e = MP5_TEST_ENV("MP5_DEFER_FREE");
        const char *c = MP5_TEST_ENV("MP5_DEFER_CHECK");
        s_memDeferOn = (!e || atoi(e) != 0) ? 1 : 0;
        s_memDeferCheck = c && atoi(c) != 0;
    }
    if(s_memDeferOn && !s_memWindow) {
        s_memWindow = 1;
        s_memNewNum = 0;
    }
}

SAN_RAW void HuMemDeferClose(void)
{
    HuMemDeferFlush();
    s_memWindow = 0;
    s_memNewNum = 0;
}

SAN_RAW static void *mem_note_new(MEMORY_BLOCK *block, s32 size)
{
    SAN_ALLOC(BLOCK_GET_DATA(block), size);
    if(s_memWindow && s_memNewNum < MEM_NEW_MAX) { /* full: the block counts as old */
        s_memNew[s_memNewNum++] = block;
    }
    return BLOCK_GET_DATA(block);
}

/* 1 = the free is taken care of */
SAN_RAW static int mem_defer_free(MEMORY_BLOCK *block, void *ptr, u32 retAddr)
{
    s32 i;
    if(!s_memWindow) {
        return 0;
    }
    for(i = s_memNewNum - 1; i >= 0; i--) {
        if(s_memNew[i] == block) {
            const u8 *lo = (const u8 *)block, *hi = lo + block->size;
            s32 j;
            s_memNew[i] = s_memNew[--s_memNewNum];
            /* a queued block inside this one (a heap in a new block, table overflow) has to go first */
            for(j = 0; j < s_memDeferNum; j++) {
                if((const u8 *)s_memDefer[j].ptr > lo && (const u8 *)s_memDefer[j].ptr < hi) {
                    HuMemDeferFlush();
                    break;
                }
            }
            HuMemDeferStats[1]++;
            mem_free_real(ptr, retAddr, 1);
            return 1;
        }
    }
    if(s_memDeferNum == MEM_DEFER_MAX) {
        HuMemDeferStats[2]++;
        HuMemDeferFlush();
    }
    block->magic = MEM_DEFER_MAGIC;
    block->num = 0xDEFE00FE;
    s_memDefer[s_memDeferNum].ptr = ptr;
    s_memDefer[s_memDeferNum].retAddr = retAddr;
    s_memDeferNum++;
    HuMemDeferStats[0]++;
    return 1;
}
#endif

#ifdef TARGET_PC
#define MEM_HINT_SLOTS 32
typedef struct {
    void *heap;
    u8 *heapEnd;
    MEMORY_BLOCK *firstFree;
} MEM_FREE_HINT;

static MEM_FREE_HINT s_memHints[MEM_HINT_SLOTS];
static u32 s_memHintEvict = 5;

SAN_RAW static MEM_FREE_HINT *mem_hint_find(void *heap)
{
    int i;
    for(i = 0; i < MEM_HINT_SLOTS; i++) {
        if(s_memHints[i].heap == heap) {
            return &s_memHints[i];
        }
    }
    return NULL;
}

SAN_RAW static void mem_hint_init(void *heap, s32 size)
{
    int i;
    int freeIdx = -1;
    u8 *start = (u8 *)heap;
    u8 *end = start + size;
    for(i = 0; i < MEM_HINT_SLOTS; i++) {
        if(s_memHints[i].heap != NULL) {
            if(s_memHints[i].heap == heap ||
               ((u8 *)s_memHints[i].heap >= start && (u8 *)s_memHints[i].heap < end)) {
                s_memHints[i].heap = NULL;
                s_memHints[i].heapEnd = NULL;
                s_memHints[i].firstFree = NULL;
            }
        }
        if(s_memHints[i].heap == NULL && freeIdx < 0) {
            freeIdx = i;
        }
    }
    if(freeIdx < 0) {
        freeIdx = (int)s_memHintEvict;
        if(++s_memHintEvict >= MEM_HINT_SLOTS) {
            s_memHintEvict = 5;
        }
    }
    s_memHints[freeIdx].heap = heap;
    s_memHints[freeIdx].heapEnd = end;
    s_memHints[freeIdx].firstFree = (MEMORY_BLOCK *)heap;
}
#endif

SAN_RAW void *HuMemHeapInit(void *heap, s32 size)
{
    MEMORY_BLOCK *block = heap;
#ifdef TARGET_PC
    HuMemDeferFlush();
    s_memNewNum = 0;
#endif
    block->size = size;
    block->magic = 205;
    block->flag = 0;
    block->prev = block;
    block->next = block;
    block->num = -256;
    block->retAddr = 0xCDCDCDCD;
#ifdef TARGET_PC
    mem_hint_init(heap, size);
    SAN_HEAP(heap, size);
#endif
    return block;
}

SAN_RAW void *HuMemMemoryAllocNum(void *heap, s32 size, u32 num, u32 retAddr)
{
    return HuMemMemoryAlloc2(heap, size, num, retAddr);
}

SAN_RAW void *HuMemMemoryAlloc(void *heap, s32 size, u32 retAddr)
{
    return HuMemMemoryAlloc2(heap, size, -256, retAddr);
}

SAN_RAW static void *HuMemMemoryAlloc2(void *heap, s32 size, u32 num, u32 retAddr)
{
    s32 blockSize = MEM_ALLOC_SIZE(size);
#ifdef TARGET_PC
    MEM_FREE_HINT *hint;
    MEMORY_BLOCK *start;
    MEMORY_BLOCK *block;
retry:
    hint = mem_hint_find(heap);
    start = (MEMORY_BLOCK *)heap;
    if(hint != NULL && hint->firstFree != NULL) {
        while(hint->firstFree->flag && hint->firstFree->next != heap) {
            hint->firstFree = hint->firstFree->next;
        }
        if(!hint->firstFree->flag) {
            start = hint->firstFree;
        } else {
            hint->firstFree = NULL;
        }
    }
    block = start;
    do {
        if(!block->flag && block->size >= blockSize) {
            MEMORY_BLOCK *nextFree = NULL;
            if(block->size-blockSize > 32u) {
                MEMORY_BLOCK *new_block = (MEMORY_BLOCK *)(((u32)block)+blockSize);
                new_block->size = block->size-blockSize;
                new_block->magic = 205;
                new_block->flag = 0;
                new_block->retAddr = retAddr;
                block->next->prev = new_block;
                new_block->next = block->next;
                block->next = new_block;
                new_block->prev = block;
                block->size = blockSize;
                nextFree = new_block;
            }
            block->flag = 1;
            block->magic = 165;
            block->num = num;
            block->retAddr = retAddr;
            if(hint != NULL && (hint->firstFree == NULL || hint->firstFree == block)) {
                if(nextFree != NULL) {
                    hint->firstFree = nextFree;
                } else {
                    MEMORY_BLOCK *f = block->next;
                    while(f != heap && f->flag) {
                        f = f->next;
                    }
                    hint->firstFree = (!f->flag) ? f : NULL;
                }
            }
            {   /* test hook: MP5_TEST_HEAPFILL=<byte> fills every new block, so that a field that is never set shows up (the console leaves what was there) */
                static int fill = -2;
                void *data = mem_note_new(block, size);
                if(fill == -2) {
                    const char *e = MP5_TEST_ENV("MP5_TEST_HEAPFILL");
                    fill = e && *e ? (int)strtol(e, NULL, 0) : -1;
                }
                if(size <= MEM_CLEAR_MAX) {
                    memset(data, 0, size);
                } else if(fill >= 0) {
                    memset(data, fill, size);
                }
                return data;
            }
        }
        block = block->next;
    } while(block != start);
    if(s_memDeferNum) { /* no room, but queued frees: do them now and look again */
        HuMemDeferStats[3]++;
        HuMemDeferFlush();
        goto retry;
    }
#else
    MEMORY_BLOCK *block = heap;
    do {
        if(!block->flag && block->size >= blockSize) {
            if(block->size-blockSize > 32u) {
                MEMORY_BLOCK *new_block = (MEMORY_BLOCK *)(((u32)block)+blockSize);
                new_block->size = block->size-blockSize;
                new_block->magic = 205;
                new_block->flag = 0;
                new_block->retAddr = retAddr;
                block->next->prev = new_block;
                new_block->next = block->next;
                block->next = new_block;
                new_block->prev = block;
                block->size = blockSize;
            }
            block->flag = 1;
            block->magic = 165;
            block->num = num;
            block->retAddr = retAddr;
            return BLOCK_GET_DATA(block);
        }
        block = block->next;
    } while(block != heap);
#endif
    OSReport("HuMem>memory alloc error %08x(%08X): Call %08x\n", size, num, retAddr);
    HuMemHeapDump(heap, -1);
    return NULL;
}

SAN_RAW void *HuMemTailMemoryAlloc(void *heap, s32 size, u32 retAddr)
{
#ifdef TARGET_PC
    return HuMemTailMemoryAlloc2(heap, size, -256, retAddr); // the original falls off the end of a non-void function
#else
    HuMemTailMemoryAlloc2(heap, size, -256, retAddr);
#endif
}

SAN_RAW static void *HuMemTailMemoryAlloc2(void *heap, s32 size, u32 num, u32 retAddr)
{
    s32 blockSize = MEM_ALLOC_SIZE(size);
#ifdef TARGET_PC
    MEMORY_BLOCK *block;
retry:
    block = heap;
#else
    MEMORY_BLOCK *block = heap;
#endif
    while(block->next != heap) {
        block = block->next;
    }
    do {
        if(!block->flag && block->size >= blockSize) {
            if(block->size-blockSize > 32u) {
                MEMORY_BLOCK *old_block = block;
                block = (MEMORY_BLOCK *)(((char *)old_block)+(old_block->size-blockSize));
                block->size = blockSize;
                block->magic = 165;
                block->prev = old_block;
                block->next = old_block->next;
                old_block->size = old_block->size-blockSize;
                old_block->next = old_block->next->prev = block;
                old_block->retAddr = retAddr;
            }
            block->flag = 1;
            block->num = num;
            block->retAddr = retAddr;
#ifdef TARGET_PC
            {
                MEM_FREE_HINT *hint = mem_hint_find(heap);
                if(hint != NULL && hint->firstFree == block) {
                    MEMORY_BLOCK *f = block->next;
                    while(f != heap && f->flag) {
                        f = f->next;
                    }
                    hint->firstFree = (!f->flag) ? f : NULL;
                }
            }
            {   /* test hook: MP5_TEST_HEAPFILL=<byte> fills every new block, so that a field that is never set shows up (the console leaves what was there) */
                static int fill = -2;
                void *data = mem_note_new(block, size);
                if(fill == -2) {
                    const char *e = MP5_TEST_ENV("MP5_TEST_HEAPFILL");
                    fill = e && *e ? (int)strtol(e, NULL, 0) : -1;
                }
                if(size <= MEM_CLEAR_MAX) {
                    memset(data, 0, size);
                } else if(fill >= 0) {
                    memset(data, fill, size);
                }
                return data;
            }
#else
            return BLOCK_GET_DATA(block);
#endif
        }
        block = block->prev;
    } while(block != heap);
#ifdef TARGET_PC
    if(s_memDeferNum) {
        HuMemDeferStats[3]++;
        HuMemDeferFlush();
        goto retry;
    }
#endif
    printf("memory allocation(tail) error.\n");
    return NULL;
}

#ifdef TARGET_PC
/* the tag of an allocated block (HuMemDirectMallocNum), -256 when there is none; ptr must be the start of a heap block */
SAN_RAW u32 HuMemMemoryNumGet(void *ptr)
{
    MEMORY_BLOCK *block = DATA_GET_BLOCK(ptr);
    return (block->magic == 165 && block->flag) ? block->num : (u32)-256;
}
#endif

SAN_RAW void HuMemMemoryFreeNum(void *heap, u32 num, u32 retAddr)
{
    MEMORY_BLOCK *block = heap;
    do {
        MEMORY_BLOCK *block_next = block->next;
#ifdef TARGET_PC
        if(block->flag && block->num == num && block->magic != MEM_DEFER_MAGIC) {
#else
        if(block->flag && block->num == num) {
#endif
            HuMemMemoryFree(BLOCK_GET_DATA(block), retAddr);
        }
        block = block_next;
    } while(block != heap);
    
}

SAN_RAW void HuMemMemoryFree(void *ptr, u32 retAddr)
{
    MEMORY_BLOCK *block;
    if(!ptr) {
        return;
    }
    block = DATA_GET_BLOCK(ptr);
    if(block->magic != 165) {
        OSReport("HuMem>memory free error. %08x( call %08x)\n", ptr, retAddr);
        return;
    }
#ifdef TARGET_PC
    SAN_FREE(ptr, block->size - 32);
    if(mem_defer_free(block, ptr, retAddr)) {
        return;
    }
    mem_free_real(ptr, retAddr, 0);
}

SAN_RAW static void mem_free_real(void *ptr, u32 retAddr, int isNew)
{
    MEMORY_BLOCK *block = DATA_GET_BLOCK(ptr);
    if(isNew) {
        port_gx_notify_free_new(ptr, (unsigned)block->size);
    } else {
        port_gx_notify_free(ptr, (unsigned)block->size);
        if(s_memDeferCheck && s_memWindow) {
            memset(ptr, 0xDB, block->size - 32);
        }
    }
#endif
    if(block->prev < block && !block->prev->flag) {
        block->flag  = 0;
        block->magic = 205;
        block->next->prev = block->prev;
        block->prev->next = block->next;
        block->prev->size += block->size;
        block = block->prev;
    }
    if(block->next > block && !block->next->flag) {
        block->next->next->prev = block;
        block->size += block->next->size;
        block->next = block->next->next;
    }
    block->flag = 0;
    block->magic = 205;
    block->retAddr = retAddr;
#ifdef TARGET_PC
    {
        int i;
        u8 *bStart = (u8 *)block;
        u8 *bEnd = bStart + block->size;
        for(i = 0; i < MEM_HINT_SLOTS; i++) {
            void *h = s_memHints[i].heap;
            if(!h) {
                continue;
            }
            if((u8 *)h > bStart && (u8 *)h < bEnd) {
                /* Sub-heap lived inside the block just freed back to its parent heap. */
                s_memHints[i].heap = NULL;
                s_memHints[i].heapEnd = NULL;
                s_memHints[i].firstFree = NULL;
                continue;
            }
            if(bStart >= (u8 *)h && bStart < s_memHints[i].heapEnd) {
                MEMORY_BLOCK *hint = s_memHints[i].firstFree;
                if(hint == NULL ||
                   ((u8 *)hint >= bStart && (u8 *)hint < bEnd) ||
                   bStart < (u8 *)hint ||
                   hint->flag != 0) {
                    s_memHints[i].firstFree = block;
                }
            }
        }
    }
#endif
}

SAN_RAW s32 HuMemUsedMemorySizeGet(void *heap)
{
    MEMORY_BLOCK *block = heap;
    s32 size = 0;
    do {
        if(block->flag == 1) {
            size += block->size;
        }
        block = block->next;
    } while(block != heap);
    return size;
}

SAN_RAW s32 HuMemUsedMemoryBlockGet(void *heap)
{
    MEMORY_BLOCK *block = heap;
    s32 num_blocks = 0;
    do {
        if(block->flag == 1) {
            num_blocks++;
        }
        block = block->next;
    } while(block != heap);
    return num_blocks;
}

SAN_RAW s32 HuMemMemoryAllocSizeGet(s32 size)
{
    return MEM_ALLOC_SIZE(size);
}

SAN_RAW void HuMemHeapDump(void *heap, s16 status)
{
    MEMORY_BLOCK *block = heap;
    s32 size = 0;
    s32 inactive_size = 0;
    s32 num_blocks = 0;
    s32 num_unused_blocks = 0;
    u8 dump_type;

    if(status < 0) {
        dump_type = 10;
    } else if(status == 0) {
        dump_type = 0;
    } else {
        dump_type = 1;
    }
    OSReport("======== HuMem heap dump %08x ========\n", heap);
    OSReport("MCB-----+Size----+MG+FL+Prev----+Next----+UNum----+Body----+Call----\n");
    do {
        if(dump_type == 10 || block->flag == dump_type) {
            OSReport("%08x %08x %02x %02x %08x %08x %08x %08x %08x\n", block, block->size, block->magic, block->flag,
                block->prev, block->next, block->num, BLOCK_GET_DATA(block), block->retAddr);
        }
        if(block->flag == 1) {
            size += block->size;
            num_blocks++;
        } else {
            inactive_size += block->size;
            num_unused_blocks++;
        }
        
        block = block->next;
    } while(block != heap);
    OSReport("MCB:%d(%d/%d) MEM:%08x(%08x/%08x)\n", num_blocks+num_unused_blocks, num_blocks, num_unused_blocks, 
        size+inactive_size, size, inactive_size);
    OSReport("======== HuMem heap dump %08x end =====\n", heap);
}

SAN_RAW s32 HuMemMemorySizeGet(void *ptr)
{
    MEMORY_BLOCK *block;
    if(!ptr) {
        return 0;
    }
    block = DATA_GET_BLOCK(ptr);
    if(block->flag == 1 && block->magic == 165) {
        return block->size-32;
    } else {
        return 0;
    }
}
