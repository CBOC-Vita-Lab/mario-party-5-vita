/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Host test of the disc image layer (vita/src/disc/mp5_dimg.c): the same bytes read through every container format must equal the plain ISO.
 *   disc_formats_test ref.iso [--gaps-differ] [--bench] [--truncate-test] label=path ...
 * ref.iso is a GameCube image built from the extracted tree (disc_fmt_gen.py, in /tmp only).  Each labelled image is opened with mp5_dimg_open and
 * compared with it: the system area, every file the FST lists (whole file, then random pieces that cross block boundaries), then random reads anywhere.
 * --gaps-differ: for an image of the real disc, whose padding between files (junk) is not zero in the dump: only the file ranges and the system area
 * are compared, not the gaps.  --bench: sequential read speed per image (MB/s of the plain disc), with the time spent decompressing.
 * Build and run: disc_formats_test.sh. */
#define _FILE_OFFSET_BITS 64
#define _GNU_SOURCE
#include "../vita/src/disc/mp5_dimg.h"
#include "../vita/src/vita_fst_check.h"

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static int g_fail;
static int g_nkit;   /* the NKit test image carries NKit's mark in the unused part of the disc header (0x200..0x20F): not a difference */
#define CHECK(c, ...) do { if (!(c)) { printf("  FAIL: "); printf(__VA_ARGS__); printf("\n"); ++g_fail; } } while (0)

typedef struct { int fd; } Fd;
static int fd_read(void* ctx, void* out, size_t n, uint64_t off)
{
    unsigned char* o = (unsigned char*) out;
    const int fd = ((Fd*) ctx)->fd;
    while (n) {
        const ssize_t r = pread(fd, o, n, (off_t) off);
        if (r < 0) return MP5_DIMG_IOERR;
        if (r == 0) return MP5_DIMG_EOF;
        o += r; off += (uint64_t) r; n -= (size_t) r;
    }
    return 0;
}
static uint64_t now_us(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t) t.tv_sec * 1000000u + (uint64_t) t.tv_nsec / 1000u; }

static uint64_t rng = 0x9E3779B97F4A7C15ull;
static uint64_t rnd(void) { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }

typedef struct { uint64_t off, len; } Range;
static Range* g_rng; static unsigned g_nr, g_cap;
static void add_range(uint64_t off, uint64_t len) { if (!len) return; if (g_nr == g_cap) { g_cap = g_cap ? g_cap * 2 : 1024; g_rng = (Range*) realloc(g_rng, g_cap * sizeof(Range)); } g_rng[g_nr].off = off; g_rng[g_nr].len = len; ++g_nr; }

static uint32_t be32(const unsigned char* p) { return mp5_fst_be32(p); }

/* the ranges that must match even when the padding differs: boot.bin .. fst, and every file */
static int collect_ranges(Mp5DImg* ref)
{
    unsigned char hdr[0x440], *fst;
    uint32_t fst_off, fst_sz, n, i, dol;
    if (mp5_dimg_read(ref, hdr, sizeof hdr, 0)) return -1;
    dol = be32(hdr + 0x420); fst_off = be32(hdr + 0x424); fst_sz = be32(hdr + 0x428);
    add_range(0, 0x2440);                       /* boot.bin, bi2.bin */
    add_range(0x2440, 0x1D000);                 /* apploader (it is smaller; the rest is padding that is zero in both) */
    add_range(dol, 0x1D0000);
    add_range(fst_off, fst_sz);
    fst = (unsigned char*) malloc(fst_sz);
    if (mp5_dimg_read(ref, fst, fst_sz, fst_off)) return -1;
    n = be32(fst + 8);
    for (i = 1; i < n; ++i) if (!fst[12 * i]) add_range(be32(fst + 12 * i + 4), be32(fst + 12 * i + 8));
    free(fst);
    return 0;
}

static int compare(Mp5DImg* ref, Mp5DImg* img, uint64_t off, size_t n, const char* what)
{
    static unsigned char *a, *b; static size_t cap;
    int ra, rb;
    if (cap < n) { a = (unsigned char*) realloc(a, n); b = (unsigned char*) realloc(b, n); cap = n; }
    ra = mp5_dimg_read(ref, a, n, off); rb = mp5_dimg_read(img, b, n, off);
    if (ra || rb) { CHECK(0, "%s: read at 0x%llX len %zu: ref %d image %d", what, (unsigned long long) off, n, ra, rb); return -1; }
    if (g_nkit && off < 0x210 && off + n > 0x200) { size_t k; for (k = 0x200; k < 0x210; ++k) if (k >= off && k < off + n) b[k - off] = a[k - off]; }
    if (memcmp(a, b, n)) {
        size_t i = 0; while (a[i] == b[i]) ++i;
        CHECK(0, "%s: bytes differ at 0x%llX (first difference %zu bytes in, len %zu)", what, (unsigned long long) off, i, n);
        return -1;
    }
    return 0;
}

static void test_image(Mp5DImg* ref, const char* label, const char* path, int gaps_differ, int bench)
{
    Fd f; struct stat st; Mp5DImg* img; Mp5DImgIO io; char why[200]; Mp5DImgOpen r; unsigned i, bad = 0, fails0 = (unsigned) g_fail;
    uint64_t t0, disc;
    g_nkit = !strncmp(label, "nkit", 4);
    f.fd = open(path, O_RDONLY);
    if (f.fd < 0 || fstat(f.fd, &st)) { CHECK(0, "%s: cannot open %s", label, path); return; }
    io.ctx = &f; io.read = fd_read;
    r = mp5_dimg_open(&img, &io, (uint64_t) st.st_size, 4u << 20, now_us, why, sizeof why);
    printf("%s: open -> %d (%s)\n", label, (int) r, why);
    CHECK(r == MP5_DIMG_OK, "%s did not open", label);
    if (r != MP5_DIMG_OK) { close(f.fd); return; }
    disc = mp5_dimg_disc_size(img);
    printf("  format %s, file %llu bytes, disc %llu bytes, block %u\n", mp5_dimg_format_name(mp5_dimg_format(img)), (unsigned long long) st.st_size, (unsigned long long) disc, (unsigned) mp5_dimg_block_size(img));
    CHECK(disc >= 0x1000000, "disc size");
    /* 1: every range whole, in one read */
    for (i = 0; i < g_nr && bad < 5; ++i) {
        if (g_rng[i].off + g_rng[i].len > disc) continue;
        if (compare(ref, img, g_rng[i].off, (size_t) g_rng[i].len, "range")) ++bad;
    }
    /* 2: random pieces inside the ranges (small, odd sizes, crossing blocks) */
    for (i = 0; i < 700 && bad < 5; ++i) {
        const Range* g = &g_rng[rnd() % g_nr];
        uint64_t len = 1 + rnd() % (rnd() % 8 ? 9000 : 700000), o;
        if (g->off + g->len > disc) continue;
        if (len > g->len) len = g->len;
        o = g->off + rnd() % (g->len - len + 1);
        if (compare(ref, img, o, (size_t) len, "piece")) ++bad;
    }
    /* 3: anywhere on the disc, when the padding is the same */
    if (!gaps_differ) {
        for (i = 0; i < 500 && bad < 5; ++i) {
            uint64_t len = 1 + rnd() % (rnd() % 8 ? 70000 : 3000000), o;
            if (len > disc) len = disc;
            o = rnd() % (disc - len + 1);
            if (compare(ref, img, o, (size_t) len, "anywhere")) ++bad;
        }
        /* the very end, and one byte past it */
        { const uint64_t rs = mp5_dimg_disc_size(ref), last = (disc < rs ? disc : rs) - 1; if (compare(ref, img, last, 1, "last byte")) ++bad; }   /* (a CISO ends on a block boundary, past the disc) */
    }
    { unsigned char b; CHECK(mp5_dimg_read(img, &b, 1, disc) == MP5_DIMG_EOF || disc == 0, "a read at the end must report the end"); }
    { unsigned char b[16]; CHECK(mp5_dimg_read(img, b, 16, disc - 8) == MP5_DIMG_EOF, "a read across the end must fail"); }
    if (bench) {
        static unsigned char buf[1u << 20];
        uint64_t bytes = 0; Mp5DImgStats s0, s1; double sec;
        mp5_dimg_stats(img, &s0);
        t0 = now_us();
        for (i = 0; i < g_nr; ++i) {
            uint64_t o = g_rng[i].off, e = o + g_rng[i].len;
            if (e > disc) continue;
            while (o < e) { size_t n = e - o > sizeof buf ? sizeof buf : (size_t) (e - o); if (mp5_dimg_read(img, buf, n, o)) { CHECK(0, "bench read"); break; } o += n; bytes += n; }
        }
        sec = (double) (now_us() - t0) / 1e6;
        mp5_dimg_stats(img, &s1);
        printf("  BENCH %s: %.1f MiB of file data in %.2f s = %.1f MiB/s (decompress %.2f s = %.1f MiB/s decoded, %u blocks)\n", label, (double) bytes / 1048576.0, sec, (double) bytes / 1048576.0 / sec,
               (double) (s1.decode_us - s0.decode_us) / 1e6, (double) (s1.decoded_bytes - s0.decoded_bytes) / 1048576.0 / ((double) (s1.decode_us - s0.decode_us) / 1e6 + 1e-9), s1.block_loads - s0.block_loads);
    }
    if (bench) {   /* random 64 KiB reads inside files, cold: what a game that loads many small files sees (1 block decoded per read) */
        static unsigned char buf[65536];
        unsigned n = 0, k; uint64_t t1; Mp5DImgStats s2, s3;
        rng = 12345;
        mp5_dimg_stats(img, &s2);
        t1 = now_us();
        for (k = 0; k < 300; ++k) {
            const Range* g = &g_rng[rnd() % g_nr];
            uint64_t o; size_t len = sizeof buf;
            if (g->off + g->len > disc || g->len < len) continue;
            o = g->off + rnd() % (g->len - len + 1);
            if (mp5_dimg_read(img, buf, len, o)) { CHECK(0, "bench random read"); break; }
            ++n;
        }
        mp5_dimg_stats(img, &s3);
        printf("  BENCH-RANDOM %s: %u reads of 64 KiB at random = %.2f ms each (%.1f blocks decoded per read, %.2f ms decoding per read)\n", label, n, (double) (now_us() - t1) / 1000.0 / (n ? n : 1),
               (double) (s3.block_loads - s2.block_loads) / (n ? n : 1), (double) (s3.decode_us - s2.decode_us) / 1000.0 / (n ? n : 1));
    }
    printf("  %s\n", g_fail == (int) fails0 ? "OK" : "FAILED");
    mp5_dimg_close(img);
    close(f.fd);
}

/* a truncated copy of an image must be refused (containers) or leave the FST check to find it (ISO) */
static void truncate_test(const char* label, const char* path)
{
    char tmp[300]; Fd f; struct stat st; Mp5DImg* img = NULL; Mp5DImgIO io; char why[200]; Mp5DImgOpen r; uint64_t cut;
    int src = open(path, O_RDONLY), dst; unsigned char* buf = (unsigned char*) malloc(1u << 20); uint64_t left;
    if (src < 0 || fstat(src, &st)) { CHECK(0, "truncate: cannot open %s", path); return; }
    cut = (uint64_t) st.st_size * 7 / 10;
    snprintf(tmp, sizeof tmp, "/tmp/disc_setup/trunc.bin");
    dst = open(tmp, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    for (left = cut; left;) { size_t n = left > (1u << 20) ? (1u << 20) : (size_t) left; ssize_t g = read(src, buf, n); if (g <= 0) break; if (write(dst, buf, (size_t) g) != g) break; left -= (uint64_t) g; }
    close(dst); close(src); free(buf);
    f.fd = open(tmp, O_RDONLY); io.ctx = &f; io.read = fd_read;
    r = mp5_dimg_open(&img, &io, cut, 4u << 20, NULL, why, sizeof why);
    printf("%s truncated to 70%%: open -> %d (%s)\n", label, (int) r, why);
    if (!strcmp(label, "iso") || !strcmp(label, "nkit")) CHECK(r == MP5_DIMG_OK, "a cut ISO opens (the FST check finds it)");
    else CHECK(r == MP5_DIMG_E_TRUNCATED, "a cut %s must be reported as truncated", label);
    mp5_dimg_close(img); close(f.fd); remove(tmp);
}

int main(int argc, char** argv)
{
    Fd rf; struct stat st; Mp5DImg* ref; Mp5DImgIO io; char why[200]; int gaps = 0, bench = 0, trunc = 0, i;
    if (argc >= 4 && !strcmp(argv[1], "--whole")) {     /* synthetic discs: every byte, from a plain file to each image */
        Fd pf; struct stat ps; Mp5DImg* ref2; Mp5DImgIO pio; uint64_t o; unsigned k;
        pf.fd = open(argv[2], O_RDONLY); fstat(pf.fd, &ps); pio.ctx = &pf; pio.read = fd_read;
        mp5_dimg_open(&ref2, &pio, (uint64_t) ps.st_size, 0, NULL, why, sizeof why);
        for (i = 3; i < argc; ++i) {
            Fd f; struct stat st2; Mp5DImg* img; Mp5DImgIO io2; Mp5DImgOpen r; unsigned fails0 = (unsigned) g_fail;
            f.fd = open(argv[i], O_RDONLY); fstat(f.fd, &st2); io2.ctx = &f; io2.read = fd_read;
            r = mp5_dimg_open(&img, &io2, (uint64_t) st2.st_size, 1u << 20, NULL, why, sizeof why);
            printf("%s: open -> %d (%s)\n", argv[i], (int) r, why);
            CHECK(r == MP5_DIMG_OK, "open");
            if (r != MP5_DIMG_OK) continue;
            CHECK(mp5_dimg_disc_size(img) == (uint64_t) ps.st_size, "disc size %llu != %llu", (unsigned long long) mp5_dimg_disc_size(img), (unsigned long long) ps.st_size);
            for (o = 0; o < (uint64_t) ps.st_size; o += 4096) if (compare(ref2, img, o, 4096, "whole")) break;
            for (k = 0; k < 3000; ++k) { uint64_t len = 1 + rnd() % 70000, at; if (len > (uint64_t) ps.st_size) len = (uint64_t) ps.st_size; at = rnd() % ((uint64_t) ps.st_size - len + 1); if (compare(ref2, img, at, (size_t) len, "random")) break; }
            printf("  %s\n", g_fail == (int) fails0 ? "OK" : "FAILED");
            mp5_dimg_close(img);
        }
        printf("%s\n", g_fail ? "SOME TESTS FAILED" : "ALL PASSED");
        return g_fail ? 1 : 0;
    }
    if (argc < 3) { fprintf(stderr, "usage: %s ref.iso [--gaps-differ] [--bench] [--truncate-test] label=path ...\n", argv[0]); return 2; }
    rf.fd = open(argv[1], O_RDONLY);
    if (rf.fd < 0 || fstat(rf.fd, &st)) { fprintf(stderr, "cannot open %s\n", argv[1]); return 2; }
    io.ctx = &rf; io.read = fd_read;
    if (mp5_dimg_open(&ref, &io, (uint64_t) st.st_size, 0, NULL, why, sizeof why) != MP5_DIMG_OK) { fprintf(stderr, "reference is not a disc image: %s\n", why); return 2; }
    if (collect_ranges(ref)) { fprintf(stderr, "reference FST unreadable\n"); return 2; }
    setvbuf(stdout, NULL, _IOLBF, 0);
    printf("reference %s: %u ranges to compare\n", argv[1], g_nr);
    for (i = 2; i < argc; ++i) { if (!strcmp(argv[i], "--gaps-differ")) gaps = 1; else if (!strcmp(argv[i], "--bench")) bench = 1; else if (!strcmp(argv[i], "--truncate-test")) trunc = 1; }
    for (i = 2; i < argc; ++i) {
        char* eq;
        if (!strncmp(argv[i], "--", 2)) continue;
        eq = strchr(argv[i], '=');
        if (!eq) continue;
        *eq = 0;
        if (trunc) truncate_test(argv[i], eq + 1); else test_image(ref, argv[i], eq + 1, gaps && !strncmp(argv[i], "real", 4), bench);
    }
    mp5_dimg_close(ref);
    printf("%s\n", g_fail ? "SOME TESTS FAILED" : "ALL PASSED");
    return g_fail ? 1 : 0;
}
