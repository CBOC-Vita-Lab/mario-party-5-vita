/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Problem report from the console (P6): see vita_report.h.  Model: Melee HD's report path (the player sends a scrubbed log and a note; one POST /v1/report). */
#include "../../include/port/test_env.h"
#include "vita_report.h"
#include "vita_report_core.h"
#include "vita_paths.h"
#include "vita_safe_replace.h"
#include "mp5_settings.h"
#include "../../net/mp5svc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef MP5_REPORT_HOST
#include <time.h>
#include <sys/stat.h>
#if MP5_REPORT_ONLINE_LIVE
static double now_s(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double) t.tv_sec + (double) t.tv_nsec / 1e9; }
#endif
static void make_dir(const char* d) { mkdir(d, 0777); }
static void flush_log(void) {}
static const char* scene_name(void) { return MP5_TEST_ENV("MP5_REPORT_SCENE") ? MP5_TEST_ENV("MP5_REPORT_SCENE") : "host"; }
#define BUILD_ID "hosttest"
#else
#include "vita_log.h"
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#ifndef MP5_BUILD_ID
#define MP5_BUILD_ID "nogit"
#endif
#define BUILD_ID MP5_BUILD_ID
#if MP5_REPORT_ONLINE_LIVE
static double now_s(void) { return (double) sceKernelGetProcessTimeWide() / 1e6; }
#endif
static void make_dir(const char* d) { sceIoMkdir(d, 0777); }
static void flush_log(void) { melee_vita_log_flush(); }
/* the overlay (module) the game is in: omcurovl indexes the same table as the V2a scene hooks in vita_main.c */
extern int omcurovl;
#define DLL(n) #n,
static const char* const s_ovl_names[] = {
#include "../../../include/ovl_table.h"
    0 };
#undef DLL
static const char* scene_name(void)
{
    unsigned n = 0;
    const int ovl = omcurovl;
    while (s_ovl_names[n]) ++n;
    return (ovl >= 0 && (unsigned) ovl < n) ? s_ovl_names[ovl] : "unknown";
}
#endif

static char s_dir[200] = MELEE_HD_ROOT "/reports";
static char s_root[200] = MELEE_HD_ROOT;
static char s_err[96];
static int s_sent;
#if MP5_REPORT_ONLINE_LIVE
static int s_inflight = -1;          /* slot being sent, -1 none */
static double s_next_try, s_next_status, s_next_pend;   /* s_next_pend: next look at the queue files (not every frame: fopen x MP5R_SLOTS on the game thread) */
static int s_pend;
static int s_stopped_today;
#endif

void mp5_report_set_dir(const char* dir)
{
    snprintf(s_dir, sizeof s_dir, "%s", dir);
    snprintf(s_root, sizeof s_root, "%s", dir);
    { char* sl = strrchr(s_root, '/'); if (sl) *sl = 0; }
}
const char* mp5_report_error(void) { return s_err; }
int mp5_report_sent(void) { return s_sent; }
int mp5_report_online_live(void) { return MP5_REPORT_ONLINE_LIVE; }

static void slot_path(int slot, char* out, size_t n) { snprintf(out, n, "%s/q%d.rep", s_dir, slot); }

static char* read_file(const char* path, size_t* n)
{
    FILE* f = fopen(path, "rb");
    long sz; char* b;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); sz = ftell(f); fseek(f, 0, SEEK_SET);
    if (sz < 0 || sz > 200000) { fclose(f); return NULL; }
    b = (char*) malloc((size_t) sz + 1);
    if (!b) { fclose(f); return NULL; }
    *n = fread(b, 1, (size_t) sz, f); b[*n] = 0; fclose(f);
    return b;
}

/* the last `max` bytes of a file (starting at a line start), or NULL */
static char* file_tail(const char* path, size_t max, size_t* n)
{
    FILE* f = fopen(path, "rb");
    long sz; size_t from = 0, got; char* b;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); sz = ftell(f);
    if (sz <= 0) { fclose(f); return NULL; }
    if ((size_t) sz > max) from = (size_t) sz - max;
    fseek(f, (long) from, SEEK_SET);
    b = (char*) malloc((size_t) sz - from + 1);
    if (!b) { fclose(f); return NULL; }
    got = fread(b, 1, (size_t) sz - from, f); fclose(f); b[got] = 0;
    if (from) { char* nl = memchr(b, '\n', got); if (nl && nl + 1 < b + got) { size_t skip = (size_t) (nl + 1 - b); memmove(b, nl + 1, got - skip + 1); got -= skip; } }
    *n = got;
    return b;
}

static int slot_seq(int slot)
{
    char p[260]; size_t n; char* b; Mp5rReport r; int seq = -1;
    slot_path(slot, p, sizeof p);
    b = read_file(p, &n);
    if (!b) return -1;
    if (mp5r_parse(b, n, &r)) { seq = (int) r.seq; mp5r_free(&r); }
    free(b);
    return seq;
}

int mp5_report_pending(void)
{
    int i, n = 0;
    for (i = 0; i < MP5R_SLOTS; i++) { char p[260]; FILE* f; slot_path(i, p, sizeof p); f = fopen(p, "rb"); if (f) { fclose(f); n++; } }
    return n;
}

/* ---- what is sent: the same list as PRIVACY.md ------------------------------------------------------------------------------------------ */
int mp5_report_what_line(int i, char* out, int n)
{
    static const char* const lines[] = {
        "The end of the game log and the last crash log",
        "Game version, Settings, where you are in the game",
        "Your player name and your note",
        0 };
    int k = 0;
    while (lines[k]) k++;
    if (i < 0 || i >= k) return 0;
    snprintf(out, (size_t) n, "%s", lines[i]);
    return 1;
}

/* ---- collecting ------------------------------------------------------------------------------------------------------------------------------ */
static void add(char* dst, size_t cap, size_t* len, const char* s)
{
    size_t l = strlen(s);
    if (*len + l + 1 > cap) l = cap > *len + 1 ? cap - *len - 1 : 0;
    memcpy(dst + *len, s, l); *len += l; dst[*len] = 0;
}

static char* scrubbed_tail(const char* path, size_t max)
{
    size_t n = 0; char* t = file_tail(path, max, &n); char* o;
    if (!t) return NULL;
    o = (char*) malloc(n * 2 + 32);
    if (!o) { free(t); return NULL; }
    mp5r_scrub(t, n, o, n * 2 + 32);
    free(t);
    return o;
}

/* clock and core lines from the start of the log: lines that mention clocks, cores or CPU, at most 8 (no addresses: scrubbed anyway) */
static void add_clock_lines(char* ev, size_t cap, size_t* len)
{
    char p[260]; size_t n = 0; char* b; char* line; int found = 0;
    snprintf(p, sizeof p, "%s/log.txt", s_root);
    b = file_tail(p, 60000, &n);   /* the tail of a log that started long ago may lack them: then the previous log's start is not searched */
    if (!b) return;
    for (line = strtok(b, "\n"); line && found < 8; line = strtok(NULL, "\n")) {
        if (strstr(line, "clock") || strstr(line, "Clock") || strstr(line, "core") || strstr(line, "Core") || strstr(line, "MHz")) {
            char sc[300]; mp5r_scrub(line, strlen(line), sc, sizeof sc);
            add(ev, cap, len, "sys "); add(ev, cap, len, sc); add(ev, cap, len, "\n");
            found++;
        }
    }
    free(b);
}

int mp5_report_queue(const char* kind, const char* note)
{
    Mp5rReport r;
    char* log = NULL; char* prev; char* crash; char* ev; size_t evlen = 0, len = 0;
    char p[260], tmp[300], tm[MP5R_NOTE_MAX + 1]; int i, slot = -1, oldest = 0, best = -1, oldseq = 0x7fffffff, maxseq = 0;
    char* packed; size_t plen = 0; int ok;
    s_err[0] = 0;
    flush_log();
    memset(&r, 0, sizeof r);
    snprintf(r.kind, sizeof r.kind, "%s", kind && *kind ? kind : MP5_REPORT_MANUAL);
    /* note: one line, no control characters */
    tm[0] = 0;
    if (note) { char c1[500]; size_t k = 0, j; for (j = 0; note[j] && k < 400; j++) { unsigned char ch = (unsigned char) note[j]; c1[k++] = (ch < 32 || ch == 127) ? ' ' : (char) ch; } c1[k] = 0; mp5r_scrub(c1, k, tm, sizeof tm); }
    tm[MP5R_NOTE_MAX] = 0;
    r.note = tm;
    /* log: the end of the previous run's log (up to 6000 bytes) then the end of this run's log, 24000 in all */
    snprintf(p, sizeof p, "%s/log.txt.prev", s_root); prev = scrubbed_tail(p, 6000);
    snprintf(p, sizeof p, "%s/log.txt", s_root);
    {
        char* cur = scrubbed_tail(p, MP5R_LOG_MAX);
        const char* head = prev ? "--- previous run ---\n" : "";
        const char* mid = prev ? "\n--- this run ---\n" : "";
        size_t need = strlen(head) + (prev ? strlen(prev) : 0) + strlen(mid) + (cur ? strlen(cur) : 0) + 1;
        log = (char*) malloc(need);
        if (log) {
            log[0] = 0;
            if (prev) { strcat(log, head); strcat(log, prev); strcat(log, mid); }
            if (cur) strcat(log, cur);
            len = strlen(log);
            if (len > MP5R_LOG_MAX) { memmove(log, log + (len - MP5R_LOG_MAX), MP5R_LOG_MAX + 1); }
        }
        free(cur);
    }
    free(prev);
    r.log = log ? log : (char*) "";
    /* events: kind, build, scene, player, the clock and core lines, the Settings, the last crash log */
    ev = (char*) malloc(MP5R_EVENTS_MAX + 1);
    if (!ev) { free(log); snprintf(s_err, sizeof s_err, "Not enough memory to make a report."); return 0; }
    ev[0] = 0;
    snprintf(tmp, sizeof tmp, "kind=%s\nbuild=%s\nscene=%s\nplayer=%s\nonline_live=%d\n", r.kind, BUILD_ID, scene_name(), mp5s_player_name()[0] ? mp5s_player_name() : "Player", MP5_REPORT_ONLINE_LIVE);
    { char sc[300]; mp5r_scrub(tmp, strlen(tmp), sc, sizeof sc); add(ev, MP5R_EVENTS_MAX, &evlen, sc); }
    add_clock_lines(ev, MP5R_EVENTS_MAX - 6000, &evlen);
    for (i = 0; i < MP5S_COUNT; i++) {
        char val[40]; const mp5s_desc* d = mp5s_info(i);
        if (!d) continue;
        snprintf(tmp, sizeof tmp, "setting %s=%s%s\n", d->name, mp5s_value_text(i, val, sizeof val), mp5s_is_default(i) ? "" : " (changed)");
        add(ev, MP5R_EVENTS_MAX - 5500, &evlen, tmp);
    }
    snprintf(p, sizeof p, "%s/log.txt.crash", s_root); crash = scrubbed_tail(p, 5000);
    if (crash) { add(ev, MP5R_EVENTS_MAX, &evlen, "--- last crash log ---\n"); add(ev, MP5R_EVENTS_MAX, &evlen, crash); free(crash); }
    else add(ev, MP5R_EVENTS_MAX, &evlen, "--- no crash log ---\n");
    r.events = ev;
    snprintf(tmp, sizeof tmp, "online_live=%d queued=%d", MP5_REPORT_ONLINE_LIVE, mp5_report_pending());
    r.conn = tmp;

    /* slot: first free, else the one with the lowest sequence (the oldest report is replaced) */
    make_dir(s_root); make_dir(s_dir);
    for (i = 0; i < MP5R_SLOTS; i++) {
        int sq = slot_seq(i);
        if (sq < 0) { char q[260]; FILE* f; slot_path(i, q, sizeof q); f = fopen(q, "rb"); if (f) { fclose(f); sq = 0; /* unreadable file: replaceable */ } else if (mp5_safe_there(q) != 0) sq = 0; /* (not a free one) */ }
        if (sq < 0 && slot < 0) slot = i;
        if (sq >= 0) { if (sq > maxseq) maxseq = sq; if (sq < oldseq) { oldseq = sq; best = i; } }
    }
    (void) oldest;
    if (slot < 0) slot = best >= 0 ? best : 0;
    r.seq = (unsigned) maxseq + 1u;
    packed = mp5r_pack(&r, &plen);
    ok = 0;
    if (packed) {
        slot_path(slot, p, sizeof p);
        ok = mp5_safe_write_file(p, packed, plen) ? 1 : 0;   /* the safe replace returns 1 on success */
        free(packed);
    }
    if (!ok) snprintf(s_err, sizeof s_err, "The report could not be saved on the memory card.");
#if MP5_REPORT_ONLINE_LIVE
    s_next_pend = 0.0;   /* look at the queue again at the next pump */
#endif
    free(log); free(ev);
    return ok;
}

/* ---- sending ---------------------------------------------------------------------------------------------------------------------------------- */
int mp5_report_online_ready(void)
{
#if MP5_REPORT_ONLINE_LIVE
    const Mp5SvcAccount* a = mp5svc_account();
    const Mp5SvcStatus* st = mp5svc_status();
    return a && a->registered && st && st->online && !st->maintenance && !st->kill_report;
#else
    return 0;
#endif
}

#if MP5_REPORT_ONLINE_LIVE
static int oldest_slot(void)
{
    int i, best = -1, bs = 0x7fffffff;
    for (i = 0; i < MP5R_SLOTS; i++) {
        char p[260]; FILE* f; int sq;
        slot_path(i, p, sizeof p);
        f = fopen(p, "rb");
        if (!f) continue;
        fclose(f);
        sq = slot_seq(i);
        if (sq < 0) { remove(p); continue; }   /* a file that does not parse is dropped, never sent */
        if (sq < bs) { bs = sq; best = i; }
    }
    return best;
}

#endif

void mp5_report_pump(void)
{
#if MP5_REPORT_ONLINE_LIVE
    const double t = now_s();
    if (s_inflight >= 0) {
        int st;
        mp5svc_pump();
        st = mp5svc_report_state();
        if (st == 2) { char p[260]; slot_path(s_inflight, p, sizeof p); remove(p); s_inflight = -1; s_sent++; s_err[0] = 0; s_next_try = t + 5.0; }
        else if (st == -1) {
            const char* e = mp5svc_report_error();
            snprintf(s_err, sizeof s_err, "%s", e && *e ? e : "The report could not be sent.");
            s_stopped_today = strstr(s_err, "most reports") != NULL;
            s_next_try = t + (s_stopped_today ? 3600.0 : 120.0);
            s_inflight = -1;
        }
        return;
    }
    if (t < s_next_try) return;
    if (t >= s_next_pend) { s_pend = mp5_report_pending(); s_next_pend = t + 2.0; }
    if (s_pend == 0) return;
    {
        const Mp5SvcAccount* a = mp5svc_account();
        if (!a || !a->registered) return;                      /* nobody to send as: the report waits on the card */
        if (t >= s_next_status) { mp5svc_status_request(); s_next_status = t + 60.0; }
        mp5svc_pump();
        if (!mp5_report_online_ready()) return;
    }
    {
        const int slot = oldest_slot();
        char p[260]; size_t n = 0; char* b; Mp5rReport r;
        if (slot < 0) return;
        slot_path(slot, p, sizeof p);
        b = read_file(p, &n);
        if (b && mp5r_parse(b, n, &r)) {
            if (mp5svc_report_problem(r.note, r.log, r.events, r.conn) == 0) s_inflight = slot;
            else { snprintf(s_err, sizeof s_err, "%s", mp5svc_report_error()); s_next_try = t + 120.0; }
            mp5r_free(&r);
        } else remove(p);
        free(b);
    }
#endif
}
