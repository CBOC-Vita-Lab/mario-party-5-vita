/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mp5_dprep.h"
#include "mp5_dcodec.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIB (1024.0 * 1024.0)

/* ---------------------------------------------------------------- notes */
void mp5_prep_key(const char* name, uint64_t file_size, char* out, unsigned cap)
{
    snprintf(out, cap, "%s|%llu", name ? name : "", (unsigned long long) file_size);
}

void mp5_prep_notes_parse(const char* text, Mp5PrepNotes* n)
{
    const char* p = text;
    memset(n, 0, sizeof *n);
    while (p && *p) {
        const char* e = strchr(p, '\n');
        const size_t len = e ? (size_t) (e - p) : strlen(p);
        if (len > 9 && !strncmp(p, "declined=", 9)) {
            const size_t k = len - 9 < sizeof n->declined - 1 ? len - 9 : sizeof n->declined - 1;
            memcpy(n->declined, p + 9, k); n->declined[k] = 0;
            if (k && n->declined[k - 1] == '\r') n->declined[k - 1] = 0;
        } else if (len >= 11 && !strncmp(p, "requested=1", 11)) n->requested = 1;
        p = e ? e + 1 : NULL;
    }
}

void mp5_prep_notes_format(const Mp5PrepNotes* n, char* out, unsigned cap)
{
    out[0] = 0;
    if (n->declined[0]) snprintf(out + strlen(out), cap - strlen(out), "declined=%s\n", n->declined);
    if (n->requested) snprintf(out + strlen(out), cap - strlen(out), "requested=1\n");
}

/* ---------------------------------------------------------------- numbers and words */
double mp5_prep_rate_bps(int fmt, int method)
{
    if (fmt == MP5_DIMG_GCZ) return 2.4 * MIB;
    if (fmt == MP5_DIMG_WIA && (method == MP5_DM_LZMA || method == MP5_DM_LZMA2)) return 1.3 * MIB;
    if (fmt == MP5_DIMG_WIA || fmt == MP5_DIMG_RVZ) {
        if (method == MP5_DM_LZMA || method == MP5_DM_LZMA2 || method == MP5_DM_BZIP2) return 1.0 * MIB;
    }
    return 20.0 * MIB;      /* the fast formats are bound by the card's writing speed (they are never offered a conversion) */
}

void mp5_prep_fmt_name(int fmt, int method, char* out, unsigned cap)
{
    const char* m = NULL;
    switch (method) {
        case MP5_DM_BZIP2: m = "bzip2"; break;
        case MP5_DM_LZMA: m = "lzma"; break;
        case MP5_DM_LZMA2: m = "lzma2"; break;
        case MP5_DM_ZSTD: m = "zstd"; break;
        default: break;
    }
    switch (fmt) {
        case MP5_DIMG_ISO: snprintf(out, cap, "ISO"); break;
        case MP5_DIMG_NKIT: snprintf(out, cap, "NKit"); break;
        case MP5_DIMG_CISO: snprintf(out, cap, "CISO"); break;
        case MP5_DIMG_GCZ: snprintf(out, cap, "GCZ"); break;
        case MP5_DIMG_WIA: if (m) snprintf(out, cap, "WIA, %s", m); else snprintf(out, cap, "WIA"); break;
        case MP5_DIMG_RVZ: if (m) snprintf(out, cap, "RVZ, %s", m); else snprintf(out, cap, "RVZ"); break;
        default: snprintf(out, cap, "unknown"); break;
    }
}

void mp5_prep_fmt_text_size(uint64_t bytes, char* out, unsigned cap)
{
    if (bytes >= 100ull * 1000ull * 1000ull) {
        const uint64_t tenths = (bytes + 99999999ull) / 100000000ull;       /* round UP to 0.1 GB */
        snprintf(out, cap, "%llu.%llu GB", (unsigned long long) (tenths / 10u), (unsigned long long) (tenths % 10u));
    } else {
        const uint64_t mb = (bytes + 999999ull) / 1000000ull;
        snprintf(out, cap, "%llu MB", (unsigned long long) mb);
    }
}

void mp5_prep_fmt_time(double s, char* out, unsigned cap)
{
    unsigned mins;
    if (s < 0.0) s = 0.0;
    if (s < 60.0) { snprintf(out, cap, "less than a minute"); return; }
    mins = (unsigned) ((s + 59.0) / 60.0);                      /* round up: never promise less than it takes */
    if (mins < 60u) snprintf(out, cap, "about %u minute%s", mins, mins == 1u ? "" : "s");
    else {
        const unsigned m5 = ((mins % 60u) + 4u) / 5u * 5u;       /* minutes in steps of 5 */
        const unsigned h = mins / 60u + (m5 >= 60u ? 1u : 0u);
        if (m5 % 60u == 0u) snprintf(out, cap, "about %u h", h);
        else snprintf(out, cap, "about %u h %u min", h, m5 % 60u);
    }
}

/* ---------------------------------------------------------------- the decision */
void mp5_prep_decide(const Mp5PrepIn* in, int requested_by_player, Mp5PrepDecision* d)
{
    char key[220];
    uint64_t at = 0;
    memset(d, 0, sizeof *d);
    d->action = MP5_PREP_NONE;
    if (!in->slow || in->disc_size == 0) return;                                   /* ISO, CISO, NKit, zstd / uncompressed RVZ and WIA: fast, never asked */
    mp5_prep_key(in->name, in->file_size, key, sizeof key);
    if (!requested_by_player && !in->notes.requested && in->notes.declined[0] && !strcmp(in->notes.declined, key)) return;   /* "play without converting": not asked again */
    if (in->partial_bytes > MP5_CONV_STEP && in->partial_bytes <= in->disc_size) at = (in->partial_bytes - MP5_CONV_STEP) & ~(uint64_t) (MP5_CONV_STEP - 1u);     /* the same resume point mp5_dconv_run uses (a leftover bigger than the disc is started over) */
    if (at >= in->disc_size) at = 0;
    d->resume_at = at;
    d->resumes = at > 0;
    d->need = (in->disc_size - at) + MP5_CONV_MARGIN;
    d->have = in->free_bytes;
    d->est_s = (double) (in->disc_size - at) / mp5_prep_rate_bps(in->fmt, in->method);
    if (in->free_bytes != UINT64_MAX && in->free_bytes < d->need) { d->action = MP5_PREP_NO_SPACE; d->short_by = d->need - in->free_bytes; return; }
    d->action = MP5_PREP_OFFER;
}

/* ---------------------------------------------------------------- the flow */
static void logf_(Mp5Prep* p, const char* fmt, long a, long b)
{
    char line[200];
    if (!p->ops.log) return;
    snprintf(line, sizeof line, fmt, a, b);
    p->ops.log(p->ops.ctx, line);
}

void mp5_prep_init(Mp5Prep* p, const Mp5PrepIn* in, const Mp5PrepDecision* dec, const Mp5PrepOps* ops, const char* out_name)
{
    memset(p, 0, sizeof *p);
    p->ops = *ops;
    p->in = *in;
    p->dec = *dec;
    p->state = dec->action == MP5_PREP_NO_SPACE ? PS_NO_SPACE : dec->action == MP5_PREP_OFFER ? PS_OFFER : PS_FINISHED;
    p->started_s = -1.0;
    snprintf(p->out_name, sizeof p->out_name, "%s", out_name ? out_name : "");
}

static void save(Mp5Prep* p, int declined, int clear_requested)
{
    Mp5PrepNotes n = p->in.notes;
    if (declined) mp5_prep_key(p->in.name, p->in.file_size, n.declined, sizeof n.declined);
    if (clear_requested) n.requested = 0;
    p->in.notes = n;
    if (p->ops.save_notes) p->ops.save_notes(p->ops.ctx, &n);
}

static void decline(Mp5Prep* p) { save(p, 1, 1); p->declined = 1; p->state = PS_FINISHED; logf_(p, "[prep] the player chose to play without converting", 0, 0); }

static int begin_run(Mp5Prep* p, double now)
{
    p->canceling = 0; p->fail_why = 0;
    p->started_s = now; p->start_done = p->done;
    if (p->ops.start && p->ops.start(p->ops.ctx) == 0) { p->state = PS_RUNNING; save(p, 0, 1); logf_(p, "[prep] conversion started", 0, 0); return 1; }
    p->fail_why = -1;
    p->state = PS_FAILED;
    return 0;
}

static double time_left_s(const Mp5Prep* p, double now)
{
    const double el = now - p->started_s;
    const uint64_t moved = p->done > p->start_done ? p->done - p->start_done : 0u;
    double rate = mp5_prep_rate_bps(p->in.fmt, p->in.method);
    if (el >= 5.0 && moved >= (4ull << 20)) rate = (double) moved / el;          /* measured on this run once there is something to measure */
    return p->total > p->done ? (double) (p->total - p->done) / rate : 0.0;
}

static void btn(BootUiPanel* P, int glyph, const char* label)
{
    if (P->nbtn >= 3) return;
    P->btn_glyph[P->nbtn] = glyph;
    snprintf(P->btn_label[P->nbtn], sizeof P->btn_label[0], "%s", label);
    P->nbtn++;
}
static void line(BootUiPanel* P, const char* fmt, const char* a, const char* b, const char* c)
{
    if (P->nlines >= BOOTUI_PANEL_LINES) return;
    snprintf(P->line[P->nlines++], sizeof P->line[0], fmt, a ? a : "", b ? b : "", c ? c : "");
}
static void short_name(const char* n, char* out, unsigned cap, unsigned maxc)   /* keeps the end (the extension) */
{
    const size_t l = strlen(n);
    if (l <= maxc) snprintf(out, cap, "%s", n);
    else snprintf(out, cap, "%.*s...%s", (int) (maxc / 2), n, n + l - (maxc / 2 - 3));
}

int mp5_prep_frame(Mp5Prep* p, double now, int b, BootUiPanel* P, int* hold_awake)
{
    char t1[48], t2[48], t3[48], nm[64];
    *hold_awake = 0;
    memset(P, 0, sizeof *P);
    P->progress = -1.f;
    if (p->state == PS_FINISHED) return 1;

    if (p->state == PS_RUNNING) {
        uint64_t done = 0, total = 0, need = 0;
        int res = 0;
        const int ended = p->ops.poll ? p->ops.poll(p->ops.ctx, &done, &total, &res, &need) : 1;
        if (total) { p->done = done; p->total = total; }
        if (ended) {
            p->canceling = 0;
            if (res == MP5_CONV_OK) { p->use_converted = 1; p->state = PS_ASK_DELETE; p->sel = 0; logf_(p, "[prep] conversion finished", 0, 0); }
            else if (res == MP5_CONV_ABORTED) { p->state = PS_CANCELED; logf_(p, "[prep] conversion stopped by the player at %ld%%", total ? (long) (done * 100u / total) : 0, 0); }
            else if (res == MP5_CONV_NO_SPACE) {
                p->dec.need = need; p->dec.have = p->ops.free_bytes ? p->ops.free_bytes(p->ops.ctx) : UINT64_MAX;
                p->dec.short_by = p->dec.have != UINT64_MAX && need > p->dec.have ? need - p->dec.have : 0;
                p->state = PS_NO_SPACE;
            } else { p->fail_why = res; p->state = PS_FAILED; logf_(p, "[prep] conversion failed: %ld", res, 0); }
        } else if (b & MP5_PREP_BTN_CIRCLE && !p->canceling) {
            p->canceling = 1;
            if (p->ops.request_cancel) p->ops.request_cancel(p->ops.ctx);
        }
    }

    switch (p->state) {
    case PS_OFFER: {
        mp5_prep_fmt_time(p->dec.est_s, t1, sizeof t1);
        mp5_prep_fmt_text_size(p->dec.need, t2, sizeof t2);
        mp5_prep_fmt_text_size(p->dec.have, t3, sizeof t3);
        snprintf(P->title, sizeof P->title, "Prepare the disc for faster loading");
        mp5_prep_fmt_name(p->in.fmt, p->in.method, nm, sizeof nm);
        line(P, "Your disc file is packed (%s), so the game loads slowly.", nm, NULL, NULL);
        line(P, "A plain copy can be made once, right here on the Vita.", NULL, NULL, NULL);
        line(P, "It takes %s and needs %s free.", t1, t2, NULL);
        if (p->dec.have != UINT64_MAX) line(P, "Free space now: %s.", t3, NULL, NULL);
        line(P, p->dec.resumes ? "A part is already done: it continues from there." : "Your original file is not changed.", NULL, NULL, NULL);
        btn(P, 0, "Convert");
        btn(P, 1, "Play without converting");
        if (b & MP5_PREP_BTN_CROSS) begin_run(p, now);
        else if (b & MP5_PREP_BTN_CIRCLE) decline(p);
        break;
    }
    case PS_NO_SPACE: {
        mp5_prep_fmt_text_size(p->dec.need, t1, sizeof t1);
        mp5_prep_fmt_text_size(p->dec.have, t2, sizeof t2);
        mp5_prep_fmt_text_size(p->dec.short_by, t3, sizeof t3);
        P->accent = 1;
        snprintf(P->title, sizeof P->title, "Not enough free space to prepare the disc");
        line(P, "Preparing the disc needs %s free on the memory card.", t1, NULL, NULL);
        line(P, "Only %s is free, so nothing was started.", t2, NULL, NULL);
        line(P, "Free up %s more (screenshots, videos, games),", t3, NULL, NULL);
        line(P, "then use Settings > About > Convert for faster loading.", NULL, NULL, NULL);
        line(P, "The game starts now and loads more slowly until then.", NULL, NULL, NULL);
        btn(P, 1, "Play without converting");
        if (b & (MP5_PREP_BTN_CIRCLE | MP5_PREP_BTN_CROSS)) decline(p);
        break;
    }
    case PS_RUNNING: {
        *hold_awake = 1;
        short_name(p->in.name, nm, sizeof nm, 40);
        snprintf(P->title, sizeof P->title, p->canceling ? "Stopping..." : "Preparing the disc...");
        line(P, "Making a plain copy of %s", nm, NULL, NULL);
        line(P, "Keep the console on and the card in. The screen may", NULL, NULL, NULL);
        line(P, "turn off by itself: the copy keeps going.", NULL, NULL, NULL);
        P->progress = p->total ? (float) ((double) p->done / (double) p->total) : 0.f;
        if (p->canceling) snprintf(P->bar_text, sizeof P->bar_text, "%d%%  -  stopping, the part done is kept", (int) (P->progress * 100.f));
        else if (p->total && (p->done > p->start_done || now - p->started_s > 3.0)) {
            mp5_prep_fmt_time(time_left_s(p, now), t1, sizeof t1);
            snprintf(P->bar_text, sizeof P->bar_text, "%d%%  -  %s left", (int) (P->progress * 100.f), t1);
        } else snprintf(P->bar_text, sizeof P->bar_text, "0%%  -  working out the time left");
        if (!p->canceling) btn(P, 1, "Stop");
        break;
    }
    case PS_CANCELED: {
        const int pct = p->total ? (int) (p->done * 100u / p->total) : 0;
        snprintf(P->title, sizeof P->title, "Stopped");
        snprintf(P->line[P->nlines++], sizeof P->line[0], "The copy is %d%% done and is kept on the card.", pct);
        line(P, "You can continue now, or later from Settings > About.", NULL, NULL, NULL);
        line(P, "Your original disc file was not changed.", NULL, NULL, NULL);
        btn(P, 0, "Continue");
        btn(P, 1, "Play without converting");
        btn(P, 2, "Delete partial copy");
        if (b & MP5_PREP_BTN_CROSS) begin_run(p, now);
        else if (b & MP5_PREP_BTN_CIRCLE) decline(p);
        else if (b & MP5_PREP_BTN_TRIANGLE) { if (p->ops.discard_partial) p->ops.discard_partial(p->ops.ctx); decline(p); }
        break;
    }
    case PS_FAILED: {
        P->accent = 1;
        snprintf(P->title, sizeof P->title, "The disc could not be prepared");
        if (p->fail_why == MP5_CONV_WRITE) { line(P, "The memory card could not be written to.", NULL, NULL, NULL); line(P, "It may be full, or it was taken out.", NULL, NULL, NULL); }
        else if (p->fail_why == MP5_CONV_READ) { line(P, "The disc file could not be read all the way.", NULL, NULL, NULL); line(P, "It may be damaged or copied incompletely.", NULL, NULL, NULL); }
        else { line(P, "The disc file could not be opened or the copy not started.", NULL, NULL, NULL); }
        line(P, "Your original disc file was not changed.", NULL, NULL, NULL);
        btn(P, 0, "Try again");
        btn(P, 1, "Play without converting");
        if (b & MP5_PREP_BTN_CROSS) begin_run(p, now);
        else if (b & MP5_PREP_BTN_CIRCLE) decline(p);
        break;
    }
    case PS_ASK_DELETE: {
        mp5_prep_fmt_text_size(p->in.file_size, t1, sizeof t1);
        short_name(p->out_name, nm, sizeof nm, 44);
        P->accent = 2;
        snprintf(P->title, sizeof P->title, "The disc is ready");
        line(P, "A plain copy was made: %s", nm, NULL, NULL);
        line(P, "From now on the game loads from it.", NULL, NULL, NULL);
        line(P, "The packed original can be deleted to free %s.", t1, NULL, NULL);
        line(P, "Keep it unless you have another copy of it.", NULL, NULL, NULL);
        if (b & MP5_PREP_BTN_UP) p->sel = 0;
        else if (b & MP5_PREP_BTN_DOWN) p->sel = 1;
        snprintf(P->opt[0], sizeof P->opt[0], "Keep the original");
        snprintf(P->opt[1], sizeof P->opt[1], "Delete the original");
        P->nopt = 2; P->sel = p->sel;
        btn(P, 0, "Choose");
        btn(P, 1, "Keep the original");
        if (b & MP5_PREP_BTN_CIRCLE) { p->state = PS_FINISHED; }
        else if (b & MP5_PREP_BTN_CROSS) {
            if (p->sel == 1 && p->ops.delete_original && p->ops.delete_original(p->ops.ctx) == 0) { p->deleted_original = 1; logf_(p, "[prep] the original was deleted at the player's choice", 0, 0); }
            else if (p->sel == 1) logf_(p, "[prep] the original could not be deleted", 0, 0);
            p->state = PS_FINISHED;
        }
        break;
    }
    default: break;
    }
    return p->state == PS_FINISHED;
}
