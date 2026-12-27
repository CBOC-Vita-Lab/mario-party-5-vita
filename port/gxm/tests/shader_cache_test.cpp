// SPDX-License-Identifier: GPL-3.0-or-later
// Host test of the shader cache file on the memory card (gxm_shader.cpp, compiled into this file): a file that dies under us (the console slept), a card that is full,
// a power loss in the middle of an entry, a damaged entry. Rule: what the cache hands out is byte for byte what was put in, or nothing.
#include <condition_variable>
#include <cstdio>
#include <cerrno>
#include <mutex>
#include <thread>
#include <unistd.h>
#undef F_OK                                        // (a name in the file)
#define condition_variable condition_variable_any  // (the host's FastMtx is not std::mutex; the worker is not run here)
#include <sys/stat.h>
static bool g_shortRead = false;                  // the card gives nothing any more
namespace std { static size_t test_fread(void* p, size_t a, size_t b, FILE* f) { return g_shortRead ? 0 : ::fread(p, a, b, f); } }
#define fread test_fread
#include "../gxm_shader.cpp"
#undef fread
namespace vgx { namespace gxm { Globals G; void Log(const char*, ...) {} } }
using namespace vgx::gxm;
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static const char* const kPath = "/tmp/mp5_shader_cache_test.gxc";
static std::vector<uint8_t> Data(uint64_t h, uint32_t n) { std::vector<uint8_t> v(n); for (uint32_t i = 0; i < n; ++i) v[i] = static_cast<uint8_t>(h * 31 + i * 7 + (i >> 8)); return v; }
static uint32_t SizeOf(uint64_t h) { return 3000u + static_cast<uint32_t>(h) * 37u; }
static void Open() { if (g_cache.f) std::fclose(g_cache.f); g_cache = CacheFile{}; g_cacheSafe = 0; g_cacheDirty = false; g_cache.path = kPath; ScanFile(g_cache, true); }
static void Put(uint64_t h) { const auto d = Data(h, SizeOf(h)); std::lock_guard<FastMtx> l(g_cacheMtx); AppendEntry(h, d.data(), static_cast<uint32_t>(d.size())); }
static int Count(uint64_t from, uint64_t to) {      // how many are there; each one must be right
    int n = 0;
    for (uint64_t h = from; h <= to; ++h) {
        auto it = g_cache.index.find(h);
        std::vector<uint8_t> got;
        if (it == g_cache.index.end()) continue;
        CHECK(ReadEntry(g_cache, it->second, got) && got == Data(h, SizeOf(h)));
        ++n;
    }
    return n;
}
static long FileSize() { FILE* f = std::fopen(kPath, "rb"); if (!f) return -1; std::fseek(f, 0, SEEK_END); const long n = std::ftell(f); std::fclose(f); return n; }
static void Cut(long n) { CHECK(truncate(kPath, n) == 0); }
int main() {
    g_asyncOn = true;                               // as on the console: the worker writes when it has nothing to do
    std::remove(kPath);
    Open(); for (uint64_t h = 1; h <= 5; ++h) Put(h);
    CHECK(FileSize() == 16);
    FlushCacheIfDirty(); Open(); CHECK(Count(1, 9) == 5);
    // the open file dies: the next write opens it again
    Put(6); close(fileno(g_cache.f)); Put(7); FlushCacheIfDirty(); CHECK(g_cache.writable); Put(8); FlushCacheIfDirty();
    CHECK(Count(1, 9) == 8); Open(); CHECK(Count(1, 9) == 8);
    // power lost in the middle of the last entry, then the game goes on adding
    Cut(FileSize() - 1000); Open(); CHECK(Count(1, 9) == 7); Put(9); FlushCacheIfDirty(); Open(); CHECK(Count(1, 9) == 8 && !g_cache.index.count(8));
    // a hole in the middle: an entry whose bytes are not all there, with another one behind it (what a full card left before)
    { FILE* f = std::fopen(kPath, "r+b"); const Entry e = g_cache.index[6]; std::fseek(f, e.off + 1500, SEEK_SET); const uint8_t z[64] = {1, 2, 3}; std::fwrite(z, 1, 64, f); std::fclose(f); }
    Open(); CHECK(Count(1, 9) == 5); Put(10); FlushCacheIfDirty(); Open(); CHECK(Count(1, 10) == 6 && g_cache.index.count(10));
    // the card is full: the run goes on from memory, says so once, and the file stays usable
    std::fclose(g_cache.f); g_cache.f = std::fopen("/dev/full", "r+b"); g_cache.path = "/dev/full";
    Put(11); FlushCacheIfDirty(); CHECK(!g_cache.writable); Put(12); FlushCacheIfDirty(); CHECK(Count(1, 12) == 8);
    Open(); CHECK(Count(1, 12) == 6);
    // a file of an older build has no check sums: still read
    { FILE* f = std::fopen(kPath, "r+b"); const uint32_t zero = 0; for (auto& kv : g_cache.index) { std::fseek(f, kv.second.off - 4, SEEK_SET); std::fwrite(&zero, 4, 1, f); } std::fclose(f); }
    Open(); CHECK(Count(1, 12) == 6);
    // the file is there and the card does not open it (a folder in its place): not started again as an empty one
    std::fclose(g_cache.f); g_cache.f = nullptr; std::remove(kPath); mkdir(kPath, 0777); Open(); CHECK(!g_cache.f && !g_cache.writable); Put(20); FlushCacheIfDirty();
    { struct stat st; CHECK(stat(kPath, &st) == 0 && S_ISDIR(st.st_mode)); }
    rmdir(kPath);
    // it opens and cannot be read to its end
    { FILE* f = std::fopen(kPath, "wb"); const char z[4096] = {}; std::fwrite(z, 1, sizeof z, f); std::fclose(f); }
    g_shortRead = true; Open(); g_shortRead = false; CHECK(!g_cache.f && !g_cache.writable && FileSize() == 4096);
    std::remove(kPath);
    std::printf("shader_cache_test: %s\n", g_bad ? "FAILED" : "PASS");
    std::fflush(stdout);
    _exit(g_bad ? 1 : 0);
}
