/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Stall banner + Leave (M2-3): see stall_overlay.h.  The Leave rule, timings and wording follow Melee HD's on_stall_cb (hdnet_game.c, audit B11):
 * the pad is polled inside the wait; presses are edges against the state at 500 ms (a button held from play does not leave at once); holding B or
 * Start for 1 s also leaves; Leave is offered from 3 s.  The font is the port's 12x24 boot font (DejaVu Sans Mono, free licence); the prompt glyph
 * is the Vita glyph sheet of the V2b prompts (glyphs_data.inc, the same pictures the game's windows show). */
#include "stall_overlay.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "boot_font.h"
#include "controls_layout.h"

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-const-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif
#include "glyphs_data.inc"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

/* ---- state and model ------------------------------------------------------------------------------------------------------ */
static struct {
    int active;          /* a wait is being tracked */
    unsigned prev_btn;   /* buttons at the last tick (edge detection) */
    int last_ms;         /* stalled_ms of the last tick */
    int hold_ms;
    int leave_vs;
    int toast_left;
    char toast_text[96];
    int toast_clock;     /* last now_ms given to mp5_stall_toast_tick */
} S = { 0, 0, 0, 0, VS_CIRCLE, 0, "", -1 };
static struct { int active; unsigned prev; int accept_vs; } R = { 0, 0, VS_CROSS };

void mp5_stall_reset(void)
{
    int vs = S.leave_vs;
    memset(&S, 0, sizeof S);
    S.leave_vs = vs ? vs : VS_CIRCLE;
    S.toast_clock = -1;
}

void mp5_stall_set_leave_glyph(int vs) { S.leave_vs = vs > 0 ? vs : VS_CIRCLE; }
void mp5_stall_set_accept_glyph(int vs) { R.accept_vs = vs > 0 ? vs : VS_CROSS; }

void mp5_stall_end(void)
{
    S.active = 0; S.prev_btn = 0; S.last_ms = 0; S.hold_ms = 0;
}

static void clean_name(char* dst, int cap, const char* name)
{
    int n = 0;
    if (!name || !*name) name = "a player";
    for (; *name && n < cap - 1; name++) {
        unsigned char c = (unsigned char) *name;
        dst[n++] = (c >= 32 && c < 127) ? (char) c : '?';
    }
    dst[n] = 0;
}

void mp5_stall_toast(const char* name, int now_ms, int toast_ms)
{
    char nm[24];
    clean_name(nm, sizeof nm, name);
    snprintf(S.toast_text, sizeof S.toast_text, "%s left. A computer player takes over.", nm);
    S.toast_left = toast_ms > 0 ? toast_ms : 4000;
    S.toast_clock = now_ms;
}

void mp5_stall_toast_back(const char* name, int now_ms, int toast_ms)
{
    char nm[24];
    clean_name(nm, sizeof nm, name);
    if (!name || !*name) snprintf(nm, sizeof nm, "A player");
    snprintf(S.toast_text, sizeof S.toast_text, "%s is back.", nm);
    S.toast_left = toast_ms > 0 ? toast_ms : 4000;
    S.toast_clock = now_ms;
}

/* a notice with its own wording ("KIRA is the host now.", "Back in sync."): the same small toast as "left" */
void mp5_stall_toast_text(const char* text, int now_ms, int toast_ms)
{
    snprintf(S.toast_text, sizeof S.toast_text, "%s", text ? text : "");
    S.toast_left = toast_ms > 0 ? toast_ms : 4000;
    S.toast_clock = now_ms;
}

/* the banner with its own wording and no Leave prompt (a resync wait: "Getting back in sync") */
void mp5_stall_message(const char* title, const char* sub, int stalled_ms, Mp5StallModel* out)
{
    memset(out, 0, sizeof *out);
    out->drop_left_ms = out->drop_total_ms = -1;
    out->leave_vs = S.leave_vs ? S.leave_vs : VS_CIRCLE;
    out->stalled_ms = stalled_ms > 0 ? (unsigned) stalled_ms : 0;
    out->visible = 1;
    out->stage = 1;
    snprintf(out->title, sizeof out->title, "%s", title ? title : "");
    snprintf(out->sub, sizeof out->sub, "%s", sub ? sub : "");
}

static void toast_fill(Mp5StallModel* o)
{
    o->toast = S.toast_left > 0;
    if (o->toast) snprintf(o->toast_text, sizeof o->toast_text, "%s", S.toast_text);
    else o->toast_text[0] = 0;
}

void mp5_stall_toast_tick(int now_ms, Mp5StallModel* out)
{
    if (S.toast_clock >= 0 && now_ms > S.toast_clock) {
        S.toast_left -= now_ms - S.toast_clock;
        if (S.toast_left < 0) S.toast_left = 0;
    }
    S.toast_clock = now_ms;
    memset(out, 0, sizeof *out);
    out->drop_left_ms = out->drop_total_ms = -1;
    out->leave_vs = S.leave_vs;
    toast_fill(out);
}

void mp5_stall_rejoin_reset(void) { R.active = 0; R.prev = 0; }

int mp5_stall_rejoin_update(int waiting, int shown_ms, unsigned buttons, Mp5StallModel* out)
{
    unsigned pressed;
    int ret = 0;
    memset(out, 0, sizeof *out);
    out->drop_left_ms = out->drop_total_ms = -1;
    out->leave_vs = S.leave_vs ? S.leave_vs : VS_CIRCLE;
    out->accept_vs = R.accept_vs ? R.accept_vs : VS_CROSS;
    out->stalled_ms = shown_ms > 0 ? (unsigned) shown_ms : 0;
    out->visible = 1;
    if (!R.active) { R.active = 1; R.prev = buttons; }
    pressed = buttons & ~R.prev;
    R.prev = buttons;
    if (waiting) {
        out->stage = 1;
        snprintf(out->title, sizeof out->title, "Rejoining the party");
        snprintf(out->sub, sizeof out->sub, "You join at the start of the next turn.");
        out->leave_offered = 1;
    } else {
        out->stage = 2;
        out->offer = 1;
        snprintf(out->title, sizeof out->title, "Connection lost");
        snprintf(out->sub, sizeof out->sub, "A computer player is playing for you.");
        if (pressed & MP5_STALL_PAD_A) ret = 1;
    }
    if (pressed & (MP5_STALL_PAD_B | MP5_STALL_PAD_START)) ret = 2;
    toast_fill(out);
    return ret;
}

int mp5_stall_update(const Mp5StallIn* in, Mp5StallModel* out)
{
    int leave = 0, dt;
    const int ms = in->stalled_ms;
    char nm[24];
    memset(out, 0, sizeof *out);
    out->drop_left_ms = out->drop_total_ms = -1;
    out->leave_vs = S.leave_vs ? S.leave_vs : VS_CIRCLE;
    out->stalled_ms = ms > 0 ? (unsigned) ms : 0;

    if (!S.active || ms < S.last_ms) {  /* a new wait (the counter went back) */
        S.active = 1; S.hold_ms = 0; S.prev_btn = in->buttons; S.last_ms = ms;
    }
    dt = ms - S.last_ms;
    if (dt < 0) dt = 0;
    if (dt > 100) dt = 100;             /* a long frame (a load) must not count as a long hold */
    S.last_ms = ms;
    if (S.toast_left > 0) { S.toast_left -= dt; if (S.toast_left < 0) S.toast_left = 0; }
    toast_fill(out);

    if (ms < MP5_STALL_SHOW_MS) {       /* before the banner: remember what is held so a button held from play is not a press */
        S.prev_btn = in->buttons;
        S.hold_ms = 0;
        return 0;
    }
    clean_name(nm, sizeof nm, in->name);
    out->visible = 1;
    if (in->reconnecting && ms >= MP5_STALL_LOST_MS) {
        int total = in->drop_ms > 0 ? in->drop_ms : 20000;
        int silent = in->silent_ms >= 0 ? in->silent_ms : ms;
        int left = total - silent;
        if (left < 0) left = 0;
        out->stage = 2;
        out->drop_total_ms = total;
        out->drop_left_ms = left;
        snprintf(out->title, sizeof out->title, "%s's connection was lost.", nm);
        snprintf(out->sub, sizeof out->sub, "Waiting %d s", (left + 999) / 1000);
    } else {
        out->stage = 1;
        snprintf(out->title, sizeof out->title, "Waiting for %s...", nm);
        snprintf(out->sub, sizeof out->sub, "The game goes on when everyone is ready.");
    }
    if (ms >= MP5_STALL_LEAVE_MS) {
        unsigned pressed = in->buttons & ~S.prev_btn;
        unsigned held = in->buttons & (MP5_STALL_PAD_B | MP5_STALL_PAD_START);
        out->leave_offered = 1;
        if (pressed & (MP5_STALL_PAD_B | MP5_STALL_PAD_START)) leave = 1;
        else if (held) { S.hold_ms += dt; if (S.hold_ms >= MP5_STALL_HOLD_MS) leave = 1; }
        else S.hold_ms = 0;
        out->hold_ms = S.hold_ms > MP5_STALL_HOLD_MS ? MP5_STALL_HOLD_MS : S.hold_ms;
    }
    S.prev_btn = in->buttons;
    return leave;
}

/* ---- drawing ---------------------------------------------------------------------------------------------------------------- */
typedef struct { uint8_t* p; int w, h, stride; float k; } Cv;   /* k = pixels per reference pixel (960 wide) */

static void blend(Cv* c, int x, int y, int r, int g, int b, float a)   /* straight-alpha source-over onto straight-alpha RGBA */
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

/* rounded rectangle in reference units, anti-aliased edge */
static void rrect(Cv* c, float x, float y, float w, float h, float rad, int r, int g, int b, float alpha)
{
    int x0 = (int) floorf(x * c->k), y0 = (int) floorf(y * c->k), x1 = (int) ceilf((x + w) * c->k), y1 = (int) ceilf((y + h) * c->k);
    float R = rad * c->k, cx0 = x * c->k + R, cx1 = (x + w) * c->k - R, cy0 = y * c->k + R, cy1 = (y + h) * c->k - R;
    int px, py;
    for (py = y0; py < y1; py++)
        for (px = x0; px < x1; px++) {
            float fx = px + 0.5f, fy = py + 0.5f, dx = 0, dy = 0, cov = 1.0f;
            if (fx < cx0) dx = cx0 - fx; else if (fx > cx1) dx = fx - cx1;
            if (fy < cy0) dy = cy0 - fy; else if (fy > cy1) dy = fy - cy1;
            if (dx > 0 || dy > 0) {
                float d = sqrtf(dx * dx + dy * dy) - R;
                cov = d <= -0.5f ? 1.0f : (d >= 0.5f ? 0.0f : 0.5f - d);
            }
            /* outside the exact box (ceil/floor slack) */
            if (fx < x * c->k || fx > (x + w) * c->k || fy < y * c->k || fy > (y + h) * c->k) {
                float ex = fx < x * c->k ? x * c->k - fx : (fx > (x + w) * c->k ? fx - (x + w) * c->k : 0);
                float ey = fy < y * c->k ? y * c->k - fy : (fy > (y + h) * c->k ? fy - (y + h) * c->k : 0);
                float e = ex > ey ? ex : ey;
                cov *= e >= 0.5f ? 0.0f : 1.0f - e;
            }
            if (cov > 0) blend(c, px, py, r, g, b, alpha * cov);
        }
}

static void rect(Cv* c, float x, float y, float w, float h, int r, int g, int b, float a)
{
    int x0 = (int) lroundf(x * c->k), y0 = (int) lroundf(y * c->k), x1 = (int) lroundf((x + w) * c->k), y1 = (int) lroundf((y + h) * c->k), px, py;
    for (py = y0; py < y1; py++)
        for (px = x0; px < x1; px++) blend(c, px, py, r, g, b, a);
}

static int text_units(const char* s) { return (int) strlen(s) * kBootFontW; }

/* One glyph cell of the boot font at scale sc (reference units per font pixel), top-left (x, y), 2x2 supersampled coverage. */
static void draw_char(Cv* c, float x, float y, float sc, char ch, int r, int g, int b, float alpha)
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
            if (hit) blend(c, px, py, r, g, b, alpha * hit / 4.0f);
        }
}

static void draw_text(Cv* c, float x, float y, float sc, const char* s, int r, int g, int b, float alpha, int shadow)
{
    int i;
    if (shadow) for (i = 0; s[i]; i++) draw_char(c, x + i * kBootFontW * sc + 1.5f * sc, y + 1.5f * sc, sc, s[i], 0, 0, 0, alpha * 0.6f);
    for (i = 0; s[i]; i++) draw_char(c, x + i * kBootFontW * sc, y, sc, s[i], r, g, b, alpha);
}

static float fit_scale(const char* s, float max_w, float want)
{
    float w = text_units(s) * want;
    return w > max_w ? want * max_w / w : want;
}

/* RGB5A3 big-endian palette entry -> 8-bit RGBA */
static void pal_rgba(const unsigned char* pal, int i, int* r, int* g, int* b, int* a)
{
    unsigned v = (unsigned) (pal[2 * i] << 8 | pal[2 * i + 1]);
    if (v & 0x8000) { *r = ((v >> 10) & 31) * 255 / 31; *g = ((v >> 5) & 31) * 255 / 31; *b = (v & 31) * 255 / 31; *a = 255; }
    else { *a = ((v >> 12) & 7) * 255 / 7; *r = ((v >> 8) & 15) * 17; *g = ((v >> 4) & 15) * 17; *b = (v & 15) * 17; }
}

/* The Vita glyph (C8, 8x4 GameCube tiles) with its box at (x, y) in reference units, scaled by sc.  Returns its width in reference units. */
static float draw_glyph(Cv* c, float x, float y, float sc, int vs)
{
    const MP5GlyphData* g = NULL;
    unsigned i;
    int px, py, tilesX;
    for (i = 0; i < sizeof kGlyphData / sizeof kGlyphData[0]; i++) if (kGlyphData[i].vs == vs) g = &kGlyphData[i];
    if (!g) return 0;
    tilesX = g->w / 8;
    for (py = (int) floorf(y * c->k); py < (int) ceilf((y + 24 * sc) * c->k); py++)
        for (px = (int) floorf(x * c->k); px < (int) ceilf((x + g->w * sc) * c->k); px++) {
            float u = (px + 0.5f - x * c->k) / (sc * c->k), v = (py + 0.5f - y * c->k) / (sc * c->k);
            int iu = (int) floorf(u), iv = (int) floorf(v), tx, ty, off, idx, r, gg, b, a;
            if (iu < 0 || iu >= g->w || iv < 0 || iv >= 24) continue;
            tx = iu / 8; ty = iv / 4;
            off = (ty * tilesX + tx) * 32 + (iv % 4) * 8 + (iu % 8);
            if (off >= g->img_size) continue;
            idx = g->img[off];
            if (idx >= g->pal_n) continue;
            pal_rgba(g->pal, idx, &r, &gg, &b, &a);
            if (a) blend(c, px, py, r, gg, b, a / 255.0f);
        }
    return g->w * sc;
}

static void draw_toast(Cv* c, const Mp5StallModel* m)
{
    float sc = fit_scale(m->toast_text, 800, 1.0f), tw = text_units(m->toast_text) * sc, pw = tw + 40;
    float x = (960 - pw) / 2, y = 24;
    rrect(c, x - 2, y - 2, pw + 4, 24 * sc + 28, 18, 255, 255, 255, 0.85f);
    rrect(c, x, y, pw, 24 * sc + 24, 16, 20, 36, 110, 0.93f);
    draw_text(c, x + 20, y + 12, sc, m->toast_text, 255, 255, 255, 1.0f, 1);
}

void mp5_stall_draw(const Mp5StallModel* m, uint8_t* rgba, int w, int h, int stride)
{
    Cv cv;
    float sc, px, py, pw = 740, ph = 216, y;
    if (!m || !rgba || w < 64 || h < 64) return;
    cv.p = rgba; cv.w = w; cv.h = h; cv.stride = stride > 0 ? stride : w * 4; cv.k = (float) w / 960.0f;
    if (m->toast && !m->visible) { draw_toast(&cv, m); return; }
    if (!m->visible) return;
    /* the last frame, dimmed */
    rect(&cv, 0, 0, 960, 960.0f * h / w, 0, 0, 20, 0.52f);
    px = (960 - pw) / 2;
    py = (544 - ph) / 2 + 8;
    /* panel in the game's window colours: deep blue body, light rim, soft shadow */
    rrect(&cv, px - 6, py - 2, pw + 12, ph + 14, 26, 0, 0, 0, 0.35f);
    rrect(&cv, px - 3, py - 3, pw + 6, ph + 6, 24, 214, 226, 255, 1.0f);
    rrect(&cv, px, py, pw, ph, 21, 22, 44, 132, 1.0f);
    rrect(&cv, px + 6, py + 6, pw - 12, ph * 0.46f, 16, 54, 86, 180, 0.55f);    /* glossy upper half */
    /* title */
    sc = fit_scale(m->title, pw - 56, 1.5f);
    draw_text(&cv, px + (pw - text_units(m->title) * sc) / 2, py + 26, sc, m->title, m->stage == 2 ? 255 : 255, m->stage == 2 ? 214 : 255, m->stage == 2 ? 96 : 255, 1.0f, 1);
    /* sub line */
    sc = fit_scale(m->sub, pw - 56, 1.0f);
    y = py + 26 + 36 + 14;
    draw_text(&cv, px + (pw - text_units(m->sub) * sc) / 2, y, sc, m->sub, 235, 240, 255, 1.0f, 1);
    /* countdown bar (stage 2) */
    y += 24 + 14;
    if (m->stage == 2 && m->drop_total_ms > 0) {
        float bw = pw - 120, f = (float) m->drop_left_ms / (float) m->drop_total_ms;
        if (f < 0) f = 0;
        if (f > 1) f = 1;
        rrect(&cv, px + 60, y, bw, 12, 6, 8, 14, 60, 1.0f);
        if (f > 0.01f) rrect(&cv, px + 60 + 1.5f, y + 1.5f, (bw - 3) * f, 9, 4.5f, f > 0.3f ? 120 : 255, f > 0.3f ? 220 : 120, f > 0.3f ? 120 : 80, 1.0f);
    } else if (!m->offer) {   /* stage 1: three dots that walk */
        int i, on = (int) ((m->stalled_ms / 300u) % 3u);
        for (i = 0; i < 3; i++) rrect(&cv, px + pw / 2 - 30 + i * 24, y, 12, 12, 6, 255, 255, 255, i == on ? 1.0f : 0.35f);
    }
    /* the rejoin offer: two prompts side by side */
    if (m->offer) {
        static const char* const words[2] = { "Rejoin the party", "Leave" };
        int vsv[2], k;
        float gs = 1.5f, gw[2] = { 0, 0 }, tw[2], total = 0, x, ly = py + ph - 24 - 36;
        unsigned i;
        vsv[0] = m->accept_vs ? m->accept_vs : VS_CROSS; vsv[1] = m->leave_vs ? m->leave_vs : VS_CIRCLE;
        for (k = 0; k < 2; k++) {
            for (i = 0; i < sizeof kGlyphData / sizeof kGlyphData[0]; i++) if (kGlyphData[i].vs == vsv[k]) gw[k] = kGlyphData[i].w * gs;
            tw[k] = text_units(words[k]) * 1.5f;
            total += gw[k] + 14 + tw[k];
        }
        total += 60;
        x = px + (pw - total) / 2;
        for (k = 0; k < 2; k++) {
            float w = gw[k] + 14 + tw[k];
            rrect(&cv, x - 18, ly - 8, w + 36, 52, 26, k == 0 ? 20 : 8, k == 0 ? 90 : 14, k == 0 ? 60 : 60, k == 0 ? 0.9f : 0.55f);
            draw_glyph(&cv, x, ly, gs, vsv[k]);
            draw_text(&cv, x + gw[k] + 14, ly + 0, 1.5f, words[k], 255, 255, 255, 1.0f, 1);
            x += w + 60;
        }
    }
    /* Leave prompt */
    if (m->leave_offered) {
        const char* word = "Leave";
        float gs = 1.5f, gw = 0, tw = text_units(word) * 1.5f, total, x, ly = py + ph - 24 - 36;
        unsigned i;
        for (i = 0; i < sizeof kGlyphData / sizeof kGlyphData[0]; i++) if (kGlyphData[i].vs == m->leave_vs) gw = kGlyphData[i].w * gs;
        total = gw + 14 + tw;
        x = px + (pw - total) / 2;
        if (m->hold_ms > 0) {   /* hold progress: a pill filling behind the prompt */
            float f = (float) m->hold_ms / MP5_STALL_HOLD_MS;
            rrect(&cv, x - 18, ly - 8, total + 36, 52, 26, 8, 14, 60, 0.9f);
            rrect(&cv, x - 18, ly - 8, (total + 36) * (f > 1 ? 1 : f), 52, 26, 230, 150, 60, 0.95f);
        } else {
            rrect(&cv, x - 18, ly - 8, total + 36, 52, 26, 8, 14, 60, 0.55f);
        }
        draw_glyph(&cv, x, ly, gs, m->leave_vs);
        draw_text(&cv, x + gw + 14, ly + 0, 1.5f, word, 255, 255, 255, 1.0f, 1);
    }
    if (m->toast) draw_toast(&cv, m);
}

/* ---- engine glue ---------------------------------------------------------------------------------------------------------------- */
#ifdef MP5_STALL_NET
#include "mp5net.h"

static unsigned (*s_pad)(void);
static void (*s_present)(const Mp5StallModel*);
static int s_last_stall_ms = -1;

void mp5_stall_set_pad_source(unsigned (*fn)(void)) { s_pad = fn; }
void mp5_stall_set_present(void (*fn)(const Mp5StallModel*)) { s_present = fn; }

void mp5_stall_on_stall(int stalled_ms, void* ud)
{
    Mp5StallIn in;
    Mp5StallModel m;
    Mp5netConsoleInfo ci;
    int i, found = -1, me = mp5net_my_slot();
    (void) ud;
    if (stalled_ms < s_last_stall_ms) mp5_stall_reset();
    s_last_stall_ms = stalled_ms;
    memset(&in, 0, sizeof in);
    in.stalled_ms = stalled_ms;
    in.reconnecting = mp5net_state() == MP5NET_RECONNECTING;
    in.silent_ms = -1;                   /* open item: the engine does not expose the peer's last-packet age; stalled_ms stands in */
    {
        Mp5netStats st;
        mp5net_stats(&st);
        in.drop_ms = 20000;
        (void) st;
    }
    for (i = 0; i < MP5NET_MAX_CONSOLES; i++) {
        if (i == me || !mp5net_console_info(i, &ci)) continue;
        if (ci.present && !ci.dropped && !ci.leaving && !ci.connected) { found = i; break; }
        if (found < 0 && ci.present && !ci.dropped && !ci.leaving) found = i;   /* talking but slow: the first other console */
    }
    in.name = (found >= 0 && mp5net_console_info(found, &ci)) ? ci.name : NULL;
    in.buttons = s_pad ? s_pad() : 0;
    if (mp5_stall_update(&in, &m)) {
        mp5net_leave();
        mp5_stall_end();
        return;
    }
    if (s_present && (m.visible || m.toast)) s_present(&m);
}

void mp5_stall_on_event(int event, int arg)
{
    if (event == MP5NET_EV_PEER_DROPPED) {
        Mp5netConsoleInfo ci;
        if (mp5net_console_info(arg, &ci)) mp5_stall_toast(ci.name, 0, 4000);
        mp5_stall_end();
    } else if (event == MP5NET_EV_STATE) {
        if (arg == MP5NET_RUNNING || arg == MP5NET_ENDED) mp5_stall_end();
        s_last_stall_ms = -1;
    } else if (event == MP5NET_EV_RECONNECTED) {
        mp5_stall_end();
    }
}
#endif
