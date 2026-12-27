#define M511_REAL_MATH
#include <math.h>
#include "REL/m579Dll.h"
#include "game/data.h"

class CWaterDrop;

extern "C" {
// TODO(shared header): include/dolphin/gx/GXGeometry.h lacks GXSetVtxAttrFmtv
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, const GXVtxAttrFmtList *list);
}
// free helpers use C++ linkage: extern "C" functions that use class templates are emitted out of address order
void fn_1_9D00(void);
void fn_1_9DD0(void);
void fn_1_9E00(CWaterDrop *drop);
void fn_1_9E80(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_A26C(void);
void fn_1_A33C(void);
void fn_1_A36C(CWaterSpark *spark);
void fn_1_A3EC(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_A818(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_A850(void);
void fn_1_A924(void);
void fn_1_A954(m579::CRipple *ripple);
void fn_1_A97C(m579::CRipple *ripple);
void fn_1_AA44(m579::CRipple *ripple, Mtx mtx);
void fn_1_AEA0(CLinkList<CWaterDrop> *list, void (*func)(CWaterDrop *));
void fn_1_AF00(CLinkList<CWaterSpark> *list, void (*func)(CWaterSpark *));
void fn_1_AF60(CLinkList<m579::CRipple> *list, void (*func)(m579::CRipple *));
void fn_1_B0A8(CWaterSpark *begin, CLinkNodeBase *end, void (*func)(CWaterSpark *));
void fn_1_B108(CWaterDrop *begin, CLinkNodeBase *end, void (*func)(CWaterDrop *));

// the three particle families: nodes are the objects themselves (node 8 bytes, then model id, count)
class CWaterDrop : public CLinkNode<CWaterDrop> {
public:
    CWaterDrop(HuVecF *pos);
    ~CWaterDrop();

    HU3DMODELID m_model; // 0x8
    int m_count;         // 0xC
};

static const s32 lbl_1_rodata_280[3] = { 0x850003, 0x850004, 0x850005 };
static const HuVecF lbl_1_rodata_2B4 = { 0.0f, 0.0f, 75.0f };
static const GXColor lbl_1_rodata_2C0[8] = {
    { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0xFF, 0xFF, 0xC0, 0xFF },
    { 0xFF, 0xC0, 0xFF, 0xFF },
    { 0xFF, 0xC0, 0xC0, 0xFF },
    { 0xC0, 0xFF, 0xFF, 0xFF },
    { 0xC0, 0xFF, 0xC0, 0xFF },
    { 0xC0, 0xC0, 0xFF, 0xFF },
    { 0xFF, 0xFF, 0xFF, 0xFF },
};
static const GXColor lbl_1_rodata_330 = { 0, 0, 0, 0 };
static const GXVtxDescList lbl_1_rodata_334[3] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
static const GXVtxAttrFmtList lbl_1_rodata_34C[3] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, (GXCompCnt)0, (GXCompType)0, 0 },
};

static CLinkList<CWaterDrop> lbl_1_bss_A54;
static CLinkList<CWaterSpark> lbl_1_bss_A68;
static CLinkList<m579::CRipple> lbl_1_bss_A7C;

// VARS OK: fn_1_97CC/98E0/996C/9A70 (CWater ctor/dtor/singleton helpers) and fn_1_9B30/A084 (CWaterDrop/CWaterSpark
// ctors) differ from the target only by cross-unit symbol names (ms_pointer, vtable, s_objectList, .data labels).
m579::CWater::CWater()
{
    int i;
    for (i = 0; i < 3; i++) {
        m_anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_280[i], 0x10000000, HEAP_MODEL));
        HuSprAnimLock(m_anim[i]);
    }
}

m579::CWater::~CWater()
{
    int i;
    fn_1_9D00();
    fn_1_A26C();
    fn_1_A850();
    for (i = 0; i < 3; i++) {
        HuSprAnimKill(m_anim[i]);
    }
}

ANIMDATA *m579::CWater::getAnim(int idx)
{
    return CSingleton<m579::CWater>::GetSingletonPtr()->m_anim[idx];
}

void m579::CWater::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m579::CWater::on_update()
{
    fn_1_9DD0();
    fn_1_A33C();
    fn_1_A924();
}

CWaterDrop::CWaterDrop(HuVecF *pos)
{
    lbl_1_bss_A54.InsertBack(this);
    ANIMDATA *anim = m579::CWater::getAnim(0);
    m_model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 5);
    Hu3DParticleScaleSet(m_model, 100.0f);
    Hu3DParticleHookSet(m_model, fn_1_9E80);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_count = 0;
}


CWaterDrop::~CWaterDrop()
{
    Hu3DModelKill(m_model);
}

void fn_1_9D00(void)
{
    while (!lbl_1_bss_A54.IsEmpty()) {
        CWaterDrop *drop = lbl_1_bss_A54.Last();
        delete drop;
    }
}

void fn_1_9DD0(void)
{
    fn_1_AEA0(&lbl_1_bss_A54, fn_1_9E00);
}

void fn_1_9E00(CWaterDrop *drop)
{
    s16 *hook = (s16 *)Hu3DData[drop->m_model].hookData;
    if (*hook < 0) {
        delete drop;
    }
}

void fn_1_9E80(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *p;
    HU3DPARTICLEDATA *q;
    int g;
    int b;
    int a;
    int count;
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    if (particleP->count == 0) {
        for (p = particleP->data; p != end; p++) {
            p->vel.x = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            p->vel.y = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            p->vel.z = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            p->pos.x = p->pos.y = p->pos.z = 0.0f;
            p->color.r = 0x80;
            p->color.g = 0xFF;
            p->color.b = 0xFF;
            p->color.a = 0x80;
        }
    }
    count = 0;
    for (q = particleP->data; q != end; q++) {
        q->vel.y = q->vel.y - 0.27240694444444447;
        VECScale(&q->vel, &q->vel, 0.8f);
        VECAdd(&q->vel, &q->pos, &q->pos);
        q->color.r = 0xFF;
        g = q->color.g;
        g += 0x20;
        if (g > 0xFF) {
            g = 0xFF;
        }
        q->color.g = g;
        b = q->color.b;
        b += 0x20;
        if (b > 0xFF) {
            b = 0xFF;
        }
        q->color.b = b;
        a = q->color.a;
        a -= 8;
        if (a < 0) {
            a = 0;
            q->scale = 0.0f;
            particleP->dataCnt = -1;
        }
        q->color.a = a;
        count++;
    }
    particleP->emitCnt = count;
}

CWaterSpark::CWaterSpark(HuVecF *pos)
{
    lbl_1_bss_A68.InsertBack(this);
    ANIMDATA *anim = m579::CWater::getAnim(2);
    m_model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 5);
    Hu3DParticleScaleSet(m_model, 30.0f + (50.0f * CRandom::randomMantissa()));
    Hu3DParticleHookSet(m_model, fn_1_A3EC);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_count = 0;
}


CWaterSpark::~CWaterSpark()
{
    Hu3DModelKill(m_model);
}

void fn_1_A26C(void)
{
    while (!lbl_1_bss_A68.IsEmpty()) {
        CWaterSpark *spark = lbl_1_bss_A68.Last();
        delete spark;
    }
}

void fn_1_A33C(void)
{
    fn_1_AF00(&lbl_1_bss_A68, fn_1_A36C);
}

void fn_1_A36C(CWaterSpark *spark)
{
    s16 *hook = (s16 *)Hu3DData[spark->m_model].hookData;
    if (*hook < 0) {
        delete spark;
    }
}

void fn_1_A3EC(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HuVecF v;
    Mtx rotX;
    Mtx rotY;
    HU3DPARTICLEDATA *p;
    HU3DPARTICLEDATA *q;
    const GXColor *col;
    int a;
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    if (particleP->count == 0) {
        for (p = particleP->data; p != end; p++) {
            float k = 0.016666668f;
            PSMTXRotRad(rotX, 'X', 0.017453292f * ((180.0f * CRandom::randomMantissa()) - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * ((360.0f * CRandom::randomMantissa()) - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, (Vec *)&lbl_1_rodata_2B4, (Vec *)&v);
            p->vel.x = v.x * k;
            p->vel.y = v.y * k;
            p->vel.z = v.z * k;
            p->pos.x = v.x;
            p->pos.y = v.y;
            p->pos.z = v.z;
            col = &lbl_1_rodata_2C0[CRandom::irandom() & 7];
            p->color = *col;
            p->zRot = (3.141592653589793 * (360.0f * CRandom::randomMantissa())) / 180.0;
        }
    }
    for (q = particleP->data; q != end; q++) {
        VECAdd(&q->vel, &q->pos, &q->pos);
        a = q->color.a;
        a -= particleP->emitCnt;
        if (a < 0) {
            a = 0;
            q->scale = 0.0f;
            particleP->dataCnt = -1;
        }
        q->color.a = a;
        q->zRot = (3.141592653589793 * (5.0 + (180.0 * (q->zRot / 3.141592653589793)))) / 180.0;
    }
    particleP->emitCnt += 1;
}

m579::CRipple::CRipple(HuVecF *pos, float radius)
    : CModel(fn_1_A818)
    , m_pos(*pos)
{
    m_scale = 0.1 * radius;
    m_max = radius;
    m_alpha = 0xFF;
    lbl_1_bss_A7C.InsertBack(this);
    setHookData(this);
    setLayer(1);
}


m579::CRipple::~CRipple()
{
}

void fn_1_A818(HU3DMODEL *modelP, Mtx *mtx)
{
    fn_1_AA44((m579::CRipple *)modelP->hookData, *mtx);
}

void fn_1_A850(void)
{
    while (!lbl_1_bss_A7C.IsEmpty()) {
        m579::CRipple *ripple = lbl_1_bss_A7C.Last();
        delete ripple;
    }
}

void fn_1_A924(void)
{
    fn_1_AF60(&lbl_1_bss_A7C, fn_1_A954);
}

void fn_1_A954(m579::CRipple *ripple)
{
    fn_1_A97C(ripple);
}

void fn_1_A97C(m579::CRipple *ripple)
{
    ripple->m_alpha = 255.0 * (1.0 - (ripple->m_scale / ripple->m_max));
    if ((ripple->m_scale += ripple->m_max / 48.0) >= ripple->m_max) {
        delete ripple;
    }
}

// NONMATCHING: logic proven against the asm (structdiff: only the register/stack layout differs). The original keeps
// the address of the Mtx local passed to GXLoadTexMtxImm in a saved register (r26: "addi r26,r1,20; mr r3,r26"),
// ours passes it directly, so ours is 16 bytes shorter in the frame and one register less.
void fn_1_AA44(m579::CRipple *ripple, Mtx mtx)
{
    Mtx m;
    PSMTXScale(m, ripple->m_scale, 1.0f, ripple->m_scale);
    PSMTXTransApply(m, m, ripple->m_pos.x, -150.0f, ripple->m_pos.z);
    PSMTXConcat(mtx, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR_NULL, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    ANIMDATA *anim = m579::CWater::getAnim(1);
    HuSprTexLoad(anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    PSMTXIdentity(m);
    GXLoadTexMtxImm(m, 0x1E, GX_MTX2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x1E, GX_FALSE, 0x7D);
    GXColor col1 = lbl_1_rodata_330;
    col1.a = (u8)(int)ripple->m_alpha;
    GXSetTevColor(GX_TEVREG0, col1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_334);
    GXSetVtxAttrFmtv(GX_VTXFMT0, lbl_1_rodata_34C);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, 1.0f, -0.5f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, 1.0f, -0.5f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.5f, 1.0f, 0.5f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 1.0f, 0.5f);
    GXTexCoord2f32(1.0f, 1.0f);
}

void fn_1_AEA0(CLinkList<CWaterDrop> *list, void (*func)(CWaterDrop *))
{
    fn_1_B108(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

void fn_1_AF00(CLinkList<CWaterSpark> *list, void (*func)(CWaterSpark *))
{
    fn_1_B0A8(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

void fn_1_AF60(CLinkList<m579::CRipple> *list, void (*func)(m579::CRipple *))
{
    if (!list->IsEmpty()) {
        CLinkList<m579::CRipple> tmp;
        list->Copy(&tmp);
        while (!tmp.IsEmpty()) {
            m579::CRipple *node = tmp.Begin();
            node->removeLink();
            list->InsertBack(node);
            func(node);
        }
    }
}

void fn_1_B0A8(CWaterSpark *begin, CLinkNodeBase *end, void (*func)(CWaterSpark *))
{
    while ((CLinkNodeBase *)begin != end) {
#ifdef TARGET_PC
        // ORIGINAL BUG: func may delete begin, then begin->next is read from freed memory
        CWaterSpark *next = begin->next();
        func(begin);
        begin = next;
#else
        func(begin);
        begin = begin->next();
#endif
    }
}

void fn_1_B108(CWaterDrop *begin, CLinkNodeBase *end, void (*func)(CWaterDrop *))
{
    while ((CLinkNodeBase *)begin != end) {
#ifdef TARGET_PC
        // ORIGINAL BUG: func may delete begin, then begin->next is read from freed memory
        CWaterDrop *next = begin->next();
        func(begin);
        begin = next;
#else
        func(begin);
        begin = begin->next();
#endif
    }
}
