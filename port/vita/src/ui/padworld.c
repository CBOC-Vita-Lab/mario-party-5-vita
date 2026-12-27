/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "padworld.h"
#include "controls_layout.h"
#include <math.h>
#include <string.h>

#define S(x, y, re, sr, role) { x, y, re, sr, role }
static const mp5_pw_tex kTex[] = {
    { "tubo_A", 128, 128, 0, 1, { S(102.5f, 26.5f, 15.5f, 13.f, GCB_A) } },
    { "tubo_A2", 128, 128, 0, 1, { S(102.5f, 26.5f, 15.5f, 13.f, GCB_A) } },
    { "tubo_A3", 128, 128, 0, 1, { S(102.5f, 26.5f, 15.5f, 13.f, GCB_A) } },
    { "tubo_B", 128, 128, 0, 1, { S(102.5f, 26.5f, 15.5f, 13.f, GCB_B) } },
    { "tubo_B2", 128, 128, 0, 1, { S(102.5f, 26.5f, 15.5f, 13.f, GCB_B) } },
    { "tubo_B3", 128, 128, 0, 1, { S(102.5f, 26.5f, 15.5f, 13.f, GCB_B) } },
    { "tubo_X", 128, 128, 0, 1, { S(102.f, 27.f, 15.5f, 13.f, GCB_X) } },
    { "tubo_X2", 128, 128, 0, 1, { S(102.f, 27.f, 15.5f, 13.f, GCB_X) } },
    { "tubo_X3", 128, 128, 0, 1, { S(102.f, 27.f, 15.5f, 13.f, GCB_X) } },
    { "m508dokanA", 64, 64, 0, 1, { S(32.5f, 31.5f, 17.f, 14.f, GCB_A) } },
    { "m508dokanB", 64, 64, 0, 1, { S(32.5f, 31.5f, 17.f, 14.f, GCB_B) } },
    { "m508dokanX", 64, 64, 0, 1, { S(34.f, 33.f, 17.f, 14.f, GCB_X) } },
    { "m508dokanY", 64, 64, 0, 1, { S(33.f, 32.f, 17.f, 14.f, GCB_Y) } },
    { "m508dokanR", 64, 64, 0, 1, { S(34.f, 32.f, 17.f, 14.f, GCB_R) } },
    { "m508fudaA", 64, 64, 1, 1, { S(32.f, 32.f, 24.f, 17.f, GCB_A) } },
    { "m508fudaB", 64, 64, 1, 1, { S(32.f, 32.f, 24.f, 17.f, GCB_B) } },
    { "m508fudaX", 64, 64, 1, 1, { S(32.f, 32.f, 24.f, 17.f, GCB_X) } },
    { "m508fudaY", 64, 64, 1, 1, { S(32.f, 32.f, 24.f, 17.f, GCB_Y) } },
    { "m508fudaR", 64, 64, 1, 1, { S(32.f, 32.f, 24.f, 17.f, GCB_R) } },
    { "m544fudaL", 64, 64, 1, 1, { S(32.f, 32.f, 24.f, 17.f, GCB_L) } },
    { "m545block01", 256, 256, 0, 6, { S(45.5f, 31.f, 13.f, 11.f, GCB_A), S(138.f, 31.f, 13.f, 11.f, GCB_B), S(45.5f, 93.f, 13.f, 11.f, GCB_X),
                                       S(138.f, 93.f, 13.f, 11.f, GCB_Y), S(45.5f, 156.f, 13.f, 11.f, GCB_L), S(138.f, 156.f, 13.f, 11.f, GCB_R) } },
};

const mp5_pw_tex* mp5_padworld_find(const char* name, int w, int h)
{
    unsigned i;
    if (!name || (strncmp(name, "tubo_", 5) != 0 && strncmp(name, "m5", 2) != 0)) return 0;
    for (i = 0; i < sizeof kTex / sizeof kTex[0]; i++)
        if (kTex[i].w == w && kTex[i].h == h && strcmp(kTex[i].name, name) == 0) return &kTex[i];
    return 0;
}

static int level_bytes(int w, int h) { return ((w + 3) & ~3) * ((h + 3) & ~3) * 2; }

int mp5_padworld_size(int w, int h)
{
    int n = 0;
    for (;;) {
        n += level_bytes(w, h);
        if (w == 1 && h == 1) return n;
        w = w > 1 ? w / 2 : 1;
        h = h > 1 ? h / 2 : 1;
    }
}

/* ---- decode (RGBA8, row order) ---- */
static unsigned be16(const uint8_t* p) { return ((unsigned) p[0] << 8) | p[1]; }
static void c565(unsigned v, uint8_t* o) { o[0] = (uint8_t) ((v >> 11) * 255 / 31); o[1] = (uint8_t) (((v >> 5) & 63) * 255 / 63); o[2] = (uint8_t) ((v & 31) * 255 / 31); o[3] = 255; }
static void c5a3(unsigned v, uint8_t* o)
{
    if (v & 0x8000) { o[0] = (uint8_t) (((v >> 10) & 31) * 255 / 31); o[1] = (uint8_t) (((v >> 5) & 31) * 255 / 31); o[2] = (uint8_t) ((v & 31) * 255 / 31); o[3] = 255; }
    else { o[0] = (uint8_t) (((v >> 8) & 15) * 17); o[1] = (uint8_t) (((v >> 4) & 15) * 17); o[2] = (uint8_t) ((v & 15) * 17); o[3] = (uint8_t) (((v >> 12) & 7) * 255 / 7); }
}

static int decode(int fmt, int pix_size, int w, int h, const uint8_t* src, const uint8_t* pal, int pal_n, uint8_t* out)
{
    int x, y, bx, by, i;
    if (fmt == 7) {                                                  /* CMPR: 8x8 blocks of four DXT1 blocks */
        for (by = 0; by < h; by += 8) for (bx = 0; bx < w; bx += 8) for (i = 0; i < 4; i++, src += 8) {
            unsigned c0 = be16(src), c1 = be16(src + 2);
            uint8_t c[4][4];
            int k;
            c565(c0, c[0]); c565(c1, c[1]);
            for (k = 0; k < 3; k++) {
                c[2][k] = (uint8_t) (c0 > c1 ? (2 * c[0][k] + c[1][k]) / 3 : (c[0][k] + c[1][k]) / 2);
                c[3][k] = (uint8_t) (c0 > c1 ? (c[0][k] + 2 * c[1][k]) / 3 : 0);
            }
            c[2][3] = 255; c[3][3] = c0 > c1 ? 255 : 0;
            for (y = 0; y < 4; y++) for (x = 0; x < 4; x++) {
                int ox = bx + (i & 1) * 4 + x, oy = by + (i >> 1) * 4 + y;
                if (ox < w && oy < h) memcpy(out + (oy * w + ox) * 4, c[(src[4 + y] >> (6 - 2 * x)) & 3], 4);
            }
        }
        return 0;
    }
    if (fmt == 4 || fmt == 5) {
        for (by = 0; by < h; by += 4) for (bx = 0; bx < w; bx += 4) for (y = 0; y < 4; y++) for (x = 0; x < 4; x++, src += 2) {
            if (bx + x >= w || by + y >= h) continue;
            if (fmt == 4) c565(be16(src), out + ((by + y) * w + bx + x) * 4);
            else c5a3(be16(src), out + ((by + y) * w + bx + x) * 4);
        }
        return 0;
    }
    if ((fmt == 9 || fmt == 10) && pal) {                           /* colour index, C4 (8x8 tiles) or C8 (8x4 tiles) */
        int c4 = pix_size < 8, th = c4 ? 8 : 4;
        for (by = 0; by < h; by += th) for (bx = 0; bx < w; bx += 8) for (y = 0; y < th; y++) for (x = 0; x < 8; x++) {
            int ix = c4 ? ((x & 1) ? (*src & 15) : (*src >> 4)) : *src;
            if (!c4 || (x & 1)) src++;
            if (bx + x >= w || by + y >= h) continue;
            if (ix >= pal_n) ix = 0;
            if (fmt == 9) c565(be16(pal + 2 * ix), out + ((by + y) * w + bx + x) * 4);
            else c5a3(be16(pal + 2 * ix), out + ((by + y) * w + bx + x) * 4);
        }
        return 0;
    }
    return -1;
}

/* ---- symbols: distance to the strokes in a -1..1 square ---- */
static float seg(float x, float y, float ax, float ay, float bx, float by)
{
    float dx = bx - ax, dy = by - ay, l = dx * dx + dy * dy;
    float t = l > 0.f ? ((x - ax) * dx + (y - ay) * dy) / l : 0.f;
    if (t < 0.f) t = 0.f;
    if (t > 1.f) t = 1.f;
    x -= ax + t * dx; y -= ay + t * dy;
    return sqrtf(x * x + y * y);
}

/* stroke letters for Start / Select / Rear bound by a custom layout: segments in a 0..1 cell */
static float letter(char ch, float x, float y)
{
    static const struct { char c; signed char n, p[6][4]; } kF[] = {   /* quarter units */
        { 'S', 5, { {4,0,0,0}, {0,0,0,2}, {0,2,4,2}, {4,2,4,4}, {4,4,0,4} } },
        { 'T', 2, { {0,0,4,0}, {2,0,2,4} } },
        { 'E', 4, { {4,0,0,0}, {0,0,0,4}, {0,4,4,4}, {0,2,3,2} } },
        { 'R', 5, { {0,0,0,4}, {0,0,4,0}, {4,0,4,2}, {4,2,0,2}, {1,2,4,4} } },
    };
    unsigned i; int k; float d = 9.f;
    for (i = 0; i < sizeof kF / sizeof kF[0]; i++)
        if (kF[i].c == ch)
            for (k = 0; k < kF[i].n; k++) {
                float e = seg(x, y, kF[i].p[k][0] * .25f, kF[i].p[k][1] * .25f, kF[i].p[k][2] * .25f, kF[i].p[k][3] * .25f);
                if (e < d) d = e;
            }
    return d;
}

static float shape(int vs, float x, float y, float* half)
{
    float a, b;
    const char* word;
    *half = .17f;
#define MIN2(p, q) ((p) < (q) ? (p) : (q))
    switch (vs) {
        case VS_CROSS:  a = seg(x, y, -.68f, -.68f, .68f, .68f); b = seg(x, y, -.68f, .68f, .68f, -.68f); return MIN2(a, b);
        case VS_CIRCLE: return fabsf(sqrtf(x * x + y * y) - .72f);
        case VS_SQUARE:
            a = MIN2(seg(x, y, -.66f, -.66f, .66f, -.66f), seg(x, y, .66f, -.66f, .66f, .66f));
            b = MIN2(seg(x, y, .66f, .66f, -.66f, .66f), seg(x, y, -.66f, .66f, -.66f, -.66f));
            return MIN2(a, b);
        case VS_TRIANGLE:
            a = MIN2(seg(x, y, 0.f, -.80f, .76f, .52f), seg(x, y, .76f, .52f, -.76f, .52f));
            b = seg(x, y, -.76f, .52f, 0.f, -.80f);
            return MIN2(a, b);
        case VS_L: a = seg(x, y, -.35f, -.75f, -.35f, .75f); b = seg(x, y, -.35f, .75f, .48f, .75f); return MIN2(a, b);
        case VS_R:
            a = MIN2(seg(x, y, -.42f, -.75f, -.42f, .75f), seg(x, y, -.42f, -.75f, .42f, -.75f));
            a = MIN2(a, MIN2(seg(x, y, .42f, -.75f, .42f, 0.f), seg(x, y, .42f, 0.f, -.42f, 0.f)));
            return MIN2(a, seg(x, y, -.05f, 0.f, .46f, .75f));
        case VS_START: word = "ST"; break;
        case VS_SELECT: word = "SE"; break;
        case VS_REAR: word = "RT"; break;
        default: return 9.f;
    }
    *half = .11f;
    a = letter(word[0], (x + .95f) / .8f, (y + .6f) / 1.2f);
    b = letter(word[1], (x - .15f) / .8f, (y + .6f) / 1.2f);
    return MIN2(a, b) * .9f;
}

static float clamp01(float v) { return v < 0.f ? 0.f : v > 1.f ? 1.f : v; }
static void mix(uint8_t* o, const float* c, float a) { int k; for (k = 0; k < 3; k++) o[k] = (uint8_t) (o[k] + (c[k] - o[k]) * a + .5f); }

static void paint_spot(uint8_t* img, int w, int h, const mp5_pw_spot* s, int sign, int vs)
{
    static const float kPs[4][3] = { { 45, 105, 215 }, { 215, 40, 55 }, { 205, 65, 150 }, { 20, 145, 90 } };   /* Cross Circle Square Triangle */
    float cx = s->cx, cy = s->cy, re = s->re, ink[3] = { 255, 255, 255 }, edge[3] = { 0, 0, 0 }, avg[3] = { 0, 0, 0 }, best = -1.f;
    int x, y, k, x0 = (int) (cx - re), x1 = (int) (cx + re) + 1, y0 = (int) (cy - re), y1 = (int) (cy + re) + 1;
    if (x0 < 1 || y0 < 1 || x1 >= w - 1 || y1 >= h - 1) return;
#define PIX(px, py) (img + ((int) (py) * w + (int) (px)) * 4)
    /* the ring around the letter, and the letter's colour: on a button the lightest inner texel, on a card the one most unlike the paper */
    for (k = 0; k < 32; k++) {
        float an = (float) k * 6.2831853f / 32.f;
        const uint8_t* q = PIX(cx + re * cosf(an), cy + re * sinf(an));
        avg[0] += q[0] / 32.f; avg[1] += q[1] / 32.f; avg[2] += q[2] / 32.f;
    }
    for (y = (int) (cy - re * .5f); y <= (int) (cy + re * .5f); y++)
        for (x = (int) (cx - re * .5f); x <= (int) (cx + re * .5f); x++) {
            const uint8_t* q = PIX(x, y);
            float d = sign ? fabsf(q[0] - avg[0]) + fabsf(q[1] - avg[1]) + fabsf(q[2] - avg[2])   /* a card: any colour */
                           : (float) (q[0] + q[1] + q[2]);                                              /* a button: the light letter */
            if (d > best) { best = d; ink[0] = q[0]; ink[1] = q[1]; ink[2] = q[2]; }
        }
    for (k = 0; k < 3; k++) edge[k] = avg[k] * .35f;
    /* erase: every texel inside the circle from the four ring texels in its row and column */
    for (y = y0; y <= y1; y++) for (x = x0; x <= x1; x++) {
        float dx = x + .5f - cx, dy = y + .5f - cy, rr = dx * dx + dy * dy, hx, hy, wl, wr, wt, wb, sum;
        const uint8_t *l, *r, *t, *b;
        uint8_t* o;
        if (rr >= re * re) continue;
        hx = sqrtf(re * re - dy * dy); hy = sqrtf(re * re - dx * dx);
        l = PIX(cx - hx - 1.f, y); r = PIX(cx + hx + 1.f, y); t = PIX(x, cy - hy - 1.f); b = PIX(x, cy + hy + 1.f);
        wl = 1.f / (dx + hx + 1.f); wr = 1.f / (hx - dx + 1.f); wt = 1.f / (dy + hy + 1.f); wb = 1.f / (hy - dy + 1.f);
        sum = wl + wr + wt + wb;
        o = PIX(x, y);
        if (sign) { memcpy(o, PIX(2, 2), 3); continue; }               /* a card: its plain paper */
        for (k = 0; k < 3; k++) o[k] = (uint8_t) ((l[k] * wl + r[k] * wr + t[k] * wt + b[k] * wb) / sum + .5f);
    }
    if (sign && vs >= VS_CROSS && vs <= VS_TRIANGLE) memcpy(ink, kPs[vs - VS_CROSS], sizeof ink);   /* a card: the PlayStation colour */
    for (y = y0; y <= y1; y++) for (x = x0; x <= x1; x++) {
        float half, d = shape(vs, (x + .5f - cx) / s->sr, (y + .5f - cy) / s->sr, &half) * s->sr, hw;
        uint8_t* o = PIX(x, y);
        hw = half * s->sr;
        if (!sign) mix(o, edge, .85f * clamp01(hw + s->sr * .12f + .5f - d));
        mix(o, ink, clamp01(hw + .5f - d));
    }
#undef PIX
}

/* ---- encode one level ---- */
static uint8_t* encode(const uint8_t* img, int w, int h, int alpha, uint8_t* out)
{
    int x, y, bx, by;
    for (by = 0; by < h; by += 4) for (bx = 0; bx < w; bx += 4) for (y = 0; y < 4; y++) for (x = 0; x < 4; x++, out += 2) {
        const uint8_t* p = img + ((by + y < h ? by + y : h - 1) * w + (bx + x < w ? bx + x : w - 1)) * 4;
        unsigned v;
        if (!alpha) v = ((p[0] >> 3) << 11) | ((p[1] >> 2) << 5) | (p[2] >> 3);
        else if (p[3] >= 0xE0) v = 0x8000u | ((p[0] >> 3) << 10) | ((p[1] >> 3) << 5) | (p[2] >> 3);
        else v = ((p[3] >> 5) << 12) | ((p[0] >> 4) << 8) | ((p[1] >> 4) << 4) | (p[2] >> 4);
        out[0] = (uint8_t) (v >> 8); out[1] = (uint8_t) v;
    }
    return out;
}

int mp5_padworld_paint(const mp5_pw_tex* t, int hsf_fmt, int pix_size, const uint8_t* src, const uint8_t* pal, int pal_n, const int* vs,
                       uint8_t* out, uint8_t* work)
{
    int i, w = t->w, h = t->h, alpha = 0;
    if (decode(hsf_fmt, pix_size, w, h, src, pal, pal_n, work) != 0) return -1;
    for (i = 0; i < t->n; i++)
        if (vs[i] != VS_NONE) paint_spot(work, w, h, &t->s[i], t->sign, vs[i]);
    for (i = 3; i < w * h * 4; i += 4)
        if (work[i] != 255) { alpha = 1; break; }
    for (;;) {                                                       /* the mip chain: box filter in place */
        int x, y, k, nw = w > 1 ? w / 2 : 1, nh = h > 1 ? h / 2 : 1;
        out = encode(work, w, h, alpha, out);
        if (w == 1 && h == 1) break;
        for (y = 0; y < nh; y++) for (x = 0; x < nw; x++) for (k = 0; k < 4; k++) {
            int ax = x * 2, ay = y * 2, bx = ax + 1 < w ? ax + 1 : ax, by = ay + 1 < h ? ay + 1 : ay;
            work[(y * nw + x) * 4 + k] = (uint8_t) ((work[(ay * w + ax) * 4 + k] + work[(ay * w + bx) * 4 + k] + work[(by * w + ax) * 4 + k] +
                                                     work[(by * w + bx) * 4 + k] + 2) / 4);
        }
        w = nw; h = nh;
    }
    return alpha ? 5 : 4;
}

int mp5_padworld_discs(uint8_t* data, int vs_a, int vs_b, uint8_t* out, uint8_t* work)
{
    const int w = 64, h = 384, ex0 = 22, ex1 = 43;                  /* the columns the letters stand in */
    const float sr = 8.f, ink[3] = { 255, 255, 255 };
    int cell, x, y, k;
    if (decode(5, 16, w, h, data, NULL, 0, work) != 0) return -1;
    for (cell = 0; cell < 6; cell++) {
        const int top = cell * 64 + (cell / 2) * 2;
        const float cx = 32.f, cy = (float) top + 33.5f;
        const int vs = (cell & 1) ? vs_b : vs_a;
        float edge[3];
        if (vs == VS_NONE) continue;
        for (y = top + 23; y <= top + 44; y++) {                    /* erase: the disc's face is smooth along a row */
            const uint8_t* l = work + (y * w + ex0 - 1) * 4;
            const uint8_t* r = work + (y * w + ex1 + 1) * 4;
            for (x = ex0; x <= ex1; x++) {
                const float a = (float) (x - ex0 + 1) / (float) (ex1 - ex0 + 2);
                uint8_t* o = work + (y * w + x) * 4;
                for (k = 0; k < 3; k++) o[k] = (uint8_t) (l[k] + (r[k] - l[k]) * a + .5f);
            }
        }
        for (k = 0; k < 3; k++) edge[k] = work[((int) cy * w + 32) * 4 + k] * .35f;
        for (y = (int) (cy - sr) - 2; y <= (int) (cy + sr) + 2; y++)
            for (x = (int) (cx - sr) - 2; x <= (int) (cx + sr) + 2; x++) {
                float half, d = shape(vs, (x + .5f - cx) / sr, (y + .5f - cy) / sr, &half) * sr, hw = half * sr;
                uint8_t* o = work + (y * w + x) * 4;
                mix(o, edge, .85f * clamp01(hw + sr * .12f + .5f - d));
                mix(o, ink, clamp01(hw + .5f - d));
            }
    }
    encode(work, w, h, 1, out);
    memcpy(data, out, (size_t) (w * h * 2));
    return 0;
}
