#include "REL/m511Dll.h"

extern "C" {
void fn_1_C55C(s16 layerNo);
void fn_1_C5EC(s16 layerNo);
void fn_1_D00C(void);
void fn_1_D0E0(void);
void fn_1_D110(m511::CStageBuoy *buoy);
void fn_1_D138(m511::CStageBuoy *buoy);
void fn_1_D1A8(CLinkList<m511::CStageBuoy> *list, void (*func)(m511::CStageBuoy *));
void fn_1_D208(m511::CStageBuoy *begin, m511::CStageBuoy *end, void (*func)(m511::CStageBuoy *));
// TODO(shared header): water unit
float fn_1_1A150(m511::CWater *water, HuVecF *pos);
}

// These live in the effect unit's .data
#ifdef TARGET_PC
extern "C" {
#include "game/EnvelopeExec.h"
}
#endif
extern GXColor lbl_1_data_430;
extern GXColor lbl_1_data_434;

CLinkList<m511::CStageBuoy> s_buoyList;

extern "C" void fn_1_C55C(s16 layerNo)
{
    float fov, nearZ, farZ;
    Hu3DCameraPerspectiveGet(1, &fov, &nearZ, &farZ);
    GXSetFog(GX_FOG_EXP, 3000.0f, 20000.0f, nearZ, farZ, lbl_1_data_430);
}

extern "C" void fn_1_C5EC(s16 layerNo)
{
    float fov, nearZ, farZ;
    Hu3DCameraPerspectiveGet(1, &fov, &nearZ, &farZ);
    GXSetFog(GX_FOG_NONE, 3000.0f, 20000.0f, nearZ, farZ, lbl_1_data_434);
}

m511::CStage::CStage()
    : m_sea(0x450011)
    , m_wall0(0x450012)
    , m_wall1(0x450013)
    , m_buoy(0x450014)
    , m_front(0x45001E)
    , m_back(0x45001D)
    , m_top(0x450015)
{
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_C5EC); // the fog only
    Hu3DQuietHookAdd((const void *)fn_1_C55C);
#endif
    Hu3DLayerHookSet(0, fn_1_C5EC);
    Hu3DLayerHookSet(8, fn_1_C55C);
    HU3DMODELID mdl = m_sea;
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelLightInfoSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelCameraSet(mdl, 0xF);
    mdl = m_wall0;
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelCameraSet(mdl, 0xF);
    mdl = m_wall1;
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelCameraSet(mdl, 0xF);
    mdl = m_buoy;
    Hu3DModelAttrSet(mdl, 1);
    mdl = m_front;
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 5000.0f);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelCameraSet(mdl, 0xF);
    mdl = m_back;
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, -5000.0f);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelCameraSet(mdl, 0xF);
    mdl = m_top;
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelCameraSet(mdl, 0xF);
    HuVecF pos;
    pos.y = -1.25f;
    for (int i = 0; i < 11; i++) {
        if (i != 5) {
            pos.x = (float)(i * 10 * 100 - 5000);
            pos.z = -5000.0f;
            new CStageBuoy(m_buoy, pos);
            pos.z = 5000.0f;
            new CStageBuoy(m_buoy, pos);
        }
    }
    for (int j = 1; j < 10; j++) {
        pos.x = -5000.0f;
        pos.z = (float)(j * 10 * 100 - 5000);
        new CStageBuoy(m_buoy, pos);
        pos.x = 5000.0f;
        new CStageBuoy(m_buoy, pos);
    }
}

m511::CStage::~CStage()
{
    fn_1_D00C();
}

void m511::CStage::on_update()
{
    fn_1_D0E0();
}

void m511::CStage::set_phase(int phase)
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
m511::CStageBuoy::CStageBuoy(const CModel &model, const HuVecF &pos)
    : m_pos(pos)
    , m_model(model)
{
    s_buoyList.InsertBack(this);
    HU3DMODELID mdl = m_model;
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelCameraSet(mdl, 0xF);
    m_water = CSingleton<CWater>::GetSingletonPtr();
    m_pos.y = fn_1_1A150(m_water, &m_pos);
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_model.setPos(m_pos);
    m_model.setPos(m_rot);
}

extern "C" void fn_1_D00C(void)
{
    while (!s_buoyList.IsEmpty()) {
        delete s_buoyList.Last();
    }
}

extern "C" void fn_1_D0E0(void)
{
    fn_1_D1A8(&s_buoyList, fn_1_D110);
}

extern "C" void fn_1_D110(m511::CStageBuoy *buoy)
{
    fn_1_D138(buoy);
}

extern "C" void fn_1_D138(m511::CStageBuoy *buoy)
{
    buoy->m_pos.y += 0.8f * (fn_1_1A150(buoy->m_water, &buoy->m_pos) - buoy->m_pos.y);
    buoy->m_model.setRot(buoy->m_rot);
    buoy->m_model.setPos(buoy->m_pos);
}

extern "C" void fn_1_D1A8(CLinkList<m511::CStageBuoy> *list, void (*func)(m511::CStageBuoy *))
{
    fn_1_D208(list->Begin(), list->End(), func);
}

#pragma auto_inline off
extern "C" void fn_1_D208(m511::CStageBuoy *begin, m511::CStageBuoy *end, void (*func)(m511::CStageBuoy *))
{
    while (begin != end) {
        func(begin);
        begin = begin->next();
    }
}
#pragma auto_inline reset
