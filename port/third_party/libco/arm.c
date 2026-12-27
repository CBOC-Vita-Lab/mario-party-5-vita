#define LIBCO_C
#include "libco.h"
#include "settings.h"
#include "valgrind.h"

#ifdef LIBCO_MPROTECT
  #include <unistd.h>
  #include <sys/mman.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__vita__)
/* port/vita/src/vita_bigmem.c: stacks from system memory, not from the C heap */
void* mp5_stack_take(size_t size);
void mp5_stack_give(void* p);
#undef LIBCO_MALLOC
#undef LIBCO_FREE
#define LIBCO_MALLOC(n) mp5_stack_take(n)
#define LIBCO_FREE(p) mp5_stack_give(p)
#endif

static thread_local unsigned long co_active_buffer[64] __attribute__((aligned(8)));
static thread_local cothread_t co_active_handle = 0;

#if defined(__vita__)
/* On retail PS Vita, the kernel terminates the process (stop reason 0x10006, no exception)
   whenever a thread enters a syscall or is pre-empted with SP outside its TLS stack bounds
   (TPIDRURO - 0x800, words 2 = top, 3 = bottom). Opening the bounds to 0..0xFFFFFFFF allows
   heap-allocated coroutine stacks (HuPrc and OSThread) to make syscalls and be pre-empted safely. */
static inline void co_vita_open_stack_bounds(void) {
  unsigned long tp;
  __asm__ volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(tp));
  if (tp) {
    volatile unsigned long* blk = (volatile unsigned long*)(tp - 0x800u);
    blk[2] = 0xFFFFFFFFu;
    blk[3] = 0u;
  }
}
#endif

/* Context layout (26 words = 104 bytes, 8-byte aligned):
   [0..7] r4..r11, [8] sp, [9] lr, [10..25] d8..d15 (callee-saved under -mfloat-abi=hard).
   r0 = to (new coroutine), r1 = from (previous coroutine). */
__attribute__((naked, noinline, target("arm"), no_profile_instrument_function))
static void co_swap_arm(cothread_t to, cothread_t from) {
  __asm__ volatile(
    "mov    r12, sp\n"
    "stmia  r1!, {r4-r11, r12, lr}\n"
#if defined(__ARM_FP) || defined(__VFP_FP__) || defined(__ARM_NEON)
    "vstmia r1!, {d8-d15}\n"
#endif
    "ldmia  r0!, {r4-r11, r12, lr}\n"
#if defined(__ARM_FP) || defined(__VFP_FP__) || defined(__ARM_NEON)
    "vldmia r0!, {d8-d15}\n"
#endif
    "mov    sp, r12\n"
    "bx     lr\n"
  );
}

cothread_t co_active(void) {
  if(!co_active_handle) co_active_handle = &co_active_buffer;
  return co_active_handle;
}

cothread_t co_derive(void* memory, unsigned int size, void (*entrypoint)(void)) {
  unsigned long* handle;
  if(!co_active_handle) co_active_handle = &co_active_buffer;

  VALGRIND_STACK_REGISTER(memory, memory + size);

  if((handle = (unsigned long*)memory)) {
    unsigned long stack_top = (unsigned long)handle + size;
    unsigned long *p;
    int i;
    for(i = 0; i < 26; i++) handle[i] = 0;
    stack_top &= ~((unsigned long) 15);
    p = (unsigned long*)(stack_top);
    handle[8] = (unsigned long)p;
    handle[9] = (unsigned long)entrypoint;
  }

  return handle;
}

cothread_t co_create(unsigned int size, void (*entrypoint)(void)) {
  void* memory = LIBCO_MALLOC(size);
  if(!memory) return (cothread_t)0;
  return co_derive(memory, size, entrypoint);
}

void co_delete(cothread_t handle) {
  LIBCO_FREE(handle);
}

void co_switch(cothread_t handle) {
  cothread_t co_previous_handle;
  if(!co_active_handle) co_active_handle = &co_active_buffer;
  co_previous_handle = co_active_handle;
#if defined(__vita__)
  co_vita_open_stack_bounds();
#endif
  co_active_handle = handle;
  co_swap_arm(handle, co_previous_handle);
}

int co_serializable(void) {
  return 1;
}

#ifdef __cplusplus
}
#endif
