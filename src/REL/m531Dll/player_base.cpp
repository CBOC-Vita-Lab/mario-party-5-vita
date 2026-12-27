#include "REL/m531Dll.h"

extern "C" {
#include "game/charman.h"
#include "game/pad.h"
#include "game/flag.h"
}

void CPlayerBase::ObjFunc0(OMOBJ *obj)
{
    CPlayerBase *self = (CPlayerBase *)obj->data;
    self->on_idle();
}

void CPlayerBase::ObjFunc1(OMOBJ *obj)
{
    CPlayerBase *self = (CPlayerBase *)obj->data;
    self->on_play();
}

void CPlayerBase::ObjFunc2(OMOBJ *obj)
{
    CPlayerBase *self = (CPlayerBase *)obj->data;
    self->on_finish();
}

void CPlayerBase::ObjFunc3(OMOBJ *obj)
{
    CPlayerBase *self = (CPlayerBase *)obj->data;
    self->on_wait();
}

CPlayerBase::CPlayerBase(OMOBJMAN *objman, CMotionInfo *tbl, int count, s16 playerNo, u16 camera)
{
    m_objman = objman;
    m_no = (int)playerNo;
    m_charNo = (int)GwPlayerConf[(int)playerNo].charNo;
    m_finished = 0;
    m_flag55 = 0;
    m_motTbl = tbl;
    m_motNum = count;
    m_model = CharModelCreate((int)m_charNo, 2);
    for(int i=0; i<m_motNum; i++) {
        m_mot[i] = CharMotionCreate((int)m_charNo, m_motTbl[i].m_dataNum);
    }
    CharMotionDataClose((int)m_charNo);
    CharMotionSet((int)m_charNo, m_mot[0]);
    Hu3DModelAttrSet(m_model, 0x40000001);
    m_obj = omAddObjEx(objman, 4, 16, 16, -1, CPlayerBase::ObjFunc0);
    m_obj->data = this;
    Hu3DModelShadowSet(m_model);
    Hu3DModelShadowDispOn(m_model);
    Hu3DModelLayerSet(m_model, 3);
    Hu3DModelCameraSet(m_model, camera);
    reset();
}

CPlayerBase::CPlayerBase(OMOBJMAN *objman, CMotionInfo *tbl, int count, int dataNum, u16 camera)
{
    m_objman = objman;
    m_no = -1;
    m_charNo = -1;
    m_dif = -1;
    m_finished = 0;
    m_flag55 = 0;
    m_motTbl = tbl;
    m_motNum = count;
    m_dataNum = dataNum;
    m_model = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    for(int i=0; i<m_motNum; i++) {
        m_mot[i] = Hu3DJointMotion(m_model, HuDataSelHeapReadNum(m_motTbl[i].m_dataNum, 0x10000000, HEAP_MODEL));
    }
    Hu3DMotionSet(m_model, m_mot[0]);
    Hu3DModelAttrSet(m_model, 0x40000001);
    Hu3DModelCameraSet(m_model, camera);
    m_obj = omAddObjEx(objman, 4, 16, 16, -1, CPlayerBase::ObjFunc1);
    m_obj->data = this;
    Hu3DModelShadowSet(m_model);
    Hu3DModelShadowDispOn(m_model);
    Hu3DModelLayerSet(m_model, 3);
    Hu3DModelCameraSet(m_model, camera);
    m_pos.x = 0;
    m_pos.y = 0;
    m_pos.z = 0;
    m_rot.x = 0;
    m_rot.y = 0;
    m_rot.z = 0;
    m_scale.x = 1;
    m_scale.y = 1;
    m_scale.z = 1;
}

CPlayerBase::~CPlayerBase()
{
    if(m_charNo != -1) {
        CharModelKill((int)m_charNo);
    } else {
        for(int i=0; i<m_motNum; i++) {
            Hu3DMotionKill(m_mot[i]);
        }
        Hu3DModelKill(m_model);
    }
    m_obj->data = NULL;
    omDelObjEx(m_objman, m_obj);
}

void CPlayerBase::reset()
{
    m_pos.x = 0;
    m_pos.y = 0;
    m_pos.z = 0;
    m_rot.x = 0;
    m_rot.y = 0;
    m_rot.z = 0;
    m_scale.x = 1;
    m_scale.y = 1;
    m_scale.z = 1;
    m_type = GwPlayerConf[m_no].type;
    m_dif = GwPlayerConf[m_no].dif;
    m_padNo = GwPlayerConf[m_no].padNo;
    m_reqMot = m_curMot = 0;
}

void CPlayerBase::on_idle()
{
    updateXForm(this);
}

void CPlayerBase::on_play()
{
    if(m_finished == 0) {
        if(m_type != 0 || m_no == -1) {
            on_com();
        } else {
            on_pad();
        }
    }
    on_post();
    updateXForm(this);
}

void CPlayerBase::on_wait()
{
    updateXForm(this);
}

void CPlayerBase::on_finish()
{
    m_flag55 = 1;
}

void CPlayerBase::on_pad()
{
    s8 pad = m_padNo;
    m_stickX = (s8)HuPadStkX[pad];
    m_stickY = -(s8)HuPadStkY[pad];
}

void CPlayerBase::setReqMot(u32 mot)
{
    m_reqMot = mot;
}

void CPlayerBase::updateXForm(CPlayerBase *p)
{
    HU3DMODELID mdl = p->m_model;
    Hu3DModelPosSet(mdl, p->m_pos.x, p->m_pos.y, p->m_pos.z);
    Hu3DModelRotSet(mdl, p->m_rot.x, p->m_rot.y, p->m_rot.z);
    changeMotion(p, p->m_reqMot);
}

void CPlayerBase::changeMotion(CPlayerBase *p, u32 mot)
{
    if(p->m_curMot != mot) {
        Hu3DModelAttrReset(p->m_model, 0x40000002);
        if(p->m_no != -1) {
            CharMotionShiftSet((int)p->m_charNo, p->m_mot[mot], 0.0f, p->m_motTbl[mot].m_end, p->m_motTbl[mot].m_attr);
        } else {
            Hu3DMotionShiftSet(p->m_model, p->m_mot[mot], 0.0f, p->m_motTbl[mot].m_end, p->m_motTbl[mot].m_attr);
        }
        p->m_curMot = mot;
    }
}

void CPlayerBase::startFinishObj()
{
    m_obj->objFunc = CPlayerBase::ObjFunc2;
}

void CPlayerBase::finish(int result, int mot)
{
    switch(result) {
    case 0:
        m_reqMot = mot;
        GWMgCoinBonusAdd(m_no, 10);
        break;
    case 1:
        m_reqMot = mot;
        break;
    case -1:
        m_reqMot = mot;
        break;
    }
    m_finished = 1;
    m_obj->objFunc = CPlayerBase::ObjFunc3;
}

void CPlayerBase::startPlayObj()
{
    m_obj->objFunc = CPlayerBase::ObjFunc1;
}

// harmless: only the vtable symbol differs (original vtable is in object_setup .data).
CPlayerModel::CPlayerModel(OMOBJMAN *objman, CMotionInfo *tbl, int count, int dataNum)
    : CPlayerBase(objman, tbl, count, dataNum, 1)
{
}
