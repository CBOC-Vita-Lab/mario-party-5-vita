#include <stdio.h>
#include <string.h>
#include "game/hu3d.h"
#include "REL/m513Dll.h"

// TODO(shared header): libc decl missing
extern "C" void abort(void);
#ifndef TARGET_PC
extern "C" void *memmove(void *dst, const void *src, unsigned long n);
#endif
extern "C" int fn_1_145A8(int se, HuVecF *pos);

using namespace m513;

// Hook object names of the four Heiho (p01..p04) in the motion model
static char *lbl_1_data_4C4[4] = { "p01", "p02", "p03", "p04" };

static inline void playSe(HuVecF *pos, int se)
{
    fn_1_145A8(se, pos);
}

static float lbl_1_data_52C[4] = { 4.0f, 3.5f, 3.0f, 2.5f };
static const int lbl_1_rodata_374[5] = { 0x6D1, 0x6D2, 0x6D3, 0x6D4, 0 };

m513::CHeihoMove::CHeihoMove()
    : m_model(0)
{
    m_model.reset(new CModel(0x47000D));
}

m513::CHeihoMove::~CHeihoMove()
{
}

bool m513::CHeihoMove::getHook(int idx, HuVecF *pos, HuVecF *rot)
{
    HU3DMODELID id = *m_model;
    HSFOBJECT *obj = Hu3DModelObjPtrGet(id, lbl_1_data_4C4[idx]);
    if (obj) {
        *pos = obj->mesh.curr.pos;
        *rot = obj->mesh.curr.rot;
        rot->y += 90.0f;
    }
    return Hu3DMotionEndCheck(id) == 0;
}

// NONMATCHING: structdiff DIFF is only the call to the unpaired CVecS16Pod::reserve, the PTMF constants' .data placement,
// and the config/symbols.txt label sm_ptr__26CASet<Q24m51311CHeihoList> (the class is CHeihoList = 10 chars; a naming slip there)
m513::CHeiho::CHeiho(int idx)
    : m_model(0x470008)
    , m_motNo(-1)
    , m_idx(idx)
    , m_state(0)
    , m_time(0.0f)
    , m_unk48(0.0f)
    , m_unk4C(0)
{
    CASet<CHeihoList>::GetPtr()->InsertBack(this);
    m_unk28 = 60.000004f;
    HU3DMODELID mdl = m_model;
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelShadowSet(mdl);
    Hu3DModelShadowDispOn(mdl);
    m_motId.clear();
    m_motId.reserve(4);
    loadMotion(0x470009);
    loadMotion(0x47000B);
    loadMotion(0x47000C);
    loadMotion(0x47000A);
    ((m_motId.size() == 4) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "heiho.cpp", 0x58)));
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_model.setPos(m_pos);
    attachHook();
    setMotion(0, 0, 8.0f);
    HeihoProc proc = &CHeiho::procMove;
    m_proc = proc;
}

m513::CHeiho::~CHeiho()
{
}

// Hand the item (torch) model to the Heiho's left hand
void m513::CHeiho::attachHook()
{
    HU3DMODELID mdl = m_model;
    HU3DMODELID hook = Hu3DModelCreate(HuDataSelHeapReadNum(0x47000E, 0x10000000, HEAP_MODEL));
    Hu3DModelHookSet(mdl, "itemhook_L", hook);
    Hu3DModelRotSet(hook, 0.0f, 270.0f, 0.0f);
    Hu3DModelLayerSet(hook, 3);
    Hu3DModelCameraSet(hook, 1);
    Hu3DModelShadowSet(hook);
    Hu3DModelShadowDispOn(hook);
    m_hookModel = hook;
}

void m513::CHeiho::detachHook()
{
    HU3DMODELID mdl = m_model;
    Hu3DModelHookReset(mdl);
    Hu3DModelKill(m_hookModel);
}

// Show the flower that belongs to this Heiho
void m513::CHeiho::showFlower()
{
    CFlowerList *list = CASet<CFlowerList>::GetPtr();
    CFlower *f = list->Begin();
    CFlower *end = list->End();
    while (f != end) {
        if (f->m_id == m_idx) {
            break;
        }
        f = f->next();
    }
    f->resetAttr();
}

void m513::CHeiho::nullProc()
{
}

// Main walk-in / throw-flower sequence
// NONMATCHING: 8 bytes short (0x4AC vs 0x4B4), so it stays unpaired for check.py/structdiff. By a normalised
// instruction diff (tools in the worker notes) the only differences are: (a) both playSe() calls: the original stores
// &sePos in a stack temp before loading the SE id, mine passes it straight into r4 (tried pointer/ref/by-value param
// forms of the inline wrapper: no change); (b) register numbers. Logic read against the asm and equal.
void m513::CHeiho::procMove()
{
    switch (m_state) {
    case 0: {
        CHeihoMove *move = CHeihoMove::GetSingletonPtr();
        setMotion(1, 0, 8.0f);
        move->getHook(m_idx, &m_pos, &m_rot);
        m_time += 0.016666666666666666;
        m_unk48 += 0.016666666666666666;
        if (m_unk48 > 0.25f) {
            HuVecF sePos = m_pos;
            playSe(&sePos, 0x2C2);
            m_unk48 = 0.0f;
        }
        if (m_time < lbl_1_data_52C[m_idx]) {
            break;
        }
        m_time = 0.0f;
        m_state++;
    }
    case 1:
        m_rot.y += -m_rot.y / 12.0f;
        m_pos.z += (-340.0f - m_pos.z) / 30.0f;
        m_time += 0.016666666666666666;
        if (m_time < 1.0f) {
            break;
        }
        setMotion(2, 1, 8.0f);
        m_state++;
    case 2:
        if (m_unk4C != 0xFF) {
            m_unk4C++;
            if (m_unk4C == 0xF) {
                HU3DMODELID mdl = m_model;
                Hu3DModelHookReset(mdl);
                Hu3DModelKill(m_hookModel);
                showFlower();
                m_unk4C = 0xFF;
                HuVecF sePos = m_pos;
                playSe(&sePos, lbl_1_rodata_374[m_idx]);
            }
        }
        if (!Hu3DMotionEndCheck(m_model)) {
            break;
        }
        m_state++;
    case 3:
        setMotion(0, 0, 8.0f);
        HeihoProc proc = &CHeiho::nullProc;
        m_proc = proc;
        break;
    }
}

void m513::CHeiho::update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_model.setPos(m_pos);
    m_model.setRot(m_rot);
}

// NONMATCHING: only register numbers differ (mdl/end swapped); structdiff DIFF note = call to unpaired CVecS16Pod::insert
void m513::CHeiho::loadMotion(int fileId)
{
    HU3DMODELID mdl = m_model;
    HU3DMOTID mot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(fileId, 0x10000000, HEAP_MODEL));
    s16 **pd = &m_motId.m_data;
    s16 *end = *pd + m_motId.m_size;
    m_motId.insert(end, 1, mot);
}

void m513::CHeiho::setMotion(int idx, u8 once, float shift)
{
    HU3DMODELID mdl = m_model;
    s16 *p = m_motId.at(idx);
    HU3DMOTID mot = *p;
    if (m_motNo != idx) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        u32 attr;
        if (once == 0) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(mdl, mot, 0.0f, shift, attr);
        m_motNo = idx;
    }
}

// Heiho got hit: play the hit sound and the 'hit' motion
void m513::CHeiho::onHit()
{
    HuVecF sePos = m_pos;
    HuVecF *pSe = &sePos;
    fn_1_145A8(0x2C5, pSe);
    HU3DMODELID mdl = m_model;
    s16 *p = m_motId.at(3);
    HU3DMOTID mot = *p;
    if (m_motNo != 3) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        Hu3DMotionShiftSet(mdl, mot, 0.0f, 8.0f, 0x40000001);
        m_motNo = 3;
    }
    HeihoProc proc = &CHeiho::nullProc;
    m_proc = proc;
}

s16 *m513::CVecS16Pod::at(u32 idx)
{
    if (idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    s16 **pd = &m_data;
    return *pd + idx;
}

// NONMATCHING: the original is a deeply inlined MSL template (each helper spills its `this`/result to a
// stack temp); same algorithm, but 0x35C bytes instead of 0x3B0, so it stays unpaired. Not structdiff-proven.
// NOTE: the original copies the element with lhz (u16), ours lha: same bits stored.
void m513::CVecS16Pod::insert(s16 *pos, u32 n, const s16 &val)
{
    if (n == 0) {
        return;
    }
    u32 max = max_size();
    if (n > max || m_size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (m_size + n <= capacity()) {
        s16 *end = end_();
        u32 cnt = end - pos;
        const s16 *x = &val;
        if (end - (cnt - n) <= x && x < end) {
            x += n;
        }
        if (cnt != 0) {
            memmove(end + n - (end - pos), pos, (end - pos) * 2);
        }
        s16 *d = pos;
        for (u32 i = n; i != 0; i--) {
            *d = *x;
            d++;
        }
        m_size += n;
    } else {
        s32 idx = pos - begin_();
        s16 **pd = &m_data;
        s16 *old = *pd;
        u32 newSize = m_size + n;
        u32 newCap = capacity() ? capacity() : 1;
        while (newSize > newCap) {
            if (newCap < (max >> 1)) {
                newCap *= 2;
            } else {
                newCap = max;
            }
        }
        s16 **pd2 = &m_data;
        s16 *nd = (s16 *)::operator new(newCap * 2);
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        *pd2 = nd;
        u32 cnt = n;
        s16 *d = begin_() + idx;
        for (; cnt != 0; cnt--) {
            *d = val;
            d++;
        }
        if (old) {
            s16 **pd3 = &m_data;
            memcpy(*pd3, old, ((old + idx) - old) * 2);
            memcpy(*(&m_data) + idx + n, old + idx, ((old + m_size) - (old + idx)) * 2);
            ::operator delete(old);
        }
        m_size = newSize;
        m_cap = newCap;
    }
}

// NONMATCHING: inlined MSL helper temps (0x124 bytes instead of 0x128)
void m513::CVecS16Pod::reserve(u32 n)
{
    if (n > capacity()) {
        if (n > max_size()) {
            fprintf(&__files[2], "vector::reserve length error\n");
            abort();
        }
        s16 **pd = &m_data;
        s16 *old = *pd;
        s16 **pd2 = &m_data;
        CVecS16Pod *self = this;
        CVecS16Pod *self2 = self;
        s16 *nd = (s16 *)::operator new(n * 2);
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        s16 *tmp = nd;
        *pd2 = tmp;
        if (old) {
            s16 **pd3 = &m_data;
            s16 *dst = *pd3;
            s16 *end = old + m_size;
            s32 cnt = end - old;
            memcpy(dst, old, cnt * 2);
            ::operator delete(old);
        }
        CVecS16Pod *self3 = this;
        self3->m_cap = n;
    }
}
