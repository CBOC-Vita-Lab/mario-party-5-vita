/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "port/test_env.h"
#include "prompts.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "game/memory.h"
#include "controls_layout.h"
#include "padworld.h"
#include "mp5_settings.h"
#include "glyphs_data.inc"

#ifdef BYTESWAPPING   /* every native build: the animation tables are separate native-endian copies we may edit */

/* icon bank (message code {14:bank+1}) -> the GameCube role it shows; -1 keeps the original art (D-pad, arrows, star, coin, wait arrow) */
static const signed char kBankRole[20] = {
    GCB_STICK, -1, GCB_A, GCB_B, GCB_X, GCB_Y, GCB_R, GCB_R, GCB_L, GCB_L,
    GCB_CSTICK, GCB_Z, GCB_START, -1, -1, -1, -1, -1, -1, -1
};

#define MP5_TAG_ICON 0x76500001u   /* memory tags of the glyph copies (HuMemDirectFreeNum) */
#define MP5_TAG_BTN  0x76500002u
#define MP5_TAG_WORK 0x76500003u

/* The GX layer maps only game memory (MEM1) for the GPU: pictures given to GX must live in a game heap, not in the executable's data.  Copies are
 * big-endian bytes like the file data, flushed so the renderer sees them as written. */
static const void* gx_copy(const void* src, int n, unsigned tag)
{
    void* p = HuMemDirectMallocNum(HEAP_HEAP, (s32) n, tag);
    if (!p) return NULL;
    memcpy(p, src, (size_t) n);
    DCFlushRange(p, (u32) n);
    return p;
}

static const MP5GlyphData* glyph_find(int vs)
{
    unsigned i;
    for (i = 0; i < sizeof kGlyphData / sizeof kGlyphData[0]; i++)
        if (kGlyphData[i].vs == vs) return &kGlyphData[i];
    return NULL;
}

void mp5_prompts_patch_icons(ANIMDATA* anim, s16* w, s16* cx)
{
    int b;
    int layout = mp5s_get(MP5S_LAYOUT), rear = mp5s_get(MP5S_REAR);
    if (!anim || anim->bankNum < 20) return;
    if (MP5_TEST_ENV("MP5_NO_VITA_GLYPHS")) return;     /* debug: the original GameCube pictures */
    HuMemDirectFreeNum(HEAP_HEAP, MP5_TAG_ICON);       /* the copies of an earlier patch (layout changed in Settings): every bank is re-pointed below */
    for (b = 0; b < 20; b++) {
        const MP5GlyphData* g;
        ANIMPAT* pat;
        ANIMLAYER* layer;
        ANIMBMP* bmp;
        int gw, i;
        if (kBankRole[b] < 0) continue;
        g = glyph_find(mp5_layout_source(layout, rear, kBankRole[b]));
        if (!g) continue;
        if (anim->bank[b].timeNum < 1) continue;
        pat = &anim->pat[anim->bank[b].frame[0].pat];
        if (pat->layerNum < 1) continue;
        layer = &pat->layer[0];
        bmp = &anim->bmp[layer->bmpNo];
        gw = g->w;
        if (MP5_TEST_ENV("MP5_PROMPT_LOG")) fprintf(stderr, "[prompts] icon {14:%d} -> %s (%d px)\n", b + 1, mp5_vs_name(g->vs), gw);
        {   /* file-backed data is never freed (no ANIM_BMP_ALLOC); the copies belong to MP5_TAG_ICON */
            const void* img = gx_copy(g->img, g->img_size, MP5_TAG_ICON);
            const void* pal = gx_copy(g->pal, 400, MP5_TAG_ICON);
            if (!img || !pal) continue;
            bmp->data = (void*) img;
            bmp->palData = (void*) pal;
        }
        bmp->palNum = g->pal_n;
        bmp->sizeX = (s16) gw;
        bmp->sizeY = 24;
        bmp->dataSize = (u32) g->img_size;
        layer->sizeX = (s16) gw;
        layer->sizeY = 24;
        layer->vtx[0] = 0;  layer->vtx[1] = 0;
        layer->vtx[2] = (s16) gw; layer->vtx[3] = 0;
        layer->vtx[4] = (s16) gw; layer->vtx[5] = 24;
        layer->vtx[6] = 0;  layer->vtx[7] = 24;
        pat->sizeX = (s16) gw;
        pat->sizeY = 24;
        pat->centerX = (s16) (gw / 2);
        i = (gw == 24) ? 20 : gw - 2;
        if (w) w[b] = (s16) i;
        if (cx) cx[b] = (s16) (i / 2);
    }
}

static const unsigned char* glyph64_find(int vs)       /* the copy in game memory, made on first use and kept */
{
    static const unsigned char* copy[VS_COUNT];
    unsigned i;
    for (i = 0; i < sizeof kGlyph64 / sizeof kGlyph64[0]; i++) {
        if (kGlyph64[i].vs == vs) {
            if (!copy[vs]) copy[vs] = (const unsigned char*) gx_copy(kGlyph64[i].img, 8192, MP5_TAG_BTN);
            return copy[vs];
        }
    }
    return NULL;
}

/* The bean button of pot X and the round one of the pots A and B sit on the same square of their textures (centre and radius in texels of 128),
 * and the other two pots' buttons span +-48.8 by +-52 units around y = 149 (from the disc's m561 models). */
#define POT_U 102.5f
#define POT_V 27.0f
#define POT_R 22.7f
#define POT_EDGES 512

static int pot_corners(const HSFFACE* f, const HSFFACEINDEX** c)     /* the corners of a face's triangles, three per triangle */
{
    int kind = f->type & HSF_FACE_MASK, n = 0, i;
    if (kind == HSF_FACE_TRI || kind == HSF_FACE_QUAD) {
        c[n++] = &f->index[0]; c[n++] = &f->index[2]; c[n++] = &f->index[1];
        if (kind == HSF_FACE_QUAD) { c[n++] = &f->index[1]; c[n++] = &f->index[2]; c[n++] = &f->index[3]; }
    } else if (kind == HSF_FACE_TRISTRIP) {
        const HSFFACEINDEX* v[3];
        v[0] = &f->strip.index[0]; v[1] = &f->strip.index[1]; v[2] = &f->strip.index[2];
        for (i = 0; i <= (int) f->strip.count && n + 3 <= 96; i++) {
            c[n++] = v[0]; c[n++] = v[1]; c[n++] = v[2];
            if (i < (int) f->strip.count) { v[0] = v[1]; v[1] = v[2]; v[2] = &f->strip.data[i]; }
        }
    }
    return n;
}

static int pot_button_tri(const HuVec2f* st, const HSFFACEINDEX* const* c)
{
    int i;
    for (i = 0; i < 3; i++) {
        float du = st[c[i]->st].x * 128.f - POT_U, dv = st[c[i]->st].y * 128.f - POT_V;
        if (du * du + dv * dv > 27.f * 27.f) return 0;
    }
    return 1;
}

/* a point of the bean (texels from its centre) as a point of the unit disc */
static void pot_round(float du, float dv, const float (*e)[4], int ne, float* rx, float* ry)
{
    float d = sqrtf(du * du + dv * dv), dx, dy, far_ = 0.f;
    int k;
    *rx = *ry = 0.f;
    if (d < 1e-3f) return;
    dx = du / d; dy = dv / d;
    for (k = 0; k < ne; k++) {                       /* where the ray from the centre leaves the outline */
        float ex = e[k][2] - e[k][0], ey = e[k][3] - e[k][1], den = dx * ey - dy * ex, t, s;
        if (fabsf(den) < 1e-6f) continue;
        t = (e[k][0] * ey - e[k][1] * ex) / den;
        s = (e[k][0] * dy - e[k][1] * dx) / den;
        if (s >= -0.01f && s <= 1.01f && t > far_) far_ = t;
    }
    d = far_ > 0.f && d < far_ ? d / far_ : 1.f;
    *rx = dx * d; *ry = dy * d;
}

void mp5_prompts_patch_hsf_shape(HSFDATA* h)
{
    const HSFFACEINDEX* c[96];
    int o, i, j, k, has = 0;
    const char* e = MP5_TEST_ENV("MP5_PAD_WORLD");
    if ((e && e[0] == '0') || MP5_TEST_ENV("MP5_NO_VITA_GLYPHS")) return;
    if (!h || !h->object || !h->bitmap || !h->attribute) return;
    for (i = 0; i < h->bitmapNum; i++)
        if (h->bitmap[i].name && strcmp(h->bitmap[i].name, "tubo_X") == 0) has = 1;
    if (!has) return;
    for (o = 0; o < h->objectNum; o++) {
        HSFOBJECT* obj = &h->object[o];
        HSFMESH* m = &obj->mesh;
        HSFFACE* face;
        HuVecF* vtx;
        HuVec2f *st, *st0;
        u8 *vdone, *stuse;
        static int pairs[POT_EDGES][3];              /* st index a, st index b, how many triangles */
        static float edge[POT_EDGES][4];
        int ne = 0, npair = 0, nst, nv;
        float lo[2] = { 1e9f, 1e9f }, hi[2] = { -1e9f, -1e9f }, cu, cv;
        if (obj->type != HSF_OBJ_MESH || !m->face || !m->vertex || !m->st || !m->material) continue;
        face = (HSFFACE*) m->face->data; vtx = (HuVecF*) m->vertex->data; st = (HuVec2f*) m->st->data;
        nv = m->vertex->count; nst = m->st->count;
        st0 = (HuVec2f*) HuMemDirectMallocNum(HEAP_HEAP, nst * (s32) sizeof(HuVec2f) + nv + nst, MP5_TAG_WORK);
        if (!st0) return;
        memcpy(st0, st, (size_t) nst * sizeof(HuVec2f));
        vdone = (u8*) (st0 + nst); stuse = vdone + nv;
        memset(vdone, 0, (size_t) (nv + nst));
        /* which faces are the button: textured with the pot picture, all corners inside the button's square.  stuse 1 = button, 2 = also elsewhere */
        for (i = 0; i < m->face->count; i++) {
            HSFMATERIAL* mat = &m->material[face[i].mat & 0xFFF];
            HSFBITMAP* bm = mat->attrNum ? h->attribute[mat->attr[0]].bitmap : NULL;
            int pot = bm && bm->name && strncmp(bm->name, "tubo_", 5) == 0;
            int n = pot_corners(&face[i], c);
            for (j = 0; j + 3 <= n; j += 3) {
                int btn = pot && pot_button_tri(st0, &c[j]);
                for (k = 0; k < 3; k++) {
                    int s = c[j + k]->st;
                    stuse[s] |= btn ? 1 : 2;
                    if (!btn) continue;
                    {
                        float u = st0[s].x * 128.f, v = st0[s].y * 128.f;
                        if (u < lo[0]) lo[0] = u;
                        if (u > hi[0]) hi[0] = u;
                        if (v < lo[1]) lo[1] = v;
                        if (v > hi[1]) hi[1] = v;
                    }
                }
                if (!btn) continue;
                for (k = 0; k < 3; k++) {            /* edges: those of only one triangle are the outline */
                    int a = c[j + k]->st, b = c[j + (k + 1) % 3]->st, p;
                    if (a > b) { int t = a; a = b; b = t; }
                    if (a == b) continue;
                    for (p = 0; p < npair && (pairs[p][0] != a || pairs[p][1] != b); p++) {}
                    if (p == npair) { if (npair == POT_EDGES) continue; pairs[p][0] = a; pairs[p][1] = b; pairs[p][2] = 0; npair++; }
                    pairs[p][2]++;
                }
            }
        }
        if (npair) {
            cu = (lo[0] + hi[0]) * .5f; cv = (lo[1] + hi[1]) * .5f;
            for (i = 0; i < npair; i++)
                if (pairs[i][2] == 1) {
                    edge[ne][0] = st0[pairs[i][0]].x * 128.f - cu; edge[ne][1] = st0[pairs[i][0]].y * 128.f - cv;
                    edge[ne][2] = st0[pairs[i][1]].x * 128.f - cu; edge[ne][3] = st0[pairs[i][1]].y * 128.f - cv;
                    ne++;
                }
            for (i = 0; i < m->face->count; i++) {
                int n = pot_corners(&face[i], c);
                for (j = 0; j + 3 <= n; j += 3) {
                    if (!pot_button_tri(st0, &c[j])) continue;
                    for (k = 0; k < 3; k++) {
                        int s = c[j + k]->st, v = c[j + k]->vertex;
                        float rx, ry;
                        if (vdone[v]) continue;
                        vdone[v] = 1;
                        pot_round(st0[s].x * 128.f - cu, st0[s].y * 128.f - cv, (const float (*)[4]) edge, ne, &rx, &ry);
                        vtx[v].x = rx * 48.8f;
                        vtx[v].y = 149.f - ry * 52.f;
                    }
                }
            }
            for (i = 0; i < nst; i++) {
                float rx, ry;
                if (stuse[i] != 1) continue;
                pot_round(st0[i].x * 128.f - cu, st0[i].y * 128.f - cv, (const float (*)[4]) edge, ne, &rx, &ry);
                st[i].x = (POT_U + rx * POT_R) / 128.f;
                st[i].y = (POT_V + ry * POT_R) / 128.f;
            }
            DCFlushRange(vtx, (u32) (nv * sizeof(HuVecF)));
            DCFlushRange(st, (u32) (nst * sizeof(HuVec2f)));
            if (MP5_TEST_ENV("MP5_PROMPT_LOG")) fprintf(stderr, "[prompts] pot X button made round (%d outline edges)\n", ne);
        }
        HuMemDirectFree(st0);
    }
}

void mp5_prompts_patch_hsf_bitmap(HSFBITMAP* bmp)
{
    static const struct { char letter; signed char role; } kBtn[] = {
        { 'A', GCB_A }, { 'B', GCB_B }, { 'X', GCB_X }, { 'Y', GCB_Y }, { 'L', GCB_L }, { 'R', GCB_R }
    };
    const char* n = bmp ? bmp->name : NULL;
    unsigned i;
    if (MP5_TEST_ENV("MP5_NO_VITA_GLYPHS")) return;
    if (!n || strncmp(n, "button_", 7) != 0 || n[7] == 0 || n[8] != 0) return;
    if (bmp->sizeX != 64 || bmp->sizeY != 64 || bmp->dataFmt != HSF_BMPFMT_RGB565) return;
    for (i = 0; i < sizeof kBtn / sizeof kBtn[0]; i++) {
        if (kBtn[i].letter == n[7]) {
            const unsigned char* g = glyph64_find(mp5_layout_source(mp5s_get(MP5S_LAYOUT), mp5s_get(MP5S_REAR), kBtn[i].role));
            if (MP5_TEST_ENV("MP5_PROMPT_LOG")) fprintf(stderr, "[prompts] 3D button %s -> %s\n", n, mp5_vs_name(mp5_layout_source(mp5s_get(MP5S_LAYOUT), mp5s_get(MP5S_REAR), kBtn[i].role)));
            if (g) bmp->data = (void*) g;      /* static, big-endian GameCube tile order like the file data; never freed with the model */
            return;
        }
    }
}

/* Button letters inside the models of m508 / m544 / m545 / m561 (padworld.c).  The new picture is allocated with the model's own malloc number,
 * so it goes away with the model.  GameCube-pad role L / R on the Vita's L / R keeps the original letter.  MP5_PAD_WORLD=0: original textures. */
void mp5_prompts_patch_hsf_world(HSFBITMAP* bmp, u32 mallocNo)
{
    const mp5_pw_tex* t;
    const char* e;
    const u8 *src, *pal = NULL;
    u8 *out, *work;
    int vs[6], i, any = 0, fmt, size;
    if (!bmp || !bmp->data || !(t = mp5_padworld_find(bmp->name, bmp->sizeX, bmp->sizeY))) return;
    e = MP5_TEST_ENV("MP5_PAD_WORLD");
    if ((e && e[0] == '0') || MP5_TEST_ENV("MP5_NO_VITA_GLYPHS")) return;
    for (i = 0; i < t->n; i++) {
        int role = t->s[i].role;
        vs[i] = mp5_layout_source(mp5s_get(MP5S_LAYOUT), mp5s_get(MP5S_REAR), role);
        if ((role == GCB_L && vs[i] == VS_L) || (role == GCB_R && vs[i] == VS_R)) vs[i] = VS_NONE;
        if (vs[i] != VS_NONE) any = 1;
    }
    if (!any) return;
    if (bmp->dataFmt == HSF_BMPFMT_CI_RGB565 || bmp->dataFmt == HSF_BMPFMT_CI_RGB5A3) pal = (const u8*) bmp->palData;
    src = (const u8*) bmp->data;
    size = mp5_padworld_size(t->w, t->h);
    out = (u8*) HuMemDirectMallocNum(HEAP_MODEL, size, mallocNo);
    work = (u8*) HuMemDirectMallocNum(HEAP_HEAP, t->w * t->h * 4, MP5_TAG_WORK);
    fmt = (out && work) ? mp5_padworld_paint(t, bmp->dataFmt, bmp->pixSize, src, pal, bmp->palSize, vs, out, work) : -1;
    if (work) HuMemDirectFree(work);
    if (fmt < 0) {
        if (out) HuMemDirectFree(out);
        return;
    }
    DCFlushRange(out, (u32) size);
    bmp->data = out;
    bmp->palData = NULL;
    bmp->dataFmt = (u8) fmt;
    bmp->pixSize = 16;
    bmp->palSize = 0;
    if (MP5_TEST_ENV("MP5_PROMPT_LOG")) fprintf(stderr, "[prompts] model texture %s: %s\n", t->name, mp5_vs_name(vs[0]));
}

void mp5_prompts_patch_ab_discs(ANIMDATA* anim)
{
    ANIMBMP* bmp;
    const char* e = MP5_TEST_ENV("MP5_PAD_WORLD");
    u8 *out, *work;
    int va, vb;
    if ((e && e[0] == '0') || MP5_TEST_ENV("MP5_NO_VITA_GLYPHS") || !anim || anim->bmpNum < 1) return;
    bmp = &anim->bmp[0];
    if (bmp->sizeX != 64 || bmp->sizeY != 384 || (bmp->dataFmt & ANIM_BMP_FMTMASK) != ANIM_BMP_RGB5A3 || !bmp->data) return;
    va = mp5_layout_source(mp5s_get(MP5S_LAYOUT), mp5s_get(MP5S_REAR), GCB_A);
    vb = mp5_layout_source(mp5s_get(MP5S_LAYOUT), mp5s_get(MP5S_REAR), GCB_B);
    out = (u8*) HuMemDirectMallocNum(HEAP_HEAP, 64 * 384 * 2, MP5_TAG_WORK);
    work = (u8*) HuMemDirectMallocNum(HEAP_HEAP, 64 * 384 * 4, MP5_TAG_WORK);
    if (out && work && mp5_padworld_discs((u8*) bmp->data, va, vb, out, work) == 0) {
        DCFlushRange(bmp->data, 64 * 384 * 2);
        if (MP5_TEST_ENV("MP5_PROMPT_LOG")) fprintf(stderr, "[prompts] A/B discs -> %s / %s\n", mp5_vs_name(va), mp5_vs_name(vb));
    }
    if (work) HuMemDirectFree(work);
    if (out) HuMemDirectFree(out);
}

/* RGB5A3 pixel (x, y) of a w-pixel-wide GameCube texture (4x4 tiles of 16-bit big-endian words) */
static unsigned char* t5a3(unsigned char* data, int w, int x, int y)
{
    return data + (((y >> 2) * ((w + 3) >> 2) + (x >> 2)) * 16 + (y & 3) * 4 + (x & 3)) * 2;
}

static void help_paint(unsigned char* data, int w, int ex, int ey, int ew, int eh, const unsigned short* pill, int px, int py, int pw, int ph)
{
    int x, y;
    for (y = ey; y < ey + eh; y++) {
        for (x = ex; x < ex + ew; x++) {          /* erase the old button, only where the bubble is opaque */
            unsigned char* q = t5a3(data, w, x, y);
            unsigned v = (q[0] << 8) | q[1];
            if ((v & 0x8000) || ((v >> 12) & 7) >= 4) { q[0] = 0xFF; q[1] = 0xF9; }   /* cream (246,255,205) */
        }
    }
    for (y = 0; y < ph; y++) {
        for (x = 0; x < pw; x++) {
            unsigned char* q = t5a3(data, w, px + x, py + y);
            unsigned v = (q[0] << 8) | q[1];
            if ((v & 0x8000) || ((v >> 12) & 7) >= 4) { q[0] = (unsigned char) (pill[y * pw + x] >> 8); q[1] = (unsigned char) pill[y * pw + x]; }
        }
    }
}

void mp5_prompts_patch_inst_help(ANIMDATA* anim)
{
    ANIMBMP* bmp;
    unsigned char* d;
    int z;
    if (MP5_TEST_ENV("MP5_NO_VITA_GLYPHS") || !anim || anim->bmpNum < 1) return;
    bmp = &anim->bmp[0];
    if (bmp->sizeX != 178 || (bmp->sizeY != 100 && bmp->sizeY != 122) || !bmp->data) return;
    d = (unsigned char*) bmp->data;
    const int dy = bmp->sizeY - 100;
    z = mp5_layout_source(mp5s_get(MP5S_LAYOUT), mp5s_get(MP5S_REAR), GCB_Z);
    help_paint(d, 178, 38, 60 + dy, 27, 21, z == VS_REAR ? help_REAR : help_SELECT, 31, 62 + dy, 38, 16);
    help_paint(d, 178, 116, 27 + dy, 24, 22, help_START, 113, 30 + dy, 28, 16);
    if (MP5_TEST_ENV("MP5_PROMPT_LOG")) fprintf(stderr, "[prompts] help bubble: Z -> %s, START -> Start\n", z == VS_REAR ? "Rear Touch" : "Select");
}

/* RGB5A3 -> 8 bit colour, alpha 0..7 */
static void a3_get(int c, int* r, int* g, int* b, int* a)
{
    if (c & 0x8000) { *r = (c >> 10 & 31) << 3; *g = (c >> 5 & 31) << 3; *b = (c & 31) << 3; *a = 7; }
    else { *r = (c >> 8 & 15) * 17; *g = (c >> 4 & 15) * 17; *b = (c & 15) * 17; *a = c >> 12 & 7; }
}

/* The practice banner (GAMEMES_ANM_practiceExit, 320x42, format 1: 4x4 tiles of RGB5A3): the purple Z between PRACTICE and BACK becomes the Vita
 * button.  Painting it twice gives the same picture. */
void mp5_prompts_patch_practice(ANIMDATA* anim)
{
    enum { W = 320, X0 = 177, X1 = 217, Y0 = 10, Y1 = 34 };
    const MP5GlyphData* g;
    ANIMBMP* bmp;
    unsigned char* d;
    int x, y, bg;
    if (MP5_TEST_ENV("MP5_NO_VITA_GLYPHS") || !anim || anim->bmpNum < 1) return;
    bmp = &anim->bmp[0];
    if (bmp->sizeX != W || bmp->sizeY != 42 || (bmp->dataFmt & ANIM_BMP_FMTMASK) != 1 || !bmp->data) return;
    g = glyph_find(mp5_layout_source(mp5s_get(MP5S_LAYOUT), mp5s_get(MP5S_REAR), GCB_Z));
    if (!g) return;
    d = (unsigned char*) bmp->data;
#define PX(x, y) (((y) / 4 * (W / 4) + (x) / 4) * 32 + ((y) % 4 * 4 + (x) % 4) * 2)
    bg = d[PX(170, 20)] << 8 | d[PX(170, 20) + 1];                       /* the plain ground beside it */
    for (y = Y0; y < Y1; y++) for (x = X0; x < X1; x++) {
        const int gx = x - (X0 + (X1 - X0 - g->w) / 2), gy = y - Y0;
        int c = bg;
        if (gx >= 0 && gx < g->w && gy < 24) {
            const int i = g->img[(gy / 4 * (g->w / 8) + gx / 8) * 32 + gy % 4 * 8 + gx % 8];
            int r, gr, b, a, r2, g2, b2, a2;
            a3_get(bg, &r, &gr, &b, &a);
            a3_get(g->pal[i * 2] << 8 | g->pal[i * 2 + 1], &r2, &g2, &b2, &a2);
            if (a2) {
                r += (r2 - r) * a2 / 7; gr += (g2 - gr) * a2 / 7; b += (b2 - b) * a2 / 7; a += (7 - a) * a2 / 7;
                c = a >= 7 ? 0x8000 | (r >> 3) << 10 | (gr >> 3) << 5 | b >> 3 : a << 12 | (r >> 4) << 8 | (gr >> 4) << 4 | b >> 4;
            }
        }
        d[PX(x, y)] = (unsigned char) (c >> 8); d[PX(x, y) + 1] = (unsigned char) c;
    }
#undef PX
    DCFlushRange(d, (u32) bmp->dataSize);
}

#else
void mp5_prompts_patch_icons(ANIMDATA* anim, s16* w, s16* cx) { (void) anim; (void) w; (void) cx; }
void mp5_prompts_patch_inst_help(ANIMDATA* anim) { (void) anim; }
void mp5_prompts_patch_practice(ANIMDATA* anim) { (void) anim; }
void mp5_prompts_patch_hsf_bitmap(HSFBITMAP* bmp) { (void) bmp; }
void mp5_prompts_patch_hsf_world(HSFBITMAP* bmp, u32 mallocNo) { (void) bmp; (void) mallocNo; }
void mp5_prompts_patch_hsf_shape(HSFDATA* hsf) { (void) hsf; }
void mp5_prompts_patch_ab_discs(ANIMDATA* anim) { (void) anim; }
#endif
