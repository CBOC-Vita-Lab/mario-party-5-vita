#include "game/process.h"
#include "game/memory.h"
#include "dolphin/os.h"

#define FAKE_RETADDR 0xA5A5A5A5


#ifdef TARGET_PC
#include "port/prof.h"
static cothread_t processthread;
static u8 thread_arg;
extern void host_os_thread_forget(cothread_t co) __attribute__((weak));

// Native stacks are larger than the PowerPC ones (pointer-sized locals, printf, no red zone tricks):
// scale the requested size and enforce a minimum. Overridable at build time.
#ifndef PORT_PROCESS_MIN_STACK
#ifdef TARGET_VITA
#define PORT_PROCESS_MIN_STACK 0x40000
#else
#define PORT_PROCESS_MIN_STACK 0x100000
#endif
#endif
// MP5_STACK_CHECK=1 (test switch): each process stack is painted at creation and measured when the process is destroyed; a new deepest use is
// reported.  The first 512 bytes of the block are libco's saved registers, the stack grows down towards them.
extern char *getenv(const char *name);
#define PRC_PAINT 0x5AFEC0DEu
static struct { cothread_t th; u32 size; void (*func)(void); } s_prcStk[512];
static u32 s_prcStkDeepest;
static int PrcStackCheckOn(void)
{
    static int on = -1;
    if(on < 0) {
        const char *e = getenv("MP5_STACK_CHECK");
        on = e && *e && *e != '0';
    }
    return on;
}
static void PrcStackPaint(cothread_t th, u32 size, void (*func)(void))
{
    u32 *p = (u32 *)((u8 *)th + 512);
    u32 *end = (u32 *)((u8 *)th + size - 64);
    unsigned i;
    if(!PrcStackCheckOn()) {
        return;
    }
    while(p < end) {
        *p++ = PRC_PAINT;
    }
    for(i = 0; i < 512; i++) {
        if(!s_prcStk[i].th || s_prcStk[i].th == th) {
            s_prcStk[i].th = th;
            s_prcStk[i].size = size;
            s_prcStk[i].func = func;
            break;
        }
    }
}
static void PrcStackMeasure(cothread_t th)
{
    unsigned i;
    u32 *p, *end;
    u32 used;
    if(!PrcStackCheckOn()) {
        return;
    }
    for(i = 0; i < 512 && s_prcStk[i].th != th; i++) {
    }
    if(i == 512) {
        return;
    }
    p = (u32 *)((u8 *)th + 512);
    end = (u32 *)((u8 *)th + s_prcStk[i].size - 64);
    while(p < end && *p == PRC_PAINT) {
        p++;
    }
    used = (u32)((u8 *)th + s_prcStk[i].size - (u8 *)p);
    if(used > s_prcStkDeepest) {
        s_prcStkDeepest = used;
        OSReport("process> stack use %u of %u bytes (func %p)\n", used, s_prcStk[i].size, (void *)s_prcStk[i].func);
    }
    s_prcStk[i].th = NULL;
}
#else
static jmp_buf processjmpbuf;
#endif
static HUPROCESS *processtop;
static HUPROCESS *processcur;
static u16 processcnt;
u32 procfunc;

void HuPrcInit(void)
{
    processcnt = 0;
    processtop = NULL;
}

static void LinkProcess(HUPROCESS **root, HUPROCESS *process) {
    HUPROCESS *src_process = *root;

    if (src_process && (src_process->prio >= process->prio)) {
        while (src_process->next && src_process->next->prio >= process->prio) {
            src_process = src_process->next;
        }

        process->next = src_process->next;
        process->prev = src_process;
        src_process->next = process;
        if (process->next) {
            process->next->prev = process;
        }
    } else {
        process->next = (*root);
        process->prev = NULL;
        *root = process;
        if (src_process) {
            src_process->prev = process;
        }
    }
}
static void UnlinkProcess(HUPROCESS **root, HUPROCESS *process) {
    if (process->next) {
        process->next->prev = process->prev;
    }
    if (process->prev) {
        process->prev->next = process->next;
    } else {
        *root = process->next;
    }
}

#ifdef TARGET_PC
/* On the console a process starts by branching to func with LR = func (jump.lr), so a process function that returns (its blr goes to
 * the LR it saved at entry = func) simply starts again.  Several decompiled process bodies depend on it: fn_1_FB10 (carddll), fn_1_7660 /
 * fn_1_8018 (storymodedll) are one frame of work ending in HuPrcVSleep() with no loop.  A libco entry that returns hits crash(), so loop here. */
/* thread -> process function (a side table, so HUPROCESS and include/game/process.h stay as they are; a thread looks itself up once, when it starts) */
static struct { cothread_t th; void (*func)(void); } s_prcEntry[512];
static unsigned s_prcEntryN;
static void PrcEntry(void)
{
    cothread_t me = co_active();
    void (*func)(void) = NULL;
    unsigned i;
    for(i = 0; i < 512 && !func; i++) {
        unsigned k = (s_prcEntryN - 1 - i) & 511;
        if(s_prcEntry[k].th == me) {
            func = s_prcEntry[k].func;
        }
    }
    while(1) {
        func();
    }
}
#endif

HUPROCESS *HuPrcCreate(void (*func)(void), u16 prio, u32 stackSize, s32 heapSize)
{
    HUPROCESS *process;
    s32 allocSize;
    void *heap;
    if(stackSize == 0) {
        stackSize = 2048;
    }
#ifdef TARGET_PC
    // the stack is owned by the coroutine, not carved from the process heap
    stackSize = stackSize * 2 > PORT_PROCESS_MIN_STACK ? stackSize * 2 : PORT_PROCESS_MIN_STACK;
    allocSize = HuMemMemoryAllocSizeGet(sizeof(HUPROCESS))
                    +HuMemMemoryAllocSizeGet(heapSize);
#else
    allocSize = HuMemMemoryAllocSizeGet(sizeof(HUPROCESS))
                    +HuMemMemoryAllocSizeGet(stackSize)
                    +HuMemMemoryAllocSizeGet(heapSize);
#endif
    if(!(heap = HuMemDirectMalloc(HEAP_HEAP, allocSize))) {
        OSReport("process> malloc error size %d\n", allocSize);
        return NULL;
    }
    HuMemHeapInit(heap, allocSize);
    process = HuMemMemoryAlloc(heap, sizeof(HUPROCESS), FAKE_RETADDR);
    process->heap = heap;
    process->exec = HUPRC_EXEC_NORMAL;
    process->stat = 0;
    process->prio = prio;
    process->sleep = 0;
#ifdef TARGET_PC
    process->thread = co_create(stackSize, PrcEntry);
    if(!process->thread) {
        OSReport("process> co_create error size %u\n", stackSize);
        HuMemDirectFree(heap);
        return NULL;
    }
    PrcStackPaint(process->thread, stackSize, func);
    s_prcEntry[s_prcEntryN & 511].th = process->thread;
    s_prcEntry[s_prcEntryN & 511].func = func;
    s_prcEntryN++;
    PROF_PROC_CREATE(process, func);
#else
    process->spBase = ((u32)HuMemMemoryAlloc(heap, stackSize, FAKE_RETADDR))+stackSize-8;
    gcsetjmp(&process->jump);
    process->jump.lr = (u32)func;
    process->jump.sp = process->spBase;
#endif
    process->destructor = NULL;
    process->property = NULL;
    LinkProcess(&processtop, process);
    process->child = NULL;
    process->parent = NULL;
    processcnt++;
    return process;
}

void HuPrcChildLink(HUPROCESS *parent, HUPROCESS *child)
{
    HuPrcChildUnlink(child);
    if(parent->child) {
        parent->child->firstChild = child;
    }
    child->nextChild = parent->child;
    child->firstChild = NULL;
    parent->child = child;
    child->parent = parent;
}

void HuPrcChildUnlink(HUPROCESS *process)
{
    if(process->parent) {
        if(process->nextChild) {
            process->nextChild->firstChild = process->firstChild;
        }
        if(process->firstChild) {
            process->firstChild->nextChild = process->nextChild;
        } else {
            process->parent->child = process->nextChild;
        }
        process->parent = NULL;
    }
}

HUPROCESS *HuPrcChildCreate(void (*func)(void), u16 prio, u32 stackSize, s32 heapSize, HUPROCESS *parent)
{
    HUPROCESS *child = HuPrcCreate(func, prio, stackSize, heapSize);
#ifdef TARGET_PC
    if(!child) {
        return NULL;
    }
#endif
    HuPrcChildLink(parent, child);
    return child;
}

void HuPrcChildWatch()
{
    HUPROCESS *curr = HuPrcCurrentGet();
    if(curr->child) {
        curr->exec = HUPRC_EXEC_CHILDWATCH;
#ifdef TARGET_PC
        thread_arg = 1;
        co_switch(processthread);
#else
        if(!gcsetjmp(&curr->jump)) {
            gclongjmp(&processjmpbuf, 1);
        }
#endif
    }
}

HUPROCESS *HuPrcCurrentGet()
{
    return processcur;
}

static s32 SetKillStatusProcess(HUPROCESS *process)
{
    if(process->exec != HUPRC_EXEC_KILLED) {
        HuPrcWakeup(process);
        process->exec = HUPRC_EXEC_KILLED;
        return 0;
    } else {
        return -1;
    }
}

#ifdef TARGET_PC
/* A process that ends takes its children with it, and its block may be free before they end: they must not unlink themselves from it then.  Not for a parent
 * that lives on (omOvlKill, the overlay watch): there the unlinking is what HuPrcChildWatch waits for, as on the console. */
static void PrcChildForget(HUPROCESS *process)
{
    HUPROCESS *child;
    for(child = process->child; child; child = child->nextChild) {
        child->parent = NULL;
    }
}
#endif

s32 HuPrcKill(HUPROCESS *process)
{
    if(process == NULL) {
        process = HuPrcCurrentGet();
    }
#ifdef TARGET_PC
    PrcChildForget(process);
#endif
    HuPrcChildKill(process);
    HuPrcChildUnlink(process);
    return SetKillStatusProcess(process);
}

void HuPrcChildKill(HUPROCESS *process)
{
    HUPROCESS *child = process->child;
    while(child) {
        if(child->child) {
#ifdef TARGET_PC
            PrcChildForget(child);
#endif
            HuPrcChildKill(child);
        }
        SetKillStatusProcess(child);
        child = child->nextChild;
    }
    process->child = NULL;
}

static void gcTerminateProcess(HUPROCESS *process)
{
    if(process->destructor) {
        process->destructor();
    }
    UnlinkProcess(&processtop, process);
    processcnt--;
#ifdef TARGET_PC
    thread_arg = 2;
    // A killed process is ended from the scheduler itself (HuPrcCall): there is no coroutine to leave then,
    // and some coroutine back ends reject switching to the running thread.
    if(co_active() != processthread) {
        co_switch(processthread);
    }
#else
    gclongjmp(&processjmpbuf, 2);
#endif
}

void HuPrcEnd()
{
    HUPROCESS *process = HuPrcCurrentGet();
#ifdef TARGET_PC
    PrcChildForget(process);
#endif
    HuPrcChildKill(process);
    HuPrcChildUnlink(process);
    gcTerminateProcess(process);
}

void HuPrcSleep(s32 time)
{
    HUPROCESS *process = HuPrcCurrentGet();
    if(time != 0 && process->exec != HUPRC_EXEC_KILLED) {
        process->exec = HUPRC_EXEC_SLEEP;
        process->sleep = time;
    }
#ifdef TARGET_PC
    thread_arg = 1;
    co_switch(processthread);
#else
    if(!gcsetjmp(&process->jump)) {
        gclongjmp(&processjmpbuf, 1);
    }
#endif
}

void HuPrcVSleep()
{
    HuPrcSleep(0);
}

void HuPrcWakeup(HUPROCESS *process)
{
    process->sleep = 0;
}

void HuPrcDestructorSet2(HUPROCESS *process, void (*func)(void))
{
    process->destructor = func;
}

void HuPrcDestructorSet(void (*func)(void))
{
    HUPROCESS *process = HuPrcCurrentGet();
    process->destructor = func;
}

#ifdef MP5_SANITIZE
__attribute__((no_sanitize("address"))) /* looks at the header of a process' heap */
#endif
void HuPrcCall(s32 tick)
{
    HUPROCESS *process;
    s32 ret;
    processcur = processtop;
#ifdef TARGET_PC
    thread_arg = ret = 0;
    processthread = co_active();
    while(1) {
        ret = thread_arg;
        switch(ret) {
            case 2:
                if(host_os_thread_forget) {
                    host_os_thread_forget(processcur->thread);
                }
                PrcStackMeasure(processcur->thread);
                co_delete(processcur->thread);
                {   /* the next one first: the original went on reading the block after its free */
                    HUPROCESS *ended = processcur;
                    if(((u8 *)(ended->heap))[4] == 165) {
                        processcur = ended->next;
                        HuMemDirectFree(ended->heap);
                        break;
                    }
                }
#else
    ret = gcsetjmp(&processjmpbuf);
    while(1) {
        switch(ret) {
            case 2:
#endif
                HuMemDirectFree(processcur->heap);
            case 1:
                if(((u8 *)(processcur->heap))[4] != 165) {
#ifdef TARGET_PC
                    /* The console's sign of a stack that grew into its heap; here the stacks are elsewhere, so something wrote over this block.  The original
                     * stops for ever at this point (on the Vita: a silent hang at 100 %, printf is not in the log). Say what is there and go on. */
                    static u32 told;
                    if(told < 8) {
                        const u32 *w = processcur->heap;
                        told++;
                        fprintf(stderr, "[prc] the memory block of process %p (prio %d, exec %d) was overwritten: %08X %08X %08X %08X %08X %08X %08X %08X\n", (void *)processcur,
                            processcur->prio, processcur->exec, (unsigned)w[0], (unsigned)w[1], (unsigned)w[2], (unsigned)w[3], (unsigned)w[4], (unsigned)w[5], (unsigned)w[6], (unsigned)w[7]);
                    }
                    processcur = processcur->next;
#else
                    printf("stack overlap error.(process pointer %x)\n", processcur);
                    while(1);
#endif
                } else {
                    processcur = processcur->next;
                }
                break;
        }
        process = processcur;
        if(!process) {
            return;
        }
#ifndef TARGET_PC
        procfunc = process->jump.lr;
#endif
        if((process->stat & (HU_PRC_STAT_PAUSE|HU_PRC_STAT_UPAUSE)) && process->exec != HUPRC_EXEC_KILLED) {
#ifdef TARGET_PC
            thread_arg = 1;
#endif
            ret = 1;
            continue;
        }
        switch(process->exec) {
            case HUPRC_EXEC_SLEEP:
                if(process->sleep > 0) {
                    process->sleep -= tick;
                    if(process->sleep <= 0) {
                        process->sleep = 0;
                        process->exec = HUPRC_EXEC_NORMAL;
                    }
                }
#ifdef TARGET_PC
                thread_arg = 1;
#endif
                ret = 1;
                break;
                
            case HUPRC_EXEC_CHILDWATCH:
                if(process->child) {
#ifdef TARGET_PC
                    thread_arg = 1;
#endif
                    ret = 1;
                } else {
                    process->exec = HUPRC_EXEC_NORMAL;
#ifdef TARGET_PC
                    thread_arg = 0;
#endif
                    ret = 0;
                }
                break;
                
            case HUPRC_EXEC_KILLED:
#ifdef TARGET_PC
                HuPrcEnd();
                break;
#else
                process->jump.lr = (u32)HuPrcEnd;
#endif
            case HUPRC_EXEC_NORMAL:
#ifdef TARGET_PC
                PROF_PROC_RUN(process, co_switch(process->thread));
#else
                gclongjmp(&process->jump, 1);
#endif
                break;
        }
    }
}

void *HuPrcMemAlloc(s32 size)
{
    HUPROCESS *process = HuPrcCurrentGet();
    return HuMemMemoryAlloc(process->heap, size, FAKE_RETADDR);
}

void HuPrcMemFree(void *ptr)
{
    HuMemMemoryFree(ptr, FAKE_RETADDR);
}

void HuPrcSetStat(HUPROCESS *process, u16 value)
{
    process->stat |= value;
}

void HuPrcResetStat(HUPROCESS *process, u16 value)
{
    process->stat &= ~value;
}

void HuPrcAllPause(s32 flag)
{
    HUPROCESS *process = processtop;
    if(flag) {
        while(process != NULL) {
            if(!(process->stat & HU_PRC_STAT_PAUSE_ON)) {
                HuPrcSetStat(process, HU_PRC_STAT_PAUSE);
            }
            
            process = process->next;
        }
    } else {
        while(process != NULL) {
            if(process->stat & HU_PRC_STAT_PAUSE) {
                HuPrcResetStat(process, HU_PRC_STAT_PAUSE);
            }
            
            process = process->next;
        }
    }
}

void HuPrcAllUPause(s32 flag)
{
    HUPROCESS *process = processtop;
    if(flag) {
        while(process != NULL) {
            if(!(process->stat & HU_PRC_STAT_UPAUSE_ON)) {
                HuPrcSetStat(process, HU_PRC_STAT_UPAUSE);
            }
            
            process = process->next;
        }
    } else {
        while(process != NULL) {
            if(process->stat & HU_PRC_STAT_UPAUSE) {
                HuPrcResetStat(process, HU_PRC_STAT_UPAUSE);
            }
            
            process = process->next;
        }
    }
}
