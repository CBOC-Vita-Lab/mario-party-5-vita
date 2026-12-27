#include <stdio.h>
#include <string.h>
extern "C" {
#include "game/frand.h"
}
#include "game/hu3d.h"
#include "REL/m513Dll.h"

using namespace m513;

static const int lbl_1_rodata_3EC[3] = { 0, 2, 3 };

// NONMATCHING: structdiff DIFF is only (a) the call to the unpaired CVecS16Pod::reserve (fn_1_ECB8, heiho.cpp) and
// (b) the PTMF constants placed at the start of .data here but at its end in the original; code is the same.
m513::CKuribo::CKuribo(HuVecF *pos, HuVecF *rot)
    : m_model(0x47000F)
    , m_motNo(-1)
    , m_motNext(-1)
    , m_state(0)
    , m_time(0.0f)
    , m_unk4C(-1)
{
    CASet<CKuriboList>::GetPtr()->InsertBack(this);
    m_unk18 = 60.000004f;
    HuVecF *posDst = &m_pos;
    HuVecF *posDst2 = posDst;
    posDst2->x = pos->x;
    posDst2->y = pos->y;
    posDst2->z = pos->z;
    m_rot.x = rot->x;
    m_rot.y = rot->y;
    m_rot.z = rot->z;
    HU3DMODELID mdl = m_model;
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 3);
    m_motId.clear();
    m_motId.reserve(4);
    loadMotion(0x470010);
    loadMotion(0x470011);
    loadMotion(0x470012);
    loadMotion(0x470013);
    ((m_motId.size() == 4) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "kuribo.cpp", 0x34)));
    setMotion(0, 0, 16.0f);
    Hu3DMotionTimeSet(mdl, 4.0f * (float)(frand() & 0x1F));
    m_model.setPos(m_pos);
    m_model.setRot(m_rot);
    int dir;
    if (rot->y == 135.0f) {
        dir = 0;
    } else {
        dir = 1;
    }
    m_dir = dir;
    m_wait = 0.5f * (0.000015258789f * (float)(u16)frand());
    if ((frand() & 7) == 0) {
        float yaw;
        if (m_dir == 0) {
            yaw = 90.0f;
        } else {
            yaw = 0.0f;
        }
        m_rot.y = yaw;
        setMotion(0, 0, 16.0f);
        m_state = 3;
        KuriboProc proc = &CKuribo::procIdle;
        m_proc = proc;
    } else {
        KuriboProc proc = &CKuribo::procStart;
        m_proc = proc;
    }
}

m513::CKuribo::~CKuribo()
{
}

// NONMATCHING: only register numbers differ (mdl/end swapped); the DIFF note is the call to the unpaired CVecS16Pod::insert
void m513::CKuribo::loadMotion(int fileId)
{
    HU3DMODELID mdl = m_model;
    HU3DMOTID mot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(fileId, 0x10000000, HEAP_MODEL));
    s16 **pd = &m_motId.m_data;
    s16 *end = *pd + m_motId.m_size;
    m_motId.insert(end, 1, mot);
}

void m513::CKuribo::setMotion(int idx, u8 once, float shift)
{
    HU3DMODELID mdl = m_model;
    s16 *p = m_motId.at(idx);
    HU3DMOTID mot = *p;
    if (m_motNo != idx) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        Hu3DMotionShiftSet(mdl, mot, 0.0f, shift, (once == 0) ? 0x40000001 : 0);
        m_motNo = idx;
    }
}

// Wait, turn slowly for 3 seconds, then become idle
// NONMATCHING: STRUCT OK; register numbers of the inline at()/this temps differ, PTMF constant placement in .data
void m513::CKuribo::procStart()
{
    switch (m_state) {
    case 0:
        m_time += 0.016666666666666666;
        if (m_time < m_wait) {
            break;
        }
        m_time = 0.0f;
        setMotion(2, 0, 16.0f);
        Hu3DMotionShiftStartEndSet(m_model, 60.0f, 159.0f);
        m_state++;
    case 1: {
        m_time += 0.016666666666666666;
        float speed;
        if (m_dir == 0) {
            speed = 0.22222222f;
        } else {
            speed = 0.25f;
        }
        float turn = speed;
        float step;
        if (m_dir == 0) {
            step = -turn;
        } else {
            step = turn;
        }
        m_rot.y += step;
        if (m_time < 3.0f) {
            break;
        }
        setMotion(0, 0, 16.0f);
        m_state++;
    }
    case 2: {
        KuriboProc proc = &CKuribo::procIdle;
        m_proc = proc;
        m_state++;
    }
    }
}

// Random idle motions with random waits
// NONMATCHING: STRUCT OK; register numbers of the inline at()/this temps differ
void m513::CKuribo::procIdle()
{
    switch (m_state) {
    case 0:
        m_time += 0.016666666666666666;
        if (m_time < m_wait) {
            break;
        }
        m_time = 0.0f;
        setMotion(m_motNext, 0, 16.0f);
        if (m_motNext == 3) {
            Hu3DMotionShiftStartEndSet(m_model, 40.0f, 159.0f);
        }
        m_time = 0.0f;
        m_wait = 1.0f + 3.0f * (0.000015258789f * (float)(u16)frand());
        m_state++;
    case 1:
        m_time += 0.016666666666666666;
        if (m_time < m_wait) {
            break;
        }
        {
            int sel = frand() % 3;
            int mot = lbl_1_rodata_3EC[sel];
            setMotion(mot, 0, 16.0f);
            switch (lbl_1_rodata_3EC[sel]) {
            case 2:
                Hu3DMotionShiftStartEndSet(m_model, 60.0f, 159.0f);
                break;
            case 3:
                Hu3DMotionShiftStartEndSet(m_model, 40.0f, 159.0f);
                break;
            }
            m_time = 0.0f;
            m_wait = 1.0f + 3.0f * (0.000015258789f * (float)(u16)frand());
        }
        break;
    }
}

// Wait, then play motion 1 and stay there
// NONMATCHING: STRUCT OK; register numbers of the inline at()/this temps differ
void m513::CKuribo::procHold()
{
    switch (m_state) {
    case 0:
        m_time += 0.016666666666666666;
        if (m_time < m_wait) {
            break;
        }
        setMotion(1, 0, 16.0f);
        m_state++;
    case 1:
        break;
    }
}

void m513::CKuribo::fn_FAE4()
{
    m_state = 0;
    m_time = 0.0f;
    m_wait = 0.5f * (0.000015258789f * (float)(u16)frand());
    KuriboProc proc = &CKuribo::procHold;
    m_proc = proc;
}

void m513::CKuribo::update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_model.setPos(m_pos);
    m_model.setRot(m_rot);
}

void m513::CKuribo::fn_FC08(int mode)
{
    if (m_unk4C != mode) {
        switch (mode) {
        case 0:
            m_motNext = 0;
            break;
        case 1:
            m_motNext = 3;
            break;
        }
        m_time = 0.0f;
        m_wait = 0.000015258789f * (float)(u16)frand();
        m_state = 0;
        m_unk4C = mode;
    }
}
