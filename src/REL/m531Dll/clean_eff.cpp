#include <stdio.h>
#include <string.h>
#include "REL/m531Dll.h"
// TODO(shared header): memmove is not declared in string.h
#ifndef TARGET_PC
extern "C" void *memmove(void *dst, const void *src, unsigned long n);
#endif
#include "REL/m501/stdvec.h"
#include "game/data.h"

extern "C" {
#include "game/audio.h"
}

#define _MATH_H
#pragma inline_max_size(2000)
#pragma inline_max_total_size(30000)
extern "C" {
double sin(double);
double cos(double);
double atan(double);
}

static unsigned long lbl_1_data_49C = 0;
MG_SPEC CCleanMan *CSingleton<CCleanMan>::ms_pointer MG_SPEC_INIT;

// STRUCT-DIFF HARMLESS: ctor/dtor of CCleanMan/CSingleton differ from the original only in the ms_pointer bss symbol (bss:1c) and register naming.
CCleanMan::CCleanMan(OMOBJMAN *objman)
    : CSingleton<CCleanMan>(this)
{
    m_clean0.m_ptr = 0;
    m_clean1.m_ptr = 0;
    m_clean0.reset(new CClean(objman, -525.0f, -125.0f, -230.0f, 610.0f));
    m_clean1.reset(new CClean(objman, 125.0f, 525.0f, -230.0f, 610.0f));
    m_clean1.get()->setBlend(1.0f);
}


CCleanMan::~CCleanMan()
{
}

int CCleanMan::compare(u8 mode)
{
    int a = (int)(100.0f * m_clean0.get()->getRatio());
    int b = (int)(100.0f * m_clean1.get()->getRatio());
    if (mode != 0) {
        if (a > b) {
            return 0;
        }
        if (a < b) {
            return 1;
        }
        return 2;
    }
    if (a >= 100 && b < 100) {
        return 0;
    }
    if (b >= 100 && a < 100) {
        return 1;
    }
    return 2;
}

CClean *CCleanMan::getObj(int idx)
{
    switch (idx) {
    case 0:
        return m_clean0.get();
    case 1:
        return m_clean1.get();
    default:
        return m_clean0.get();
    }
}

CClean::CClean(OMOBJMAN *objman, float minX, float maxX, float minZ, float maxZ)
    : CHookEffect(objman, 2, 5, 1),
      m_total(0x4000),
      m_level(16.0f),
      m_dirty(0),
      m_count(0),
      m_minX(minX),
      m_maxX(maxX),
      m_minZ(minZ),
      m_maxZ(maxZ),
      m_blend(0.0f),
      m_brushR(65.0f),
      m_brushW(0),
      m_brushH(0),
      m_uvX(0.0f),
      m_uvY(0.0f),
      m_seNo((minX < 0.0f) ? 0x7A8 : 0x7A9),
      m_seId(-1),
      m_phase((minX < 0.0f) ? 0 : 5),
      m_tick(0)
{
    // NONMATCHING: the original has a redundant frsp after each of these float expressions (2 insts)
    m_centerX = (minX + maxX) * 0.5f;
    m_centerY = 0.0f;
    m_centerZ = 0.75f * minZ + 0.25f * maxZ;
    initGrid();
    initDetail();
    loadSprite();
}

// VARS OK / harmless: only the vtable symbol (original lives in object_setup .data) differs.
CClean::~CClean()
{
    seStop();
}

void CClean::initGrid()
{
    int cnt;
    float *p;
    float y, x;
    p = &m_grid[0][0];
    cnt = 0;
    for (y = -1.4921875f; y < 0.5f; y += 0.015625f) {
        for (x = -0.9921875f; x < 1.0; x += 0.015625f) {
            float d;
            float r;
            float v;
            float t;
            double v1;
            double v2;
            float w;
            float q;
            float a;
            float ang;
            float dd;
            float xx;
            if (y < 0.0f) {
                t = y / -1.5f;
            } else {
                t = y / 0.5f;
            }
            d = t;
            q = x / d;
            a = (float)atan(q);
            ang = a;
            w = 14.0f * ang;
            dd = d * d;
            xx = x * x;
            r = (float)(0.05 * sin(w) + 1.05 * (xx + dd));
            if (r < 1.0f) {
                if (r <= 1.0 - 0.08f) {
                    v1 = 240.0;
                } else {
                    v1 = 240.0 * cos(1.5707963267948966 * ((r - (1.0 - 0.08f)) / 0.08f));
                }
                v2 = v1;
            } else {
                v2 = 0.0;
            }
            v = (float)v2;
            if (v >= m_level) {
                cnt++;
            }
            *p = v;
            p++;
        }
    }
    m_count = cnt;
    GXInitTexObj(&m_texObj0, m_tex0, 128, 128, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
}

// VARS OK: logic identical; only a callee-saved register is swapped (r30/r31) in one loop.
void CClean::initDetail()
{
    int i, j;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 16; j++) {
            int ofs2;
            int ofs;
            float fx;
            float fy;
            float ang;
            float yy;
            float xx;
            ofs = ((j & 3) + ((i & 3) * 4 + (j >> 2) * 16 + (i >> 2) * 4 * 16)) * 2;
            ofs2 = ofs;
            fx = (float)(j * 2) * 0.0625f - 1.0f;
            fy = (float)(i * 2) * 0.03125f - 1.0f;
            yy = fy * fy;
            xx = fx * fx;
            ang = (float)(9.42477796076938 * (xx + yy));
            m_tex1[ofs2] = 128.0 + 24.0 * sin(ang);
            m_tex1[ofs2 + 1] = 128.0 + 48.0 * cos(ang);
        }
    }
    DCFlushRange(m_tex1, 0x400);
    GXInitTexObj(&m_texObj1, m_tex1, 16, 32, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
}

void CClean::loadSprite()
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x590005, 0x10000000, HEAP_MODEL));
}

// packs a 8x4 block of the grid into an I8 texture tile; returns the number of fully clean texels
typedef u64 CCleanTile;

static int fn_1_E5A4(CCleanTile *&dst, float *src, int stride, int level)
{
    int cnt = 0;
    int row, col;
    for (row = 0; row < 4; row++) {
        CCleanTile tile;
        for (col = 0; col < 8; col++) {
            float f = src[col];
            ((s8 *)&tile)[col] = (s8)f;
            cnt += (f >= (float)level) ? 1 : 0;
        }
        *dst = tile;
        src += stride;
        dst += 1;
    }
    return cnt;
}

void CClean::updateTexture()
{
    if (m_phase == 4) {
        int y, x;
        CCleanTile *dst = (CCleanTile *)m_tex0;
        int total = 0;
        for (y = 0; y < 128; y += 4) {
            for (x = 0; x < 128; x += 8) {
                total += fn_1_E5A4(dst, &m_grid[y][x], 128, (int)m_level);
            }
        }
        DCFlushRangeNoSync(m_tex0, 0x4000);
        m_count = total;
    }
}

static inline int clampGrid(int v)
{
    if (v < 0) {
        return 0;
    }
    if (v > 127) {
        return 127;
    }
    return v;
}

// converts a world position to a grid cell; returns 1 when the cell had to be clamped
int CClean::posToGrid(HuVecF *pos, int *gx, int *gy)
{
    float dx = m_maxX - m_minX;
    float dz = m_maxZ - m_minZ;
    float px = pos->x - m_minX;
    float pz = pos->z - m_minZ;
    u8 ret, out, a, b;
    *gx = (int)((128.0f * px) / dx);
    *gy = (int)((128.0f * pz) / dz);
    out = 1;
    a = 1;
    b = 1;
    if (*gx >= 0 && *gx < 128) {
        b = 0;
    }
    if (b == 0 && *gy >= 0) {
        a = 0;
    }
    if (a == 0 && *gy < 128) {
        out = 0;
    }
    ret = out;
    if (ret != 0) {
        *gx = clampGrid(*gx);
        *gy = clampGrid(*gy);
    }
    return ret;
}

static inline float fmin0_(float a, float b)
{
    return (a < b) ? a : b;
}

static inline float fminf_(float a, float b)
{
    return fmin0_(a, b);
}

static inline float fmax0_(float a, float b)
{
    return (a > b) ? a : b;
}

static inline float fmaxf_(float a, float b)
{
    return fmax0_(a, b);
}

static inline int imin0_(const int &a, const int &b)
{
    return (a < b) ? a : b;
}

static inline int imin1_(const int &a, const int &b)
{
    return imin0_(a, b);
}

static inline int imin_(int a, int b)
{
    return imin1_(a, b);
}

// structdiff: STRUCT OK (register allocation differs only: the original keeps one more float live)
void CClean::makeBrush(float radius)
{
    if (m_brush.size() == 0 || m_brushR != radius) {
        HuVecF p = { 0.0f, 0.0f, 0.0f };
        int w, h;
        p.x = m_minX + radius;
        p.z = m_minZ + radius;
        posToGrid(&p, &w, &h);
        w &= ~1;
        if (w < 2 || h < 2) {
            m_brush.m_size = 0;
            m_brushR = 0.0f;
            m_brushW = 0;
            m_brushH = 0;
        } else {
            float *q;
            float fy, fx;
            float sx, sy;
            int area = w * h;
            m_brush.resize(area, lbl_1_data_49C);
            q = m_brush.begin();
            sx = (float)(2.0 / (double)w);
            sy = (float)(2.0 / (double)h);
            for (fy = (float)(-1.0 + (double)sy * 0.5); fy < 1.0; fy += sy) {
                for (fx = (float)(-1.0 + (double)sx * 0.5); fx < 1.0; fx += sx) {
                    float d;
                    float c;
                    float v;
                    float yy = fy * fy;
                    float xx = fx * fx;
                    d = xx + yy;
                    c = fminf_(d, 1.0f);
                    v = 1.0f - c;
                    *q = v;
                    q++;
                }
            }
            m_brushR = radius;
            m_brushW = w;
            m_brushH = h;
        }
    }
}

struct CCleanPair {
    float a;
    float b;
};

struct CCleanBits {
    u32 a;
    u32 b;
};

// VARS OK: logic identical; only float register allocation (f25/f31) differs.
void CClean::paint(HuVecF *pos, float size, float amount)
{
    if (m_phase == 0) {
        double fa = __fabs((double)size);
        int x0, y0, x1, y1;
        int ww, hh;
        float *grid;
        float *brush;
        u8 changed;
        int i, j;
        size = (float)fa;
        makeBrush(size);
        HuVecF lo = { 0.0f, 0.0f, 0.0f };
        lo.x = pos->x - 0.5f * size;
        lo.z = pos->z - 0.5f * size;
        HuVecF hi = { 0.0f, 0.0f, 0.0f };
        hi.x = pos->x + 0.5f * size;
        hi.z = pos->z + 0.5f * size;
        posToGrid(&lo, &x0, &y0);
        posToGrid(&hi, &x1, &y1);
        if (x0 == x1 || y0 == y1) {
            return;
        }
        ww = imin_(x1 - x0 + 1, m_brushW) & ~1;
        hh = imin_(y1 - y0 + 1, m_brushH);
        grid = &m_grid[y0][x0];
        brush = m_brush.begin();
        if (ww < m_brushW && x0 == 0) {
            brush += m_brushW - ww;
        }
        if (hh < m_brushH && y0 == 0) {
            brush += m_brushW * (m_brushH - hh);
        }
        changed = 0;
        for (i = 0; i < hh; i++) {
            for (j = 0; j < ww; j += 2) {
                float old = grid[j];
                float nxt = grid[j + 1];
                CCleanPair pair = { 0.0f, 0.0f };
                float v0 = old + amount * brush[j];
                float t;
                float v1;
                float s;
                if (v0 < 0.0f) {
                    t = 0.0f;
                } else if (v0 > 255.0f) {
                    t = 255.0f;
                } else {
                    t = v0;
                }
                pair.a = t;
                v1 = nxt + amount * brush[j + 1];
                if (v1 < 0.0f) {
                    s = 0.0f;
                } else if (v1 > 255.0f) {
                    s = 255.0f;
                } else {
                    s = v1;
                }
                pair.b = s;
                *(u64 *)(grid + j) = *(u64 *)&pair;
                if (old != pair.a || old != pair.b) {
                    changed = 1;
                }
            }
            brush += m_brushW;
            grid += 128;
        }
        m_dirty = changed;
    }
}

void CClean::dirty(HuVecF *pos, float size)
{
    paint(pos, size, 32.0f);
}

void CClean::wipe(HuVecF *pos, float size)
{
    paint(pos, size, -160.0f);
}

void CClean::setCenter(HuVecF *pos)
{
    m_centerX = pos->x;
    m_centerY = pos->y;
    m_centerZ = pos->z;
}

void CClean::setBlend(float val)
{
    float v;
    if (val < 0.0f) {
        v = 0.0f;
    } else if (val > 1.0f) {
        v = 1.0f;
    } else {
        v = val;
    }
    m_blend = v;
}

float CClean::getRatio()
{
    return 1.0f - (float)m_count / (float)m_total;
}

float CClean::getAreaRatio(HuVecF *a, HuVecF *b)
{
    double minZ = fminf_(a->z, b->z);
    double minX = fminf_(a->x, b->x);
    HuVecF lo;
    double maxZ;
    double maxX;
    HuVecF hi;
    int x0, y0, x1, y1;
    int i, j;
    float area, left;
    lo.x = minX;
    lo.y = 0.0f;
    lo.z = minZ;
    maxZ = fmaxf_(a->z, b->z);
    maxX = fmaxf_(a->x, b->x);
    hi.x = maxX;
    hi.y = 0.0f;
    hi.z = maxZ;
    posToGrid(&lo, &x0, &y0);
    posToGrid(&hi, &x1, &y1);
    if (x0 == x1 || y0 == y1) {
        return 1.0f;
    }
    area = (float)((x1 - x0) * (y1 - y0));
    left = area;
    for (i = y0; i < y1; i++) {
        for (j = x0; j < x1; j++) {
            left -= (float)((m_grid[i][j] < m_level) ? 0 : 1);
        }
    }
    return left / area;
}

void CClean::erode()
{
    if (m_phase == 2) {
        float v, lt, rt, ut, dt, mx, rate, l, r, u, d, nv, nv2;
        int y, x;
        float *p;
        int cnt;
        rate = 3.1875f;
        cnt = 0;
        for (y = 0; y < 128; y++) {
            for (x = 0; x < 128; x++) {
                p = &m_grid[y][x];
                if (*p <= 0.0f) {
                    continue;
                }
                {
                    if (x > 0) {
                        lt = m_grid[y][x - 1];
                    } else {
                        lt = 0.0f;
                    }
                    l = lt;
                    if (x < 127) {
                        rt = m_grid[y][x + 1];
                    } else {
                        rt = 0.0f;
                    }
                    r = rt;
                    if (y > 0) {
                        ut = m_grid[y - 1][x];
                    } else {
                        ut = 0.0f;
                    }
                    u = ut;
                    if (y < 127) {
                        dt = m_grid[y + 1][x];
                    } else {
                        dt = 0.0f;
                    }
                    d = dt;
                    if (l <= 0.0f || r <= 0.0f || u <= 0.0f || d <= 0.0f) {
                        v = *p - rate;
                        if (0.0f > v) {
                            mx = 0.0f;
                        } else {
                            mx = v;
                        }
                        nv = mx;
                        nv2 = nv;
                        *p = nv2;
                    }
                    if (*p >= m_level) {
                        cnt++;
                    }
                }
            }
        }
        m_count = cnt;
    }
}

void CClean::updateUV()
{
    float ang = (float)(6.283185307179586 * (double)((float)m_tick / 7200.0f));
    m_uvX += 0.0004999999655410647 * sin(ang);
    m_uvY += 0.0004999999655410647 * cos(ang);
    if (m_uvX > 1.0f) {
        m_uvX -= 1.0f;
    } else if (m_uvX < 0.0f) {
        m_uvX += 1.0f;
    }
    if (m_uvY > 1.0f) {
        m_uvY -= 1.0f;
    } else if (m_uvY < 0.0f) {
        m_uvY += 1.0f;
    }
}

void CClean::seStart()
{
    if (m_seId < 0) {
        m_seId = HuAudFXPlay(m_seNo);
    }
}

void CClean::seStop()
{
    if (m_seId >= 0) {
        HuAudFXStop(m_seId);
        m_seId = -1;
    }
}

// NONMATCHING: the original also inlines erode() (0x304 bytes) here; MWCC's auto-inliner does not inline it from
// this source (it does with the `inline` keyword, which then drops the out-of-line copy). Logic identical:
// seStart/seStop, erode, updateTexture, updateUV, phase wrap at 6, tick++ (checked against asm).
void CClean::on_update()
{
    if (m_phase == 0) {
        if (m_dirty != 0) {
            seStart();
        } else {
            seStop();
        }
        m_dirty = 0;
    }
    erode();
    updateTexture();
    updateUV();
    if (++m_phase >= 6) {
        m_phase = 0;
    }
    m_tick++;
}

static inline float lerp0_(float a, float b, double t)
{
    return (1.0 - t) * b + t * a;
}

static inline float lerp1_(float a, float b, double t)
{
    return lerp0_(a, b, t);
}

// (the u8 alpha reference is passed straight from the float member, so the compiler emits no clrlwi)
void CClean::on_draw(Mtx *mtx)
{
    static const float indMtx[2][3] = { { 0.1f, 0.0f, 0.0f }, { 0.0f, 0.1f, 0.0f } };
    float bl;
    float y0;
    float u0, v0;
    float x0, x1, z0, z1;
    float u1, v1;
    GXLoadPosMtxImm(*mtx, 0);
    GXSetNumChans(0);
    HuSprTexLoad(m_anim, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexObj(&m_texObj1, GX_TEXMAP1);
    GXLoadTexObj(&m_texObj0, GX_TEXMAP2);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, 0x3C, GX_FALSE, 0x7D);
    GXSetNumIndStages(1);
    GXSetIndTexMtx(GX_ITM_0, (float(*)[3])indMtx, 0);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD0, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_8, GX_ITS_4);
    static const GXColor s_dirtColor = { 0x3B, 0xB5, 0x3B, 0x18 };
    GXSetTevColor(GX_TEVREG0, s_dirtColor);
    GXSetNumTevStages(2);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_TEXC, GX_CC_A0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG1);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG1);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP2, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C1);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, m_level,GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_FALSE, GX_NEVER, GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_TEX_ST, GX_RGBA6, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_RGBA6, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_RGBA6, 0);
    bl = m_blend;
    x0 = lerp1_(m_minX, m_centerX, bl);
    x1 = lerp1_(m_maxX, m_centerX, bl);
    z0 = lerp1_(m_minZ, m_centerZ, bl);
    z1 = lerp1_(m_maxZ, m_centerZ, bl);
    y0 = lerp1_(0.0, m_centerY, bl);
    u0 = m_uvX;
    u1 = (float)(0.5 + (double)u0);
    v0 = m_uvY;
    v1 = (float)(1.0 + (double)v0);
    {
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(x0, y0, z0);
        GXTexCoord2f32(0.0f, 0.0f);
        GXTexCoord2f32(u0, v0);
        GXPosition3f32(x1, y0, z0);
        GXTexCoord2f32(1.0f, 0.0f);
        GXTexCoord2f32(u1, v0);
        GXPosition3f32(x1, y0, z1);
        GXTexCoord2f32(1.0f, 1.0f);
        GXTexCoord2f32(u1, v1);
        GXPosition3f32(x0, y0, z1);
        GXTexCoord2f32(0.0f, 1.0f);
        GXTexCoord2f32(u0, v1);
    }
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumIndStages(0);
}

void CPodVecBase::resize(unsigned long n, const unsigned long &val)
{
    unsigned long sz = m_size;
    if (n > sz) {
        unsigned long s2 = m_size;
        unsigned long **pd = &m_data;
        unsigned long *e = *pd + m_size;
        insert(e, n - s2, val);
    } else {
        unsigned long s3 = m_size;
        if (n < s3) {
            unsigned long **pd2 = &m_data;
            unsigned long *e = *pd2 + m_size;
            unsigned long **pd3 = &m_data;
            unsigned long *b = *pd3;
            erase(b + n, e);
        }
    }
}

unsigned long *CPodVecBase::erase(unsigned long *first, unsigned long *last)
{
    if (first == last) {
        return first;
    }
    unsigned long **pd = &m_data;
    unsigned long *e0 = *pd + m_size;
    unsigned long *end = e0;
    unsigned long cnt = end - last;
    if (cnt != 0) {
        unsigned long *d = first;
        unsigned long *s = last;
        while (s < end) {
            *d = *s;
            s++;
            d++;
        }
    }
    m_size = m_size - (last - first);
    return first;
}

// NONMATCHING: the original is a deeply inlined MSL std::vector<float>::insert in which every helper spills its
// `this`/result to a stack temp (0x3B8 bytes, ours 0x33C). Same algorithm as m513 CVecS16Pod::insert (checked
// block by block against the asm: length check, in-place shift/fill path, grow path with doubling capacity).
void CPodVecBase::insert(unsigned long *pos, unsigned long n, const unsigned long &val)
{
    if (n == 0) {
        return;
    }
    unsigned long max = max_size();
    if (n > max || m_size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (m_size + n <= capacity()) {
        unsigned long *end = end_();
        unsigned long cnt = end - pos;
        const unsigned long *x = &val;
        if (end - (cnt - n) <= x && x < end) {
            x += n;
        }
        if (cnt != 0) {
            memmove(end + n - (end - pos), pos, (end - pos) * 4);
        }
        unsigned long *d = pos;
        for (unsigned long i = n; i != 0; i--) {
            *d = *x;
            d++;
        }
        m_size += n;
    } else {
        long idx = pos - begin_();
        unsigned long **pd = &m_data;
        unsigned long *old = *pd;
        unsigned long newSize = m_size + n;
        unsigned long newCap = capacity() ? capacity() : 1;
        while (newSize > newCap) {
            if (newCap < (max >> 1)) {
                newCap *= 2;
            } else {
                newCap = max;
            }
        }
        unsigned long **pd2 = &m_data;
        unsigned long *nd = (unsigned long *)::operator new(newCap * 4);
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        *pd2 = nd;
        unsigned long cnt = n;
        unsigned long *d = begin_() + idx;
        for (; cnt != 0; cnt--) {
            *d = val;
            d++;
        }
        if (old) {
            unsigned long **pd3 = &m_data;
            memcpy(*pd3, old, ((old + idx) - old) * 4);
            memcpy(*(&m_data) + idx + n, old + idx, ((old + m_size) - (old + idx)) * 4);
            ::operator delete(old);
        }
        m_size = newSize;
        m_cap = newCap;
    }
}
