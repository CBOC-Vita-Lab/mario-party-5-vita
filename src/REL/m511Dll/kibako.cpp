#include "REL/m511Dll.h"

extern "C" {
unsigned char fn_1_19190(HuVecF *pos, int player);
void fn_1_19364(void);
void fn_1_19450(void);
void fn_1_19480(m511::CKibako *kibako);
void fn_1_194D0(m511::CKibako *kibako);
void fn_1_1952C(m511::CKibako *kibako);
void fn_1_19648(m511::CKibako *kibako);
void fn_1_19694(CLinkList<m511::CKibako> *list, void (*func)(m511::CKibako *));
void fn_1_196F4(m511::CKibako *begin, m511::CKibako *end, void (*func)(m511::CKibako *));
// TODO(shared header): other units
void fn_1_DAB8(int idx, Vec *out);
void fn_1_18804(m511::CKibakoSplash *splash, HuVecF *pos);
int fn_1_B864(HuVecF *pos, int seNo, int playerNo);
float fn_1_1A150(m511::CWater *water, HuVecF *pos);
}

static const int s_kibakoSe[4] = { 0x6B4, 0x6B5, 0x6B6, 0x6B7 };

CLinkList<m511::CKibako> m511::CKibakoMan::s_kibakoList;

m511::CKibakoMan::CKibakoMan()
    : m_model(0x450020)
{
    HU3DMODELID mdl = m_model;
    Hu3DModelAttrSet(mdl, 1);
}

m511::CKibakoMan::~CKibakoMan()
{
    fn_1_19364();
}

void m511::CKibakoMan::createKibako()
{
    for (int i = 1; i < 4; i++) {
        for (int j = 0; j < i; j++) {
            float ang = (float)(3.141592653589793 * (double)(360.0f * CRandom::randomMantissa() - 180.0f) / 180.0);
            Vec pos;
            fn_1_DAB8(i, &pos);
            pos.x = (float)((double)pos.x + 300.0 * ((double)(j + 2) * cos((double)ang)));
            pos.y = 0.0f;
            pos.z = (float)((double)pos.z + 300.0 * ((double)(j + 2) * sin((double)ang)));
            new CKibako(&m_model, &pos);
            printf("%d:%f %f\n", j + i * 5, pos.x, pos.z);
        }
    }
}

void m511::CKibakoMan::on_update()
{
    fn_1_19450();
}

void m511::CKibakoMan::set_phase(int phase)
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

m511::CKibako::CKibako(CModel *unused, Vec *pos)
    : m_active(1)
    , m_model(0x450020)
    , m_pos(*pos)
    , m_frame(0)
    , m_splashed(0)
    , m_splash(0)
{
    CKibakoMan::s_kibakoList.InsertBack(this);
    HU3DMODELID mdl = m_model;
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelCameraSet(mdl, 0xF);
    Hu3DModelAttrSet(mdl, 0x40000080);
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DMotionTimeSet(mdl, 0.0f);
    m_water = CSingleton<CWater>::GetSingletonPtr();
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    fn_1_19648(this);
    m_splash.reset(new CKibakoSplash());
}

extern "C" unsigned char fn_1_19190(HuVecF *pos, int player)
{
    unsigned char hit = 0;
    m511::CKibako *begin;
    m511::CKibako *end;
    for (begin = m511::CKibakoMan::s_kibakoList.Begin(), end = m511::CKibakoMan::s_kibakoList.End(); begin != end; begin = begin->next()) {
        if (begin->m_active) {
            float dx = begin->m_pos.x - pos->x;
            float adx = (dx < 0.0f) ? -dx : dx;
            float dz = begin->m_pos.z - pos->z;
            float adz = (dz < 0.0f) ? -dz : dz;
            if (adx < 200.0 && adz < 200.0) {
                HU3DMODELID mdl = begin->m_model;
                Hu3DModelAttrReset(mdl, 0x40000080);
                Hu3DModelAttrReset(mdl, 0x40000040);
                s16 motId = Hu3DMotionIDGet(mdl);
                Hu3DMotionSet(mdl, motId);
                Hu3DMotionTimeSet(mdl, 0.0f);
                begin->m_active = 0;
                begin->m_frame = 0;
                hit = 1;
                begin->m_player = player;
            }
        }
    }
    return hit;
}

extern "C" void fn_1_19364(void)
{
    while (!m511::CKibakoMan::s_kibakoList.IsEmpty()) {
        delete m511::CKibakoMan::s_kibakoList.Last();
    }
}

extern "C" void fn_1_19450(void)
{
    fn_1_19694(&m511::CKibakoMan::s_kibakoList, fn_1_19480);
}

extern "C" void fn_1_19480(m511::CKibako *kibako)
{
    if (kibako->m_active) {
        fn_1_194D0(kibako);
    } else {
        fn_1_1952C(kibako);
    }
    fn_1_19648(kibako);
}

extern "C" void fn_1_194D0(m511::CKibako *kibako)
{
    kibako->m_pos.y = (float)((double)kibako->m_pos.y + 0.02 * (double)(fn_1_1A150(kibako->m_water, &kibako->m_pos) - kibako->m_pos.y));
}

extern "C" void fn_1_1952C(m511::CKibako *kibako)
{
    if ((float)kibako->m_frame < 60.0f) {
        if (kibako->m_frame & 1) {
            kibako->m_model.resetAttr(1);
            return;
        }
        if (!kibako->m_splashed && (float)kibako->m_frame > 42.0f) {
            fn_1_18804(kibako->m_splash.get(), &kibako->m_pos);
            kibako->m_splashed = 1;
            fn_1_B864(&kibako->m_pos, s_kibakoSe[kibako->m_player], kibako->m_player);
        }
    }
    kibako->m_model.setAttr(1);
}

extern "C" void fn_1_19648(m511::CKibako *kibako)
{
    kibako->m_model.setRot(kibako->m_rot);
    kibako->m_model.setPos(kibako->m_pos);
    kibako->m_frame++;
}

extern "C" void fn_1_19694(CLinkList<m511::CKibako> *list, void (*func)(m511::CKibako *))
{
    fn_1_196F4(list->Begin(), list->End(), func);
}

#pragma auto_inline off
extern "C" void fn_1_196F4(m511::CKibako *begin, m511::CKibako *end, void (*func)(m511::CKibako *))
{
    while (begin != end) {
        func(begin);
        begin = begin->next();
    }
}
#pragma auto_inline reset
