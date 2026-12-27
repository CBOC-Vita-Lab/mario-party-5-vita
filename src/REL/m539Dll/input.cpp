#include "game/pad.h"
#include "game/gamework.h"
#include "REL/m539Dll.h"

void m539::CInput::read()
{
    m_data.m_pressed = 0;
    readPad(m_data);
}

m539::CInputMan::CInputMan(int index)
{
    m_index = index;
    m_pad = GwPlayerConf[index].padNo;
}

void m539::CInputMan::readPad(CInputData &data)
{
    int pad = m_pad;
    data.m_pressed = (HuPadBtnDown[pad] & PAD_BUTTON_A) != 0;
}

m539::CInputCom::CInputCom()
    : CSubThread(0x8000)
{
}

void m539::CInputCom::readPad(CInputData &data)
{
    // ORIGINAL: the data pointer travels through the u32 thread code
    wakeupThread((int)&data);
}

void m539::CInputCom::thread_exec(u32 code)
{
    CInputData *data = (CInputData *)code;
    int i;
    for (i = 8; i != 0; i--) {
        int wait = CRandom::irandom() % 30 + 30;
        while (wait > 0) {
            sleepThread(0);
            wait--;
        }
        data->m_pressed = 1;
    }
}
