// structdiff review 2026-12-19: fn_1_D31C and fn_1_D658 differ only by call-name relocations (setMotion = fn_1_D6E4, vector insert = fn_1_D7F0). VARS OK.
// NONMATCHING (CKuribo ctor fn_1_C994 / dtor fn_1_CDF0, unpaired): the original has the data members 0x14..0x54 directly in CKuribo, stores
// its own vptr (0x54) BEFORE initialising them and has no `if(this)` guard for a member block. Here the members live in the non-virtual base
// CKuriboData (only way found to put the vptr at 0x54), so ctor order and the dtor guard differ by 3 instructions; behaviour is the same.
#include "REL/m501/m501_math.h"
#include <string.h>
#include <math.h>
#include "game/hu3d.h"
#include "game/data.h"
extern "C" {
#include "game/frand.h"
}
#include "REL/mg_cpp/assert.h"
#include "REL/m517Dll/kuribo.h"

static HuVecF lbl_1_data_3F0 = { 1.0f, 4179.734f, 3252.001f };
static GXColor lbl_1_data_3FC = { 0xFF, 0xFF, 0xFF, 0xFF };

// the original MSL template instantiations (defined at the end of this file)
template <> short &std::__vector_pod<short, std::allocator<short> >::at(unsigned long idx);
template <> void std::__vector_pod<short, std::allocator<short> >::insert(short *pos, unsigned long n, const short &val);

m517::CKuribo::CKuribo(HuVecF *pos, HuVecF *rot, int mode)
    : CModel(0x4B000A)
{
    m_mode = mode;
    m_pos = *pos;
    m_rot = *rot;
    m_state = 0;
    HU3DMODELID mdl = getMdlId();
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelLightInfoSet(mdl, 0);
    Hu3DModelPosSet(mdl, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(mdl, rot->x, rot->y, rot->z);
    loadMotion(0x4B000B);
    loadMotion(0x4B000C);
    Hu3DMotionSet(mdl, m_motions.at(0));
    setAttr(0x40000001);
    m_curMotion = 0;
    m_timer = 0;
    m_wait = (frand() % 5) * 60;
    switch(m_mode) {
        case 0:
            m_dir = frand() & 1;
            break;
        case 1:
            m_dir = 0;
            break;
        case 2:
            m_dir = 1;
            break;
    }
    m_dust = new CDustQuad();
}

m517::CKuribo::~CKuribo()
{
}

void m517::CKuribo::setLight(s16 mdlId)
{
    HuVecF dir;
    VECNormalize(&lbl_1_data_3F0, &dir);
    VECScale(&dir, &dir, -1.0f);
    HU3DMODEL *model = &Hu3DData[mdlId];
    HSFDATA *hsf = model->hsf;
    if(model->lLightId[0] == -1) {
        HSFOBJECT *obj = hsf->object;
        for(int i = 0; i < hsf->objectNum; i++, obj++) {
            s16 light = Hu3DLLightCreateV(mdlId, &lbl_1_data_3F0, &dir, &lbl_1_data_3FC);
            Hu3DLLightStaticSet(mdlId, light, 1);
        }
    }
}

void m517::CKuribo::setAmbient(s16 mdlId)
{
    Hu3DModelAmbSet(mdlId, 1.0f, 1.0f, 1.0f);
}

void m517::CKuribo::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m517::CKuribo::moveSpin()
{
    switch(m_state) {
        case 0:
            if(m_timer < m_wait) {
                break;
            }
            m_timer = 0;
            setMotion(1);
            m_state++;
        case 1:
            if(m_dir != 0) {
                m_rot.y += 2.9508197f;
            } else {
                m_rot.y -= 2.9508197f;
            }
            if(m_timer < 60) {
                break;
            }
            m_timer = 0;
            m_state++;
        case 2: {
            float ang = 3.141592653589793 * m_rot.y / 180.0;
            float speed = 1.6666666f;
            m_pos.x += speed * sin(ang);
            m_pos.z += speed * cos(ang);
            if(m_timer < 240) {
                break;
            }
            setMotion(0);
            m_wait = (frand() % 5) * 60;
            m_dir = frand() & 1;
            m_timer = 0;
            m_state = 0;
            break;
        }
    }
}

void m517::CKuribo::moveSway()
{
    switch(m_state) {
        case 0:
            if(m_timer < m_wait) {
                break;
            }
            m_timer = 0;
            setMotion(1);
            m_state++;
        case 1:
            if(m_dir == 0) {
                m_rot.y += 0.73770493f;
            } else {
                m_rot.y -= 0.73770493f;
            }
            if(m_timer < 60) {
                break;
            }
            m_timer = 0;
            m_state++;
            setMotion(0);
            m_wait = (frand() % 5) * 60;
            m_dir ^= 1;
            m_timer = 0;
            m_state = 0;
            break;
    }
}

void m517::CKuribo::on_update()
{
    if(m_mode != -1) {
        switch(m_mode) {
            case 0:
                switch(m_state) {
                    case 0:
                        if(m_timer < m_wait) {
                            break;
                        }
                        m_timer = 0;
                        setMotion(1);
                        m_state++;
                    case 1:
                        if(m_dir != 0) {
                            m_rot.y += 2.9508197f;
                        } else {
                            m_rot.y -= 2.9508197f;
                        }
                        if(m_timer < 60) {
                            break;
                        }
                        m_timer = 0;
                        m_state++;
                    case 2: {
                        float ang = 3.141592653589793 * m_rot.y / 180.0;
                        float speed = 1.6666666f;
                        m_pos.x += speed * sin(ang);
                        m_pos.z += speed * cos(ang);
                        if(m_timer < 240) {
                            break;
                        }
                        setMotion(0);
                        m_wait = (frand() % 5) * 60;
                        m_dir = frand() & 1;
                        m_timer = 0;
                        m_state = 0;
                        break;
                    }
                }
                break;
            case 1:
            case 2:
                switch(m_state) {
                    case 0:
                        if(m_timer < m_wait) {
                            break;
                        }
                        m_timer = 0;
                        setMotion(1);
                        m_state++;
                    case 1:
                        if(m_dir == 0) {
                            m_rot.y += 0.73770493f;
                        } else {
                            m_rot.y -= 0.73770493f;
                        }
                        if(m_timer < 60) {
                            break;
                        }
                        m_timer = 0;
                        m_state++;
                        setMotion(0);
                        m_wait = (frand() % 5) * 60;
                        m_dir ^= 1;
                        m_timer = 0;
                        m_state = 0;
                        break;
                }
                break;
        }
        setPos(m_pos);
        setRot(m_rot);
        CDustQuad *dust = m_dust.get();
        dust->m_pos.x = m_pos.x;
        dust->m_pos.y = m_pos.y;
        dust->m_pos.z = m_pos.z;
        m_timer++;
    }
}

void m517::CKuribo::loadMotion(int dataNum)
{
    HU3DMODELID mdl = getMdlId();
    short motId = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    m_motions.insert(m_motions.end(), 1, motId);
}

void m517::CKuribo::setMotion(unsigned int idx)
{
    short motId = m_motions.at(idx);
    if(m_curMotion != (unsigned int)motId) {
        Hu3DMotionShiftSet(*this, motId, 0.0f, 8.0f, 0x40000001);
        m_curMotion = idx;
    }
}

template <>
short &std::__vector_pod<short, std::allocator<short> >::at(unsigned long idx)
{
    if(idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    short **pd = &m_data;
    return *(*pd + idx);
}

// NONMATCHING: reviewed against fn_1_D7F0: same algorithm (aliasing fix-up pos+n<=x<end, doubling growth, copy halves around the hole);
// the original copies blocks with memmove/memcpy and goes through many inline temps, here plain element loops (same result).
template <>
void std::__vector_pod<short, std::allocator<short> >::insert(short *pos, unsigned long n, const short &val)
{
    std::__vector_insert<short>(m_cap, m_size, m_data, pos, n, val);
}
