#include "REL/m536Dll.h"
#include "game/audio.h"

// CPlayer::HitCheck(int owner, HuVecF *pos) is fn_1_B4B0 in the player unit
// (declared in REL/m536/player.h)

CLinkList<m536::CKillerBill> m536::CKillerBill::s_list;

// VARS OK (fn_1_E24C ctor; fn_1_E3A0 CSingleton dtor; fn_1_E42C dtor): only vtable / ms_pointer / s_objectList symbol names.
m536::CKiller::CKiller()
    : m_model(0x5E000A)
{
    HU3DMODELID mdl = m_model;
    Hu3DModelAttrSet(mdl, 1);
    int i;
    for(i=0; i<4; i++) {
        Slot *slot = &m_slot[i];
        slot->m_active = 0;
        slot->m_timer = 0;
    }
    for(i=0; i<8; i++) {
        new CKillerBill(&m_model, i);
    }
}

m536::CKiller::~CKiller()
{
    Close();
}

void m536::CKiller::on_update()
{
    CKillerBill::UpdateAll();
    for(int i=0; i<4; i++) {
        Slot *slot = &m_slot[i];
        if(slot->m_active) {
            if(++slot->m_timer > 60.0f) {
                slot->m_active = 0;
            }
        }
    }
}

bool m536::CKiller::Fire(int slot, HuVecF *pos, float rotY)
{
    Slot *s = &m_slot[slot];
    if(s->m_active == 1) {
        return false;
    }
    if(CKillerBill::Spawn(slot, pos, rotY)) {
        s->m_active = 1;
        s->m_timer = 0;
        return true;
    }
    return false;
}

void m536::CKiller::set_phase(int phase)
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

m536::CKillerBill::CKillerBill(CModel *model, int index)
    : m_model(*model)
{
    s_list.InsertBack(this);
    m_active = 0;
    m_index = index;
    HU3DMODELID mdl = m_model;
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 1);
    BillProc proc = &proc_hide;
    m_proc = proc;
}

bool m536::CKillerBill::HitCheck(int owner, HuVecF *pos)
{
    CKillerBill *bill;
    CKillerBill *end;
    int unused;
    for(bill = s_list.Begin(), end = s_list.End(), unused = 0; bill != end; bill = bill->next()) {
        if(bill->m_owner != owner && bill->m_active == 1) {
            double dx = bill->m_pos.x - pos->x;
            double dz = bill->m_pos.z - pos->z;
            if(dx * dx + dz * dz < 2500.0) {
                bill->setProc(&proc_explode);
                return true;
            }
        }
    }
    return false;
}

void m536::CKiller::Close()
{
    while(!CKillerBill::s_list.IsEmpty()) {
        delete CKillerBill::s_list.Last();
    }
}

void m536::CKillerBill::UpdateAll()
{
    ExecList((CLinkNodeBase *)&s_list, Update);
    CKillerBill *first = s_list.Begin();
    if(first != s_list.End()) {
        first->removeLink();
        s_list.InsertBack(first);
    }
}

// VARS OK (fn_1_EA2C): the static `offset` Vec / `offsetInit` flag and the three Vec constants are at other .data/.bss
// offsets than in the original object (data order); values identical.
void m536::CKillerBill::Start(int owner, HuVecF *pos, float rotY)
{
    Mtx mtx;
    m_active = 1;
    m_owner = owner;
    m_count = 0;
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    m_rotY = rotY;
    BillProc proc = &proc_fly;
    m_proc = proc;
    static HuVecF offset = { 0.0f, 0.0f, 0.0f };
    static s8 offsetInit;
    if(!offsetInit) {
        offset.z = 25.0f;
        offsetInit = 1;
    }
    PSMTXRotRad(mtx, 'y', 0.017453292f * rotY);
    PSMTXMultVec(mtx, (Vec *)&offset, (Vec *)&m_vel);
    double y = m_rotY;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = y;
    rot.z = 0.0f;
    HU3DMODELID mdl = m_model;
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
    Hu3DModelPosSet(mdl, m_pos.x, m_pos.y, m_pos.z);
    s16 se;
    if(pos->x > 0.0f) {
        se = 0x7D3;
    } else {
        se = 0x7D2;
    }
    HU3DMODELID seId = se;
    HuAudFXPlay(seId);
    new CKillerEffRing(&m_pos, rotY);
}

// VARS OK (fn_1_EC28): static `offset`/`offsetInit` and Vec constants differ only by .data/.bss offset (data order).
bool m536::CKillerBill::Spawn(int owner, HuVecF *pos, float rotY)
{
    CKillerBill *bill;
    CKillerBill *end;
    for(bill = s_list.Begin(), end = s_list.End(); bill != end; bill = bill->next()) {
        if(bill->m_active == 0) {
            bill->Start(owner, pos, rotY);
            return true;
        }
    }
    return false;
}

void m536::CKillerBill::Update(CKillerBill *bill)
{
    (bill->*(bill->m_proc))();
    double y = bill->m_rotY;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = y;
    rot.z = 0.0f;
    HU3DMODELID mdl = bill->m_model;
    Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
    Hu3DModelScaleSet(mdl, 0.7f, 0.7f, 0.7f);
    Hu3DModelPosSet(mdl, bill->m_pos.x, bill->m_pos.y, bill->m_pos.z);
}

// VARS OK (fn_1_EF4C): the Vec/float constant table is at other .data offsets than in the original (data order); values identical.
void m536::CKillerBill::proc_fly()
{
    static const HuVecF lbl_1_rodata_2C8[4] = {
        { 860.0f, 0.0f, -860.0f },
        { -860.0f, 0.0f, -860.0f },
        { 860.0f, 0.0f, 860.0f },
        { -860.0f, 0.0f, 860.0f },
    };
    HuVecF prev;
    if(m_count > 120.0f) {
        BillProc proc = &proc_hide;
        m_proc = proc;
    }
    m_pos.x += m_vel.x;
    m_pos.y += m_vel.y;
    m_pos.z += m_vel.z;
    float x = m_pos.x;
    if(((x < 0.0f) ? -x : x) > 1200.0) {
        BillProc proc = &proc_hide;
        m_proc = proc;
    }
    float z = m_pos.z;
    if(((z < 0.0f) ? -z : z) > 1200.0) {
        BillProc proc = &proc_hide;
        m_proc = proc;
    }
    m_count++;
    prev.x = m_pos.x - 5.0f * m_vel.x;
    prev.y = m_pos.y - 5.0f * m_vel.y;
    prev.z = m_pos.z - 5.0f * m_vel.z;
    if(CPlayer::HitCheck(m_owner, &m_pos) || HitCheck(m_owner, &m_pos)) {
        BillProc proc = &proc_explode;
        m_proc = proc;
    }
    int i;
    for(i=0; i<4; i++) {
        float dx = m_pos.x - lbl_1_rodata_2C8[i].x;
        float dz = m_pos.z - lbl_1_rodata_2C8[i].z;
        if(dx * dx + dz * dz < 75625.0) {
            BillProc proc = &proc_explode;
            m_proc = proc;
            break;
        }
    }
}

// VARS OK (fn_1_F3CC): static Vec constant at another .data offset (data order); values identical.
void m536::CKillerBill::proc_explode()
{
    new CKillerEffBurst(&m_pos);
    m_active = 0;
    s16 se;
    if(m_pos.x > 0.0f) {
        se = 0x7D3;
    } else {
        se = 0x7D2;
    }
    HU3DMODELID seId = se;
    HuAudFXPlay(seId);
    HU3DMODELID mdl = m_model;
    Hu3DModelAttrSet(mdl, 1);
    BillProc proc = &proc_hide;
    m_proc = proc;
}

void m536::CKillerBill::proc_hide()
{
    HU3DMODELID mdl = m_model;
    Hu3DModelAttrSet(mdl, 1);
    m_active = 0;
}

void m536::CKillerBill::ExecList(CLinkNodeBase *list, void (*func)(CKillerBill *))
{
    CKillerBill *end = (CKillerBill *)list;
    CKillerBill *begin = (CKillerBill *)list->getNextNode();
    ExecList(begin, end, func);
}

void m536::CKillerBill::ExecList(CKillerBill *begin, CKillerBill *end, void (*func)(CKillerBill *))
{
    while(begin != end) {
        func(begin);
        begin = begin->next();
    }
}
