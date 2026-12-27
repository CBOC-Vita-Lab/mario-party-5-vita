/* SPDX-License-Identifier: GPL-3.0-or-later */
/* V2c: no GameCube hardware on screen.  The game shows three pieces of Nintendo hardware as 3D models: the console (`cube_icon`, CPU players on the
 * player-select screens and the board pause menu), the controller (`GC_test`, pause menu controller / vibration pages and Options) and the Memory Card
 * (`memory2`, pause menu save page).  Their pictures are painted here at run time (nothing is shipped):
 *   - the textures (RGB565 atlases) are replaced by generated ones, laid out like the originals so the models' UVs still fit; the controller's mesh and its glow
 *     had the original outline and are replaced too: a rounded handheld, drawn here; so is the console's: a processor chip;
 *   - or, per config key, the model is hidden (its mesh objects become null objects, the rest of the scene is untouched).
 * Config keys (config.ini or environment, like the tester keys): MP5_ART_CPU, MP5_ART_PAD, MP5_ART_CARD = vita (default) | hide | gc (original art);
 * MP5_NO_VITA_GCART=1 = all three original; MP5_DOLBY_LOGO=1 shows the Dolby Pro Logic II boot logo again. */
#include "prompts.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "game/memory.h"

#ifdef BYTESWAPPING

#ifdef __GNUC__
extern const char* melee_cfg_get(const char* key) __attribute__((weak));   /* vita_config.c; absent on the host build */
#endif
static const char* cfg(const char* key)
{
    const char* v = NULL;
#ifdef __GNUC__
    if (melee_cfg_get) v = melee_cfg_get(key);
#endif
    if (!v || !*v) v = getenv(key);
    return (v && *v) ? v : NULL;
}

enum { ART_CPU = 0, ART_PAD, ART_CARD, ART_GEAR, ART_COUNT };
enum { MODE_VITA = 0, MODE_HIDE, MODE_GC };

static int art_mode(int kind)
{
    static const char* const key[ART_COUNT] = { "MP5_ART_CPU", "MP5_ART_PAD", "MP5_ART_CARD", "MP5_ART_GEAR" };
    const char* v;
    if (cfg("MP5_NO_VITA_GCART")) return MODE_GC;
    v = cfg(key[kind]);
    if (v && (!strcmp(v, "gc") || !strcmp(v, "original") || !strcmp(v, "0"))) return MODE_GC;
    if (v && (!strcmp(v, "hide") || !strcmp(v, "off"))) return MODE_HIDE;
    return MODE_VITA;
}

int mp5_gcart_dolby_logo(void)
{
    const char* v = cfg("MP5_DOLBY_LOGO");
    return v && strcmp(v, "0") != 0;
}

/* ---- tiny painter: float RGB, normalised coordinates, 2x2 supersampling ---- */
typedef struct { float r, g, b; } Col;
static Col C(int r, int g, int b) { Col c = { (float) r, (float) g, (float) b }; return c; }
static void mix(Col* d, Col s, float a) { if (a <= 0) return; if (a > 1) a = 1; d->r += (s.r - d->r) * a; d->g += (s.g - d->g) * a; d->b += (s.b - d->b) * a; }
static Col lerp(Col a, Col b, float t) { Col c = a; mix(&c, b, t); return c; }
static float clampf(float x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
static float in_rect(float u, float v, float x0, float y0, float x1, float y1) { return (u >= x0 && u < x1 && v >= y0 && v < y1) ? 1.f : 0.f; }
static float in_circle(float u, float v, float cx, float cy, float r) { float dx = u - cx, dy = v - cy; return dx * dx + dy * dy <= r * r ? 1.f : 0.f; }
static float in_ring(float u, float v, float cx, float cy, float r0, float r1) { float dx = u - cx, dy = v - cy, d2 = dx * dx + dy * dy; return (d2 >= r0 * r0 && d2 <= r1 * r1) ? 1.f : 0.f; }
static float in_rrect(float u, float v, float x0, float y0, float x1, float y1, float r)
{
    float cx = u < x0 + r ? x0 + r : u > x1 - r ? x1 - r : u, cy = v < y0 + r ? y0 + r : v > y1 - r ? y1 - r : v;
    if (u < x0 || u > x1 || v < y0 || v > y1) return 0;
    return in_circle(u, v, cx, cy, r) > 0 ? 1.f : 0.f;
}

/* PlayStation-style symbol of size s at (cx, cy) as coverage: 0 triangle, 1 circle, 2 cross, 3 square */
static float symbol(int k, float u, float v, float cx, float cy, float s)
{
    float x = (u - cx) / s, y = (v - cy) / s, t = 0.16f;
    switch (k) {
        case 1: { float d = sqrtf(x * x + y * y); return (d <= 1.f && d >= 1.f - t * 1.3f) ? 1.f : 0.f; }
        case 2: { float a = fabsf(x - y) * 0.7071f, b = fabsf(x + y) * 0.7071f; return ((a < t && fabsf(x) <= 0.95f && fabsf(y) <= 0.95f) || (b < t && fabsf(x) <= 0.95f && fabsf(y) <= 0.95f)) ? 1.f : 0.f; }
        case 3: return (fabsf(x) <= 0.9f && fabsf(y) <= 0.9f && (fabsf(x) >= 0.9f - t * 1.2f || fabsf(y) >= 0.9f - t * 1.2f)) ? 1.f : 0.f;
        default: {
            float in_out = 0, in_in = 0;
            { float yy = (y + 1.f) / 1.8f; in_out = (yy >= 0 && yy <= 1 && fabsf(x) <= 0.95f * yy) ? 1.f : 0.f; }
            { float x2 = x / 0.55f, y2 = (y - 0.2f) / 0.55f + 0.2f, yy = (y2 + 1.f) / 1.8f; in_in = (yy >= 0 && yy <= 1 && fabsf(x2) <= 0.95f * yy) ? 1.f : 0.f; }
            return (in_out > 0 && in_in == 0) ? 1.f : 0.f; }
    }
}
static Col symcol(int k)
{
    static const Col c[4] = { { 70, 205, 160 }, { 235, 85, 100 }, { 95, 145, 245 }, { 235, 140, 205 } };   /* triangle green, circle red, cross blue, square pink */
    return c[k & 3];
}

/* ---- the three atlases; u, v in 0..1 over the whole texture (same layout as the GameCube pictures) ---- */
/* the computer player's sign: a processor chip.  Body +-CHIP_B, pins out to +-1; u, v over a square of half-size CHIP_TEX */
#define CHIP_B 0.80f
#define CHIP_TEX 1.03f
#define CHIP_PINS 4        /* on each side */
static Col paint_cpu(float u, float v)
{
    float x = (u - 0.5f) * 2.f * CHIP_TEX, y = (v - 0.5f) * 2.f * CHIP_TEX, m = fabsf(x) > fabsf(y) ? fabsf(x) : fabsf(y);
    Col c = C(118, 104, 72);                                      /* side walls and outside */
    if (m > 1.f) return c;
    if (m > CHIP_B - 0.01f) return lerp(C(255, 226, 138), C(206, 156, 62), (m - CHIP_B) / (1.f - CHIP_B));      /* the pins */
    c = lerp(C(72, 82, 122), C(34, 40, 64), clampf((x + y + 1.6f) / 3.2f));
    if (m > CHIP_B - 0.06f) mix(&c, C(166, 178, 216), 0.8f);      /* bright rim of the body */
    mix(&c, C(214, 176, 84), in_rrect(x, y, -0.50f, -0.50f, 0.50f, 0.50f, 0.06f));          /* the die in a gold frame */
    mix(&c, lerp(C(116, 226, 255), C(22, 98, 214), clampf((x + y + 0.9f) / 1.8f)), in_rrect(x, y, -0.43f, -0.43f, 0.43f, 0.43f, 0.03f));
    if (fabsf(x + y + 0.18f) < 0.13f) mix(&c, C(255, 255, 255), 0.35f * in_rrect(x, y, -0.43f, -0.43f, 0.43f, 0.43f, 0.03f));
    mix(&c, C(226, 232, 246), in_circle(x, y, -0.62f, 0.62f, 0.06f));                       /* the mark of the first pin */
    return c;
}

/* ---- the handheld in place of the controller mesh (pause menu pages, Options): front picture and the glow behind it, in the model's units ---- */
#define HH_W 66.f         /* half width / height of the body: a handheld's proportions, as wide as the controller was */
#define HH_H 30.f
#define HH_R 25.f
#define HH_T 5.f
#define HH_TEX 1.03f      /* texture half-size in units of the body's */
static float hh_dist(float x, float y, float w, float h, float r)   /* signed distance to a rounded rectangle about the origin */
{
    float qx = fabsf(x) - (w - r), qy = fabsf(y) - (h - r), ax = qx > 0 ? qx : 0, ay = qy > 0 ? qy : 0, m = qx > qy ? qx : qy;
    return sqrtf(ax * ax + ay * ay) + (m < 0 ? m : 0) - r;
}

static Col paint_handheld(float u, float v)
{
    float x = (u - 0.5f) * 2.f * HH_W * HH_TEX, y = (v - 0.5f) * 2.f * HH_H * HH_TEX, d = hh_dist(x, y, HH_W, HH_H, HH_R);   /* y down */
    Col c = C(66, 74, 106);                                       /* side walls and outside */
    int k;
    if (d > 0.f) return c;
    c = lerp(C(58, 64, 88), C(24, 27, 40), clampf((y + HH_H) / (2.f * HH_H)));
    mix(&c, C(150, 160, 196), 0.75f * clampf((d + 1.8f) / 1.8f));    /* bright rim */
    if (fabsf(x) > 34.f && y < -21.f && d > -5.f) mix(&c, C(128, 138, 172), 0.8f);                   /* L and R along the upper corners */
    mix(&c, C(8, 10, 18), in_rrect(x, y, -41.5f, -24.5f, 41.5f, 24.5f, 2.5f));                       /* glass and screen */
    mix(&c, lerp(C(62, 160, 240), C(18, 62, 160), clampf((y + 22.f) / 44.f)), in_rect(x, y, -38.5f, -22.f, 38.5f, 22.f));
    mix(&c, C(255, 255, 255), in_rect(x, y, -38.5f, -22.f, 38.5f, 22.f) * (x + y * 0.8f < -14.f ? 0.16f : 0.f));
    if (x > -58.5f && x < -46.5f && y > -15.f && y < -3.f)            /* D-pad */
        mix(&c, C(196, 202, 220), (in_rect(x, y, -58.f, -11.f, -47.f, -7.f) > 0 || in_rect(x, y, -54.5f, -14.5f, -50.5f, -3.5f) > 0) ? 1.f : 0.f);
    for (k = 0; k < 2; k++) {                                       /* the two sticks */
        float sx = k ? 52.5f : -52.5f, sy = 7.f;
        mix(&c, C(10, 12, 20), in_circle(x, y, sx, sy, 6.6f));
        mix(&c, lerp(C(168, 174, 194), C(84, 90, 112), clampf((y - sy + 5.f) / 10.f)), in_circle(x, y, sx, sy, 5.2f));
        mix(&c, C(58, 64, 84), in_circle(x, y, sx, sy, 3.1f));
    }
    {
        static const float ox[4] = { 0.f, 5.6f, 0.f, -5.6f }, oy[4] = { -5.6f, 0.f, 5.6f, 0.f };   /* triangle top, circle right, cross bottom, square left */
        for (k = 0; k < 4; k++) {
            mix(&c, C(10, 12, 20), in_circle(x, y, 52.5f + ox[k], -9.f + oy[k], 3.3f));
            mix(&c, symcol(k), symbol(k, x, y, 52.5f + ox[k], -9.f + oy[k], 2.2f));
        }
    }
    mix(&c, C(150, 158, 184), in_rrect(x, y, -53.5f, 18.f, -46.5f, 20.f, 0.9f));                     /* small keys below the sticks */
    mix(&c, C(150, 158, 184), in_circle(x, y, 47.5f, 19.f, 1.1f));
    mix(&c, C(150, 158, 184), in_circle(x, y, 51.5f, 19.f, 1.1f));
    return c;
}

/* the glow is added to the picture: black is nothing.  u, v over the game's glow quad, which is 81.6 x 58.3 for a controller of 66 */
static Col paint_glow(float u, float v)
{
    float x = (u - 0.5f) * 2.f * 81.6f, y = (v - 0.5f) * 2.f * 58.3f, d = hh_dist(x, y, HH_W + 1.f, HH_H + 1.f, HH_R + 1.f);
    float g = 235.f * expf(-(d * d) / (d < 0.f ? 24.f : 34.f));
    Col c; c.r = c.g = c.b = g < 5.f ? 0.f : g;
    return c;
}
static Col paint_glow_round(float u, float v)                     /* behind the gear of the Options wheel; its quad is 86.9 x 62.1 */
{
    float x = (u - 0.5f) * 2.f * 86.9f, y = (v - 0.5f) * 2.f * 62.1f, d = sqrtf(x * x + y * y) - 55.f;      /* the gear's teeth reach 56 */
    float g = 235.f * expf(-(d * d) / (d < 0.f ? 24.f : 12.f));
    Col c; c.r = c.g = c.b = g < 5.f ? 0.f : g;
    return c;
}

static Col paint_card(float u, float v)
{
    Col c = lerp(C(52, 58, 88), C(32, 36, 56), v);
    if (v < 0.16f) {                                             /* the two top strips; the right one has the card's dark notch */
        c = lerp(C(70, 78, 116), C(44, 50, 78), v / 0.16f);
        if (u > 0.47f) { float dx = (u - 0.78f) / 0.19f, dy = v / 0.11f; if (dx * dx + dy * dy < 1.f) c = C(8, 10, 18); }
    } else if (u < 0.46f) {                                      /* front: label with a save icon, contact pads */
        float lu = u / 0.46f, lv = (v - 0.16f) / 0.84f;
        c = lerp(C(54, 62, 96), C(38, 44, 70), lv);
        mix(&c, C(214, 220, 236), in_rrect(lu, lv, 0.08f, 0.08f, 0.92f, 0.60f, 0.05f));
        mix(&c, C(0, 90, 190), in_rrect(lu, lv, 0.30f, 0.14f, 0.70f, 0.54f, 0.04f));           /* floppy-disk "save" icon */
        mix(&c, C(214, 220, 236), in_rect(lu, lv, 0.36f, 0.14f, 0.62f, 0.26f));
        mix(&c, C(90, 100, 130), in_rect(lu, lv, 0.53f, 0.16f, 0.58f, 0.24f));
        mix(&c, C(230, 234, 246), in_rect(lu, lv, 0.36f, 0.34f, 0.64f, 0.52f));
        mix(&c, C(0, 90, 190), in_rect(lu, lv, 0.40f, 0.40f, 0.60f, 0.43f) + in_rect(lu, lv, 0.40f, 0.46f, 0.60f, 0.49f) > 0 ? 1.f : 0.f);
        { int k; for (k = 0; k < 6; k++) mix(&c, C(214, 176, 70), in_rect(lu, lv, 0.12f + k * 0.13f, 0.84f, 0.20f + k * 0.13f, 0.96f)); }
        mix(&c, C(0, 120, 230), in_rrect(lu, lv, 0.2f, 0.68f, 0.8f, 0.72f, 0.02f));
    } else {                                                     /* back: ribs */
        float lv = (v - 0.16f) / 0.84f;
        c = lerp(C(44, 50, 80), C(30, 34, 54), lv);
        if (lv > 0.55f && fmodf(lv * 20.f, 1.f) < 0.4f) mix(&c, C(20, 22, 36), 0.8f);
        mix(&c, C(150, 160, 195), in_rrect(u, lv, 0.58f, 0.1f, 0.90f, 0.16f, 0.02f));
    }
    return c;
}


/* ---- Settings orb of the Options wheel: a gear with a small handheld in its hub, in place of the controller mesh ----
 * The wheel's Settings item (the old Rumble slot) is built from mdoption.bin entry 4, whose orb holds the controller (GC_cont1).  While that model loads
 * (mp5_gcart_orb_gear(1) around its creation) GC_cont1's mesh is replaced by a generated extruded gear, textured with a generated picture in the
 * place of the controller's atlas; the orb, its animation, lighting and selection effects stay the game's own. */
static int s_orb_gear;
void mp5_gcart_orb_gear(int on) { s_orb_gear = on; }

#define GEAR_TEETH 8
#define GEAR_PTS (GEAR_TEETH * 4)
#define GEAR_RT 1.04f     /* texture half-size in units of the gear's outer radius */

static Col paint_gear(float u, float v)
{
    float x = (u - 0.5f) * 2.f * GEAR_RT, y = (v - 0.5f) * 2.f * GEAR_RT;   /* gear units: outer radius 1 */
    float r = sqrtf(x * x + y * y);
    Col c = C(52, 66, 100);                                                 /* side walls and everything outside the gear */
    if (r < 1.0f) {
        float k = clampf(0.5f - 0.5f * (x * 0.6f + y * 0.8f) * 0.8f);       /* light from the top left */
        c = lerp(C(196, 222, 250), C(70, 104, 170), k);
        mix(&c, C(236, 246, 255), 0.55f * clampf(1.f - fabsf(r - 0.93f) / 0.03f));          /* bright rim of the teeth */
        mix(&c, C(44, 64, 118), in_ring(x, y, 0.f, 0.f, 0.50f, 0.54f));                       /* groove around the hub */
        mix(&c, C(250, 252, 255), 0.5f * in_ring(x, y, 0.f, 0.f, 0.545f, 0.56f));
        if (r < 0.50f) {
            float hk = clampf((y + 0.5f) / 1.0f);
            c = lerp(C(24, 34, 70), C(14, 20, 46), hk);                                      /* dark hub, like a handheld's screen glass */
            /* the handheld: rounded body, screen, two sticks, four face buttons, a d-pad */
            mix(&c, C(208, 220, 240), in_rrect(x, y, -0.43f, -0.21f, 0.43f, 0.21f, 0.12f));
            mix(&c, C(12, 18, 40), in_rrect(x, y, -0.25f, -0.15f, 0.25f, 0.15f, 0.03f));
            mix(&c, lerp(C(70, 190, 255), C(20, 90, 200), clampf((y + 0.15f) / 0.3f)), in_rrect(x, y, -0.235f, -0.135f, 0.235f, 0.135f, 0.02f));
            mix(&c, C(255, 255, 255), 0.35f * in_rrect(x, y, -0.20f, -0.12f, 0.20f, -0.03f, 0.02f));
            mix(&c, C(60, 74, 110), in_circle(x, y, -0.34f, 0.10f, 0.045f));
            mix(&c, C(60, 74, 110), in_circle(x, y, 0.34f, 0.10f, 0.045f));
            mix(&c, C(60, 74, 110), in_rect(x, y, -0.375f, -0.10f, -0.305f, -0.08f) + in_rect(x, y, -0.350f, -0.125f, -0.330f, -0.055f) > 0 ? 1.f : 0.f);
            mix(&c, C(60, 74, 110), in_circle(x, y, 0.34f, -0.13f, 0.014f) + in_circle(x, y, 0.38f, -0.09f, 0.014f) + in_circle(x, y, 0.34f, -0.05f, 0.014f) + in_circle(x, y, 0.30f, -0.09f, 0.014f) > 0 ? 1.f : 0.f);
        }
    }
    return c;
}

/* an extruded outline into HSF buffers (game heap, tagged with the model so it is freed with it) */
static void* gear_alloc(HSFDATA* h, s32 size) { return HuMemDirectMallocNum(HEAP_MODEL, (size + 31) & ~31, (u32) (uintptr_t) h); }

static int mesh_box(const HSFMESH* m, float lo[3], float hi[3])
{
    int i, ax;
    if (!m->vertex || !m->vertex->data || m->vertex->count <= 0 || !m->face || !m->face->data || m->face->count <= 0) return 0;
    for (ax = 0; ax < 3; ax++) { lo[ax] = 1e30f; hi[ax] = -1e30f; }
    for (i = 0; i < m->vertex->count; i++) {
        float p[3]; p[0] = ((HuVecF*) m->vertex->data)[i].x; p[1] = ((HuVecF*) m->vertex->data)[i].y; p[2] = ((HuVecF*) m->vertex->data)[i].z;
        for (ax = 0; ax < 3; ax++) { if (p[ax] < lo[ax]) lo[ax] = p[ax]; if (p[ax] > hi[ax]) hi[ax] = p[ax]; }
    }
    return 1;
}

/* the outline (oa, ob)[n] runs counter-clockwise seen from the front (+axis) and is star-shaped about its middle; T: half thickness; su, sv: texture units per
 * unit; the texture's corner is the colour of the side walls; mat: the material of the new faces */
#define EXTRUDE_MAX 72
static int extrude_mesh(HSFDATA* h, HSFOBJECT* o, const float cen[3], int axis, int n, const float* oa, const float* ob, float T, float su, float sv, int mat)
{
    HSFMESH* m = &o->mesh;
    const int A = (axis + 1) % 3, B = (axis + 2) % 3;
    const int nv = 2 * (n + 1), nn = 2 + n, ns = 2 * (n + 1) + 1, nf = n * 4;
    int i, fi;
    HuVecF* vtx; s8* nrm; HuVec2f* st; HSFFACE* face; HSFBUFFER* buf;
    float lo[3], hi[3];
    if (n < 3 || n > EXTRUDE_MAX) return 0;
    vtx = gear_alloc(h, nv * (s32) sizeof(HuVecF));
    nrm = gear_alloc(h, nn * 3);
    st = gear_alloc(h, ns * (s32) sizeof(HuVec2f));
    face = gear_alloc(h, nf * (s32) sizeof(HSFFACE));
    buf = gear_alloc(h, 4 * (s32) sizeof(HSFBUFFER));
    if (!vtx || !nrm || !st || !face || !buf) return 0;
    memset(face, 0, nf * sizeof(HSFFACE));
    {
        s8 q8[3];
        #define SETV(idx, pa, pb, pc) do { float q[3]; q[axis] = cen[axis] + (pc); q[A] = cen[A] + (pa); q[B] = cen[B] + (pb); vtx[idx].x = q[0]; vtx[idx].y = q[1]; vtx[idx].z = q[2]; } while (0)
        SETV(0, 0, 0, T); SETV(n + 1, 0, 0, -T);
        st[0].x = 0.5f; st[0].y = 0.5f; st[n + 1].x = 0.5f; st[n + 1].y = 0.5f;
        for (i = 0; i < n; i++) {
            SETV(1 + i, oa[i], ob[i], T); SETV(n + 2 + i, oa[i], ob[i], -T);
            st[1 + i].x = 0.5f + oa[i] * su; st[1 + i].y = 0.5f - ob[i] * sv;
            st[n + 2 + i].x = 0.5f - oa[i] * su; st[n + 2 + i].y = 0.5f - ob[i] * sv;   /* the back reads right too */
        }
        st[2 * (n + 1)].x = 0.012f; st[2 * (n + 1)].y = 0.012f;                         /* side wall colour */
        #undef SETV
        q8[0] = q8[1] = q8[2] = 0; q8[axis] = 63; memcpy(nrm + 0, q8, 3);
        q8[axis] = -63; memcpy(nrm + 3, q8, 3);
        for (i = 0; i < n; i++) {          /* edge normal i: between point i and i+1, pointing outwards */
            int j = (i + 1) % n;
            float nx = ob[j] - ob[i], ny = oa[i] - oa[j], l = sqrtf(nx * nx + ny * ny);
            if (l < 1e-6f) l = 1.f;
            q8[0] = q8[1] = q8[2] = 0; q8[A] = (s8) (63.f * nx / l); q8[B] = (s8) (63.f * ny / l); q8[axis] = 0;
            memcpy(nrm + 6 + 3 * i, q8, 3);
        }
    }
    {
        s16 ty = (s16) ((((HSFFACE*) m->face->data)[0].type & ~HSF_FACE_MASK) | HSF_FACE_TRI);
        #define TRI(va, vb, vc, na, nb, nc, sa, sb, sc) do { HSFFACE* f = &face[fi++]; f->type = ty; f->mat = (s16) mat; \
            f->index[0].vertex = (va); f->index[0].normal = (na); f->index[0].color = 0; f->index[0].st = (sa); \
            f->index[1].vertex = (vb); f->index[1].normal = (nb); f->index[1].color = 0; f->index[1].st = (sb); \
            f->index[2].vertex = (vc); f->index[2].normal = (nc); f->index[2].color = 0; f->index[2].st = (sc); } while (0)
        fi = 0;
        for (i = 0; i < n; i++) {
            int j = (i + 1) % n;
            TRI(0, 1 + i, 1 + j, 0, 0, 0, 0, 1 + i, 1 + j);                                          /* front fan */
            TRI(n + 1, n + 2 + j, n + 2 + i, 1, 1, 1, n + 1, n + 2 + j, n + 2 + i);                    /* back fan */
        }
        for (i = 0; i < n; i++) {
            int j = (i + 1) % n, w = 2 * (n + 1), en = 2 + i;
            TRI(1 + i, n + 2 + i, n + 2 + j, en, en, en, w, w, w);
            TRI(1 + i, n + 2 + j, 1 + j, en, en, en, w, w, w);
        }
        #undef TRI
    }
    buf[0].name = m->vertex->name; buf[0].count = nv; buf[0].data = vtx;
    buf[1].name = m->normal ? m->normal->name : NULL; buf[1].count = nn; buf[1].data = nrm;
    buf[2].name = m->st ? m->st->name : NULL; buf[2].count = ns; buf[2].data = st;
    buf[3].name = m->face->name; buf[3].count = nf; buf[3].data = face;
    if (!mesh_box(&(HSFMESH){ .vertex = &buf[0], .face = &buf[3] }, lo, hi)) return 0;
    m->vertex = &buf[0]; m->normal = &buf[1]; m->st = &buf[2]; m->face = &buf[3];
    m->color = NULL; m->cenvNum = 0; m->cenv = NULL; m->shapeNum = 0; m->clusterNum = 0; m->vtxtop = NULL; m->normtop = NULL;
    m->mesh.min.x = lo[0]; m->mesh.min.y = lo[1]; m->mesh.min.z = lo[2]; m->mesh.max.x = hi[0]; m->mesh.max.y = hi[1]; m->mesh.max.z = hi[2];
    DCFlushRange(vtx, (u32) (nv * sizeof(HuVecF))); DCFlushRange(nrm, (u32) (nn * 3)); DCFlushRange(st, (u32) (ns * sizeof(HuVec2f))); DCFlushRange(face, (u32) (nf * sizeof(HSFFACE)));
    return 1;
}

static int gear_replace_mesh(HSFDATA* h, HSFOBJECT* o)
{
    HSFMESH* m = &o->mesh;
    float lo[3], hi[3], cen[3], ex[3], R, pa[GEAR_PTS], pb[GEAR_PTS];
    int ax, i, k, axis = 0, A, B;
    const char* e;
    if (!mesh_box(m, lo, hi)) return 0;
    for (ax = 0; ax < 3; ax++) { ex[ax] = hi[ax] - lo[ax]; cen[ax] = 0.5f * (lo[ax] + hi[ax]); }
    for (ax = 1; ax < 3; ax++) if (ex[ax] < ex[axis]) axis = ax;
    if ((e = cfg("MP5_GEAR_AXIS")) != NULL) axis = atoi(e) % 3;
    A = (axis + 1) % 3; B = (axis + 2) % 3;
    R = 0.5f * (ex[A] < ex[B] ? ex[A] : ex[B]) * 1.15f;
    if ((e = cfg("MP5_GEAR_SCALE")) != NULL) R *= (float) atof(e);
    if (cfg("MP5_ORB_DUMP"))
        fprintf(stderr, "[gear] GC_cont1: verts %d faces %d bbox x %.1f..%.1f y %.1f..%.1f z %.1f..%.1f axis %d R %.1f vtxMode %d mat %d cenv %d base pos %.1f %.1f %.1f rot %.1f %.1f %.1f scale %.2f %.2f %.2f color %p\n",
                (int) m->vertex->count, (int) m->face->count, lo[0], hi[0], lo[1], hi[1], lo[2], hi[2], axis, R,
                m->material ? m->material[((HSFFACE*) m->face->data)[0].mat & 0xFFF].vtxMode : -1, ((HSFFACE*) m->face->data)[0].mat, (int) m->cenvNum,
                m->base.pos.x, m->base.pos.y, m->base.pos.z, m->base.rot.x, m->base.rot.y, m->base.rot.z, m->base.scale.x, m->base.scale.y, m->base.scale.z, (void*) m->color);
    for (i = 0; i < GEAR_TEETH; i++) {
        float th = 6.2831853f * i / GEAR_TEETH;
        static const float dt[4] = { -0.30f, -0.17f, 0.17f, 0.30f }, rr[4] = { 0.80f, 1.0f, 1.0f, 0.80f };
        for (k = 0; k < 4; k++) { pa[i * 4 + k] = R * rr[k] * cosf(th + dt[k]); pb[i * 4 + k] = R * rr[k] * sinf(th + dt[k]); }
    }
    return extrude_mesh(h, o, cen, axis, GEAR_PTS, pa, pb, 0.20f * R, 1.f / (2.f * R * GEAR_RT), 1.f / (2.f * R * GEAR_RT), ((HSFFACE*) m->face->data)[0].mat);
}

/* the console of a computer player (player select, pause menu): a chip in the place of its body, whose top is +y; the other parts are hidden */
static int chip_replace_mesh(HSFDATA* h, HSFOBJECT* o)
{
    HSFMESH* m = &o->mesh;
    float lo[3], hi[3], cen[3], R, pa[EXTRUDE_MAX], pb[EXTRUDE_MAX];
    int i, k, sd, n = 0;
    if (!mesh_box(m, lo, hi)) return 0;
    for (i = 0; i < 3; i++) cen[i] = 0.5f * (lo[i] + hi[i]);
    R = 0.5f * (hi[0] - lo[0]) * 1.22f;
    for (sd = 0; sd < 4; sd++) {                                     /* one side after the other; the pins' flanks run away from the middle: the faces are a fan */
        static const float ca[4] = { 1, 0, -1, 0 }, sa[4] = { 0, 1, 0, -1 };
        for (k = 0; k < CHIP_PINS * 4 + 1; k++) {
            float f = CHIP_B, t;
            if (k < CHIP_PINS * 4) {
                float mid = -0.72f + 1.44f * ((k / 4) + 0.5f) / CHIP_PINS;
                t = mid + ((k & 3) < 2 ? -0.10f : 0.10f);
                if ((k & 3) == 1 || (k & 3) == 2) f = 1.f;
            } else t = 1.f;                                           /* the corner */
            pa[n] = R * f * (ca[sd] - sa[sd] * t);
            pb[n] = R * f * (sa[sd] + ca[sd] * t);
            n++;
        }
    }
    return extrude_mesh(h, o, cen, 1, n, pa, pb, 0.13f * R, 1.f / (2.f * R * CHIP_TEX), 1.f / (2.f * R * CHIP_TEX), ((HSFFACE*) m->face->data)[0].mat);
}

/* the controller of the pause menu and of Options (front = +z, up = +y): a rounded handheld of the same width, textured by paint_handheld() */
static int handheld_replace_mesh(HSFDATA* h, HSFOBJECT* o)
{
    HSFMESH* m = &o->mesh;
    float lo[3], hi[3], cen[3], k, pa[EXTRUDE_MAX], pb[EXTRUDE_MAX];
    int i, c, n = 0, mat = 0, found = 0;   /* (the material number of a face carries flag bits: it may be negative) */
    if (!mesh_box(m, lo, hi)) return 0;
    for (i = 0; i < 3; i++) cen[i] = 0.5f * (lo[i] + hi[i]);
    k = 0.5f * (hi[0] - lo[0]) / HH_W;
    for (i = 0; i < m->face->count && m->material && !found; i++) {   /* the faces with the large atlas; the others use a second, small picture */
        int f = ((HSFFACE*) m->face->data)[i].mat; const HSFMATERIAL* mt = &m->material[f & 0xFFF];
        if (mt->attrNum && m->attribute && m->attribute[mt->attr[0]].bitmap && m->attribute[mt->attr[0]].bitmap->name && !strcmp(m->attribute[mt->attr[0]].bitmap->name, "GC_test")) { mat = f; found = 1; }
    }
    if (!found) return 0;
    for (c = 0; c < 4; c++)                                          /* corners: top right, top left, bottom left, bottom right */
        for (i = 0; i < 9; i++, n++) {
            float t = 1.5707963f * (c + i / 8.f);
            pa[n] = k * ((c == 0 || c == 3 ? 1.f : -1.f) * (HH_W - HH_R) + HH_R * cosf(t));
            pb[n] = k * ((c < 2 ? 1.f : -1.f) * (HH_H - HH_R) + HH_R * sinf(t));
        }
    return extrude_mesh(h, o, cen, 2, n, pa, pb, k * HH_T, 1.f / (2.f * k * HH_W * HH_TEX), 1.f / (2.f * k * HH_H * HH_TEX), mat);
}

typedef Col (*PaintFn)(float, float);
static unsigned short to565(Col c)
{
    int r = (int) (c.r + 0.5f), g = (int) (c.g + 0.5f), b = (int) (c.b + 0.5f);
    if (r > 255) r = 255; if (g > 255) g = 255; if (b > 255) b = 255; if (r < 0) r = 0; if (g < 0) g = 0; if (b < 0) b = 0;
    return (unsigned short) (((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
}

/* GameCube RGB565 texture: 4x4 tiles of big-endian 16-bit texels; a copy in game memory (the GX layer only maps game memory), made once per size and kept */
#define CACHE_MAX 12
static struct { int kind, w, h; void* data; } s_cache[CACHE_MAX];
static void* art_texture(int kind, PaintFn fn, int w, int h)
{
    int i; unsigned char* d; int x, y;
    for (i = 0; i < CACHE_MAX && s_cache[i].data; i++)
        if (s_cache[i].kind == kind && s_cache[i].w == w && s_cache[i].h == h) return s_cache[i].data;
    if (i >= CACHE_MAX) return NULL;
    d = HuMemDirectMallocNum(HEAP_HEAP, (s32) (w * h * 2), 0x76500003u);
    if (!d) return NULL;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            Col a = { 0, 0, 0 }; int sx, sy; unsigned short v; unsigned char* q;
            for (sy = 0; sy < 2; sy++)
                for (sx = 0; sx < 2; sx++) {
                    Col s = fn((x + 0.25f + 0.5f * sx) / w, (y + 0.25f + 0.5f * sy) / h);
                    a.r += s.r * 0.25f; a.g += s.g * 0.25f; a.b += s.b * 0.25f;
                }
            v = to565(a);
            q = d + (((y >> 2) * (w >> 2) + (x >> 2)) * 16 + (y & 3) * 4 + (x & 3)) * 2;
            q[0] = (unsigned char) (v >> 8); q[1] = (unsigned char) v;
        }
    }
    DCFlushRange(d, (u32) (w * h * 2));
    s_cache[i].kind = kind; s_cache[i].w = w; s_cache[i].h = h; s_cache[i].data = d;
    return d;
}

void mp5_gcart_patch_hsf_bitmap(HSFBITMAP* bmp)
{
    const char* n = bmp ? bmp->name : NULL;
    int kind; PaintFn fn; void* d;
    if (!n) return;
    if (!strcmp(n, "GC_glow")) {                                  /* the glow behind the controller has the controller's outline: a palette picture, made RGB565 */
        kind = s_orb_gear ? ART_GEAR : ART_PAD;
        if (art_mode(kind) != MODE_VITA) return;
        d = art_texture(kind + ART_COUNT, s_orb_gear ? paint_glow_round : paint_glow, 128, 64);
        if (!d) return;
        bmp->data = d; bmp->sizeX = 128; bmp->sizeY = 64; bmp->dataFmt = HSF_BMPFMT_RGB565; bmp->pixSize = 16; bmp->palData = NULL; bmp->palSize = 0; bmp->maxLod = 0;
        return;
    }
    if (bmp->dataFmt != HSF_BMPFMT_RGB565 || (bmp->sizeX & 3) || (bmp->sizeY & 3)) return;
    if (!strcmp(n, "cube_icon")) { kind = ART_CPU; fn = paint_cpu; }
    else if (!strcmp(n, "GC_test") && s_orb_gear) { kind = ART_GEAR; fn = paint_gear; }
    else if (!strcmp(n, "GC_test")) { kind = ART_PAD; fn = paint_handheld; }
    else if (!strcmp(n, "memory2")) { kind = ART_CARD; fn = paint_card; }
    else return;
    if (art_mode(kind) != MODE_VITA) return;
    if (kind == ART_CPU) { bmp->sizeX = bmp->sizeY = 128; bmp->maxLod = 0; }        /* (32 x 32 in the pause menu); its mesh is replaced too */
    if (kind == ART_PAD) { bmp->sizeX = 256; bmp->sizeY = 128; bmp->maxLod = 0; }   /* its mesh is replaced too (mp5_gcart_patch_hsf): the original 64 x 64 is too coarse for one front picture */
    d = art_texture(kind, fn, bmp->sizeX, bmp->sizeY);
    if (d) {
        bmp->data = d;
        if (cfg("MP5_PROMPT_LOG")) fprintf(stderr, "[gcart] %s %dx%d -> generated picture\n", n, bmp->sizeX, bmp->sizeY);
    }
}

static int has_bitmap(HSFDATA* h, const char* name)
{
    int i;
    for (i = 0; i < h->bitmapNum; i++) if (h->bitmap[i].name && !strcmp(h->bitmap[i].name, name)) return 1;
    return 0;
}
static int in_list(const char* n, const char* const* l)
{
    for (; *l; l++) if (!strcmp(n, *l)) return 1;
    return 0;
}

void mp5_gcart_patch_hsf(HSFDATA* h)
{
    static const char* const cpu_objs[] = { "cube1", "cube2", "cube5", "cube6", "grid1", "grid3", NULL };
    static const char* const cpu_rest[] = { "cube2", "cube5", "cube6", NULL };
    static const char* const pad_objs[] = { "GC_cont", "GC_cont1", "L", "R", "Z", NULL };
    static const char* const pad_keys[] = { "L", "R", "Z", NULL };
    static const char* const card_objs[] = { "GC_memory", NULL };
    int i, hidden = 0;
    if (!h || !h->object || h->objectNum <= 0 || !h->bitmap) return;
    if (s_orb_gear && art_mode(ART_GEAR) != MODE_GC) {   /* Options wheel, Settings orb: no controller; a generated gear in its place */
        for (i = 0; i < h->objectNum; i++) {
            HSFOBJECT* o = &h->object[i];
            if (!o->name || o->type != HSF_OBJ_MESH) continue;
            if (!strcmp(o->name, "L") || !strcmp(o->name, "R") || !strcmp(o->name, "Z")) { o->type = HSF_OBJ_NULL1; hidden++; }
            else if (!strcmp(o->name, "GC_cont1")) { if (!gear_replace_mesh(h, o)) { o->type = HSF_OBJ_NULL1; hidden++; } }
        }
        return;
    }
    for (i = 0; i < 3; i++) {
        static const char* const bm[3] = { "cube_icon", "GC_test", "memory2" };
        const char* const* list = i == ART_CPU ? cpu_objs : i == ART_PAD ? pad_objs : card_objs;
        int mode, k;
        if (!has_bitmap(h, bm[i])) continue;
        mode = art_mode(i);
        if (mode == MODE_GC) continue;
        if (mode == MODE_VITA) { if (i == ART_CARD) continue; list = i == ART_CPU ? cpu_rest : pad_keys; }   /* the handheld's L and R are part of its picture */
        for (k = 0; k < h->objectNum; k++) {
            HSFOBJECT* o = &h->object[k];
            if (mode == MODE_VITA && i == ART_CPU && o->name && o->type == HSF_OBJ_MESH && !strcmp(o->name, "cube1")) { if (!chip_replace_mesh(h, o)) { o->type = HSF_OBJ_NULL1; hidden++; } }
            else if (mode == MODE_VITA && o->name && o->type == HSF_OBJ_MESH && !strncmp(o->name, "GC_cont", 7)) { if (!handheld_replace_mesh(h, o)) { o->type = HSF_OBJ_NULL1; hidden++; } }
            else if (o->name && o->type == HSF_OBJ_MESH && in_list(o->name, list)) { o->type = HSF_OBJ_NULL1; hidden++; }
        }
    }
    if (hidden && cfg("MP5_PROMPT_LOG")) fprintf(stderr, "[gcart] %d model parts hidden\n", hidden);
}

#else
void mp5_gcart_orb_gear(int on) { (void) on; }
int mp5_gcart_dolby_logo(void) { return 1; }
void mp5_gcart_patch_hsf_bitmap(HSFBITMAP* bmp) { (void) bmp; }
void mp5_gcart_patch_hsf(HSFDATA* h) { (void) h; }
#endif
