// structdiff triage (m532r, 2026-12-19): fn_1_0, fn_1_604, fn_1_AEC, fn_1_11E4 DIFF = only DATA/CONST symbol-name noise
// (vtable / singleton / s_objectList labels: orig lbl_1_* vs our mangled names); logic equal to the asm.
// NONMATCHING: CBallShot::CBallShot (fn_1_11E4) is 8 bytes short (accel() inline accessor already added): the original passes &m_accel to the scale
// helper through two stack-spilled reference temps (stw/lwz r0,0x14/0x10(r1)); logic checked against the asm.
// predictPos/aimAt: MWCC reassociates K*sq*0.5 here, the original evaluates (K*sq)*0.5 (register order only).
// fn_1_0/604/9F8/197C only differ in cross-unit symbol names.
#define M532_INLINE_ONUPDATE
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "REL/m532Dll.h"
#include <dolphin/gx.h>
#include "game/hsfex.h"

// TODO(shared header): include/dolphin/gx/GXGeometry.h lacks GXSetVtxAttrFmtv
extern "C" void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);

// ball.cpp: the first unit of the module. The CGameObject vtable (lbl_1_data_B4) and its inline
// destructors/on_update are emitted here.

extern inline double fabs(double x)
{
    return __fabs(x);
}

static CTickTimer lbl_1_bss_0(300);
static CTickTimer lbl_1_bss_4(60);

// bss_8: CSingleton<CMapMan>::ms_pointer, bss_C: CSingleton<CBallModelMan>::ms_pointer
MG_SPEC m532::CMapMan *CSingleton<m532::CMapMan>::ms_pointer MG_SPEC_INIT;
MG_SPEC m532::CBallModelMan *CSingleton<m532::CBallModelMan>::ms_pointer MG_SPEC_INIT;

static inline void setVec(HuVecF *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline float vecMagBase(HuVecF *v)
{
    return VECMag(v);
}

static inline float vecMag(HuVecF *v)
{
    return vecMagBase(v);
}

// two pointer layers: original keeps both the param and the local copy in registers
static inline void normSelf1(HuVecF *v)
{
    HuVecF *p = v;
    HuVecF *q = p;
    VECNormalize(q, q);
}

static inline void scaleSelf(HuVecF *v, float s)
{
    HuVecF *p = v;
    VECScale(p, p, s);
}

static inline void scaleRef(HuVecF &v, float s)
{
    VECScale(&v, &v, s);
}

static inline void transApply(Mtx src, Mtx dst, float x, float y, float z)
{
    PSMTXTransApply(src, dst, x, y, z);
}

static const int ballFileIds[4] = { 0x5A0005, 0x5A0006, 0x5A0007, 0x5A0008 };

m532::CBallModelMan::CBallModelMan()
{
    m_motion = -1;
    m_spr = HuSprAnimRead(HuDataSelHeapReadNum(0x5A0009, 0x10000000, HEAP_MODEL));
    for (int i = 0; i < 4; i++) {
        m_model[i] = new CModel(ballFileIds[i]);
        m_model[i]->setAttr(1);
    }
}

m532::CBallModelMan::~CBallModelMan()
{
}

CModel *m532::CBallModelMan::GetModel(int idx)
{
    CModel *model = GetSingletonPtr()->m_model[idx & 3];
    Hu3DMotionSet(*model, -1);
    model->setAttr(0x40000002);
    return model;
}

s16 m532::CBallModelMan::GetMotion()
{
    return GetSingletonPtr()->m_motion;
}

void m532::CBallModelMan::LoadTex()
{
    HuSprTexLoad(GetSingletonPtr()->m_spr, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
}

m532::CBallOrbit::CBallOrbit(int idx, float angle)
    : m_model(*CBallModelMan::GetModel(idx))
{
    m_angle = angle;
    m_idx = idx;
    m_thrown = 0;
    m_starRotY = &m_model.getObjPtr("star_a")->mesh.base.rot.y;
    m_starRot = idx * 45;
    setLayer(4);
    m_model.setLayer(4);
    m_model.resetAttr(1);
    calcAnchor();
    setVec(&m_pos, m_anchor.x, m_anchor.y - 200.0f, m_anchor.z);
    setVec(&m_lineEnd, m_pos.x, 40.0 + m_pos.y, m_pos.z);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
}

m532::CBallOrbit::~CBallOrbit()
{
}

CHandle m532::CBallOrbit::shoot(HuVecF *target)
{
    if (m_thrown) {
        return 0;
    }
    m_thrown = 1;
    m_model.setAttr(1);
    HuAudFXPlay(0x7AC);
    CBallShot *shot = new CBallShot(&m_pos, target, m_starRot, m_idx);
    return shot->getHandle();
}

HuVecF *m532::CBallOrbit::getPos()
{
    return &m_pos;
}

u8 m532::CBallOrbit::isThrown()
{
    return (u8)m_thrown;
}

void m532::CBallOrbit::update()
{
    move();
    orient();
    *m_starRotY = m_starRot;
    m_starRot += 2.0;
}

void m532::CBallOrbit::calcAnchor()
{
    Mtx rot;
    float ang = m_angle + CSingleton<CMapMan>::GetSingletonPtr()->getRot();
    m_anchor.x = 0.0f;
    m_anchor.y = 1150.0f;
    m_anchor.z = -320.0f;
    PSMTXRotRad(rot, 'y', 0.017453292f * ang);
    PSMTXMultVec(rot, &m_anchor, &m_anchor);
}

void m532::CBallOrbit::move()
{
    HuVecF prev;
    HuVecF diff;
    float len;
    float d;

    calcAnchor();
    VEC_COPY(prev, m_pos);
    VECAdd(&m_vel, &m_pos, &m_pos);
    VECSubtract(&m_pos, &m_anchor, &diff);
    d = vecMag(&diff);
    len = d;
    if (len > 200.0f) {
        VECScale(&diff, &diff, 200.0f / len);
        VECAdd(&m_anchor, &diff, &m_pos);
    }
    m_model.setPos(m_pos);
    VECSubtract(&m_pos, &prev, &m_vel);
    VECScale(&m_vel, &m_vel, 0.98f);
    int k;
    if (m_thrown) {
        k = 1;
    } else {
        k = 2;
    }
    m_vel.y = m_vel.y - (0.27240694f * (float)k);
}

static const HuVecF ballUp = { 0.0f, 1.0f, 0.0f };
static const HuVecF ballLineOfs = { 0.0f, 40.0f, 0.0f };

void m532::CBallOrbit::orient()
{
    HuVecF axis;
    HuVecF dir;
    Mtx mtx;
    float ang;
    float cosAng;

    VECSubtract(&m_anchor, &m_pos, &dir);
    normSelf1(&dir);
    cosAng = VECDotProduct(&dir, (HuVecF *)&ballUp);
    ang = (float)acos(cosAng);
    if (fabs(ang) <= 0.0) {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        m_model.setRot(dir);
        VECAdd(&m_pos, (HuVecF *)&ballLineOfs, &m_lineEnd);
        return;
    }
    VECCrossProduct(&dir, (HuVecF *)&ballUp, &axis);
    PSMTXRotAxisRad(mtx, &axis, -ang);
    transApply(mtx, mtx, m_pos.x, m_pos.y, m_pos.z);
    PSMTXMultVec(mtx, (HuVecF *)&ballLineOfs, &m_lineEnd);
    Hu3DMtxRotGet(mtx, &dir);
    m_model.setRot(dir);
}

static const GXVtxDescList ballVtxDesc[3] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};

static const GXVtxAttrFmtList ballVtxAttr[3] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

void m532::CBallOrbit::draw(Mtx *mtx)
{
    HuVecF *p1;
    HuVecF *p2;

    GXLoadPosMtxImm(*mtx, 0);
    GXSetNumChans(0);
    CBallModelMan::LoadTex();
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)ballVtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)ballVtxAttr);
    GXEnableTexOffsets(GX_TEXCOORD0, GX_TRUE, GX_FALSE);
    GXSetLineWidth(24, GX_TO_ONE);
    p1 = &m_anchor;
    p2 = &m_lineEnd;
    GXBegin(GX_LINES, GX_VTXFMT0, 2);
    GXPosition3f32(p1->x, p1->y, p1->z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(p2->x, p2->y, p2->z);
    GXTexCoord2f32(0.0f, 1.0f);
}

m532::CBallShot::CBallShot(HuVecF *start, HuVecF *target, float starRot, int idx)
    : m_proc(&proc_fly), m_model(*CBallModelMan::GetModel(idx))
{
    HuVecF diff;
    float dist;

    m_done = 0;
    VEC_COPY(m_pos, *start);
    VEC_COPY(m_target, *target);
    m_starRotY = &m_model.getObjPtr("star_a")->mesh.base.rot.y;
    m_starRot = starRot;
    m_model.setLayer(4);
    m_model.resetAttr(1);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    VECSubtract(target, start, &m_accel);
    VECNormalize(&m_accel, &m_accel);
    scaleRef(accel(), 0.27240694f);
    VECSubtract(target, start, &diff);
    dist = vecMag(&diff);
    m_dist = dist;
}

m532::CBallShot::~CBallShot()
{
}

u8 m532::CBallShot::isDone()
{
    return (u8)m_done;
}

HuVecF *m532::CBallShot::getPos()
{
    return &m_pos;
}

static inline float toFrames(float t)
{
    return 60.0f * t;
}

static inline float sqr(float a)
{
    return a * a;
}

HuVecF *m532::CBallShot::predictPos(HuVecF *out, float t)
{
    float t60;

    out->x = m_pos.x;
    out->y = m_pos.y;
    out->z = m_pos.z;
    t60 = toFrames(t);
    out->x = out->x + (m_vel.x * t60);
    out->z = out->z + (m_vel.z * t60);
    out->y = out->y + ((m_vel.y * t60) - (0.27240694f * sqr(t60) * 0.5f));
    return out;
}

void m532::CBallShot::reset(HuVecF *pos)
{
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    setProc(&proc_idle);
}

void m532::CBallShot::aimAt(HuVecF *target)
{
    HuVecF diff;
    float frames;
    double dx;
    double dz;
    float sq;
    float dist;

    m_target.x = target->x;
    m_target.y = target->y;
    m_target.z = target->z;
    dz = target->z - m_pos.z;
    dx = target->x - m_pos.x;
    m_vel.x = dx;
    m_vel.y = 0.0f;
    m_vel.z = dz;
    frames = 54.0f;
    VECScale(&m_vel, &m_vel, (float)(1.0 / frames));
    sq = frames * frames;
    m_vel.y = ((target->y - m_pos.y) + (0.27240694f * sq * 0.5f)) / frames;
    VECSubtract(target, &m_pos, &diff);
    dist = vecMag(&diff);
    m_dist = dist;
    m_done = 0;
    setProc(&proc_fall);
}

void m532::CBallShot::update()
{
    if (!(this->*m_proc)()) {
        delete this;
        return;
    }
    m_model.setPos(m_pos);
    *m_starRotY = m_starRot;
    m_starRot += 2.0;
}

bool m532::CBallShot::proc_idle()
{
    return true;
}

bool m532::CBallShot::proc_fly()
{
    VECAdd(&m_vel, &m_pos, &m_pos);
    VECAdd(&m_accel, &m_vel, &m_vel);
    if (checkLand()) {
        onHit();
    }
    return true;
}

void m532::CBallShot::onHit()
{
    m_model.resetAttr(0x40000003);
    HuAudFXPlay(0x7AE);
    setProc(&proc_wait);
}

bool m532::CBallShot::proc_wait()
{
    bool ret;
    if (Hu3DMotionEndCheck(m_model)) {
        ret = false;
    } else {
        ret = true;
    }
    return ret;
}

bool m532::CBallShot::proc_fall()
{
    VECAdd(&m_vel, &m_pos, &m_pos);
    m_vel.y = m_vel.y - 0.27240694f;
    if (checkLand()) {
        PlaySe3D(0x7B1, &m_pos);
        setProc(&proc_idle);
    }
    return true;
}

u8 m532::CBallShot::checkLand()
{
    HuVecF diff;
    float dist;
    float d;

    VECSubtract(&m_target, &m_pos, &diff);
    d = vecMag(&diff);
    dist = d;
    if (m_vel.y < 0.0f) {
        if (m_pos.y <= m_target.y) {
            m_done = 1;
            m_pos.x = m_target.x;
            m_pos.y = m_target.y;
            m_pos.z = m_target.z;
        }
    }
    m_dist = dist;
    return m_done;
}
