// GXV_JOBSHARE's ring and shared copy (vgx_jobshare_impl.h) under ThreadSanitizer: one thread puts jobs out, one takes the results in order, two help, a fifth
// makes shared copies the helpers join. Every job must have run exactly once, every copy must be whole.
//   g++ -std=gnu++17 -O1 -g -fsanitize=thread -DVGX_JOBSHARE_LOWMEM -I../vgx/src -I../include jobshare_test.cpp -o /tmp/jobshare_test -pthread
#include "vgx_common.h"
#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <thread>
#include <vector>
#include <sys/mman.h>
#include "vgx_jobshare_impl.h"
using namespace vgx;
extern "C" void port_log_summary(const char* f, ...) { va_list a; va_start(a, f); std::vprintf(f, a); va_end(a); std::puts(""); }
static uint32_t* g_out;
static uint32_t Mix(uint32_t x) { x ^= x >> 13; x *= 0x5bd1e995u; return x ^ (x >> 15); }
static void Work(share::Job& j) {
    uint32_t* o = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(j.dst));
    for (uint32_t i = 0; i < j.n; ++i) o[i] += Mix(j.src + i); // (run twice: wrong)
    j.box[0] = static_cast<float>(j.src & 0xFFFF);
    j.boxed = 1;
}
static void Copy(void* d, const void* s, uint32_t n) { std::memcpy(d, s, n); }
int main(int argc, char** argv) {
    constexpr uint32_t kJobs = 1500, kN = 40, kCopy = 700000;
    const uint32_t kPics = argc > 1 ? static_cast<uint32_t>(std::atoi(argv[1])) : 1300;
    g_out = static_cast<uint32_t*>(mmap(nullptr, 64u << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0));
    uint8_t* cs = reinterpret_cast<uint8_t*>(g_out) + (32u << 20); uint8_t* cd = cs + (8u << 20);
    std::atomic<uint32_t> bad{0}, full{0}, published{0}, consumed{0}, copies{0};
    std::atomic<bool> stop{false};
    std::vector<uint32_t> ids(1u << 22, 0);
    std::thread runner([&] {
        for (uint32_t c = 0;;) {
            if (c == published.load(std::memory_order_acquire)) { if (stop.load()) return; std::this_thread::yield(); continue; }
            const uint32_t id = ids[c & (ids.size() - 1)];
            if (id != share::kNone) { share::Job& j = share::Need(id); if (j.box[0] != static_cast<float>(j.src & 0xFFFF) || !j.boxed) ++bad; share::Release(id); }
            consumed.store(++c, std::memory_order_release);
        }
    });
    std::vector<std::thread> helpers;
    for (int h = 0; h < 2; ++h) helpers.emplace_back([&, h] { while (!stop.load()) if (!share::RunOne(h ? share::GAME : share::BACKEND) && !share::HelpCopy()) std::this_thread::sleep_for(std::chrono::microseconds(20)); });
    std::thread be([&] { for (uint32_t k = 0; !stop.load(); ++k) { const uint32_t n = 100000 + (k * 7919) % (kCopy - 100000); for (uint32_t i = 0; i < n; i += 997) cs[i] = static_cast<uint8_t>(k + i);
        share::SharedCopy(cd, cs, n, &Copy); if (std::memcmp(cd, cs, n)) ++bad; ++copies; } });
    uint32_t p = 0;
    for (uint32_t pic = 0; pic < kPics; ++pic) {
        std::memset(g_out, 0, kJobs * kN * 4);
        for (uint32_t i = 0; i < kJobs; ++i) {
            const uint32_t id = share::Add(&Work, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_out + i * kN)), pic * 131 + i * 17, 0, kN);
            if (id == share::kNone) { ++full; for (uint32_t q = 0; q < kN; ++q) g_out[i * kN + q] += Mix(pic * 131 + i * 17 + q); }
            ids[p & (ids.size() - 1)] = id;
            published.store(++p, std::memory_order_release);
            if (i % 400 == 399) { share::Settle(); for (uint32_t q = 0; q < kN; ++q) if (g_out[i * kN + q] != Mix(pic * 131 + i * 17 + q)) ++bad; }
        }
        while (consumed.load(std::memory_order_acquire) != p) std::this_thread::yield();
        for (uint32_t i = 0; i < kJobs; ++i) for (uint32_t q = 0; q < kN; ++q) if (g_out[i * kN + q] != Mix(pic * 131 + i * 17 + q)) ++bad;
        share::PictureDone();
    }
    stop.store(true);
    runner.join(); be.join(); for (auto& t : helpers) t.join();
    std::printf("jobshare: %u jobs, ring full %u, copies %u, wrong %u\n", p, full.load(), copies.load(), bad.load());
    return bad.load() != 0;
}
