/* SPDX-License-Identifier: GPL-3.0-or-later */
/* In-game ping display (P12b): see ping_hud.h.  Font: the port's 12x24 boot font (DejaVu Sans Mono, free licence), as stall_overlay.c. */
#include "ping_hud.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "boot_font.h"

static struct { int have; float rtt; int shown, shown_at; } S;

void mp5_ping_reset(void) { memset(&S, 0, sizeof S); }

static const char* path_word(int k)
{
    switch (k) {
        case 1: return "Direct";
        case 2: return "Internet";
        case 3: return "Relay";
        case 4: return "Nearby";
        default: return "";
    }
}

void mp5_ping_update(const Mp5PingIn* in, int enabled, Mp5PingModel* out)
{
    memset(out, 0, sizeof *out);
    out->rtt_ms = -1;
    if (!enabled) { mp5_ping_reset(); return; }
    out->visible = 1;
    out->quality = in->quality < 0 ? 0 : in->quality > 3 ? 3 : in->quality;
    if (in->rtt_ms >= 0) {
        if (!S.have) { S.have = 1; S.rtt = (float) in->rtt_ms; S.shown = in->rtt_ms; S.shown_at = in->now_ms; }
        else {
            S.rtt += ((float) in->rtt_ms - S.rtt) * 0.1f;     /* the engine refreshes the rtt a few times a second */
            if (in->now_ms - S.shown_at >= 500 || in->now_ms < S.shown_at) { S.shown = (int) (S.rtt + 0.5f); S.shown_at = in->now_ms; }
        }
    }
    if (S.have) {
        out->rtt_ms = S.shown > 999 ? 999 : S.shown;
        snprintf(out->line1, sizeof out->line1, "%d ms", out->rtt_ms);
    } else snprintf(out->line1, sizeof out->line1, "-- ms");
    {
        const char* p = path_word(in->path_kind);
        if (in->delay_frames > 0 && *p) snprintf(out->line2, sizeof out->line2, "%s  delay %d", p, in->delay_frames);
        else if (in->delay_frames > 0) snprintf(out->line2, sizeof out->line2, "delay %d", in->delay_frames);
        else snprintf(out->line2, sizeof out->line2, "%s", p);
    }
}

/* ---- drawing (same primitives as stall_overlay.c: straight-alpha source-over, k = pixels per reference pixel) ---- */
typedef struct { uint8_t* p; int w, h, stride; float k; } Cv;

static void blend(Cv* c, int x, int y, int r, int g, int b, float a)
{
    uint8_t* d;
    float da, oa;
    if (x < 0 || y < 0 || x >= c->w || y >= c->h || a <= 0.0f) return;
    if (a > 1.0f) a = 1.0f;
    d = c->p + (size_t) y * (size_t) c->stride + (size_t) x * 4;
    da = d[3] / 255.0f;
    oa = a + da * (1.0f - a);
    if (oa <= 0.0f) return;
    d[0] = (uint8_t) ((r * a + d[0] * da * (1.0f - a)) / oa + 0.5f);
    d[1] = (uint8_t) ((g * a + d[1] * da * (1.0f - a)) / oa + 0.5f);
    d[2] = (uint8_t) ((b * a + d[2] * da * (1.0f - a)) / oa + 0.5f);
    d[3] = (uint8_t) (oa * 255.0f + 0.5f);
}

static void rrect(Cv* c, float x, float y, float w, float h, float rad, int r, int g, int b, float alpha)
{
    int x0 = (int) floorf(x * c->k), y0 = (int) floorf(y * c->k), x1 = (int) ceilf((x + w) * c->k), y1 = (int) ceilf((y + h) * c->k), px, py;
    float R = rad * c->k, cx0 = x * c->k + R, cx1 = (x + w) * c->k - R, cy0 = y * c->k + R, cy1 = (y + h) * c->k - R;
    for (py = y0; py < y1; py++)
        for (px = x0; px < x1; px++) {
            float fx = px + 0.5f, fy = py + 0.5f, dx = 0, dy = 0, cov = 1.0f;
            if (fx < cx0) dx = cx0 - fx; else if (fx > cx1) dx = fx - cx1;
            if (fy < cy0) dy = cy0 - fy; else if (fy > cy1) dy = fy - cy1;
            if (dx > 0 || dy > 0) {
                float d = sqrtf(dx * dx + dy * dy) - R;
                cov = d <= -0.5f ? 1.0f : (d >= 0.5f ? 0.0f : 0.5f - d);
            }
            if (cov > 0) blend(c, px, py, r, g, b, alpha * cov);
        }
}

static void draw_char(Cv* c, float x, float y, float sc, char ch, int r, int g, int b)
{
    int idx = (unsigned char) ch - 32, px, py;
    float cw = kBootFontW * sc * c->k, chh = kBootFontH * sc * c->k, x0 = x * c->k, y0 = y * c->k;
    if (idx < 0 || idx >= 95 || ch == ' ') return;
    for (py = (int) floorf(y0); py < (int) ceilf(y0 + chh); py++)
        for (px = (int) floorf(x0); px < (int) ceilf(x0 + cw); px++) {
            int sx, sy, hit = 0;
            for (sy = 0; sy < 2; sy++)
                for (sx = 0; sx < 2; sx++) {
                    float u = (px + 0.25f + 0.5f * sx - x0) / (sc * c->k), v = (py + 0.25f + 0.5f * sy - y0) / (sc * c->k);
                    int iu = (int) floorf(u), iv = (int) floorf(v);
                    if (iu >= 0 && iu < kBootFontW && iv >= 0 && iv < kBootFontH && ((kBootFont[idx][iv] >> (kBootFontW - 1 - iu)) & 1)) hit++;
                }
            if (hit) blend(c, px, py, r, g, b, hit / 4.0f);
        }
}

static void draw_text(Cv* c, float x, float y, float sc, const char* s, int r, int g, int b)
{
    int i;
    for (i = 0; s[i]; i++) draw_char(c, x + i * kBootFontW * sc + 1.0f, y + 1.0f, sc, s[i], 0, 0, 0);   /* shadow */
    for (i = 0; s[i]; i++) draw_char(c, x + i * kBootFontW * sc, y, sc, s[i], r, g, b);
}

void mp5_ping_draw(const Mp5PingModel* m, uint8_t* rgba, int w, int h, int stride)
{
    static const int col[4][3] = { { 110, 220, 120 }, { 245, 215, 80 }, { 250, 150, 60 }, { 245, 80, 70 } };
    Cv cv;
    float s1 = 0.75f, s2 = 0.5f, w1, w2, pw, ph, px, py = 10;
    if (!m || !m->visible || !rgba || w < 64 || h < 64) return;
    cv.p = rgba; cv.w = w; cv.h = h; cv.stride = stride > 0 ? stride : w * 4; cv.k = (float) w / 960.0f;
    w1 = 18 + (float) strlen(m->line1) * kBootFontW * s1;                 /* dot + gap + text */
    w2 = m->line2[0] ? (float) strlen(m->line2) * kBootFontW * s2 : 0;
    pw = (w1 > w2 ? w1 : w2) + 20;
    ph = kBootFontH * s1 + (m->line2[0] ? kBootFontH * s2 + 4 : 0) + 12;
    px = 960 - 12 - pw;
    rrect(&cv, px, py, pw, ph, 8, 6, 12, 40, 0.62f);
    {
        int q = m->quality < 0 ? 0 : m->quality > 3 ? 3 : m->quality;
        rrect(&cv, px + 10, py + 6 + kBootFontH * s1 / 2 - 5, 10, 10, 5, col[q][0], col[q][1], col[q][2], 1.0f);
        draw_text(&cv, px + 10 + 18 - 4, py + 6, s1, m->line1, 255, 255, 255);
    }
    if (m->line2[0]) draw_text(&cv, px + 10, py + 6 + kBootFontH * s1 + 4, s2, m->line2, 205, 220, 255);
}

/* ---- engine glue ---- */
#ifdef MP5_PING_NET
#include "mp5_settings.h"
#include "mp5net.h"

int mp5_ping_poll(int now_ms, Mp5PingModel* out)
{
    Mp5PingIn in;
    Mp5netStats st;
    Mp5netConsoleInfo ci;
    int i, me = mp5net_my_slot(), worst = -1, path = 0;
    memset(&in, 0, sizeof in);
    if (!mp5s_ping_hud() || !mp5net_lockstep()) { mp5_ping_update(&in, 0, out); return 0; }
    mp5net_stats(&st);
    for (i = 0; i < MP5NET_MAX_CONSOLES; i++) {
        if (i == me || !mp5net_console_info(i, &ci) || !ci.present || ci.dropped) continue;
        if (ci.rtt_ms > worst) { worst = ci.rtt_ms; path = ci.path_kind; }
    }
    in.rtt_ms = worst >= 0 ? worst : (st.rtt_ms >= 0 ? st.rtt_ms : -1);
    in.jitter_ms = st.jitter_ms; in.loss_permille = st.loss_permille; in.quality = st.quality;
    in.path_kind = path; in.delay_frames = st.delay_frames; in.now_ms = now_ms;
    mp5_ping_update(&in, 1, out);
    return out->visible;
}
#endif
