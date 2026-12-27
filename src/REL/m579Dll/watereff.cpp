#include "REL/m579Dll.h"
#include "game/data.h"
#include <stdio.h>
#ifdef TARGET_PC
#include <stdlib.h>
#include "port/test_env.h"
#include "port/pass_reuse.h"
/* The water covers most of the screen with five texture reads, three of them at coordinates worked out per pixel: a third of the picture's GPU time on the Vita.
 * MP5_WATER_LITE (default 1; 0: the game's own): the two wave layers scroll without the small wobble of about two texels, so one lookup is left out and only the
 * refraction is read at a warped place. */
static int WaterLite(void)
{
    static int on = -1;
    if (on < 0) {
        const char *e = MP5_TEST_ENV("MP5_WATER_LITE");
        on = !e || atoi(e) != 0;
    }
    return on;
}
#endif

// TODO(shared header): libc / GX decls missing
extern "C" void abort(void);
extern "C" void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, const GXVtxAttrFmtList *list);

static void fn_1_15958(void);
void fn_1_15130(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_1537C(m579::CWaterEff *eff, Mtx mtx);

static u8 lbl_1_data_640 = 0;

static const float lbl_1_rodata_78C[3][2][3] = {
    { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } },
    { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } },
    { { 0.03f, 0.0f, 0.0f }, { 0.0f, 0.03f, 0.0f } },
};
static const GXColor lbl_1_rodata_7D4 = { 0x3D, 0x3B, 0x1B, 0x29 };
static const GXVtxDescList lbl_1_rodata_7D8[4] = {
    { GX_VA_POS, GX_INDEX8 },
    { GX_VA_CLR0, GX_INDEX8 },
    { GX_VA_TEX0, GX_INDEX8 },
    { GX_VA_NULL, GX_NONE },
};
static const GXVtxAttrFmtList lbl_1_rodata_7F8[4] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 14 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_S16, 14 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};
// disc of 30 points on the water plane (x, y, z as s16, 14 fractional bits)
static const s16 lbl_1_rodata_840[32][3] = {
    { 0, 0, 0 }, { 0, 0, 8192 }, { -1761, 0, 8000 }, { -3439, 0, 7434 },
    { -4957, 0, 6521 }, { -6243, 0, 5303 }, { -7237, 0, 3837 }, { -7893, 0, 2191 },
    { -8179, 0, 443 }, { -8084, 0, -1325 }, { -7610, 0, -3032 }, { -6780, 0, -4597 },
    { -5633, 0, -5947 }, { -4223, 0, -7019 }, { -2615, 0, -7763 }, { -885, 0, -8143 },
    { 885, 0, -8143 }, { 2615, 0, -7763 }, { 4223, 0, -7019 }, { 5633, 0, -5947 },
    { 6780, 0, -4597 }, { 7610, 0, -3032 }, { 8084, 0, -1325 }, { 8179, 0, 443 },
    { 7893, 0, 2191 }, { 7237, 0, 3837 }, { 6243, 0, 5303 }, { 4957, 0, 6521 },
    { 3439, 0, 7434 }, { 1761, 0, 8000 }, { 0, 0, 0 }, { 0, 0, 0 },
};
static const GXColor lbl_1_rodata_900[8] = {
    { 0x57, 0x42, 0x17, 0xFB },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};
// texture coordinates (u16 pairs, 14 fractional bits)
static const u16 lbl_1_rodata_920[32][2] = {
    { 0x2000, 0x2000 }, { 0x2000, 0x4000 }, { 0x191E, 0x3F40 }, { 0x1290, 0x3D0A },
    { 0x0CA2, 0x3979 }, { 0x079C, 0x34B7 }, { 0x03BA, 0x2EFD }, { 0x012A, 0x288F },
    { 0x000C, 0x21BB }, { 0x006B, 0x1AD2 }, { 0x0245, 0x1427 }, { 0x0583, 0x0E0A },
    { 0x09FE, 0x08C4 }, { 0x0F80, 0x0494 }, { 0x15C8, 0x01AC }, { 0x1C8A, 0x0030 },
    { 0x2375, 0x0030 }, { 0x2A37, 0x01AC }, { 0x307F, 0x0494 }, { 0x3601, 0x08C4 },
    { 0x3A7C, 0x0E0A }, { 0x3DBA, 0x1427 }, { 0x3F94, 0x1AD2 }, { 0x3FF3, 0x21BB },
    { 0x3ED5, 0x288F }, { 0x3C45, 0x2EFD }, { 0x3863, 0x34B7 }, { 0x335D, 0x3979 },
    { 0x2D6F, 0x3D0A }, { 0x26E1, 0x3F40 }, { 0x0000, 0x0000 }, { 0x0000, 0x0000 },
};
// display list: triangle fan of 31 vertices (pos, color, tex index)
static const u8 lbl_1_rodata_9A0[0x60] = {
    0xA0, 0x00, 0x1F, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x02, 0x01, 0x02, 0x03, 0x01, 0x03, 0x04,
    0x01, 0x04, 0x05, 0x01, 0x05, 0x06, 0x01, 0x06, 0x07, 0x01, 0x07, 0x08, 0x01, 0x08, 0x09, 0x01,
    0x09, 0x0A, 0x01, 0x0A, 0x0B, 0x01, 0x0B, 0x0C, 0x01, 0x0C, 0x0D, 0x01, 0x0D, 0x0E, 0x01, 0x0E,
    0x0F, 0x01, 0x0F, 0x10, 0x01, 0x10, 0x11, 0x01, 0x11, 0x12, 0x01, 0x12, 0x13, 0x01, 0x13, 0x14,
    0x01, 0x14, 0x15, 0x01, 0x15, 0x16, 0x01, 0x16, 0x17, 0x01, 0x17, 0x18, 0x01, 0x18, 0x19, 0x01,
    0x19, 0x1A, 0x01, 0x1A, 0x1B, 0x01, 0x1B, 0x1C, 0x01, 0x1C, 0x1D, 0x01, 0x1D, 0x01, 0x01, 0x01,
};

// VARS OK: ctor diffs are name-only (vtable/ms_pointer/s_objectList) plus register numbering of the inlined init temps (NONMATCHING reg alloc).
// NONMATCHING: fn_1_1537C (97 percent) reloads the 7D4 colour address per byte; the original loads it once (+20 bytes).
m579::CWaterEff::CWaterEff()
    : CModel(fn_1_15130)
    , m_buf(GXGetTexBufferSize(0x140, 0xF0, 4, 0, 0), lbl_1_data_640)
{
    m_noiseData = HuDataSelHeapReadNum(0x850012, 0x10000000, HEAP_MODEL);
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x850013, 0x10000000, HEAP_MODEL));
    m_scrollX = 0.0f;
    m_scrollY = 0.0f;
    setHookData(this);
    setLayer(1);
    PSMTXIdentity(m_mtx[0]);
    PSMTXIdentity(m_mtx[1]);
    PSMTXIdentity(m_mtx[2]);
    PSMTXIdentity(m_mtx[3]);
    u8 **pd = &m_buf.m_data;
    u8 *pbuf = *pd;
    u8 *pbuf2 = pbuf;
    GXInitTexObj(&m_texScreen, pbuf2, 0x140, 0xF0, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObj(&m_texNoise, m_noiseData, 0x80, 0x80, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_TRUE);
    GXInitTexObjLOD(&m_texNoise, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, 7.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

m579::CWaterEff::~CWaterEff()
{
}

void m579::CWaterEff::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

// camera position and (scaled) far plane
void fn_1_14E68(HuVecF *pos, float *far)
{
    HuVecF dummy;
    float dummyF;
    Hu3DCameraPosGet(1, pos, &dummy, &dummy);
    Hu3DCameraPerspectiveGet(1, &dummyF, &dummyF, far);
    *far = *far * 1.8;
}

void m579::CWaterEff::on_update()
{
    HuVecF pos;
    float far;
    HuVecF dummy;
    float dummyF;
    Hu3DCameraPosGet(1, &pos, &dummy, &dummy);
    Hu3DCameraPerspectiveGet(1, &dummyF, &dummyF, &far);
    far = far * 1.8;
    PSMTXScale(m_mtx[0], far, 1.0f, far);
    PSMTXTransApply(m_mtx[0], m_mtx[0], pos.x, -150.0f, pos.z);
    m_scrollX -= 1.4285715f;
    m_scrollY -= 0.5882353f;
    float k = far / 600.0f;
    PSMTXScale(m_mtx[1], k, k, 1.0f);
    PSMTXTransApply(m_mtx[1], m_mtx[1], (pos.x - 0.5 * m_scrollX) / 600.0, (pos.z + 0.8 * m_scrollY) / 600.0, 0.0f);
    PSMTXScale(m_mtx[2], k, k, 1.0f);
    PSMTXTransApply(m_mtx[2], m_mtx[2], (pos.x + m_scrollX) / 600.0f, (pos.z + m_scrollY) / 600.0f, 0.0f);
    PSMTXScale(m_mtx[3], k, k, 1.0f);
    PSMTXTransApply(m_mtx[3], m_mtx[3], pos.x / 600.0f, pos.z / 600.0f, 0.0f);
}

void fn_1_15130(HU3DMODEL *modelP, Mtx *mtx)
{
    fn_1_1537C((m579::CWaterEff *)modelP->hookData, *mtx);
}

void fn_1_15168(m579::CWaterEff *eff, GXTexMapID map, u32 texMtx, Mtx mtx)
{
    float fov;
    float dummy;
    Mtx lm;
#ifdef TARGET_PC
    static PortPassKeep keep;
    static Mtx kept;
    Mtx seen;
    PSMTXCopy(mtx, seen);
    if (!PortCopyReuse(&keep, seen, kept))   /* every second picture: the copy of the last one, where it was seen then */
#endif
    {
    GXSetTexCopySrc(0, 0, 0x280, 0x1E0);
    GXSetTexCopyDst(0x140, 0xF0, GX_TF_RGB565, GX_TRUE);
    u8 **pd = &eff->m_buf.m_data;
    u8 *p = *pd;
    u8 *p2 = p;
    GXCopyTex(p2, GX_FALSE);
    GXPixModeSync();
    }
    GXLoadTexObj(&eff->m_texScreen, map);
    Hu3DCameraPerspectiveGet(1, &fov, &dummy, &dummy);
    C_MTXLightPerspective(lm, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
#ifdef TARGET_PC
    PSMTXConcat(lm, seen, lm);
#else
    PSMTXConcat(lm, mtx, lm);
#endif
    GXLoadTexMtxImm(lm, texMtx, GX_MTX3x4);
}

void fn_1_15280(m579::CWaterEff *eff, GXTexMapID map, u32 texMtx)
{
    GXLoadTexObj(&eff->m_texNoise, map);
    GXLoadTexMtxImm(eff->m_mtx[2], texMtx, GX_MTX2x4);
}

void fn_1_152CC(m579::CWaterEff *eff, int map, u32 texMtx)
{
    HuSprTexLoad(eff->m_anim, 0, map, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexMtxImm(eff->m_mtx[3], texMtx, GX_MTX2x4);
}

void fn_1_1532C(GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord)
{
    GXSetIndTexOrder(stage, coord, map);
    GXSetIndTexCoordScale(stage, GX_ITS_1, GX_ITS_1);
}

void fn_1_1537C(m579::CWaterEff *eff, Mtx mtx)
{
    Mtx posMtx;
    GXColor kc0;
    GXColor kc1;
    PSMTXConcat(mtx, eff->m_mtx[0], posMtx);
    GXLoadPosMtxImm(posMtx, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    fn_1_15168(eff, GX_TEXMAP0, 0x1E, posMtx);
    fn_1_15280(eff, GX_TEXMAP1, 0x21);
    fn_1_152CC(eff, 2, 0x24);
    GXLoadTexMtxImm(eff->m_mtx[1], 0x27, GX_MTX2x4);
    GXSetNumTexGens(4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, 0x1E, GX_FALSE, 0x7D);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, 0x27, GX_FALSE, 0x7D);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, 0x21, GX_FALSE, 0x7D);
    GXSetTexCoordGen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, 0x24, GX_FALSE, 0x7D);
    GXSetIndTexMtx(GX_ITM_0, (f32 (*)[3])lbl_1_rodata_78C[0], 0);
    GXSetIndTexMtx(GX_ITM_1, (f32 (*)[3])lbl_1_rodata_78C[1], 0);
    GXSetIndTexMtx(GX_ITM_2, (f32 (*)[3])lbl_1_rodata_78C[2], 0);
    GXSetNumIndStages(2);
    fn_1_1532C(GX_INDTEXSTAGE0, GX_TEXMAP1, GX_TEXCOORD2);
    fn_1_1532C(GX_INDTEXSTAGE1, GX_TEXMAP2, GX_TEXCOORD3);
#ifdef TARGET_PC
    if (WaterLite()) {
        /* a coordinate of its own for the lookup that is left: its scale then goes to the vertices */
        GXSetTexCoordGen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, 0x21, GX_FALSE, 0x7D);
        fn_1_1532C(GX_INDTEXSTAGE0, GX_TEXMAP1, GX_TEXCOORD3);
        GXSetNumIndStages(1);
    }
#endif
    kc0 = lbl_1_rodata_7D4;
    GXSetTevKColor(GX_KCOLOR0, kc0);
    GXSetNumTevStages(4);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXA, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_CPREV, GX_CC_RASC, GX_CC_RASA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE3, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_2);
    GXSetTevKColorSel(GX_TEVSTAGE3, GX_TEV_KCSEL_K0_A);
    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD2, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0xFF, GX_AOP_OR, GX_ALWAYS, 0xFF);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
#ifdef TARGET_PC
    if (WaterLite()) {
        GXSetTevDirect(GX_TEVSTAGE1);
        GXSetTevDirect(GX_TEVSTAGE3);
    }
#endif
    fn_1_15958();
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTevDirect(GX_TEVSTAGE3);
    GXSetNumIndStages(0);
}

static void fn_1_15958(void)
{
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_7D8);
    GXSetVtxAttrFmtv(GX_VTXFMT0, lbl_1_rodata_7F8);
    GXSetArray(GX_VA_POS, lbl_1_rodata_840, 6);
    GXSetArray(GX_VA_CLR0, lbl_1_rodata_900, 2);
    GXSetArray(GX_VA_TEX0, lbl_1_rodata_920, 4);
    GXCallDisplayList(lbl_1_rodata_9A0, 0x60);
}

// vector<u8>(n, fill) allocation + fill
// NONMATCHING: inlined MSL vector fill; logic identical (original keeps temp chains and a signed char copy, 0xF8 vs 0xD4).
void m579::fn_1_159E0(CVecU8 *vec, u32 n, const u8 *fill)
{
    if (n != 0) {
        if (n > (u32)-1) {
            fprintf(&__files[2], "vector length error\n");
            abort();
        }
        u8 *data = (u8 *)operator new(n);
        if (data == 0) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        vec->m_data = data;
        vec->m_size = n;
        vec->m_cap = n;
        u32 cnt = n;
        u8 *p = vec->m_data;
        while (cnt != 0) {
            *p = *fill;
            p++;
            cnt--;
        }
    }
}
