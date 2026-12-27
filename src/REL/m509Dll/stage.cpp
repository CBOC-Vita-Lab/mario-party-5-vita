#include "REL/m509Dll.h"

static HuVecF lbl_1_data_3438 = { 0.0f, -1000.0f, 0.0f };
static HuVecF lbl_1_data_3444 = { 0.0f, 10000.0f, 0.0f };
static GXColor lbl_1_data_3450 = { 0xFF, 0xFF, 0xFF, 0xFF };
// unreferenced in the original unit (pos / up / target triple)
HuVecF lbl_1_data_3454[3] = {
    { 2000.0f, 6000.0f, 2000.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};

m509::CStage::CStage()
    : m_stageModel(0x430000),
      m_skyModel(0x430001)
{
    Hu3DLighInit();
    s16 lightId =Hu3DGLightCreateV(&lbl_1_data_3438, &lbl_1_data_3444, &lbl_1_data_3450);
    Hu3DGLightInfinitytSet(lightId);
    HU3DMODELID mdl = m_stageModel;
    Hu3DModelLayerSet(mdl, 2);
    HU3DMOTID mot = Hu3DMotionIDGet(mdl);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DMotionSet(mdl, mot);
    HU3DMODELID mdl2 = m_skyModel;
    Hu3DModelLayerSet(mdl2, 0);
    HU3DMOTID mot2 = Hu3DMotionIDGet(mdl2);
    Hu3DModelAttrSet(mdl2, 0x40000001);
    Hu3DMotionSet(mdl2, mot2);
}

m509::CStage::~CStage()
{
}

void m509::CStage::on_update()
{
}

void m509::CStage::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch(phase) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}
