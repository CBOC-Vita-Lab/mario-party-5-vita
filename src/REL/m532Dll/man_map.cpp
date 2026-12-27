// structdiff triage (m532r, 2026-12-19): fn_1_A334, fn_1_A3C0, fn_1_AA64 and the ctor fn_1_9D7C DIFF = only DATA/CONST
// symbol noise (vtable / singleton labels, ptmf data offsets); fn_1_ABE4 (vector<ulong>::insert) re-read against the asm:
// same length check, in-place memmove path with alias fix-up and realloc path (doubling), only the inline layers differ.
// NONMATCHING: CMapMan::CMapMan (fn_1_9D7C, 4 bytes larger), shootNearest (fn_1_A6C0), on_update (fn_1_A814),
// initFog (fn_1_A874) and the std::vector insert specialization (fn_1_ABE4): equivalent logic, different
// instruction scheduling / inlining. Remaining diffs elsewhere in this unit are cross-unit symbol names.
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "game/pad.h"
#include "REL/m532Dll.h"
#include "game/audio.h"
#include <dolphin/gx.h>

extern inline double fabs(double x)
{
    return __fabs(x);
}

static inline float mapVecMagBase(HuVecF *v)
{
    return VECMag(v);
}

static inline float mapVecMag(HuVecF *v)
{
    return mapVecMagBase(v);
}

static inline unsigned long *ballsBegin(std::vector<unsigned int> &v)
{
    unsigned long **pd = &v.m_data;
    return *pd;
}

extern "C" void fn_1_7084(s16 camBit, HuVecF *dir, HuVecF *pos, float depth, float range);

// Camera object methods that the original links into this unit (0x9B9C..0x9D7C).

void m532::CCameraObj::motion_start()
{
    HU3DMOTID mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x5A0000, 0x10000000, HEAP_MODEL));
    m_motionMdl = Hu3DModelCameraCreate(mot, 1);
    Hu3DCameraMotionStart(m_motionMdl, 1);
}

void m532::CCameraObj::motion_kill()
{
    Hu3DModelKill(m_motionMdl);
    m_motionMdl = -1;
}

void m532::CCameraObj::debug_update()
{
    u32 btn = HuPadBtnDown[0];
    if (btn & 0x800) {
        m_debugOn = !m_debugOn;
    }
    if (m_debugOn) {
        if (btn & 0x40) {
            m_debugFlag = !m_debugFlag;
        }
        if (m_debugFlag == 0) {
            m_debugCam.debugView(0);
        }
        if (HuPadBtnDown[0] & 0x20) {
            m_debugCam = m_camera;
        }
        m_debugCam.writePos(1);
        HuVecF *pos = (HuVecF *)&m_debugCam;
        HuVecF *target = (HuVecF *)&m_debugCam + 2;
        HuVecF *up = (HuVecF *)&m_debugCam + 1;
        u8 flag = m_debugFlag ? 0xFF : 0;
    }
}

static CTickTimer lbl_1_bss_A48(300);
static CTickTimer lbl_1_bss_A4C(60);

static const m532::CFogParam defaultFog = { GX_FOG_NONE, 0.0f, 0.0f, { 0, 0, 0, 0 } };
static const GXColor fogOffColor = { 0, 0, 0, 0 };

static void fogHook(s16 layerNo);
static void fogOffHook(s16 layerNo);

m532::CMapMan::CMapMan()
    : CModel(0x5A0001), m_bgModel(0x5A0002), m_floorModel(0x5A0003), m_stageModel(0x5A0004)
{
    m_sunRotY = &getObjPtr("tenmen_sun")->mesh.base.rot.y;
    m_sunRotYb = &getObjPtr("tenmen_sun_b")->mesh.base.rot.y;
    m_rot = 11.25f;
    m_rotSpeed = 0.0f;
    m_seHandle = 0;
    setLayer(2);
    setAttr(0x40000001);
    m_bgModel.setLayer(0);
    m_floorModel.setLayer(1);
    m_stageModel.setLayer(2);
    m_stageModel.setShadowMap();
    HSFOBJECT *kaidan = m_stageModel.getObjPtr("kaidan");
    kaidan->flags |= 0x4000;
    int lights = Hu3DModelLightInfoSet(*(CModel *)this, 1);
    // 19 Dec review: these asserts report "man_map.cpp" in the original (ASSERT_LINE here meant singleton.h)
    ((lights > 0) ? ((void)0) : (void)(__assert_fail("lights > 0", "man_map.cpp", 53)));
    HU3DLIGHTID light_id = Hu3DModelLightIdGet(*(CModel *)this, "inf_light1");
    ((light_id >= 0) ? ((void)0) : (void)(__assert_fail("light_id >= 0", "man_map.cpp", 59)));
    HuVecF lightPos;
    HuVecF lightDir;
    GXColor lightColor;
    Hu3DGLightParamGet(light_id, &lightPos, &lightDir, &lightColor);
    HuVecF shadowTarget = { 0.0f, 170.0f, 300.0f };
    fn_1_7084(1, &lightDir, &shadowTarget, 680.0f, 445.0f);
    setShadowMap();
    initFog();
    Hu3DLayerHookSet(0, fogOffHook);
    Hu3DLayerHookSet(1, fogHook);
    Hu3DLayerHookSet(7, fogOffHook);
    for (int i = 0; i < 16; i++) {
        float ang = (float)(360.0 * ((0.5 + (double)i) * 0.0625));
        CBallOrbit *ball = new CBallOrbit(i, ang);
        unsigned long handle = ball->getHandle();
        m_balls.insert(m_balls.end(), 1, handle);
    }
}

m532::CMapMan::~CMapMan()
{
}

void m532::CMapMan::startSun()
{
    m_rotSpeed = 1.125f;
    m_seHandle = HuAudFXPlay(0x7AB);
}

void m532::CMapMan::stopSun()
{
    m_rotSpeed = 0.0f;
    HuAudFXStop(m_seHandle);
}

float m532::CMapMan::getRot()
{
    return m_rot;
}

bool m532::CMapMan::isBallNear(float x)
{
    unsigned long *it = ballsBegin(m_balls);
    unsigned long *end = m_balls.end();
    for (; it != end; it++) {
        CBallOrbit *ball = (CBallOrbit *)CActor::GetPtr(*it);
        if (ball->isThrown()) {
            continue;
        }
        HuVecF *pos = ball->getPos();
        if (pos->z <= 0.0f) {
            continue;
        }
        if (fabs(x - pos->x) < 20.0) {
            return true;
        }
    }
    return false;
}

CHandle m532::CMapMan::shootNearest(HuVecF *target)
{
    HuVecF diff;
    unsigned long *it = ballsBegin(m_balls);
    unsigned long *end = m_balls.end();
    CBallOrbit *best = 0;
    float bestDist = 10000.0f;
    for (; it != end; it++) {
        CBallOrbit *ball = (CBallOrbit *)CActor::GetPtr(*it);
        if (!ball->isThrown()) {
            HuVecF *pos = ball->getPos();
            float d;
            float dist;
            VECSubtract(target, pos, &diff);
            d = mapVecMag(&diff);
            dist = d;
            if (bestDist > dist) {
                bestDist = dist;
                best = ball;
            }
        }
    }
    if (best == 0) {
        return 0;
    }
    return best->shoot(target);
}

void m532::CMapMan::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m532::CMapMan::on_update()
{
    if ((m_rot += m_rotSpeed) >= 360.0f) {
        m_rot = m_rot - 360.0f;
    }
    *m_sunRotY = m_rot;
    *m_sunRotYb = -m_rot;
}

void m532::CMapMan::initFog()
{
    HU3DMODELID id = (HU3DMODELID) * (CModel *)this;
    HU3DMODEL *model = &Hu3DData[id];
    if (model->hsf->sceneNum > 0) {
        HSFSCENE *scene = model->hsf->scene;
        CFogParam fog = *(CFogParam *)&scene->fogType;
        if (!(fog.start <= 0.0f)) {
            if (!(fog.start >= fog.end)) {
                m_fog.type = (GXFogType)4;
                m_fog.start = fog.start;
                m_fog.end = fog.end;
                m_fog.color.r = (u8)fog.color.r;
                m_fog.color.g = (u8)fog.color.g;
                m_fog.color.b = (u8)fog.color.b;
                m_fog.color.a = 0xFF;
                return;
            }
        }
    }
    m_fog = defaultFog;
}

void m532::CMapMan::applyFog()
{
    float fov;
    float nearZ;
    float farZ;

    Hu3DCameraPerspectiveGet(1, &fov, &nearZ, &farZ);
    GXSetFog(m_fog.type, m_fog.start, m_fog.end, nearZ, farZ, m_fog.color);
}

static void fogHook(s16 layerNo)
{
    CSingleton<m532::CMapMan>::GetSingletonPtr()->applyFog();
}

static void fogOffHook(s16 layerNo)
{
    GXColor color = fogOffColor;
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, color);
}

// NONMATCHING: the original is a deeply inlined MSL template; this is functionally equivalent
template <> void std::__vector_pod<unsigned long, std::allocator<unsigned long> >::insert(unsigned long *pos, unsigned long n, const unsigned long &val)
{
    std::__vector_insert<unsigned long>(m_cap, m_size, m_data, pos, n, val);
}
