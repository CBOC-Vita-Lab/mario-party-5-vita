/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Host test of the "Prepare the disc for faster loading" flow (disc/mp5_dprep.c) and of the screen controller's setup panel (ui/boot_ctl.c bootui_ctl_modal).
 *   - decisions: only GCZ and lzma / lzma2 / bzip2 WIA / RVZ are offered; ISO, CISO, NKit, zstd and uncompressed RVZ never are (real synthetic images of
 *     tests/disc_fmt_gen.py); a "play without converting" is remembered per file; the About request overrides it; unknown free space does not refuse
 *   - free space: short space is refused before anything starts, with the numbers in plain words; also a card that fills up during the run
 *   - the run: a real conversion on a worker thread, progress, time left, cancel (the .tmp stays), resume (the next run continues, the result equals the plain
 *     disc), discard, a write failure and "try again", the delete question (default keep; delete only on the player's choice)
 *   - keep-awake: hold_awake is asked only while the worker runs, and the controller never sends the display (default) tick while a panel is up
 * usage: disc_prep_test <dir with synth.iso, synth_*.rvz, find_tree/>  (the images come from port/tests/disc_formats_test.sh gen) */
#define _FILE_OFFSET_BITS 64
#define _GNU_SOURCE
#include "../src/disc/mp5_dprep.h"
#include "../src/disc/mp5_dcodec.h"
#include "../src/ui/boot_ctl.h"

#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int g_fail;
#define CHECK(c, ...) do { if (!(c)) { printf("  FAIL (line %d): ", __LINE__); printf(__VA_ARGS__); printf("\n"); ++g_fail; } } while (0)

/* ---------------------------------------------------------------- images */
typedef struct { int fd; } Fd;
static int fd_read(void* ctx, void* out, size_t n, uint64_t off)
{
    unsigned char* o = (unsigned char*) out;
    while (n) { const ssize_t r = pread(((Fd*) ctx)->fd, o, n, (off_t) off); if (r < 0) return MP5_DIMG_IOERR; if (r == 0) return MP5_DIMG_EOF; o += r; off += (uint64_t) r; n -= (size_t) r; }
    return 0;
}
static Mp5DImg* open_img(const char* path, Fd* f, uint64_t* fsize)
{
    struct stat st; Mp5DImg* img = NULL; Mp5DImgIO io; char why[200];
    f->fd = open(path, O_RDONLY);
    if (f->fd < 0 || fstat(f->fd, &st)) return NULL;
    io.ctx = f; io.read = fd_read; *fsize = (uint64_t) st.st_size;
    return mp5_dimg_open(&img, &io, (uint64_t) st.st_size, 1u << 20, NULL, why, sizeof why) == MP5_DIMG_OK ? img : NULL;
}

static int same_file(const char* a, const char* b)
{
    FILE* fa = fopen(a, "rb"); FILE* fb = fopen(b, "rb"); int eq = fa && fb; static unsigned char x[1 << 16], y[1 << 16];
    while (eq) { size_t na = fread(x, 1, sizeof x, fa), nb = fread(y, 1, sizeof y, fb); if (na != nb || memcmp(x, y, na)) eq = 0; if (!na) break; }
    if (fa) fclose(fa);
    if (fb) fclose(fb);
    return eq;
}
static int exists(const char* p) { struct stat st; return stat(p, &st) == 0; }

/* ---------------------------------------------------------------- a fake card + a real worker thread running mp5_dconv_run */
typedef struct Rig {
    char dir[300], src[400], tmp[400], fin[400];
    Mp5DImg* img; Fd fd; uint64_t file_size;
    uint64_t free_b;                 /* what the card says is free */
    uint64_t gate_at;                /* the worker waits (until released) once this many bytes are done: makes cancel deterministic; 0 = off */
    volatile int gate, cancel, ended, result, fail_write;
    volatile uint64_t done, total, need;
    pthread_t th; int th_live;
    int starts, deletes, discards, hold_calls, notes_saves;
    Mp5PrepNotes notes;
    int out_fd;
} Rig;

static uint64_t c_free(void* c) { return ((Rig*) c)->free_b; }
static int c_open(void* c, uint64_t* have, void** h)
{
    Rig* r = (Rig*) c; struct stat st;
    r->out_fd = open(r->tmp, O_RDWR | O_CREAT, 0644);
    if (r->out_fd < 0) return -1;
    *have = fstat(r->out_fd, &st) == 0 ? (uint64_t) st.st_size : 0u;
    *h = r;
    return 0;
}
static int c_write(void* c, void* h, const void* d, size_t n, uint64_t off) { Rig* r = (Rig*) c; (void) h; if (r->fail_write) return -1; return pwrite(r->out_fd, d, n, (off_t) off) == (ssize_t) n ? 0 : -1; }
static int c_finish(void* c, void* h) { Rig* r = (Rig*) c; (void) h; fsync(r->out_fd); close(r->out_fd); return rename(r->tmp, r->fin); }
static void c_keep(void* c, void* h) { (void) h; close(((Rig*) c)->out_fd); }
static int c_prog(void* c, uint64_t done, uint64_t total)
{
    Rig* r = (Rig*) c;
    r->done = done; r->total = total;
    if (r->gate_at && done >= r->gate_at && r->gate) while (r->gate && !r->cancel) usleep(500);
    return r->cancel;
}
static void* worker(void* a)
{
    Rig* r = (Rig*) a; Mp5DConvOps ops; uint64_t need = 0; int res;
    memset(&ops, 0, sizeof ops);
    ops.ctx = r; ops.free_bytes = c_free; ops.open_tmp = c_open; ops.write = c_write; ops.finish = c_finish; ops.close_keep = c_keep; ops.progress = c_prog;
    res = (int) mp5_dconv_run(r->img, &ops, &need);
    r->need = need; r->result = res; __sync_synchronize(); r->ended = 1;
    return NULL;
}

static int o_start(void* c) { Rig* r = (Rig*) c; if (r->th_live) { pthread_join(r->th, NULL); r->th_live = 0; } ++r->starts; r->cancel = 0; r->ended = 0; r->result = 0; if (pthread_create(&r->th, NULL, worker, r)) return -1; r->th_live = 1; return 0; }
static void o_cancel(void* c) { ((Rig*) c)->cancel = 1; }
static int o_poll(void* c, uint64_t* done, uint64_t* total, int* res, uint64_t* need)
{
    Rig* r = (Rig*) c; *done = r->done; *total = r->total;
    if (!r->ended) return 0;
    __sync_synchronize(); *res = r->result; *need = r->need;
    if (r->th_live) { pthread_join(r->th, NULL); r->th_live = 0; }
    return 1;
}
static uint64_t o_free(void* c) { return ((Rig*) c)->free_b; }
static int o_delete(void* c) { Rig* r = (Rig*) c; ++r->deletes; return remove(r->src); }
static int o_discard(void* c) { Rig* r = (Rig*) c; ++r->discards; return remove(r->tmp); }
static void o_notes(void* c, const Mp5PrepNotes* n) { Rig* r = (Rig*) c; r->notes = *n; ++r->notes_saves; }
static void o_log(void* c, const char* l) { (void) c; (void) l; }

static void rig_ops(Rig* r, Mp5PrepOps* o)
{
    memset(o, 0, sizeof *o);
    o->ctx = r; o->start = o_start; o->request_cancel = o_cancel; o->poll = o_poll; o->free_bytes = o_free; o->delete_original = o_delete; o->discard_partial = o_discard; o->save_notes = o_notes; o->log = o_log;
}

/* copies the source image into a private folder (so a delete cannot touch the shared test files) and opens it */
static int rig_open(Rig* r, const char* tdir, const char* name, const char* sub)
{
    char b[1000]; int in, out; static unsigned char buf[1 << 16]; ssize_t n;
    memset(r, 0, sizeof *r);
    snprintf(r->dir, sizeof r->dir, "%s/prep_run", tdir);
    snprintf(b, sizeof b, "rm -rf '%s' && mkdir -p '%s'", r->dir, r->dir); if (system(b)) return -1;
    snprintf(b, sizeof b, "%s/%s", tdir, name);
    snprintf(r->src, sizeof r->src, "%s/game.%s", r->dir, sub);
    in = open(b, O_RDONLY); out = open(r->src, O_WRONLY | O_CREAT, 0644);
    if (in < 0 || out < 0) return -1;
    while ((n = read(in, buf, sizeof buf)) > 0) if (write(out, buf, (size_t) n) != n) return -1;
    close(in); close(out);
    snprintf(r->fin, sizeof r->fin, "%s/game.iso", r->dir);
    snprintf(r->tmp, sizeof r->tmp, "%s.tmp", r->fin);
    r->img = open_img(r->src, &r->fd, &r->file_size);
    r->free_b = UINT64_MAX;
    return r->img ? 0 : -1;
}
static void rig_close(Rig* r) { if (r->th_live) { r->cancel = 1; r->gate = 0; pthread_join(r->th, NULL); r->th_live = 0; } if (r->img) mp5_dimg_close(r->img); if (r->fd.fd > 0) close(r->fd.fd); r->img = NULL; }

static void make_in(Rig* r, const char* name, Mp5PrepIn* in)
{
    memset(in, 0, sizeof *in);
    snprintf(in->name, sizeof in->name, "%s", name);
    in->fmt = (int) mp5_dimg_format(r->img); in->method = mp5_dimg_method(r->img); in->slow = mp5_dconv_recommended(r->img);
    mp5_prep_fmt_name(in->fmt, in->method, in->fmt_name, sizeof in->fmt_name);
    in->disc_size = mp5_dimg_disc_size(r->img); in->file_size = r->file_size; in->free_bytes = r->free_b;
}

/* drives the flow: returns the last panel; time is virtual */
static double g_t;
static BootUiPanel g_pan;
static int g_hold;
static int step(Mp5Prep* p, int buttons) { int fin; g_t += 0.05; fin = mp5_prep_frame(p, g_t, buttons, &g_pan, &g_hold); return fin; }
static int panel_has(const char* s) { int i; if (strstr(g_pan.title, s)) return 1; for (i = 0; i < g_pan.nlines; ++i) if (strstr(g_pan.line[i], s)) return 1; for (i = 0; i < g_pan.nopt; ++i) if (strstr(g_pan.opt[i], s)) return 1; if (strstr(g_pan.bar_text, s)) return 1; for (i = 0; i < g_pan.nbtn; ++i) if (strstr(g_pan.btn_label[i], s)) return 1; return 0; }
static int run_until(Mp5Prep* p, Mp5PrepState want, int max)
{
    int i;
    for (i = 0; i < max && p->state != want && p->state != PS_FINISHED; ++i) { step(p, 0); usleep(1000); }
    return p->state == want;
}

/* ---------------------------------------------------------------- 1: decisions */
static void test_decisions(const char* t)
{
    static const struct { const char* file; int slow; } k[] = {
        { "synth.iso", 0 }, { "synth_lzma.rvz", 1 }, { "synth_zstd.rvz", 0 }, { "synth_none.rvz", 0 },
        { "find_tree/s_two_formats/c.gcz", 1 }, { "find_tree/s_two_formats/b.ciso", 0 }, { "find_tree/s_two_formats/a.iso", 0 }, { "find_tree/s_two_formats/d.rvz", 0 } };
    unsigned i;
    printf("-- decisions\n");
    for (i = 0; i < sizeof k / sizeof k[0]; ++i) {
        char p[600]; Fd f; uint64_t fs; Mp5DImg* img; Mp5PrepIn in; Mp5PrepDecision d;
        snprintf(p, sizeof p, "%s/%s", t, k[i].file);
        img = open_img(p, &f, &fs);
        CHECK(img != NULL, "open %s", k[i].file);
        if (!img) continue;
        memset(&in, 0, sizeof in);
        snprintf(in.name, sizeof in.name, "%s", "x"); in.fmt = (int) mp5_dimg_format(img); in.method = mp5_dimg_method(img); in.slow = mp5_dconv_recommended(img);
        in.disc_size = mp5_dimg_disc_size(img); in.file_size = fs; in.free_bytes = UINT64_MAX;
        mp5_prep_decide(&in, 0, &d);
        { char nm[40]; mp5_prep_fmt_name(in.fmt, in.method, nm, sizeof nm); printf("   %-34s %-12s -> %s\n", k[i].file, nm, d.action == MP5_PREP_OFFER ? "offer" : d.action == MP5_PREP_NONE ? "never asked" : "no space"); }
        CHECK((d.action == MP5_PREP_OFFER) == (k[i].slow != 0), "%s: action %d", k[i].file, (int) d.action);
        CHECK(k[i].slow || d.action == MP5_PREP_NONE, "%s: a fast format must never reach the screen", k[i].file);
        /* a fast format stays quiet even when the card is full or the About request is set */
        if (!k[i].slow) { in.free_bytes = 1; in.notes.requested = 1; mp5_prep_decide(&in, 1, &d); CHECK(d.action == MP5_PREP_NONE, "%s: no screen on a full card either", k[i].file); }
        mp5_dimg_close(img); close(f.fd);
    }
    {   /* declined, requested, free space, resume point */
        Mp5PrepIn in; Mp5PrepDecision d; char key[220];
        memset(&in, 0, sizeof in);
        snprintf(in.name, sizeof in.name, "Mario Party 5.gcz"); in.fmt = MP5_DIMG_GCZ; in.slow = 1; in.disc_size = 1459978240ull; in.file_size = 942745808ull; in.free_bytes = 5000000000ull;
        mp5_prep_decide(&in, 0, &d);
        CHECK(d.action == MP5_PREP_OFFER && d.need == 1459978240ull + (32ull << 20), "gcz offer, need %llu", (unsigned long long) d.need);
        CHECK(d.est_s > 500.0 && d.est_s < 700.0, "gcz estimate about 10 minutes (%.0f s)", d.est_s);
        mp5_prep_key(in.name, in.file_size, key, sizeof key); snprintf(in.notes.declined, sizeof in.notes.declined, "%s", key);
        mp5_prep_decide(&in, 0, &d); CHECK(d.action == MP5_PREP_NONE, "declined: not asked again");
        in.notes.requested = 1; mp5_prep_decide(&in, 0, &d); CHECK(d.action == MP5_PREP_OFFER, "About request overrides a decline");
        in.notes.requested = 0; mp5_prep_decide(&in, 1, &d); CHECK(d.action == MP5_PREP_OFFER, "requested flag argument overrides a decline");
        in.file_size += 1; mp5_prep_decide(&in, 0, &d); CHECK(d.action == MP5_PREP_OFFER, "another file of the same name is asked again");
        in.file_size -= 1; in.notes.declined[0] = 0;
        in.free_bytes = UINT64_MAX; mp5_prep_decide(&in, 0, &d); CHECK(d.action == MP5_PREP_OFFER, "unknown free space does not refuse");
        in.free_bytes = d.need - 1; mp5_prep_decide(&in, 0, &d); CHECK(d.action == MP5_PREP_NO_SPACE && d.short_by == 1, "one byte short is refused (short_by %llu)", (unsigned long long) d.short_by);
        in.free_bytes = d.need; mp5_prep_decide(&in, 0, &d); CHECK(d.action == MP5_PREP_OFFER, "exactly enough is accepted");
        in.partial_bytes = 1000ull << 20; in.free_bytes = 700ull << 20; mp5_prep_decide(&in, 0, &d);
        CHECK(d.resumes && d.resume_at == (999ull << 20), "resume point (%llu)", (unsigned long long) d.resume_at);
        CHECK(d.action == MP5_PREP_OFFER, "a partial copy needs only the rest (need %llu, free %llu)", (unsigned long long) d.need, (unsigned long long) in.free_bytes);
        CHECK(d.est_s < 300.0, "and the estimate counts only the rest (%.0f s)", d.est_s);
        /* the estimate per format: lzma / bzip2 are the slowest */
        CHECK(mp5_prep_rate_bps(MP5_DIMG_RVZ, MP5_DM_LZMA) < mp5_prep_rate_bps(MP5_DIMG_GCZ, 0), "lzma estimate slower than gcz");
        CHECK(mp5_prep_rate_bps(MP5_DIMG_RVZ, MP5_DM_BZIP2) <= mp5_prep_rate_bps(MP5_DIMG_RVZ, MP5_DM_LZMA), "bzip2 estimate not faster than lzma");
        /* notes round trip */
        { Mp5PrepNotes a, b; char txt[400]; memset(&a, 0, sizeof a); snprintf(a.declined, sizeof a.declined, "x y.rvz|123"); a.requested = 1; mp5_prep_notes_format(&a, txt, sizeof txt); mp5_prep_notes_parse(txt, &b);
          CHECK(!strcmp(a.declined, b.declined) && b.requested == 1, "notes round trip"); mp5_prep_notes_parse("", &b); CHECK(!b.declined[0] && !b.requested, "empty notes"); }
    }
    {   /* words */
        char s[64];
        mp5_prep_fmt_text_size(1459978240ull + (32ull << 20), s, sizeof s); CHECK(!strcmp(s, "1.5 GB"), "size words '%s'", s);
        mp5_prep_fmt_text_size(1500000001ull, s, sizeof s); CHECK(!strcmp(s, "1.6 GB"), "sizes round up '%s'", s);
        mp5_prep_fmt_text_size(40ull << 20, s, sizeof s); CHECK(!strcmp(s, "42 MB"), "small sizes in MB '%s'", s);
        mp5_prep_fmt_time(20.0, s, sizeof s); CHECK(!strcmp(s, "less than a minute"), "time '%s'", s);
        mp5_prep_fmt_time(61.0, s, sizeof s); CHECK(!strcmp(s, "about 2 minutes"), "time rounds up '%s'", s);
        mp5_prep_fmt_time(1330.0, s, sizeof s); CHECK(!strcmp(s, "about 23 minutes"), "time '%s'", s);
        mp5_prep_fmt_time(4800.0, s, sizeof s); CHECK(!strcmp(s, "about 1 h 20 min"), "time '%s'", s);
    }
}

/* ---------------------------------------------------------------- 2: free-space refusal */
static void test_no_space(const char* t)
{
    Rig r; Mp5PrepIn in; Mp5PrepDecision d; Mp5PrepOps ops; Mp5Prep p;
    printf("-- free-space refusal\n");
    if (rig_open(&r, t, "synth_lzma.rvz", "rvz")) { CHECK(0, "rig"); return; }
    r.free_b = (1ull << 20);                                   /* 1 MB free: the 4 MiB disc + the 32 MiB margin cannot be written */
    make_in(&r, "game.rvz", &in);
    mp5_prep_decide(&in, 0, &d);
    CHECK(d.action == MP5_PREP_NO_SPACE, "refused");
    rig_ops(&r, &ops);
    mp5_prep_init(&p, &in, &d, &ops, "game.iso");
    step(&p, 0);
    printf("   screen: %s | %s | %s\n", g_pan.title, g_pan.line[0], g_pan.line[2]);
    CHECK(p.state == PS_NO_SPACE && g_pan.accent == 1, "refusal screen");
    CHECK(panel_has("needs 38 MB") || panel_has("38 MB"), "says how much is needed in plain words");
    CHECK(panel_has("Only 2 MB") || panel_has("2 MB is free"), "says how much is free");
    CHECK(panel_has("Free up 37 MB") || panel_has("more"), "says how much more to free");
    CHECK(g_pan.nbtn == 1 && g_pan.btn_glyph[0] == 1, "only O is offered");
    CHECK(!g_hold, "no keep-awake for a refusal");
    CHECK(step(&p, MP5_PREP_BTN_CROSS) == 1, "X (or O) closes it");
    CHECK(r.starts == 0 && !exists(r.tmp), "nothing was started or written");
    CHECK(!p.use_converted && p.declined && r.notes.declined[0], "the game plays from the original; the refusal is remembered");
    rig_close(&r);

    /* the card fills up while it runs: the worker's own check refuses, the screen says so, and nothing is half-done silently */
    if (rig_open(&r, t, "synth_lzma.rvz", "rvz")) { CHECK(0, "rig2"); return; }
    r.free_b = 100ull << 20;
    make_in(&r, "game.rvz", &in);
    mp5_prep_decide(&in, 0, &d); CHECK(d.action == MP5_PREP_OFFER, "enough at first");
    rig_ops(&r, &ops); mp5_prep_init(&p, &in, &d, &ops, "game.iso");
    r.free_b = 10ull << 20;                                    /* another app filled the card between the question and the answer */
    step(&p, 0); step(&p, MP5_PREP_BTN_CROSS);
    CHECK(run_until(&p, PS_NO_SPACE, 3000), "the worker refuses a card that filled up (state %d)", (int) p.state);
    step(&p, 0);
    CHECK(panel_has("Not enough free space") && p.dec.short_by > 0, "refusal screen with a number");
    CHECK(!exists(r.fin), "no ISO written");
    rig_close(&r);
}

/* ---------------------------------------------------------------- 3: offer, run, delete question, cancel, resume */
static void test_flow(const char* t)
{
    Rig r; Mp5PrepIn in; Mp5PrepDecision d; Mp5PrepOps ops; Mp5Prep p; char plain[600]; int i;
    snprintf(plain, sizeof plain, "%s/synth.iso", t);
    printf("-- offer, O = play without converting\n");
    if (rig_open(&r, t, "synth_lzma.rvz", "rvz")) { CHECK(0, "rig"); return; }
    r.free_b = 500ull << 20; make_in(&r, "game.rvz", &in); mp5_prep_decide(&in, 0, &d); rig_ops(&r, &ops);
    mp5_prep_init(&p, &in, &d, &ops, "game.iso");
    step(&p, 0);
    printf("   screen: %s | %s | %s\n", g_pan.title, g_pan.line[1], g_pan.line[2]);
    CHECK(p.state == PS_OFFER && panel_has("Prepare the disc for faster loading"), "offer screen title");
    CHECK(panel_has("It takes") && panel_has("needs") && panel_has("free"), "offer shows the time and the space");
    CHECK(g_pan.nbtn == 2 && g_pan.btn_glyph[0] == 0 && g_pan.btn_glyph[1] == 1 && panel_has("Convert") && panel_has("Play without converting"), "X convert / O play");
    CHECK(!g_hold, "no keep-awake while only asking");
    CHECK(step(&p, MP5_PREP_BTN_CIRCLE) == 1 && r.starts == 0 && !p.use_converted && p.declined, "O ends it at once, nothing started");
    CHECK(r.notes.declined[0], "and remembers that");
    rig_close(&r);

    printf("-- X: convert, keep the original (default)\n");
    if (rig_open(&r, t, "synth_lzma.rvz", "rvz")) { CHECK(0, "rig"); return; }
    r.free_b = 500ull << 20; make_in(&r, "game.rvz", &in); mp5_prep_decide(&in, 0, &d); rig_ops(&r, &ops);
    mp5_prep_init(&p, &in, &d, &ops, "game.iso");
    step(&p, 0); step(&p, MP5_PREP_BTN_CROSS);
    CHECK(p.state == PS_RUNNING && r.starts == 1, "running");
    CHECK(run_until(&p, PS_ASK_DELETE, 5000), "finished (state %d)", (int) p.state);
    CHECK(same_file(r.fin, plain), "the new ISO equals the plain disc");
    CHECK(!exists(r.tmp), ".tmp renamed away");
    step(&p, 0);
    printf("   screen: %s | %s | opts %s / %s\n", g_pan.title, g_pan.line[0], g_pan.opt[0], g_pan.opt[1]);
    CHECK(g_pan.nopt == 2 && g_pan.sel == 0 && panel_has("Keep the original") && panel_has("Delete the original"), "delete question defaults to keep");
    CHECK(!g_hold, "worker is over: no keep-awake");
    CHECK(step(&p, MP5_PREP_BTN_CROSS) == 1, "X on the default ends it");
    CHECK(exists(r.src) && r.deletes == 0 && !p.deleted_original && p.use_converted, "original kept, new ISO used");
    rig_close(&r);

    printf("-- X: convert, then choose Delete\n");
    if (rig_open(&r, t, "synth_lzma.rvz", "rvz")) { CHECK(0, "rig"); return; }
    r.free_b = 500ull << 20; make_in(&r, "game.rvz", &in); mp5_prep_decide(&in, 0, &d); rig_ops(&r, &ops);
    mp5_prep_init(&p, &in, &d, &ops, "game.iso");
    step(&p, 0); step(&p, MP5_PREP_BTN_CROSS);
    CHECK(run_until(&p, PS_ASK_DELETE, 5000), "finished");
    step(&p, MP5_PREP_BTN_DOWN); CHECK(p.sel == 1 && g_pan.sel == 1, "down moves to Delete");
    step(&p, MP5_PREP_BTN_UP); CHECK(p.sel == 0, "up moves back");
    step(&p, MP5_PREP_BTN_DOWN);
    CHECK(step(&p, MP5_PREP_BTN_CROSS) == 1 && r.deletes == 1 && !exists(r.src) && p.deleted_original, "X on Delete removes the original");
    CHECK(same_file(r.fin, plain), "and the new ISO is intact");
    rig_close(&r);

    printf("-- O on the delete question keeps the original\n");
    if (rig_open(&r, t, "synth_lzma.rvz", "rvz")) { CHECK(0, "rig"); return; }
    r.free_b = 500ull << 20; make_in(&r, "game.rvz", &in); mp5_prep_decide(&in, 0, &d); rig_ops(&r, &ops);
    mp5_prep_init(&p, &in, &d, &ops, "game.iso");
    step(&p, 0); step(&p, MP5_PREP_BTN_CROSS); CHECK(run_until(&p, PS_ASK_DELETE, 5000), "finished");
    step(&p, MP5_PREP_BTN_DOWN);
    CHECK(step(&p, MP5_PREP_BTN_CIRCLE) == 1 && r.deletes == 0 && exists(r.src) && !p.deleted_original, "O keeps even with the cursor on Delete");
    rig_close(&r);

    printf("-- cancel (O) while running, then continue (X): the result equals the plain disc\n");
    if (rig_open(&r, t, "synth_lzma.rvz", "rvz")) { CHECK(0, "rig"); return; }
    r.free_b = 500ull << 20; make_in(&r, "game.rvz", &in); mp5_prep_decide(&in, 0, &d); rig_ops(&r, &ops);
    r.gate_at = 2u << 20; r.gate = 1;
    mp5_prep_init(&p, &in, &d, &ops, "game.iso");
    step(&p, 0); step(&p, MP5_PREP_BTN_CROSS);
    for (i = 0; i < 3000 && r.done < (2u << 20); ++i) usleep(1000);
    CHECK(r.done >= (2u << 20), "the worker reached the gate (%llu)", (unsigned long long) r.done);
    step(&p, 0);
    CHECK(g_hold == 1, "keep-awake is asked while the worker runs");
    printf("   running: %s | %s\n", g_pan.title, g_pan.bar_text);
    CHECK(g_pan.progress > 0.f && g_pan.progress < 1.f && panel_has("%"), "a bar with a percentage");
    CHECK(panel_has("left") || panel_has("working out"), "and the time left");
    CHECK(g_pan.nbtn == 1 && g_pan.btn_glyph[0] == 1 && panel_has("Stop"), "Circle stops");
    step(&p, MP5_PREP_BTN_CIRCLE);
    CHECK(p.canceling && g_hold, "stopping: still keeping awake until the worker is out");
    r.gate = 0;
    CHECK(run_until(&p, PS_CANCELED, 3000), "stopped (state %d)", (int) p.state);
    step(&p, 0);
    printf("   screen: %s | %s\n", g_pan.title, g_pan.line[0]);
    CHECK(exists(r.tmp) && !exists(r.fin), ".tmp stays, no ISO yet");
    CHECK(exists(r.src), "the original is untouched");
    CHECK(g_pan.nbtn == 3 && panel_has("Continue") && panel_has("Play without converting") && panel_has("Delete partial copy"), "continue / play / throw away");
    CHECK(!g_hold, "worker is over: no keep-awake");
    { struct stat st; stat(r.tmp, &st); CHECK(st.st_size >= (1 << 20), ".tmp holds the part that was done (%lld)", (long long) st.st_size); }
    step(&p, MP5_PREP_BTN_CROSS);
    CHECK(p.state == PS_RUNNING && r.starts == 2, "continues");
    CHECK(run_until(&p, PS_ASK_DELETE, 5000), "finished after the resume");
    CHECK(same_file(r.fin, plain), "resumed result equals the plain disc");
    rig_close(&r);

    printf("-- cancel, O: partial kept for later; the next decision continues it\n");
    if (rig_open(&r, t, "synth_lzma.rvz", "rvz")) { CHECK(0, "rig"); return; }
    r.free_b = 500ull << 20; make_in(&r, "game.rvz", &in); mp5_prep_decide(&in, 0, &d); rig_ops(&r, &ops);
    r.gate_at = 3u << 20; r.gate = 1;
    mp5_prep_init(&p, &in, &d, &ops, "game.iso");
    step(&p, 0); step(&p, MP5_PREP_BTN_CROSS);
    for (i = 0; i < 3000 && r.done < (3u << 20); ++i) usleep(1000);
    step(&p, MP5_PREP_BTN_CIRCLE); r.gate = 0;
    CHECK(run_until(&p, PS_CANCELED, 3000), "stopped");
    CHECK(step(&p, MP5_PREP_BTN_CIRCLE) == 1 && exists(r.tmp) && !p.use_converted && p.declined && r.discards == 0, "O: play now, partial kept, remembered");
    {   /* a later start (About asked for it): the partial copy is continued and counted */
        struct stat st; Mp5PrepIn in2; Mp5PrepDecision d2;
        stat(r.tmp, &st);
        in2 = in; in2.partial_bytes = (uint64_t) st.st_size; in2.notes = r.notes;
        mp5_prep_decide(&in2, 0, &d2); CHECK(d2.action == MP5_PREP_NONE, "declined: quiet at the next start");
        in2.notes.requested = 1; mp5_prep_decide(&in2, 0, &d2);
        CHECK(d2.action == MP5_PREP_OFFER && d2.resumes && d2.resume_at >= (1u << 20) && d2.est_s < d.est_s, "About asks again: it continues (resume at %llu)", (unsigned long long) d2.resume_at);
    }
    rig_close(&r);

    printf("-- cancel, Triangle: the partial copy goes away\n");
    if (rig_open(&r, t, "synth_lzma.rvz", "rvz")) { CHECK(0, "rig"); return; }
    r.free_b = 500ull << 20; make_in(&r, "game.rvz", &in); mp5_prep_decide(&in, 0, &d); rig_ops(&r, &ops);
    r.gate_at = 2u << 20; r.gate = 1;
    mp5_prep_init(&p, &in, &d, &ops, "game.iso");
    step(&p, 0); step(&p, MP5_PREP_BTN_CROSS);
    for (i = 0; i < 3000 && r.done < (2u << 20); ++i) usleep(1000);
    step(&p, MP5_PREP_BTN_CIRCLE); r.gate = 0;
    CHECK(run_until(&p, PS_CANCELED, 3000), "stopped");
    CHECK(step(&p, MP5_PREP_BTN_TRIANGLE) == 1 && r.discards == 1 && !exists(r.tmp) && exists(r.src), "partial removed, original kept");
    rig_close(&r);

    printf("-- a write error: the screen says so, X tries again\n");
    if (rig_open(&r, t, "synth_lzma.rvz", "rvz")) { CHECK(0, "rig"); return; }
    r.free_b = 500ull << 20; make_in(&r, "game.rvz", &in); mp5_prep_decide(&in, 0, &d); rig_ops(&r, &ops);
    r.fail_write = 1;
    mp5_prep_init(&p, &in, &d, &ops, "game.iso");
    step(&p, 0); step(&p, MP5_PREP_BTN_CROSS);
    CHECK(run_until(&p, PS_FAILED, 3000), "failed (state %d)", (int) p.state);
    step(&p, 0);
    printf("   screen: %s | %s\n", g_pan.title, g_pan.line[0]);
    CHECK(g_pan.accent == 1 && panel_has("could not be written") && panel_has("Try again"), "plain words for a write error");
    CHECK(!g_hold, "no keep-awake after the worker ended");
    r.fail_write = 0;
    step(&p, MP5_PREP_BTN_CROSS);
    CHECK(run_until(&p, PS_ASK_DELETE, 5000), "second try works");
    CHECK(same_file(r.fin, plain), "and the result is right");
    rig_close(&r);
}

/* ---------------------------------------------------------------- 4: the screen controller's panel + keep-awake policy */
static double c_now; static int c_buttons, c_power_ticks, c_hold_calls, c_shown;
static BootUiOps c_ops;
static double cop_now(void) { return c_now; }
static void cop_show(const uint32_t* px) { (void) px; ++c_shown; }
static int cop_buttons(void) { int b = c_buttons; c_buttons = 0; return b; }
static double c_step = 0.5;   /* virtual seconds per wait: composing a 960x544 picture per frame is the slow part of this test */
static void cop_sleep(unsigned ms) { (void) ms; c_now += c_step; bootui_ctl_tick(); }     /* the caller's wait runs the screen's tick: one thread, deterministic */
static void cop_power(void) { ++c_power_ticks; }
static void cop_hold(void) { ++c_hold_calls; }
static void cop_fatal(int on) { (void) on; }
static float cop_cf(void) { return -1.f; }
static void cop_log(const char* l) { (void) l; }
static void cop_abort(const char* w) { (void) w; }

typedef struct { int frames, hold_from, hold_to, end_at; int saw_btn; } PanelCtx;
static int pframe(void* c, double now, int b, BootUiPanel* p, int* hold)
{
    PanelCtx* x = (PanelCtx*) c; (void) now;
    ++x->frames;
    memset(p, 0, sizeof *p); p->progress = -1.f; snprintf(p->title, sizeof p->title, "T%d", x->frames);
    if (b) x->saw_btn = b;
    *hold = x->frames >= x->hold_from && x->frames <= x->hold_to;
    return x->frames >= x->end_at;
}

static void test_ctl(void)
{
    BootUiConfig cfg; PanelCtx x; int r;
    printf("-- screen controller: setup panel and keep-awake\n");
    memset(&c_ops, 0, sizeof c_ops);
    c_ops.now_s = cop_now; c_ops.show = cop_show; c_ops.buttons = cop_buttons; c_ops.sleep_ms = cop_sleep; c_ops.power_tick = cop_power; c_ops.set_fatal = cop_fatal;
    c_ops.cache_fraction = cop_cf; c_ops.log = cop_log; c_ops.abort_boot = cop_abort; c_ops.hold_awake = cop_hold;
    bootui_ctl_defaults(&cfg);
    c_now = 100.0; bootui_ctl_init(&c_ops, &cfg);
    c_buttons = 0;
    bootui_ctl_stage(BUI_STAGE_DISC);
    memset(&x, 0, sizeof x); x.hold_from = 5; x.hold_to = 5000; x.end_at = 100;       /* 100 frames x 0.5 s = 50 s of virtual time */
    c_power_ticks = c_hold_calls = c_shown = 0;
    c_buttons = 0;
    r = bootui_ctl_modal(pframe, &x);
    CHECK(r == 0 && x.frames == 100, "the panel ran until its frame function said done (%d frames, r=%d)", x.frames, r);
    CHECK(c_shown >= 99, "a picture per frame (%d)", c_shown);
    CHECK(c_hold_calls >= 45 && c_hold_calls <= 52, "hold_awake about once a second (%d calls in ~50 s)", c_hold_calls);
    CHECK(c_power_ticks == 0, "never the display (default) tick while a panel is up (%d)", c_power_ticks);
    CHECK(bootui_ctl_owned() && bootui_ctl_active(), "the boot screen continues where it was");
    /* no hold when the frame function does not ask */
    memset(&x, 0, sizeof x); x.hold_from = 99999; x.end_at = 20; c_hold_calls = 0;
    bootui_ctl_modal(pframe, &x);
    CHECK(c_hold_calls == 0, "no hold_awake when the panel does not ask (%d)", c_hold_calls);
    /* buttons reach the frame function */
    memset(&x, 0, sizeof x); x.end_at = 5; c_buttons = 2;
    bootui_ctl_modal(pframe, &x);
    CHECK(x.saw_btn == 2, "buttons arrive (%d)", x.saw_btn);
    /* the boot screen's own stuck clock does not fire because of a long panel */
    memset(&x, 0, sizeof x); x.hold_from = 1; x.hold_to = 100000; x.end_at = 80; c_step = 5.0;    /* 400 s: more than the 240 s stuck limit */
    bootui_ctl_modal(pframe, &x);
    c_step = 0.05; { int i; for (i = 0; i < 20; ++i) { c_now += 0.05; bootui_ctl_tick(); } }
    CHECK(bootui_ctl_active(), "still alive after a 400 s panel (no 'not getting anywhere' screen)");
    bootui_ctl_shutdown();
    CHECK(bootui_ctl_modal(pframe, &x) == -1, "no screen: the caller goes on without it");
}

int main(int argc, char** argv)
{
    if (argc < 2) { printf("usage: disc_prep_test <image dir>\n"); return 2; }
    test_decisions(argv[1]);
    test_no_space(argv[1]);
    test_flow(argv[1]);
    test_ctl();
    printf(g_fail ? "disc_prep_test: %d FAILED\n" : "disc_prep_test: all passed\n", g_fail);
    return g_fail ? 1 : 0;
}
