/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Host test of the Nintendo-data loader on a disc IMAGE (port/runtime/nindata.c, report port/reports/nindata_img.md).
 *   nindata_img_test <extracted-disc-dir> label=<image> ...
 * For every image (ISO / RVZ / GCZ / ...), opened with mp5_dimg_open like the console does:
 *   1. the DOL read through mp5_dol_read (the function iso_dol_read uses: header 0x420) is compared with <disc>/sys/main.dol over its whole length;
 *   2. files/dll/bootDll.rel read through the image's FST is compared with the extracted file (whole file);
 *   3. the real NinDataLoad() (nindata.c is #included, so its real offset table runs) fills the 20 blobs once from the extracted
 *      disc and once from the image (DOL reader = mp5_dol_read, DVDOpen/DVDReadPrio = FST + image, clamping and zero fill like iso_read);
 *      each blob is compared and must not be all zero.
 * Game data never leaves /tmp; the test prints sizes and pass/fail only. */
#define _FILE_OFFSET_BITS 64
#define _GNU_SOURCE
#include "../vita/src/disc/mp5_dimg.h"
#include "../vita/src/disc/mp5_dol_read.h"
#include "../vita/src/vita_fst_check.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <sys/stat.h>

/* ---- stubs for what nindata.c uses from the runtime; the loader code itself is the real file ---- */
#include <dolphin.h>
#include "host.h"
#define NINDATA_BUF(name, size, align) unsigned char name[size] __attribute__((aligned(align)))
NINDATA_BUF(ank8x8_4b, 0x2000, 32); NINDATA_BUF(nintendoData, 0x307A, 32);
NINDATA_BUF(coveropen_en, 0x1384, 4); NINDATA_BUF(fatalerror_en, 0x1384, 4); NINDATA_BUF(loading_en, 0x1384, 4);
NINDATA_BUF(nodisc_en, 0x1384, 4); NINDATA_BUF(retryerror_en, 0x1384, 4); NINDATA_BUF(wrongdisc_en, 0x1384, 4);
NINDATA_BUF(refMapData0, 0x1240, 32); NINDATA_BUF(refMapData1, 0x1100, 32); NINDATA_BUF(refMapData2, 0x2080, 32);
NINDATA_BUF(refMapData3, 0x2080, 32); NINDATA_BUF(refMapData4, 0x2080, 32);
NINDATA_BUF(toonMapData, 0x880, 4); NINDATA_BUF(toonMapData2, 0x1080, 4);
NINDATA_BUF(hiliteData, 0x480, 32); NINDATA_BUF(hiliteData2, 0x480, 32); NINDATA_BUF(hiliteData3, 0x480, 32); NINDATA_BUF(hiliteData4, 0x480, 32);
static unsigned char s_fault_font[0x800] __attribute__((aligned(4)));
unsigned char *NinDataFaultFont(void) { return s_fault_font; }
void host_log(const char *fmt, ...) { (void) fmt; }

static const char *g_disc;                 /* extracted tree */
static int g_mode;                         /* 0 = extracted folder, 1 = image */
static Mp5DImg *g_img;
static unsigned char *g_fst; static uint32_t g_nent; static const char *g_names;
static uint32_t be32f(const unsigned char *p) { return mp5_fst_be32(p); }

static int img_rd(void *out, size_t n, uint64_t off) { return mp5_dimg_read(g_img, out, n, off); }
static int dol_reader(unsigned off, void *dst, unsigned n) { return mp5_dol_read(img_rd, off, dst, n); }
int (*host_dol_reader)(unsigned off, void *dst, unsigned n);
int host_disc_read_dol(unsigned off, void *dst, unsigned n)
{
    if (g_mode) return host_dol_reader(off, dst, n);
    char p[4096]; snprintf(p, sizeof p, "%s/sys/main.dol", g_disc);
    FILE *f = fopen(p, "rb"); if (!f) return -1;
    int rc = (fseek(f, off, SEEK_SET) == 0 && fread(dst, 1, n, f) == n) ? 0 : -1;
    fclose(f); return rc;
}

static int fst_lookup(const char *path)   /* same walk as vita_disc_iso.c iso_lookup */
{
    uint32_t cur = 0;
    while (*path == '/') ++path;
    while (*path) {
        const char *e = strchr(path, '/'); size_t n = e ? (size_t) (e - path) : strlen(path);
        uint32_t i = cur + 1, end = be32f(g_fst + 12 * cur + 8); int c = -1;
        if (!g_fst[12 * cur]) return -1;
        while (i < end && i < g_nent) {
            const unsigned char *en = g_fst + 12 * i;
            const char *nm = g_names + ((uint32_t) en[1] << 16 | en[2] << 8 | en[3]);
            if (strlen(nm) == n && !strncasecmp(nm, path, n)) { c = (int) i; break; }
            i = en[0] ? be32f(en + 8) : i + 1;
        }
        if (c < 0) return -1;
        cur = (uint32_t) c; path += n; while (*path == '/') ++path;
    }
    return (int) cur;
}
/* DVDOpen / DVDReadPrio over the extracted folder or the image; the image side clamps and zero-fills like iso_plan / iso_read */
static FILE *g_fp;
BOOL DVDOpen(char *name, DVDFileInfo *fi)
{
    memset(fi, 0, sizeof *fi);
    if (!g_mode) {
        char p[4096]; snprintf(p, sizeof p, "%s/files/%s", g_disc, name);
        g_fp = fopen(p, "rb"); return g_fp != NULL;
    }
    int e = fst_lookup(name);
    if (e < 1 || g_fst[12 * e]) return FALSE;
    fi->startAddr = (u32) e + 1u; fi->length = be32f(g_fst + 12 * e + 8);
    return TRUE;
}
BOOL DVDClose(DVDFileInfo *fi) { (void) fi; if (g_fp) { fclose(g_fp); g_fp = NULL; } return TRUE; }
s32 DVDReadPrio(DVDFileInfo *fi, void *addr, s32 len, s32 off, s32 prio)
{
    (void) prio;
    if (((uintptr_t) addr & 31) || (len & 31) || (off & 31)) { printf("  FAIL: unaligned DVD read (len %d off %d)\n", (int) len, (int) off); exit(2); }
    if (!g_mode) {
        memset(addr, 0, (size_t) len);
        return (fseek(g_fp, off, SEEK_SET) == 0 && (fread(addr, 1, (size_t) len, g_fp) > 0 || len == 0)) ? len : -1;
    }
    uint32_t e = fi->startAddr - 1u, flen = be32f(g_fst + 12 * e + 8), a = be32f(g_fst + 12 * e + 4);
    int64_t want = len;
    if (off < 0 || (uint32_t) off >= flen) { memset(addr, 0, (size_t) len); return len; }
    if ((int64_t) off + want > (int64_t) flen) want = (int64_t) flen - off;
    if (mp5_dimg_read(g_img, addr, (size_t) want, (uint64_t) a + (uint64_t) off) < 0) return -1;
    if (want < len) memset((char *) addr + want, 0, (size_t) (len - want));
    return len;
}
#include NINDATA_SRC   /* the real loader and its real offset table (the script passes a copy with its one-shot "static int done" made non-static, so it can run twice) */

static int g_fail;
#define CHECK(c, ...) do { if (!(c)) { printf("  FAIL: "); printf(__VA_ARGS__); printf("\n"); ++g_fail; } } while (0)

typedef struct { int fd; } Fd;
static int fd_read(void *ctx, void *out, size_t n, uint64_t off)
{
    unsigned char *o = out; int fd = ((Fd *) ctx)->fd;
    while (n) { ssize_t r = pread(fd, o, n, (off_t) off); if (r < 0) return MP5_DIMG_IOERR; if (r == 0) return MP5_DIMG_EOF; o += r; off += (uint64_t) r; n -= (size_t) r; }
    return 0;
}
static unsigned char *slurp(const char *rel, size_t *n)
{
    char p[4096]; snprintf(p, sizeof p, "%s/%s", g_disc, rel);
    FILE *f = fopen(p, "rb"); if (!f) return NULL;
    fseek(f, 0, SEEK_END); long l = ftell(f); fseek(f, 0, SEEK_SET);
    unsigned char *b = malloc((size_t) l + 1); if (fread(b, 1, (size_t) l, f) != (size_t) l) { free(b); fclose(f); return NULL; }
    fclose(f); *n = (size_t) l; return b;
}
static int nonzero(const unsigned char *p, size_t n) { while (n--) if (*p++) return 1; return 0; }

static void run_image(const char *label, const char *path)
{
    Fd fd = { open(path, O_RDONLY) }; Mp5DImgIO io = { &fd, fd_read }; char why[200]; struct stat st;
    printf("[%s] %s\n", label, path);
    if (fd.fd < 0 || fstat(fd.fd, &st)) { CHECK(0, "cannot open"); return; }
    if (mp5_dimg_open(&g_img, &io, (uint64_t) st.st_size, 8u << 20, NULL, why, sizeof why) != MP5_DIMG_OK) { CHECK(0, "mp5_dimg_open: %s", why); return; }
    printf("  format %s, disc %llu MiB, file %llu MiB\n", mp5_dimg_format_name(mp5_dimg_format(g_img)), (unsigned long long) (mp5_dimg_disc_size(g_img) >> 20), (unsigned long long) (st.st_size >> 20));
    /* 1. DOL */
    size_t dn = 0; unsigned char *dol = slurp("sys/main.dol", &dn), *got = malloc(dn);
    CHECK(dol && got, "cannot read extracted main.dol");
    int rc = mp5_dol_read(img_rd, 0, got, (unsigned) dn);
    CHECK(rc == 0 && !memcmp(dol, got, dn), "DOL via header 0x420 differs from sys/main.dol");
    printf("  main.dol: %zu bytes via 0x420, %s\n", dn, rc == 0 && !memcmp(dol, got, dn) ? "identical" : "DIFFERENT");
    /* also the last 100 bytes in a separate read at a non-zero offset */
    memset(got, 0, dn); rc = mp5_dol_read(img_rd, (unsigned) dn - 100, got, 100);
    CHECK(rc == 0 && !memcmp(dol + dn - 100, got, 100), "DOL tail read differs");
    free(got); free(dol);
    /* 2. FST + REL */
    unsigned char hdr[0x440]; CHECK(mp5_dimg_read(g_img, hdr, sizeof hdr, 0) == 0, "header");
    uint32_t fo = be32f(hdr + 0x424), fs = be32f(hdr + 0x428);
    g_fst = malloc(fs + 1); CHECK(mp5_dimg_read(g_img, g_fst, fs, fo) == 0, "FST read"); g_fst[fs] = 0;
    g_nent = be32f(g_fst + 8); g_names = (const char *) g_fst + (size_t) g_nent * 12;
    size_t rn = 0; unsigned char *rel = slurp("files/dll/bootDll.rel", &rn);
    int e = fst_lookup("dll/bootDll.rel"); CHECK(e > 0 && rel, "dll/bootDll.rel not found in FST");
    if (e > 0 && rel) {
        uint32_t len = be32f(g_fst + 12 * e + 8), a = be32f(g_fst + 12 * e + 4);
        unsigned char *rg = malloc(len);
        CHECK(len == rn, "bootDll.rel length %u (FST) vs %zu (extracted)", (unsigned) len, rn);
        int ok = len == rn && mp5_dimg_read(g_img, rg, len, a) == 0 && !memcmp(rg, rel, rn);
        printf("  bootDll.rel: %zu bytes via FST, %s\n", rn, ok ? "identical" : "DIFFERENT"); CHECK(ok, "bootDll.rel differs");
        free(rg);
    }
    free(rel);
    /* 3. the real NinDataLoad, both sources */
    unsigned char *snap[20]; unsigned sz[20];
    for (int pass = 0; pass < 2; ++pass) {
        g_mode = pass; host_dol_reader = pass ? dol_reader : NULL;
        for (unsigned i = 0; i < 20; ++i) { Blob *b = &s_blobs[i]; unsigned char *d = b->get ? b->get() : b->dst; memset(d, 0, b->size); }
        int r = NinDataLoad();
        CHECK(r == 0, "NinDataLoad (%s) returned %d", pass ? "image" : "extracted", r);
        for (unsigned i = 0; i < 20; ++i) {
            Blob *b = &s_blobs[i]; unsigned char *d = b->get ? b->get() : b->dst;
            if (!pass) { snap[i] = malloc(b->size); sz[i] = b->size; memcpy(snap[i], d, b->size); CHECK(nonzero(d, b->size), "%s all zero from the extracted disc", b->name); }
            else {
                int same = !memcmp(snap[i], d, b->size) && nonzero(d, b->size);
                printf("  blob %-14s %6u bytes %s\n", b->name, b->size, same ? "identical" : "DIFFERENT"); CHECK(same, "%s differs", b->name);
                free(snap[i]);
            }
        }
    }
    g_mode = 0; host_dol_reader = NULL;
    free(g_fst); g_fst = NULL; mp5_dimg_close(g_img); g_img = NULL; close(fd.fd);
}

int main(int argc, char **argv)
{
    if (argc < 3) { fprintf(stderr, "usage: %s <extracted-disc> label=image ...\n", argv[0]); return 2; }
    g_disc = argv[1];
    for (int i = 2; i < argc; ++i) { char *eq = strchr(argv[i], '='); if (!eq) continue; *eq = 0; run_image(argv[i], eq + 1); }
    printf(g_fail ? "nindata_img_test: %d FAILED\n" : "nindata_img_test: all passed\n", g_fail);
    return g_fail ? 1 : 0;
}
