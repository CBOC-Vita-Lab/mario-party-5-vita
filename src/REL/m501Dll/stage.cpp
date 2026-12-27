#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/m501/stage.h"

static HuVecF lbl_1_data_408 = { 9654.0f, 8151.0f, 2774.0f };
static GXColor lbl_1_data_414 = { 0xFF, 0xFF, 0xFF, 0xFF };

m501::CStage::CStage()
    : m_stageModel(0x3B0000),
    m_shadowModel(0x3B0002),
    m_cameraModel(0x3B0001),
    m_aisuModel(0x3B0004),
    m_aisuMotionTimer()
{
    HuVecF lightDir;
    HuVecF shadowPos;
    HuVecF up;
    HuVecF target;
    Hu3DLighInit();
    VECNormalize(&lbl_1_data_408, &lightDir);
    VECScale(&lightDir, &lightDir, -1.0f);
    s16 lightId = Hu3DGLightCreateV(&lbl_1_data_408, &lightDir, &lbl_1_data_414);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DShadowCreate(30.0f, 20.0f, 25000.0f);
    Hu3DShadowTPLvlSet(0.4f);
    target.x = 1578.489f;
    target.y = 5060.02f;
    target.z = 414.244f;
    VECScale(&lightDir, &shadowPos, -3000.0f);
    VECAdd(&shadowPos, &target, &shadowPos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowPosSet(&shadowPos, &up, &target);
    Hu3DShadowColSet(0, 0, 0x40);
    Hu3DModelShadowMapSet(m_shadowModel);
    HU3DMODELID stageMdl = m_stageModel;
    HU3DMOTID shapeId = Hu3DMotionShapeIDGet(stageMdl);
    Hu3DModelAttrSet(stageMdl, 0x40000040);
    Hu3DMotionShapeSet(stageMdl, shapeId);
    int start = 1;
    int end = 240;
    Hu3DMotionShapeTimeSet(stageMdl, start);
    Hu3DMotionShapeStartEndSet(stageMdl, start, end);
    m_angle = 0;
}

m501::CStage::~CStage()
{
}

void m501::CStage::setAisuMotion()
{
    if(m_aisuMotionTimer.checkExpire()) {
        // TODO(shared header): CTickTimer has no setter; its only member is the int tick count
        *(int *)&m_aisuMotionTimer = 37;
        HU3DMODELID mdl = m_aisuModel;
        HU3DMOTID motId = Hu3DMotionShapeIDGet(mdl);
        Hu3DMotionShapeSet(mdl, motId);
    }
}

void m501::CStage::on_update()
{
    if(m_aisuMotionTimer.update()) {
    }
    Mtx *mtx = &m_aisuModel.getMatrix();
    (*mtx)[1][3] = 0.1f*(100*cos(m_angle));
    m_angle += 0.017453292519943292;
    if(m_angle > 3.141592653589793) {
        m_angle -= 6.283185307179586;
    }
}

// NONMATCHING: original omits the beq for the empty case 0/5 labels (same target as default); behaviour identical
void m501::CStage::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch(phase) {
        case 0:
        case 5:
            break;

        case 2:
            Hu3DCameraMotionOff(m_cameraModel);
            break;
    }
}
