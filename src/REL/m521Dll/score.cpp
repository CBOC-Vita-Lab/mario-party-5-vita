#include "REL/m521Dll.h"
#include "game/data.h"
// VARS OK: structdiff DIFFs on fn_1_17F78, fn_1_182D4, fn_1_18A4C are only DATA/CONST
// label names (ms_pointer / .data offsets); instruction streams are identical.
// TODO(shared header): include/game/sprite.h lacks extern "C" guards
extern "C" {
#include "game/sprite.h"
}

static void InitSide(m521::CScore *score, int idx);

m521::CScore::CScore()
{
    m_active = 0;
    ANIMDATA *animPip = HuSprAnimRead(HuDataSelHeapReadNum(0x4F0011, 0x10000000, HEAP_MODEL));
    ANIMDATA *animGlow = HuSprAnimRead(HuDataSelHeapReadNum(0x4F0012, 0x10000000, HEAP_MODEL));
    for (int i = 0; i < 2; i++) {
        int id;
        if (i == 0) {
            id = 0x4F000F;
        } else {
            id = 0x4F0010;
        }
        ANIMDATA *animBg = HuSprAnimRead(HuDataSelHeapReadNum(id, 0x10000000, HEAP_MODEL));
        Side *side = &m_side[i];
        s16 grp;
        side->m_grp = grp = HuSprGrpCreate(8);
        HuSprGrpMemberSet(grp, 0, HuSprCreate(animBg, 0x190, 0));
        HuSprGrpMemberSet(grp, 2, HuSprCreate(animPip, 0x12C, 0));
        HuSprGrpMemberSet(grp, 3, HuSprCreate(animPip, 0x12C, 0));
        HuSprGrpMemberSet(grp, 4, HuSprCreate(animPip, 0x12C, 0));
        HuSprPosSet(grp, 2, -22.0f, 0.0f);
        HuSprPosSet(grp, 3, 0.0f, 0.0f);
        HuSprPosSet(grp, 4, 22.0f, 0.0f);
        HuSprGrpMemberSet(grp, 5, HuSprCreate(animGlow, 0x64, 0));
        HuSprGrpMemberSet(grp, 6, HuSprCreate(animGlow, 0x64, 0));
        HuSprGrpMemberSet(grp, 7, HuSprCreate(animGlow, 0x64, 0));
        HuSprPosSet(grp, 5, -22.0f, 0.0f);
        HuSprPosSet(grp, 6, 0.0f, 0.0f);
        HuSprPosSet(grp, 7, 22.0f, 0.0f);
        for (int j = 0; j < 8; j++) {
            HuSprAttrSet(grp, (s16)j, 1);
            HuSprAttrSet(grp, (s16)j, 4);
        }
        InitSide(this, i);
    }
}

static const float s_sidePos[2][2] = {
    { 58.0f, 54.0f },
    { 520.0f, 54.0f }
};

static void InitSide(m521::CScore *score, int idx)
{
    m521::CScore::Side *side = &score->m_side[idx];
    side->m_count = 0;
    side->m_x = s_sidePos[idx][0];
    side->m_y = s_sidePos[idx][1];
    HuSprPosSet(side->m_grp, 1, -36.0f, 0.0f);
    HuSprAttrSet(side->m_grp, 1, 4);
    HuSprGrpPosSet(side->m_grp, side->m_x, side->m_y);
    for (int i = 0; i < 3; i++) {
        side->m_slot[i] = 0x12;
    }
}

void m521::CScore::setCount(int idx, int count)
{
    m_side[idx].m_count = count;
}

static void UpdateSlots(m521::CScore::Side *side)
{
    for (int i = 0; i < 3; i++) {
        if (i < side->m_count) {
            if (--side->m_slot[i] < 0) {
                side->m_slot[i] = 0;
            }
        } else {
            if (++side->m_slot[i] > 18.0) {
                side->m_slot[i] = 0x12;
            }
        }
    }
}

static void UpdateSprites(m521::CScore::Side *side)
{
    for (int i = 0; i < 5; i++) {
        HuSprAttrReset(side->m_grp, (s16)i, 4);
    }
#ifdef TARGET_PC
    // ORIGINAL BUG: the loop runs to 3 inclusive; m_slot[3] reads m_x and sprite 8 does not exist.
    for (int i = 0; i < 3; i++) {
#else
    for (int i = 0; i <= 3; i++) {
#endif
        if (side->m_slot[i] < 18.0) {
            HuSprAttrReset(side->m_grp, (s16)(i + 5), 4);
            float s = (side->m_slot[i] + 18.0) / 18.0;
            HuSprScaleSet(side->m_grp, (s16)(i + 5), s, s);
            float t = (18.0 - side->m_slot[i]) / 18.0;
            HuSprTPLvlSet(side->m_grp, (s16)(i + 5), t);
        } else {
            HuSprAttrSet(side->m_grp, (s16)(i + 5), 4);
        }
    }
}

void m521::CScore::on_update()
{
    if (m_active) {
        for (int i = 0; i < 2; i++) {
            UpdateSlots(&m_side[i]);
            UpdateSprites(&m_side[i]);
        }
    }
}

void m521::CScore::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
        case 2:
            m_active = 1;
            break;
        case 0:
        case 1:
        case 3:
        case 4:
            break;
    }
}

m521::CScore::~CScore()
{
}
