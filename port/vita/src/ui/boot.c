/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Mario Party 5 (Vita port) boot / loading / error screens, portable part: see boot.h.  Adapted from Melee HD's bootui.c. */
#include "boot.h"
#include "boot_font.h"
#include "strings.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __vita__
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
extern int mp5_ui_art_source(void) __attribute__((weak));
#endif

/* No shared UI vocabulary in this port yet: the device and save-data words are the plain ones (kept as a hook, like Melee HD). */
enum { UI_TERM_DEVICE = 0, UI_TERM_SAVE_DATA = 1, UI_TERM_SAVE_DATA_CAP = 2 };

#define W BOOTUI_W
#define H BOOTUI_H

#define RGBA(r, g, b, a) ((uint32_t) (r) | ((uint32_t) (g) << 8) | ((uint32_t) (b) << 16) | ((uint32_t) (a) << 24))

/* ---------------------------------------------------------------- progress model */
/* stage -> [base, cap, tau]: the bar is anchored where the stage starts, creeps to its cap, and an honest fraction (files read, shaders compiled)
 * lifts the target inside the stage.  The numbers are shares of a typical start; a stage that is skipped (a pack is there: no shader stage) is jumped over. */
static const float k_stage[BUI_STAGE_COUNT][3] = {
    { 0.00f, 0.04f, 0.6f },   /* START    */
    { 0.04f, 0.12f, 1.0f },   /* DISC     */
    { 0.12f, 0.30f, 2.5f },   /* GRAPHICS */
    { 0.30f, 0.80f, 30.0f },  /* SHADERS  */
    { 0.80f, 0.90f, 3.0f },   /* GAME     */
    { 0.90f, 0.99f, 6.0f },   /* FILES    */
    { 0.99f, 1.00f, 0.3f },   /* READY    */
};

static float target_at(const BootUiProgress* p, double now)
{
    const double dt = now > p->anchor_s ? now - p->anchor_s : 0.0;
    return p->base + (p->cap - p->base) * (float) (1.0 - exp(-dt / (p->tau > 0.01f ? p->tau : 0.01f)));
}

void bootui_progress_init(BootUiProgress* p, double now_s)
{
    memset(p, 0, sizeof *p);
    p->base = k_stage[0][0]; p->cap = k_stage[0][1]; p->tau = k_stage[0][2];
    p->anchor_s = p->shown_s = now_s;
}

void bootui_progress_stage(BootUiProgress* p, double now_s, int stage)
{
    float reached;
    if (stage < 0 || stage >= BUI_STAGE_COUNT || stage < p->stage || p->finished) return;
    reached = target_at(p, now_s);
    p->stage = stage;
    p->base = k_stage[stage][0] > reached ? k_stage[stage][0] : reached;   /* never backwards: an earlier stage that crept further wins */
    p->cap = k_stage[stage][1] > p->base ? k_stage[stage][1] : p->base;
    p->tau = k_stage[stage][2];
    p->anchor_s = now_s;
}

void bootui_progress_fraction(BootUiProgress* p, double now_s, float f)
{
    float want, reached;
    if (p->finished) return;
    if (f < 0.f) f = 0.f;
    if (f > 1.f) f = 1.f;
    want = k_stage[p->stage][0] + (k_stage[p->stage][1] - k_stage[p->stage][0]) * f;
    reached = target_at(p, now_s);
    if (want <= reached) return;
    p->base = want;
    p->cap = k_stage[p->stage][1] > want ? k_stage[p->stage][1] : want;
    p->anchor_s = now_s;
}

void bootui_progress_finish(BootUiProgress* p, double now_s)
{
    if (p->finished) return;
    p->base = bootui_progress_value(p, now_s);
    p->cap = 1.f; p->tau = 0.12f; p->anchor_s = now_s; p->finished = 1;
}

float bootui_progress_value(BootUiProgress* p, double now_s)
{
    const float t = target_at(p, now_s);
    const double dt = now_s - p->shown_s;
    if (dt > 0.0) {
        const float k = 1.f - (float) exp(-dt / 0.15);      /* the bar follows its target with a short ease: no jumps */
        if (t > p->shown) p->shown += (t - p->shown) * k;
        p->shown_s = now_s;
    }
    if (p->finished && p->shown > 0.995f) p->shown = 1.f;
    if (p->shown > 1.f) p->shown = 1.f;
    return p->shown;
}

const char* bootui_stage_label(int stage)
{
    switch (stage) {
        case BUI_STAGE_START: return mp5_str(MP5_STR_STAGE_START);
        case BUI_STAGE_DISC: return mp5_str(MP5_STR_STAGE_DISC);
        case BUI_STAGE_GRAPHICS: return mp5_str(MP5_STR_STAGE_GRAPHICS);
        case BUI_STAGE_SHADERS: return mp5_str(MP5_STR_STAGE_SHADERS);
        case BUI_STAGE_GAME: return mp5_str(MP5_STR_STAGE_GAME);
        case BUI_STAGE_FILES: return mp5_str(MP5_STR_STAGE_FILES);
        default: return mp5_str(MP5_STR_STAGE_DEFAULT);
    }
}

/* ---------------------------------------------------------------- pixels */
static uint32_t* s_bg;                 /* the loading screen's still picture, built once */
static uint32_t* s_logo;               /* the banner, 96x32 RGBA (0xAABBGGRR), or NULL */
static int s_bg_dirty = 1;
static int s_has_title_splash;         /* 1 when s_bg was loaded from full-res title.rgba */
static uint8_t* s_back;                /* 480x272 RGB copy of the title-art backdrop, or NULL */
static int s_back_w, s_back_h;
static uint16_t s_back_dim[BOOTUI_H];  /* per-row brightness 0..256 */

int bootui_has_backdrop(void) { return s_back != NULL; }

int bootui_set_backdrop(const uint8_t* rgba, int w, int h, unsigned (*dim)(unsigned row))
{
    int i;
    uint8_t* b;
    if (!rgba || w < 8 || h < 8 || w > 1920 || h > 1088) return 0;
    b = (uint8_t*) malloc((size_t) w * h * 3u);
    if (!b) return 0;
    for (i = 0; i < w * h; ++i) { b[i * 3] = rgba[i * 4]; b[i * 3 + 1] = rgba[i * 4 + 1]; b[i * 3 + 2] = rgba[i * 4 + 2]; }
    for (i = 0; i < BOOTUI_H; ++i) { const unsigned d = dim ? dim((unsigned) i) : 160u; s_back_dim[i] = (uint16_t) (d > 256u ? 256u : d); }
    free(s_back);
    s_back = b; s_back_w = w; s_back_h = h;
    s_bg_dirty = 1;
    return 1;
}

static inline float clampf(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

static inline void blend(uint32_t* px, int x, int y, uint32_t c, int a)   /* c: RGB bytes, a: 0..255 */
{
    uint32_t d, r, g, b;
    if ((unsigned) x >= (unsigned) W || (unsigned) y >= (unsigned) H || a <= 0) return;
    if (a > 255) a = 255;
    d = px[y * W + x];
    r = ((c & 255u) * (uint32_t) a + (d & 255u) * (uint32_t) (255 - a)) / 255u;
    g = (((c >> 8) & 255u) * (uint32_t) a + ((d >> 8) & 255u) * (uint32_t) (255 - a)) / 255u;
    b = (((c >> 16) & 255u) * (uint32_t) a + ((d >> 16) & 255u) * (uint32_t) (255 - a)) / 255u;
    px[y * W + x] = RGBA(r, g, b, 255u);
}

static void fill_rect(uint32_t* px, int x0, int y0, int x1, int y1, uint32_t c, int a)
{
    int x, y;
    for (y = y0 < 0 ? 0 : y0; y < y1 && y < H; ++y)
        for (x = x0 < 0 ? 0 : x0; x < x1 && x < W; ++x) blend(px, x, y, c, a);
}

static void fill_round_card(uint32_t* px, int x0, int y0, int x1, int y1, float r, uint32_t fill_c, int fill_a, uint32_t border_c, int border_a)
{
    const float cx = ((float) x0 + (float) x1) * .5f;
    const float cy = ((float) y0 + (float) y1) * .5f;
    const float hx = (float) (x1 - x0) * .5f - r;
    const float hy = (float) (y1 - y0) * .5f - r;
    int x, y;
    for (y = y0 - 1; y <= y1; ++y)
        for (x = x0 - 1; x <= x1; ++x) {
            const float dx = fmaxf(fabsf((float) x + .5f - cx) - hx, 0.f);
            const float dy = fmaxf(fabsf((float) y + .5f - cy) - hy, 0.f);
            const float d = sqrtf(dx * dx + dy * dy) - r;
            const float cov = clampf(.5f - d, 0.f, 1.f);
            const float edge = clampf(.5f - fabsf(d + .5f), 0.f, 1.f);
            if (cov > 0.f) blend(px, x, y, fill_c, (int) (cov * (float) fill_a));
            if (edge > 0.f) blend(px, x, y, border_c, (int) (edge * (float) border_a));
        }
}

static void fill_circle(uint32_t* px, float cx, float cy, float r, uint32_t c, int a)
{
    int x, y;
    for (y = (int) (cy - r - 1.f); y <= (int) (cy + r + 1.f); ++y)
        for (x = (int) (cx - r - 1.f); x <= (int) (cx + r + 1.f); ++x) {
            const float d = sqrtf(((float) x + .5f - cx) * ((float) x + .5f - cx) + ((float) y + .5f - cy) * ((float) y + .5f - cy)) - r;
            const float cov = clampf(.5f - d, 0.f, 1.f);
            if (cov > 0.f) blend(px, x, y, c, (int) (cov * (float) a));
        }
}

static void ring(uint32_t* px, float cx, float cy, float r, float w, uint32_t c, int a)
{
    int x, y;
    for (y = (int) (cy - r - w - 1.f); y <= (int) (cy + r + w + 1.f); ++y)
        for (x = (int) (cx - r - w - 1.f); x <= (int) (cx + r + w + 1.f); ++x) {
            const float d = fabsf(sqrtf(((float) x + .5f - cx) * ((float) x + .5f - cx) + ((float) y + .5f - cy) * ((float) y + .5f - cy)) - r) - w * .5f;
            const float cov = clampf(.5f - d, 0.f, 1.f);
            if (cov > 0.f) blend(px, x, y, c, (int) (cov * (float) a));
        }
}

static void line(uint32_t* px, float x0, float y0, float x1, float y1, float w, uint32_t c, int a)
{
    const float dx = x1 - x0, dy = y1 - y0, len2 = dx * dx + dy * dy;
    int x, y;
    for (y = (int) (fminf(y0, y1) - w - 1.f); y <= (int) (fmaxf(y0, y1) + w + 1.f); ++y)
        for (x = (int) (fminf(x0, x1) - w - 1.f); x <= (int) (fmaxf(x0, x1) + w + 1.f); ++x) {
            const float px_ = (float) x + .5f - x0, py_ = (float) y + .5f - y0;
            const float t = len2 > 0.f ? clampf((px_ * dx + py_ * dy) / len2, 0.f, 1.f) : 0.f;
            const float ex = px_ - t * dx, ey = py_ - t * dy;
            const float d = sqrtf(ex * ex + ey * ey) - w * .5f;
            const float cov = clampf(.5f - d, 0.f, 1.f);
            if (cov > 0.f) blend(px, x, y, c, (int) (cov * (float) a));
        }
}

/* ---- text: the 12x24 monospace font of the port screens (DejaVu Sans Mono, see bootui_font.h) */
static int text_w(const char* s) { return (int) strlen(s) * kBootFontW; }

static void text(uint32_t* px, int x, int y, const char* s, uint32_t c, int a, int bold)
{
    for (; *s; ++s, x += kBootFontW) {
        const unsigned ch = (unsigned char) *s;
        int row, col;
        if (ch < 32 || ch > 126) continue;
        for (row = 0; row < kBootFontH; ++row) {
            const uint16_t bits = kBootFont[ch - 32][row];
            if (!bits) continue;
            for (col = 0; col < kBootFontW; ++col)
                if (bits & (1u << (kBootFontW - 1 - col))) {
                    blend(px, x + col, y + row, c, a);
                    if (bold) blend(px, x + col + 1, y + row, c, a);
                }
        }
    }
}

static void text_center(uint32_t* px, int cx, int y, const char* s, uint32_t c, int a, int bold)
{
    text(px, cx - text_w(s) / 2, y, s, c, a, bold);
}

static void text_scaled(uint32_t* px, int x, int y, const char* s, int sc, uint32_t c, int a)   /* nearest, for the plain-text title */
{
    for (; *s; ++s, x += kBootFontW * sc) {
        const unsigned ch = (unsigned char) *s;
        int row, col, i, j;
        if (ch < 32 || ch > 126) continue;
        for (row = 0; row < kBootFontH; ++row) {
            const uint16_t bits = kBootFont[ch - 32][row];
            for (col = 0; col < kBootFontW; ++col)
                if (bits & (1u << (kBootFontW - 1 - col)))
                    for (j = 0; j < sc; ++j)
                        for (i = 0; i < sc; ++i) blend(px, x + col * sc + i, y + row * sc + j, c, a);
        }
    }
}

/* ---- the banner */
int bootui_has_banner(void) { return s_logo != NULL; }

int bootui_set_banner(const uint8_t* f, uint32_t size)
{
    int tx, ty, i;
    uint32_t* img;
    if (!f || size < 0x20 + 96 * 32 * 2 || (memcmp(f, "BNR1", 4) != 0 && memcmp(f, "BNR2", 4) != 0)) return 0;
    img = (uint32_t*) malloc(96 * 32 * sizeof(uint32_t));
    if (!img) return 0;
    f += 0x20;
    for (ty = 0; ty < 8; ++ty)
        for (tx = 0; tx < 24; ++tx)
            for (i = 0; i < 16; ++i) {
                const uint32_t v = ((uint32_t) f[0] << 8) | f[1];
                uint32_t r, g, b, a;
                const int x = tx * 4 + (i & 3), y = ty * 4 + (i >> 2);
                f += 2;
                if (v & 0x8000u) { r = ((v >> 10) & 31u) * 255u / 31u; g = ((v >> 5) & 31u) * 255u / 31u; b = (v & 31u) * 255u / 31u; a = 255u; }
                else { a = ((v >> 12) & 7u) * 255u / 7u; r = ((v >> 8) & 15u) * 17u; g = ((v >> 4) & 15u) * 17u; b = (v & 15u) * 17u; }
                img[y * 96 + x] = RGBA(r, g, b, a);
            }
    free(s_logo);
    s_logo = img;
    if (!s_has_title_splash) s_bg_dirty = 1;
    return 1;
}

static uint32_t logo_texel(int x, int y)
{
    if (x < 0) x = 0;
    if (x > 95) x = 95;
    if (y < 0) y = 0;
    if (y > 31) y = 31;
    return s_logo[y * 96 + x];
}

/* the banner scaled by `sc` with bilinear filtering, edges feathered so that its (usually black) box melts into the background */
static void draw_logo(uint32_t* px, int x0, int y0, int sc)
{
    const int w = 96 * sc, h = 32 * sc, feather = 6 * sc, feather_y = sc;   /* the banner's picture reaches its top and bottom rows: only the sides melt away */
    int x, y;
    if (!s_logo) return;
    for (y = 0; y < h; ++y)
        for (x = 0; x < w; ++x) {
            const float fx = ((float) x + .5f) / (float) sc - .5f, fy = ((float) y + .5f) / (float) sc - .5f;
            const int ix = (int) floorf(fx), iy = (int) floorf(fy);
            const float ax = fx - (float) ix, ay = fy - (float) iy;
            float acc[4] = { 0, 0, 0, 0 };
            int k;
            float win, ex, ey;
            for (k = 0; k < 4; ++k) {
                const uint32_t t = logo_texel(ix + (k & 1), iy + (k >> 1));
                const float wgt = ((k & 1) ? ax : 1.f - ax) * ((k >> 1) ? ay : 1.f - ay);
                const float a = (float) (t >> 24) / 255.f;
                acc[0] += wgt * a * (float) (t & 255u); acc[1] += wgt * a * (float) ((t >> 8) & 255u);
                acc[2] += wgt * a * (float) ((t >> 16) & 255u); acc[3] += wgt * a;
            }
            ex = (float) (x < w - 1 - x ? x : w - 1 - x) / (float) feather;
            ey = (float) (y < h - 1 - y ? y : h - 1 - y) / (float) feather_y;
            win = clampf(ex, 0.f, 1.f) * clampf(ey, 0.f, 1.f);
            win = win * win * (3.f - 2.f * win);
            if (acc[3] > 0.001f)
                blend(px, x0 + x, y0 + y, RGBA((int) (acc[0] / acc[3]), (int) (acc[1] / acc[3]), (int) (acc[2] / acc[3]), 0), (int) (acc[3] * win * 255.f));
        }
}

static int s_circle_enter;
void bootui_set_circle_enter(int on) { s_circle_enter = on ? 1 : 0; }

/* ---- Vita button glyphs.  The shared vocabulary's own 32x32 picture (melee_vita_ui_glyph_i4) paints into the game's font atlas and needs the disc's
 * fonts loaded, which these screens come before, so they draw the same two shapes themselves (cross: blue, circle: red, PS-style plate). */
static void draw_button(uint32_t* px, int cx, int cy, int which)   /* 0 cross, 1 circle (swapped when s_circle_enter != 0) */
{
    if (s_circle_enter && (which == 0 || which == 1)) which ^= 1;
    fill_circle(px, (float) cx, (float) cy, 17.f, RGBA(18, 24, 40, 0), 235);
    ring(px, (float) cx, (float) cy, 16.f, 2.f, RGBA(220, 228, 245, 0), 235);
    if (which == 0) {
        const uint32_t c = RGBA(120, 170, 255, 0);
        line(px, (float) cx - 7.f, (float) cy - 7.f, (float) cx + 7.f, (float) cy + 7.f, 3.f, c, 255);
        line(px, (float) cx + 7.f, (float) cy - 7.f, (float) cx - 7.f, (float) cy + 7.f, 3.f, c, 255);
    } else if (which == 1) {
        ring(px, (float) cx, (float) cy, 7.5f, 3.f, RGBA(255, 110, 110, 0), 255);
    } else {   /* 2: triangle (P6, Send a problem report) */
        const uint32_t c = RGBA(120, 220, 150, 0);
        line(px, (float) cx, (float) cy - 8.f, (float) cx + 8.f, (float) cy + 6.f, 3.f, c, 255);
        line(px, (float) cx + 8.f, (float) cy + 6.f, (float) cx - 8.f, (float) cy + 6.f, 3.f, c, 255);
        line(px, (float) cx - 8.f, (float) cy + 6.f, (float) cx, (float) cy - 8.f, 3.f, c, 255);
    }
}

/* ---------------------------------------------------------------- the still picture */
static void build_title_backdrop(uint32_t* px)   /* the player's own title screen, bilinear, dimmed so light text stays readable */
{
    int x, y;
    for (y = 0; y < H; ++y) {
        const float fy = ((float) y + .5f) * (float) s_back_h / (float) H - .5f;
        const int y0 = (int) floorf(fy);
        const float ay = fy - (float) y0;
        const int ya = y0 < 0 ? 0 : y0, yb = y0 + 1 >= s_back_h ? s_back_h - 1 : y0 + 1;
        for (x = 0; x < W; ++x) {
            const float fx = ((float) x + .5f) * (float) s_back_w / (float) W - .5f;
            const int x0 = (int) floorf(fx);
            const float ax = fx - (float) x0;
            const int xa = x0 < 0 ? 0 : x0, xb = x0 + 1 >= s_back_w ? s_back_w - 1 : x0 + 1;
            const uint8_t *p00 = s_back + ((size_t) ya * s_back_w + xa) * 3, *p10 = s_back + ((size_t) ya * s_back_w + xb) * 3;
            const uint8_t *p01 = s_back + ((size_t) yb * s_back_w + xa) * 3, *p11 = s_back + ((size_t) yb * s_back_w + xb) * 3;
            uint32_t c[3];
            int k;
            for (k = 0; k < 3; ++k) {
                const float v = (p00[k] * (1.f - ax) + p10[k] * ax) * (1.f - ay) + (p01[k] * (1.f - ax) + p11[k] * ax) * ay;
                c[k] = (uint32_t) (v * (float) s_back_dim[y] / 256.f);
            }
            px[y * W + x] = RGBA(c[0], c[1], c[2], 255);
        }
    }
}


/* Original party-star motif for the generic (no capture, no banner) picture: soft five-point stars, so the first start is not a flat blue plate. */
static void fill_star(uint32_t* px, float cx, float cy, float ro, float ri, float rot, uint32_t c, int a)
{
    float vx[10], vy[10];
    int i, x, y;
    for (i = 0; i < 10; ++i) {
        const float ang = rot + (float) i * 3.14159265f / 5.f - 1.5707963f, r = (i & 1) ? ri : ro;
        vx[i] = cx + r * cosf(ang); vy[i] = cy + r * sinf(ang);
    }
    for (y = (int) (cy - ro - 1.f); y <= (int) (cy + ro + 1.f); ++y)
        for (x = (int) (cx - ro - 1.f); x <= (int) (cx + ro + 1.f); ++x) {
            int in = 0, j = 9;
            const float fx = (float) x + .5f, fy = (float) y + .5f;
            for (i = 0; i < 10; j = i++)
                if (((vy[i] > fy) != (vy[j] > fy)) && (fx < (vx[j] - vx[i]) * (fy - vy[i]) / (vy[j] - vy[i]) + vx[i])) in = !in;
            if (in) blend(px, x, y, c, a);
        }
}

static void build_stars(uint32_t* px)
{
    static const float k[][5] = {   /* x, y, radius, rotation, alpha */
        { 130, 96, 34, .20f, 70 }, { 840, 70, 22, -.30f, 60 }, { 760, 180, 44, .35f, 38 }, { 70, 300, 24, .10f, 48 },
        { 890, 330, 30, -.15f, 52 }, { 200, 460, 40, .28f, 36 }, { 640, 480, 26, -.22f, 50 }, { 480, 56, 16, .0f, 70 }, { 330, 140, 14, .4f, 56 },
    };
    unsigned i;
    for (i = 0; i < sizeof k / sizeof k[0]; ++i)
        fill_star(px, k[i][0], k[i][1], k[i][2], k[i][2] * .42f, k[i][3], RGBA(255, 214, 96, 0), (int) k[i][4]);
}

static void build_backdrop_plain(uint32_t* px)
{
    int x, y;
    for (y = 0; y < H; ++y)
        for (x = 0; x < W; ++x) {
            const float v = (float) y / (float) H;
            const float dx = ((float) x - 480.f) / 560.f, dy = ((float) y - 250.f) / 330.f;
            const float glow = clampf(1.f - sqrtf(dx * dx + dy * dy), 0.f, 1.f);
            const float vign = clampf(1.f - (dx * dx * .5f + dy * dy * .35f) * .6f, .55f, 1.f);
            const float r = (9.f + (2.f - 9.f) * v + 22.f * glow * glow) * vign;
            const float g = (12.f + (4.f - 12.f) * v + 34.f * glow * glow) * vign;
            const float b = (26.f + (10.f - 26.f) * v + 70.f * glow * glow) * vign;
            px[y * W + x] = RGBA((int) r, (int) g, (int) b, 255);
        }
    build_stars(px);
}

static void build_backdrop(uint32_t* px)
{
    if (s_back) { build_title_backdrop(px); return; }
    build_backdrop_plain(px);
}

#ifdef __vita__
/* Bright, crisp full-res loading splash from the player's own runtime-captured title.rgba (960x544 RGBA).
 * Kept at ~230/256 brightness above y = 330 so the title art shines, with a smooth vertical dark scrim
 * only over the bottom band (y >= 330, fading down to ~55/256) so the progress bar and labels pop cleanly. */
static int load_title_splash(uint32_t* px)
{
    static const char* const k_path = "ux0:data/mp5/art/title.rgba";
    const size_t want = (size_t) W * (size_t) H * 4u;
    SceIoStat st;
    SceUID fd;
    uint8_t* dst = (uint8_t*) px;
    size_t got = 0;
    int x, y;
    if (mp5_ui_art_source && mp5_ui_art_source() != 0) return 0;   /* MP5_ART_CAPTURE == 0 */
    if (sceIoGetstat(k_path, &st) < 0 || !SCE_S_ISREG(st.st_mode) || (size_t) st.st_size != want) return 0;
    fd = sceIoOpen(k_path, SCE_O_RDONLY, 0);
    if (fd < 0) return 0;
    while (got < want) {
        const size_t chunk = want - got > 65536u ? 65536u : want - got;
        const int n = sceIoRead(fd, dst + got, (SceSize) chunk);
        if (n <= 0) break;
        got += (size_t) n;
    }
    sceIoClose(fd);
    if (got != want) return 0;
    for (y = 0; y < H; ++y) {
        unsigned scale;
        if (y < 330) {
            scale = 230u;
        } else if (y < 470) {
            const float t = (float) (y - 330) / 140.f;
            const float s = t * t * (3.f - 2.f * t);
            scale = (unsigned) (230.f - (230.f - 55.f) * s + 0.5f);
        } else {
            scale = 55u;
        }
        for (x = 0; x < W; ++x) {
            const uint32_t p = px[y * W + x];
            const uint32_t r = ((p & 255u) * scale) >> 8;
            const uint32_t g = (((p >> 8) & 255u) * scale) >> 8;
            const uint32_t b = (((p >> 16) & 255u) * scale) >> 8;
            px[y * W + x] = RGBA(r, g, b, 255u);
        }
    }
    return 1;
}
#endif

static void build_loading_bg(uint32_t* px)
{
#ifdef __vita__
    if (load_title_splash(px)) { s_has_title_splash = 1; return; }
#endif
    s_has_title_splash = 0;
    build_backdrop(px);
    if (s_back) { /* the title screen already carries the logo */ }
    else if (s_logo) draw_logo(px, (W - 96 * 6) / 2, 92, 6);
    else {
        text_scaled(px, (W - 13 * 12 * 4) / 2, 170, "MARIO PARTY 5", 4, RGBA(240, 244, 255, 0), 255);
    }
}

#define TRK_X 230
#define TRK_W 500
#define TRK_Y 368
#define TRK_H 12

const char* bootui_slow_hint(void)
{
    return "Still working. The first start takes a few minutes while graphics are prepared; later starts are quick.";
}

/* Antialiased pill progress bar (shared by the loading screen and setup panels). */
static void draw_pill_bar(uint32_t* px, int tx, int ty, int tw, int th, float progress, double t)
{
    const float r = (float) th * .5f;
    const float cy = (float) ty + r;
    int x, y;
    float fill_w;
    /* track */
    for (y = ty - 2; y < ty + th + 2; ++y)
        for (x = tx - 2; x < tx + tw + 2; ++x) {
            const float dx = fmaxf(fabsf((float) x + .5f - (tx + tw * .5f)) - (tw * .5f - r), 0.f), dy = (float) y + .5f - cy;
            const float d = sqrtf(dx * dx + dy * dy) - r;
            const float cov = clampf(.5f - d, 0.f, 1.f);
            const float edge = clampf(.5f - fabsf(d + .5f), 0.f, 1.f);
            if (cov > 0.f) blend(px, x, y, RGBA(6, 8, 16, 0), (int) (cov * 190.f));
            if (edge > 0.f) blend(px, x, y, RGBA(190, 205, 235, 0), (int) (edge * 150.f));
        }
    /* fill (inset 2 px) */
    if (progress >= 0.f) fill_w = (float) (tw - 4) * clampf(progress, 0.f, 1.f);
    else fill_w = 0.f;
    if (progress >= 0.f && fill_w >= 1.f) {
        const float glint = fmodf((float) t * 0.45f, 1.6f) * (float) (tw + 120) - 80.f;
        for (y = ty + 2; y < ty + th - 2; ++y)
            for (x = tx + 2; x < tx + 2 + (int) ceilf(fill_w); ++x) {
                const float u = (float) (x - tx - 2) / (float) (tw - 4);
                const float ir = r - 2.f, icy = cy;
                const float dx = fmaxf(fabsf((float) x + .5f - (tx + 2 + (tw - 4) * .5f)) - ((tw - 4) * .5f - ir), 0.f), dy = (float) y + .5f - icy;
                float cov = clampf(.5f - (sqrtf(dx * dx + dy * dy) - ir), 0.f, 1.f);
                float a;
                const float gdist = fabsf((float) (x - tx) - glint) / 40.f;
                const float vy = 1.f - fabsf((float) y + .5f - icy) / ir * .35f;
                float rr = (90.f + 165.f * u) * vy, gg = (170.f + 85.f * u) * vy, bb = 255.f * vy;
                if (x + 1 > tx + 2 + (int) fill_w) cov *= fill_w - floorf(fill_w);
                a = cov * 255.f;
                if (gdist < 1.f) { const float k = (1.f - gdist) * .55f; rr += (255.f - rr) * k; gg += (255.f - gg) * k; bb += (255.f - bb) * k; }
                blend(px, x, y, RGBA((int) clampf(rr, 0, 255), (int) clampf(gg, 0, 255), (int) clampf(bb, 0, 255), 0), (int) a);
            }
    } else if (progress < 0.f) {
        const float cyc = fmodf((float) t * 0.9f, 2.f);
        const float pos = cyc < 1.f ? cyc : 2.f - cyc;
        const float seg = 130.f, x0 = (float) (tx + 2) + pos * ((float) (tw - 4) - seg);
        for (y = ty + 2; y < ty + th - 2; ++y)
            for (x = (int) x0; x < (int) (x0 + seg); ++x) {
                const float u = ((float) x - x0) / seg, e = sinf(u * 3.14159f);
                blend(px, x, y, RGBA(150, 200, 255, 0), (int) (e * 235.f));
            }
    }
}

/* the bar, labels and hint over a copy of the still picture */
static void draw_bar_part(uint32_t* px, const BootUiModel* m)
{
    draw_pill_bar(px, TRK_X, TRK_Y, TRK_W, TRK_H, m->progress, m->t);
    if (m->progress >= 0.f) {
        char pct[8];
        unsigned v = (unsigned) (clampf(m->progress, 0.f, 1.f) * 100.f + 0.5f);
        if (v > 100u) v = 100u;
        snprintf(pct, sizeof pct, "%u%%", v);
        text(px, TRK_X + TRK_W + 15, TRK_Y - 5, pct, RGBA(6, 8, 16, 0), 200, 0);
        text(px, TRK_X + TRK_W + 14, TRK_Y - 6, pct, RGBA(236, 241, 252, 0), 255, 0);
    }
    if (m->label) text_center(px, W / 2, TRK_Y + 34, m->label, RGBA(236, 241, 252, 0), 255, 0);
    if (m->sub) text_center(px, W / 2, TRK_Y + 64, m->sub, RGBA(150, 165, 195, 0), 255, 0);
    if (m->hint) {
        char l1[80], l2[80];
        const char* h = m->hint_text ? m->hint_text : bootui_slow_hint();
        size_t n = strlen(h), cut = 70;
        while (cut > 0 && h[cut] != ' ') --cut;
        if (n <= 70) { snprintf(l1, sizeof l1, "%s", h); l2[0] = 0; }
        else { snprintf(l1, sizeof l1, "%.*s", (int) cut, h); snprintf(l2, sizeof l2, "%s", h + cut + 1); }
        text_center(px, W / 2, TRK_Y + 100, l1, RGBA(255, 210, 120, 0), 255, 0);
        if (l2[0]) text_center(px, W / 2, TRK_Y + 128, l2, RGBA(255, 210, 120, 0), 255, 0);
    }
}

static void apply_fade(uint32_t* px, int fade)
{
    int i;
    const uint32_t k = (uint32_t) (255 - (fade < 0 ? 0 : fade > 255 ? 255 : fade));
    if (fade <= 0) return;
    for (i = 0; i < W * H; ++i) {
        const uint32_t d = px[i];
        px[i] = RGBA(((d & 255u) * k) / 255u, (((d >> 8) & 255u) * k) / 255u, (((d >> 16) & 255u) * k) / 255u, 255u);
    }
}

/* ---------------------------------------------------------------- error screens */
static const char* term(int id, const char* fallback)
{
    (void) id;
    return fallback;
}

static int s_oc_missing = 3;
void bootui_set_oc_missing(int bits) { s_oc_missing = bits; }
static char s_disc_id[8] = "?";
void bootui_set_disc_id(const char* id) { snprintf(s_disc_id, sizeof s_disc_id, "%.6s", id ? id : "?"); }

const char* bootui_err_title(int err)
{
    switch (err) {
        case BUI_ERR_NEED_OC: return mp5_str(s_oc_missing == 1 ? MP5_STR_ERR_OC_PSVSHELL : s_oc_missing == 2 ? MP5_STR_ERR_OC_CAPUNLOCK : MP5_STR_ERR_OC_BOTH);
        case BUI_ERR_NO_DISC: return mp5_str(MP5_STR_ERR_NO_DISC_T);
        case BUI_ERR_BAD_DISC: return mp5_str(MP5_STR_ERR_BAD_DISC_T);
        case BUI_ERR_WRONG_REV: return mp5_str(MP5_STR_ERR_WRONG_REV_T);
        case BUI_ERR_DISC_TRUNCATED: return mp5_str(MP5_STR_ERR_TRUNC_T);
        case BUI_ERR_DISC_DAMAGED: return mp5_str(MP5_STR_ERR_DAMAGED_T);
        case BUI_ERR_SAVE: return mp5_str(MP5_STR_ERR_SAVE_T);
        case BUI_ERR_SAVE_READ: return mp5_str(MP5_STR_ERR_SAVE_READ_T);
        case BUI_ERR_SAVE_DAMAGED: return mp5_str(MP5_STR_ERR_SAVE_DAMAGED_T);
        case BUI_ERR_FOLDER: return mp5_str(MP5_STR_ERR_FOLDER_T);
        case BUI_ERR_LANGUAGE: return mp5_str(MP5_STR_ERR_LANGUAGE_T);
        case BUI_ERR_NO_AUDIO: return mp5_str(MP5_STR_ERR_NO_AUDIO_T);
        case BUI_ERR_NO_COMPILER: return mp5_str(MP5_STR_ERR_NO_COMPILER_T);
        case BUI_ERR_OUT_OF_MEMORY: return mp5_str(MP5_STR_ERR_OOM_T);
        case BUI_ERR_SAFE_START: return mp5_str(MP5_STR_ERR_SAFE_START_T);
        case BUI_ERR_STUCK: return "Mario Party 5 is not getting anywhere";   /* P5 */
        case BUI_ERR_FREEZE: return "Close the game?";
        case BUI_ERR_DISC_READ: return "The game disc cannot be read";   /* P9: plain English until the lang table has rows for it */
        default: return mp5_str(MP5_STR_ERR_DEFAULT_T);
    }
}

const char* bootui_err_body(int err)
{
    static char buf[800];
    const char* dev = term(UI_TERM_DEVICE, mp5_str(MP5_STR_TERM_DEVICE));
    const char* save = term(UI_TERM_SAVE_DATA, mp5_str(MP5_STR_TERM_SAVE_DATA));
    switch (err) {
        case BUI_ERR_NO_DISC:
            snprintf(buf, sizeof buf, mp5_str(MP5_STR_ERR_NO_DISC_B), dev);
            break;
        case BUI_ERR_BAD_DISC:
            snprintf(buf, sizeof buf, mp5_str(MP5_STR_ERR_BAD_DISC_B));
            break;
        case BUI_ERR_WRONG_REV:
            snprintf(buf, sizeof buf, mp5_str(MP5_STR_ERR_WRONG_REV_B), s_disc_id);
            break;
        case BUI_ERR_DISC_TRUNCATED:
            snprintf(buf, sizeof buf, mp5_str(MP5_STR_ERR_TRUNC_B), dev);
            break;
        case BUI_ERR_DISC_DAMAGED:
            snprintf(buf, sizeof buf, "%s", mp5_str(MP5_STR_ERR_DAMAGED_B));
            break;
        case BUI_ERR_SAVE:
            snprintf(buf, sizeof buf, mp5_str(MP5_STR_ERR_SAVE_B), save);
            break;
        case BUI_ERR_SAVE_READ:
        case BUI_ERR_SAVE_DAMAGED:
        case BUI_ERR_FOLDER:
            snprintf(buf, sizeof buf, "%s", mp5_str(err == BUI_ERR_SAVE_READ ? MP5_STR_ERR_SAVE_READ_B : err == BUI_ERR_SAVE_DAMAGED ? MP5_STR_ERR_SAVE_DAMAGED_B : MP5_STR_ERR_FOLDER_B));
            break;
        case BUI_ERR_NO_AUDIO:
            snprintf(buf, sizeof buf, mp5_str(MP5_STR_ERR_NO_AUDIO_B), dev);
            break;
        case BUI_ERR_LANGUAGE:
            snprintf(buf, sizeof buf, "%s", mp5_str(MP5_STR_ERR_LANGUAGE_B));
            break;
        case BUI_ERR_NO_COMPILER:
            snprintf(buf, sizeof buf, mp5_str(MP5_STR_ERR_NO_COMPILER_B), dev);
            break;
        case BUI_ERR_NEED_OC: {
            size_t n = 0;
            buf[0] = 0;
            if (s_oc_missing & 1) n += (size_t) snprintf(buf + n, sizeof buf - n, "%s", mp5_str(MP5_STR_ERR_OC_PSVSHELL_B));
            if (s_oc_missing & 2) n += (size_t) snprintf(buf + n, sizeof buf - n, "%s", mp5_str(MP5_STR_ERR_OC_CAPUNLOCK_B));
            snprintf(buf + n, sizeof buf - n, "%s", mp5_str(MP5_STR_ERR_OC_TAIL_B));
            break;
        }
        case BUI_ERR_DISC_READ:
            snprintf(buf, sizeof buf, "Mario Party 5 could not read the game disc image after several tries.|Check that the memory card (or USB drive on a PS TV) is still in,|then choose Try again: the game goes on where it stopped.|Choosing Exit closes the game.");
            break;
        case BUI_ERR_STUCK:
            snprintf(buf, sizeof buf, "Start-up has stopped moving.|Check that the game disc image is on a working memory card and that|the %s has enough battery, then try again. If it keeps happening,|send ux0:data/mp5/log.txt (the line below says where it stood).", dev);
            break;
        case BUI_ERR_FREEZE:
            snprintf(buf, sizeof buf, "You held L + R + SELECT: a note was saved in ux0:data/mp5/log.txt|(and a copy as log.txt.freeze). If the game is stuck, close it now|and send those files; if it is only slow, choose Keep playing.|Unsaved progress is lost when the game is closed.");
            break;
        case BUI_ERR_OUT_OF_MEMORY:
            snprintf(buf, sizeof buf, mp5_str(MP5_STR_ERR_OOM_B));
            break;
        case BUI_ERR_SAFE_START:
            snprintf(buf, sizeof buf, mp5_str(MP5_STR_ERR_SAFE_START_B));
            break;
        default:
            snprintf(buf, sizeof buf, "The game ran into a problem and cannot continue.|The details are in ux0:data/mp5/log.txt|(or log.txt.prev after restarting). Send that file if it recurs.");
            break;
    }
    return buf;
}

static const char* continue_label(int err)
{
    switch (err) {
        case BUI_ERR_SAVE: return mp5_str(MP5_STR_BTN_PLAY_NO_SAVE);
        case BUI_ERR_NO_AUDIO: return mp5_str(MP5_STR_BTN_CONTINUE_NO_SOUND);
        case BUI_ERR_WRONG_REV:
        case BUI_ERR_FOLDER: return mp5_str(MP5_STR_BTN_TRY_ANYWAY);
        case BUI_ERR_SAVE_READ: return mp5_str(MP5_STR_BTN_TRY_AGAIN);
        case BUI_ERR_NO_COMPILER: return mp5_str(MP5_STR_BTN_CONTINUE);
        case BUI_ERR_LANGUAGE: return mp5_str(MP5_STR_BTN_CONTINUE_ENGLISH);
        case BUI_ERR_SAFE_START: return "Start";
        case BUI_ERR_DISC_READ: return "Try again";
        case BUI_ERR_STUCK: return "Keep waiting";
        case BUI_ERR_FREEZE: return "Keep playing";
        default: return mp5_str(MP5_STR_BTN_CONTINUE);
    }
}

static const char* exit_label(int err) { return mp5_str(err == BUI_ERR_SAVE_READ ? MP5_STR_BTN_NO_SAVING : MP5_STR_BTN_EXIT); }

#define CARD_COLS 70      /* letters in a line of the card */

static void draw_error(uint32_t* px, const BootUiModel* m)
{
    char body[800], *p, *e;
    int y;
    const int accent_fatal = m->err == BUI_ERR_FATAL || m->err == BUI_ERR_OUT_OF_MEMORY;
    build_backdrop(px);
    if (!s_back) {
        if (s_logo) draw_logo(px, (W - 96 * 3) / 2, 28, 3);
        else text_center(px, W / 2, 56, "MARIO PARTY 5", RGBA(240, 244, 255, 0), 255, 1);
    }
    fill_round_card(px, 44, 136, W - 44, 468, 16.f, RGBA(10, 14, 28, 0), 205, RGBA(190, 205, 235, 0), 90);
    /* a thin accent rule and the title */
    fill_rect(px, 180, 150, W - 180, 152, accent_fatal ? RGBA(255, 110, 100, 0) : RGBA(255, 196, 70, 0), 200);
    text_center(px, W / 2, 168, bootui_err_title(m->err), accent_fatal ? RGBA(255, 130, 120, 0) : RGBA(255, 206, 90, 0), 255, 1);
    snprintf(body, sizeof body, "%s", bootui_err_body(m->err));
    y = 212;
    for (p = body;;) {
        e = strchr(p, '|');
        if (e) *e = 0;
        if (*p) text_center(px, W / 2, y, p, RGBA(222, 229, 245, 0), 255, 0);
        y += 28;
        if (!e) break;
        p = e + 1;
    }
    if (m->detail && m->detail[0]) {
        /* a path or the game's message, of any length: one or two lines inside the card; more than that loses its middle */
        const int end = m->report ? 428 : 456, col = CARD_COLS;
        const int lines = y + 8 + 2 * 28 <= end ? 2 : y + 8 + 24 <= end ? 1 : 0;
        const int len = (int) strlen(m->detail);
        char d[2 * CARD_COLS + 8];
        if (len <= lines * col) snprintf(d, sizeof d, "%s", m->detail);
        else snprintf(d, sizeof d, "%.*s...%s", lines * col / 2 - 3, m->detail, m->detail + len - (lines * col / 2 - 4));
        if (lines && (int) strlen(d) > col) {
            int k = col;
            while (k > col / 2 && d[k - 1] != ' ' && d[k - 1] != '/') k--;
            if (k == col / 2 || (int) strlen(d) - k > col) k = col;      /* no good place, or the rest would be too long */
            text_center(px, W / 2, y + 36, d + k, RGBA(130, 200, 255, 0), 255, 0);
            d[k] = 0;
        }
        if (lines) text_center(px, W / 2, y + 8, d, RGBA(130, 200, 255, 0), 255, 0);
    }
    /* P6: the problem report line above the prompt row (freeze, crash, stuck screens) */
    if (m->report == 1) {
        const char* t = "Send a problem report";
        const int w = 40 + text_w(t), x0 = (W - w) / 2;
        draw_button(px, x0 + 17, 440, 2);
        text(px, x0 + 40, 428, t, RGBA(240, 244, 255, 0), 255, 0);
    } else if (m->report == 2) {
        text_center(px, W / 2, 428, "Report saved. It is sent later, when Online is available.", RGBA(150, 230, 170, 0), 255, 0);
    } else if (m->report == 3) {
        text_center(px, W / 2, 428, "The report could not be saved on the memory card.", RGBA(255, 130, 120, 0), 255, 0);
    }
    /* the prompt row: [X] ...   [O] Exit */
    if (m->err == BUI_ERR_NEED_OC) {   /* [X] Exit   [O] Continue anyway */
        const char* a = mp5_str(MP5_STR_BTN_EXIT);
        const char* b = mp5_str(MP5_STR_BTN_CONTINUE_ANYWAY);
        const int wa = 40 + text_w(a), wb = 40 + text_w(b), gap = 56, x0 = (W - (wa + gap + wb)) / 2;
        draw_button(px, x0 + 17, 500, 0);
        text(px, x0 + 40, 488, a, RGBA(240, 244, 255, 0), 255, 0);
        draw_button(px, x0 + wa + gap + 17, 500, 1);
        text(px, x0 + wa + gap + 40, 488, b, RGBA(240, 244, 255, 0), 255, 0);
    } else if (m->can_continue) {
        const char* a = continue_label(m->err);
        const int wa = 40 + text_w(a), wb = 40 + text_w(exit_label(m->err)), gap = 56, x0 = (W - (wa + gap + wb)) / 2;
        draw_button(px, x0 + 17, 500, 0);
        text(px, x0 + 40, 488, a, RGBA(240, 244, 255, 0), 255, 0);
        draw_button(px, x0 + wa + gap + 17, 500, 1);
        text(px, x0 + wa + gap + 40, 488, exit_label(m->err), RGBA(240, 244, 255, 0), 255, 0);
    } else {
        const int w = 40 + text_w(mp5_str(MP5_STR_BTN_EXIT)), x0 = (W - w) / 2;
        draw_button(px, x0 + 17, 500, 0);
        text(px, x0 + 40, 488, mp5_str(MP5_STR_BTN_EXIT), RGBA(240, 244, 255, 0), 255, 0);
    }
}

/* The setup panel: the same plate as the error screens, a title, lines, an optional bar, an optional choice list and the button row. */
static void draw_panel(uint32_t* px, const BootUiModel* m)
{
    const BootUiPanel* p = m->panel;
    const uint32_t acc = p->accent == 1 ? RGBA(255, 130, 120, 0) : p->accent == 2 ? RGBA(140, 230, 160, 0) : RGBA(255, 206, 90, 0);
    int y = 212, i;
    build_backdrop(px);
    if (!s_back) {
        if (s_logo) draw_logo(px, (W - 96 * 3) / 2, 28, 3);
        else text_center(px, W / 2, 56, "MARIO PARTY 5", RGBA(240, 244, 255, 0), 255, 1);
    }
    fill_round_card(px, 44, 136, W - 44, 466, 16.f, RGBA(10, 14, 28, 0), 205, RGBA(190, 205, 235, 0), 90);
    fill_rect(px, 180, 150, W - 180, 152, acc, 200);
    text_center(px, W / 2, 168, p->title, acc, 255, 1);
    for (i = 0; i < p->nlines && i < BOOTUI_PANEL_LINES; ++i, y += 28)
        if (p->line[i][0]) text_center(px, W / 2, y, p->line[i], RGBA(222, 229, 245, 0), 255, 0);
    if (p->progress >= 0.f) {
        const int tx = 230, tw = 500, ty = y + 14;
        draw_pill_bar(px, tx, ty, tw, 12, p->progress, m->t);
        text_center(px, W / 2, ty + 28, p->bar_text, RGBA(236, 241, 252, 0), 255, 0);
        y = ty + 56;
    }
    for (i = 0; i < p->nopt; ++i, y += 34) {
        const int on = i == p->sel;
        const int w = text_w(p->opt[i]) + 56, x0 = (W - w) / 2;
        if (on) fill_round_card(px, x0 - 14, y - 6, x0 + w + 14, y + 28, 8.f, RGBA(70, 140, 255, 0), 125, RGBA(160, 205, 255, 0), 140);
        text(px, x0, y, on ? ">" : " ", RGBA(255, 255, 255, 0), 255, 1);
        text(px, x0 + 28, y, p->opt[i], RGBA(240, 244, 255, 0), on ? 255 : 170, on);
    }
    if (p->nbtn > 0) {
        int total = 0, x0;
        for (i = 0; i < p->nbtn; ++i) total += 40 + text_w(p->btn_label[i]) + (i ? 56 : 0);
        x0 = (W - total) / 2;
        for (i = 0; i < p->nbtn; ++i) {
            if (i) x0 += 56;
            draw_button(px, x0 + 17, 500, p->btn_glyph[i]);
            text(px, x0 + 40, 488, p->btn_label[i], RGBA(240, 244, 255, 0), 255, 0);
            x0 += 40 + text_w(p->btn_label[i]);
        }
    }
}

int bootui_render_plate(uint32_t* px, int scale, int cy)
{
    if (!s_logo || scale < 1) return 0;
    build_backdrop_plain(px);
    draw_logo(px, (W - 96 * scale) / 2, cy - 16 * scale, scale);
    return 1;
}

/* ---------------------------------------------------------------- compose */
void bootui_compose(uint32_t* px, const BootUiModel* m)
{
    if (m->mode == 1) { draw_error(px, m); apply_fade(px, m->fade); return; }
    if (m->mode == 2 && m->panel) { draw_panel(px, m); apply_fade(px, m->fade); return; }
    if (!s_bg) { s_bg = (uint32_t*) malloc((size_t) W * H * 4u); s_bg_dirty = 1; }
    if (s_bg && s_bg_dirty) { build_loading_bg(s_bg); s_bg_dirty = 0; }
    if (s_bg) memcpy(px, s_bg, (size_t) W * H * 4u); else build_loading_bg(px);
    draw_bar_part(px, m);
    apply_fade(px, m->fade);
}

void bootui_compose_bar(uint32_t* px, const BootUiModel* m, int* y0, int* y1)
{
    const int a = TRK_Y - 8, b = TRK_Y + 156;
    if (y0) *y0 = a;
    if (y1) *y1 = b;
    if (!s_bg || s_bg_dirty || m->mode != 0) { bootui_compose(px, m); if (y0) *y0 = 0; if (y1) *y1 = H; return; }
    memcpy(px + a * W, s_bg + a * W, (size_t) (b - a) * W * 4u);
    draw_bar_part(px, m);
    if (m->fade > 0) { apply_fade(px, m->fade); if (y0) *y0 = 0; if (y1) *y1 = H; }
}
