#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/m501/asiato.h"
#include "REL/m501/particle.h"
#include "REL/mg_cpp/minigame_core.h"

extern "C" void drawAsiatoList__Q24m5017CAsiatoFPQ24m5017CAsiatoPQ24m50115CAsiatoDrawData(m501::CAsiato *begin, m501::CAsiato *end, m501::CAsiatoDrawData *drawData);

// Defined in this unit in the original (asiato.s). Was missing: nothing defined it (found by linkcheck.py).
MG_SPEC m501::CParticle *CSingleton<m501::CParticle>::ms_pointer MG_SPEC_INIT;

static CTickTimer lbl_1_bss_30(120);
static CTickTimer lbl_1_bss_34(210);
static CTickTimer lbl_1_bss_38(210);

CLinkList<m501::CAsiato> m501::CAsiatoMan::s_objectList;

// Life time of one footprint in ticks
struct AsiatoLife {
    int value;
    AsiatoLife(int v)
    {
        value = v;
    }
};
static AsiatoLife lbl_1_bss_50(72);

void m501::CAsiatoMan::init()
{
    HU3DMODELID mdlId = Hu3DHookFuncCreate(CAsiato::drawHook);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelCameraSet(mdlId, HU3D_CAM0);
}

void m501::CAsiatoMan::update()
{
    CAsiato::execAsiatoList((CLinkNodeBase *)&s_objectList, CAsiato::update);
}

void m501::CAsiatoMan::close()
{
    while(!s_objectList.IsEmpty()) {
        delete s_objectList.Last();
    }
}

m501::CAsiato::CAsiato(HuVecF *pos, float angle)
    : m_pos(*pos),
    m_angle(angle),
    m_time(lbl_1_bss_50.value)
{
    CAsiatoMan::s_objectList.InsertBack(this);
}

void m501::CAsiato::update(CAsiato *asiato)
{
    asiato->m_time--;
    if(asiato->m_time < 0) {
        delete asiato;
    }
}

void m501::CAsiato::drawHook(HU3DMODEL *modelP, Mtx *mtx)
{
    CAsiatoDrawData drawData;
    Hu3DModelObjDrawInit();
    MTXCopy(*mtx, drawData.mtx);
    drawData.mdlId = m501::CParticle::getInstance();
    drawAsiatoList((CLinkNodeBase *)&CAsiatoMan::s_objectList, &drawData);
}

void m501::CAsiato::drawAsiato(CAsiato *asiato, CAsiatoDrawData *drawData)
{
    Mtx m;
    MTXRotRad(m, 'Y', 0.017453292f*asiato->m_angle);
    float t = (float)asiato->m_time/(float)lbl_1_bss_50.value;
    MTXScaleApply(m, m, 60.0f*t, 1.0f, 60.0f*t);
    MTXTransApply(m, m, asiato->m_pos.x, 5068.02f, asiato->m_pos.z);
    MTXConcat(drawData->mtx, m, m);
    Hu3DModelObjDraw(drawData->mdlId, "asiato", m);
}

void m501::CAsiato::execAsiatoList(CLinkNodeBase *list, void (*func)(CAsiato *))
{
    CAsiato *end = (CAsiato *)list;
    CAsiato *begin = (CAsiato *)list->getNextNode();
    execAsiatoList(begin, end, func);
}

void m501::CAsiato::drawAsiatoList(CLinkNodeBase *list, CAsiatoDrawData *drawData)
{
    CAsiato *end = (CAsiato *)list;
    CAsiato *begin = (CAsiato *)list->getNextNode();
    drawAsiatoList__Q24m5017CAsiatoFPQ24m5017CAsiatoPQ24m50115CAsiatoDrawData(begin, end, drawData);
}

// The original symbol mangles with only two parameters (CAsiato *, CAsiatoDrawData *) although the
// code takes three; it is emitted as an extern "C" function with the exact original symbol name.
extern "C" void drawAsiatoList__Q24m5017CAsiatoFPQ24m5017CAsiatoPQ24m50115CAsiatoDrawData(m501::CAsiato *begin, m501::CAsiato *end, m501::CAsiatoDrawData *drawData)
{
    using namespace m501;
    while(begin != end) {
        Mtx m;
        MTXRotRad(m, 'Y', 0.017453292f*begin->m_angle);
        float t = (float)begin->m_time/(float)lbl_1_bss_50.value;
        MTXScaleApply(m, m, 60.0f*t, 1.0f, 60.0f*t);
        MTXTransApply(m, m, begin->m_pos.x, 5068.02f, begin->m_pos.z);
        MTXConcat(drawData->mtx, m, m);
        Hu3DModelObjDraw(drawData->mdlId, "asiato", m);
        begin = begin->next();
    }
}

void m501::CAsiato::execAsiatoList(CAsiato *begin, CAsiato *end, void (*func)(CAsiato *))
{
    while(begin != end) {
        // NONMATCHING: the original calls func(begin); begin = begin->next(); which reads the node after
        // it may have been deleted; the next node is read first here (safe with a real free()).
        CAsiato *next = begin->next();
        func(begin);
        begin = next;
    }
}
