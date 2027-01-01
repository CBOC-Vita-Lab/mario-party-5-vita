/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "settings_screen.h"
#include "mp5_settings.h"
#include "pad_map_core.h"
#include "boot_font.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#ifdef __vita__
#include <psp2/apputil.h>
#include <psp2/system_param.h>
extern const uint8_t* mp5_titleart_backdrop(int* width, int* height) __attribute__((weak));
extern unsigned mp5_titleart_backdrop_dim(unsigned screen_row) __attribute__((weak));
extern int mp5_ui_art_source(void) __attribute__((weak));
#endif

static int circle_enter(void)
{
#ifdef __vita__
    static int s_cached = -1;
    if (s_cached < 0) {
        int v = SCE_SYSTEM_PARAM_ENTER_BUTTON_CROSS;
        if (sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_ENTER_BUTTON, &v) < 0) {
            SceAppUtilInitParam init = { 0 };
            SceAppUtilBootParam boot = { 0 };
            (void) sceAppUtilInit(&init, &boot);
            if (sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_ENTER_BUTTON, &v) < 0)
                v = SCE_SYSTEM_PARAM_ENTER_BUTTON_CROSS;
        }
        s_cached = (v == SCE_SYSTEM_PARAM_ENTER_BUTTON_CIRCLE) ? 1 : 0;
    }
    return s_cached;
#else
    return 0;
#endif
}

#define W 960
#define H 544
#define ROWS_Y 150
#define ROW_H 54

static void put(uint32_t* px, int x, int y, uint32_t rgb, int a)
{
    uint32_t* d;
    int ia = 255 - a;
    uint32_t o;
    if (x < 0 || y < 0 || x >= W || y >= H) return;
    d = &px[y * W + x];
    o = *d;
    *d = 0xFF000000u |
         ((((o >> 16) & 255) * ia + ((rgb >> 16) & 255) * a) / 255) << 16 |
         ((((o >> 8) & 255) * ia + ((rgb >> 8) & 255) * a) / 255) << 8 |
         ((((o) & 255) * ia + ((rgb) & 255) * a) / 255);
}
#define RGB(r, g, b) ((uint32_t) (r) | (uint32_t) (g) << 8 | (uint32_t) (b) << 16)

static void rect(uint32_t* px, int x0, int y0, int x1, int y1, uint32_t c, int a)
{
    int x, y;
    for (y = y0; y < y1; y++) for (x = x0; x < x1; x++) put(px, x, y, c, a);
}
static void rrect(uint32_t* px, int x0, int y0, int x1, int y1, int r, uint32_t c, int a)
{
    int x, y;
    for (y = y0; y < y1; y++)
        for (x = x0; x < x1; x++) {
            int dx = x < x0 + r ? x0 + r - x : x >= x1 - r ? x - (x1 - r - 1) : 0;
            int dy = y < y0 + r ? y0 + r - y : y >= y1 - r ? y - (y1 - r - 1) : 0;
            if (dx * dx + dy * dy <= r * r) put(px, x, y, c, a);
        }
}
static void disc(uint32_t* px, float cx, float cy, float r, uint32_t c, int a)
{
    int x, y;
    for (y = (int) (cy - r - 1); y <= (int) (cy + r + 1); y++)
        for (x = (int) (cx - r - 1); x <= (int) (cx + r + 1); x++) {
            float d = sqrtf((x + .5f - cx) * (x + .5f - cx) + (y + .5f - cy) * (y + .5f - cy));
            float cov = r + .5f - d;
            if (cov > 0) put(px, x, y, c, cov >= 1 ? a : (int) (a * cov));
        }
}
static void stroke(uint32_t* px, float x0, float y0, float x1, float y1, float w, uint32_t c, int a)
{
    int n = (int) (fmaxf(fabsf(x1 - x0), fabsf(y1 - y0)) * 2) + 1, i;
    for (i = 0; i <= n; i++) disc(px, x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n, w / 2, c, a);
}
static int tw(const char* s)
{
    int n = 0;
    for (; *s; ++s) if (((unsigned char)*s & 0xc0) != 0x80) ++n;
    return n * kBootFontW;
}

static int settings_glyph(const char** text)
{
    const unsigned char* p = (const unsigned char*)*text;
    if (p[0] == 0xc3 && p[1] == 0xa7) { *text += 2; return 0xe7; }
    ++*text;
    return p[0];
}

static uint16_t settings_glyph_row(int ch, int row)
{
    if (ch == 0xe7) {
        if (row == 19) return 0x080;
        if (row == 20) return 0x0c0;
        if (row == 21) return 0x180;
        ch = 'c';
    }
    return ch >= 32 && ch <= 126 ? kBootFont[ch - 32][row] : 0;
}
static void text(uint32_t* px, int x, int y, const char* s, uint32_t c, int a)
{
    for (; *s; x += kBootFontW) {
        int ch = settings_glyph(&s), r, b;
        for (r = 0; r < kBootFontH; r++) {
            uint16_t bits = settings_glyph_row(ch, r);
            for (b = 0; b < kBootFontW; b++) if (bits & (0x800 >> b)) put(px, x + b, y + r, c, a);
        }
    }
}
static void text_big(uint32_t* px, int x, int y, const char* s, uint32_t c, int a)   /* 2x nearest */
{
    for (; *s; x += kBootFontW * 2) {
        int ch = settings_glyph(&s), r, b;
        for (r = 0; r < kBootFontH; r++) {
            uint16_t bits = settings_glyph_row(ch, r);
            for (b = 0; b < kBootFontW; b++) if (bits & (0x800 >> b)) rect(px, x + b * 2, y + r * 2, x + b * 2 + 2, y + r * 2 + 2, c, a);
        }
    }
}

/* Vita face-button glyph: 0 cross, 1 circle, 2 square, 3 triangle */
static void glyph(uint32_t* px, int cx, int cy, int which)
{
    static const uint32_t col[4] = { RGB(120, 170, 240), RGB(240, 110, 120), RGB(230, 150, 210), RGB(100, 215, 170) };
    disc(px, (float) cx, (float) cy, 13, RGB(20, 28, 55), 255);
    disc(px, (float) cx, (float) cy, 11.5f, RGB(236, 240, 250), 70);
    if (which == 0) { stroke(px, cx - 5.f, cy - 5.f, cx + 5.f, cy + 5.f, 3, col[0], 255); stroke(px, cx - 5.f, cy + 5.f, cx + 5.f, cy - 5.f, 3, col[0], 255); }
    else if (which == 1) { int i; for (i = 0; i < 64; i++) { float a = i * 6.2831853f / 64; disc(px, cx + 6 * cosf(a), cy + 6 * sinf(a), 1.6f, col[1], 255); } }
    else if (which == 2) { stroke(px, cx - 5.f, cy - 5.f, cx + 5.f, cy - 5.f, 3, col[2], 255); stroke(px, cx + 5.f, cy - 5.f, cx + 5.f, cy + 5.f, 3, col[2], 255);
                           stroke(px, cx + 5.f, cy + 5.f, cx - 5.f, cy + 5.f, 3, col[2], 255); stroke(px, cx - 5.f, cy + 5.f, cx - 5.f, cy - 5.f, 3, col[2], 255); }
    else { stroke(px, cx, cy - 6.f, cx + 6.f, cy + 5.f, 3, col[3], 255); stroke(px, cx + 6.f, cy + 5.f, cx - 6.f, cy + 5.f, 3, col[3], 255); stroke(px, cx - 6.f, cy + 5.f, cx, cy - 6.f, 3, col[3], 255); }
}
static void shoulder(uint32_t* px, int x, int y, const char* label)
{
    rrect(px, x, y - 11, x + 30, y + 11, 8, RGB(20, 28, 55), 255);
    rrect(px, x + 1, y - 10, x + 29, y + 10, 7, RGB(236, 240, 250), 60);
    text(px, x + 15 - tw(label) / 2, y - 12, label, RGB(255, 255, 255), 255);
}

void mp5_ss_init(Mp5SettingsScreen* s) { memset(s, 0, sizeof *s); }

enum { PR_SAVE_RESTART, PR_SAVE_LATER, PR_SAVE, PR_DISCARD, PR_STAY };
static int prompt_opts(int* k)
{
    int n = 0;
    if (mp5s_needs_restart()) { k[n++] = PR_SAVE_RESTART; k[n++] = PR_SAVE_LATER; }
    else k[n++] = PR_SAVE;
    k[n++] = PR_DISCARD; k[n++] = PR_STAY;
    return n;
}
static const char* prompt_label(int k)
{
    static const char* const t[] = { "Save and Start Again", "Save, Restart Later", "Save", "Discard Changes", "Keep Editing" };
    return t[k];
}

static int rows_of(int page, int* ids)
{
    int n;
    if (page == MP5S_INFO_PAGE) { ids[0] = -2; return 1; }   /* About: lines, one dummy entry */
    n = mp5s_page_rows(page, ids);
    if (page == MP5S_PAGES - 1) ids[n++] = -1;   /* Reset to Defaults (last page with rows) */
    return n;
}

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
            if (in) put(px, x, y, c, a);
        }
}

#ifdef __vita__
static void draw_backdrop_img(uint32_t* px, const uint8_t* bd, int bw, int bh)
{
    int x, y;
    for (y = 0; y < H; ++y) {
        const unsigned dim = mp5_titleart_backdrop_dim ? mp5_titleart_backdrop_dim((unsigned) y) : 72u;
        const int fy_fp = ((y * 2 + 1) * bh << 7) / H - 128;
        const int y0 = fy_fp >> 8;
        const int ay = fy_fp & 255;
        const int ya = y0 < 0 ? 0 : (y0 >= bh ? bh - 1 : y0);
        const int yb = y0 + 1 < 0 ? 0 : (y0 + 1 >= bh ? bh - 1 : y0 + 1);
        const int iay = 256 - ay;
        const uint8_t* row_a = bd + (size_t) ya * (size_t) bw * 4u;
        const uint8_t* row_b = bd + (size_t) yb * (size_t) bw * 4u;
        for (x = 0; x < W; ++x) {
            const int fx_fp = ((x * 2 + 1) * bw << 7) / W - 128;
            const int x0 = fx_fp >> 8;
            const int ax = fx_fp & 255;
            const int xa = x0 < 0 ? 0 : (x0 >= bw ? bw - 1 : x0);
            const int xb = x0 + 1 < 0 ? 0 : (x0 + 1 >= bw ? bw - 1 : x0 + 1);
            const int iax = 256 - ax;
            const uint8_t* p00 = row_a + (size_t) xa * 4u;
            const uint8_t* p10 = row_a + (size_t) xb * 4u;
            const uint8_t* p01 = row_b + (size_t) xa * 4u;
            const uint8_t* p11 = row_b + (size_t) xb * 4u;
            const uint32_t r = (((((uint32_t) p00[0] * iax + (uint32_t) p10[0] * ax) >> 8) * iay +
                                 (((uint32_t) p01[0] * iax + (uint32_t) p11[0] * ax) >> 8) * ay) >> 8) * dim >> 8;
            const uint32_t g = (((((uint32_t) p00[1] * iax + (uint32_t) p10[1] * ax) >> 8) * iay +
                                 (((uint32_t) p01[1] * iax + (uint32_t) p11[1] * ax) >> 8) * ay) >> 8) * dim >> 8;
            const uint32_t b = (((((uint32_t) p00[2] * iax + (uint32_t) p10[2] * ax) >> 8) * iay +
                                 (((uint32_t) p01[2] * iax + (uint32_t) p11[2] * ax) >> 8) * ay) >> 8) * dim >> 8;
            px[y * W + x] = 0xFF000000u | RGB(r, g, b);
        }
    }
}
#endif

static void background(uint32_t* px)
{
#ifdef __vita__
    if ((!mp5_ui_art_source || mp5_ui_art_source() == 0) && mp5_titleart_backdrop) {
        int bw = 0, bh = 0;
        const uint8_t* bd = mp5_titleart_backdrop(&bw, &bh);
        if (bd && bw >= 8 && bh >= 8) {
            draw_backdrop_img(px, bd, bw, bh);
            return;
        }
    }
#endif
    {
        static const float k_stars[][5] = {
            { 110, 86, 30, .20f, 32 }, { 855, 68, 22, -.30f, 28 }, { 780, 195, 38, .35f, 20 },
            { 64, 315, 22, .10f, 24 }, { 900, 345, 28, -.15f, 26 }, { 190, 470, 34, .28f, 18 },
            { 660, 488, 24, -.22f, 24 }, { 490, 52, 16, .0f, 30 }
        };
        int x, y;
        unsigned i;
        for (y = 0; y < H; y++) {
            int r = 14 + y * 18 / H, g = 26 + y * 38 / H, b = 66 + y * 70 / H;
            for (x = 0; x < W; x++) px[y * W + x] = 0xFF000000u | RGB(r, g, b);
        }
        /* soft light from the top, like the loading screen's plate */
        for (y = 0; y < 260; y++) for (x = 0; x < W; x++) put(px, x, y, RGB(120, 170, 255), (260 - y) * 22 / 260);
        for (i = 0; i < sizeof k_stars / sizeof k_stars[0]; ++i)
            fill_star(px, k_stars[i][0], k_stars[i][1], k_stars[i][2], k_stars[i][2] * .42f, k_stars[i][3], RGB(255, 214, 96), (int) k_stars[i][4]);
    }
}

static void draw_base(uint32_t* px, const Mp5SettingsScreen* s)
{
    int ids[MP5S_ROWS_MAX + 1], n = rows_of(s->page, ids), i, p;
    char buf[64];
    background(px);
    text_big(px, 60, 34, "Settings", RGB(255, 255, 255), 255);
    /* page tabs */
    {
        const int margin = 46, gap = 4;   /* 8 tabs: 105 px each, the longest titles are 96 px */
        const int stride = (W - 2 * margin + gap) / MP5S_TABS;
        const int tab_w = stride - gap;
        const int total_w = (MP5S_TABS - 1) * stride + tab_w;
        const int x0 = (W - total_w) / 2;
        for (p = 0; p < MP5S_TABS; p++) {
            const char* t = mp5s_page_title(p);
            int x = x0 + p * stride, on = p == s->page;
            rrect(px, x, 98, x + tab_w, 134, 17, on ? RGB(70, 140, 255) : RGB(255, 255, 255), on ? 230 : 28);
            text(px, x + tab_w / 2 - tw(t) / 2, 104, t, RGB(255, 255, 255), on ? 255 : 170);
        }
        shoulder(px, x0 - 38, 116, "L"); shoulder(px, x0 + total_w + 8, 116, "R");
    }
    if (s->page == MP5S_INFO_PAGE) {
        char line[120];
        rrect(px, 50, ROWS_Y - 6, W - 50, ROWS_Y + MP5S_ROWS_MAX * ROW_H + 12, 18, RGB(8, 12, 26), 115);
        rrect(px, 50, ROWS_Y - 6, W - 50, ROWS_Y + MP5S_ROWS_MAX * ROW_H + 12, 18, RGB(255, 255, 255), 16);
        for (i = 0; mp5s_about_line(i, line, sizeof line); i++) {
            const char* t = line;
            uint32_t col = RGB(255, 255, 255);
            int big = i == 0;
            if (*t == '!') { t++; col = RGB(255, 205, 90); }
            else if (*t == '-') { t++; col = RGB(190, 215, 255); }
            if (big) text_big(px, 84, ROWS_Y + 4, t, col, 255);
            else text(px, 84, ROWS_Y + 20 + i * 26, t, col, 255);
        }
        glyph(px, 74, 512, circle_enter() ? 0 : 1); text(px, 94, 500, "Back", RGB(255, 255, 255), 230);
        shoulder(px, 236, 512, "L"); shoulder(px, 272, 512, "R"); text(px, 312, 500, "Page", RGB(255, 255, 255), 230);
        return;
    }
    /* rows */
    rrect(px, 50, ROWS_Y - 6, W - 50, ROWS_Y + MP5S_ROWS_MAX * ROW_H + 12, 18, RGB(8, 12, 26), 115);
    rrect(px, 50, ROWS_Y - 6, W - 50, ROWS_Y + MP5S_ROWS_MAX * ROW_H + 12, 18, RGB(255, 255, 255), 16);
    const int row_height = n > MP5S_ROWS_MAX ? MP5S_ROWS_MAX * ROW_H / n : ROW_H;
    for (i = 0; i < n; i++) {
        int y = ROWS_Y + i * row_height, sel = i == s->sel;
        if (sel) {
            rrect(px, 58, y, W - 58, y + row_height - 6, 14, RGB(70, 140, 255), 150);
            rrect(px, 58, y, W - 58, y + (row_height - 6) / 2, 14, RGB(255, 255, 255), 28);
        }
        if (ids[i] < 0) {
            text(px, 84, y + 15, "Reset to Defaults", RGB(255, 255, 255), sel ? 255 : 200);
            continue;
        }
        {
            const mp5s_desc* d = mp5s_info(ids[i]);
            int v = mp5s_get(ids[i]), vx = 560;
            text(px, 84, y + 15, d->name, RGB(255, 255, 255), sel ? 255 : 215);
            if (!mp5s_is_default(ids[i])) disc(px, 70, y + 26, 4, RGB(255, 205, 90), 255);   /* changed from the default */
            if (d->is_scale) {
                int k;
                for (k = 0; k < 10; k++) rrect(px, vx + k * 22, y + 17, vx + k * 22 + 16, y + 35, 3, k < v ? RGB(130, 200, 255) : RGB(255, 255, 255), k < v ? 255 : 50);
                snprintf(buf, sizeof buf, "%d", v);
                text(px, vx + 232, y + 15, buf, RGB(255, 255, 255), 255);
            } else {
                mp5s_value_text(ids[i], buf, sizeof buf);
                text(px, vx + 24, y + 15, buf, RGB(255, 255, 255), 255);
                if (sel) {
                    if (v > 0) { stroke(px, vx + 10, y + 27, vx + 17, y + 20, 3, RGB(255, 255, 255), 255); stroke(px, vx + 10, y + 27, vx + 17, y + 34, 3, RGB(255, 255, 255), 255); }
                    if (v < d->nchoice - 1) { int ex = vx + 36 + tw(buf); stroke(px, ex + 7, y + 27, ex, y + 20, 3, RGB(255, 255, 255), 255); stroke(px, ex + 7, y + 27, ex, y + 34, 3, RGB(255, 255, 255), 255); }
                }
            }
        }
    }
    /* help line */
    {
        const char* help = ids[s->sel] < 0 ? "Puts every setting back to how it was." : mp5s_info(ids[s->sel])->help;
        const char* note = (ids[s->sel] == MP5S_LAYOUT && mp5s_get(MP5S_LAYOUT) == MP5_LAYOUT_CUSTOM)
            ? "Custom bindings are configured in the in-game Pause > Settings menu."
            : (ids[s->sel] >= 0 && mp5s_info(ids[s->sel])->next_start) ? "Applies at the next start." : "";
        int maxc = (W - 120) / kBootFontW, len = (int) strlen(help), cut = len;
        if (len > maxc) {      /* wording2: a help line wider than the screen goes on a second line at a space (it used to be cut off at the edge) */
            for (cut = maxc; cut > 0 && help[cut] != ' '; cut--) {}
            if (cut == 0) cut = maxc;
        }
        if (cut < len) {
            char first[128];
            int n = cut < (int) sizeof first - 1 ? cut : (int) sizeof first - 1;
            memcpy(first, help, (size_t) n); first[n] = 0;
            text(px, 60, *note ? 458 : 452, first, RGB(190, 215, 255), 255);
            text(px, 60, *note ? 478 : 474, help + cut + (help[cut] == ' '), RGB(190, 215, 255), 255);
            if (*note) text(px, 60, 436, note, RGB(255, 205, 90), 255);
        } else {
            text(px, 60, 462, help, RGB(190, 215, 255), 255);
            if (*note) text(px, 60, 436, note, RGB(255, 205, 90), 255);
        }
    }
    /* footer: Vita buttons */
    glyph(px, 74, 512, circle_enter() ? 1 : 0); text(px, 94, 500, "Change", RGB(255, 255, 255), 230);
    glyph(px, 232, 512, circle_enter() ? 0 : 1); text(px, 252, 500, "Back", RGB(255, 255, 255), 230);
    glyph(px, 366, 512, 3); text(px, 386, 500, "Default", RGB(255, 255, 255), 230);
    shoulder(px, 536, 512, "L"); shoulder(px, 572, 512, "R"); text(px, 612, 500, "Page", RGB(255, 255, 255), 230);
    if (s->saved_flash) text(px, W - 60 - tw("Saved"), 500, "Saved", RGB(130, 230, 170), 255);
}

static void draw_prompt(uint32_t* px, const Mp5SettingsScreen* s)
{
    int k[4], n = prompt_opts(k), i, bx0 = 190, bx1 = W - 190, by0 = 130, by1 = by0 + 150 + n * 46;
    const char* sub = mp5s_needs_restart() ? "Some changes need the game to start again." : "Your changes are not saved yet.";
    rect(px, 0, 0, W, H, RGB(4, 8, 24), 170);
    rrect(px, bx0 - 3, by0 - 3, bx1 + 3, by1 + 3, 22, RGB(20, 28, 55), 255);
    rrect(px, bx0, by0, bx1, by1, 20, RGB(40, 82, 170), 255);
    text_big(px, bx0 + 34, by0 + 24, "Save your changes?", RGB(255, 255, 255), 255);
    text(px, bx0 + 34, by0 + 72, sub, RGB(190, 215, 255), 255);
    for (i = 0; i < n; i++) {
        int y = by0 + 112 + i * 46, sel = i == s->psel;
        if (sel) {
            rrect(px, bx0 + 20, y, bx1 - 20, y + 38, 14, RGB(255, 205, 90), 235);
            rrect(px, bx0 + 20, y, bx1 - 20, y + 19, 14, RGB(255, 255, 255), 40);
        }
        text(px, bx0 + 44, y + 11, prompt_label(k[i]), sel ? RGB(30, 30, 50) : RGB(255, 255, 255), 255);
    }
    if (s->save_failed) text(px, bx0 + 34, by1 - 30, "Could not save the settings file.", RGB(255, 140, 140), 255);
    rect(px, 0, 488, W, H, RGB(4, 8, 24), 255);   /* hides the Settings footer under the box */
    glyph(px, 74, 512, circle_enter() ? 1 : 0); text(px, 94, 500, "Choose", RGB(255, 255, 255), 230);
    glyph(px, 232, 512, circle_enter() ? 0 : 1); text(px, 252, 500, "Keep Editing", RGB(255, 255, 255), 230);
}

void mp5_ss_draw(uint32_t* px, const Mp5SettingsScreen* s)
{
    draw_base(px, s);
    if (s->prompt) draw_prompt(px, s);
}

static void bump(int id, int dir)
{
    const mp5s_desc* d = mp5s_info(id);
    int v = mp5s_get(id), nv = v + dir;
    if (d->is_scale) nv = nv < 1 ? 1 : nv > 10 ? 10 : nv;
    else nv = nv < 0 ? 0 : nv >= d->nchoice ? d->nchoice - 1 : nv;
    mp5s_set(id, nv);
}

/* Leaving: nothing changed = leave; else open the box. */
static int try_leave(Mp5SettingsScreen* s)
{
    if (!mp5s_dirty()) return 1;
    s->prompt = 1; s->psel = 0; s->save_failed = 0;
    return 0;
}

static int prompt_input(Mp5SettingsScreen* s, uint32_t down)
{
    const uint32_t ok_btn = circle_enter() ? MPB_CIRCLE : MPB_CROSS;
    const uint32_t back_btn = circle_enter() ? MPB_CROSS : MPB_CIRCLE;
    int k[4], n = prompt_opts(k);
    if (down & MPB_UP) s->psel = (s->psel + n - 1) % n;
    if (down & MPB_DOWN) s->psel = (s->psel + 1) % n;
    if (down & back_btn) { s->prompt = 0; return 0; }   /* back = stay */
    if (down & (ok_btn | MPB_START)) {
        switch (k[s->psel]) {
            case PR_STAY: s->prompt = 0; return 0;
            case PR_DISCARD: mp5s_discard(); s->prompt = 0; return 1;
            default:
                if (!mp5s_save()) { s->save_failed = 1; return 0; }
                s->saved_flash = 1;
                if (k[s->psel] == PR_SAVE_RESTART) s->restart_now = 1;
                s->prompt = 0;
                return 1;
        }
    }
    return 0;
}

int mp5_ss_input(Mp5SettingsScreen* s, uint32_t down)
{
    const uint32_t ok_btn = circle_enter() ? MPB_CIRCLE : MPB_CROSS;
    const uint32_t back_btn = circle_enter() ? MPB_CROSS : MPB_CIRCLE;
    if (s->prompt) return prompt_input(s, down);
    int ids[MP5S_ROWS_MAX + 1], n = rows_of(s->page, ids);
    if (s->page == MP5S_INFO_PAGE) {   /* About */
        if (down & MPB_L2) s->page = (s->page + MP5S_TABS - 1) % MP5S_TABS;
        if (down & MPB_R2) s->page = (s->page + 1) % MP5S_TABS;
        if (down & MPB_L1) s->page = (s->page + MP5S_TABS - 1) % MP5S_TABS;
        if (down & MPB_R1) s->page = (s->page + 1) % MP5S_TABS;
        s->sel = 0;
        if (down & (back_btn | MPB_START)) return try_leave(s);
        return 0;
    }
    if (down & MPB_UP) s->sel = (s->sel + n - 1) % n;
    if (down & MPB_DOWN) s->sel = (s->sel + 1) % n;
    if (down & MPB_LEFT) { if (ids[s->sel] >= 0) bump(ids[s->sel], -1); }
    if (down & MPB_RIGHT) { if (ids[s->sel] >= 0) bump(ids[s->sel], +1); }
    if (down & ok_btn) {
        if (ids[s->sel] == -1) mp5s_reset();
        else {
            const mp5s_desc* d = mp5s_info(ids[s->sel]);
            int v = mp5s_get(ids[s->sel]);
            if (d->is_scale) bump(ids[s->sel], v >= 10 ? -9 : 1);
            else bump(ids[s->sel], v + 1 >= d->nchoice ? -v : 1);
        }
    }
    if ((down & MPB_TRIANGLE) && ids[s->sel] >= 0) mp5s_set(ids[s->sel], mp5s_info(ids[s->sel])->def);
    if (down & MPB_L2) { s->page = (s->page + MP5S_TABS - 1) % MP5S_TABS; s->sel = 0; }   /* MPB_L2 / MPB_R2 are the handheld shoulders (pad_map_core.h) */
    if (down & MPB_R2) { s->page = (s->page + 1) % MP5S_TABS; s->sel = 0; }
    if (down & (MPB_L1 | MPB_R1)) { if (down & MPB_L1) s->page = (s->page + MP5S_TABS - 1) % MP5S_TABS; else s->page = (s->page + 1) % MP5S_TABS; s->sel = 0; }
    n = rows_of(s->page, ids);
    if (s->sel >= n) s->sel = n - 1;
    if (down & (back_btn | MPB_START)) return try_leave(s);
    return 0;
}
