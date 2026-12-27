#define M511_REAL_MATH
#include <math.h>
#include "REL/m579Dll.h"
#include "game/hu3d.h"
#include <stdio.h>

// TODO(shared header): libc / operator new decls missing
void *operator new(unsigned long);
void operator delete(void *);

// vector<s16>::insert / reserve (player.cpp)
void fn_1_106CC(m579::CVecS16 *vec, s16 *pos, u32 n, s16 *val);
void fn_1_10A7C(m579::CVecS16 *vec, u32 n);

extern "C" void fn_1_9668(HuVecF *pos, int seId); // camera.cpp

static void fn_1_18048(CLinkList<m579::CZakoFish> *list, void (*func)(m579::CZakoFish *));
static void fn_1_180A8(m579::CZakoFish *begin, CLinkNodeBase *end, void (*func)(m579::CZakoFish *));
static void fn_1_16554(m579::CZakoFish *fish);

// list of the small fish
static CLinkList<m579::CZakoFish> lbl_1_bss_1294;

static const HuVecF lbl_1_rodata_AB8 = { 0.0f, -500.0f, 0.0f };
static const HuVecF lbl_1_rodata_AD0 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_B18 = { 0.0f, 50.0f, 0.0f };

m579::CZako::CZako()
    : m_model0(0x850006)
    , m_model1(0x850007)
{
    s16 mdl0 = m_model0;
    Hu3DModelAttrSet(mdl0, 1);
    s16 mdl1 = m_model1;
    Hu3DModelAttrSet(mdl1, 1);
    m_motIds.clear();
    fn_1_10A7C(&m_motIds, 2);
    addMotion(0x850008);
    addMotion(0x850009);
    ((m_motIds.size() == 2) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_PMOTION", "zako.cpp", 0x35)));
    int i;
    int j;
    int k;
    int l;
    for (i = 0; i < 12; i++) {
        float rad = (M_PI * (360.0f * ((float)i / 14.0f))) / 180.0;
        HuVecF pos;
        pos.x = 400.0 * (CRandom::randomMantissa() - 0.5);
        pos.y = -220.0 - (double)(i * 20);
        pos.z = 400.0 * (CRandom::randomMantissa() - 0.5);
        new CZakoFish(&m_model0, &pos, 0);
    }
    for (j = 0; j < 6; j++) {
        float rad = (M_PI * (360.0f * ((float)j / 6.0f))) / 180.0;
        float radius = 900.0f;
        HuVecF pos;
        pos.x = radius * cos(rad);
        pos.y = -250.0f;
        pos.z = radius * sin(rad);
        new CZakoFish(&m_model0, &pos, 1);
    }
    for (k = 0; k < 5; k++) {
        new CPuku(m_model0, 0);
    }
    for (l = 0; l < 5; l++) {
        new CPuku(m_model1, 1);
    }
}

s16 m579::CZako::addMotion(u32 fileId)
{
    s16 mot = Hu3DJointMotion(m_model0, HuDataSelHeapReadNum(fileId, 0x10000000, HEAP_MODEL));
    s16 **pd = &m_motIds.m_data;
    s16 *end = *pd + m_motIds.m_size;
    fn_1_106CC(&m_motIds, end, 1, &mot);
    return mot;
}

static void fn_1_163FC(void);
static void fn_1_164D0(void);

m579::CZako::~CZako()
{
    fn_1_163FC();
    m579::fn_1_6388();
}

void m579::CZako::on_update()
{
    fn_1_164D0();
    m579::fn_1_645C();
}

void m579::CZako::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    }
}

// VARS OK: partial diffs in this unit are name-only (ms_pointer/vtable/s_objectList labels, C++-mangled callee names).
// NONMATCHING: CZakoMan::createHook (fn_1_17C8C) and proc_hide (fn_1_17B40) differ only in register allocation of the inlined getMdlId temps.
m579::CZakoFish::CZakoFish(CModel *src, HuVecF *pos, u8 kind)
    : m_x1C(0)
    , m_model(*src)
    , m_kind(kind)
{
    lbl_1_bss_1294.InsertBack(this);
    m_angle = 0.0f;
    m_motion = -1;
    m_speed = 0.0f;
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    s16 id = m_model;
    Hu3DModelScaleSet(id, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(id, 1);
    Hu3DModelLayerSet(id, 0);
    Hu3DModelCameraSet(id, 1);
    m_angle = 360.0f * CRandom::randomMantissa();
    clampPos();
    m_tick = 0;
    m_phase = 360.0f * CRandom::randomMantissa() - 180.0f;
    m_model.setPos(m_pos);
    setProc(&CZakoFish::proc_swim);
    initTimers();
}

static void fn_1_163FC(void)
{
    while (!lbl_1_bss_1294.IsEmpty()) {
        m579::CZakoFish *p = lbl_1_bss_1294.Last();
        delete p;
    }
}

static void fn_1_164D0(void)
{
    fn_1_18048(&lbl_1_bss_1294, fn_1_16554);
    m579::CZakoFish *p = lbl_1_bss_1294.Begin();
    if (p != lbl_1_bss_1294.End()) {
        p->removeLink();
        lbl_1_bss_1294.InsertBack(p);
    }
}

static void fn_1_16554(m579::CZakoFish *fish)
{
    (fish->*fish->m_proc)();
    fish->clampPos();
    fish->updateModel();
    fish->m_tick++;
}

void m579::CZakoFish::updateModel()
{
    double ang = m_angle;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = ang;
    rot.z = 0.0f;
    m_model.setRot(rot);
    m_model.setPos(m_pos);
}

void m579::CZakoFish::setMotion(int motion, u8 loop)
{
    CZako *zako = CZako::GetSingletonPtr();
    s16 mdl = m_model;
    s16 id = *zako->m_motIds.at(motion);
    if (m_motion != motion) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        Hu3DMotionShiftSet(mdl, id, 0.0f, 8.0f, loop == 0 ? 0x40000001 : 0);
        m_motion = motion;
    }
}

void m579::CZakoFish::initTimers()
{
    m_timer = CRandom::irandom() & 0x82;
    float s = 2.0f;
    m_turn = s * CRandom::randomMantissa() - 0.5 * s;
    m_targetSpeed = 0.5f + CRandom::randomMantissa();
}

void m579::CZakoFish::proc_swim()
{
    if (--m_timer < 0) {
        initTimers();
    }
    m_speed = m_speed + 0.05f * (m_targetSpeed - m_speed);
    m_angle = m_angle + m_turn;
    if (m_angle > 180.0f) {
        m_angle = m_angle - 360.0f;
    }
    if (m_angle < -180.0f) {
        m_angle += 360.0f;
    }
    m_speed = 1.0f;
    move();
    Hu3DMotionSpeedSet(m_model, 1.0f);
    setMotion(0, 0);
}

int m579::CZakoFish::move()
{
    static double fps = 60.0;
    HuVecF v;
    HuVecF out;
    Mtx m;
    float a;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = (100.0 * m_speed) / fps;
    m_phase = m_phase + 0.8333333f;
    if (m_phase > 180.0f) {
        m_phase = m_phase - 360.0f;
    }
    a = m_angle + 45.0 * sin((M_PI * m_phase) / 180.0);
    if (a > 180.0f) {
        a -= 360.0f;
    }
    if (a < -180.0f) {
        a += 360.0f;
    }
    PSMTXRotRad(m, 'y', 0.017453292f * a);
    PSMTXMultVec(m, &v, &out);
    m_pos.x = m_pos.x + 100.0 * (out.x / fps);
    m_pos.y = m_pos.y + 100.0 * (out.y / fps);
    m_pos.z = m_pos.z + 100.0 * (out.z / fps);
    if (m_speed <= 0.01f) {
        return 0;
    }
    return 1;
}

int m579::CZakoFish::clampPos()
{
    float x = m_pos.x;
    float z = m_pos.z;
    double dist = sqrt((double)x * x + (double)z * z);
    if (m_kind == 0) {
        if (dist > 450.0f) {
            dist = 450.0 / dist;
            m_pos.x = x * dist;
            m_pos.z = z * dist;
            return 1;
        }
    } else if (dist > 1050.0f) {
        dist = 1050.0 / dist;
        m_pos.x = x * dist;
        m_pos.z = z * dist;
        return 1;
    } else if (dist < 900.0f) {
        dist = 900.0 / dist;
        m_pos.x = x * dist;
        m_pos.z = z * dist;
        return 1;
    }
    return 0;
}

m579::CZakoMan::CZakoMan()
    : m_model0(0x85000A)
    , m_model1(0x85000B)
    , m_model2(0x850006)
{
    m_show = 0;
    m_hidden = 0;
    m_tick = 0;
    m_splashed = 0;
    createHook();
    s16 id0 = m_model0;
    Hu3DModelAttrReset(id0, 1);
    Hu3DModelLayerSet(id0, 3);
    Hu3DModelCameraSet(id0, 1);
    s16 id1 = m_model1;
    Hu3DModelAttrReset(id1, 1);
    Hu3DModelLayerSet(id1, 3);
    Hu3DModelCameraSet(id1, 1);
    s16 id2 = m_model2;
    Hu3DModelAttrSet(id2, 1);
    Hu3DModelLayerSet(id2, 0);
    Hu3DModelCameraSet(id2, 1);
    m_model2.setPos(lbl_1_rodata_AB8);
    m_motIds.clear();
    fn_1_10A7C(&m_motIds, 2);
    addMotion(0x85000C);
    addMotion(0x85000D);
    ((m_motIds.size() == 2) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_PMOTION", "zako.cpp", 0x160)));
    m_motion = -1;
    m_pos.x = 1000.0f;
    m_pos.y = 1000.0f;
    m_pos.z = -1000.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    setProc(&CZakoMan::proc_enter);
    m_yOff = -100.0f;
    m_rotY = 0.0f;
    m_rotX = 0.0f;
    m_alpha = 0.0f;
}

m579::CZakoMan::~CZakoMan()
{
    Hu3DModelKill(m_hook);
}

s16 m579::CZakoMan::addMotion(u32 fileId)
{
    s16 mot = Hu3DJointMotion(m_model0, HuDataSelHeapReadNum(fileId, 0x10000000, HEAP_MODEL));
    s16 **pd = &m_motIds.m_data;
    s16 *end = *pd + m_motIds.m_size;
    fn_1_106CC(&m_motIds, end, 1, &mot);
    return mot;
}

void m579::CZakoMan::on_update()
{
    (this->*m_proc)();
    m_tick++;
    if (m_hidden == 0) {
        HuVecF p;
        HuVecF rot;
        m_model0.setRot(lbl_1_rodata_AD0);
        m_model0.setPos(m_pos);
        s16 id0 = m_model0;
        Hu3DModelObjPosGet(id0, "itemhook_S", &p);
        p.y += m_yOff;
        m_model1.setRot(lbl_1_rodata_AD0);
        m_model1.setPos(p);
        if (m_show != 0) {
            if ((m_alpha += 0.05) > 1.0) {
                m_alpha = 1.0f;
            }
            m_model2.setTPLvl(m_alpha);
            if ((m_yOff += 13.333333f) > -100.0f) {
                m_yOff = -100.0f;
            }
            m_rotY += 6.6666665f;
            if (m_rotY > 180.0f) {
                m_rotY -= 360.0f;
            }
            if ((m_rotX -= 4.5) < -90.0) {
                m_rotX = -90.0f;
            }
            rot.x = m_rotX;
            rot.y = m_rotY;
            rot.z = 0.0f;
            p.y -= 50.0f;
            m_model2.setRot(rot);
            m_model2.setPos(p);
            s16 id2 = m_model2;
            Hu3DModelAttrReset(id2, 1);
            if (m_splashed == 0 && p.y > -150.0) {
                m_splashed = 1;
                new CSplash(&p, 1);
                fn_1_9668(&m_pos, 0x956);
            }
        }
    }
}

void m579::CZakoMan::proc_enter()
{
    if ((m_yOff -= 6.6666665f) < -400.0f) {
        m_yOff = -1000.0f;
    }
    PSVECSubtract(&lbl_1_rodata_B18, &m_pos, &m_vel);
    PSVECScale(&m_vel, &m_vel, 0.1f);
    PSVECAdd(&m_pos, &m_vel, &m_pos);
    if ((float)m_tick > 90.0f) {
        m_tick = 0;
        m_show = 1;
        CZako *zako = CZako::GetSingletonPtr();
        s16 mdl = m_model2;
        s16 id = *zako->m_motIds.at(0);
        Hu3DModelAttrReset(mdl, 0x40000002);
        Hu3DMotionShiftSet(mdl, id, 0.0f, 8.0f, 0x40000001);
        setProc(&CZakoMan::proc_wait);
    }
    setMotion(0, 0);
}

void m579::CZakoMan::proc_wait()
{
    if ((float)m_tick > 120.0f) {
        m_tick = 0;
        m_ang = 0.0f;
        setProc(&CZakoMan::proc_leave);
    }
    setMotion(1, 1);
}

void m579::CZakoMan::proc_leave()
{
    m_vel.y += 0.3333333333333333;
    m_ang += 6.6666665f;
    if (m_ang > 180.0f) {
        m_ang = m_ang - 360.0f;
    }
    float r = (M_PI * m_ang) / 180.0;
    float t = m_tick * 5;
    m_pos.x = t * cos(r);
    m_pos.z = t * sin(r);
    PSVECAdd(&m_pos, &m_vel, &m_pos);
}

void m579::CZakoMan::proc_hide()
{
    s16 id0 = m_model0.getMdlId();
    Hu3DModelAttrSet(id0, 1);
    s16 id1 = m_model1.getMdlId();
    Hu3DModelAttrSet(id1, 1);
    s16 id2 = m_model2.getMdlId();
    Hu3DModelAttrSet(id2, 1);
    Hu3DModelAttrSet(id2, 0x40000002);
    m_hidden = 1;
}

void m579::CZakoMan::setMotion(int motion, u8 loop)
{
    s16 mdl = m_model0;
    s16 id = *m_motIds.at(motion);
    if (m_motion != motion) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        Hu3DMotionShiftSet(mdl, id, 0.0f, 8.0f, loop == 0 ? 0x40000001 : 0);
        m_motion = motion;
    }
}

static void fn_1_17D64(HU3DMODEL *modelP, Mtx *mtx);

void m579::CZakoMan::createHook()
{
    s16 id = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_17D64);
    m_hook = id;
    HU3DMODEL *modelP = &Hu3DData[id];
    Hu3DModelLayerSet(id, 4);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    modelP->hookData = this;
}

static void fn_1_17D64(HU3DMODEL *modelP, Mtx *mtx)
{
    m579::CZakoMan *self = (m579::CZakoMan *)modelP->hookData;
    self->drawLine(mtx);
}

void m579::CZakoMan::drawLine(Mtx *mtx)
{
    HuVecF p;
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    Hu3DModelObjPosGet(m_model0, "itemhook_S", &p);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
    GXPosition3f32(p.x, p.y, p.z);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
    GXPosition3f32(p.x, p.y + m_yOff, p.z);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
}

void m579::CZakoMan::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 0:
    case 1:
        break;
    case 2:
        setProc(&CZakoMan::proc_hide);
        break;
    case 3:
    case 4:
        break;
    }
}

static void fn_1_18048(CLinkList<m579::CZakoFish> *list, void (*func)(m579::CZakoFish *))
{
    fn_1_180A8(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

static void fn_1_180A8(m579::CZakoFish *begin, CLinkNodeBase *end, void (*func)(m579::CZakoFish *))
{
    while ((CLinkNodeBase *)begin != end) {
        func(begin);
        begin = begin->next();
    }
}
