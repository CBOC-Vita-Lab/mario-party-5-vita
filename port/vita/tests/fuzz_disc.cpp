/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Fuzz harness of the on-Vita disc image readers (src/disc/): ISO / NKit, CISO, GCZ, WIA, RVZ (zstd / lzma / lzma2 / bzip2 / none, RVZ packing), the finder's
 * judge (header + FST walk) and the converter core.  The input IS the file.  Driver: net/tests/fuzz_common.h (coverage-guided mutation, ASan + UBSan).
 * Build and run: fuzz_disc_build.sh, fuzz_disc_run.sh.  Seeds: tests/disc_fuzz_seeds.py (synthetic 128 KiB discs).  Nothing may crash, hang, or touch memory
 * out of bounds; every damaged file ends as an error code, never as data. */
#include "../../net/tests/fuzz_common.h"
extern "C" {
#include "../src/disc/mp5_dimg.h"
#include "../src/disc/mp5_dfind.h"
#include "../src/disc/mp5_dconv.h"
}
#include <time.h>

struct Mem { const uint8_t* p; size_t n; };
static int mem_read(void* ctx, void* out, size_t n, uint64_t off) {
    const Mem* m = (const Mem*)ctx;
    if (off > m->n || n > m->n - (size_t)off) return MP5_DIMG_EOF;
    memcpy(out, m->p + off, n);
    return 0;
}

/* finder ops over one in-memory file */
struct FOps { Mem m; };
static int f_list(void*, const char*, Mp5DFindEmit, void*) { return -1; }
static int f_open(void* c, const char*, Mp5DImgIO* io, uint64_t* size, void** h) { FOps* f = (FOps*)c; io->ctx = &f->m; io->read = mem_read; *size = f->m.n; *h = f; return 0; }
static void f_close(void*, void*) {}

/* converter sink in memory */
struct Sink { std::vector<uint8_t> buf; uint64_t have; uint64_t freeb; int aborts; uint64_t steps; };
static uint64_t s_free(void* c) { return ((Sink*)c)->freeb; }
static int s_open(void* c, uint64_t* have, void** h) { Sink* s = (Sink*)c; *have = s->have; *h = s; return 0; }
static int s_write(void* c, void*, const void* d, size_t n, uint64_t off) { Sink* s = (Sink*)c; if (off + n > s->buf.size()) return -1; memcpy(&s->buf[off], d, n); return 0; }
static int s_fin(void*, void*) { return 0; }
static void s_keep(void*, void*) {}
static int s_prog(void* c, uint64_t, uint64_t) { Sink* s = (Sink*)c; return ++s->steps > 5000 ? 1 : 0; }

static double now_s() { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec / 1e9; }

static void one(const uint8_t* d, size_t n) {
    const double t0 = now_s();
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n && i < 256; i++) h = (h ^ d[i]) * 16777619u;     /* a few "random" numbers that depend on the input only */
    Mem m = { d, n };
    Mp5DImgIO io = { &m, mem_read };
    char why[160];
    Mp5DImg* img = NULL;
    const uint64_t caches[] = { 0, 64u << 10, 1u << 20 };
    Mp5DImgOpen r = mp5_dimg_open(&img, &io, n, caches[h % 3], NULL, why, sizeof why);
    if (r == MP5_DIMG_OK) {
        const uint64_t ds = mp5_dimg_disc_size(img);
        uint8_t buf[70000];
        uint32_t x = h | 1;
        auto next = [&]() { x ^= x << 13; x ^= x >> 17; x ^= x << 5; return x; };
        mp5_dimg_read(img, buf, 0x440, 0);
        if (ds) {
            for (int i = 0; i < 24; i++) {
                const uint64_t off = ((uint64_t)next() << 16 ^ next()) % ds;
                const size_t len = 1 + next() % sizeof buf;
                mp5_dimg_read(img, buf, len, off);
                if (i % 4 == 0) mp5_dimg_prefetch(img, off + len);
            }
            mp5_dimg_read(img, buf, 1, ds - 1);
            mp5_dimg_read(img, buf, 2, ds - 1);         /* past the end: EOF */
            if (ds <= (8u << 20)) {                      /* a sequential pass over a small disc, as the converter and a movie do */
                for (uint64_t off = 0; off < ds; off += 0x7000) { size_t l = ds - off > 0x7000 ? 0x7000 : (size_t)(ds - off); if (mp5_dimg_read(img, buf, l, off) < 0) break; }
            }
        }
        mp5_dimg_block_size(img); mp5_dimg_method(img); mp5_dconv_recommended(img);
        Mp5DImgStats st; mp5_dimg_stats(img, &st);
        /* the converter, when the disc is small enough to finish quickly */
        if (ds && ds <= (4u << 20)) {
            Sink s; s.buf.assign((size_t)ds, 0); s.have = (h & 4) ? 0 : (uint64_t)(next() % (ds + 4096)); s.freeb = (h & 8) ? UINT64_MAX : ds + MP5_CONV_MARGIN + (next() & 0xFFFF); s.aborts = 0; s.steps = 0;
            Mp5DConvOps ops; memset(&ops, 0, sizeof ops);
            ops.ctx = &s; ops.free_bytes = s_free; ops.open_tmp = s_open; ops.write = s_write; ops.finish = s_fin; ops.close_keep = s_keep; ops.progress = s_prog;
            uint64_t need = 0;
            mp5_dconv_run(img, &ops, &need);
        }
        mp5_dimg_close(img);
    }
    /* the finder: container, game id, FST walk */
    {
        FOps f; f.m = m;
        Mp5DFindOps ops = { &f, f_list, f_open, f_close };
        Mp5DFound out;
        mp5_dfind_judge(&ops, "ux0:data/mp5/fuzz.iso", &out);
    }
    if (now_s() - t0 > 5.0) { fprintf(stderr, "fuzz: one input took %.1f s (slow)\n", now_s() - t0); abort(); }
}

int main(int argc, char** argv) {
    std::vector<Bytes> seeds;    /* the seeds come from the corpus directory (-c): tests/disc_fuzz_seeds.py makes them */
    return fuzz_main(argc, argv, "disc", one, seeds);
}
