#include "REL/m511Dll.h"
#include <dolphin/gx.h>

extern "C" {
void fn_1_EB20(HU3DMODEL *model, Mtx *mtx);
void fn_1_EDD8(void);
void fn_1_EED8(int player, HuVecF *pos, int idx, float pitch);
void fn_1_F010(void);
void fn_1_F074(void);
void fn_1_F0D8(int player);
void fn_1_F2C8(m511::CStarYaji *yaji);
void fn_1_EEA8(void);
void fn_1_F148(m511::CStarYaji *yaji);
void fn_1_F47C(m511::CStarYaji *yaji, Mtx mtx);
void fn_1_F95C(CLinkList<m511::CStarYaji> *list, void (*func)(m511::CStarYaji *));
void fn_1_F9BC(m511::CStarYaji *begin, m511::CStarYaji *end, void (*func)(m511::CStarYaji *));
// TODO(shared header): other units
void fn_1_DAB8(int idx, Vec *out);
float fn_1_884(float a, float b);
}

static const int s_cameraBit[4] = { 1, 2, 4, 8 };

CLinkList<m511::CStarYaji> m511::CStarYajiMan::yajiList;

m511::CStarYajiMan::CStarYajiMan()
{
}

m511::CStarYajiMan::~CStarYajiMan()
{
    fn_1_EDD8();
}

void m511::CStarYajiMan::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m511::CStarYajiMan::on_update()
{
    fn_1_EEA8();
}

extern "C" void fn_1_EB20(HU3DMODEL *model, Mtx *mtx)
{
    m511::CStarYaji *yaji = (m511::CStarYaji *)model->hookData;
    if (yaji->m_active && yaji->m_visible) {
        fn_1_F47C(yaji, *mtx);
    }
}

#ifdef TARGET_PC
extern "C" {
#include "game/EnvelopeExec.h"
}
static int yajiIdle(const HU3DMODEL *model)
{
    return (u8)((const m511::CStarYaji *)model->hookData)->m_alpha == 0; // blended with alpha 0
}
#endif

m511::CStarYaji::CStarYaji(int player, int arg2)
    : m_active(0)
    , m_visible(1)
    , m_rotY(0.0f)
    , m_alpha(0.0f)
    , m_frame(0)
    , m_player(player)
    , m_arg2(arg2)
{
    CStarYajiMan::yajiList.InsertBack(this);
    int mdl = Hu3DHookFuncCreate(fn_1_EB20);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_EB20); // draws only
    Hu3DHookIdleSet((const void *)fn_1_EB20, yajiIdle);
#endif
    m_model = mdl;
    HU3DMODEL *data = &Hu3DData[(s16)mdl];
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(mdl, 6);
    Hu3DModelCameraSet(mdl, (u16)s_cameraBit[player]);
    data->hookData = this;
    CEffect *effect = CEffect::GetSingletonPtr();
    m_anim = effect->GetAnim(3);
}

m511::CStarYaji::~CStarYaji()
{
    Hu3DModelKill(m_model);
}

extern "C" void fn_1_EDD8(void)
{
    while (!m511::CStarYajiMan::yajiList.IsEmpty()) {
        delete m511::CStarYajiMan::yajiList.Last();
    }
}

extern "C" void fn_1_EEA8(void)
{
    fn_1_F95C(&m511::CStarYajiMan::yajiList, fn_1_F148);
}

extern "C" void fn_1_EED8(int player, HuVecF *pos, int idx, float pitch)
{
    m511::CStarYaji *yaji;
    m511::CStarYaji *end;
    for (yaji = m511::CStarYajiMan::yajiList.Begin(), end = m511::CStarYajiMan::yajiList.End(); yaji != end; yaji = yaji->next()) {
        if (yaji->m_player == player) {
            Vec target;
            fn_1_DAB8(idx, &target);
            if (target.x != pos->x || target.z != pos->z) {
                float ang = (float)(180.0 * (atan2((double)(target.x - pos->x), (double)(target.z - pos->z)) / 3.141592653589793));
                yaji->m_pitch = pitch;
                yaji->m_rotY = ang;
                yaji->m_visible = 1;
            } else {
                yaji->m_visible = 0;
            }
            yaji->m_target = idx;
            yaji->m_pos.x = pos->x;
            yaji->m_pos.y = pos->y;
            yaji->m_pos.z = pos->z;
            return;
        }
    }
}

extern "C" void fn_1_F010(void)
{
    m511::CStarYaji *yaji;
    m511::CStarYaji *end;
    for (yaji = m511::CStarYajiMan::yajiList.Begin(), end = m511::CStarYajiMan::yajiList.End(); yaji != end; yaji = yaji->next()) {
        yaji->m_active = 1;
    }
}

extern "C" void fn_1_F074(void)
{
    m511::CStarYaji *yaji;
    m511::CStarYaji *end;
    for (yaji = m511::CStarYajiMan::yajiList.Begin(), end = m511::CStarYajiMan::yajiList.End(); yaji != end; yaji = yaji->next()) {
        yaji->m_active = 0;
    }
}

extern "C" void fn_1_F0D8(int player)
{
    m511::CStarYaji *yaji;
    m511::CStarYaji *end;
    for (yaji = m511::CStarYajiMan::yajiList.Begin(), end = m511::CStarYajiMan::yajiList.End(); yaji != end; yaji = yaji->next()) {
        if (yaji->m_player == player) {
            yaji->m_active = 0;
        }
    }
}

extern "C" void fn_1_F148(m511::CStarYaji *yaji)
{
    float a;
    float diff;
    float tilt;
    if (yaji->m_active) {
        if ((yaji->m_alpha += 10.0f) > 192.0f) {
            yaji->m_alpha = 192.0f;
        }
    } else {
        if ((yaji->m_alpha -= 10.0f) < 0.0f) {
            yaji->m_alpha = 0.0f;
        }
    }
    yaji->m_frame++;
    diff = fn_1_884(yaji->m_rotY, yaji->m_pitch);
    if (diff < 0.0f) {
        a = -diff;
    } else {
        a = diff;
    }
    tilt = -(90.0f - a) / 4.0f;
    Hu3DModelRotSet(yaji->m_model, tilt, yaji->m_rotY, 0.0f);
    Hu3DModelPosSet(yaji->m_model, yaji->m_pos.x, 100.0f + yaji->m_pos.y, yaji->m_pos.z);
}

extern "C" void fn_1_F2C8(m511::CStarYaji *yaji)
{
    Mtx texMtx;
    HuSprTexLoad(yaji->m_anim, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    PSMTXIdentity(texMtx);
    GXLoadTexMtxImm(texMtx, 0x1E, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x1E, GX_FALSE, 0x7D);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0xFF, GX_AOP_OR, GX_ALWAYS, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
}

extern "C" void fn_1_F47C(m511::CStarYaji *yaji, Mtx mtx)
{
    // function-local tables: the original emits them in .rodata at this function (after earlier functions' literals)
    static const float s_arrowPos[8][2] = {
        { 0.0f, 400.0f },
        { 50.0f, 300.0f },
        { 25.0f, 300.0f },
        { 25.0f, 200.0f },
        { 0.0f, 200.0f },
        { -25.0f, 200.0f },
        { -25.0f, 300.0f },
        { -50.0f, 300.0f },
    };
    static const float s_arrowUV[8][2] = {
        { 0.0f, 0.0f },
        { -0.5f, 2.0f },
        { -0.25f, 2.0f },
        { -0.25f, 4.0f },
        { 0.0f, 4.0f },
        { 0.25f, 4.0f },
        { 0.25f, 2.0f },
        { 0.5f, 2.0f },
    };
    static const GXColor s_arrowColor = { 0xFF, 0x00, 0x00, 0xFF };
    Mtx texMtx;

    float scale;
    float texV;
    float zOfs;
    GXLoadPosMtxImm(mtx, 0);
    HuSprTexLoad(yaji->m_anim, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    PSMTXIdentity(texMtx);
    GXLoadTexMtxImm(texMtx, 0x1E, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x1E, GX_FALSE, 0x7D);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0xFF, GX_AOP_OR, GX_ALWAYS, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    scale = 1.0f;
    GXColor color = s_arrowColor;
    color.a = (u8)yaji->m_alpha;
    if (yaji->m_target == 5) {
        color.g = (u8)(255.0f * ((float)(yaji->m_frame & 0x1F) / 31.0f));
        scale = 1.0f + ((float)(yaji->m_frame & 0x1F) / 31.0f);
    }

    GXSetTevColor(GX_TEVREG0, color);
    texV = (float)(yaji->m_frame & 0xF) / 16.0f;
    zOfs = (100.0f * ((float)(yaji->m_frame & 0x1F) / 32.0f)) - 100.0f;
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 8);
    for (int i = 0; i < 8; i++) {
        float px = scale * s_arrowPos[i][0];
        float pz = 200.0f + (scale * (s_arrowPos[i][1] - 200.0f));
        GXPosition3f32(px, 0.0f, pz + zOfs);
        GXTexCoord2f32(s_arrowUV[i][0], texV + s_arrowUV[i][1]);
    }
}

extern "C" void fn_1_F95C(CLinkList<m511::CStarYaji> *list, void (*func)(m511::CStarYaji *))
{
    fn_1_F9BC(list->Begin(), list->End(), func);
}

#pragma auto_inline off
extern "C" void fn_1_F9BC(m511::CStarYaji *begin, m511::CStarYaji *end, void (*func)(m511::CStarYaji *))
{
    while (begin != end) {
        func(begin);
        begin = begin->next();
    }
}
#pragma auto_inline reset
