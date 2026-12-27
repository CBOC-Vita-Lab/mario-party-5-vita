#include "REL/m512Dll.h"
#include "game/audio.h"

extern "C" {
s16 fn_1_109F0(m512::CZako2 *z, int fileId);
void fn_1_10AD0(m512::CZako2 *z);
void fn_1_10B6C(m512::CZako2 *z);
void fn_1_10B9C(m512::CZako2 *z, int motion, u8 loop);
// vector<s16> helpers defined in player.cpp
s16 *fn_1_CA88(m512::CVecS16 *vec, int idx);
void fn_1_CBC0(m512::CVecS16 *vec, s16 *pos, u32 n, s16 *val);
void fn_1_CF70(m512::CVecS16 *vec, u32 n);
m512::CVecS16 *fn_1_9818(m512::CVecS16 *vec, s16 flag);
}

// the original keeps an unused static vector here (its deleting dtor is fn_1_9818)
static CTickTimer lbl_1_bss_AB8(120);
static CTickTimer lbl_1_bss_ABC(210);
static CTickTimer lbl_1_bss_AC0(210);
// NONMATCHING: fn_1_10E98 (static init of this vector) differs only in the dtor symbol (fn_1_9818 vs the named CVecS16 dtor)
// and the bss offset of the object; same code
static m512::CVecS16 lbl_1_bss_AD0;

static const HuVecF lbl_1_rodata_558 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_564 = { 0.0f, 0.0f, 0.0f };

#undef ASSERT_LINE
#define ASSERT_LINE(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "zako2.cpp", line)))

// NONMATCHING: only vtable reloc / Vec literal .data offsets differ (section-symbol artifacts); logic identical
m512::CZako2::CZako2()
    : m_proc(&CZako2::proc_idle),
    m_model(0x46000A),
    m_itemModel(0x46000B),
    m_sePlayed(0),
    m_timer(0)
{
#ifdef TARGET_PC
    // ORIGINAL BUG: m_motion is never initialised by the constructor
    m_motion = 0;
#endif
    HU3DMODELID id = m_model;
    m_motIds.clear();
    fn_1_CF70(&m_motIds, 2);
    fn_1_109F0(this, 0x460011);
    fn_1_109F0(this, 0x460010);
    ((m_motIds.size() == 2) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "zako2.cpp", 0x3A)));
    m_model.setPos(lbl_1_rodata_558);
    m_model.setRot(lbl_1_rodata_564);
    Hu3DModelHookSet((s16)m_model, "itemhook_R", (s16)m_itemModel);
    Hu3DMotionSet(id, Hu3DMotionIDGet(id));
    Hu3DModelAttrSet(id, 0x40000002);
    Hu3DModelAttrReset(id, 0x40000001);
}

m512::CZako2::~CZako2()
{
}

void m512::CZako2::proc_idle()
{
    fn_1_10B6C(this);
}

void m512::CZako2::proc_run()
{
    fn_1_10AD0(this);
}

extern "C" s16 fn_1_109F0(m512::CZako2 *z, int fileId)
{
    s16 mot = Hu3DJointMotion((s16)z->m_model, HuDataSelHeapReadNum(fileId, 0x10000000, HEAP_MODEL));
    s16 **pd = &z->m_motIds.m_data;
    s16 *end = *pd + z->m_motIds.m_size;
    fn_1_CBC0(&z->m_motIds, end, 1, &mot);
    return mot;
}

void m512::CZako2::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

extern "C" void fn_1_10AD0(m512::CZako2 *z)
{
    fn_1_10B9C(z, 1, 1);
    if (z->m_sePlayed == 0 && (float)z->m_timer > 60.0f) {
        z->m_sePlayed = 1;
        HuAudFXPlay(0x6BA);
    }
    z->m_timer++;
}

extern "C" void fn_1_10B6C(m512::CZako2 *z)
{
    fn_1_10B9C(z, 0, 0);
}

extern "C" void fn_1_10B9C(m512::CZako2 *z, int motion, u8 loop)
{
    s16 mdl = z->m_model;
    s16 *p = fn_1_CA88(&z->m_motIds, motion);
    s16 mot = *p;
    if (z->m_motion != motion) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        u32 attr;
        if (loop == 0) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(mdl, mot, 0.0f, 8.0f, attr);
        z->m_motion = motion;
        if (motion == 1) {
            s16 item = z->m_itemModel;
            Hu3DModelAttrReset(item, 0x40000002);
            Hu3DModelAttrReset(item, 0x40000001);
            Hu3DMotionTimeSet(item, 0.0f);
        }
    }
}

void m512::CZako2::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 1:
        setProc(&CZako2::proc_run);
        break;
    case 2:
        setProc(&CZako2::proc_idle);
        break;
    case 0:
    case 3:
    case 4:
        break;
    }
}
