#include "REL/m536Dll.h"

static const float lbl_1_rodata_318[4] = { 45.0f, -45.0f, 135.0f, -135.0f };

CLinkList<m536::CGunAnim> m536::CGunAnim::s_list;

// VARS OK (fn_1_F670, also fn_1_F7EC CSingleton dtor): only vtable / ms_pointer / s_objectList symbol-name differences.
m536::CGun::CGun()
    : m_mdlA(0x5E0008),
    m_mdlB(0x5E0006),
    m_mdlC(0x5E0009)
{
    HU3DMODELID mdlA = m_mdlA;
    Hu3DModelAttrSet(mdlA, 1);
    HU3DMODELID mdlB = m_mdlB;
    Hu3DModelAttrSet(mdlB, 1);
    HU3DMODELID mdlC = m_mdlC;
    Hu3DModelAttrSet(mdlC, 1);
    int i;
    for(i=0; i<4; i++) {
        new CGunAnim(&m_mdlA, &m_mdlB, &m_mdlC, i);
    }
}

// VARS OK (fn_1_F878): only vtable / ms_pointer symbol-name differences.
m536::CGun::~CGun()
{
    CGunAnim::Close();
}

void m536::CGun::on_update()
{
    CGunAnim::UpdateAll();
}

void m536::CGun::set_phase(int phase)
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

m536::CGunAnim::CGunAnim(CModel *srcA, CModel *srcB, CModel *srcC, int id)
    : m_mdlA(*srcA),
    m_mdlB(*srcB),
    m_mdlC(*srcC)
{
    s_list.InsertBack(this);
    m_id = id;
    HU3DMODELID mdlA = m_mdlA;
    Hu3DModelLayerSet(mdlA, 4);
    Hu3DModelCameraSet(mdlA, 1);
    Hu3DModelAttrReset(mdlA, 1);
    Hu3DModelAttrSet(mdlA, 0x40000002);
    Hu3DModelAttrReset(mdlA, 0x40000001);
    HU3DMOTID motId = Hu3DMotionIDGet(mdlA);
    Hu3DMotionSet(mdlA, motId);
    HU3DMODELID mdlC = m_mdlC;
    Hu3DModelLayerSet(mdlC, 4);
    Hu3DModelCameraSet(mdlC, 1);
    Hu3DModelAttrReset(mdlC, 1);
    Hu3DModelAttrSet(mdlC, 0x40000002);
    Hu3DModelAttrReset(mdlC, 0x40000001);
    motId = Hu3DMotionIDGet(mdlC);
    Hu3DMotionSet(mdlC, motId);
    HU3DMODELID mdlB = m_mdlB;
    Hu3DModelLayerSet(mdlB, 3);
    Hu3DModelCameraSet(mdlB, 1);
    Hu3DModelAttrReset(mdlB, 1);
    Hu3DModelAttrSet(mdlB, 0x40000002);
    Hu3DModelAttrReset(mdlB, 0x40000001);
    AnimProc proc = &proc_idle;
    m_proc = proc;
    m_count = 0;
}

void m536::CGunAnim::Close()
{
    while(!s_list.IsEmpty()) {
        delete s_list.Last();
    }
}

void m536::CGunAnim::UpdateAll()
{
    ExecList((CLinkNodeBase *)&s_list, Update);
}

void m536::CGunAnim::Update(CGunAnim *anim)
{
    HuVecF rot;
    float t;
    double y1;
    double y2;
    (anim->*(anim->m_proc))();
    y1 = anim->m_rotY;
    rot.x = 0.0f;
    rot.y = y1;
    rot.z = 0.0f;
    HU3DMODELID mdlA = anim->m_mdlA;
    Hu3DModelRotSet(mdlA, rot.x, rot.y, rot.z);
    Hu3DModelPosSet(mdlA, anim->m_pos[0], anim->m_pos[1], anim->m_pos[2]);
    HU3DMODELID mdlC = anim->m_mdlC;
    Hu3DMotionSpeedSet(mdlC, 1.0f);
    t = (float)(++anim->m_count & 0x3FF) / 1024.0f;
    Hu3DModelRotSet(mdlC, 0.0f, 360.0 * -((double)t - 0.5), 0.0f);
    Hu3DModelPosSet(mdlC, anim->m_pos[0], anim->m_pos[1], anim->m_pos[2]);
    y2 = lbl_1_rodata_318[anim->m_id];
    rot.x = 0.0f;
    rot.y = y2;
    rot.z = 0.0f;
    HU3DMODELID mdlB = anim->m_mdlB;
    Hu3DModelRotSet(mdlB, rot.x, rot.y, rot.z);
    Hu3DModelPosSet(mdlB, anim->m_pos[0], anim->m_pos[1] - 60.0f, anim->m_pos[2]);
}

void m536::CGunAnim::proc_none()
{
}

void m536::CGunAnim::proc_idle()
{
}

void m536::CGunAnim::SetRotY(int id, float rotY)
{
    CGunAnim *anim;
    CGunAnim *end;
    for(anim = s_list.Begin(), end = s_list.End(); anim != end; anim = anim->next()) {
        if(anim->m_id == id) {
            anim->m_rotY = rotY;
        }
    }
}

void m536::CGunAnim::SetPos(int id, HuVecF *pos)
{
    CGunAnim *anim;
    CGunAnim *end;
    for(anim = s_list.Begin(), end = s_list.End(); anim != end; anim = anim->next()) {
        if(anim->m_id == id) {
            anim->m_pos[0] = pos->x;
            anim->m_pos[1] = pos->y;
            anim->m_pos[2] = pos->z;
        }
    }
}

void m536::CGunAnim::StartShadow(int id)
{
    CGunAnim *anim;
    CGunAnim *end;
    for(anim = s_list.Begin(), end = s_list.End(); anim != end; anim = anim->next()) {
        if(anim->m_id == id) {
            HU3DMODELID mdl = anim->m_mdlB;
            Hu3DModelAttrReset(mdl, 0x40000002);
            Hu3DModelAttrReset(mdl, 0x40000001);
            HU3DMOTID motId = Hu3DMotionIDGet(mdl);
            Hu3DMotionSet(mdl, motId);
        }
    }
}

void m536::CGunAnim::StartBody(int id)
{
    CGunAnim *anim;
    CGunAnim *end;
    for(anim = s_list.Begin(), end = s_list.End(); anim != end; anim = anim->next()) {
        if(anim->m_id == id) {
            HU3DMODELID mdl = anim->m_mdlA;
            Hu3DModelAttrReset(mdl, 0x40000002);
            Hu3DModelAttrReset(mdl, 0x40000001);
            Hu3DMotionTimeSet(mdl, 0.0f);
        }
    }
}

// VARS OK (fn_1_10180): only the s_list bss symbol name differs.
void m536::CGunAnim::StartWheel(int id, int mode)
{
    CGunAnim *anim;
    CGunAnim *end;
    for(anim = s_list.Begin(), end = s_list.End(); anim != end; anim = anim->next()) {
        if(anim->m_id == id) {
            HU3DMODELID mdl = anim->m_mdlC;
            float maxTime = Hu3DMotionMaxTimeGet(mdl);
            if(mode == 2) {
                Hu3DMotionTimeSet(mdl, 0.0f);
                Hu3DMotionStartEndSet(mdl, 0.0f, maxTime * 0.5f);
            } else {
                Hu3DMotionTimeSet(mdl, maxTime * 0.5f);
                Hu3DMotionStartEndSet(mdl, maxTime * 0.5f, maxTime);
            }
            Hu3DModelAttrReset(mdl, 0x40000002);
            Hu3DModelAttrReset(mdl, 0x40000001);
        }
    }
}

void m536::CGunAnim::ExecList(CLinkNodeBase *list, void (*func)(CGunAnim *))
{
    CGunAnim *end = (CGunAnim *)list;
    CGunAnim *begin = (CGunAnim *)list->getNextNode();
    ExecList(begin, end, func);
}

void m536::CGunAnim::ExecList(CGunAnim *begin, CGunAnim *end, void (*func)(CGunAnim *))
{
    while(begin != end) {
        func(begin);
        begin = begin->next();
    }
}
