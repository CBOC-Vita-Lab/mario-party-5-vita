#include "REL/m511Dll.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>

extern "C" {
void fn_1_19804(HU3DMODEL *model, Mtx *mtx);
void fn_1_19B58(m511::CWater *water);
void fn_1_19D18(m511::CWater *water);
void fn_1_19FC8(m511::CWater *water, HuVecF *pos, float strength);
float fn_1_1A150(m511::CWater *water, HuVecF *pos);
HuVecF fn_1_1A394(m511::CWater *water, HuVecF *pos);
void fn_1_1A8C0(m511::CWater *water, Mtx mtx);
void fn_1_1A9EC(m511::CWater *water);
void fn_1_1B0CC(m511::CWater *water, Mtx mtx);
void fn_1_1B534(HU3DMODEL *model, Mtx *mtx);
void fn_1_1BC84(m511::CWaterDeep *deep, Mtx mtx);
void fn_1_1BD9C(m511::CWaterDeep *deep);
void fn_1_1C2E0(HU3DMODEL *model, Mtx *mtx);
void fn_1_1C4F4(m511::CWaterRing *ring);
void fn_1_1C9EC(m511::CWaterRing *ring, Mtx mtx);
}

#ifdef TARGET_PC
extern "C" {
#include "game/EnvelopeExec.h"
}
extern "C" int PortCfgInt(const char *name, int def);
static bool cutsOn() // MP5_MG_CUTS=0: everything is sent as in the original
{
    static int on = -1;
    if (on < 0) {
        on = PortCfgInt("MP5_MG_CUTS", 1) != 0;
    }
    return on != 0;
}
static Mtx s_waterMtx; // of the view being drawn
static Mtx s_deepMtx;

// MP5_M511_LITE (default 1; 0 = as in the original): the sea's three layers cover the lower half of all four views, blended, so none hides another.
// Their fog is worked out at the corners and folded into the vertex colours: out = texture * a + rgb, with a = the texture's share times (1 - fog) and
// rgb = the rest, instead of an exp2 and two mixes a pixel; the light patches on the ground sway with their corners instead of a second, displaced texture
// read. A pixel of the three layers takes about 10 instructions instead of 34.
extern GXColor lbl_1_data_430; // the fog's colour (stage.cpp: exponential from 3000 to 20000)
extern "C" void fn_1_C55C(s16 layerNo);
static bool seaLite()
{
    static int on = -1;
    if (on < 0) {
        on = PortCfgInt("MP5_M511_LITE", 1) != 0;
    }
    return on != 0;
}
static float clearShare(float depth) // 1 - fog at this distance
{
    static float table[130]; // 2 ^ (-8 * i / 128)
    if (table[0] == 0.0f) {
        for (int i = 0; i < 130; i++) {
            table[i] = powf(2.0f, -i / 16.0f);
        }
    }
    float x = (depth - 3000.0f) * (128.0f / 17000.0f);
    if (!(x > 0.0f)) {
        return 1.0f;
    }
    if (x > 128.0f) {
        x = 128.0f;
    }
    const int i = (int)x;
    return table[i] + ((table[i + 1] - table[i]) * (x - i));
}
static void fogOff()
{
    float fov, nearZ, farZ;
    Hu3DCameraPerspectiveGet(1, &fov, &nearZ, &farZ);
    GXSetFog(GX_FOG_NONE, 3000.0f, 20000.0f, nearZ, farZ, lbl_1_data_430);
}
static void litePixel(bool texAlpha, u8 alpha) // texture * vertex alpha + vertex colour; the alpha: the texture's, or one value
{
    GXColor c = { 0, 0, 0, 0 };
    c.a = alpha;
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, c);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASA, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, texAlpha ? GX_CA_TEXA : GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
}
static void liteColor(float share, float clear, const u8 *own) // share: the texture's; own: the colour under it (none: 0)
{
    const float rest = clear * (1.0f - share);
    const float fog = 1.0f - clear;
    u8 r = (u8)(lbl_1_data_430.r * fog + (own ? own[0] * rest : 0.0f) + 0.5f);
    u8 g = (u8)(lbl_1_data_430.g * fog + (own ? own[1] * rest : 0.0f) + 0.5f);
    u8 b = (u8)(lbl_1_data_430.b * fog + (own ? own[2] * rest : 0.0f) + 0.5f);
    GXColor4u8(r, g, b, (u8)(255.0f * share * clear + 0.5f));
}
static int neverIdle(const HU3DMODEL *model)
{
    return 0;
}
static int ringIdle(const HU3DMODEL *model)
{
    const m511::CWaterRing *ring = (const m511::CWaterRing *)model->hookData;
    return cutsOn() && Hu3DWorldBallOut(&ring->m_pos, 801.0f);
}

// The sea: 15 x 15 cells of 1600 units.  Only the cells that reach into the view, a row as one strip (the same two triangles a cell).
static void waterGrid(m511::CWater *water, Mtx mtx)
{
    const HU3DCAMERA *cam = &Hu3DCamera[Hu3DCameraNo];
    const HuVecF *pos = water->m_pos;
    const HuVecF *uv = water->m_uv;
    u8 (*col)[4] = water->m_col;
    const float th = 1.001f * tanf(0.5f * 0.017453292f * cam->fov);
    const float tw = th * cam->aspect;
    u8 out[256];
    float depth[256];
    const bool lite = seaLite();
    s16 from[15], to[15];
    int num = 0;
    for (int i = 0; i < 256; i++) {
        const HuVecF *p = &pos[i];
        float x = mtx[0][0] * p->x + mtx[0][1] * p->y + mtx[0][2] * p->z + mtx[0][3];
        float y = mtx[1][0] * p->x + mtx[1][1] * p->y + mtx[1][2] * p->z + mtx[1][3];
        float d = -(mtx[2][0] * p->x + mtx[2][1] * p->y + mtx[2][2] * p->z + mtx[2][3]);
        depth[i] = d;
        out[i] = (x > tw * d) | ((x < -tw * d) << 1) | ((y > th * d) << 2) | ((y < -th * d) << 3) | ((d < 0.999f * cam->near) << 4) | ((d > 1.001f * cam->far) << 5);
    }
    for (int i = 0; i < 15; i++) {
        const u8 *a = &out[i * 16];
        const u8 *b = a + 16;
        from[i] = 15;
        to[i] = -1;
        for (int j = 0; j < 15; j++) {
            if (!(a[j] & a[j + 1] & b[j] & b[j + 1])) {
                if (j < from[i]) {
                    from[i] = j;
                }
                to[i] = j + 1;
            }
        }
        if (to[i] >= 0) {
            num += 2 * (to[i] - from[i] + 1) + (num ? 2 : 0);
        }
    }
    if (num == 0) {
        return;
    }
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, num);
    int last = -1;
    for (int i = 0; i < 15; i++) {
        if (to[i] < 0) {
            continue;
        }
        for (int j = from[i]; j <= to[i]; j++) {
            for (int k = 0; k < 2; k++) {
                int v = (k ? i : i + 1) * 16 + j;
                for (int twice = (last >= 0 && j == from[i] && k == 0) ? 3 : 1; twice > 0; twice--) { // rows are joined by empty triangles
                    int w = (twice == 3) ? last : v;
                    GXPosition3f32(pos[w].x, pos[w].y, pos[w].z);
                    if (lite) {
                        liteColor(180.0f / 255.0f, clearShare(depth[w]), col[w]); // (every corner's alpha is 180)
                    } else {
                        GXColor4u8(col[w][0], col[w][1], col[w][2], col[w][3]);
                    }
                    GXTexCoord2f32(uv[w].x, uv[w].z);
                }
                last = v;
            }
        }
    }
}
#endif

extern "C" void fn_1_19804(HU3DMODEL *model, Mtx *mtx)
{
    m511::CWater *water = (m511::CWater *)model->hookData;
    fn_1_1A8C0(water, *mtx);
}

m511::CWater::CWater()
{
    m_time = 0.0f;
    m_frame = 0;
    int mdl = Hu3DHookFuncCreate(fn_1_19804);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_19804); // draws only
    Hu3DHookIdleSet((const void *)fn_1_19804, neverIdle);
#endif
    HU3DMODEL *model = &Hu3DData[(s16)mdl];
    model->hookData = this;
    m_model = (s16)mdl;
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelCameraSet(mdl, 0xF);
    m_anim0 = HuSprAnimRead(HuDataSelHeapReadNum(0x450021, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim0);
    m_anim1 = HuSprAnimRead(HuDataSelHeapReadNum(0x45002B, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim1);
    fn_1_19B58(this);
    m_scrollX = 0.0f;
    m_scrollY = 0.0f;
    m_scrollZ = 0.0f;
}

m511::CWater::~CWater()
{
    Hu3DModelKill(m_model);
    HuSprAnimKill(m_anim0);
    HuSprAnimKill(m_anim1);
}

extern "C" void fn_1_19B58(m511::CWater *water)
{
    int j, i;
    HuVecF *pos = water->m_pos;
    HuVecF *uv = water->m_uv;
    u8 (*col)[4] = water->m_col;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            int idx = j + i * 16;
            HuVecF *p = &pos[idx];
            HuVecF *t = &uv[idx];
            u8 *c = col[idx];
            p->x = 1600.0f * (float)j - 12800.0f;
            p->y = 0.0f;
            p->z = 1600.0f * (float)i - 12800.0f;
            t->x = 0.0625f * (float)j;
            t->z = 0.0625f * (float)i;
            c[0] = c[1] = c[2] = 0;
            c[3] = 180;
            water->m_vel[idx] = 0.0f;
        }
    }
}

extern "C" void fn_1_19D18(m511::CWater *water)
{
    int i, j;
    HuVecF *pos = water->m_pos;
    u8 (*col)[4] = water->m_col;
    float *vel = water->m_vel;
    float (*tmp)[1] = (float (*)[1])water->m_tmp; // [i * 16][j] indexing as in the original codegen
    HuVecF *p = pos;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++, p++, tmp++) {
            **tmp = p->y;
        }
    }
    tmp = (float (*)[1])water->m_tmp;
    for (i = 3; i < 13; i++) {
        for (j = 3; j < 13; j++) {
            float *c = &tmp[i * 16][j];
            float *up = &tmp[(i + 1) * 16][j];
            float *down = &tmp[(i - 1) * 16][j];
            float sum = 0.0f;
            sum += 0.04f * c[1];
            sum += 0.04f * c[-1];
            sum += 0.04f * *up;
            sum += 0.04f * *down;
            sum -= 4.0f * (0.04f * *c);
            int idx = j + i * 16;
            HuVecF *pp = pos + idx;
            float *v = vel + idx;
            u8 *cl = col[idx];
            *v = *v + 0.008333333333333333 * sum;
            pp->y = pp->y + *v;
            if (pp->y > 100.0f) {
                pp->y = 100.0f;
                *v = 0.0f;
            }
            if (pp->y < -100.0f) {
                pp->y = -100.0f;
                *v = 0.0f;
            }
            float t = 0.005f * (100.0f + pp->y);
            u8 g = (u8)(180.0f * t);
            cl[0] = cl[1] = cl[2] = g;
        }
    }
}

extern "C" void fn_1_19FC8(m511::CWater *water, HuVecF *pos, float strength)
{
    int cx = (int)(8.0f + (float)(int)(0.000625f * pos->x));
    int cz = (int)(8.0f + (float)(int)(0.000625f * pos->z));
    int ix, iz;
    if (cx < 1) {
        ix = 1;
    } else if (cx > 14) {
        ix = 14;
    } else {
        ix = cx;
    }
    int px = ix;
    if (cz < 1) {
        iz = 1;
    } else if (cz > 14) {
        iz = 14;
    } else {
        iz = cz;
    }
    int pz = iz;
    float *vel = water->m_vel;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int idx = px + j + (pz + i) * 16;
            vel[idx] += strength;
        }
    }
}

extern "C" float fn_1_1A150(m511::CWater *water, HuVecF *pos)
{
    int cx = (int)(0.000625f * (12800.0f + pos->x));
    int cz = (int)(0.000625f * (12800.0f + pos->z));
    int ix, iz;
    if (cx < 1) {
        ix = 1;
    } else if (cx > 14) {
        ix = 14;
    } else {
        ix = cx;
    }
    int px = ix;
    if (cz < 1) {
        iz = 1;
    } else if (cz > 14) {
        iz = 14;
    } else {
        iz = cz;
    }
    int pz = iz;
    int i0 = px + pz * 16;
    int i1 = px + (pz + 1) * 16;
    HuVecF *p = water->m_pos;
    float h00 = p[i0].y;
    float h10 = (p + i0)[1].y;
    float h01 = p[i1].y;
    float h11 = (p + i1)[1].y;
    HuVecF d = *pos;
    d.x -= p[i0].x;
    d.z -= p[i0].z;
    d.x *= 0.000625f;
    d.z *= 0.000625f;
    return (1.0f - d.z) * (h00 * (1.0f - d.x) + h10 * d.x) + d.z * (h01 * (1.0f - d.x) + h11 * d.x);
}

extern "C" HuVecF fn_1_1A394(m511::CWater *water, HuVecF *pos)
{
    HuVecF n, v1, v2;
    int cx = (int)(0.000625f * (12800.0f + pos->x));
    int cz = (int)(0.000625f * (12800.0f + pos->z));
    int ix, iz;
    if (cx < 1) {
        ix = 1;
    } else if (cx > 14) {
        ix = 14;
    } else {
        ix = cx;
    }
    int px = ix;
    if (cz < 1) {
        iz = 1;
    } else if (cz > 14) {
        iz = 14;
    } else {
        iz = cz;
    }
    int pz = iz;
    int i0 = px + pz * 16;
    int i1 = px + (pz + 1) * 16;
    HuVecF *p = water->m_pos;
    HuVecF *a = &p[i0];
    HuVecF *b = &(p + i0)[1];
    HuVecF *c = &p[i1];
    HuVecF *d = &(p + i1)[1];
    PSVECSubtract((Vec *)a, (Vec *)b, (Vec *)&v1);
    PSVECSubtract((Vec *)a, (Vec *)c, (Vec *)&v2);
    PSVECCrossProduct((Vec *)&v2, (Vec *)&v1, (Vec *)&n);
    PSVECNormalize((Vec *)&n, (Vec *)&n);
    return n;
}

void m511::CWater::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m511::CWater::on_update()
{
    HuVecF pos;
    m_time += 0.016666666666666666;
    fn_1_19D18(this);
    float a = 0.017453292f * (10.0f * m_time);
    float b = 0.017453292f * (20.0f * m_time);
    double sa, sb;
    sb = sin((double)b);
    sa = sin((double)a);
    m_scrollX = (float)sa;
    m_scrollY = 0.0f;
    m_scrollZ = (float)sb;
    if ((m_frame & 0x3F) == 0) {
        pos.x = 100.0f * (95.0f * (0.000030517578f * ((float)(int)(u16)CRandom::irandom() - 32768.0f)));
        pos.y = 0.0f;
        pos.z = 100.0f * (95.0f * (0.000030517578f * ((float)(int)(u16)CRandom::irandom() - 32768.0f)));
        int cx = (int)(8.0f + (float)(int)(0.000625f * pos.x));
        int cz = (int)(8.0f + (float)(int)(0.000625f * pos.z));
        int ax = cx;
        int ix, iz;
        if (ax < 1) {
            ix = 1;
        } else if (ax > 14) {
            ix = 14;
        } else {
            ix = ax;
        }
        int px = ix;
        int az = cz;
        if (az < 1) {
            iz = 1;
        } else if (az > 14) {
            iz = 14;
        } else {
            iz = az;
        }
        int pz = iz;
        float *vel = m_vel;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                int idx = px + j + (pz + i) * 16;
                vel[idx] += -0.5f;
            }
        }
    }
    m_frame++;
}

extern "C" void fn_1_1A8C0(m511::CWater *water, Mtx mtx)
{
    GXLoadPosMtxImm(mtx, 0);
    HuSprTexLoad(water->m_anim0, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(water->m_anim1, 0, 1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetCullMode(GX_CULL_BACK);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
#ifdef TARGET_PC
    PSMTXCopy(mtx, s_waterMtx);
#endif
    fn_1_1A9EC(water);
    fn_1_1B0CC(water, mtx);
}

extern "C" void fn_1_1A9EC(m511::CWater *water)
{
    Mtx trans;
    Mtx scale;
    Mtx texMtx;
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_RASC, GX_CC_TEXC, GX_CC_RASA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    PSMTXTrans(trans, 0.2f * water->m_scrollX, 0.0f, 0.2f * water->m_scrollZ);
    PSMTXScale(scale, 10.0f, 10.0f, 1.0f);
    PSMTXConcat(scale, trans, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_TEX_ST, GX_RGBA6, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_TEX_ST, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_RGBA6, 0);
#ifdef TARGET_PC
    if (cutsOn()) {
        if (seaLite()) {
            fogOff();
            litePixel(false, 180);
        }
        waterGrid(water, s_waterMtx);
        if (seaLite()) {
            fn_1_C55C(0);
        }
        return;
    }
#endif
    HuVecF *pos = water->m_pos;
    HuVecF *uv = water->m_uv;
    u8 (*col)[4] = water->m_col;
    GXBegin(GX_QUADS, GX_VTXFMT0, 900);
    for (int i = 0; i < 15; i++) {
        int rowA = i * 16;
        int rowB = (i + 1) * 16;
        for (int j = 0; j < 15; j++) {
            int j0 = j;
            int j1 = j + 1;
            int i00 = rowA + j0;
            int i01 = rowA + j1;
            int i11 = rowB + j1;
            int i10 = rowB + j0;
            HuVecF *p00 = &pos[i00];
            HuVecF *p01 = &pos[i01];
            HuVecF *p11 = &pos[i11];
            HuVecF *p10 = &pos[i10];
            u8 *c00 = col[i00];
            u8 *c01 = col[i01];
            u8 *c11 = col[i11];
            u8 *c10 = col[i10];
            HuVecF *t00 = &uv[i00];
            HuVecF *t01 = &uv[i01];
            HuVecF *t11 = &uv[i11];
            HuVecF *t10 = &uv[i10];
            GXPosition3f32(p00->x, p00->y, p00->z);
            GXColor4u8(c00[0], c00[1], c00[2], c00[3]);
            GXTexCoord2f32(t00->x, t00->z);
            GXPosition3f32(p01->x, p01->y, p01->z);
            GXColor4u8(c01[0], c01[1], c01[2], c01[3]);
            GXTexCoord2f32(t01->x, t01->z);
            GXPosition3f32(p11->x, p11->y, p11->z);
            GXColor4u8(c11[0], c11[1], c11[2], c11[3]);
            GXTexCoord2f32(t11->x, t11->z);
            GXPosition3f32(p10->x, p10->y, p10->z);
            GXColor4u8(c10[0], c10[1], c10[2], c10[3]);
            GXTexCoord2f32(t10->x, t10->z);
        }
    }
}

extern "C" void fn_1_1B0CC(m511::CWater *water, Mtx mtx)
{
    HuVecF d;
    Mtx m;
    Mtx rot;
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    HU3DCAMERA *cam = &Hu3DCamera[Hu3DCameraNo];
    PSVECSubtract(&cam->pos, &cam->target, (Vec *)&d);
    float ang = (float)(180.0 * (atan2((double)d.x, (double)d.z) / 3.141592653589793));
    PSMTXTrans(m, cam->pos.x, 0.0f, cam->pos.z);
    PSMTXRotRad(rot, 'y', 0.017453292f * ang);
    PSMTXConcat(m, rot, m);
    PSMTXConcat(mtx, m, m);
    GXLoadPosMtxImm(m, 0);
    float absAng;
    if (ang < 0.0f) {
        absAng = -ang;
    } else {
        absAng = ang;
    }
    u8 alpha = (u8)(160.0f * (absAng / 180.0f));
#ifdef TARGET_PC
    if (cutsOn() && seaLite()) {
        if (alpha == 0) {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP); // (what is drawn next was drawn with this)
            return;
        }
        fogOff();
        HuSprTexLoad(water->m_anim1, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
        litePixel(false, alpha);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 16);
        for (int i = 0; i < 8; i++) { // 7000 units deep: a row of corners every 1000
            const float z = -1000.0f - (1000.0f * i);
            const float clear = clearShare(-((m[2][2] * z) + m[2][3]));
            for (int k = 0; k < 2; k++) {
                GXPosition3f32(k ? -4000.0f : 4000.0f, 0.0f, z);
                liteColor(1.0f, clear, NULL);
                GXTexCoord2f32(k ? 0.0f : 1.0f, (z + 8000.0f) / 7000.0f);
            }
        }
        fn_1_C55C(0);
        return;
    }
#endif
    GXColor color = { 0xFF, 0xFF, 0xFF, 0x00 };
    color.a = alpha;
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_TEX_ST, GX_RGBA6, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_RGBA6, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-4000.0f, 0.0f, -8000.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(4000.0f, 0.0f, -8000.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(4000.0f, 0.0f, -1000.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-4000.0f, 0.0f, -1000.0f);
    GXTexCoord2f32(0.0f, 1.0f);
}

extern "C" void fn_1_1B534(HU3DMODEL *model, Mtx *mtx)
{
    m511::CWaterDeep *deep = (m511::CWaterDeep *)model->hookData;
    fn_1_1BC84(deep, *mtx);
}

m511::CWaterDeep::CWaterDeep()
{
    m_time = 0.0f;
    int mdl = Hu3DHookFuncCreate(fn_1_1B534);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_1B534); // draws only
    Hu3DHookIdleSet((const void *)fn_1_1B534, neverIdle);
#endif
    HU3DMODEL *model = &Hu3DData[(s16)mdl];
    model->hookData = this;
    m_model = (s16)mdl;
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelCameraSet(mdl, 0xF);
    m_anim0 = HuSprAnimRead(HuDataSelHeapReadNum(0x450022, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim0);
    m_anim1 = HuSprAnimRead(HuDataSelHeapReadNum(0x45002F, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim1);
    HuVecF *p = m_ring;
    int i;
    for (i = 0; i < 30; i++, p++) {
        float ang = (float)(3.141592653589793 * (double)(30.0f * (float)i) / 180.0);
        float r = 100.0f * (15.0f + 10.0f * (float)(unsigned int)(i % 5U));
        double xs, zc;
        zc = (double)r * cos((double)ang);
        xs = (double)r * sin((double)ang);
        p->x = (float)xs;
        p->y = -350.0f;
        p->z = (float)zc;
    }
    for (int j = 30; j < 60; j++, p++) {
        float ang = (float)(3.141592653589793 * (double)(30.0f * (float)j) / 180.0);
        float r = 100.0f * (15.0f + 10.0f * (float)(unsigned int)(j % 5U));
        double xs, zc;
        zc = (double)r * cos((double)ang) - 5000.0;
        xs = (double)r * sin((double)ang);
        p->x = (float)xs;
        p->y = -350.0f;
        p->z = (float)zc;
    }
    for (int k = 60; k < 80; k++, p++) {
        float ang = (float)(3.141592653589793 * (double)(30.0f * (float)k) / 180.0);
        float r = 100.0f * (15.0f + 10.0f * (float)(unsigned int)(k % 5U));
        double xs, zc;
        zc = 5000.0 + (double)r * cos((double)ang);
        xs = (double)r * sin((double)ang);
        p->x = (float)xs;
        p->y = -350.0f;
        p->z = (float)zc;
    }
    m_scrollX = 0.0f;
    m_scrollY = 0.0f;
    m_scrollZ = 0.0f;
}

m511::CWaterDeep::~CWaterDeep()
{
    HuSprAnimKill(m_anim0);
    HuSprAnimKill(m_anim1);
    Hu3DModelKill(m_model);
}

void m511::CWaterDeep::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m511::CWaterDeep::on_update()
{
    m_time += 0.016666666666666666;
    float a = 0.017453292f * (10.0f * m_time);
    float b = 0.017453292f * (20.0f * m_time);
    double sa, sb;
    sb = sin((double)b);
    sa = sin((double)a);
    m_scrollX = (float)sa;
    m_scrollY = 0.0f;
    m_scrollZ = (float)sb;
}

extern "C" void fn_1_1BC84(m511::CWaterDeep *deep, Mtx mtx)
{
    GXLoadPosMtxImm(mtx, 0);
    HuSprTexLoad(deep->m_anim0, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(deep->m_anim1, 0, 1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetCullMode(GX_CULL_BACK);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
#ifdef TARGET_PC
    PSMTXCopy(mtx, s_deepMtx);
#endif
    fn_1_1BD9C(deep);
}

static const float s_indMtx[2][3] = { { 0.1f, 0.0f, 0.0f }, { 0.0f, 0.1f, 0.0f } };

extern "C" void fn_1_1BD9C(m511::CWaterDeep *deep)
{
    HuVecF d;
    Mtx m;
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    PSMTXTrans(m, deep->m_scrollX, deep->m_scrollZ, 0.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetIndTexMtx(GX_ITM_1, (float (*)[3])s_indMtx, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_TEX_ST, GX_RGBA6, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_RGBA6, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    HU3DCAMERA *cam = &Hu3DCamera[Hu3DCameraNo];
    HuVecF *r = deep->m_ring;
#ifdef TARGET_PC
    u8 seen[80]; // the quads in one draw, in the same order, without those outside the view
    int seenNum = 0;
    for (int i = 0; i < 80; i++) {
        PSVECSubtract((Vec *)&r[i], &cam->pos, (Vec *)&d);
        seen[i] = !(PSVECMag((Vec *)&d) > 8000.0f) && !(cutsOn() && Hu3DWorldBallOut(&r[i], 1415.0f));
        seenNum += seen[i];
    }
    if (cutsOn() && seaLite()) {
        if (seenNum) {
            GXSetNumIndStages(0);
            GXSetTevDirect(GX_TEVSTAGE0);
            fogOff();
            litePixel(true, 0);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
            const float *row = s_deepMtx[2];
            static float phase[16][2]; // of the corners' sway: 16 of them, spread over the patches
            if (phase[0][1] == 0.0f) {
                for (int i = 0; i < 16; i++) {
                    phase[i][0] = sinf(0.39269908f * i);
                    phase[i][1] = cosf(0.39269908f * i);
                }
            }
            const float st = 0.03f * sinf(1.1f * deep->m_time);
            const float ct = 0.03f * cosf(1.1f * deep->m_time);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4 * seenNum);
            for (int i = 0; i < 80; i++) {
                if (!seen[i]) {
                    continue;
                }
                for (int k = 0; k < 4; k++) {
                    const bool right = (k == 1 || k == 2);
                    const float x = r[i].x + (right ? 1000.0f : -1000.0f);
                    const float z = r[i].z + (k >= 2 ? 1000.0f : -1000.0f);
                    const float *ph = phase[((5 * i) + (4 * k)) & 15];
                    GXPosition3f32(x, r[i].y, z);
                    liteColor(1.0f, clearShare(-((row[0] * x) + (row[1] * r[i].y) + (row[2] * z) + row[3])), NULL);
                    GXTexCoord2f32((k >= 2 ? 1.0f : 0.0f) + ((st * ph[1]) + (ct * ph[0])), (right ? 1.0f : 0.0f) + ((ct * ph[1]) - (st * ph[0])));
                }
            }
            fn_1_C55C(0);
        }
        GXSetNumIndStages(0);
        GXSetTevDirect(GX_TEVSTAGE0);
        GXSetTevDirect(GX_TEVSTAGE1);
        GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
        return;
    }
    if (cutsOn() && seenNum) {
        GXBegin(GX_QUADS, GX_VTXFMT0, 4 * seenNum);
    }
#endif
    for (int i = 0; i < 80; i++, r++) {
        HuVecF p = *r;
#ifdef TARGET_PC
        if (seen[i]) {
            if (!cutsOn()) {
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            }
#else
        PSVECSubtract((Vec *)&p, &cam->pos, (Vec *)&d);
        float len;
        float raw = PSVECMag((Vec *)&d);
        len = raw;
        if (!(len > 8000.0f)) {
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
#endif
            GXPosition3f32(p.x - 1000.0f, p.y, p.z - 1000.0f);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(1000.0f + p.x, p.y, p.z - 1000.0f);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(1000.0f + p.x, p.y, 1000.0f + p.z);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(p.x - 1000.0f, p.y, 1000.0f + p.z);
            GXTexCoord2f32(1.0f, 0.0f);
        }
    }
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
}

extern "C" void fn_1_1C2E0(HU3DMODEL *model, Mtx *mtx)
{
    m511::CWaterRing *ring = (m511::CWaterRing *)model->hookData;
    fn_1_1C9EC(ring, *mtx);
}

m511::CWaterRing::CWaterRing(HuVecF *pos)
    : m_time(0.0f)
    , m_pos(*pos)
{
    int mdl = Hu3DHookFuncCreate(fn_1_1C2E0);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_1C2E0); // draws only
    Hu3DHookIdleSet((const void *)fn_1_1C2E0, ringIdle);
#endif
    HU3DMODEL *model = &Hu3DData[(s16)mdl];
    model->hookData = this;
    m_model = (s16)mdl;
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelCameraSet(mdl, 0xF);
    m_anim0 = HuSprAnimRead(HuDataSelHeapReadNum(0x45002C, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim0);
    m_anim1 = HuSprAnimRead(HuDataSelHeapReadNum(0x45002F, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim1);
    fn_1_1C4F4(this);
}

m511::CWaterRing::~CWaterRing()
{
    Hu3DModelKill(m_model);
    HuSprAnimKill(m_anim0);
    HuSprAnimKill(m_anim1);
}

extern "C" void fn_1_1C4F4(m511::CWaterRing *ring)
{
    for (int i = 0; i < 32; i++) {
        float ang = (float)(3.141592653589793 * (double)(22.5f * (float)(i >> 1)) / 180.0);
        float r = ((i & 1) == 0) ? 550.0f : 800.0f;
        ring->m_ring[i].x = (float)((double)r * sin((double)ang));
        ring->m_ring[i].y = 0.0f;
        ring->m_ring[i].z = (float)((double)r * cos((double)ang));
    }
}

void m511::CWaterRing::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m511::CWaterRing::on_update()
{
    m_time += 0.016666666666666666;
    float a = 0.017453292f * (10.0f * m_time);
    float b = 0.017453292f * (20.0f * m_time);
    double sa, sb;
    sb = sin((double)b);
    sa = sin((double)a);
    m_scrollX = (float)sa;
    m_scrollY = 0.0f;
    m_scrollZ = (float)sb;
    CWater *water = CWater::GetSingletonPtr();
    // inlined CWater height lookup (same code as fn_1_1A150)
    int cx = (int)(0.000625f * (12800.0f + m_pos.x));
    int cz = (int)(0.000625f * (12800.0f + m_pos.z));
    int ax = cx;
    int ix, iz;
    if (ax < 1) {
        ix = 1;
    } else if (ax > 14) {
        ix = 14;
    } else {
        ix = ax;
    }
    int px = ix;
    int az = cz;
    if (az < 1) {
        iz = 1;
    } else if (az > 14) {
        iz = 14;
    } else {
        iz = az;
    }
    int pz = iz;
    int i0 = px + pz * 16;
    int i1 = px + (pz + 1) * 16;
    HuVecF *p = water->m_pos;
    float h00 = p[i0].y;
    float h10 = (p + i0)[1].y;
    float h01 = p[i1].y;
    float h11 = (p + i1)[1].y;
    HuVecF d = m_pos;
    d.x -= p[i0].x;
    d.z -= p[i0].z;
    d.x *= 0.000625f;
    d.z *= 0.000625f;
    float h = (1.0f - d.z) * (h00 * (1.0f - d.x) + h10 * d.x) + d.z * (h01 * (1.0f - d.x) + h11 * d.x);
    m_pos.y = 30.000002f + h;
}

extern "C" void fn_1_1C9EC(m511::CWaterRing *ring, Mtx mtx)
{
    Mtx m;
    Mtx texMtx;
    PSMTXTrans(m, ring->m_pos.x, ring->m_pos.y, ring->m_pos.z);
    PSMTXConcat(mtx, m, m);
    GXLoadPosMtxImm(m, 0);
    HuSprTexLoad(ring->m_anim0, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(ring->m_anim1, 0, 1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    PSMTXTrans(texMtx, ring->m_scrollX, ring->m_scrollZ, 0.0f);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetIndTexMtx(GX_ITM_1, (float (*)[3])s_indMtx, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_TEX_ST, GX_RGBA6, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_TEX_ST, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_RGBA6, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXBegin(GX_QUADS, GX_VTXFMT0, 64);
    for (int i = 0; i < 32; i += 2) {
        HuVecF v0 = ring->m_ring[i & 0x1F];
        HuVecF v1 = ring->m_ring[(i + 1) & 0x1F];
        HuVecF v2 = ring->m_ring[(i + 3) & 0x1F];
        HuVecF v3 = ring->m_ring[(i + 2) & 0x1F];
        GXPosition3f32(v0.x, v0.y, v0.z);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(v1.x, v1.y, v1.z);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(v2.x, v2.y, v2.z);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(v3.x, v3.y, v3.z);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(1.0f, 0.0f);
    }
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
}
