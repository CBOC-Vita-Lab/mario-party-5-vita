/* MP5 host runtime: ARAM (16 MB heap block, base 0x4000 as on the console), AR DMA and ARQ.
 * ARQ completion callbacks are queued and delivered from host_arq_deliver() (the game posts with interrupts "masked"
 * and finishes its bookkeeping afterwards). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dolphin.h>
#include "host.h"
#ifdef __vita__
#include "../vita/src/vita_bigmem.h"
#endif

#define ARAM_SIZE (16u * 1024 * 1024)
#define ARAM_STACK_START 0x4000
static u8 *s_aram;
static u32 AR_StackPointer, AR_FreeBlocks, AR_MaxBlocks;
static u32 *AR_BlockLength, *AR_BlockLengthBase;
static BOOL AR_init;
static ARCallback s_dma_cb;

u8 *host_aram(void) { return s_aram; }
u32 ARInit(u32 *stack_index_addr, u32 num_entries) {
    if (AR_init) return ARAM_STACK_START;
#ifdef __vita__
    s_aram = mp5_big_alloc("mp5_aram", ARAM_SIZE);   /* zero filled; outside the C heap */
#else
    s_aram = calloc(1, ARAM_SIZE);
#endif
    if (!s_aram) {
        fprintf(stderr, "host: ARAM alloc failed\n");
#ifdef __vita__
        host_fatal_exit("out of memory: the game's sound memory");
#endif
        abort();
    }
    AR_StackPointer = ARAM_STACK_START;
    AR_FreeBlocks = num_entries;
    AR_MaxBlocks = num_entries;
    AR_BlockLength = stack_index_addr;
    AR_BlockLengthBase = stack_index_addr;
    AR_init = TRUE;
    return AR_StackPointer;
}
BOOL ARCheckInit(void) { return AR_init; }
u32 ARGetSize(void) { return ARAM_SIZE; }
u32 ARGetInternalSize(void) { return ARAM_SIZE; }
u32 ARGetBaseAddress(void) { return ARAM_STACK_START; }
void ARReset(void) {}
void ARSetSize(void) {}
void ARClear(u32 flag) { if (s_aram) memset(s_aram + ARAM_STACK_START, 0, ARAM_SIZE - ARAM_STACK_START); }
u32 ARAlloc(u32 length) {
    if (!AR_init || !AR_BlockLength || AR_FreeBlocks == 0 || length > ARAM_SIZE - AR_StackPointer) {
        host_log("ARAlloc: out of ARAM or uninitialized (len=%u)", (unsigned)length);
        return 0;
    }
    u32 tmp = AR_StackPointer;
    AR_StackPointer += length;
    *AR_BlockLength = length;
    AR_BlockLength += 1;
    AR_FreeBlocks -= 1;
    return tmp;
}
u32 ARFree(u32 *length) {
    if (!AR_init || !AR_BlockLength || !AR_BlockLengthBase || AR_BlockLength <= AR_BlockLengthBase || AR_FreeBlocks >= AR_MaxBlocks) {
        if (length) *length = 0;
        return AR_StackPointer;
    }
    AR_BlockLength -= 1;
    u32 blk = *AR_BlockLength;
    if (length) *length = blk;
    if (AR_StackPointer >= ARAM_STACK_START + blk) AR_StackPointer -= blk;
    else AR_StackPointer = ARAM_STACK_START;
    AR_FreeBlocks += 1;
    return AR_StackPointer;
}
ARCallback ARRegisterDMACallback(ARCallback cb) { ARCallback o = s_dma_cb; s_dma_cb = cb; return o; }

static u8 *aram_ptr(u32 addr, u32 len) {
    if (!s_aram || addr >= ARAM_SIZE || len > ARAM_SIZE - addr) return NULL;
    return s_aram + addr;
}
void ARStartDMA(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length) {
    u8 *a = aram_ptr(aram_addr, length);
    if (!a || !mainmem_addr) { host_log("ARStartDMA: bad range aram=%x len=%x", aram_addr, length); return; }
    if (type == ARAM_DIR_MRAM_TO_ARAM) memcpy(a, (void *)mainmem_addr, length);
    else { memcpy((void *)mainmem_addr, a, length); host_gx_notify_write((void *)mainmem_addr, length); }
    if (s_dma_cb) s_dma_cb();
}
u32 ARGetDMAStatus(void) { return 0; }
u16 __ARGetInterruptStatus(void) { return 0; }
void __ARClearInterrupt(void) {}

#define ARQ_MAX 512
static ARQRequest *s_q[ARQ_MAX];
static int s_qn;
static int s_delivering;
void ARQInit(void) {}
void ARQReset(void) { s_qn = 0; }
BOOL ARQCheckInit(void) { return TRUE; }
void ARQSetChunkSize(u32 s) {}
u32 ARQGetChunkSize(void) { return 4096; }
void ARQFlushQueue(void) { s_qn = 0; }
void ARQRemoveRequest(ARQRequest *t) {
    for (int i = 0; i < s_qn; i++) if (s_q[i] == t) { memmove(&s_q[i], &s_q[i + 1], (s_qn - i - 1) * sizeof(*s_q)); s_qn--; return; }
}
void ARQRemoveOwnerRequest(u32 owner) {
    for (int i = 0; i < s_qn;) if (s_q[i]->owner == owner) { memmove(&s_q[i], &s_q[i + 1], (s_qn - i - 1) * sizeof(*s_q)); s_qn--; } else i++;
}
void ARQPostRequest(ARQRequest *r, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, ARQCallback cb) {
    if (!r) return;
    r->next = NULL; r->owner = owner; r->type = type; r->priority = priority;
    r->source = source; r->dest = dest; r->length = length; r->callback = cb;
    if (type == ARQ_TYPE_MRAM_TO_ARAM) {
        u8 *d = aram_ptr(dest, length);
        if (d && source) memcpy(d, (void *)source, length); else host_log("ARQ: bad write aram=%x len=%x", dest, length);
    } else {
        u8 *s = aram_ptr(source, length);
        if (s && dest) { memcpy((void *)dest, s, length); host_gx_notify_write((void *)dest, length); }
        else host_log("ARQ: bad read aram=%x len=%x", source, length);
    }
    if (s_qn < ARQ_MAX) s_q[s_qn++] = r; else host_log("ARQ queue full");
}
int host_arq_pending(void) { return s_qn; }
void host_arq_deliver(void) {
    if (!s_qn || s_delivering) return;
    s_delivering = 1;
    while (s_qn > 0) {
        ARQRequest *r = s_q[0];
        if (s_qn > 1) memmove(&s_q[0], &s_q[1], (s_qn - 1) * sizeof(*s_q));
        s_qn--;
        if (r && r->callback) r->callback((u32)(uintptr_t)r);
    }
    s_delivering = 0;
}
