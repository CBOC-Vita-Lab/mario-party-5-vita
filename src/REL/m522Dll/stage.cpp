#include "REL/m522Dll.h"
#include <string.h>
#include "game/audio.h"
#include "game/mg/actman.h"

extern const char *lbl_1_data_540[8]; // sun_fire.cpp: names of the block objects

static const int lbl_1_rodata_44C[8] = { 0x73F, 0x73D, 0x73C, 0x743, 0x742, 0x741, 0x740, 0x73E };

m522::CStage::CStage()
    : m_sun(new m522::CSun()),
    m_mdlA(new CModel(0x500003)),
    m_mdlB(new CModel(0x500001)),
    m_mdlC(new CModel(0x500007)),
    m_bubbleMan(new m522::CBubbleMan())
{
    m_2C = -1;
    m_seNo = HuAudFXPlay(0x3A2);
    m_startCount = 8;
    m_waitCount = m_startCount;
    m_blockIdx = 0;
    m_fall = 0;
    m_rot = 0;
    m_mdlA->setLayer(3);
    m_mdlA->setAttr(0x400000);
    m_mdlB->setLayer(0);
    m_mdlB->setAttr(0x40000001);
    m_mdlC->setLayer(4);
    Hu3DShadowCreate(35, 1300, 2000);
    Hu3DShadowSizeSet(0x1E0);
    Hu3DShadowColSet(0x20, 0x10, 0);
    Hu3DShadowTPLvlSet(0.6f);
    const char *name = lbl_1_data_540[m_startCount-1];
    m_mdlC->setShadowMapObj(name);
    new m522::CProminence();
    createBlocks();
}

m522::CStage::~CStage()
{
    HuAudFXStop(m_seNo);
}

void m522::CStage::createBlocks()
{
    for(int i=0; i<2; i++) {
        m_block[i] = new CModel(0x500008);
        m_block[i]->setAttr(1);
    }
    HU3DMODELID ids[2] = { 0, 0 };
    ids[0] = *m_block[0];
    ids[1] = *m_block[1];
    MgActorColMapInit(ids, 2, 8);
}

void m522::CStage::dropBlock(HuVecF *srcPos)
{
    if(m_waitCount <= 0 || m_fall > 0.0f) {
        return;
    }
    m_waitCount--;
    m_fall = 2000;
    HuVecF pos = { 0, 0, 0 };
    pos.y = (m_waitCount-m_startCount)*2*100;
    m_block[m_blockIdx]->setPos(pos);
    m_blockIdx ^= 1;
    if(m_waitCount > 0) {
        CSingleton<m522::CCameraObj>::GetSingletonPtr()->setFocusDown(200);
        m_mdlC->setShadowMapObj(lbl_1_data_540[m_waitCount-1]);
    } else {
        m_sun->fn_460();
        m_sun->fn_474();
    }
    switch(m_waitCount) {
        case 2:
        case 4:
        case 6:
            CSingleton<m522::CBubbleMan>::GetSingletonPtr()->spawn();
            break;
    }
    s16 pan = m522::CPlayer::GetPan(srcPos);
    HuAudFXPlayPan(0x73B, (int)pan);
    HuAudFXPlayPan(lbl_1_rodata_44C[m_waitCount], (int)pan);
    HuAudFXPlayPan(0x744, (int)pan);
}

bool m522::CStage::isReady()
{
    return m_fall <= 0.0f;
}

float m522::CStage::getHeight()
{
    return (m_waitCount*2+1)*100;
}

int m522::CStage::getWaitCount()
{
    return m_waitCount;
}

void m522::CStage::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m522::CStage::on_update()
{
    if(m_fall > 0.0f) {
        updateFall();
    }
    float height = getHeight();
    HuVecF shadow[3] = {
        { 0, 0, 0 },
        { 0, 0, -1 },
        { 0, 0, 0 }
    };
    shadow[0].y = height-1300;
    shadow[2].y = height;
    Hu3DShadowPosSet(&shadow[0], &shadow[1], &shadow[2]);
    m_sun->update();
    updateRotate();
}

void m522::CStage::updateFall()
{
    const char *name = lbl_1_data_540[m_waitCount];
    HSFOBJECT *obj = m_mdlC->getObjPtr(name);
    float *pos = &obj->mesh.base.pos.x;
    float speed = 2000.0f/48;
    *pos += speed;
    if((m_fall -= speed) <= 0.0f) {
        m_fall = 0;
        obj->flags |= 0x400;
    }
    HuVecF blockPos = { 0, 0, 0 };
    blockPos.x = *pos;
    blockPos.y = (m_waitCount+1-m_startCount)*200;
    if(m_fall <= 0.0f) {
        blockPos.x = 0;
        blockPos.y -= 400;
    }
    m_block[m_blockIdx]->setPos(blockPos);
}

void m522::CStage::updateRotate()
{
    HuVecF rot = { 0, 0, 0 };
    rot.y = m_rot;
    m_mdlB->setRot(rot);
    m_rot -= 0.004166666666666667;
}
