#include "game/hu3d.h"
#include "game/gamemes.h"
#include "game/gamework.h"
extern "C" {
#include "game/esprite.h"
}
#include "REL/m513Dll.h"

static u32 lbl_1_data_95C[15] = {
    0x960020, 0x960021, 0x960022, 0x960023, 0x960024,
    0x960026, 0x960027, 0x960028, 0x960029, 0x96002A,
    0x96002B, 0x96002C, 0x96002D, 0x96002A, 0x96002A,
};

m513::CScore::CScore(u32 time, bool multi)
{
    m_time = time;
    m_ready = 0;
    m_multi = multi;
    if (!m_multi) {
        init();
    }
}

m513::CScore::~CScore()
{
    if (m_ready) {
        if (m_multi) {
            for (int i = 0; i < 4; i++) {
                MgTimerKill(m_timers[i]);
                espKill(m_esp[i]);
            }
        } else {
            MgTimerKill(m_timer);
        }
    }
}

void m513::CScore::init()
{
    int pos[4][2] = { { 0x4A, 0x36 }, { 0x1F4, 0x36 }, { 0x4A, 0x1A8 }, { 0x1F4, 0x1A8 } };
    if (m_multi) {
        for (int i = 0; i < 4; i++) {
            s16 win = MgScoreWinCreate(0x78, 0x20);
            MgScoreWinPosSet(win, pos[i][0], pos[i][1]);
            MgScoreWinDispSet(win, 1);
            m_scoreWin[i] = win;
            m_timers[i] = MgTimerCreate(2);
            MgTimerParamSet(m_timers[i], 0, 0xE10, m_time);
            MgTimerPosSet(m_timers[i], 24.0f + pos[i][0], 8.0f + pos[i][1]);
            MgTimerWinColorSet(m_timers[i], 0, 0, 0);
            MgTimerRecordDispOn(m_timers[i]);
            MgScoreWinDispSet(m_timers[i]->winGrpId, 0);
            m_timers[i]->winDispF = 0;
            setupEsp(i, GwPlayerConf[i].charNo, (int)(pos[i][0] - 42.0f), pos[i][1]);
        }
    } else {
        m_timer = MgTimerCreate(1);
        MgTimerParamSet(m_timer, 0, 0x4650, m_time);
        MgTimerPosSet(m_timer, 292.0f, 70.0f);
        MgTimerWinColorSet(m_timer, 0, 0, 0);
        MgTimerRecordDispOn(m_timer);
    }
    m_ready = 1;
}

void m513::CScore::initOnce()
{
    if (!m_ready) {
        int pos[4][2] = { { 0x4A, 0x36 }, { 0x1F4, 0x36 }, { 0x4A, 0x1A8 }, { 0x1F4, 0x1A8 } };
        if (m_multi) {
            for (int i = 0; i < 4; i++) {
                s16 win = MgScoreWinCreate(0x78, 0x20);
                MgScoreWinPosSet(win, pos[i][0], pos[i][1]);
                MgScoreWinDispSet(win, 1);
                m_scoreWin[i] = win;
                m_timers[i] = MgTimerCreate(2);
                MgTimerParamSet(m_timers[i], 0, 0xE10, m_time);
                MgTimerPosSet(m_timers[i], 24.0f + pos[i][0], 8.0f + pos[i][1]);
                MgTimerWinColorSet(m_timers[i], 0, 0, 0);
                MgTimerRecordDispOn(m_timers[i]);
                MgScoreWinDispSet(m_timers[i]->winGrpId, 0);
                m_timers[i]->winDispF = 0;
                setupEsp(i, GwPlayerConf[i].charNo, (int)(pos[i][0] - 42.0f), pos[i][1]);
            }
        } else {
            m_timer = MgTimerCreate(1);
            MgTimerParamSet(m_timer, 0, 0x4650, m_time);
            MgTimerPosSet(m_timer, 292.0f, 70.0f);
            MgTimerWinColorSet(m_timer, 0, 0, 0);
            MgTimerRecordDispOn(m_timer);
        }
        m_ready = 1;
    }
}

void m513::CScore::setupEsp(int i, int charNo, int x, int y)
{
    m_esp[i] = espEntry(lbl_1_data_95C[charNo], 0, 0);
    espBankSet(m_esp[i], 0);
    espPosSet(m_esp[i], x, y);
    espDispOn(m_esp[i]);
}

void m513::CScore::startTimers()
{
    if (m_multi) {
        for (int i = 0; i < 4; i++) {
            MgTimerModeOnSet(m_timers[i], 2);
        }
        return;
    }
    MgTimerModeOnSet(m_timer, 0);
}

void m513::CScore::stopTimers()
{
    if (m_multi) {
        for (int i = 0; i < 4; i++) {
            MgTimerModeOffSet(m_timers[i]);
        }
        return;
    }
    MgTimerModeOffSet(m_timer);
}

void m513::CScore::stopTimer(int i)
{
    if (m_multi) {
        MgTimerModeOffSet(m_timers[i]);
        m_timers[i]->flashFlag = 1;
    }
}

void m513::CScore::startCount()
{
    if (m_multi) {
        for (int i = 0; i < 4; i++) {
            if (m_timers[i]->stopF == 0) {
                m_timers[i]->stopF = 1;
                m_timers[i]->mode = 1;
            }
        }
        return;
    }
    if (m_timer->stopF == 0) {
        m_timer->stopF = 1;
        m_timer->mode = 1;
    }
}

u8 m513::CScore::isDone()
{
    if (m_multi) {
        for (int i = 0; i < 4; i++) {
            if (MgTimerDoneCheck(m_timers[i]) && m_ready) {
                return 1;
            }
        }
    } else {
        u8 done = 0;
        if (MgTimerDoneCheck(m_timer) && m_ready) {
            done = 1;
        }
        return done;
    }
    return 0;
}

int m513::CScore::getValue(int i)
{
    int value = 0;
    if (m_multi) {
        value = MgTimerValueGet(m_timers[i]);
    } else {
        value = MgTimerValueGet(m_timer);
    }
    return value;
}

void m513::CScore::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 1:
        initOnce();
        break;
    case 4:
    case 0:
        break;
    case 2:
        startTimers();
        break;
    case 3:
        stopTimers();
        break;
    }
}
