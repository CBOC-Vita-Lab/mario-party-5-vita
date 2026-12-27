#include "REL/m536Dll.h"
#include "REL/m536/random.h"

static GXColor lbl_1_data_338 = { 0, 0, 0, 0 };
static GXColor lbl_1_data_33C = { 0xFF, 0xFF, 0xFF, 0 };

extern "C" void fn_1_8A74(s16)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(1, &fov, &near, &far);
    GXSetFog(GX_FOG_EXP, 2200.0f, 15000.0f, near, far, lbl_1_data_338);
}

extern "C" void fn_1_8B04(s16)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(1, &fov, &near, &far);
    GXSetFog(GX_FOG_NONE, 2200.0f, 15000.0f, near, far, lbl_1_data_33C);
}

CLinkList<m536::CStageAnim> m536::CStageAnim::s_list;

// VARS OK (fn_1_8B94 ctor; fn_1_8F18 CSingleton dtor; fn_1_98D8 dtor): only vtable / ms_pointer / s_objectList symbol names.
m536::CStage::CStage()
    : m_stageModel(0x5E0000),
    m_model1(0x5E0001),
    m_model2(0x5E0002),
    m_animModelA(0x5E0004),
    m_animModelB(0x5E0005)
{
    Hu3DLayerHookSet(0, fn_1_8B04);
    Hu3DLayerHookSet(8, fn_1_8A74);
    Hu3DZClearLayerSet(1);
    HU3DMODELID mdl = m_model2;
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    mdl = m_model1;
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x40000001);
    HU3DMOTID motId = Hu3DMotionIDGet(mdl);
    Hu3DMotionSet(mdl, motId);
    mdl = m_stageModel;
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLightInfoSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x40000001);
    motId = Hu3DMotionIDGet(mdl);
    Hu3DMotionSet(mdl, motId);
    HU3DMODELID mdlA = m_animModelA;
    Hu3DModelAttrSet(mdlA, 1);
    HU3DMODELID mdlB = m_animModelB;
    Hu3DModelAttrSet(mdlB, 1);
    int i = 0;
    float rot = -180.0f;
    for(i=0; i<4; i++) {
        new CStageAnim(&m_animModelA, i*2, rot);
        new CStageAnim(&m_animModelB, i*2+1, rot);
        m_timer[i] = 0;
        rot += 90.0f;
    }
}

void m536::CStage::on_update()
{
    for(int i=0; i<4; i++) {
        if(--m_timer[i] < 0) {
            m_timer[i] = (CRandom::irandom() & 0x7F) + 0xF0;
            if(CRandom::irandom() & 1) {
                CStageAnim::Start(i*2);
            } else {
                CStageAnim::Start(i*2+1);
            }
        }
    }
}

void m536::CStage::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch(phase) {
        case PHASE_INIT:
        case PHASE_START:
        case PHASE_GAME:
        case PHASE_FINISH:
        case PHASE_CLOSE:
            break;
    }
}

static HuVecF lbl_1_data_36C[4] = {
    { -1200.0f, -200.0f, -400.0f },
    { 0.0f, -200.0f, -1000.0f },
    { 500.0f, -100.0f, -1200.0f },
    { -700.0f, -300.0f, -1400.0f },
};

// VARS OK (fn_1_906C ctor; fn_1_92C8 CSingleton dtor; fn_1_9800 dtor): only vtable / ms_pointer / s_objectList symbol names.
m536::CStage2::CStage2()
    : m_model(0x5E0003)
{
    m_mdl[0] = m_model;
    m_mdl[1] = Hu3DModelLink(m_model);
    m_mdl[2] = Hu3DModelLink(m_model);
    m_mdl[3] = Hu3DModelLink(m_model);
    for(int i=0; i<4; i++) {
        HU3DMODELID mdl = m_mdl[i];
        m_pos[i].x = lbl_1_data_36C[i].x;
        ((float *)&m_pos[i])[1] = lbl_1_data_36C[i].y;
        ((float *)&m_pos[i])[2] = lbl_1_data_36C[i].z;
        Hu3DModelLayerSet(mdl, 0);
        Hu3DModelCameraSet(mdl, 1);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdl, 0.2f, 0.2f, 0.2f);
        Hu3DModelPosSet(mdl, m_pos[i].x, m_pos[i].y, m_pos[i].z);
        Hu3DModelAttrReset(mdl, 0x40000002);
        Hu3DModelAttrSet(mdl, 0x40000001);
    }
}

void m536::CStage2::on_update()
{
    for(int i=0; i<4; i++) {
        HU3DMODELID mdl = m_mdl[i];
        float limit = i*200 + 1500;
        if((m_pos[i].x += 1.0f) > limit) {
            m_pos[i].x = -limit;
        }
        Hu3DModelPosSet(mdl, m_pos[i].x, m_pos[i].y, m_pos[i].z);
    }
}

void m536::CStage2::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch(phase) {
        case PHASE_INIT:
        case PHASE_START:
        case PHASE_GAME:
        case PHASE_FINISH:
        case PHASE_CLOSE:
            break;
    }
}

m536::CStageAnim::CStageAnim(CModel *model, int id, float rotY)
    : m_model(*model)
{
    s_list.InsertBack(this);
    m_id = id;
    HU3DMODELID mdl = m_model;
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    HU3DMOTID motId = Hu3DMotionIDGet(mdl);
    Hu3DMotionSet(mdl, motId);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelAttrReset(mdl, 0x40000001);
    Hu3DModelRotSet(mdl, 0.0f, rotY, 0.0f);
}

void m536::CStageAnim::Close()
{
    while(!s_list.IsEmpty()) {
        delete s_list.Last();
    }
}

void m536::CStageAnim::UpdateAll()
{
    ExecList((CLinkNodeBase *)&s_list, Update);
}

void m536::CStageAnim::Update(CStageAnim *anim)
{
    if(Hu3DMotionEndCheck(anim->m_model)) {
        Hu3DModelAttrSet(anim->m_model, 1);
    }
}

void m536::CStageAnim::Start(int id)
{
    CStageAnim *anim;
    CStageAnim *end;
    for(anim = s_list.Begin(), end = s_list.End(); anim != end; anim = anim->next()) {
        if(anim->m_id == id) {
            HU3DMODELID mdl = anim->m_model;
            Hu3DModelAttrReset(mdl, 0x40000002);
            Hu3DModelAttrReset(mdl, 0x40000001);
            Hu3DModelAttrReset(mdl, 1);
            Hu3DMotionTimeSet(mdl, 0.0f);
        }
    }
}

m536::CStage2::~CStage2()
{
}

m536::CStage::~CStage()
{
}

void m536::CStageAnim::ExecList(CLinkNodeBase *list, void (*func)(CStageAnim *))
{
    CStageAnim *end = (CStageAnim *)list;
    CStageAnim *begin = (CStageAnim *)list->getNextNode();
    ExecList(begin, end, func);
}

void m536::CStageAnim::ExecList(CStageAnim *begin, CStageAnim *end, void (*func)(CStageAnim *))
{
    while(begin != end) {
        // ORIGINAL BUG: func may delete begin, the next node is read from the freed node afterwards
#ifdef TARGET_PC
        CStageAnim *next = begin->next();
        func(begin);
        begin = next;
#else
        func(begin);
        begin = begin->next();
#endif
    }
}
