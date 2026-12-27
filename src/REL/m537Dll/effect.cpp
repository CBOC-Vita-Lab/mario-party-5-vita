// The original sees Hu3DHookFuncCreate returning int (see water.cpp / m511Dll.h).
#define Hu3DHookFuncCreate Hu3DHookFuncCreate_s16
#include "REL/m537Dll.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#undef Hu3DHookFuncCreate
extern "C" {
int Hu3DHookFuncCreate(HU3DMODELHOOK hookFunc);
}

extern "C" {
double cos(double x);
double sin(double x);
}

MG_SPEC m537::CEffectMgr *CSingleton<m537::CEffectMgr>::ms_pointer MG_SPEC_INIT;

// VARS OK: fn_1_72A0, fn_1_74C0, fn_1_81AC: only relocation symbol names / merged float constants differ
// (fn_1_81AC reads lbl_1_rodata_1F8 where we share 288.0f; same value).
// NONMATCHING: draw (0x764C, 0x760 vs 0x770 bytes) and drawFlare (0x7DBC, 0x3E8 vs 0x3F0): the original inlines HuVec
// helpers that go through by-value struct copies (extra lwz/stw copies, different frame size). The code follows the
// asm statement by statement (it was written from it), but these two are NOT proven by structdiff (unpaired).

static const s32 lbl_1_rodata_F8[4] = { 0x5F0019, 0x5F001A, 0x5F001B, 0x5F001C };
static const s32 lbl_1_rodata_108[4] = { 0, 1, 2, 3 };

// One lens flare ghost: size, position along the sun->center line, color 0xAABBGGRR, texture index.
struct FlareDef {
    float size;
    float pos;
    u32 color;
    int tex;
};

static const FlareDef lbl_1_rodata_118[8] = {
    { 10.0f, -1.0f, 0xFFFFFFFF, 0 },
    { 8.0f, -0.8f, 0x30FFFF80, 2 },
    { 7.0f, -0.7f, 0x60C080FF, 1 },
    { 5.0f, 0.1f, 0x50FFFFFF, 1 },
    { 10.0f, 0.2f, 0x30FFFFC0, 2 },
    { 15.0f, 0.7f, 0x60FFFFFF, 1 },
    { 20.0f, 0.8f, 0x40FFC0FF, 2 },
    { 12.0f, 1.0f, 0x30C0FFFF, 1 },
};

// Position of the sun in the world.
static const HuVecF lbl_1_data_2FC = { 0.0f, 3537.0f, 0.0f };

// 0x7254
void m537::CEffectMgr::drawHook(HU3DMODEL *model, Mtx *mtx)
{
    CEffectMgr &mgr = *CSingleton<CEffectMgr>::GetSingletonPtrRaw();
    mgr.draw(*mtx);
}

// 0x72A0
m537::CEffectMgr::CEffectMgr()
{
    int mdl = Hu3DHookFuncCreate(drawHook);
    Hu3DModelLayerSet(mdl, 7);
    Hu3DModelCameraSet(mdl, HU3D_CAM0);
    for (int i = 0; i < 4; i++) {
        m_anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_F8[i], 0x10000000, HEAP_MODEL));
        HuSprAnimLock(m_anim[i]);
    }
}

// 0x74C0
m537::CEffectMgr::~CEffectMgr()
{
    for (int i = 0; i < 4; i++) {
        HuSprAnimKill(m_anim[i]);
    }
}

// 0x75B8
void m537::CEffectMgr::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

// 0x75D0
void m537::CEffectMgr::loadFlareTex()
{
    for (int i = 1; i < 4; i++) {
        HuSprTexLoad(m_anim[i], 0, lbl_1_rodata_108[i], GX_REPEAT, GX_REPEAT, GX_LINEAR);
    }
}

// 0x764C
void m537::CEffectMgr::draw(Mtx mtx)
{
    Mtx idMtx;
    HuVecF toSun;
    HuVecF dir;
    HU3DCAMERA *cam = Hu3DCamera;
    PSVECSubtract(&cam->pos, &lbl_1_data_2FC, &toSun);
    PSVECNormalize(&toSun, &toSun);
    PSMTXIdentity(idMtx);
    GXLoadPosMtxImm(idMtx, 0);
    PSMTXMultVecSR(mtx, &toSun, &dir);
    float visibility = dir.z;
    if (!(visibility < 0.0f)) {
        HuSprTexLoad(m_anim[0], 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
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
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, 0, 0x7D);
        GXSetZMode(1, GX_ALWAYS, 0);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_SPOT);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        GXSetAlphaUpdate(1);
        float scale = 240.0f * lbl_1_rodata_118[0].pos;
        HuVecF p;
        p.x = dir.x * scale;
        p.y = dir.y * scale;
        p.z = -100.0f;
        HuVecF p0 = p;
        drawFlare(&p0, lbl_1_rodata_118[0].color, lbl_1_rodata_118[0].tex, 1.0f, lbl_1_rodata_118[0].size);
        float cosFov = (float)cos((double)(0.017453292f * cam->fov));
        visibility = (dir.z - cosFov) / (1.0f - cosFov);
        PSVECScale(&dir, &dir, 1.0f - cosFov);
        if (!(visibility < 0.0f)) {
            HuVecF sun = lbl_1_data_2FC;
            HuVecF sunCopy = sun;
            HuVecF screen = project(&sunCopy, mtx);
            // the projected sun position is computed but not used by the original
            HuVecF screenCopy = screen;
            int sx = (int)screenCopy.x;
            int sy = (int)screenCopy.y;
            for (int i = 1; i < 4; i++) {
                HuSprTexLoad(m_anim[i], 0, lbl_1_rodata_108[i], GX_REPEAT, GX_REPEAT, GX_LINEAR);
            }
            for (int i = 1; i < 8; i++) {
                float s = 240.0f * lbl_1_rodata_118[i].pos;
                p.x = dir.x * s;
                p.y = dir.y * s;
                p.z = -100.0f;
                HuVecF pc = p;
                drawFlare(&pc, lbl_1_rodata_118[i].color, lbl_1_rodata_118[i].tex, visibility, lbl_1_rodata_118[i].size);
            }
            if (!(visibility < 0.8f)) {
                GXClearVtxDesc();
                GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
                GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
                GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
                float alpha = 220.0f * ((visibility - 0.8f) / 0.2f);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(-320.0f, -240.0f, -100.0f);
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)(s32)alpha);
                GXPosition3f32(-320.0f, 240.0f, -100.0f);
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)(s32)alpha);
                GXPosition3f32(320.0f, 240.0f, -100.0f);
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)(s32)alpha);
                GXPosition3f32(320.0f, -240.0f, -100.0f);
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)(s32)alpha);
            }
        }
    }
}

// 0x7DBC: one camera facing textured quad (color bytes are R, G, B, A in the low to high byte order)
void m537::CEffectMgr::drawFlare(const HuVecF *pos, u32 color, int texIdx, float intensity, float size)
{
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, (GXTexMapID)texIdx, GX_COLOR0A0);
    u8 r = color & 0xFF;
    u8 g = (color >> 8) & 0xFF;
    u8 b = (color >> 16) & 0xFF;
    u8 a = (u8)(s32)(intensity * (float)(u8)(color >> 24));
    float half = size * intensity + intensity * (4.0f * (float)texIdx);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(pos->x - half, pos->y - half, pos->z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(pos->x - half, pos->y + half, pos->z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(pos->x + half, pos->y + half, pos->z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(pos->x + half, pos->y - half, pos->z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(1.0f, 0.0f);
}

// 0x81AC: world position -> screen position (z = 0)
HuVecF m537::CEffectMgr::project(const HuVecF *pos, Mtx mtx)
{
    HuVecF v;
    HuVecF out;
    HU3DCAMERA *cam = Hu3DCamera;
    PSMTXMultVec(mtx, pos, &v);
    float w = 1.2000000476837158 * (v.z * (sin(3.141592653589793 * (0.5f * cam->fov) / 180.0) / cos(3.141592653589793 * (0.5f * cam->fov) / 180.0)));
    float h = v.z * (sin(3.141592653589793 * (0.5f * cam->fov) / 180.0) / cos(3.141592653589793 * (0.5f * cam->fov) / 180.0));
    out.x = 288.0f + v.x * (288.0f / -w);
    out.y = 240.0f + v.y * (240.0f / h);
    out.z = 0.0f;
    return out;
}

// 0x83C8: the original override of on_update does nothing
void m537::CEffectMgr::on_update()
{
}
