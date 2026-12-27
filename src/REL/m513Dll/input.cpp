#include <math.h>
#include "game/pad.h"
#include "game/gamework.h"
extern "C" {
#include "game/frand.h"
}
#include "REL/m513Dll.h"

static float lbl_1_data_248[4] = { 9.5f, 5.5f, 4.5f, 2.5f };

void m513::CInput::read()
{
    m_data.x = 0;
    m_data.y = 0;
    m_data.btn = 0;
    readPad(m_data);
}

m513::CInputMan::CInputMan(int index)
{
    m_index = index;
    m_pad = GwPlayerConf[index].padNo;
}

void m513::CInputMan::readPad(CInputData &data)
{
    int pad = m_pad;
    double x = (1.0f/56.0f) * HuPadStkX[pad];
    double y = (1.0f/56.0f) * HuPadStkY[pad];
    x = M_PI * x;
    x = sin(x * 0.5);
    y = sin(M_PI * y / -2.0);
    double mag = sqrt(x * x + y * y);
    if (mag > 1.0) {
        double inv = 1.0 / mag;
        x *= inv;
        y *= inv;
        mag = 1.0;
    }
    data.x = x;
    data.y = y;
    data.mag = mag;
    data.btn = HuPadBtnDown[pad];
}

m513::CInputCom::CInputCom(int index, int level)
{
    m_index = index;
    m_level = level;
    m_var = ((3.0f - level) / 3.0f) * (3.0f * ((1.0f/65536.0f) * (float)(u16)frand()));
    m_base = lbl_1_data_248[level];
    m_counter = m_base + (2.5f * ((1.0f/65536.0f) * (float)(u16)frand())) + m_var;
}

void m513::CInputCom::readPad(CInputData &data)
{
#ifndef TARGET_PC
    int old = *(int *)((char *)&data + 0x10); // ORIGINAL: dead read of m_level through the data reference
#endif
    data.btn = 0;
    s8 dummy = 0;
    if (m_counter-- < 0) {
        data.btn |= 0x100;
        m_counter = m_var + (m_base + (2.5f * ((1.0f/65536.0f) * (float)(u16)frand())));
    }
}
