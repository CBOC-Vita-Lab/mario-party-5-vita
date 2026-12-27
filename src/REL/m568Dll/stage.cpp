#include "REL/m568Dll/nomath.h"
#include <dolphin.h>
#include "game/hu3d.h"
#include "game/data.h"
#include "game/object.h"
#include "msm.h"
#include "REL/m568Dll.h"
#ifdef TARGET_PC
#include <stdlib.h>
#include "port/byteswap.h"
// the planes of the stage's triangles: made once with fn_1_F424 instead of for every triangle of every segment test (NULL: no memory, as before)
static m568::Plane *s_planes;
#endif

// structdiff review 2026-12-19 (m568r): remaining DIFFs read against the asm. fn_1_CED4/D0A0/D600/E584/EBC0: cross-unit symbol names
// (bss 9F0, vtables) and spill temporaries only. fn_1_D690/DB20/E7C8: the original's float helper layers (frsp, f18-f31 copies, inlined
// getSeconds) and, for DB20, function-local statics emitted as guarded bss A6C-A78. fn_1_DDA0: the original has one extra compare
// for an empty `case 0`. msmSeSetParam in E7C8 is the same call (mangled vs plain name).

using namespace m568;

static inline float DotCopy(HuVecF *a, HuVecF *b)
{
    return PSVECDotProduct((Vec *)a, (Vec *)b);
}

static const HuVecF lbl_1_rodata_gravityDir = { 0.0f, -0.8660254f, -0.5f }; // fn_1_rodata_258
static const HuVecF lbl_1_rodata_264[4] = {
    { 425.0f, 0.0f, -12500.0f },
    { -425.0f, 0.0f, -14500.0f },
    { 5.0f, 0.0f, -15000.0f },
    { 425.0f, 0.0f, -18000.0f },
};
static const HuVecF lbl_1_rodata_294[7] = {
    { 5.0f, 0.0f, -7500.0f },
    { -425.0f, 0.0f, -8000.0f },
    { 5.0f, 0.0f, -11000.0f },
    { -425.0f, 0.0f, -16500.0f },
    { -425.0f, 0.0f, -19000.0f },
    { 375.0f, 0.0f, -22500.0f },
    { 5.0f, 0.0f, -25000.0f },
};
// debug colours of the collision triangles
static const GXColor lbl_1_rodata_368[15] = {
    { 0xB2, 0x00, 0x00, 0xFF },
    { 0xB2, 0xB2, 0xB2, 0xFF },
    { 0xB2, 0xB2, 0x00, 0xFF },
    { 0xB2, 0x4C, 0x00, 0xFF },
    { 0x00, 0xB2, 0x00, 0xFF },
    { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x00, 0xB2, 0xB2, 0xFF },
    { 0x00, 0x00, 0xB2, 0xFF },
    { 0xB2, 0x00, 0xB2, 0xFF },
    { 0xB2, 0xB2, 0xFF, 0xFF },
    { 0xFF, 0xFF, 0x00, 0xFF },
    { 0x4C, 0x4C, 0x00, 0xFF },
    { 0x4C, 0x00, 0x4C, 0xFF },
    { 0x00, 0x4C, 0x00, 0xFF },
    { 0x00, 0x00, 0x4C, 0xFF },
};

static HuVecF lbl_1_data_464 = { -9654.0f, 8151.0f, 2774.0f }; // light position
static GXColor lbl_1_data_470 = { 0xFF, 0xFF, 0xFF, 0xFF };
static HuVecF lbl_1_data_4E4 = { -0.68376344f, 0.5698029f, 0.45584232f }; // shadow camera direction
static HuVecF lbl_1_bss_A60;                                              // light direction

void m568::getGravityDir(HuVecF *out)
{
    out->x = 0.0f;
    out->y = lbl_1_rodata_gravityDir.y;
    out->z = lbl_1_rodata_gravityDir.z;
}

void m568::getGravity(HuVecF *out, float scale)
{
    float g = 0.0002777777777777778 * (9.80665f * (100.0f * scale));
    PSVECScale((Vec *)&lbl_1_rodata_gravityDir, (Vec *)out, g);
}

void m568::clampToStage(HuVecF *pos, float radius)
{
    CStage *stage = CSingleton<CStage>::GetSingletonPtr();
    float scroll = stage->getScroll();
    float x = pos->x;
    if (x < -800.0f + radius) {
        x = -800.0f + radius;
    } else if (x > 800.0f - radius) {
        x = 800.0f - radius;
    }
    pos->x = x;
    float z = pos->z;
    if (z < radius + (400.0f + scroll)) {
        z = radius + (400.0f + scroll);
    } else if (z > (2200.0f + scroll) - radius) {
        z = (2200.0f + scroll) - radius;
    }
    pos->z = z;
}

void m568::toStageUnit(HuVecF *out, HuVecF *pos, float radius)
{
    CStage *stage = CSingleton<CStage>::GetSingletonPtr();
    float scroll = stage->getScroll();
    float r2 = 2.0f * radius;
    out->x = -1.0f + ((pos->x - (-800.0f + radius)) / ((1600.0f - r2) * 0.5f));
    out->y = 0.0f;
    out->z = -1.0f + ((pos->z - (radius + (400.0f + scroll))) / ((1800.0f - r2) * 0.5f));
}

void m568::setModelShadowMap(HU3DMODELID model)
{
    Hu3DModelShadowMapSet(model);
    Hu3DModelShadowDispOn(model);
    Hu3DModelLayerSet(model, 0);
}

CStage::CStage()
    : m_stageModel(new CModel(0x7B0000))
    , m_model2(new CModel(0x7B0001))
{
    Hu3DLighInit();
    PSVECNormalize((Vec *)&lbl_1_data_464, (Vec *)&lbl_1_bss_A60);
    PSVECScale((Vec *)&lbl_1_bss_A60, (Vec *)&lbl_1_bss_A60, -1.0f);
    HU3DLIGHTID light = Hu3DGLightCreateV(&lbl_1_data_464, &lbl_1_bss_A60, &lbl_1_data_470);
    Hu3DGLightInfinitytSet(light);
    Hu3DShadowCreate(30.0f, 20.0f, 25000.0f);
    HU3DMODELID model = m_stageModel->getMdlId();
    Hu3DModelShadowMapSet(model);
    Hu3DModelShadowDispOn(model);
    Hu3DModelLayerSet(model, 0);
    setupArchive();
    createItems(0, (HuVecF *)lbl_1_rodata_294, 7);
    createItems(1, (HuVecF *)lbl_1_rodata_264, 4);
    m_frame = 0;
    setProc(&nullProc);
}

void CStage::nullProc()
{
}

bool m568::snapToGround(HuVecF *pos)
{
    CStageHit *stage = &static_cast<CStageHit &>(*CSingleton<CStage>::GetSingletonPtr());
    HuVecF top;
    HuVecF bottom;
    top.x = pos->x;
    top.y = 5000.0f;
    top.z = pos->z;
    bottom.x = pos->x;
    bottom.y = -5000.0f;
    bottom.z = pos->z;
    bool hit = stage->hit(pos, &top, &bottom);
    if (!hit) {
        pos->y = 0.0f;
    }
    return hit;
}

void CStage::createItems(int kind, HuVecF *pos, int num)
{
    for (int i = 0; i < num; i++) {
        new CMarker(kind, &pos[i]);
    }
}

void CStage::setupArchive()
{
    m_archive.reset(new CArchive(0x7B0002));
    CArchive *ar = m_archive.get();
    // ENDIAN: the archive tables (triangles, vertices, octree) and counts are stored big-endian
#ifdef TARGET_PC
    {
        // swap by type (the byte tag/name data are left alone): counts are s32, CTriangle is 4 u16, vertices are 3 floats,
        // COctNode is 16 words (triStart, triCount, 6 float box, 8 child indices; fixOctTable converts the children)
        s32 *octCount = (s32 *)ar->find("OctCount");
        s32 *triCount = (s32 *)ar->find("TriangleCount");
        s32 *vtxCount = (s32 *)ar->find("VertexCount");
        byteswap_s32(octCount);
        byteswap_s32(triCount);
        byteswap_s32(vtxCount);
        byteswap_u16_array((u16 *)ar->find("TriangleTable"), *triCount * 4);
        byteswap_float_array((float *)ar->find("VertexTable"), *vtxCount * 3);
        byteswap_u32_array((u32 *)ar->find("OctTable"), *octCount * 16);
        // the index table has no count of its own: it ends at the highest index range any octree node uses
        COctNode *oct = (COctNode *)ar->find("OctTable");
        s32 idxCount = 0;
        for (s32 i = 0; i < *octCount; i++) {
            s32 end = oct[i].triStart + oct[i].triCount;
            if (end > idxCount) {
                idxCount = end;
            }
        }
        byteswap_u16_array((u16 *)ar->find("TriIdxTable"), idxCount);
    }
#endif
    m_triTable = (CTriangle *)ar->find("TriangleTable");
    m_triCount = *(int *)ar->find("TriangleCount");
    m_vertexTable = (HuVecF *)ar->find("VertexTable");
    m_vertexCount = *(int *)ar->find("VertexCount");
    m_octTable = (COctNode *)ar->find("OctTable");
    m_triIdxTable = (u16 *)ar->find("TriIdxTable");
    Hu3DShadowTPLvlSet(0.8f);
    fixOctTable(m_octTable, *(int *)ar->find("OctCount"));
#ifdef TARGET_PC
    free(s_planes);
    s_planes = (Plane *)malloc(m_triCount * sizeof(Plane));
    for (int i = 0; s_planes != NULL && i < m_triCount; i++) {
        const u16 *v = m_triTable[i].v;
        if (v[0] < m_vertexCount && v[1] < m_vertexCount && v[2] < m_vertexCount) {
            fn_1_F424(&s_planes[i], &m_vertexTable[v[0]], &m_vertexTable[v[1]], &m_vertexTable[v[2]]);
        } else {
            free(s_planes);
            s_planes = NULL; // (not seen: a table that points outside; as before then)
        }
    }
#endif
}

void CStage::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_frame++;
    if (m_heiho.get() == NULL && getScroll() < -9000.0f) {
        m_heiho.reset(new CHeiho());
    }
    updateShadow();
}

void CStage::updateShadow()
{
    static float lbl_1_bss_A6C = 12.8f;
    static float lbl_1_bss_A74 = 60.0f;
    if (CGameObject::GetGlobalPhase() != 4) {
        HuVecF up;
        HuVecF at;
        HuVecF pos;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        float z = (100.0f * lbl_1_bss_A6C) + getScroll();
        at.x = 0.0f;
        at.y = 0.0f;
        at.z = z;
        PSVECScale((Vec *)&lbl_1_data_4E4, (Vec *)&pos, -100.0f * lbl_1_bss_A74);
        PSVECAdd((Vec *)&at, (Vec *)&pos, (Vec *)&pos);
        Hu3DShadowPosSet(&pos, &up, &at);
    } else {
        HuVecF up;
        HuVecF at;
        HuVecF pos;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        at.x = 0.0f;
        at.y = 0.0f;
        at.z = 0.0f;
        PSVECScale((Vec *)&lbl_1_data_4E4, (Vec *)&pos, -100.0f * lbl_1_bss_A74);
        PSVECAdd((Vec *)&at, (Vec *)&pos, (Vec *)&pos);
        Hu3DShadowPosSet(&pos, &up, &at);
    }
    Hu3DShadowTPLvlSet(0.35f);
    Hu3DShadowColSet(15, 16, 180);
}

void CStage::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 0:
        break;
    case 4:
        if (m_stageModel.get() != (CModel *)NULL) {
            delete m_stageModel.m_ptr;
            m_stageModel.m_ptr = NULL;
        }
        if (m_model2.get() != (CModel *)NULL) {
            delete m_model2.m_ptr;
            m_model2.m_ptr = NULL;
        }
        m_stageModel.reset(new CModel(0x7B0003));
        HU3DMODELID model = m_stageModel->getMdlId();
        Hu3DModelShadowMapSet(model);
        Hu3DModelShadowDispOn(model);
        Hu3DModelLayerSet(model, 0);
        break;
    }
}

// the original builds the scroll position from small inlined helpers (frames -> seconds -> speed)
static inline float getSeconds(int frame)
{
    float f = (float)frame;
    float t = (float)(0.016666666666666666 * f);
    return t;
}

float CStage::getScroll()
{
    float t = getSeconds(m_frame);
    return 6000.0f + (14.5f * (-100.0f * t));
}

void CStage::drawTriangles(COctNode *node)
{
    if (node == NULL) {
        return;
    }
    HuVecF *vertices = m_vertexTable;
    CTriangle *tris = m_triTable;
    int count = node->triCount;
    u16 *idx = m_triIdxTable + node->triStart;
    for (int i = 0; i < count; i++) {
        CTriangle *tri = &tris[idx[i]];
        HuVecF *v0 = &vertices[tri->v[0]];
        HuVecF *v1 = &vertices[tri->v[1]];
        HuVecF *v2 = &vertices[tri->v[2]];
        const GXColor *col = &lbl_1_rodata_368[tri->color];
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 4);
        GXPosition3f32(v0->x, v0->y, v0->z);
        GXColor4u8(col->r, col->g, col->b, col->a);
        GXPosition3f32(v1->x, v1->y, v1->z);
        GXColor4u8(col->r, col->g, col->b, col->a);
        GXPosition3f32(v2->x, v2->y, v2->z);
        GXColor4u8(col->r, col->g, col->b, col->a);
        GXPosition3f32(v0->x, v0->y, v0->z);
        GXColor4u8(col->r, col->g, col->b, col->a);
    }
}

HuVecF *CStage::getHitNormal()
{
    return &m_hitPlane.n;
}

bool CStage::hit(HuVecF *out, HuVecF *a, HuVecF *b)
{
    COctNode *n0 = findOctNode(m_octTable, a->x, a->y, a->z);
    COctNode *n1 = findOctNode(m_octTable, (a->x + b->x) * 0.5f, (a->y + b->y) * 0.5f, (a->z + b->z) * 0.5f);
    COctNode *n2 = findOctNode(m_octTable, b->x, b->y, b->z);
    if (hitNode(out, a, b, n0)) {
        return true;
    }
    if (n1 != n0 && hitNode(out, a, b, n1)) {
        return true;
    }
    if (n2 != n1 && hitNode(out, a, b, n2)) {
        return true;
    }
    return false;
}

bool CStage::hitNode(HuVecF *out, HuVecF *a, HuVecF *b, COctNode *node)
{
    if (node == NULL) {
        return false;
    }
    int count = node->triCount;
    if (count == 0) {
        return false;
    }
    u16 *idx = m_triIdxTable + node->triStart;
    u16 *end = idx + count;
    CTriangle *tris = m_triTable;
    HuVecF *vertices = m_vertexTable;
    HitCtx ctx;
    ctx.t = 0.0f;
    ctx.tri = NULL;
    ctx.out = out;
    ctx.a = a;
    ctx.b = b;
    while (idx != end) {
        CTriangle *tri = &tris[*idx];
        hitTriangle(&ctx, tri, &vertices[tri->v[0]], &vertices[tri->v[1]], &vertices[tri->v[2]]);
        idx++;
    }
    return ctx.tri != NULL;
}

void CStage::hitTriangle(HitCtx *ctx, CTriangle *tri, HuVecF *v0, HuVecF *v1, HuVecF *v2)
{
    Plane plane;
    HuVecF p;
#ifdef TARGET_PC
    if (s_planes != NULL) {
        plane = s_planes[tri - m_triTable];
    } else
#endif
    fn_1_F424(&plane, v0, v1, v2);
    float da = fn_1_F4C4(&plane, ctx->a);
    float db = fn_1_F4C4(&plane, ctx->b);
    if (!(da < db) && !(da < 0.0f) && !(db > 0.0f)) {
        fn_1_F518(&p, ctx->a, ctx->b, da, db);
        if ((u8)fn_1_F5EC(v0, v1, v2, &p, &plane.n)) {
            if (!(ctx->t <= db)) {
                ctx->t = db;
                ctx->tri = tri;
                HuVecF *out = ctx->out;
                out->x = p.x;
                out->y = p.y;
                out->z = p.z;
                CStage *stage = CSingleton<CStage>::GetSingletonPtr();
                stage->m_hitPlane.n.x = plane.n.x;
                stage->m_hitPlane.n.y = plane.n.y;
                stage->m_hitPlane.n.z = plane.n.z;
                stage->m_hitPlane.d = plane.d;
            }
        }
    }
}

void CStage::project(HuVecF *out, HuVecF *in)
{
    HuVecF tmp;
    float k = m_hitPlane.d + DotCopy(&m_hitPlane.n, in);
    PSVECScale((Vec *)&m_hitPlane.n, (Vec *)&tmp, -k);
    PSVECAdd((Vec *)in, (Vec *)&tmp, (Vec *)out);
}

void m568::playSfxAt(HuVecF *pos, int sfxHandle)
{
    if (sfxHandle >= 0 && omSysExitReq == 0) {
        CStage *stage = CSingleton<CStage>::GetSingletonPtr();
        HuVecF unit;
        unit.x = -1.0f + ((pos->x - -800.0f) / ((1600.0f - 0.0f) * 0.5f));
        unit.y = 0.0f;
        unit.z = -1.0f + ((pos->z - (0.0f + (400.0f + stage->getScroll()))) / ((1800.0f - 0.0f) * 0.5f));
        float x = unit.x;
        if (x < -1.0f) {
            x = -1.0f;
        } else if (x > 1.0f) {
            x = 1.0f;
        }
        float z = unit.z;
        if (z < -1.0f) {
            z = -1.0f;
        } else if (z > 1.0f) {
            z = 1.0f;
        }
        MSM_SEPARAM param;
        param.flag = MSM_SEPARAM_VOL | MSM_SEPARAM_PAN;
        param.vol = (s8)(72.0f + (55.0f * ((1.0f + z) * 0.5f)));
        param.pan = (s8)(64.0f + (24.0f * x));
        msmSeSetParam(sfxHandle, &param);
    }
}

CStage::~CStage()
{
#ifdef TARGET_PC
    free(s_planes);
    s_planes = NULL;
#endif
}
