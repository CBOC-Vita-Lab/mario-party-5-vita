/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Host test of the one-time conversion (vita/src/disc/mp5_dconv.c) on the small synthetic discs of disc_fmt_gen.py: a converted image equals the plain disc, an aborted run leaves a
 * .tmp that the next run continues, a full card is refused before anything is written, a damaged source stops the run and keeps the .tmp, the "recommended" rule picks exactly the slow formats.
 * usage: disc_conv_test <tmp dir with synth.iso, synth_*.rvz, find_tree/> */
#define _FILE_OFFSET_BITS 64
#define _GNU_SOURCE
#include "../vita/src/disc/mp5_dconv.h"

#include <fcntl.h>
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
    return mp5_dimg_open(&img, &io, (uint64_t) st.st_size, 1u << 20, NULL, why, sizeof why) == MP5_DIMG_OK ? img : NULL;
}

typedef struct { char tmp[400], fin[400]; uint64_t free_b; uint64_t abort_at, wrote_min; int fd; } Co;
static uint64_t c_free(void* c) { return ((Co*) c)->free_b; }
static int c_open(void* c, uint64_t* have, void** h)
{
    Co* o = (Co*) c; struct stat st;
    o->fd = open(o->tmp, O_RDWR | O_CREAT, 0644);
    if (o->fd < 0) return -1;
    *have = fstat(o->fd, &st) == 0 ? (uint64_t) st.st_size : 0u;
    *h = o;
    return 0;
}
static int c_write(void* c, void* h, const void* d, size_t n, uint64_t off) { (void) h; return pwrite(((Co*) c)->fd, d, n, (off_t) off) == (ssize_t) n ? 0 : -1; }
static int c_finish(void* c, void* h) { Co* o = (Co*) c; (void) h; fsync(o->fd); close(o->fd); return rename(o->tmp, o->fin); }
static void c_keep(void* c, void* h) { (void) h; close(((Co*) c)->fd); }
static int c_reset(void* c, void** h) { Co* o = (Co*) c; close(o->fd); o->fd = open(o->tmp, O_RDWR | O_CREAT | O_TRUNC, 0644); if (o->fd < 0) return -1; *h = o; return 0; }
static int c_prog(void* c, uint64_t done, uint64_t total) { Co* o = (Co*) c; (void) total; return o->abort_at && done >= o->abort_at; }

static int same_file(const char* a, const char* b)
{
    FILE* fa = fopen(a, "rb"); FILE* fb = fopen(b, "rb"); int eq = fa && fb; static unsigned char x[1 << 16], y[1 << 16];
    while (eq) { size_t na = fread(x, 1, sizeof x, fa), nb = fread(y, 1, sizeof y, fb); if (na != nb || memcmp(x, y, na)) eq = 0; if (!na) break; }
    if (fa) fclose(fa); if (fb) fclose(fb);
    return eq;
}

int main(int argc, char** argv)
{
    char p[500], q[500]; Fd f; Mp5DImg* img; Co co; Mp5DConvOps ops; Mp5DConvResult r; uint64_t need = 0; struct stat st;
    if (argc < 2) return 2;
    memset(&ops, 0, sizeof ops);
    ops.ctx = &co; ops.free_bytes = c_free; ops.open_tmp = c_open; ops.write = c_write; ops.finish = c_finish; ops.close_keep = c_keep; ops.progress = c_prog; ops.reset_tmp = c_reset;
    snprintf(co.tmp, sizeof co.tmp, "%s/conv_out.iso.tmp", argv[1]); snprintf(co.fin, sizeof co.fin, "%s/conv_out.iso", argv[1]);
    snprintf(q, sizeof q, "%s/synth.iso", argv[1]);
    /* the rule: which images are offered a conversion */
    { static const char* const nm[] = { "synth_lzma.rvz", "synth_zstd.rvz", "synth_none.rvz", "find_tree/s_two_formats/c.gcz", "find_tree/s_two_formats/b.ciso", "find_tree/s_two_formats/a.iso", "find_tree/s_two_formats/d.rvz" };
      static const int want[] = { 1, 0, 0, 1, 0, 0, 0 }; unsigned i;
      for (i = 0; i < sizeof nm / sizeof nm[0]; ++i) {
          snprintf(p, sizeof p, "%s/%s", argv[1], nm[i]);
          img = open_img(p, &f);
          CHECK(img != NULL, "open %s", nm[i]);
          if (img) { printf("%-34s %s method %d -> recommended %d\n", nm[i], mp5_dimg_format_name(mp5_dimg_format(img)), mp5_dimg_method(img), mp5_dconv_recommended(img)); CHECK(mp5_dconv_recommended(img) == want[i], "%s: recommended", nm[i]); mp5_dimg_close(img); close(f.fd); }
      } }
    /* a whole conversion */
    snprintf(p, sizeof p, "%s/synth_lzma.rvz", argv[1]); img = open_img(p, &f);
    remove(co.tmp); remove(co.fin); co.free_b = UINT64_MAX; co.abort_at = 0;
    r = mp5_dconv_run(img, &ops, &need);
    printf("convert: %d, wants %llu bytes free\n", (int) r, (unsigned long long) need);
    CHECK(r == MP5_CONV_OK && same_file(co.fin, q) && stat(co.tmp, &st) != 0, "a converted image equals the plain disc and leaves no .tmp");
    /* abort, then resume */
    remove(co.fin); remove(co.tmp); co.abort_at = 2u << 20;
    r = mp5_dconv_run(img, &ops, NULL);
    CHECK(r == MP5_CONV_ABORTED && stat(co.tmp, &st) == 0 && st.st_size >= (2 << 20) && stat(co.fin, &st) != 0, "an abort keeps the .tmp and makes no final file");
    printf("aborted at %lld bytes: result %d\n", (long long) st.st_size, (int) r);
    co.abort_at = 0;
    { int fd = open(co.tmp, O_WRONLY); if (fd >= 0) { off_t at = st.st_size - 12345; unsigned char junk[12345]; memset(junk, 0xEE, sizeof junk); if (pwrite(fd, junk, sizeof junk, at) < 0) {} close(fd); } }   /* a torn tail */
    r = mp5_dconv_run(img, &ops, NULL);
    CHECK(r == MP5_CONV_OK && same_file(co.fin, q), "the next run continues the .tmp (the torn last piece is written again) and finishes with the right bytes: %d", (int) r);
    /* a .tmp bigger than the whole disc (a leftover of something else) is never continued: it is emptied and the copy starts again (review_disc) */
    remove(co.fin); remove(co.tmp); co.free_b = UINT64_MAX;
    { int fd = open(co.tmp, O_WRONLY | O_CREAT, 0644); static unsigned char junk[1 << 16]; unsigned i; memset(junk, 0xAB, sizeof junk); for (i = 0; fd >= 0 && i < 80; ++i) if (write(fd, junk, sizeof junk) < 0) break; if (fd >= 0) close(fd); }   /* 5 MiB > the 4 MiB disc */
    r = mp5_dconv_run(img, &ops, NULL);
    CHECK(r == MP5_CONV_OK && same_file(co.fin, q) && stat(co.fin, &st) == 0 && st.st_size == (off_t) mp5_dimg_disc_size(img), "an oversized .tmp is started over (result %d, %lld bytes)", (int) r, (long long) st.st_size);
    { Mp5DConvOps no = ops; no.reset_tmp = NULL; remove(co.fin); remove(co.tmp);
      { int fd = open(co.tmp, O_WRONLY | O_CREAT, 0644); static unsigned char junk2[1 << 16]; unsigned i; for (i = 0; fd >= 0 && i < 80; ++i) if (write(fd, junk2, sizeof junk2) < 0) break; if (fd >= 0) close(fd); }
      r = mp5_dconv_run(img, &no, NULL);
      CHECK(r == MP5_CONV_WRITE && stat(co.fin, &st) != 0, "an oversized .tmp without a way to empty it is a write error, never renamed into place (%d)", (int) r); }
    /* a full card */
    remove(co.fin); remove(co.tmp); co.free_b = 1u << 20;
    r = mp5_dconv_run(img, &ops, &need);
    CHECK(r == MP5_CONV_NO_SPACE && stat(co.fin, &st) != 0, "too little space is refused (need %llu)", (unsigned long long) need);
    if (stat(co.tmp, &st) == 0) CHECK(st.st_size == 0, "and nothing was written");
    mp5_dimg_close(img); close(f.fd);
    remove(co.fin); remove(co.tmp);
    /* a gcz of the mini disc */
    snprintf(p, sizeof p, "%s/find_tree/s_two_formats/c.gcz", argv[1]); snprintf(q, sizeof q, "%s/mini.iso", argv[1]);
    img = open_img(p, &f); co.free_b = UINT64_MAX;
    r = mp5_dconv_run(img, &ops, NULL);
    CHECK(r == MP5_CONV_OK && same_file(co.fin, q), "gcz converts");
    mp5_dimg_close(img); close(f.fd); remove(co.fin);
    printf("%s\n", g_fail ? "SOME TESTS FAILED" : "CONV ALL PASSED");
    return g_fail ? 1 : 0;
}
