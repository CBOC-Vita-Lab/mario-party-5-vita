#include "REL/m512Dll.h"
#include "game/data.h"
// TODO(shared header): include/game/sprite.h lacks extern "C" guards
extern "C" {
#include "game/sprite.h"
}
#include "game/gamemes.h"

extern "C" {
void fn_1_D3E8(m512::CStopwatch *sw);
void fn_1_D4C4(m512::CStopwatch *sw);
void fn_1_D5AC(m512::CStopwatch *sw);
void fn_1_D5E0(m512::CStopwatch *sw);
bool fn_1_D60C(m512::CStopwatch *sw);
int fn_1_D664(m512::CStopwatch *sw);
void fn_1_DC94(m512::CMgStatus *status, int idx, int charNo);
void fn_1_DDDC(m512::CMgStatus *status, int idx, int count, u32 param);
void fn_1_DDF8(m512::CMgStatus *status, m512::CMgStatusEntry *entry);
void fn_1_DEB8(m512::CMgStatus *status, m512::CMgStatusEntry *entry);
void fn_1_E098(m512::CMgStatus *status, m512::CMgStatusEntry *entry);
void fn_1_E1CC(m512::CMgStatus *status, m512::CMgStatusEntry *entry);
}

static u32 lbl_1_data_484[15] = {
    0x960020, 0x960021, 0x960022, 0x960023, 0x960024,
    0x960026, 0x960027, 0x960028, 0x960029, 0x96002A,
    0x96002B, 0x96002C, 0x96002D, 0x96002A, 0x96002A
};

static const float lbl_1_rodata_3B0[4][2] = {
    { 76.0f, 54.0f },
    { 500.0f, 54.0f },
    { 76.0f, 424.0f },
    { 500.0f, 424.0f }
};

// NONMATCHING: only the CGameObject vtable reloc (section symbol vs named symbol) differs; same value
m512::CStopwatch::CStopwatch(unsigned long record, bool timeAttack)
{
    m_record = record;
    m_created = 0;
    m_timeAttack = timeAttack;
    if (m_timeAttack == 0) {
        fn_1_D3E8(this);
    }
}

m512::CStopwatch::~CStopwatch()
{
    if (m_created) {
        MgTimerKill(m_timer);
    }
}

extern "C" void fn_1_D3E8(m512::CStopwatch *sw)
{
    if (sw->m_timeAttack) {
        sw->m_timer = MgTimerCreate(2);
        MgTimerParamSet(sw->m_timer, 0, 0x1518, sw->m_record);
        MgTimerPosSet(sw->m_timer, 292.0f, 432.0f);
    } else {
        sw->m_timer = MgTimerCreate(1);
        MgTimerParamSet(sw->m_timer, 0, 0x4650, sw->m_record);
        MgTimerPosSet(sw->m_timer, 292.0f, 424.0f);
    }
    MgTimerWinColorSet(sw->m_timer, 0, 0, 0);
    MgTimerRecordDispOn(sw->m_timer);
    sw->m_created = 1;
}

extern "C" void fn_1_D4C4(m512::CStopwatch *sw)
{
    if (sw->m_timeAttack) {
        fn_1_D3E8(sw);
    }
}

extern "C" void fn_1_D5AC(m512::CStopwatch *sw)
{
    MgTimerModeOnSet(sw->m_timer, 0);
}

extern "C" void fn_1_D5E0(m512::CStopwatch *sw)
{
    if (sw->m_timer->stopF == 0) {
        sw->m_timer->stopF = 1;
        sw->m_timer->mode = 1;
    }
}

extern "C" bool fn_1_D60C(m512::CStopwatch *sw)
{
    bool done = false;
    if (MgTimerDoneCheck(sw->m_timer) && sw->m_created) {
        done = true;
    }
    return done;
}

extern "C" int fn_1_D664(m512::CStopwatch *sw)
{
    return MgTimerValueGet(sw->m_timer);
}

void m512::CStopwatch::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 1:
        fn_1_D4C4(this);
        break;
    case 0:
    case 4:
        break;
    case 2:
        fn_1_D5AC(this);
        break;
    case 3:
        fn_1_D5E0(this);
        break;
    }
}

// NONMATCHING: only the CGameObject vtable reloc (section symbol vs named symbol) differs; same value
m512::CMgStatus::CMgStatus(bool timeAttack)
{
    m_enabled = 0;
    m_timeAttack = timeAttack;
    ANIMDATA *animA = HuSprAnimRead(HuDataSelHeapReadNum(0x460013, 0x10000000, HEAP_MODEL));
    ANIMDATA *animB = HuSprAnimRead(HuDataSelHeapReadNum(0x460014, 0x10000000, HEAP_MODEL));
    for (int i = 0; i < 4; i++) {
        CMgStatusEntry *entry = &m_entry[i];
        entry->m_timerOn = 0;
        entry->m_scoreWin = MgScoreWinCreate(0x78, 0x20);
        MgScoreWinColorSet(entry->m_scoreWin, 0x40, 0x40, 0x40);
        MgScoreWinTPLvlSet(entry->m_scoreWin, 0.8f);
        MgScoreWinDispSet(entry->m_scoreWin, 0);
        HUSPRGRPID grp;
        entry->m_sprGrp = grp = HuSprGrpCreate(0xB);
        for (int j = 0; j < 5; j++) {
            HuSprGrpMemberSet(grp, j + 1, HuSprCreate(animA, 0xD, 0));
            HuSprPosSet(grp, j + 1, -22.0f + 17.0f * (float)j, 0.0f);
        }
        for (int k = 0; k < 5; k++) {
            HuSprGrpMemberSet(grp, k + 6, HuSprCreate(animB, 0xB, 0));
            HuSprPosSet(grp, k + 6, -22.0f + 17.0f * (float)k, 0.0f);
        }
        for (int n = 0; n < 0xB; n++) {
            HuSprAttrSet(grp, n, 1);
            HuSprAttrSet(grp, n, 4);
        }
    }
}

m512::CMgStatus::~CMgStatus()
{
    for (int i = 0; i < 4; i++) {
        CMgStatusEntry *entry = &m_entry[i];
        if (entry->m_timerOn) {
            MgTimerKill(entry->m_timer);
        }
        HuSprGrpKill(entry->m_sprGrp);
    }
}

extern "C" void fn_1_DC94(m512::CMgStatus *status, int idx, int charNo)
{
    m512::CMgStatusEntry *entry = &status->m_entry[idx];
    entry->m_player = idx;
    entry->m_charNo = charNo;
    entry->m_count = 0;
    entry->m_x = lbl_1_rodata_3B0[idx][0];
    entry->m_y = lbl_1_rodata_3B0[idx][1];
    MgScoreWinPosSet(entry->m_scoreWin, entry->m_x, entry->m_y);
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_484[charNo], 0x10000000, HEAP_MODEL));
    HuSprGrpMemberSet(entry->m_sprGrp, 0, HuSprCreate(anim, 0xC, 0));
    HuSprPosSet(entry->m_sprGrp, 0, -42.0f, 0.0f);
    HuSprAttrSet(entry->m_sprGrp, 0, 4);
    HuSprGrpPosSet(entry->m_sprGrp, entry->m_x, entry->m_y);
    for (int i = 0; i < 5; i++) {
        entry->m_anim[i] = 0x12;
    }
}

extern "C" void fn_1_DDDC(m512::CMgStatus *status, int idx, int count, u32 param)
{
    status->m_entry[idx].m_count = count;
    status->m_entry[idx].m_param = param;
}

extern "C" void fn_1_DDF8(m512::CMgStatus *status, m512::CMgStatusEntry *entry)
{
    for (int i = 0; i < 5; i++) {
        if (i < entry->m_count) {
            if (--entry->m_anim[i] < 0) {
                entry->m_anim[i] = 0;
            }
        } else {
            if ((double)++entry->m_anim[i] > 18.0) {
                entry->m_anim[i] = 0x12;
            }
        }
    }
}

extern "C" void fn_1_DEB8(m512::CMgStatus *status, m512::CMgStatusEntry *entry)
{
    int j;
    MgScoreWinDispSet(entry->m_scoreWin, 1);
    for (j = 0; j < 6; j++) {
        HuSprAttrReset(entry->m_sprGrp, j, 4);
    }
    for (j = 0; j < 5; j++) {
        if ((double)entry->m_anim[j] < 18.0) {
            HuSprAttrReset(entry->m_sprGrp, j + 6, 4);
            float scale = (float)((float)((double)entry->m_anim[j] + 18.0) / 18.0);
            HuSprScaleSet(entry->m_sprGrp, j + 6, scale, scale);
            float tp = (float)((float)(18.0 - (double)entry->m_anim[j]) / 18.0);
            HuSprTPLvlSet(entry->m_sprGrp, j + 6, tp);
        } else {
            HuSprAttrSet(entry->m_sprGrp, j + 6, 4);
        }
    }
}

extern "C" void fn_1_E098(m512::CMgStatus *status, m512::CMgStatusEntry *entry)
{
    if (entry->m_timerOn == 0) {
        entry->m_timer = MgTimerCreate(2);
        MgTimerParamSet(entry->m_timer, entry->m_param, entry->m_param, entry->m_param);
        MgTimerModeOnSet(entry->m_timer, 2);
        MgTimerRecordDispOn(entry->m_timer);
        if (entry->m_timer->stopF == 0) {
            entry->m_timer->stopF = 1;
            entry->m_timer->mode = 1;
        }
        float px = 20.0f + lbl_1_rodata_3B0[entry->m_player][0];
        float py = 8.0f + lbl_1_rodata_3B0[entry->m_player][1];
        MgTimerPosSet(entry->m_timer, px, py);
        MgScoreWinDispSet(entry->m_timer->winGrpId, 0);
        entry->m_timer->winDispF = 0;
        entry->m_timerOn = 1;
    }
}

extern "C" void fn_1_E1CC(m512::CMgStatus *status, m512::CMgStatusEntry *entry)
{
    MgScoreWinDispSet(entry->m_scoreWin, 1);
    for (int i = 1; i < 0xB; i++) {
        HuSprAttrSet(entry->m_sprGrp, i, 1);
        HuSprAttrSet(entry->m_sprGrp, i, 4);
    }
}

void m512::CMgStatus::on_update()
{
    if (m_enabled) {
        for (int i = 0; i < 4; i++) {
            CMgStatusEntry *entry = &m_entry[i];
            fn_1_DDF8(this, entry);
            if (m_timeAttack && entry->m_count >= 5) {
                fn_1_E098(this, entry);
                fn_1_E1CC(this, entry);
            } else {
                fn_1_DEB8(this, entry);
            }
        }
    }
}

void m512::CMgStatus::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 2:
        m_enabled = 1;
        break;
    case 0:
    case 1:
    case 3:
    case 4:
        break;
    }
}
