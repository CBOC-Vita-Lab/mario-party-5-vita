#include <math.h>
#include <string.h>
extern "C" {
#include "game/frand.h"
}
#include "game/hu3d.h"
#include "REL/m513Dll.h"
#ifdef TARGET_PC
extern "C" {
#include "game/EnvelopeExec.h"
}
#endif

extern "C" void fn_1_145A8(int se, HuVecF *pos);

using namespace m513;

// Hook of the petal particle: update all particles
extern "C" void fn_1_77A4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    CFlowerEff *eff = (CFlowerEff *)particleP->work;
    eff->updateParticles(mtx);
}

// VARS OK: only the ext of the particle id differs (orig mr after the call, ours extsh); same variable and same uses
m513::CFlowerEff::CFlowerEff(HuVecF *pos)
    : m_pos(*pos)
{
    CPowerInd *power = CPowerInd::GetSingletonPtr();
    ANIMDATA *anim = power->getFlowerAnim();
    int mdl = Hu3DParticleCreate(anim, 0x40);
    m_particle = (HU3DPARTICLE *)Hu3DData[mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_77A4);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_77A4); /* writes its own particles only */
#endif
    Hu3DParticleColSet(mdl, 0xFF, 0xFF, 0x80);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_model = mdl;
    HU3DPARTICLEDATA *data = m_particle->data;
    for (int i = 0; i < m_particle->maxCnt; i++, data++) {
        initParticle(data);
    }
}

m513::CFlowerEff::~CFlowerEff()
{
    m_particle->work = 0;
    Hu3DModelKill(m_model);
}

void m513::CFlowerEff::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    if (m_done) {
        delete this;
    }
}

void m513::CFlowerEff::initParticle(HU3DPARTICLEDATA *data)
{
    data->time = 0;
    data->parManId = (frand() & 0xF) + 4;
    data->pos.x = m_pos.x;
    data->pos.y = m_pos.y;
    data->pos.z = m_pos.z;
    data->scale = 0.5f * (100.0f * (0.1f + (0.2f * (0.000015258789f * (float)(u16)frand()))));
    data->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(u16)frand()));
    data->vel.x = 0.27240694444444447 * (14.0f * (0.000030517578f * ((float)(u16)frand() - 32768.0f)));
    data->vel.y = 0.27240694444444447 * (14.0f * (0.000030517578f * ((float)(u16)frand() - 32768.0f)));
    data->vel.z = 0.27240694444444447 * -(14.0f * (0.000015258789f * (float)(u16)frand()));
    data->color.a = 0;
}

void m513::CFlowerEff::updateParticles(Mtx mtx)
{
    HU3DMODEL *model = &Hu3DData[m_model];
    HU3DPARTICLE *particle = m_particle;
    m_done = 1;
    HU3DPARTICLEDATA *data = particle->data;
    for (int i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time != 0xFF) {
            if (data->time == 0) {
                data->color.a += 0x10;
                if (data->color.a > 0xEB) {
                    data->color.a = 0xFF;
                    data->time++;
                }
            } else {
                data->color.a -= data->parManId;
                if (data->color.a < 0x14) {
                    data->color.a = 0;
                    data->time = 0xFF;
                }
            }
            data->zRot += 0.017453292f;
            data->vel.x *= 0.99f;
            data->vel.y *= 0.99f;
            data->vel.z *= 0.99f;
            data->pos.x += data->vel.x;
            data->pos.y += data->vel.y;
            data->pos.z += data->vel.z;
            m_done = 0;
        }
    }
}

static const int lbl_1_rodata_184[3] = { 0x470005, 0x470006, 0x470007 };
static const int lbl_1_rodata_194[4] = { 0x6D5, 0x6D6, 0x6D7, 0x6D8 };

m513::CFlower::CFlower(int id, HuVecF *pos, HuVecF *rot)
    : m_model(0x470004)
    , m_motEnd(0.0f)
    , m_pos(*pos)
    , m_rot(*rot)
    , m_state(0)
    , m_id(id)
    , m_leafIdx(0)
    , m_time(0.0f)
{
    CASet<CFlowerList>::GetPtr()->InsertBack(this);
    HU3DMODELID mdl = m_model;
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelShadowSet(mdl);
    Hu3DModelShadowDispOn(mdl);
    m_model.setPos(m_pos);
    m_model.setRot(m_rot);
    HU3DMOTID shape = Hu3DMotionIDGet(mdl);
    Hu3DMotionShapeSet(mdl, shape);
    Hu3DMotionShapeStartEndSet(mdl, 0.0f, m_motEnd);
    Hu3DMotionShapeSpeedSet(mdl, 0.2f);
    for (int i = 0; i < 2; i++) {
        m_leaf[i].reset(new CModel(lbl_1_rodata_184[i]));
        HU3DMODELID leaf = *m_leaf[i];
        HU3DMOTID leafShape = Hu3DMotionIDGet(leaf);
        Hu3DMotionShapeSet(leaf, leafShape);
        Hu3DMotionShapeTimeSet(leaf, 0.0f);
        Hu3DModelAttrSet(leaf, 0x40000080);
        Hu3DModelAttrSet(leaf, 1);
        Hu3DModelLayerSet(leaf, 3);
        Hu3DModelCameraSet(leaf, 1);
        Hu3DModelShadowSet(leaf);
        Hu3DModelShadowDispOn(leaf);
    }
    findNullObjs();
    FlowerProc proc = &CFlower::nullProc;
    m_proc = proc;
}

m513::CFlower::~CFlower()
{
}

void m513::CFlower::resetAttr()
{
    HU3DMODELID a = m_model;
    Hu3DModelAttrReset(a, 1);
    for (int i = 0; i < 2; i++) {
        HU3DMODELID c = *m_leaf[i];
        Hu3DModelAttrReset(c, 1);
        setLeafXForm(i);
    }
}

void m513::CFlower::hideLeaf(int i)
{
    HU3DMODELID c = *m_leaf[i];
    Hu3DModelAttrReset(c, 0x40000080);
}

void m513::CFlower::setLeafXForm(int i)
{
    HSFOBJECT *obj = m_null[i];
    Mtx mtx;
    Hu3DModelObjMtxGet(m_model, "null1", mtx);
    HuVecF pos = obj->mesh.curr.pos;
    HuVecF rot = obj->mesh.curr.rot;
    pos.z = -pos.z;
    PSVECAdd(&m_pos, &pos, &pos);
    rot.y = 180.0f;
    m_leaf[i]->setPos(pos);
    m_leaf[i]->setRot(rot);
}

static char *lbl_1_data_310[3] = { "leaf01", "leaf02", "leaf03" };

void m513::CFlower::findNullObjs()
{
    HU3DMODELID mdl = m_model;
    for (int i = 0; i < 2; i++) {
        HSFOBJECT *obj = Hu3DModelObjPtrGet(mdl, lbl_1_data_310[i]);
        m_null[i] = obj;
    }
}

// NONMATCHING: STRUCT OK; only fp/gpr allocation and the number of inline-getLeaf stack temps differ
void m513::CFlower::update(float step)
{
    if (m_state == 1) {
        return;
    }
    HU3DMODELID mdl = m_model;
    float next = m_motEnd + step;
    float cur = Hu3DData[mdl].motShapeWork.time;
    float ad;
    if (next - cur < 0.0f) {
        ad = -next - cur;
    } else {
        ad = next - cur;
    }
    if (ad > 0.6f) {
        return;
    }
    m_motEnd = next;
    if (m_motEnd >= 60.0f) {
        m_motEnd = 60.0f;
    }
    Hu3DMotionShapeStartEndSet(mdl, 0.0f, m_motEnd);
    m_time = cur / 60.0f;
    if (m_leafIdx < 2) {
        if (cur >= 20.0f * (m_leafIdx + 1)) {
            HU3DMODELID id = getLeaf(2 - (m_leafIdx + 1))->getMdlId();
            Hu3DModelAttrReset(id, 0x40000080);
            HuVecF p = m_pos;
            HuVecF *pp = &p;
            fn_1_145A8(lbl_1_rodata_194[m_leafIdx], pp);
            m_leafIdx++;
        }
    }
    for (int i = 0; i < 2; i++) {
        setLeafXForm(i);
    }
    if (cur >= 59.0f && m_state == 0) {
        m_state = 1;
        HuVecF p = m_pos;
        HuVecF *pp = &p;
        fn_1_145A8(0x6D9, pp);
        HuVecF effPos = m_pos;
        effPos.y += 380.0f;
        effPos.z += 100.0f;
        new CFlowerEff(&effPos);
        Hu3DMotionShapeSpeedSet(mdl, 1.0f);
        Hu3DMotionShapeStartEndSet(mdl, 0.0f, 100.0f);
    }
}

void m513::CFlower::callProc()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

void m513::CFlower::nullProc()
{
}
