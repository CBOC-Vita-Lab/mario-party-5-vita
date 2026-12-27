#ifdef TARGET_PC
#include "port/ws_overrides.h"
#endif
#include "REL/m539Dll.h"

using namespace m539;

MG_SPEC CScoreSprMan *CSingleton<CScoreSprMan>::ms_pointer MG_SPEC_INIT;

static CLinkList<CScoreSpr> lbl_1_bss_A64;

// forward declarations: in the original these are out-of-line functions defined later in the unit
void clearAllSpr();                                                  // fn_1_F480
void updateAllSpr();                                                 // fn_1_F55C
void callProc(CScoreSpr *spr);                                       // fn_1_F58C
void execList(CLinkList<CScoreSpr> &list, void (*func)(CScoreSpr *)); // fn_1_F914

// VARS OK (fn_1_EFF4, F0C4, F150, F258): structdiff only differs in data labels (singleton pointer, vtables, the
// PTMF constants in .data), none of which sit at the original offsets; the code is identical.
m539::CScoreSprMan::CScoreSprMan()
{
}

m539::CScoreSprMan::~CScoreSprMan()
{
    // delete every remaining pop-up
    clearAllSpr();
}

void m539::CScoreSprMan::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m539::CScoreSprMan::on_update()
{
    updateAllSpr();
}

m539::CScoreSpr::CScoreSpr(HuVecF *pos, int value, int type)
{
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    m_value = value;
    m_frame = 0;
    lbl_1_bss_A64.InsertBack(this);
    m_score = MgScoreCreate(0x960032, -1, 0);
    if (m_score == 0) {
        delete this;
        return;
    }
    m_proc = (type == 0) ? &CScoreSpr::procRise : &CScoreSpr::procFade;
    MgScoreMaxDigitSet(m_score, type == 1 ? 2 : 3);
    MgScoreDispOff(m_score);
    MgScorePosSet(m_score, m_pos.x, m_pos.y);
    MgScoreScaleSet(m_score, 1.0f, 1.0f);
    MgScoreColorSet(m_score, 0xFF, 0xD8, 0x15);
#ifdef TARGET_PC
    HuSprGrpWsSet(m_score->grpId, PORT_WSA_CENTRE);   /* 16:9: rises over the scene, never anchored to an edge */
#endif
}

m539::CScoreSpr::~CScoreSpr()
{
    if (m_score != 0) {
        MgScoreKill(m_score);
    }
}

void clearAllSpr()
{
    while (!lbl_1_bss_A64.IsEmpty()) {
        delete lbl_1_bss_A64.Last();
    }
}

void updateAllSpr()
{
    execList(lbl_1_bss_A64, callProc);
}

void callProc(CScoreSpr *spr)
{
    (spr->*(spr->m_proc))();
}

void m539::CScoreSpr::procRise()
{
    float t = (float)m_frame / 60.0f;
    float tp = 1.0f - (t * t);
    if (tp < 0.0f) {
        tp = 0.0f;
    }
    MgScoreDispOn(m_score);
    MgScoreValueSet(m_score, m_value);
    MgScorePosSet(m_score, m_pos.x - (2.0f * t), m_pos.y - t);
    float scale = 1.0f + (2.0f * t);
    MgScoreScaleSet(m_score, scale, scale);
    m_frame++;
    if (m_frame > 30.0) {
        m_frame = 30;
    }
}

void m539::CScoreSpr::procFade()
{
    float t = (float)m_frame / 60.0f;
    float alpha = 1.0f - (t * t);
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    MgScoreDispOn(m_score);
    MgScoreValueSet(m_score, m_value);
    MgScoreTPLvlSet(m_score, alpha);
    MgScorePosSet(m_score, m_pos.x - (2.0f * t), m_pos.y + (80.0f * t));
    float scale = 1.0f + (2.0f * t);
    MgScoreScaleSet(m_score, scale, scale);
    m_frame++;
    if ((float)m_frame >= 60.0f) {
        delete this;
    }
}

void execList(CLinkList<CScoreSpr> &list, void (*func)(CScoreSpr *))
{
    if (list.IsEmpty()) {
        return;
    }
    CLinkList<CScoreSpr> temp;
    list.Copy(&temp);
    while (!temp.IsEmpty()) {
        CScoreSpr *spr = temp.Begin();
        spr->removeLink();
        list.InsertBack(spr);
        func(spr);
    }
}
