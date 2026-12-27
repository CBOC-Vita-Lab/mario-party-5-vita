#include "REL/m579Dll.h"
#include "game/data.h"
// TODO(shared header): include/game/sprite.h lacks extern "C" guards
extern "C" {
#include "game/sprite.h"
}
#include "game/gamemes.h"

static u32 lbl_1_data_5EC[15] = {
    0x960020, 0x960021, 0x960022, 0x960023, 0x960024,
    0x960026, 0x960027, 0x960028, 0x960029, 0x96002A,
    0x96002B, 0x96002C, 0x96002D, 0x96002A, 0x96002A
};

static const float lbl_1_rodata_6F8[4][2] = {
    { 55.0f, 59.0f },
    { 521.0f, 59.0f },
    { 55.0f, 422.0f },
    { 521.0f, 422.0f }
};

// VARS OK: fn_1_14208 (ctor), fn_1_143D4 (dtor), fn_1_147E0 (singleton helper) differ from the target only by
// cross-unit symbol names (ms_pointer, vtable, s_objectList); structdiff shows no other difference.
m579::CScore::CScore()
{
    m_show = 0;
    for (int i = 0; i < 4; i++) {
        CScoreEntry *entry = &m_entry[i];
        entry->m_win = MgScoreWinCreate(0x50, 0x28);
        MgScoreWinColorSet(entry->m_win, 0x40, 0x40, 0x40);
        MgScoreWinTPLvlSet(entry->m_win, 0.8f);
        MgScoreWinDispSet(entry->m_win, 0);
        entry->m_sprGrp = HuSprGrpCreate(1);
        MGSCORE *score = entry->m_score = MgScoreCreate(0x960031, -1, 1);
        MgScoreMaxDigitSet(score, 2);
        MgScoreDispOff(score);
        MgScorePosSet(score, 3.0f + lbl_1_rodata_6F8[i][0], lbl_1_rodata_6F8[i][1]);
        MgScoreColorSet(score, 0xFF, 0xD8, 0x15);
        entry->m_alpha = 0.0f;
    }
}

void m579::CScore::setup(int idx, int charNo)
{
    CScoreEntry *entry = &m_entry[idx];
    entry->m_charNo = charNo;
    entry->m_value = 0;
    entry->m_x = lbl_1_rodata_6F8[idx][0];
    entry->m_y = lbl_1_rodata_6F8[idx][1];
    MgScoreWinPosSet(entry->m_win, entry->m_x, entry->m_y);
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_5EC[charNo], 0x10000000, HEAP_MODEL));
    HuSprGrpMemberSet(entry->m_sprGrp, 0, HuSprCreate(anim, 0xC, 0));
    HuSprPosSet(entry->m_sprGrp, 0, -21.0f, 0.0f);
    HuSprAttrSet(entry->m_sprGrp, 0, 4);
    HuSprGrpPosSet(entry->m_sprGrp, entry->m_x, entry->m_y);
}

void m579::CScore::setValue(int idx, int value)
{
    m_entry[idx].m_value = value;
}

void m579::CScore::showEntry(CScoreEntry *entry)
{
    if ((entry->m_alpha += 0.1) > 1.0f) {
        entry->m_alpha = 1.0f;
    }
    float alpha = entry->m_alpha;
    MgScoreWinDispSet(entry->m_win, 1);
    MgScoreWinTPLvlSet(entry->m_win, 0.8 * alpha);
    MgScoreValueSet(entry->m_score, entry->m_value);
    MgScoreDispOn(entry->m_score);
    MgScoreTPLvlSet(entry->m_score, alpha);
    HuSprAttrReset(entry->m_sprGrp, 0, 4);
    HuSprTPLvlSet(entry->m_sprGrp, 0, alpha);
}

void m579::CScore::on_update()
{
    if (m_show) {
        for (int i = 0; i < 4; i++) {
            CScoreEntry *entry = &m_entry[i];
            showEntry(entry);
        }
    }
}

void m579::CScore::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 2:
        m_show = 1;
        break;
    case 0:
    case 1:
    case 3:
    case 4:
        break;
    }
}

m579::CScore::~CScore()
{
}
