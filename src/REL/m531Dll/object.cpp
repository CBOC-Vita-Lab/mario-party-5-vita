#include "REL/m531Dll.h"

extern "C" {
#include "game/audio.h"
#include "game/charman.h"
}

static inline float MinF(float a, float b)
{
    return (a < b) ? a : b;
}

static HuVecF lbl_1_data_1D0[8] = {
    { -800.0f, -1200.0f, -300.0f },
    { -400.0f, -1200.0f, 0.0f },
    { 0.0f, -1200.0f, 200.0f },
    { 400.0f, -1200.0f, 400.0f },
    { 800.0f, -1200.0f, 600.0f },
    { -300.0f, -1200.0f, 800.0f },
    { -200.0f, -1200.0f, 200.0f },
    { -400.0f, -1200.0f, 300.0f },
};

struct GuruInit {
    HuVecF pos;
    HuVecF rot;
};

static GuruInit lbl_1_data_230[5] = {
    { { -722.0f, -389.0f, -53.0f }, { 0.0f, 59.4f, 0.0f } },
    { { 687.0f, -406.0f, 145.0f }, { 0.0f, -69.5f, 0.0f } },
    { { -13.0f, -582.0f, 433.0f }, { 0.0f, -120.0f, 0.0f } },
    { { -711.0f, -582.0f, 404.0f }, { 0.0f, -226.0f, 0.0f } },
    { { 877.0f, -582.0f, -206.0f }, { 0.0f, -22.4f, 0.0f } },
};

static int lbl_1_data_2A8[5] = { 1, 0, 0, 0, 1 };
static u8 lbl_1_data_2BC[5] = { 0, 0, 1, 0, 0 };
static char lbl_1_data_300[0x14] = "g003m2-itemhook_R";

static const HuVecF lbl_1_rodata_428 = { -732.0f, -222.0f, -185.0f };
static const HuVecF lbl_1_rodata_434 = { 0.0f, 45.0f, 0.0f };
static const HuVecF lbl_1_rodata_444 = { 0.0f, 100.0f, 45.0f };
static const u32 lbl_1_rodata_484[2] = { 0x590012, 0x590013 };

CObjMan::CObjMan(OMOBJMAN *objman)
{
    for(int i=0; i<8; i++) {
        m_cloud[i] = new CObjCloud(objman, (HuVecF *)&lbl_1_data_1D0[i]);
    }
    m_main = new CObj3D(objman, 0x590000, 1, 4, 1);
    CObj3D *mn = m_main;
    s16 mdl = (s16)(int)mn->m_model;
    Hu3DModelShadowMapSet(mdl);
    m_back = new CObj3D(objman, 0x590001, 1, 4, 1);
    for(int j=0; j<5; j++) {
        m_guru[j] = new CObjGuru(objman, j, lbl_1_data_2A8[j], lbl_1_data_230[j].pos, lbl_1_data_230[j].rot, lbl_1_data_2BC[j]);
    }
    HuVecF a = lbl_1_rodata_428;
    HuVecF b = lbl_1_rodata_434;
    m_effect = new CEffect(0x590003, 12, a, b);
}

CObjMan::~CObjMan()
{
    int i;
    int j;
    for(i=0; i<5; i++) {
        delete m_guru[i];
    }
    delete m_main;
    delete m_back;
    delete m_effect;
    for(j=0; j<8; j++) {
        delete m_cloud[j];
    }
}

CObjCloud::~CObjCloud()
{
}

CObjGuru::~CObjGuru()
{
}

CObjStar::CObjStar(OMOBJMAN *objman, int dataNum, int flag)
    : CObj3D(objman, dataNum, 3, 4, 1)
{
    m_state = 0;
    m_tick = 0;
    m_flag = flag;
    m_phase = 0;
    m_sfx = 0;
    setShadow();
    s16 mdl = (s16)m_model;
    Hu3DModelAttrSet(mdl, 0x40000080);
    m_scale3[0] = m_scale3[1] = m_scale3[2] = 1.0f;
}

void CObjStar::applyXForm()
{
    int mdl = getModel();
    Hu3DModelPosSet(mdl, m_pos.x, m_pos.y, m_pos.z);
    Hu3DModelRotSet(mdl, m_rot.x, m_rot.y, m_rot.z);
}

void CObjStar::start()
{
    if(m_state == 0) {
        HuAudFXPlay(0x7A3);
        s16 mdl = (s16)m_model;
        Hu3DModelAttrReset(mdl, 0x40000080);
        m_state = 1;
    }
}

// harmless: only the CSingleton<CCleanMan>::ms_pointer bss symbol differs (original bss:1c).
void CObjStar::updateState1()
{
    int mdl = getModel();
    CClean *obj = CCleanMan::GetSingletonPtr()->getObj(0);
    Mtx mtx;
    Hu3DModelObjMtxGet(mdl, "guruguru6-cyl1", mtx);
    HuVecF v = lbl_1_rodata_444;
    PSMTXMultVec(mtx, (Vec *)&v, (Vec *)&v);
    Hu3DModelObjMtxGet(mdl, "guruguru6-scale_dmy", mtx);
    float s = MinF(mtx[1][1], 1.0f);
    if(m_flag == 0) {
        obj->setCenter(&v);
        obj->setBlend(s);
        if(m_sfx == 0 && v.y < 28.0f) {
            HuAudFXPlay(0x7A4);
            HuAudFXPlay(0x7A5);
            m_sfx = 1;
        }
    }
    if(s >= 1.0f) {
        m_state = 2;
        m_savePos[0] = m_pos.x;
        m_savePos[1] = m_pos.y;
        m_savePos[2] = m_pos.z;
        Hu3DModelAttrSet(getModel(), 0x40000080);
    }
}

// NONMATCHING (size matches): case 1 lerp `x += (c - x) * 0.5f` loads its constants in a different order/registers.
void CObjStar::updateState2()
{
    s16 mdl = getModel();
    switch(m_phase) {
    case 0:
        m_scale3[0] += (0.2f - m_scale3[0])/6.0f;
        m_scale3[1] += (0.2f - m_scale3[1])/6.0f;
        m_scale3[2] += (0.2f - m_scale3[2])/6.0f;
        if(m_scale3[0] > 0.3f) {
            break;
        }
        m_phase++;
    case 1:
        m_scale3[0] = m_scale3[0] + (1.5f - m_scale3[0]) * 0.5f;
        m_scale3[1] = m_scale3[1] + (1.0f - m_scale3[1]) * 0.5f;
        m_scale3[2] = m_scale3[2] + (0.5f - m_scale3[2]) * 0.5f;
        if(m_scale3[0] < 1.3) {
            break;
        }
        m_phase++;
    case 2:
        m_scale3[0] += -m_scale3[0]/5.0f;
        m_scale3[1] += -m_scale3[1]/5.0f;
        m_scale3[2] += -m_scale3[2]/5.0f;
        if(m_scale3[0] > 0.1f) {
            break;
        }
        {
            HuVecF pos;
            m_scale3[0] = m_scale3[1] = m_scale3[2] = 0.0f;
            m_state = 3;
            pos.x = m_pos.x;
            pos.y = 22.5f + m_pos.y;
            pos.z = 50.0f + m_pos.z;
            CharEffectHitCreate(1, &pos, &m_rot);
            m_phase++;
        }
        break;
    }
    m_pos.y = m_savePos[1] + 22.5f*(1.0f - m_scale3[1]);
    m_pos.z = m_savePos[2] + 50.0f*(1.0f - m_scale3[2]);
    Hu3DModelScaleSet(mdl, m_scale3[0], m_scale3[1], m_scale3[2]);
}

// NONMATCHING: the original (0x584) inlines applyXForm/updateState1/updateState2 here and ALSO keeps their
// out-of-line copies. MWCC's auto-inliner does not inline them from this source; with the `inline` keyword it
// does, but then the out-of-line copies are dropped. Logic identical.
void CObjStar::on_update()
{
    applyXForm();
    switch(m_state) {
    case 1:
        updateState1();
        break;
    case 2:
        updateState2();
        break;
    }
    m_tick++;
}

// harmless: only the vtable symbol differs (original vtable is in object_setup .data).
CObjGuru::CObjGuru(OMOBJMAN *objman, int idx, int motIdx, HuVecF pos, HuVecF rot, u8 flag)
    : CObj3D(objman, 0x590011, 3, 4, 1)
{
    s16 mdl = getModel();
    HU3DMOTID mot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_rodata_484[motIdx], 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, mot);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
    HU3DMODEL *model = &Hu3DData[mdl];
    if(flag != 0) {
        model->ambR = 0.5f;
        model->ambB = 0.2f;
        model->ambG = 0.7f;
    } else {
        model->ambR = 0.7f;
        model->ambB = 0.7f;
        model->ambG = 0.65f;
    }
    m_hookModel = Hu3DModelCreate(HuDataSelHeapReadNum(0x590010, 0x10000000, HEAP_MODEL));
    Hu3DModelHookSet(getModel(), lbl_1_data_300, m_hookModel);
}

CObjCloud::CObjCloud(OMOBJMAN *objman, HuVecF *pos)
    : CObj3D(objman, 0x59000A, 0, 4, 1)
{
    s16 mdl = getModel();
    float scale = 0.5f + 0.5f*(0.000015258789f*(float)(u16)frand());
    Hu3DModelScaleSet(mdl, scale, scale, scale);
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
}

void CObjCloud::on_update()
{
    m_pos.x += 0.33333334f;
    if(m_pos.x > 1200.0f) {
        m_pos.x = -1200.0f;
    }
    s16 mdl = getModel();
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(mdl, m_pos.x, m_pos.y, m_pos.z);
}

CObjStar::~CObjStar()
{
}

void CObjGuru::on_update()
{
}
