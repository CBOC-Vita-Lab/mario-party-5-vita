#include "REL/m531Dll.h"

static const u8 lbl_1_rodata_3F8[2][4] = {
    { 0xF0, 0x00, 0x00, 0xFF },
    { 0x30, 0x60, 0xF0, 0xFF }
};

CScore::CScore(OMOBJMAN *objman)
    : CScoreBase(objman)
{
    int i, j;
    m_stop = 0;
    m_tick = 0;
    for(i=0; i<2; i++) {
        for(j=0; j<3; j++) {
            m_esp[i][j] = espEntry(0x59000D, 10, 0);
            espPosSet(m_esp[i][j], 32.0f*j + (144.0f*(((i & 1)*2)+1) - 32.0f), 120.0f*((s16)(i/2)*2+1));
            espColorSet(m_esp[i][j], lbl_1_rodata_3F8[i][0], lbl_1_rodata_3F8[i][1], lbl_1_rodata_3F8[i][2]);
        }
        espBankSet(m_esp[i][2], 10);
    }
    for(i=0; i<2; i++) {
        m_unk18[i] = 0;
    }
}

CScore::~CScore()
{
    for(int i=0; i<2; i++) {
        for(int j=0; j<3; j++) {
            espKill(m_esp[i][j]);
        }
    }
}

void CScore::on_update()
{
    if(m_stop == 0) {
        if((++m_tick & 1) == 0) {
            for(int i=0; i<2; i++) {
                int val = 100.0f*(0.000015258789f*(float)(u16)frand());
                espBankSet(m_esp[i][0], ((s16)val/10) % 10);
                espBankSet(m_esp[i][1], (s16)val % 10);
            }
        }
    }
}

void CScore::setValue(int idx, int value)
{
    u32 hundreds = value/100;
    espBankSet(m_esp[idx][0], (value/10) % 10);
    espBankSet(m_esp[idx][1], value % 10);
}

void CScore::show()
{
    for(int i=0; i<2; i++) {
        for(int j=0; j<3; j++) {
            espDispOn(m_esp[i][j]);
        }
    }
}

void CScore::hide()
{
    for(int i=0; i<2; i++) {
        for(int j=0; j<3; j++) {
            espDispOff(m_esp[i][j]);
        }
    }
}
