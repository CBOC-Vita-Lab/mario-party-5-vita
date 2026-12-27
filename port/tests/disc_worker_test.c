/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Host test of the disc thread (vita/src/disc/mp5_dworker.c): requests posted from the "game" thread are served on the disc thread, in order, with the bytes of the plain disc;
 * read-ahead runs when idle; a "Try again" question raised on the disc thread is asked on the game thread and its answer comes back.
 * usage: disc_worker_test <compressed image> <plain iso> */
#define _FILE_OFFSET_BITS 64
#define _GNU_SOURCE
#include "../vita/src/disc/mp5_dimg.h"
#include "../vita/src/disc/mp5_dworker.h"

#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int g_fail;
#define CHECK(c, ...) do { if (!(c)) { printf("  FAIL: "); printf(__VA_ARGS__); printf("\n"); ++g_fail; } } while (0)

typedef struct { int fd; } Fd;
static int fd_read(void* ctx, void* out, size_t n, uint64_t off)
{
    unsigned char* o = (unsigned char*) out;
    while (n) { const ssize_t r = pread(((Fd*) ctx)->fd, o, n, (off_t) off); if (r < 0) return MP5_DIMG_IOERR; if (r == 0) return MP5_DIMG_EOF; o += r; off += (uint64_t) r; n -= (size_t) r; }
    return 0;
}
static Mp5DImg* open_img(const char* path, Fd* f)
{
    struct stat st; Mp5DImg* img = NULL; Mp5DImgIO io; char why[200];
    f->fd = open(path, O_RDONLY);
    if (f->fd < 0 || fstat(f->fd, &st)) return NULL;
    io.ctx = f; io.read = fd_read;
    if (mp5_dimg_open(&img, &io, (uint64_t) st.st_size, 4u << 20, NULL, why, sizeof why) != MP5_DIMG_OK) { printf("open %s: %s\n", path, why); return NULL; }
    return img;
}

static Mp5DImg* g_img;
static int w_read(void* ctx, void* out, size_t n, uint64_t off) { (void) ctx; return mp5_dimg_read(g_img, out, n, off); }
static int g_prefetches;
static int w_prefetch(void* ctx, uint64_t off) { (void) ctx; ++g_prefetches; return mp5_dimg_prefetch(g_img, off); }

/* ---- the question hand-off ---- */
static Mp5DWorker* g_w2;
static int g_questions, g_asked, g_answers[4], g_ask_thread_is_main;
static pthread_t g_main;
static int q_read(void* ctx, void* out, size_t n, uint64_t off)
{
    int k;
    (void) ctx; (void) off;
    for (k = 0; k < g_questions; ++k) if (!mp5_dw_ask(g_w2, "card not answering")) return MP5_DIMG_IOERR;
    memset(out, 0x5A, n);
    return 0;
}
static int q_ask(void* ctx, const char* d)
{
    (void) ctx; (void) d;
    g_ask_thread_is_main = pthread_equal(pthread_self(), g_main);
    return g_answers[g_asked++ % 4];
}

int main(int argc, char** argv)
{
    Fd fa, fb; Mp5DImg* ref; Mp5DWConfig c; Mp5DWorker* w; static Mp5DWReq rq[300]; static unsigned char* buf[300];
    uint64_t r64 = 88172645463325252ull; int i, bad = 0;
    if (argc < 3) return 2;
    g_main = pthread_self();
    g_img = open_img(argv[1], &fa); ref = open_img(argv[2], &fb);
    if (!g_img || !ref) { printf("cannot open the images\n"); return 2; }
    memset(&c, 0, sizeof c);
    c.read = w_read; c.prefetch = w_prefetch;
    w = mp5_dw_start(&c);
    CHECK(w != NULL, "start");
    /* 300 asynchronous reads of random sizes, posted at once, then collected in order */
    for (i = 0; i < 300; ++i) {
        size_t n; uint64_t off;
        r64 ^= r64 << 13; r64 ^= r64 >> 7; r64 ^= r64 << 17;
        n = 1 + (size_t) (r64 % (i % 7 == 0 ? 600000 : 40000));
        off = (r64 >> 20) % (mp5_dimg_disc_size(ref) - n);
        buf[i] = (unsigned char*) malloc(n);
        rq[i].out = buf[i]; rq[i].n = n; rq[i].off = off;
        mp5_dw_post(w, &rq[i]);
    }
    for (i = 0; i < 300; ++i) {
        static unsigned char* want; static size_t cap;
        const int r = mp5_dw_wait(w, &rq[i]);
        if (cap < rq[i].n) { want = (unsigned char*) realloc(want, rq[i].n); cap = rq[i].n; }
        CHECK(r == 0, "request %d result %d", i, r);
        if (mp5_dimg_read(ref, want, rq[i].n, rq[i].off) || memcmp(want, buf[i], rq[i].n)) { CHECK(0, "request %d: bytes differ (at 0x%llX, %zu bytes)", i, (unsigned long long) rq[i].off, rq[i].n); ++bad; }
        free(buf[i]);
    }
    CHECK(rq[299].state == 3, "all done");
    /* a sequential reader: after the reads stop the thread reads ahead */
    {
        unsigned char tmp[4096]; Mp5DWReq q; Mp5DImgStats s0, s1;
        const uint64_t at = 300ull << 20;
        memset(&q, 0, sizeof q); q.out = tmp; q.n = sizeof tmp; q.off = at;
        mp5_dw_post(w, &q); mp5_dw_wait(w, &q);
        mp5_dimg_stats(g_img, &s0);
        usleep(150000);                      /* idle: the next block is decoded */
        mp5_dimg_stats(g_img, &s1);
        printf("  read-ahead: %d prefetch calls, blocks loaded %u -> %u (compressed: %s)\n", g_prefetches, s0.block_loads, s1.block_loads, mp5_dimg_block_size(g_img) ? "yes" : "no");
        CHECK(g_prefetches > 0, "the idle thread must try to read ahead");
        if (mp5_dimg_block_size(g_img)) CHECK(s1.block_loads > s0.block_loads, "read-ahead decodes the next block(s)");
        { /* and the read that follows is served from the cache */
            Mp5DWReq q2; unsigned char tmp2[4096];
            memset(&q2, 0, sizeof q2); q2.out = tmp2; q2.n = sizeof tmp2; q2.off = at + sizeof tmp;
            mp5_dw_post(w, &q2); mp5_dw_wait(w, &q2);
            CHECK(q2.result == 0, "the follow-up read");
        }
    }
    mp5_dw_stop(w);
    /* "Try again" handed to the game thread: two questions, answered yes, yes */
    memset(&c, 0, sizeof c);
    c.read = q_read; c.ask_ui = q_ask;
    g_answers[0] = 1; g_answers[1] = 1; g_answers[2] = 0; g_answers[3] = 0; g_questions = 2;
    g_w2 = mp5_dw_start(&c);
    {
        unsigned char tmp[64]; Mp5DWReq q;
        memset(&q, 0, sizeof q); q.out = tmp; q.n = sizeof tmp;
        mp5_dw_post(g_w2, &q);
        CHECK(mp5_dw_wait(g_w2, &q) == 0, "after two 'try again' answers the read goes through");
        CHECK(g_asked == 2 && g_ask_thread_is_main, "asked %d times, on the game thread: %d", g_asked, g_ask_thread_is_main);
        CHECK(tmp[0] == 0x5A, "data");
        g_asked = 0; g_answers[0] = 1; g_answers[1] = 0;            /* yes, then Exit */
        memset(&q, 0, sizeof q); q.out = tmp; q.n = sizeof tmp;
        mp5_dw_post(g_w2, &q);
        CHECK(mp5_dw_wait(g_w2, &q) < 0, "answering Exit makes the read fail");
    }
    mp5_dw_stop(g_w2);
    mp5_dimg_close(g_img); mp5_dimg_close(ref);
    printf("%s\n", g_fail ? "SOME TESTS FAILED" : "WORKER ALL PASSED");
    return g_fail ? 1 : 0;
}
