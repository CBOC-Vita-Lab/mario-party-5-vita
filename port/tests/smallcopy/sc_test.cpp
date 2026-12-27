// Brute-force test of vita/src/smallcopy_wrap.cpp + smallcopy_aeabi.S under qemu-arm, without a libc (run.sh).
// Every buffer ends at, or starts after, an unmapped page, so a read or write outside [p, p+n) faults.
#include <psp2/kernel/sysmem.h>
#include <cstddef>
#include <cstdint>

extern "C" {
void* __wrap_memcpy(void*, const void*, size_t);
void* __wrap_memmove(void*, const void*, size_t);
void* __wrap_memset(void*, int, size_t);
void* __wrap_sceClibMemcpy(void*, const void*, size_t);
void __wrap___aeabi_memcpy(void*, const void*, size_t);
void __wrap___aeabi_memmove(void*, const void*, size_t);
void __wrap___aeabi_memset(void*, size_t, int);
void __wrap___aeabi_memclr(void*, size_t);
void port_smallcopy_init(void);
SceUID __wrap_sceKernelAllocMemBlock(const char*, SceKernelMemBlockType, SceSize, SceKernelAllocMemBlockOpt*);
extern uint32_t g_smallcopy_aeabi_enabled;

static long sys(long nr, long a, long b, long c, long d, long e, long f) {
    register long r0 __asm__("r0") = a, r1 __asm__("r1") = b, r2 __asm__("r2") = c, r3 __asm__("r3") = d, r4 __asm__("r4") = e, r5 __asm__("r5") = f;
    register long r7 __asm__("r12") = nr;
    __asm__ volatile("push {r7}\n mov r7, r12\n svc 0\n pop {r7}" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r7) : "memory");
    return r0;
}
static void put(const char* s) { size_t n = 0; while (s[n]) ++n; sys(4, 1, (long)s, n, 0, 0, 0); }
static void num(unsigned v) { char b[12]; int i = 11; b[i] = 0; do { b[--i] = '0' + v % 10; v /= 10; } while (v); put(b + i); }
__attribute__((noreturn)) static void leave(int rc) { sys(248, rc, 0, 0, 0, 0, 0); __builtin_unreachable(); }

/* plain byte loops stand in for the SDK functions */
void* __real_sceClibMemcpy(void* d, const void* s, size_t n) { volatile char* a = (char*)d; const volatile char* b = (const char*)s; while (n--) *a++ = *b++; return d; }
void* __real_memmove(void* d, const void* s, size_t n) {
    volatile char* a = (char*)d; const volatile char* b = (const char*)s;
    if (a <= b) while (n--) *a++ = *b++; else while (n--) a[n] = b[n];
    return d;
}
void* __real_memset(void* d, int c, size_t n) { volatile char* a = (char*)d; while (n--) *a++ = (char)c; return d; }
static void* g_block;
SceUID __real_sceKernelAllocMemBlock(const char*, SceKernelMemBlockType, SceSize, SceKernelAllocMemBlockOpt*) { return 1; }
int __real_sceKernelFreeMemBlock(SceUID) { return 0; }
int sceKernelGetMemBlockBase(SceUID, void** b) { *b = g_block; return 0; }
int sceKernelGetThreadId(void) { return 1; }
int sceKernelGetThreadInfo(SceUID, void*) { return -1; }
uint64_t sceKernelGetProcessTimeWide(void) { return 0; }
int sceKernelDelayThread(unsigned) { return 0; }
char* getenv(const char*) { return nullptr; }
int atoi(const char*) { return 0; }
}

enum { PAGE = 4096, AREA = 5 * PAGE, CAP = AREA };
static uint8_t* map_guarded() {
    long p = sys(192, 0, AREA + 2 * PAGE, 3, 0x22, -1, 0);
    if (p < 0 && p > -4096) leave(2);
    sys(91, p, PAGE, 0, 0, 0, 0);                 /* munmap the page before */
    sys(91, p + PAGE + AREA, PAGE, 0, 0, 0, 0);   /* and after */
    return (uint8_t*)(p + PAGE);
}
static uint8_t* A;
static uint8_t* B;
static uint8_t ref[CAP];
static unsigned fails;
static const char* phase;
static void fill(uint8_t* p, size_t n, unsigned seed) { for (size_t i = 0; i < n; ++i) p[i] = (uint8_t)((i * 131u + seed) >> 1 ^ i >> 7); }
static void check(const uint8_t* buf, size_t lo, size_t hi, const char* what, size_t n, size_t d, size_t s) {
    for (size_t i = lo; i < hi; ++i)
        if (buf[i] != ref[i]) {
            if (fails++ < 10) { put("FAIL "); put(phase); put(" "); put(what); put(" n="); num(n); put(" d="); num(d); put(" s="); num(s); put(" at "); num(i); put("\n"); }
            return;
        }
}
static const size_t kBig[] = {703, 767, 768, 1023, 1024, 1025, 2047, 4095, 4096, 4097, 8000};
static size_t size_at(unsigned i) { return i < 420 ? i : kBig[i - 420]; }
enum { NSIZES = 420 + sizeof kBig / sizeof kBig[0] };

static void run_copy(const char* what, int aeabi, int clib) {
    for (unsigned k = 0; k < NSIZES; ++k) {
        size_t n = size_at(k);
        for (unsigned da = 0; da < 17; da += (n > 100 ? 3 : 1))
            for (unsigned sa = 0; sa < 17; sa += (n > 100 ? 5 : 1)) {
                for (int end = 0; end < 2; ++end) {
                    size_t so = end ? AREA - n - sa : sa, dof = end ? AREA - n - da : da;
                    uint8_t* s = A + so; uint8_t* d = B + dof;
                    size_t lo = dof > 80 ? dof - 80 : 0, hi = dof + n + 80 < AREA ? dof + n + 80 : AREA;
                    for (size_t i = lo; i < hi; ++i) B[i] = ref[i] = 0x5a;
                    for (size_t i = 0; i < n; ++i) ref[dof + i] = s[i];
                    if (aeabi) __wrap___aeabi_memcpy(d, s, n);
                    else if (clib) __wrap_sceClibMemcpy(d, s, n);
                    else __wrap_memcpy(d, s, n);
                    check(B, lo, hi, what, n, dof, so);
                }
            }
    }
}
static void run_move(const char* what, int aeabi) {
    for (unsigned k = 0; k < NSIZES; ++k) {
        size_t n = size_at(k);
        for (int delta = -140; delta <= 140; delta += (n > 100 || delta < -40 || delta > 40 ? 7 : 1))
            for (unsigned al = 0; al < 17; al += (n > 70 ? 5 : 1))
                for (int end = 0; end < 2; ++end) {
                    size_t ad = delta < 0 ? -delta : delta;
                    size_t base = end ? AREA - n - ad - al : al;
                    size_t so = base + (delta < 0 ? ad : 0), dof = base + (delta > 0 ? ad : 0);
                    size_t lo = base > 80 ? base - 80 : 0, hi = base + n + ad + 80 < AREA ? base + n + ad + 80 : AREA;
                    fill(B + lo, hi - lo, n + al);
                    for (size_t i = lo; i < hi; ++i) ref[i] = B[i];
                    for (size_t i = 0; i < n; ++i) ref[dof + i] = B[so + i];
                    if (aeabi) __wrap___aeabi_memmove(B + dof, B + so, n); else __wrap_memmove(B + dof, B + so, n);
                    check(B, lo, hi, what, n, dof, so);
                }
    }
}
static void run_set(const char* what, int aeabi) {
    for (unsigned k = 0; k < NSIZES; ++k) {
        size_t n = size_at(k);
        for (unsigned da = 0; da < 36; da += (n > 100 ? 3 : 1))
            for (int end = 0; end < 2; ++end) {
                size_t dof = end ? AREA - n - da : da;
                size_t lo = dof > 80 ? dof - 80 : 0, hi = dof + n + 80 < AREA ? dof + n + 80 : AREA;
                for (size_t i = lo; i < hi; ++i) B[i] = ref[i] = 0x11;
                for (size_t i = 0; i < n; ++i) ref[dof + i] = aeabi == 2 ? 0 : 0xc7;
                if (aeabi == 2) __wrap___aeabi_memclr(B + dof, n);
                else if (aeabi) __wrap___aeabi_memset(B + dof, n, 0x3c7);
                else __wrap_memset(B + dof, 0x3c7, n);
                check(B, lo, hi, what, n, dof, 0);
            }
    }
}
static void run_all(const char* p) {
    phase = p;
    run_copy("memcpy", 0, 0); run_copy("sceClibMemcpy", 0, 1); run_copy("aeabi_memcpy", 1, 0);
    run_move("memmove", 0); run_move("aeabi_memmove", 1);
    run_set("memset", 0); run_set("aeabi_memset", 1); run_set("aeabi_memclr", 2);
    put(p); put(" done, failures "); num(fails); put("\n");
}
extern "C" __attribute__((noreturn)) void test_main() {
    A = map_guarded(); B = map_guarded();
    fill(A, AREA, 7);
    run_all("disabled");
    port_smallcopy_init();   /* getenv answers nothing: GXV_SMALLCOPY=1 */
    run_all("enabled");
    g_block = B;             /* B becomes a tracked CDRAM block: the uncached paths */
    __wrap_sceKernelAllocMemBlock("x", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, AREA, nullptr);
    run_all("uncached-dst");
    leave(fails ? 1 : 0);
}
__asm__(".global _start\n.type _start,%function\n_start:\n bic sp, sp, #7\n b test_main\n");
