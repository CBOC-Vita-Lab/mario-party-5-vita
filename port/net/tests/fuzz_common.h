/* M5-3 wire fuzzing: shared driver. A small coverage-guided mutation fuzzer for the host harnesses fuzz_core / fuzz_hub / fuzz_svc / fuzz_auth.
 * libFuzzer is not available on the build machine (clang has no compiler-rt), so this is the "deterministic mutation driver" fallback:
 *   - the engine's translation units are compiled with gcc -fsanitize-coverage=trace-pc (edge feedback, hashed 64K map, AFL style),
 *     the harness itself without it; everything runs under -fsanitize=address,undefined -fno-sanitize-recover=all;
 *   - a seed corpus (built by each harness from valid packets, plus optional files from a directory) is mutated with a seeded PRNG (bit flips,
 *     interesting values, block insert/delete/copy, splices, havoc); an input that reaches a new edge joins the corpus;
 *   - everything is deterministic for a given (seed, execs) pair on a given binary: the PRNG is xorshift, time is virtual (see fuzz_net_env.h);
 *   - a crash (ASan/UBSan abort, SIGSEGV, SIGABRT, SIGALRM hang) first writes the current input to <crashdir>/crash-<target>-<n>.bin (replay: `fuzz_x file`).
 * Usage: fuzz_x [-n execs=1000000] [-t seconds=600] [-s seed=1] [-c corpusdir] [-o crashdir=.] [-m maxlen=2048] [-q] | fuzz_x FILE...  (replay)
 * Exit code 0 when the budget ran out without a crash. */
#ifndef MP5_FUZZ_COMMON_H
#define MP5_FUZZ_COMMON_H

#include <dirent.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include <string>
#include <vector>

typedef std::vector<uint8_t> Bytes;

/* ---- coverage (edge map) ------------------------------------------------------------------------------------------------- */
static uint8_t g_cov[65536];
static uint8_t g_virgin[65536];
static uintptr_t g_prev_pc;
extern "C" __attribute__((no_sanitize("address", "undefined"), noinline)) void __sanitizer_cov_trace_pc(void) {
    uintptr_t pc = (uintptr_t)__builtin_return_address(0);
    uintptr_t h = (pc >> 1) ^ (g_prev_pc << 1);
    g_cov[(h ^ (h >> 16)) & 0xFFFF]++;
    g_prev_pc = pc >> 1;
}

/* ---- PRNG ------------------------------------------------------------------------------------------------------------------- */
static uint64_t g_rng = 88172645463325252ull;
static inline uint64_t rnd64() { g_rng ^= g_rng << 13; g_rng ^= g_rng >> 7; g_rng ^= g_rng << 17; return g_rng; }
static inline uint32_t rnd(uint32_t n) { return n ? (uint32_t)(rnd64() % n) : 0; }

/* ---- crash handling ------------------------------------------------------------------------------------------------------ */
static const uint8_t* g_cur = NULL;
static size_t g_cur_len = 0;
static const char* g_target = "x";
static std::string g_crashdir = ".";
static int g_crash_written = 0;
static void write_crash(void) {
    if (g_crash_written || !g_cur) return;
    g_crash_written = 1;
    char path[512];
    snprintf(path, sizeof path, "%s/crash-%s-%d.bin", g_crashdir.c_str(), g_target, (int)getpid());
    FILE* f = fopen(path, "wb");
    if (f) { fwrite(g_cur, 1, g_cur_len, f); fclose(f); fprintf(stderr, "fuzz: input (%zu bytes) saved to %s\n", g_cur_len, path); }
}
extern "C" void __sanitizer_set_death_callback(void (*)(void));
static void on_signal(int sig) {
    fprintf(stderr, "fuzz: signal %d (%s)\n", sig, sig == SIGALRM ? "hang: one input ran over the time limit" : "crash");
    write_crash();
    _exit(sig == SIGALRM ? 98 : 99);
}

/* ---- mutation ----------------------------------------------------------------------------------------------------------------- */
static const uint8_t kInt8[] = {0, 1, 2, 3, 4, 7, 8, 15, 16, 31, 32, 63, 64, 100, 127, 128, 129, 200, 254, 255};
static const uint32_t kInt32[] = {0, 1, 2, 0x7F, 0x80, 0xFF, 0x100, 0x7FFF, 0x8000, 0xFFFF, 0x10000, 0x7FFFFFFF, 0x80000000u, 0xFFFFFFFFu, 0xFFFFFFFEu, 0x7FFFFFFEu,
                                  1023, 1024, 1025, 4095, 4096, 4097, 65535, 65536};

static void mutate_once(Bytes& b, const std::vector<Bytes>& corpus, size_t maxlen) {
    size_t n = b.size();
    switch (rnd(14)) {
    case 0: if (n) b[rnd((uint32_t)n)] ^= (uint8_t)(1u << rnd(8)); break;
    case 1: if (n) b[rnd((uint32_t)n)] = (uint8_t)rnd64(); break;
    case 2: if (n) b[rnd((uint32_t)n)] = kInt8[rnd(sizeof kInt8)]; break;
    case 3: if (n >= 4) { uint32_t v = kInt32[rnd(sizeof kInt32 / 4)]; size_t p = rnd((uint32_t)(n - 3)); for (int i = 0; i < 4; i++) b[p + i] = (uint8_t)(v >> (8 * i)); } break;
    case 4: if (n >= 2) { uint16_t v = (uint16_t)kInt32[rnd(sizeof kInt32 / 4)]; size_t p = rnd((uint32_t)(n - 1)); b[p] = (uint8_t)v; b[p + 1] = (uint8_t)(v >> 8); } break;
    case 5: if (n) { size_t p = rnd((uint32_t)n); b[p] = (uint8_t)(b[p] + (int)rnd(35) - 17); } break; /* small arithmetic */
    case 6: if (n < maxlen) { size_t l = 1 + rnd(16); if (n + l > maxlen) l = maxlen - n; size_t p = rnd((uint32_t)n + 1); Bytes ins(l); for (auto& x : ins) x = (uint8_t)rnd64(); b.insert(b.begin() + p, ins.begin(), ins.end()); } break;
    case 7: if (n > 1) { size_t l = 1 + rnd((uint32_t)(n > 32 ? 32 : n - 1)); size_t p = rnd((uint32_t)(n - l + 1)); b.erase(b.begin() + p, b.begin() + p + l); } break;
    case 8: if (n > 1 && n < maxlen) { size_t l = 1 + rnd((uint32_t)(n > 32 ? 32 : n)); if (n + l > maxlen) break; size_t from = rnd((uint32_t)(n - l + 1)), to = rnd((uint32_t)n + 1); Bytes c(b.begin() + from, b.begin() + from + l); b.insert(b.begin() + to, c.begin(), c.end()); } break;
    case 9: if (!corpus.empty()) { const Bytes& o = corpus[rnd((uint32_t)corpus.size())]; if (!o.empty() && n) { size_t l = 1 + rnd((uint32_t)(o.size() > 48 ? 48 : o.size())); size_t from = rnd((uint32_t)(o.size() - l + 1)), to = rnd((uint32_t)n); for (size_t i = 0; i < l && to + i < n; i++) b[to + i] = o[from + i]; } } break;
    case 10: if (!corpus.empty()) { const Bytes& o = corpus[rnd((uint32_t)corpus.size())]; if (!o.empty() && n) { size_t cut = rnd((uint32_t)n), ocut = rnd((uint32_t)o.size()); Bytes nb(b.begin(), b.begin() + cut); nb.insert(nb.end(), o.begin() + ocut, o.end()); if (nb.size() > maxlen) nb.resize(maxlen); b.swap(nb); } } break;
    case 11: if (n >= 2) { size_t p = rnd((uint32_t)(n - 1)); std::swap(b[p], b[p + 1]); } break;
    case 12: if (n) { size_t p = rnd((uint32_t)n), l = 1 + rnd(8); for (size_t i = 0; i < l && p + i < n; i++) b[p + i] = 0; } break;
    default: if (n) { size_t p = rnd((uint32_t)n), l = 1 + rnd(8); uint8_t v = (uint8_t)rnd64(); for (size_t i = 0; i < l && p + i < n; i++) b[p + i] = v; } break;
    }
    if (b.size() > maxlen) b.resize(maxlen);
}

static void mutate(Bytes& b, const std::vector<Bytes>& corpus, size_t maxlen) {
    int k = 1 + (int)rnd(rnd(4) == 0 ? 8 : 3);
    for (int i = 0; i < k; i++) mutate_once(b, corpus, maxlen);
    if (b.empty()) b.push_back((uint8_t)rnd64());
}

/* ---- the run loop -------------------------------------------------------------------------------------------------------------- */
typedef void (*OneInput)(const uint8_t* data, size_t len);

static bool read_file(const std::string& p, Bytes* out) {
    FILE* f = fopen(p.c_str(), "rb");
    if (!f) return false;
    out->clear();
    uint8_t buf[4096];
    size_t k;
    while ((k = fread(buf, 1, sizeof buf, f)) > 0) out->insert(out->end(), buf, buf + k);
    fclose(f);
    return true;
}

static int run_one(OneInput fn, const Bytes& in, bool* newcov) {
    memset(g_cov, 0, sizeof g_cov);
    g_prev_pc = 0;
    g_cur = in.data(); g_cur_len = in.size();
    alarm(60);
    fn(in.data(), in.size());
    alarm(0);
    bool nc = false;
    for (size_t i = 0; i < sizeof g_cov; i++) if (g_cov[i] && !g_virgin[i]) { g_virgin[i] = 1; nc = true; }
    if (newcov) *newcov = nc;
    return 0;
}

static int fuzz_main(int argc, char** argv, const char* target, OneInput fn, const std::vector<Bytes>& seeds) {
    g_target = target;
    uint64_t execs = 1000000, seed = 1;
    double secs = 600;
    size_t maxlen = 2048;
    std::string corpus_dir;
    bool quiet = false;
    std::vector<std::string> files;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a == "-n" && i + 1 < argc) execs = strtoull(argv[++i], 0, 10);
        else if (a == "-t" && i + 1 < argc) secs = atof(argv[++i]);
        else if (a == "-s" && i + 1 < argc) seed = strtoull(argv[++i], 0, 10);
        else if (a == "-c" && i + 1 < argc) corpus_dir = argv[++i];
        else if (a == "-o" && i + 1 < argc) g_crashdir = argv[++i];
        else if (a == "-m" && i + 1 < argc) maxlen = (size_t)atol(argv[++i]);
        else if (a == "-q") quiet = true;
        else files.push_back(a);
    }
    signal(SIGSEGV, on_signal); signal(SIGILL, on_signal); signal(SIGTRAP, on_signal); signal(SIGABRT, on_signal); signal(SIGBUS, on_signal); signal(SIGFPE, on_signal); signal(SIGALRM, on_signal);
    __sanitizer_set_death_callback(write_crash);
    if (!files.empty()) { /* replay */
        for (auto& f : files) {
            Bytes b;
            if (!read_file(f, &b)) { fprintf(stderr, "cannot read %s\n", f.c_str()); return 2; }
            run_one(fn, b, NULL);
            printf("replayed %s (%zu bytes): no crash\n", f.c_str(), b.size());
        }
        return 0;
    }
    g_rng = 88172645463325252ull ^ (seed * 0x9E3779B97F4A7C15ull);
    if (!g_rng) g_rng = 1;
    std::vector<Bytes> corpus;
    uint64_t done = 0;
    for (const Bytes& s : seeds) { bool nc; run_one(fn, s, &nc); done++; corpus.push_back(s); }
    if (!corpus_dir.empty()) {
        if (DIR* d = opendir(corpus_dir.c_str())) {
            while (dirent* e = readdir(d)) {
                if (e->d_name[0] == '.') continue;
                Bytes b;
                if (read_file(corpus_dir + "/" + e->d_name, &b) && !b.empty()) { bool nc; run_one(fn, b, &nc); done++; corpus.push_back(b); }
            }
            closedir(d);
        }
    }
    if (corpus.empty()) corpus.push_back(Bytes(8, 0));
    size_t seed_n = corpus.size();
    struct timespec t0; clock_gettime(CLOCK_MONOTONIC, &t0);
    auto elapsed = [&]() { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double)(t.tv_sec - t0.tv_sec) + (t.tv_nsec - t0.tv_nsec) / 1e9; };
    uint64_t last_print = 0;
    while (done < execs) {
        Bytes b = corpus[rnd((uint32_t)corpus.size())];
        if (rnd(8) == 0 && corpus.size() > 1) b = corpus[rnd((uint32_t)seed_n)]; /* keep drawing from the seeds */
        mutate(b, corpus, maxlen);
        bool nc;
        run_one(fn, b, &nc);
        done++;
        if (nc) { corpus.push_back(b); if (!corpus_dir.empty()) { char p[600]; snprintf(p, sizeof p, "%s/id-%s-%llu", corpus_dir.c_str(), target, (unsigned long long)done); FILE* f = fopen(p, "wb"); if (f) { fwrite(b.data(), 1, b.size(), f); fclose(f); } } }
        if ((done & 1023) == 0) {
            double el = elapsed();
            if (el > secs) break;
            if (!quiet && done - last_print >= 50000) {
                last_print = done;
                size_t cov = 0; for (size_t i = 0; i < sizeof g_virgin; i++) cov += g_virgin[i];
                fprintf(stderr, "[%s] %llu execs, %.0f s, corpus %zu, edges %zu\n", target, (unsigned long long)done, el, corpus.size(), cov);
            }
        }
    }
    size_t cov = 0; for (size_t i = 0; i < sizeof g_virgin; i++) cov += g_virgin[i];
    printf("FUZZ %s: %llu execs in %.1f s (seed %llu), corpus %zu, edges %zu, no crash\n", target, (unsigned long long)done, elapsed(), (unsigned long long)seed, corpus.size(), cov);
    return 0;
}

#endif
