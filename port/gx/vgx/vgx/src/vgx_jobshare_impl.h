// GXV_JOBSHARE (see vgx_jobshare.h). Included by vgx_fepar_impl.h.
#include "vgx_jobshare.h"

extern "C" void port_log_summary(const char* fmt, ...) __attribute__((weak, format(printf, 1, 2)));

namespace vgx {
namespace share {
namespace {
constexpr uint32_t kRing = 1024;
static_assert(sizeof(Job) == 64 || sizeof(void*) != 4, "a job is two cache lines");
Job g_ring[kRing];
alignas(64) std::atomic<uint32_t> g_head{0};     // jobs put out (player)
uint32_t g_consumedSeen = 0;                     // (player's copy)
alignas(64) std::atomic<uint32_t> g_cursor{0};   // where the next helper looks
alignas(64) std::atomic<uint32_t> g_consumed{0}; // jobs whose results were taken (runner)
alignas(64) std::atomic<uint32_t> g_ran{0};      // jobs done
alignas(64) std::atomic<uint32_t> g_active{0};
struct alignas(64) Tally { std::atomic<uint32_t> jobs{0}, verts{0}; } g_tally[WHO];
// ---- the back end's copy (SharedCopy)
constexpr uint32_t kPiece = 32u << 10, kPieceMask = 0xFFFu; // (up to 128 MB)
struct alignas(64) CopyGang {
    std::atomic<uint32_t> at{kPieceMask}; // number of the copy << 12 | next piece; all ones below: closed
    std::atomic<uint32_t> pieces{0}, dst{0}, src{0}, bytes{0};
    std::atomic<void (*)(void*, const void*, uint32_t)> fn{nullptr};
    alignas(64) std::atomic<uint32_t> done{0};
    std::atomic<uint32_t> byOthers{0};
} g_gang;
// Takes one piece. What was read belongs to the copy whose number is in `at`: the fields change only while it is closed, so the exchange fails otherwise.
bool CopyPiece(bool other) {
    CopyGang& c = g_gang;
    uint32_t s = c.at.load(std::memory_order_acquire);
    for (;;) {
        const uint32_t i = s & kPieceMask;
        if (i == kPieceMask || i >= c.pieces.load(std::memory_order_relaxed)) return false;
        const uint32_t dst = c.dst.load(std::memory_order_relaxed), src = c.src.load(std::memory_order_relaxed), bytes = c.bytes.load(std::memory_order_relaxed);
        void (*const fn)(void*, const void*, uint32_t) = c.fn.load(std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_acquire);
        if (!c.at.compare_exchange_weak(s, s + 1, std::memory_order_acq_rel, std::memory_order_acquire)) continue;
        const uint32_t o = i * kPiece;
        fn(reinterpret_cast<void*>(static_cast<uintptr_t>(dst + o)), reinterpret_cast<const void*>(static_cast<uintptr_t>(src + o)), bytes - o < kPiece ? bytes - o : kPiece);
        if (other) {
#if defined(__arm__)
            __asm__ __volatile__("dsb" ::: "memory"); // (the GPU reads it: this core's write buffer is out before the back end is told)
#endif
            c.byOthers.fetch_add(1, std::memory_order_relaxed);
        }
        c.done.fetch_add(1, std::memory_order_release);
        return true;
    }
}
uint32_t g_waits = 0, g_settles = 0, g_settleWaits = 0, g_full = 0, g_pics = 0;
uint32_t g_firstHead = 0;

int Mask() {
    const int m = static_cast<int>(VGX_KNOB(EnvInt("GXV_JOBSHARE", 1) != 0 ? static_cast<int32_t>(EnvInt("GXV_JOBSHARE_WHO", 7) & 7) | 8 : 0));
    return m;
}
inline void Do(Job& j, Who w) {
    j.fn(j);
    Tally& t = g_tally[w];
    t.jobs.fetch_add(1, std::memory_order_relaxed);
    t.verts.fetch_add(j.n, std::memory_order_relaxed);
    j.st.store(3, std::memory_order_release);
    g_ran.fetch_add(1, std::memory_order_release);
}
inline bool Claim(Job& j) {
    if (j.st.load(std::memory_order_relaxed) != 1) return false;
    uint32_t want = 1;
    return j.st.compare_exchange_strong(want, 2, std::memory_order_acquire, std::memory_order_relaxed);
}
inline void Relax() {
#if defined(__arm__) || defined(__aarch64__)
    __asm__ __volatile__("yield");
#endif
}
// Another thread is in the middle of the job waited for: a few looks, then short sleeps (it may have been put aside by the audio thread).
struct Patience {
    unsigned n = 0;
    void Once() {
        if (++n < 2048) { Relax(); return; }
        std::this_thread::sleep_for(std::chrono::microseconds(50));
    }
};
} // namespace

bool On() { return kFits && Mask() != 0; }
bool Helps(Who w) { return kFits && (w == TESTER || (Mask() & (1 << (static_cast<int>(w) - 1))) != 0) && Mask() != 0; }
bool Active() { return g_active.load(std::memory_order_relaxed) != 0; }


bool RunOne(Who w) {
    uint32_t c = g_cursor.load(std::memory_order_relaxed);
    for (;;) {
        const uint32_t head = g_head.load(std::memory_order_acquire), done = g_consumed.load(std::memory_order_relaxed);
        const uint32_t at = static_cast<int32_t>(done - c) > 0 ? done : c;
        if (static_cast<int32_t>(head - at) <= 0) return false;
        if (!g_cursor.compare_exchange_weak(c, at + 1, std::memory_order_relaxed)) continue;
        // (the slot may have been taken by the runner, or hold a later job by now: a waiting one is as good)
        Job& j = g_ring[at & (kRing - 1)];
        if (Claim(j)) { Do(j, w); return true; }
        c = at + 1;
    }
}

uint32_t Add(JobFn fn, uint32_t dst, uint32_t src, uint32_t arg, uint32_t n) {
    const uint32_t at = g_head.load(std::memory_order_relaxed);
    if (at - g_consumedSeen >= kRing) {
        g_consumedSeen = g_consumed.load(std::memory_order_acquire);
        if (at - g_consumedSeen >= kRing) { ++g_full; return kNone; }
    }
    static const int testers = [] {
        const int k = static_cast<int>(diag::Int("GXV_JOBSHARE_TEST", 0));
        for (int i = 0; i < k; ++i) std::thread([] { for (;;) if (!RunOne(TESTER) && !HelpCopy()) std::this_thread::yield(); }).detach();
        return k;
    }();
    (void)testers;
    Job& j = g_ring[at & (kRing - 1)];
    j.fn = fn;
    j.dst = dst;
    j.src = src;
    j.arg = arg;
    j.n = n;
    j.oob = j.boxed = 0;
    j.st.store(1, std::memory_order_release);
    g_head.store(at + 1, std::memory_order_release);
    if (!g_active.load(std::memory_order_relaxed)) g_active.store(1, std::memory_order_relaxed);
    return at;
}

Job& Need(uint32_t at) {
    Job& j = g_ring[at & (kRing - 1)];
    if (Claim(j)) { Do(j, FINISHER); return j; }
    if (j.st.load(std::memory_order_acquire) == 3) return j;
    ++g_waits;
    Patience p;
    while (j.st.load(std::memory_order_acquire) != 3)
        if (!RunOne(FINISHER)) p.Once();
    return j;
}
void Release(uint32_t at) {
    g_ring[at & (kRing - 1)].st.store(0, std::memory_order_relaxed);
    g_consumed.store(at + 1, std::memory_order_release);
}
bool HelpCopy() { return CopyPiece(true); }
bool Settled() { return g_ran.load(std::memory_order_acquire) == g_head.load(std::memory_order_relaxed); }
void Settle() {
    const uint32_t head = g_head.load(std::memory_order_relaxed);
    if (g_ran.load(std::memory_order_acquire) == head) return;
    ++g_settles;
    if (Helps(PLAYER)) while (RunOne(PLAYER)) {}
    if (g_ran.load(std::memory_order_acquire) == head) return;
    ++g_settleWaits;
    Patience p;
    while (g_ran.load(std::memory_order_acquire) != head)
        if (!RunOne(PLAYER)) p.Once(); // (GXV_JOBSHARE_WHO without the player: it still never waits for a job nobody has)
}
void SharedCopy(void* dst, const void* src, uint32_t bytes, void (*copy)(void*, const void*, uint32_t)) {
    const bool on = VGX_KNOB(EnvInt("GXV_JOBSHARE_COPY", 1) != 0) != 0 && On();
    const uint32_t n = (bytes + kPiece - 1) / kPiece;
    if (!on || n < 4 || n >= kPieceMask) { copy(dst, src, bytes); return; }
    CopyGang& c = g_gang;
    const uint32_t gen = (c.at.load(std::memory_order_relaxed) | kPieceMask) + 1; // (closed since the last one)
    c.pieces.store(n, std::memory_order_relaxed);
    c.dst.store(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst)), std::memory_order_relaxed);
    c.src.store(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src)), std::memory_order_relaxed);
    c.bytes.store(bytes, std::memory_order_relaxed);
    c.fn.store(copy, std::memory_order_relaxed);
    c.done.store(0, std::memory_order_relaxed);
    c.at.store(gen, std::memory_order_release);
    while (CopyPiece(false)) {}
    Patience p;
    while (c.done.load(std::memory_order_acquire) != n) p.Once();
    c.at.store(gen | kPieceMask, std::memory_order_release);
}
void PictureDone() {
    if (!On()) return;
    g_active.store(0, std::memory_order_relaxed);
    if (++g_pics < 600) return;
    const uint32_t head = g_head.load(std::memory_order_relaxed);
    const double n = g_pics;
    uint32_t jobs[WHO], verts[WHO];
    for (int i = 0; i < WHO; ++i) { jobs[i] = g_tally[i].jobs.exchange(0, std::memory_order_relaxed); verts[i] = g_tally[i].verts.exchange(0, std::memory_order_relaxed); }
    if (head != g_firstHead && port_log_summary)
        port_log_summary("jobshare: per picture %.1f jobs; done by (jobs/vertices) finisher %.1f/%.0f, front end %.1f/%.0f, game %.1f/%.0f, back end %.1f/%.0f, testers %.1f/%.0f; "
                         "finisher waited for %.2f, draw-dones with work left %.2f (waited %.2f); ring full %u; copy pieces (32 KB) done for the back end %.1f",
                         (head - g_firstHead) / n, jobs[0] / n, verts[0] / n, jobs[1] / n, verts[1] / n, jobs[2] / n, verts[2] / n, jobs[3] / n, verts[3] / n, jobs[4] / n, verts[4] / n,
                         g_waits / n, g_settles / n, g_settleWaits / n, g_full, g_gang.byOthers.exchange(0, std::memory_order_relaxed) / n);
    g_firstHead = head;
    g_pics = 0;
    g_waits = g_settles = g_settleWaits = g_full = 0;
}
} // namespace share
} // namespace vgx
