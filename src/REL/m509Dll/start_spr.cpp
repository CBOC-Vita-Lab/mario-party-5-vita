#include "REL/m509Dll.h"

static s32 lbl_1_data_3308[4] = { 0x430006, 0x430007, 0x430008, 0x430009 };
static s32 lbl_1_data_3318[15] = {
    0x43000A, 0x43000B, 0x43000C, 0x43000D, 0x43000E, 0x43000F, 0x430010, 0x430011,
    0x430012, 0x430013, 0x430014, 0x430015, 0x430016, 0x430014, 0x430014,
};

static const float lbl_1_rodata_230[4][2] = {
    { 118.0f, 126.0f },
    { 460.0f, 126.0f },
    { 118.0f, 384.0f },
    { 460.0f, 384.0f },
};

m509::CStartSpr::CStartSpr(int *charNo)
{
    ANIMDATA *anim1[4];
    ANIMDATA *anim2[4];
    m_fadeOut = false;
    m_frame = 0;
    m_alpha = 0.0f;
    for (int i = 0; i < 4; i++) {
        anim1[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_3308[i], 0x10000000, HEAP_MODEL));
        anim2[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_3318[charNo[i]], 0x10000000, HEAP_MODEL));
    }
    for (int i = 0; i < 4; i++) {
        Entry *e = &m_entry[i];
        e->m_x = lbl_1_rodata_230[i][0];
        e->m_y = lbl_1_rodata_230[i][1];
        int j;
        s16 grp = HuSprGrpCreate(2);
        e->m_grp = grp;
        HuSprGrpMemberSet(grp, 0, HuSprCreate(anim2[i], 200, 0));
        HuSprGrpMemberSet(grp, 1, HuSprCreate(anim1[i], 100, 0));
        HuSprGrpPosSet(e->m_grp, e->m_x, e->m_y);
        for (j = 0; j < 2; j++) {
            HuSprAttrSet(grp, j, 1);
            HuSprAttrSet(grp, j, 4);
        }
    }
}

m509::CStartSpr::~CStartSpr()
{
    for (int i = 0; i < 4; i++) {
        Entry *e = &m_entry[i];
        HuSprGrpKill(e->m_grp);
    }
}

void m509::CStartSpr::on_update()
{
    m_frame++;
    if ((float)m_frame < 60.0f) {
        return;
    }
    if (!m_fadeOut) {
        m_alpha += 0.033333335f;
        if (m_alpha > 1.0) {
            m_alpha = 1.0f;
        }
    } else {
        m_alpha -= 0.033333335f;
        if (m_alpha < 0.0f) {
            delete this;
            return;
        }
    }
    for (int i = 0; i < 4; i++) {
        Entry *e = &m_entry[i];
        for (int j = 0; j < 2; j++) {
            HuSprTPLvlSet(e->m_grp, j, m_alpha);
            HuSprAttrReset(e->m_grp, j, 4);
        }
    }
}

void m509::CStartSpr::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
        case 1:
            m_fadeOut = true;
            break;
        case 2:
            m_fadeOut = true;
        case 0:
        case 3:
        case 4:
            break;
    }
}

MG_SPEC m509::CStartSpr *CSingleton<m509::CStartSpr>::ms_pointer MG_SPEC_INIT;
