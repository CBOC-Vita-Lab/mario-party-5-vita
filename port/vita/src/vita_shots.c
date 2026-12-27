/* SPDX-License-Identifier: GPL-3.0-or-later */
/* P10 test hooks: see vita_shots.h. The picture comes from the GX glue's last display copy (gxglue_last_frame: RGBA8, top row first), the same copy the host's
 * PNG shots use, so no GL / GXM read-back code is needed on the console; it is requested only at a shot second (it waits for the back end to finish). */
#include "vita_shots.h"
#include "vita_log.h"
#include "vita_options.h"
#include "vita_paths.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__vita__)
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
static double now_s(void) { return (double) sceKernelGetProcessTimeWide() / 1000000.0; }
__attribute__((unused)) static void make_dir(const char* d) { sceIoMkdir(d, 0777); }
#else
#include <sys/stat.h>
#include <time.h>
static double now_s(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double) t.tv_sec + t.tv_nsec / 1e9; }
__attribute__((unused)) static void make_dir(const char* d) { mkdir(d, 0777); }
#endif

static long long s_frame;
static double s_t0 = -1;

void mp5_marks_set_frame(long long frame) { if (s_t0 < 0) s_t0 = now_s(); s_frame = frame; }   /* (t = seconds since the first game frame) */
void melee_vita_mark(const char* name)
{
    melee_vita_log_boot("[mark] %s t=%.1f frame=%lld", name, s_t0 < 0 ? 0.0 : now_s() - s_t0, s_frame);
}
void mp5_mark_from_stderr(const char* line)
{
    if (strstr(line, "script finished")) melee_vita_mark("script finished");
    else if (strstr(line, "[warp] reached") || strstr(line, "warp reached")) melee_vita_mark("warp reached");
}

#ifndef MELEE_VITA_RELEASE
#ifndef MP5_SHOTS_DIR
#define MP5_SHOTS_DIR MELEE_HD_ROOT "/shots"
#endif
#define SHOTS_MAX 16
extern int gxglue_last_frame(const unsigned char** rgba_top_first, int* w, int* h);   /* gx/sdk-gx/include/gxglue.h */

static int s_at[SHOTS_MAX], s_n, s_done;   /* seconds asked, how many, how many written (the list is kept ascending) */
static int s_init;

int mp5_shots_parse(const char* list, int* out, int max)
{
    int n = 0;
    const char* p = list;
    while (p && *p && n < max) {
        char* end;
        long v = strtol(p, &end, 10);
        if (end == p) { ++p; continue; }
        if (v >= 0 && v < 100000) {
            int i, dup = 0;
            for (i = 0; i < n; ++i) if (out[i] == (int) v) dup = 1;
            if (!dup) out[n++] = (int) v;
        }
        p = end;
    }
    for (int i = 1; i < n; ++i) { int k = out[i], j = i - 1; while (j >= 0 && out[j] > k) { out[j + 1] = out[j]; --j; } out[j + 1] = k; }
    return n;
}

int mp5_shots_write_ppm(const char* path, const unsigned char* px, int w, int h)
{
    char tmp[512];
    FILE* f;
    unsigned char* row;
    int x, y;
    if (!px || w <= 0 || h <= 0) return -1;
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    f = fopen(tmp, "wb");
    if (!f) return -2;
    row = (unsigned char*) malloc((size_t) w * 3);
    if (!row) { fclose(f); return -3; }
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (y = 0; y < h; ++y) {
        const unsigned char* s = px + (size_t) y * w * 4;
        for (x = 0; x < w; ++x) { row[x * 3] = s[x * 4]; row[x * 3 + 1] = s[x * 4 + 1]; row[x * 3 + 2] = s[x * 4 + 2]; }
        if (fwrite(row, 3, (size_t) w, f) != (size_t) w) { free(row); fclose(f); return -4; }
    }
    free(row);
    if (fclose(f) != 0) return -5;
    if (rename(tmp, path) != 0) { remove(path); if (rename(tmp, path) != 0) return -6; }   /* (the harness never sees a half-written file) */
    return 0;
}

#ifdef __vita__
extern const void* mp5_gxm_last_shown(int* w, int* h, int* stridePx) __attribute__((weak));   /* gxm/gxm_core.cpp */
/* direct-GXM build: no picture is read back at the present, so take the newest finished one (A8B8G8R8; also with the panel off, when nothing is shown) */
static const unsigned char* front_buffer(int* w, int* h)
{
    static unsigned char* copy;
    int y, stride = 0;
    const unsigned char* base = mp5_gxm_last_shown ? (const unsigned char*) mp5_gxm_last_shown(w, h, &stride) : NULL;
    if (!base || *w <= 0 || *w > 960 || *h <= 0 || *h > 544) return NULL;
    if (!copy) copy = (unsigned char*) malloc((size_t) 960 * 544 * 4);
    if (!copy) return NULL;
    for (y = 0; y < *h; ++y) memcpy(copy + (size_t) y * *w * 4, base + (size_t) y * stride * 4, (size_t) *w * 4);
    return copy;
}
#endif

/* writes the picture on the panel to MP5_SHOTS_DIR/<name>.ppm */
static void shot_write(const char* name)
{
    char path[512], m[128];
    const unsigned char* px = NULL;
    int w = 0, h = 0;
    snprintf(path, sizeof path, "%s/%s", MP5_SHOTS_DIR, name);
    make_dir(MP5_SHOTS_DIR);
    if (!gxglue_last_frame(&px, &w, &h)) {
        px = NULL;
#ifdef __vita__
        px = front_buffer(&w, &h);
#endif
    }
    if (px && mp5_shots_write_ppm(path, px, w, h) == 0) snprintf(m, sizeof m, "shot %s %dx%d", name, w, h);
    else snprintf(m, sizeof m, "shot failed %s", name);
    melee_vita_mark(m);
}

#ifdef __vita__
/* "shot NAME" of a pad script (port/runtime/pad_script.c), only with MP5_PAD_SHOTS=1: each one stops the game while the card is written.
 * The picture is taken 6 steps later, when what the step drew has reached the panel. */
static char s_padshot[48];
static int s_padshot_in;
void host_gfx_shot_now(const char* name)
{
    static int on = -1;
    if (on < 0) { const char* v = melee_cfg_get("MP5_PAD_SHOTS"); on = v && atoi(v) > 0; }
    if (!on || !name) return;
    snprintf(s_padshot, sizeof s_padshot, "pad-%.32s.ppm", name);
    s_padshot_in = 6;
}
#endif

void mp5_shots_poll(double seconds)
{
    char name[64];
    if (s_done >= s_n || seconds < (double) s_at[s_done]) return;
    snprintf(name, sizeof name, "shot-%d.ppm", s_at[s_done]);
    ++s_done;   /* one try per shot: a failure is marked and not repeated every frame */
    shot_write(name);
}

/* MP5_PIC_CHECK=<seconds> (config.txt, test builds): every N seconds one "[pic]" line about the newest finished picture (mean colour, share of samples
 * that are not black, a 16x9 brightness signature, one hex digit per cell, rows split by '/') and a "[pic] BLACK" / "[pic] UNIFORM" / "[pic] same as
 * before" line when that is what it sees. 2304 pixels are read from the picture buffer (uncached memory), only in the frame that reports. */
#define PIC_W 16
#define PIC_H 9
void mp5_pic_report(const unsigned* px, int w, int h, int stridePx, double t, long long frame)
{
    static unsigned char prev[PIC_W * PIC_H];
    static int have_prev, same;
    unsigned char cell[PIC_W * PIC_H];
    char sig[PIC_W * PIC_H + PIC_H + 1];
    unsigned long sum[3] = { 0, 0, 0 }, lit = 0;
    int lo = 255, hi = 0, diff = 0, n = 0;
    for (int cy = 0; cy < PIC_H; ++cy) for (int cx = 0; cx < PIC_W; ++cx) {
        unsigned luma = 0;
        for (int j = 0; j < 4; ++j) for (int i = 0; i < 4; ++i) {
            const int x = (cx * 4 + i) * w / (PIC_W * 4) + w / (PIC_W * 8), y = (cy * 4 + j) * h / (PIC_H * 4) + h / (PIC_H * 8);
            const unsigned v = ((const volatile unsigned*) px)[(size_t) y * stridePx + x];   /* A8B8G8R8 */
            const unsigned r = v & 255u, g = (v >> 8) & 255u, b = (v >> 16) & 255u;
            const int l = (int) ((r * 77u + g * 150u + b * 29u) >> 8);
            sum[0] += r; sum[1] += g; sum[2] += b;
            lit += r > 8u || g > 8u || b > 8u;
            luma += (unsigned) l;
            if (l < lo) lo = l;
            if (l > hi) hi = l;
        }
        cell[cy * PIC_W + cx] = (unsigned char) (luma / 16u);
    }
    for (int cy = 0; cy < PIC_H; ++cy) {
        for (int cx = 0; cx < PIC_W; ++cx) {
            const int k = cy * PIC_W + cx, d = cell[k] > prev[k] ? cell[k] - prev[k] : prev[k] - cell[k];
            if (d > diff) diff = d;
            sig[n++] = "0123456789abcdef"[cell[k] >> 4];
        }
        sig[n++] = '/';
    }
    sig[n - 1] = 0;
    const unsigned long total = PIC_W * PIC_H * 16;
    melee_vita_log_boot("[pic] t=%.1f frame=%lld mean %lu %lu %lu lit %lu%% sig %s", t, frame, sum[0] / total, sum[1] / total, sum[2] / total,
                        lit * 100u / total, sig);
    if (lit * 200u < total) melee_vita_log_boot("[pic] BLACK: %lu of %lu samples are not black", lit, total);
    else if (hi - lo <= 6) melee_vita_log_boot("[pic] UNIFORM: brightness %d..%d over the whole picture", lo, hi);
    if (have_prev && diff <= 2) melee_vita_log_boot("[pic] same as before (%d check(s) in a row)", ++same);
    else same = 0;
    memcpy(prev, cell, sizeof prev);
    have_prev = 1;
}

#ifdef __vita__
static void pic_frame(void)
{
    static int every = -1;
    static double next;
    int w = 0, h = 0, stride = 0;
    if (every < 0) {
        const char* v = melee_cfg_get("MP5_PIC_CHECK");
        every = v ? atoi(v) : 0;
        if (every < 0) every = 0;
        if (every) melee_vita_log_boot("[pic] check every %d s", every);
    }
    if (!every || s_t0 < 0) return;
    const double t = now_s() - s_t0;
    if (t < next) return;
    next = t + every;
    const void* base = mp5_gxm_last_shown ? mp5_gxm_last_shown(&w, &h, &stride) : NULL;
    if (base && w >= PIC_W * 4 && h >= PIC_H * 4) mp5_pic_report((const unsigned*) base, w, h, stride, t, s_frame);
    else melee_vita_log_boot("[pic] t=%.1f: no finished picture yet", t);
}
#endif

void mp5_shots_frame(void)
{
    if (!s_init) {
        const char* v = melee_cfg_get("shot_at_s");
        s_init = 1;
        if (v && *v) { s_n = mp5_shots_parse(v, s_at, SHOTS_MAX); melee_vita_log_boot("[shots] shot_at_s=%s: %d shot(s) into " MP5_SHOTS_DIR, v, s_n); }
    }
    if (s_n && s_t0 >= 0) mp5_shots_poll(now_s() - s_t0);
#ifdef __vita__
    if (s_padshot_in > 0 && --s_padshot_in == 0) shot_write(s_padshot);
    pic_frame();
#endif
}
#endif
