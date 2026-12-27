#include <cstring>
#include <cstdlib>
#include <vector>
// gxm_mem.cpp: random allocations and frees never overlap, stay aligned and inside the pool, and everything comes back; and what a picture of rebuilt meshes costs.
// Build: see run_mem_test.sh (host stubs)
#include "gxm_internal.h"
#include <cstdio>
#include <cstdlib>
#include <cstdarg>
#include <chrono>
#include <map>
namespace vgx { namespace gxm {
Globals G; PerfCounters PC; bool g_cpuSplit = false;
void Log(const char*, ...) {}
double NowMs() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
} }
using namespace vgx::gxm;
extern "C" {
int sceGxmMapMemory(void*, SceUInt32, SceGxmMemoryAttribFlags) { return 0; }
int sceGxmUnmapMemory(void*) { return 0; }
int sceGxmMapVertexUsseMemory(void*, SceUInt32, SceUInt32* o) { *o = 0; return 0; }
int sceGxmMapFragmentUsseMemory(void*, SceUInt32, SceUInt32* o) { *o = 0; return 0; }
int sceGxmUnmapVertexUsseMemory(void*) { return 0; }
int sceGxmUnmapFragmentUsseMemory(void*) { return 0; }
}
static void* g_b[8]; static int g_n = 1;
SceUID sceKernelAllocMemBlock(const char*, SceKernelMemBlockType, int size, SceKernelAllocMemBlockOpt*) { g_b[g_n] = std::aligned_alloc(4096, static_cast<size_t>(size)); return g_n++; }
int sceKernelFreeMemBlock(SceUID) { return 0; }
int sceKernelGetMemBlockBase(SceUID u, void** b) { *b = g_b[u]; return 0; }
int sceKernelGetFreeMemorySize(SceKernelFreeMemorySizeInfo* i) { i->size_cdram = 64 << 20; return 0; }
static uint32_t r = 99; static uint32_t Rnd(uint32_t n) { r = r * 1664525u + 1013904223u; return (r >> 7) % n; }
// the copy on two cores: 400 copies of changing size and content, every byte compared, the target's surroundings untouched
static int ParTest() {
    setenv("MP5_GXM_PARCOPY", "1", 1);
    std::vector<uint8_t> src(3u << 20), dst((3u << 20) + 128);
    unsigned bad = 0, r = 1;
    for (int k = 0; k < 400; ++k) {
        r = r * 1103515245u + 12345u;
        const size_t n = (r >> 4) % (src.size() - 5) + 5;
        for (size_t i = 0; i < n; i += 61) src[i] = static_cast<uint8_t>(r >> (i & 15));
        std::memset(dst.data(), 0xEE, 64); std::memset(dst.data() + 64 + n, 0xEE, 64);
        vgx::gxm::BigCopy(dst.data() + 64, src.data(), n);
        if (std::memcmp(dst.data() + 64, src.data(), n)) ++bad;
        for (int i = 0; i < 64; ++i) if (dst[i] != 0xEE || dst[64 + n + i] != 0xEE) { ++bad; break; }
    }
    std::printf("copy on two cores: %u of 400 wrong; helper made %.0f %% of the pieces\n", bad, vgx::gxm::BigCopyShare());
    return bad != 0;
}
int main() {
    if (ParTest()) return 1;
    if (!MemInit(48, 24)) return 1;
    std::vector<Mem> live; std::map<uint32_t, uint32_t> used; unsigned bad = 0, failed = 0;
    for (int i = 0; i < 400000; ++i) {
        if (live.size() < 3000 && Rnd(100) < 55) {
            const uint32_t size = Rnd(8) == 0 ? 1 + Rnd(300000) : 1 + Rnd(9000), align = Rnd(20) == 0 ? 4096 : 16;
            Mem m;
            if (!MemAlloc(POOL_LPDDR, size, align, m)) { ++failed; if (!live.empty()) { for (int k = 0; k < 40 && !live.empty(); ++k) { used.erase(live.back().off); MemFreeNow(live.back()); live.pop_back(); } } continue; }
            if (m.size < size || (m.off & (align - 1)) || m.off + m.size > (24u << 20)) ++bad;
            auto n = used.lower_bound(m.off);
            if (n != used.end() && n->first < m.off + m.size) ++bad;
            if (n != used.begin()) { auto p = std::prev(n); if (p->first + p->second > m.off) ++bad; }
            used[m.off] = m.size;
            live.push_back(m);
        } else if (!live.empty()) {
            const uint32_t k = Rnd(static_cast<uint32_t>(live.size()));
            used.erase(live[k].off); MemFreeNow(live[k]); live[k] = live.back(); live.pop_back();
        }
    }
    for (Mem& m : live) MemFreeNow(m);
    Mem all;
    uint32_t c, l, f; MemStats(c, l, f);
    const bool whole = MemAlloc(POOL_LPDDR, 24u << 20, 16, all);          // every block came back and joined up again
    MemFreeNow(all);
    std::printf("memory: %u bad, %u refused when full, %u KB left in use, whole pool %s\n", bad, failed, l, whole ? "free again" : "NOT FREE");
    // 1500 long-lived buffers with holes between them, then pictures that rebuild 200 buffers (two blocks each)
    std::vector<Mem> keep(3000), churn(400);
    for (Mem& m : keep) MemAlloc(POOL_LPDDR, 200 + Rnd(6000), 16, m);
    for (size_t i = 0; i < keep.size(); i += 2) MemFreeNow(keep[i]);
    const double t0 = NowMs();
    for (int pic = 0; pic < 500; ++pic) {
        ++G.frame;
        MemCollect(G.frame);
        for (Mem& m : churn) { MemFreeLater(m); MemAlloc(POOL_LPDDR, 200 + Rnd(6000), 16, m); }
    }
    std::printf("400 blocks renewed per picture: %.3f ms a picture on this PC\n", (NowMs() - t0) / 500);
    return bad || !whole;
}
