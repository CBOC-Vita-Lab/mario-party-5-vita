#include "REL/m531Dll.h"

void CHookEffect::ObjFunc(OMOBJ *obj)
{
    CHookEffect *self = (CHookEffect *)obj->data;
    self->on_update();
}

void CHookEffect::HookFunc(HU3DMODEL *model, Mtx *mtx)
{
    CHookEffect *self = (CHookEffect *)model->hookData;
    self->on_draw(mtx);
}

CHookEffect::CHookEffect(OMOBJMAN *objman, s16 layer, s16 prio, u16 camera)
{
    m_objman = objman;
    m_obj = omAddObjEx(objman, prio, 0, 0, -1, CHookEffect::ObjFunc);
    m_obj->data = this;
    m_hook = Hu3DHookFuncCreate(CHookEffect::HookFunc);
    HU3DMODEL *model = &Hu3DData[m_hook];
    model->hookData = this;
    Hu3DModelLayerSet(m_hook, layer);
    Hu3DModelCameraSet(m_hook, camera);
}

CHookEffect::~CHookEffect()
{
    m_obj->data = NULL;
    omDelObjEx(m_objman, m_obj);
    Hu3DModelKill(m_hook);
}

void CHookEffect::setCamera(u16 camera)
{
    Hu3DModelCameraSet(m_hook, camera);
}

void CHookEffect::show()
{
    Hu3DModelAttrReset(m_hook, 1);
}

void CHookEffect::hide()
{
    Hu3DModelAttrSet(m_hook, 1);
}

void CParticleEffect::HookFunc(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    CParticleEffect *self = (CParticleEffect *)particle->work;
    self->on_draw(mtx);
}

CParticleEffect::CParticleEffect(int dataNum, int maxCnt, u16 camera)
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    m_model = Hu3DParticleCreate(m_anim, (s16)maxCnt);
    m_particle = (HU3DPARTICLE *)Hu3DData[m_model].hookData;
    m_particle->work = this;
    setCamera(camera);
}

CParticleEffect::~CParticleEffect()
{
    HuSprAnimKill(m_anim);
    Hu3DModelKill(m_model);
}

void CParticleEffect::setCamera(u16 camera)
{
    Hu3DModelCameraSet(m_model, camera);
}

void CParticleEffect::show()
{
    Hu3DModelAttrReset(m_model, 1);
}

void CParticleEffect::hide()
{
    Hu3DModelAttrSet(m_model, 1);
}
