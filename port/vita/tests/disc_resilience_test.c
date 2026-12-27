/* SPDX-License-Identifier: GPL-3.0-or-later */
/* P9 host test: the disc image's read retries and Try again / Exit screen, the FST limits, and the whole-file cache.  The real vita_disc_iso.c is
 * compiled against stubbed kernel calls (stubs/psp2); the "card" is a memory image whose reads fail on a schedule.  Run: tests/run_disc_test.sh */
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#include <dolphin.h>
#include "vita_disc_iso.h"
#include "vita_fst_check.h"
#include "ui/boot.h"
#include "ui/boot_ctl.h"
#include "vita_disc_cache.h"
#include "vita_options.h"
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>

static int g_fail, g_checks;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_fail; printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

/* ---- stubs the game / platform would provide ---- */
static int g_cache_mb = 32;
int melee_cfg_int(const char* k, int fb) { return k && !strcmp(k, "MP5_CACHE_MB") ? g_cache_mb : k && !strcmp(k, "MP5_DISC_THREAD") ? 0 : fb; }   /* (reads on the calling thread: the disc thread has its own test) */
int mp5_big_blocks_on(void) { return 1; }
int host_card_session_active(void) { return 0; }
int (*host_dol_reader)(unsigned off, void* dst, unsigned n);
const char* melee_cfg_get(const char* k) { (void) k; return NULL; }
void host_log(const char* f, ...) { (void) f; }
void host_gx_notify_write(const void* p, size_t n) { (void) p; (void) n; }
void melee_vita_log_boot(const char* f, ...) { (void) f; }
void melee_vita_log_warn(const char* f, ...) { (void) f; }
void melee_vita_log_err(const char* f, ...) { (void) f; }
void melee_vita_log_info(const char* f, ...) { (void) f; }
void melee_vita_log_flush(void) {}
s32 __real_DVDConvertPathToEntrynum(char* p) { (void) p; return -1; }
BOOL __real_DVDFastOpen(s32 e, DVDFileInfo* fi) { (void) e; (void) fi; return FALSE; }
BOOL __real_DVDOpen(char* p, DVDFileInfo* fi) { (void) p; (void) fi; return FALSE; }
s32 __real_DVDReadPrio(DVDFileInfo* fi, void* a, s32 l, s32 o, s32 p) { (void) fi; (void) a; (void) l; (void) o; (void) p; return -1; }
BOOL __real_DVDReadAsyncPrio(DVDFileInfo* fi, void* a, s32 l, s32 o, DVDCallback cb, s32 p) { (void) fi; (void) a; (void) l; (void) o; (void) cb; (void) p; return FALSE; }
s32 __real_DVDGetDriveStatus(void) { return 0; }
s32 __real_DVDGetCommandBlockStatus(const DVDCommandBlock* b) { (void) b; return 0; }
s32 __real_DVDCancel(DVDCommandBlock* b) { (void) b; return 0; }
void __real_host_dvd_deliver(void) {}
void __real_DVDInit(void) {}
BOOL __wrap_DVDOpen(char* path, DVDFileInfo* fi);
s32 __wrap_DVDReadPrio(DVDFileInfo* fi, void* addr, s32 len, s32 off, s32 prio);

/* ---- the kernel stubs: a memory "card" with a failure schedule, a fake clock ---- */
static unsigned char* g_img; static size_t g_img_size;
static int g_fail_reads;          /* the next N sceIoPread calls fail (-1) */
static int g_fail_always;
static int g_zero_reads;          /* the next N calls answer "0 bytes", as a handle that died in the console's sleep may */
static int g_preads, g_opens, g_closes;
static unsigned long long g_clock_us;
static unsigned long long g_slept_ms;
static int g_exit_calls; static jmp_buf g_exit_jmp; static int g_exit_armed;
static int g_ui_calls, g_ui_answer, g_ui_last_err, g_ui_last_can_continue; static unsigned g_ui_cost_ms;
SceUID sceIoOpen(const char* p, int f, int m) { (void) p; (void) f; (void) m; ++g_opens; return 7; }
int sceIoClose(SceUID fd) { (void) fd; ++g_closes; return 0; }
int sceIoGetstat(const char* p, SceIoStat* st) { (void) p; st->st_size = (int64_t) g_img_size; return 0; }
int sceIoPread(SceUID fd, void* d, SceSize n, SceOff off)
{
    (void) fd;
    ++g_preads;
    if (g_fail_always) return (int) 0x80010013;
    if (g_zero_reads > 0) { --g_zero_reads; return 0; }
    if (g_fail_reads > 0) { --g_fail_reads; return (int) 0x80010013; }
    if ((size_t) off >= g_img_size) return 0;
    if ((size_t) off + n > g_img_size) n = (SceSize) (g_img_size - (size_t) off);
    memcpy(d, g_img + off, n);
    return (int) n;
}
int sceKernelDelayThread(unsigned us) { g_clock_us += us; g_slept_ms += us / 1000u; return 0; }
uint64_t sceKernelGetProcessTimeWide(void) { return g_clock_us; }
int sceKernelExitProcess(int c) { (void) c; ++g_exit_calls; if (g_exit_armed) longjmp(g_exit_jmp, 1); return 0; }
int mp5_ui_error(int err, const char* d, int can)
{
    (void) d;
    ++g_ui_calls; g_ui_last_err = err; g_ui_last_can_continue = can;
    g_clock_us += (unsigned long long) g_ui_cost_ms * 1000u;
    return g_ui_answer;
}

/* ---- an FST builder ---- */
typedef struct { unsigned char b[4096]; uint32_t n; uint32_t names; uint32_t nlen; unsigned char pool[2048]; } Fst;
static void put32(unsigned char* p, uint32_t v) { p[0] = (unsigned char) (v >> 24); p[1] = (unsigned char) (v >> 16); p[2] = (unsigned char) (v >> 8); p[3] = (unsigned char) v; }
static uint32_t fst_add(Fst* f, const char* name, int dir, uint32_t a, uint32_t b)
{
    const uint32_t i = f->n++;
    unsigned char* e = f->b + 12u * i;
    const uint32_t noff = f->nlen;
    memcpy(f->pool + f->nlen, name, strlen(name) + 1u); f->nlen += (uint32_t) strlen(name) + 1u;
    e[0] = dir ? 1 : 0; e[1] = (unsigned char) (noff >> 16); e[2] = (unsigned char) (noff >> 8); e[3] = (unsigned char) noff;
    put32(e + 4, a); put32(e + 8, b);
    return i;
}
static uint32_t fst_finish(Fst* f, unsigned char* out)   /* total size */
{
    put32(f->b + 8, f->n);
    memcpy(out, f->b, 12u * f->n);
    memcpy(out + 12u * f->n, f->pool, f->nlen);
    return 12u * f->n + f->nlen;
}
static int validate(const Fst* f0, uint64_t img, char* why)
{
    Fst f = *f0; unsigned char out[8192];
    const uint32_t sz = fst_finish(&f, out);
    return mp5_fst_validate(out, sz, img, why, 160);
}

static void test_fst(void)
{
    char why[160];
    Fst f;
    uint32_t i, d;
    int k;
    /* good: root, dir "mess" (parent 0, end 3), two files, a second dir with a file */
    memset(&f, 0, sizeof f);
    fst_add(&f, "", 1, 0, 0);
    d = fst_add(&f, "mess", 1, 0, 3); (void) d;
    fst_add(&f, "a.bin", 0, 0x1000, 100);
    fst_add(&f, "b.bin", 0, 0x2000, 100);
    CHECK(validate(&f, 0x10000, why) == 0);
    CHECK(validate(&f, 0x2050, why) < 0 && strstr(why, "past the end of the image"));   /* b.bin reaches past a short image */
    CHECK(validate(&f, 0, why) == 0);                                                    /* image size unknown: extent check skipped */
    /* wrong parent / end index */
    { Fst g = f; put32(g.b + 12u * 1 + 4, 5); CHECK(validate(&g, 0, why) < 0 && strstr(why, "parent")); }
    { Fst g = f; put32(g.b + 12u * 1 + 8, 99); CHECK(validate(&g, 0, why) < 0 && strstr(why, "directory end")); }
    /* root is a file */
    { Fst g = f; g.b[0] = 0; CHECK(validate(&g, 0, why) < 0 && strstr(why, "root")); }
    /* entry count bigger than the table */
    { Fst g = f; unsigned char out[8192]; uint32_t sz = fst_finish(&g, out); put32(out + 8, 4000); CHECK(mp5_fst_validate(out, sz, 0, why, 160) < 0 && strstr(why, "entries")); }
    /* name offset past the pool, name without end mark */
    { Fst g = f; g.b[12 * 2 + 1] = 0x7F; CHECK(validate(&g, 0, why) < 0 && strstr(why, "name offset")); }
    { Fst g = f; unsigned char out[8192]; uint32_t sz = fst_finish(&g, out); out[sz - 1] = 'x'; CHECK(mp5_fst_validate(out, sz, 0, why, 160) < 0 && strstr(why, "name")); }
    { Fst g = f; unsigned char out[8192]; uint32_t sz = fst_finish(&g, out); out[sz - 1] = 'x'; out[sz - 2] = 'x'; CHECK(mp5_fst_validate(out, sz - 0, 0, why, 160) < 0); }
    /* an empty name and a too long name */
    { Fst g; memset(&g, 0, sizeof g); fst_add(&g, "", 1, 0, 0); fst_add(&g, "", 0, 0x100, 4); CHECK(validate(&g, 0, why) < 0 && strstr(why, "name length")); }
    { Fst g; char big[200]; memset(big, 'n', 150); big[150] = 0; memset(&g, 0, sizeof g); fst_add(&g, "", 1, 0, 0); fst_add(&g, big, 0, 0x100, 4); CHECK(validate(&g, 0, why) < 0 && strstr(why, "name length")); }
    /* depth: 16 nested directories are fine, 17 are refused */
    for (k = 16; k <= 17; ++k) {
        Fst g; char nm[8];
        memset(&g, 0, sizeof g);
        fst_add(&g, "", 1, 0, 0);
        for (i = 1; i <= (uint32_t) k; ++i) { snprintf(nm, sizeof nm, "d%u", i); fst_add(&g, nm, 1, i - 1, (uint32_t) k + 2u); }
        fst_add(&g, "f", 0, 0x100, 4);
        CHECK((validate(&g, 0, why) == 0) == (k == 16));
        if (k == 17) CHECK(strstr(why, "deeper"));
    }
    /* path length: 8 levels of 40-character names pass 255 */
    { Fst g; char nm[48]; memset(&g, 0, sizeof g); fst_add(&g, "", 1, 0, 0);
      memset(nm, 'p', 40); nm[40] = 0;
      for (i = 1; i <= 7; ++i) fst_add(&g, nm, 1, i - 1, 9);
      fst_add(&g, "f", 0, 0x100, 4);
      CHECK(validate(&g, 0, why) < 0 && strstr(why, "path longer")); }
    CHECK(mp5_fst_validate(NULL, 0, 0, why, 160) < 0);
}

/* ---- a small disc image: boot header, FST at 0x440, files "dir/a.bin" (3 MiB patterned) and "b.bin" ---- */
#define A_OFF 0x10000u
#define A_LEN (3u << 20)
#define B_OFF (A_OFF + A_LEN)
#define B_LEN 4096u
static void make_image(void)
{
    Fst f; unsigned char fstb[1024]; uint32_t fsz, i;
    g_img_size = B_OFF + B_LEN;
    g_img = (unsigned char*) calloc(1, g_img_size);
    memcpy(g_img, "GP5E01", 6);
    put32(g_img + 0x1C, 0xC2339F3Du);
    memset(&f, 0, sizeof f);
    fst_add(&f, "", 1, 0, 0);
    fst_add(&f, "dir", 1, 0, 3);
    fst_add(&f, "a.bin", 0, A_OFF, A_LEN);
    fst_add(&f, "b.bin", 0, B_OFF, B_LEN);
    fsz = fst_finish(&f, fstb);
    memcpy(g_img + 0x440, fstb, fsz);
    put32(g_img + 0x424, 0x440); put32(g_img + 0x428, fsz);
    for (i = 0; i < A_LEN; ++i) g_img[A_OFF + i] = (unsigned char) (i * 7u + (i >> 8));
    for (i = 0; i < B_LEN; ++i) g_img[B_OFF + i] = (unsigned char) (0xA5u ^ i);
}
static int read_a(void* buf, s32 len, s32 off)
{
    DVDFileInfo fi;
    char path[] = "dir/a.bin";
    if (!__wrap_DVDOpen(path, &fi)) return -1;
    return __wrap_DVDReadPrio(&fi, buf, len, off, 2) >= 0 ? 0 : -1;
}
static int expect_a(const unsigned char* buf, uint32_t off, uint32_t len)
{
    uint32_t i;
    for (i = 0; i < len; ++i) if (buf[i] != (unsigned char) ((off + i) * 7u + ((off + i) >> 8))) return 0;
    return 1;
}
static void reset_counters(void) { g_fail_reads = g_fail_always = 0; g_preads = 0; g_slept_ms = 0; g_ui_calls = 0; g_exit_calls = 0; g_ui_cost_ms = 0; }

#define ALL_RETRIES_MS (40u + 120u + 300u + 20u * 400u)   /* 8.5 s: how long the picture may stand still before the screen */
/* an extracted folder: every file of the table is asked for with its path and length */
static char s_seen[400];
static int64_t folder_size(const char* p) { snprintf(s_seen + strlen(s_seen), sizeof s_seen - strlen(s_seen), "%s ", p); return strstr(p, "gone") ? -1 : strstr(p, "half") ? 10 : 4096; }
static void test_folder(void)
{
    Fst f; unsigned char out[8192]; uint32_t sz; Mp5FolderCheck c;
    memset(&f, 0, sizeof f);
    fst_add(&f, "", 1, 0, 0); fst_add(&f, "data", 1, 0, 6); fst_add(&f, "a.bin", 0, 0x100, 4096); fst_add(&f, "sub", 1, 1, 5); fst_add(&f, "half.bin", 0, 0x100, 11);
    fst_add(&f, "gone.bin", 0, 0x100, 1); fst_add(&f, "opening.bnr", 0, 0x100, 4000);
    sz = fst_finish(&f, out);
    CHECK(mp5_fst_validate(out, sz, 0, NULL, 0) == 0);
    memset(&c, 0, sizeof c); c.size_of = folder_size; c.root = "R";
    mp5_fst_files(out, mp5_folder_one, &c);
    CHECK(!strcmp(s_seen, "R/files/data/a.bin R/files/data/sub/half.bin R/files/data/gone.bin R/files/opening.bnr "));
    CHECK(c.files == 4 && c.bad == 2 && !strcmp(c.first, "files/data/sub/half.bin"));
}

static void test_iso(void)
{
    static unsigned char buf[2u << 20];
    int jr;
    g_cache_mb = 0;   /* the retry cases must reach the card every time */
    CHECK(mp5_disc_iso_open("fake.iso") == 0);
    CHECK(mp5_disc_iso_active());
    /* healthy read */
    reset_counters();
    CHECK(read_a(buf, 4096, 100) == 0 && expect_a(buf, 100, 4096));
    CHECK(g_slept_ms == 0 && g_ui_calls == 0);
    /* a reader that fails 5 times, then succeeds: completes silently (no screen), quick retries first, the descriptor re-opened every time */
    reset_counters(); g_fail_reads = 5; g_opens = g_closes = 0;
    CHECK(read_a(buf, 8192, 5000) == 0 && expect_a(buf, 5000, 8192));
    CHECK(g_ui_calls == 0);
    CHECK(g_slept_ms == 40u + 120u + 300u + 400u);
    CHECK(g_opens == 5 && g_closes == 5);
    CHECK(g_exit_calls == 0);
    /* the very last retry (24th) still succeeds silently */
    reset_counters(); g_fail_reads = 24;
    CHECK(read_a(buf, 512, 0) == 0 && expect_a(buf, 0, 512) && g_ui_calls == 0 && g_slept_ms == ALL_RETRIES_MS);
    /* "0 bytes" inside the file is a card that does not answer, not the end of the image (which closes the game with "the disc image is not complete") */
    reset_counters(); g_zero_reads = 4;
    CHECK(read_a(buf, 4096, 300) == 0 && expect_a(buf, 300, 4096) && g_ui_calls == 0 && g_exit_calls == 0);
    /* a failure in the middle of a multi-piece read (2 MiB = two 1 MiB pieces): the failing piece is retried, earlier data kept */
    reset_counters();
    g_fail_reads = 0;
    CHECK(read_a(buf, 2 << 20, 0) == 0 && expect_a(buf, 0, 2 << 20));
    /* always fails and the player chooses Exit: the screen appears exactly once, after 24 retries (8.5 s), then the process exits */
    reset_counters(); g_fail_always = 1; g_ui_answer = 0; g_exit_armed = 1;
    if (!(jr = setjmp(g_exit_jmp))) { (void) read_a(buf, 4096, 0); }
    g_exit_armed = 0;
    CHECK(jr == 1);
    CHECK(g_ui_calls == 1 && g_ui_last_err == BUI_ERR_DISC_READ && g_ui_last_can_continue == 1);
    CHECK(g_slept_ms == ALL_RETRIES_MS);
    CHECK(g_preads == 1 + 24);
    CHECK(g_exit_calls == 1);
    /* fails 26 times, the player chooses Try again once, then the card answers: one screen, the read completes, no exit */
    reset_counters(); g_fail_reads = 26; g_ui_answer = 1; g_ui_cost_ms = 3000;
    CHECK(read_a(buf, 4096, 77) == 0 && expect_a(buf, 77, 4096));
    CHECK(g_ui_calls == 1 && g_exit_calls == 0);
    /* nobody there (the screen answers Try again at once, as it does when it is no longer up): gives up after 3 instant answers and exits */
    reset_counters(); g_fail_always = 1; g_ui_answer = 1; g_ui_cost_ms = 0; g_exit_armed = 1;
    if (!(jr = setjmp(g_exit_jmp))) { (void) read_a(buf, 4096, 0); }
    g_exit_armed = 0;
    CHECK(jr == 1 && g_ui_calls == 3 && g_exit_calls == 1);
    /* but a person who keeps pressing Try again after real waits is never cut off (5 rounds, 2 s each) */
    reset_counters(); g_fail_reads = 24 * 5 + 5 + 4; g_ui_answer = 1; g_ui_cost_ms = 2000;
    CHECK(read_a(buf, 4096, 9) == 0 && expect_a(buf, 9, 4096) && g_ui_calls == 5 && g_exit_calls == 0);
    /* end of file inside the image is not a retry case */
    reset_counters();
    { DVDFileInfo fi; char p[] = "b.bin"; CHECK(__wrap_DVDOpen(p, &fi)); CHECK(__wrap_DVDReadPrio(&fi, buf, 64, 4090, 2) >= 0); CHECK(buf[6] == 0 && buf[63] == 0 && buf[5] == (unsigned char) (0xA5u ^ 4095u) && g_ui_calls == 0); }
}

static void test_iso_refused(void)
{
    /* malformed FSTs are refused at open: too deep, a name past the end of the table */
    Fst f; unsigned char fstb[2048]; uint32_t fsz, i; char nm[8];
    unsigned char* saved = g_img; size_t saved_size = g_img_size;
    mp5_disc_iso_close();
    memset(&f, 0, sizeof f);
    fst_add(&f, "", 1, 0, 0);
    for (i = 1; i <= 17; ++i) { snprintf(nm, sizeof nm, "d%u", i); fst_add(&f, nm, 1, i - 1, 19); }
    fst_add(&f, "f", 0, 0x100, 4);
    fsz = fst_finish(&f, fstb);
    g_img_size = 0x440 + fsz + 64; g_img = (unsigned char*) calloc(1, g_img_size);
    memcpy(g_img, "GP5E01", 6); put32(g_img + 0x1C, 0xC2339F3Du); memcpy(g_img + 0x440, fstb, fsz); put32(g_img + 0x424, 0x440); put32(g_img + 0x428, fsz);
    CHECK(mp5_disc_iso_open("deep.iso") < 0 && !mp5_disc_iso_active());
    /* name offset past the end */
    fstb[12 * 2 + 1] = 0x7F; memcpy(g_img + 0x440, fstb, fsz);
    CHECK(mp5_disc_iso_open("name.iso") < 0 && !mp5_disc_iso_active());
    free(g_img); g_img = saved; g_img_size = saved_size;
    CHECK(mp5_disc_iso_open("fake.iso") == 0);
    mp5_disc_iso_close();
}

/* ---- the boot screen text and the unattended default ---- */
static double now_s(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double) t.tv_sec + (double) t.tv_nsec * 1e-9; }
static void show(const uint32_t* px) { (void) px; usleep(2000); }
static int g_buttons;
static int buttons(void) { const int b = g_buttons; g_buttons = 0; return b; }
static void sleep_ms(unsigned ms) { usleep(ms * 1000u); }
static volatile int g_tick_run;
static void* tick_thread(void* a) { (void) a; while (g_tick_run) { bootui_ctl_tick(); usleep(5000); } return NULL; }
static void test_screen(void)
{
    BootUiOps ops; BootUiConfig cfg; pthread_t th; int r;
    const char* body = bootui_err_body(BUI_ERR_DISC_READ);
    CHECK(strstr(bootui_err_title(BUI_ERR_DISC_READ), "disc cannot be read") != NULL);
    CHECK(strstr(body, "Try again") && strstr(body, "Exit"));
    memset(&ops, 0, sizeof ops);
    ops.now_s = now_s; ops.show = show; ops.buttons = buttons; ops.sleep_ms = sleep_ms;
    bootui_ctl_defaults(&cfg);
    bootui_ctl_init(&ops, &cfg);
    g_tick_run = 1; pthread_create(&th, NULL, tick_thread, NULL);
    /* nobody presses anything: the default answer after the timeout is Exit (0) for a disc read error, but Continue (1) for a save problem */
    r = bootui_ctl_error(BUI_ERR_DISC_READ, "x", 1, 0.8); CHECK(r == 0);
    r = bootui_ctl_error(BUI_ERR_SAVE, "x", 1, 0.8); CHECK(r == 1);
    /* a person presses X (button bit 0): Try again = 1 */
    {
        g_buttons = 0;
        /* the press must come after the 0.5 s guard: set it from a helper thread */
        extern void* press_later(void*);
        pthread_t pt; pthread_create(&pt, NULL, press_later, NULL);
        r = bootui_ctl_error(BUI_ERR_DISC_READ, "x", 1, 5.0); CHECK(r == 1);
        pthread_join(pt, NULL);
        g_buttons = 0;
    }
    g_tick_run = 0; pthread_join(th, NULL);
    bootui_ctl_shutdown();
}
void* press_later(void* a) { (void) a; usleep(900000); g_buttons = 1; return NULL; }

/* ---- the cache ---- */
#include "disc_cache_test_part.inc"

int main(void)
{
    make_image();
    test_fst();
    test_folder();
    test_iso();
    test_iso_refused();
    test_screen();
    test_cache();
    printf("disc_resilience_test: %d checks, %d failed\n", g_checks, g_fail);
    return g_fail ? 1 : 0;
}
