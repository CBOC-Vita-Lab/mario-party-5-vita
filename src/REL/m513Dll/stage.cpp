#include <string.h>
#include "game/hu3d.h"
#include "REL/m513Dll.h"

m513::CStage::CStage()
    : m_stageModel(0x470000),
    m_shadowModel(0x470001),
    m_cameraModel(0x470002)
{
    HuVecF lightPos;
    HuVecF lightDir;
    HuVecF shadowPos;
    HuVecF up;
    HuVecF target;
    GXColor lightColor;
    Hu3DBGColorSet(0x32, 0x32, 0x9C);
    char name[6] = "light";
    Hu3DModelLightInfoSet(m_stageModel, 1);
    HU3DLIGHTID lightId = Hu3DModelLightIdGet(m_stageModel, name);
    Hu3DGLightParamGet(lightId, &lightPos, &lightDir, &lightColor);
    Hu3DShadowMultiCreate(20.0f, 100.0f, 50000.0f, HU3D_CAM0);
    Hu3DShadowTPLvlSet(0.4f);
    target.x = 0;
    target.y = 0;
    target.z = 0;
    VECScale(&lightDir, &shadowPos, -3000.0f);
    VECAdd(&shadowPos, &target, &shadowPos);
    up.x = 0;
    up.y = 1;
    up.z = 0;
    Hu3DShadowMultiPosSet(&shadowPos, &up, &target, HU3D_CAM0);
    Hu3DShadowMultiColSet(0, 0, 0x40, HU3D_CAM0);
    Hu3DShadowMultiSizeSet(0x60, HU3D_CAM0);
    Hu3DModelShadowMapSet(m_stageModel);
    Hu3DModelLayerSet(m_stageModel, 1);
    Hu3DModelCameraSet(m_stageModel, HU3D_CAM0);
    Hu3DModelLayerSet(m_shadowModel, 1);
    Hu3DModelCameraSet(m_shadowModel, HU3D_CAM0);
    Hu3DModelLayerSet(m_cameraModel, 3);
    Hu3DModelCameraSet(m_cameraModel, HU3D_CAM0);
    Hu3DModelAttrSet(m_cameraModel, 0x40000001);
}

void m513::CStage::on_update()
{
}

void m513::CStage::set_phase(int phase)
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

m513::CStage::~CStage()
{
}
