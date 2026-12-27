#include "REL/m511Dll.h"
#include "game/gamemes.h"

extern "C" {
void fn_1_15C24(m511::CStopwatch *sw);
void fn_1_15D00(m511::CStopwatch *sw);
void fn_1_15DE8(m511::CStopwatch *sw);
void fn_1_15E1C(m511::CStopwatch *sw);
unsigned char fn_1_15E48(m511::CStopwatch *sw);
void fn_1_15EA0(m511::CStopwatch *sw);
void fn_1_1652C(m511::CMgStatus *status, int idx, int arg2);
void fn_1_16604(m511::CMgStatus *status, int idx, int count, int value);
void fn_1_16620(m511::CMgStatus *status, m511::CMgStatusEntry *entry);
void fn_1_166E0(m511::CMgStatus *status, m511::CMgStatusEntry *entry);
void fn_1_169DC(m511::CMgStatus *status, m511::CMgStatusEntry *entry);
void fn_1_16B10(m511::CMgStatus *status, m511::CMgStatusEntry *entry);
}

static const int s_digitFileA[5] = { 0x450031, 0x450033, 0x450035, 0x450037, 0x450039 };
static const int s_digitFileB[5] = { 0x450032, 0x450034, 0x450036, 0x450038, 0x45003A };
static const float s_winPos[4][2] = {
    { 76.0f, 218.0f },
    { 500.0f, 218.0f },
    { 76.0f, 424.0f },
    { 500.0f, 424.0f },
};

m511::CStopwatch::CStopwatch(unsigned long record, bool isRecord)
    : m_record(record)
    , m_created(0)
    , m_isRecord(isRecord)
{
    if (!m_isRecord) {
        fn_1_15C24(this);
    }
}

extern "C" void fn_1_15C24(m511::CStopwatch *sw)
{
    if (sw->m_isRecord) {
        sw->m_mgTimer = MgTimerCreate(2);
        MgTimerParamSet(sw->m_mgTimer, 0, 0x1518, sw->m_record);
        MgTimerPosSet(sw->m_mgTimer, 292.0f, 58.0f);
    } else {
        sw->m_mgTimer = MgTimerCreate(1);
        MgTimerParamSet(sw->m_mgTimer, 0, 0x4650, sw->m_record);
        MgTimerPosSet(sw->m_mgTimer, 292.0f, 70.0f);
    }
    MgTimerWinColorSet(sw->m_mgTimer, 0, 0, 0);
    MgTimerRecordDispOn(sw->m_mgTimer);
    sw->m_created = 1;
}

extern "C" void fn_1_15D00(m511::CStopwatch *sw)
{
    if (sw->m_isRecord) {
        fn_1_15C24(sw);
    }
}

extern "C" void fn_1_15DE8(m511::CStopwatch *sw)
{
    MgTimerModeOnSet(sw->m_mgTimer, 0);
}

extern "C" void fn_1_15E1C(m511::CStopwatch *sw)
{
    if (sw->m_mgTimer->stopF == 0) {
        sw->m_mgTimer->stopF = 1;
        sw->m_mgTimer->mode = 1;
    }
}

extern "C" unsigned char fn_1_15E48(m511::CStopwatch *sw)
{
    unsigned char done = 0;
    if (MgTimerDoneCheck(sw->m_mgTimer) && sw->m_created) {
        done = 1;
    }
    return done;
}

extern "C" void fn_1_15EA0(m511::CStopwatch *sw)
{
    MgTimerValueGet(sw->m_mgTimer);
}

void m511::CStopwatch::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
        case 0:
            break;
        case 1:
            fn_1_15D00(this);
            break;
        case 2:
            fn_1_15DE8(this);
            break;
        case 3:
            fn_1_15E1C(this);
            break;
        case 4:
            break;
    }
}

m511::CMgStatus::CMgStatus(bool isRecord)
    : m_active(0)
    , m_isRecord(isRecord)
    , m_show(1)
{
    ANIMDATA *animB[5];
    ANIMDATA *animA[5];
    for (int i = 0; i < 5; i++) {
        animA[i] = HuSprAnimRead(HuDataSelHeapReadNum(s_digitFileA[i], 0x10000000, HEAP_MODEL));
        animB[i] = HuSprAnimRead(HuDataSelHeapReadNum(s_digitFileB[i], 0x10000000, HEAP_MODEL));
    }
    for (int i = 0; i < 4; i++) {
        CMgStatusEntry *e = &m_entry[i];
        e->m_timerMade = 0;
        e->m_alpha = 0.0f;
        e->m_scoreWin = MgScoreWinCreate(0x78, 0x20);
        MgScoreWinColorSet(e->m_scoreWin, 0x40, 0x40, 0x40);
        MgScoreWinTPLvlSet(e->m_scoreWin, 0.8f);
        MgScoreWinDispSet(e->m_scoreWin, 0);
        s16 grp = e->m_sprGrp = HuSprGrpCreate(0xA);
        for (int j = 0; j < 5; j++) {
            HuSprGrpMemberSet(grp, j, HuSprCreate(animB[j], 0xD, 0));
            HuSprPosSet(grp, j, -44.0f + (22.0f * (float)j), 0.0f);
        }
        for (int k = 0; k < 5; k++) {
            HuSprGrpMemberSet(grp, k + 5, HuSprCreate(animA[k], 0xB, 0));
            HuSprPosSet(grp, k + 5, -44.0f + (22.0f * (float)k), 0.0f);
        }
        for (int n = 0; n < 0xA; n++) {
            HuSprAttrSet(grp, n, 1);
            HuSprAttrSet(grp, n, 4);
        }
    }
}

extern "C" void fn_1_1652C(m511::CMgStatus *status, int idx, int arg2)
{
    m511::CMgStatusEntry *e = &status->m_entry[idx];
    e->m_playerNo = idx;
    e->m_unk4 = arg2;
    e->m_count = 0;
    e->m_x = s_winPos[idx][0];
    e->m_y = s_winPos[idx][1];
    HuSprGrpPosSet(e->m_sprGrp, e->m_x, e->m_y);
    MgScoreWinPosSet(e->m_scoreWin, e->m_x, e->m_y);
    for (int i = 0; i < 5; i++) {
        e->m_anim[i] = 0x12;
    }
}

extern "C" void fn_1_16604(m511::CMgStatus *status, int idx, int count, int value)
{
    status->m_entry[idx].m_count = count;
    status->m_entry[idx].m_value = value;
}

extern "C" void fn_1_16620(m511::CMgStatus *status, m511::CMgStatusEntry *e)
{
    for (int i = 0; i < 5; i++) {
        if (i < e->m_count) {
            if (--e->m_anim[i] < 0) {
                e->m_anim[i] = 0;
            }
        } else {
            if (++e->m_anim[i] > 18.0) {
                e->m_anim[i] = 0x12;
            }
        }
    }
}

extern "C" void fn_1_166E0(m511::CMgStatus *status, m511::CMgStatusEntry *e)
{
    float alpha;
    if (status->m_show) {
        if ((e->m_alpha += 0.1) > 1.0f) {
            e->m_alpha = 1.0f;
        }
    } else {
        if ((e->m_alpha -= 0.05) < 0.0f) {
            e->m_alpha = 0.0f;
        }
    }
    alpha = e->m_alpha;
    if (e->m_alpha > 0.0f) {
        MgScoreWinDispSet(e->m_scoreWin, 1);
        MgScoreWinTPLvlSet(e->m_scoreWin, 0.8 * e->m_alpha);
        for (int i = 0; i < 5; i++) {
            HuSprAttrReset(e->m_sprGrp, i, 4);
            HuSprTPLvlSet(e->m_sprGrp, i, e->m_alpha);
        }
    } else {
        MgScoreWinDispSet(e->m_scoreWin, 0);
        for (int i = 0; i < 5; i++) {
            HuSprAttrSet(e->m_sprGrp, i, 4);
        }
    }
    for (int i = 0; i < 5; i++) {
        if (e->m_anim[i] < 18.0) {
            HuSprAttrReset(e->m_sprGrp, i + 5, 4);
            float scale = (float)((double)e->m_anim[i] + 18.0) / 18.0;
            HuSprScaleSet(e->m_sprGrp, i + 5, scale, scale);
            float tp = (float)(18.0 - e->m_anim[i]) / 18.0;
            HuSprTPLvlSet(e->m_sprGrp, i + 5, tp * e->m_alpha);
        } else {
            HuSprAttrSet(e->m_sprGrp, i + 5, 4);
        }
    }
}

extern "C" void fn_1_169DC(m511::CMgStatus *status, m511::CMgStatusEntry *e)
{
    if (!e->m_timerMade) {
        e->m_timer = MgTimerCreate(2);
        MgTimerParamSet(e->m_timer, e->m_value, e->m_value, e->m_value);
        MgTimerModeOnSet(e->m_timer, 2);
        MgTimerRecordDispOn(e->m_timer);
        if (e->m_timer->stopF == 0) {
            e->m_timer->stopF = 1;
            e->m_timer->mode = 1;
        }
        float px = 10.0f + s_winPos[e->m_playerNo][0];
        float py = 8.0f + s_winPos[e->m_playerNo][1];
        MgTimerPosSet(e->m_timer, px, py);
        MgScoreWinDispSet(e->m_timer->winGrpId, 0);
        e->m_timer->winDispF = 0;
        e->m_timerMade = 1;
    }
}

extern "C" void fn_1_16B10(m511::CMgStatus *status, m511::CMgStatusEntry *e)
{
    for (int i = 0; i < 0xA; i++) {
        HuSprAttrSet(e->m_sprGrp, i, 1);
        HuSprAttrSet(e->m_sprGrp, i, 4);
    }
}

void m511::CMgStatus::on_update()
{
    if (m_active) {
        for (int i = 0; i < 4; i++) {
            CMgStatusEntry *e = &m_entry[i];
            fn_1_16620(this, e);
            if (m_isRecord && e->m_count > 5) {
                fn_1_169DC(this, e);
                fn_1_16B10(this, e);
            } else {
                fn_1_166E0(this, e);
            }
        }
    }
}

void m511::CMgStatus::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
        case 0:
        case 1:
            break;
        case 2:
            m_active = 1;
            break;
        case 3:
            if (!m_isRecord) {
                m_show = 0;
            }
            break;
        case 4:
            break;
    }
}
