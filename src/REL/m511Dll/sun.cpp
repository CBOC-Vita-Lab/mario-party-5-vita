#include "REL/m511Dll.h"
#include <dolphin/gx.h>

extern "C" {
void fn_1_6B0C(HU3DMODEL *model, Mtx *mtx);
void fn_1_6E60(m511::CSun *sun);
void fn_1_6EDC(m511::CSun *sun, Mtx mtx);
void fn_1_7654(m511::CSun *sun, float alpha, HuVecF pos, float size, u32 color, int texNo);
HuVecF fn_1_7A44(m511::CSun *sun, HuVecF pos, Mtx mtx);
}

struct SunFlare {
    float size;
    float dist;
    u32 color;
    int texNo;
};


static const int s_sunFileIds[4] = { 0x450023, 0x450024, 0x450025, 0x450026 };
static const int s_sunTexMap[4] = { 0, 1, 2, 3 };
static const SunFlare s_sunFlares[8] = {
    { 10.0f, -1.0f, 0xFFFFFFFF, 0 },
    { 8.0f, -0.8f, 0x30FFFF80, 2 },
    { 7.0f, -0.7f, 0x60C080FF, 1 },
    { 5.0f, 0.1f, 0x50FFFFFF, 1 },
    { 10.0f, 0.2f, 0x30FFFFC0, 2 },
    { 15.0f, 0.7f, 0x60FFFFFF, 1 },
    { 20.0f, 0.8f, 0x40FFC0FF, 2 },
    { 12.0f, 1.0f, 0x30C0FFFF, 1 },
};

MG_SPEC m511::CSun *CSingleton<m511::CSun>::ms_pointer MG_SPEC_INIT;

#ifdef TARGET_PC
extern "C" {
#include "game/EnvelopeExec.h"
}
static int sunIdle(const HU3DMODEL *model)
{
    return 0;
}
#endif

extern "C" void fn_1_6B0C(HU3DMODEL *model, Mtx *mtx)
{
    m511::CSun *sun = CSingleton<m511::CSun>::GetSingletonPtrRaw();
    fn_1_6EDC(sun, *mtx);
}

m511::CSun::CSun()
{
    m_pos.x = 0.0f;
    m_pos.y = 500.0f;
    m_pos.z = 500.0f;
    int mdl = Hu3DHookFuncCreate(fn_1_6B0C);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_6B0C); // draws only
    Hu3DHookIdleSet((const void *)fn_1_6B0C, sunIdle);
#endif
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelCameraSet(mdl, 0xF);
    for (int i = 0; i < 4; i++) {
        m_anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(s_sunFileIds[i], 0x10000000, HEAP_MODEL));
        HuSprAnimLock(m_anim[i]);
    }
}

m511::CSun::~CSun()
{
    for (int i = 0; i < 4; i++) {
        HuSprAnimKill(m_anim[i]);
    }
}

void m511::CSun::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

extern "C" void fn_1_6E60(m511::CSun *sun)
{
    for (int i = 1; i < 4; i++) {
        HuSprTexLoad(sun->m_anim[i], 0, s_sunTexMap[i], GX_REPEAT, GX_REPEAT, GX_LINEAR);
    }
}

extern "C" void fn_1_6EDC(m511::CSun *sun, Mtx mtx)
{
    HuVecF camDir;
    Mtx identity;
    HuVecF viewDir;
    HuVecF scaled;
    HuVecF sunPos;
    HuVecF screen;
    int ix;
    int iy;
    HU3DCAMERA *camera = &Hu3DCamera[Hu3DCameraNo];
    PSVECSubtract(&camera->pos, &sun->m_pos, &camDir);
    PSVECNormalize(&camDir, &camDir);
    PSMTXIdentity(identity);
    GXLoadPosMtxImm(identity, 0);
    PSMTXMultVecSR(mtx, &camDir, &viewDir);
    float facing = viewDir.z;
    if (!(facing < 0.0f)) {
        HuSprTexLoad(sun->m_anim[0], 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetNumTevStages(1);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
        GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        GXSetAlphaUpdate(GX_TRUE);
        float s0 = 240.0f * s_sunFlares[0].dist;
        scaled.x = viewDir.x * s0;
        scaled.y = viewDir.y * s0;
        scaled.z = -100.0f;
        fn_1_7654(sun, 1.0f, scaled, s_sunFlares[0].size, s_sunFlares[0].color, s_sunFlares[0].texNo);
        float cosFov = (float)cos(0.017453292f * camera->fov);
        float t = (facing - cosFov) / (1.0f - cosFov);
        PSVECScale(&viewDir, &viewDir, 1.0f - cosFov);
        if (!(t < 0.0f)) {
            HuVecF sunPos2 = sun->m_pos;
            screen = fn_1_7A44(sun, sunPos2, mtx);
            ix = (int)screen.x;
            iy = (int)screen.y;
            for (int i = 1; i < 4; i++) {
                HuSprTexLoad(sun->m_anim[i], 0, s_sunTexMap[i], GX_REPEAT, GX_REPEAT, GX_LINEAR);
            }
            for (int i = 1; i < 8; i++) {
                float s = 240.0f * s_sunFlares[i].dist;
                scaled.x = viewDir.x * s;
                scaled.y = viewDir.y * s;
                scaled.z = -100.0f;
                fn_1_7654(sun, t, scaled, s_sunFlares[i].size, s_sunFlares[i].color, s_sunFlares[i].texNo);
            }
            if (!(t < 0.8f)) {
                float a = (t - 0.8f) / 0.2f;
                GXClearVtxDesc();
                GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
                GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
                GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
                float alpha = 220.0f * a;
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(-320.0f, -240.0f, -100.0f);
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)(int)alpha);
                GXPosition3f32(-320.0f, 240.0f, -100.0f);
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)(int)alpha);
                GXPosition3f32(320.0f, 240.0f, -100.0f);
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)(int)alpha);
                GXPosition3f32(320.0f, -240.0f, -100.0f);
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)(int)alpha);
            }
        }
    }
}

#pragma auto_inline off
extern "C" void fn_1_7654(m511::CSun *sun, float alpha, HuVecF pos, float size, u32 color, int texNo)
{
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, (GXTexMapID)texNo, GX_COLOR0A0);
    u8 r = (u8)color;
    u8 cr = r;
    u8 g = (u8)(color >> 8);
    u8 cg = g;
    u8 b = (u8)(color >> 16);
    u8 cb = b;
    u8 a = (u8)(color >> 24);
    int alphaInt = (int)(alpha * (float)a);
    float half = (size * alpha) + (alpha * (4.0f * (float)texNo));
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(pos.x - half, pos.y - half, pos.z);
    GXColor4u8(cr, cg, cb, alphaInt);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(pos.x - half, pos.y + half, pos.z);
    GXColor4u8(cr, cg, cb, alphaInt);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(pos.x + half, pos.y + half, pos.z);
    GXColor4u8(cr, cg, cb, alphaInt);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(pos.x + half, pos.y - half, pos.z);
    GXColor4u8(cr, cg, cb, alphaInt);
    GXTexCoord2f32(1.0f, 0.0f);
}

extern "C" HuVecF fn_1_7A44(m511::CSun *sun, HuVecF pos, Mtx mtx)
{
    HuVecF local;
    HuVecF result;
    float w;
    float h;
    HU3DCAMERA *camera = &Hu3DCamera[Hu3DCameraNo];
    PSMTXMultVec(mtx, &pos, &local);
    {
        double c;
        c = cos((3.141592653589793 * (camera->fov / 2.0f)) / 180.0);
        w = (float)(1.2000000476837158 * (local.z * (sin((3.141592653589793 * (camera->fov / 2.0f)) / 180.0) / c)));
        c = cos((3.141592653589793 * (camera->fov / 2.0f)) / 180.0);
        h = (float)(local.z * (sin((3.141592653589793 * (camera->fov / 2.0f)) / 180.0) / c));
    }
    result.x = 288.0f + (local.x * (288.0f / -w));
    result.y = 240.0f + (local.y * (240.0f / h));
    result.z = 0.0f;
    return result;
}

#pragma auto_inline reset

void m511::CSun::on_update()
{
}
