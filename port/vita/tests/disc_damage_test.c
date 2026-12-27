/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Regression test for the damaged-file review of the disc readers (reports/review_disc.md): every file in <dir>/regress (tests/disc_fuzz_seeds.py makes them from made-up 128 KiB
 * discs; no game data) is opened and read; the result must be the clean error the table below names, never a crash, a hang or a wrong "ok".  Run through disc_damage_test.sh.
 *   disc_damage_test <seed dir>  [files...]      exit 0 = all as expected */
#include "../src/disc/mp5_dimg.h"
#include "../src/disc/mp5_dfind.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { const unsigned char* p; size_t n; } Mem;
static int mem_read(void* ctx, void* out, size_t n, uint64_t off)
{
    const Mem* m = (const Mem*) ctx;
    if (off > m->n || n > m->n - (size_t) off) return MP5_DIMG_EOF;
    memcpy(out, m->p + off, n);
    return 0;
}
static int f_list(void* c, const char* d, Mp5DFindEmit e, void* ec) { (void) c; (void) d; (void) e; (void) ec; return -1; }
static int f_open(void* c, const char* p, Mp5DImgIO* io, uint64_t* size, void** h) { Mem* m = (Mem*) c; (void) p; io->ctx = m; io->read = mem_read; *size = m->n; *h = m; return 0; }
static void f_close(void* c, void* h) { (void) c; (void) h; }

/* expected: open result (-1 = opens), then for a file that opens: 'e' = reading the whole disc fails, '0' = reads clean, 'a' = either (no crash is all that is asked);
 * find: the finder's verdict (Mp5DFindResult), -1 = not checked */
typedef struct { const char* name; int open; char read; int find; } Case;
#define OPEN_OK (-1)
static const Case k_cases[] = {
    { "gcz_block_past_data",   MP5_DIMG_E_DAMAGED,     0,   MP5_FIND_DAMAGED },
    { "gcz_empty_block",       OPEN_OK,                'e', -1 },
    { "gcz_cut_in_table",      MP5_DIMG_E_TRUNCATED,   0,   MP5_FIND_TRUNCATED },
    { "gcz_block_8mib",        MP5_DIMG_E_DAMAGED,     0,   MP5_FIND_DAMAGED },
    { "ciso_cut_in_map",       MP5_DIMG_E_TRUNCATED,   0,   MP5_FIND_TRUNCATED },
    { "rvz_cut_in_header",     MP5_DIMG_E_TRUNCATED,   0,   MP5_FIND_TRUNCATED },
    { "wia_cut_in_header",     MP5_DIMG_E_TRUNCATED,   0,   MP5_FIND_TRUNCATED },
    { "rvz_chunk_4mib",        MP5_DIMG_E_UNSUPPORTED, 0,   MP5_FIND_UNSUPPORTED },
    { "wia_chunk_4mib",        MP5_DIMG_E_UNSUPPORTED, 0,   MP5_FIND_UNSUPPORTED },
    { "rvz_ngrp_huge",         MP5_DIMG_E_DAMAGED,     0,   MP5_FIND_DAMAGED },
    { "wia_ngrp_huge",         MP5_DIMG_E_DAMAGED,     0,   MP5_FIND_DAMAGED },
    { "rvz_raw_wraps",         MP5_DIMG_E_DAMAGED,     0,   MP5_FIND_DAMAGED },
    { "wia_raw_wraps",         MP5_DIMG_E_DAMAGED,     0,   MP5_FIND_DAMAGED },
    { "rvz_group_size_huge",   OPEN_OK,                'e', -1 },
    { "wia_group_size_huge",   OPEN_OK,                'e', -1 },
    { "rvz_group_off_huge",    OPEN_OK,                'e', -1 },
    { "wia_group_off_huge",    OPEN_OK,                'e', -1 },
    { "rvz_packed_size_huge",  OPEN_OK,                'a', -1 },
    { "rvz_packed_run_long",   OPEN_OK,                'e', -1 },
    { "rvz_packed_junk_long",  OPEN_OK,                'e', -1 },
    { "rvz_zstd_table_garbage",  MP5_DIMG_E_DAMAGED,   0,   MP5_FIND_DAMAGED },
    { "rvz_lzma_table_garbage",  MP5_DIMG_E_DAMAGED,   0,   MP5_FIND_DAMAGED },
    { "rvz_lzma2_table_garbage", MP5_DIMG_E_DAMAGED,   0,   MP5_FIND_DAMAGED },
    { "rvz_bzip2_table_garbage", MP5_DIMG_E_DAMAGED,   0,   MP5_FIND_DAMAGED },
    { "iso_fst_count_huge",    OPEN_OK,                '0', MP5_FIND_DAMAGED },
    { "iso_fst_size_huge",     OPEN_OK,                '0', MP5_FIND_DAMAGED },
    { "iso_file_past_end",     OPEN_OK,                '0', MP5_FIND_TRUNCATED },
};

static int g_fail;
#define CHECK(c, ...) do { if (!(c)) { ++g_fail; printf("  FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

static unsigned char* slurp(const char* path, size_t* n)
{
    FILE* f = fopen(path, "rb");
    unsigned char* b;
    long l;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); l = ftell(f); fseek(f, 0, SEEK_SET);
    b = (unsigned char*) malloc((size_t) l + 1);
    if (!b || fread(b, 1, (size_t) l, f) != (size_t) l) { fclose(f); free(b); return NULL; }
    fclose(f);
    *n = (size_t) l;
    return b;
}

int main(int argc, char** argv)
{
    unsigned i;
    if (argc < 2) { fprintf(stderr, "usage: disc_damage_test <seed dir>\n"); return 2; }
    for (i = 0; i < sizeof k_cases / sizeof k_cases[0]; ++i) {
        const Case* c = &k_cases[i];
        char path[600], why[160];
        size_t n = 0;
        unsigned char* b;
        Mem m;
        Mp5DImgIO io;
        Mp5DImg* img = NULL;
        Mp5DImgOpen r;
        snprintf(path, sizeof path, "%s/regress/%s.bin", argv[1], c->name);
        b = slurp(path, &n);
        if (!b) { printf("%-26s cannot read %s\n", c->name, path); ++g_fail; continue; }
        m.p = b; m.n = n; io.ctx = &m; io.read = mem_read;
        r = mp5_dimg_open(&img, &io, n, 256u << 10, NULL, why, sizeof why);
        printf("%-26s open %d (%s)", c->name, (int) r, why);
        if (c->open == OPEN_OK) {
            CHECK(r == MP5_DIMG_OK, "%s: expected to open, got %d", c->name, (int) r);
            if (r == MP5_DIMG_OK) {
                static unsigned char buf[0x4000];
                uint64_t off, ds = mp5_dimg_disc_size(img);
                int bad = 0;
                for (off = 0; off < ds; off += sizeof buf) { size_t l = ds - off > sizeof buf ? sizeof buf : (size_t) (ds - off); if (mp5_dimg_read(img, buf, l, off) < 0) ++bad; }
                printf(", %d unreadable blocks", bad);
                if (c->read == 'e') CHECK(bad > 0, "%s: damaged data read as good", c->name);
                if (c->read == '0') CHECK(bad == 0, "%s: %d blocks failed", c->name, bad);
                CHECK(mp5_dimg_read(img, buf, 2, ds - 1) == MP5_DIMG_EOF, "%s: a read past the end is not EOF", c->name);
            }
        } else CHECK((int) r == c->open, "%s: expected open result %d, got %d", c->name, c->open, (int) r);
        mp5_dimg_close(img);
        if (c->find >= 0) {
            Mem fm = m; Mp5DFindOps ops; Mp5DFound out;
            ops.ctx = &fm; ops.list = f_list; ops.open = f_open; ops.close = f_close;
            mp5_dfind_judge(&ops, "ux0:data/mp5/x.bin", &out);
            printf(", finder %d", (int) out.res);
            CHECK((int) out.res == c->find, "%s: finder says %d, expected %d (%s)", c->name, (int) out.res, c->find, out.detail);
        }
        printf("\n");
        free(b);
    }
    printf(g_fail ? "disc_damage_test: %d FAILED\n" : "disc_damage_test: all %d cases as expected\n", g_fail ? g_fail : (int) (sizeof k_cases / sizeof k_cases[0]));
    return g_fail ? 1 : 0;
}
