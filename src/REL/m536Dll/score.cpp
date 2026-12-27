#include "REL/m536Dll.h"

// VARS OK (fn_1_D6FC ctor; fn_1_DA34 CSingleton dtor; fn_1_E180 dtor): only vtable / ms_pointer / s_objectList symbol names.
m536::CScore::CScore()
{
    m_active = false;
    ANIMDATA *anim0 = HuSprAnimRead(HuDataSelHeapReadNum(0x5E000B, 0x10000000, HEAP_MODEL));
    ANIMDATA *anim1 = HuSprAnimRead(HuDataSelHeapReadNum(0x5E000C, 0x10000000, HEAP_MODEL));
    ANIMDATA *anim2 = HuSprAnimRead(HuDataSelHeapReadNum(0x5E000D, 0x10000000, HEAP_MODEL));
    for(int i=0; i<4; i++) {
        Entry *entry = &m_entry[i];
        HUSPRGRPID grp = HuSprGrpCreate(8);
        entry->m_grp = grp;
        HuSprGrpMemberSet(grp, 0, HuSprCreate(anim0, 400, 0));
        HuSprGrpMemberSet(grp, 2, HuSprCreate(anim1, 300, 0));
        HuSprGrpMemberSet(grp, 3, HuSprCreate(anim1, 300, 0));
        HuSprGrpMemberSet(grp, 4, HuSprCreate(anim1, 300, 0));
        HuSprPosSet(grp, 2, -8, 0);
        HuSprPosSet(grp, 3, 14, 0);
        HuSprPosSet(grp, 4, 36, 0);
        HuSprGrpMemberSet(grp, 5, HuSprCreate(anim2, 100, 0));
        HuSprGrpMemberSet(grp, 6, HuSprCreate(anim2, 100, 0));
        HuSprGrpMemberSet(grp, 7, HuSprCreate(anim2, 100, 0));
        HuSprPosSet(grp, 5, -8, 0);
        HuSprPosSet(grp, 6, 14, 0);
        HuSprPosSet(grp, 7, 36, 0);
        for(int j=0; j<8; j++) {
            HuSprAttrSet(grp, j, HUSPR_ATTR_NOANIM);
            HuSprAttrSet(grp, j, HUSPR_ATTR_DISPOFF);
        }
    }
}

void m536::CScore::setScore(int no, int score)
{
    static const float posTbl[4][2] = {
        { 70, 54 },
        { 508, 54 },
        { 70, 424 },
        { 508, 424 },
    };
    static int sprNumTbl[15] = {
        0x960020, 0x960021, 0x960022, 0x960023, 0x960024, 0x960026, 0x960027, 0x960028,
        0x960029, 0x96002A, 0x96002B, 0x96002C, 0x96002D, 0x96002A, 0x96002A
    };
    Entry *entry = &m_entry[no];
    entry->m_score = score;
    entry->m_digits = 0;
    entry->m_x = posTbl[no][0];
    entry->m_y = posTbl[no][1];
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(sprNumTbl[score], 0x10000000, HEAP_MODEL));
    HuSprGrpMemberSet(entry->m_grp, 1, HuSprCreate(anim, 300, 0));
    HuSprPosSet(entry->m_grp, 1, -36, 0);
    HuSprAttrSet(entry->m_grp, 1, HUSPR_ATTR_DISPOFF);
    HuSprGrpPosSet(entry->m_grp, entry->m_x, entry->m_y);
    for(int i=0; i<3; i++) {
        entry->m_timer[i] = 18;
    }
}

void m536::CScore::setDigits(int no, int digits)
{
    m_entry[no].m_digits = digits;
}

void m536::CScore::updateTimer(Entry *entry)
{
    for(int i=0; i<3; i++) {
        if(i < entry->m_digits) {
            if(--entry->m_timer[i] < 0) {
                entry->m_timer[i] = 0;
            }
        } else {
            if((double)(++entry->m_timer[i]) > 18.0) {
                entry->m_timer[i] = 18;
            }
        }
    }
}

void m536::CScore::updateSprite(Entry *entry)
{
    int i;
    for(i=0; i<5; i++) {
        HuSprAttrReset(entry->m_grp, i, HUSPR_ATTR_DISPOFF);
    }
    // ORIGINAL BUG: the loop runs 4 times but m_timer has 3 entries (m_timer[3] aliases m_x) and
    // sprite member 8 does not exist in the 8-member group
#ifdef TARGET_PC
    for(i=0; i<3; i++) {
#else
    for(i=0; i<=3; i++) {
#endif
        if((double)entry->m_timer[i] < 18.0) {
            HuSprAttrReset(entry->m_grp, i+5, HUSPR_ATTR_DISPOFF);
            float scale = (float)((double)entry->m_timer[i]+18.0)/18.0;
            HuSprScaleSet(entry->m_grp, i+5, scale, scale);
            float tp = (float)(18.0-entry->m_timer[i])/18.0;
            HuSprTPLvlSet(entry->m_grp, i+5, tp);
        } else {
            HuSprAttrSet(entry->m_grp, i+5, HUSPR_ATTR_DISPOFF);
        }
    }
}

void m536::CScore::on_update()
{
    if(m_active) {
        for(int i=0; i<4; i++) {
            Entry *entry = &m_entry[i];
            updateTimer(entry);
            updateSprite(entry);
        }
    }
}

// NONMATCHING: 0x44 vs 0x3C bytes: the original drops the beq after the cmpwi of the empty cases 0 and 5 (jumps straight
// to the end). Tried: grouped/separate cases, reordered cases, default:. Logic identical (only phase 2 does anything).
void m536::CScore::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch(phase) {
        case 2:
            m_active = true;
            break;
        case 0:
        case 5:
            break;
    }
}

m536::CScore::~CScore()
{
}
