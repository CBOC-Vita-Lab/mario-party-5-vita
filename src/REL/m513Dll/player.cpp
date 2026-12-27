#include <stdio.h>
#include <string.h>
#include "game/hu3d.h"
#include "game/gamework.h"
#include "game/charman.h"
#include "game/object.h"
extern "C" {
#include "game/frand.h"
}
#include "REL/m513Dll.h"

extern "C" int fn_1_145A8(int se, HuVecF *pos);
extern "C" void fn_1_14918(s16 charNo, HuVecF *pos);

using namespace m513;

// Offsets (Y) of the thrown petal source per character
static const float lbl_1_rodata_500[13] = {
    90.0f, 90.0f, 110.0f, 80.0f, 100.0f, 110.0f, 120.00001f, 50.0f, 80.0f, 100.0f, 100.0f, 100.0f, 100.0f,
};

static inline void playSe(int se, HuVecF *pos)
{
    fn_1_145A8(se, pos);
}

static inline void vecSet(HuVecF *dst, HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

// Creates the pad (human) or computer input of a player
CInput *fn_1_11844(int idx)
{
    if (GwPlayerConf[idx].type != 0) {
        return new CInputCom(idx, GwPlayerConf[idx].dif);
    }
    return new CInputMan(idx);
}

// NONMATCHING: inline ctor of m_motId passes this via stack temp in the original; array copy order differs
m513::CPlayer::CPlayer(int idx, bool multi)
    : m_state(1)
    , m_charNo(GwPlayerConf[idx].charNo)
    , m_motNo(-1)
    , m_idx(idx)
    , m_unk40(0)
    , m_unk44(0.0f)
    , m_record(0)
    , m_unk4C(0.0f)
    , m_unk50(0)
    , m_unk51(multi)
    , m_unk94(0)
    , m_motId()
    , m_model(new CModel(GwPlayerConf[idx].charNo, 3))
    , m_input(fn_1_11844(idx))
    , m_flower(0)
{
    CASet<CPlayerList>::GetPtr()->InsertBack(this);
    m_unk14 = 60.000004f;
    m_motId.clear();
    m_motId.reserve(6);
    loadMotion(0x8C0000);
    loadMotion(0x8C0001);
    loadMotion(0x8C0002);
    loadMotion(0x8C0074);
    loadMotion(0x8C0006);
    loadMotion(0x8C0007);
    ((m_motId.size() == 6) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "player.cpp", 0x43)));
    CharMotionDataClose(m_charNo);
    HU3DMODELID mdl = *m_model;
    Hu3DModelShadowSet(mdl);
    Hu3DModelShadowDispOn(mdl);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelCameraSet(mdl, 1);
    CharEffectLayerSet(5);
    setMotion(0, 0, 0, 8.0f);
    m_pos.x = (double)((100.0f * (2.0f * (float)idx)) - 300.0f);
    m_pos.y = 0.0f;
    m_pos.z = 250.0f;
    m_rot.x = 0.0f;
    m_rot.y = 180.0f;
    m_rot.z = 0.0f;
    HuVecF flowerPos[4] = {
        { -300.0f, 0.0f, -250.0f }, { -100.0f, 0.0f, -250.0f },
        { 100.0f, 0.0f, -250.0f }, { 300.0f, 0.0f, -250.0f },
    };
    HuVecF flowerRot = { 0.0f, 180.0f, 0.0f };
    m_flower.reset(new CFlower(idx, &flowerPos[idx], &flowerRot));
    for (int i = 0; i < 16; i++) {
        m_eff[i].reset(new CPowerEff());
    }
    PlayerProc proc = &CPlayer::nullProc;
    m_proc = proc;
}

// NONMATCHING: only the call to the unpaired CVecS16Pod::insert (fn_1_E908, heiho.cpp) differs in structdiff
void m513::CPlayer::loadMotion(unsigned int dataNum)
{
    HU3DMOTID mot = CharMotionCreate(m_charNo, dataNum);
    s16 **pd = &m_motId.m_data;
    s16 *end = *pd + m_motId.m_size;
    m_motId.insert(end, 1, mot);
}

void m513::CPlayer::update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_model->setPos(m_pos);
    m_model->setRot(m_rot);
    HuVecF sePos = m_pos;
    HuVecF *pSe = &sePos;
    fn_1_14918(m_charNo, pSe);
}

void m513::CPlayer::setMotion(int idx, u8 force, u8 once, float shift)
{
    HU3DMODELID id = *m_model;
    HU3DMOTID mot = *m_motId.at(idx);
    if (m_motNo != idx || force != 0) {
        Hu3DModelAttrReset(id, 0x40000002);
        CharMotionShiftSet(m_charNo, mot, 0.0f, shift, (once == 0) ? 0x40000001 : 0);
        m_motNo = idx;
    }
}

void m513::CPlayer::nullProc()
{
}

void m513::CPlayer::procStart()
{
}

void m513::CPlayer::procGame()
{
    setMotion(0, 0, 0, 8.0f);
    PlayerProc proc = &CPlayer::procInput;
    m_proc = proc;
}

static u8 lbl_1_bss_A44;

// Reads the pad: A throws a petal burst at the flower; ends the run when the flower is done
// NONMATCHING: 0x5A0 vs 0x5B4 bytes, so it stays unpaired. Normalised diff vs the asm: logic equal; the inlined
// setMotion(3, ...) keeps `mot` in a register (r17) in the original but mine spills it to the stack, and inline
// getter temps (m_flower, m_input) differ. (Round 13c: dropped the `rnd` local (3 FP regs now like the original).)
void m513::CPlayer::procInput()
{
    CInput *input = m_input.get();
    input->read();
    u32 btn = input->m_data.btn;
    float x = input->m_data.x;
    float mag;
    float y;
    y = input->m_data.y;
    mag = input->m_data.mag;
    HU3DMODELID id = *m_model;
    if (lbl_1_bss_A44 != 1) {
        if (btn & 0x100) {
            setMotion(3, 0, 0, 8.0f);
            CharModelCryCreate(m_charNo, 30.0f, 0.8f);
            m_unk4C = 0.0f;
            m_flower->update(0.5f);
            float flowerTime = m_flower->getTime();
            HuVecF to;
            to.x = m_pos.x;
            to.y = m_pos.y;
            to.z = m_pos.z;
            HuVecF from;
            vecSet(&from, &to);
            to.y += 200.0f + 150.0f * flowerTime + 50.0f * (0.000030517578f * ((float)(u16)frand() - 32768.0f));
            to.z += -500.0f;
            from.y += lbl_1_rodata_500[m_charNo];
            m_eff[m_unk94]->start(&from, &to, 0.0f);
            m_unk94++;
            m_unk94 &= 0xF;
            Hu3DModelAttrReset(id, 0x40000002);
            HuVecF sePos = m_pos;
            playSe(0x6CC, &sePos);
        }
        if (m_flower->getState() != 0) {
            m_unk44 = 0.0f;
            CScore *score = CScore::GetSingletonPtr();
            m_record = score->getValue(m_idx);
            m_unk50 = 1;
            score->stopTimer(m_idx);
            if (m_unk51 == 1) {
                int rec = m_record;
                int pl = m_idx;
                GwPlayer[pl].mgScore = rec;
            }
            PlayerProc proc = &CPlayer::procFinish;
            m_proc = proc;
            if (m_unk51 == 0) {
                score->stopTimers();
                lbl_1_bss_A44 = 1;
            }
            hitHeiho();
            omVibrate(m_idx, 0x28, 0xC, 0);
        }
        if (m_motNo == 3) {
            if (m_unk4C > 1.5f) {
                setMotion(0, 0, 0, 8.0f);
            } else if (m_unk4C > 0.5f) {
                Hu3DModelAttrSet(id, 0x40000002);
            }
            m_unk4C += 0.016666666666666666;
        }
    }
}

// Finished: turn to the camera angle
void m513::CPlayer::procFinish()
{
    switch (m_unk40) {
    case 0: {
        CCameraObj *cam = CCameraObj::GetSingletonPtr();
        float angle0 = cam->m_angle;
        float angle = angle0;
        m_rot.y = m_rot.y + (angle - m_rot.y) / 12.0f;
        setMotion(1, 0, 0, 8.0f);
        m_unk44 += 0.016666666666666666;
        if (m_unk44 < 1.0f) {
            break;
        }
        setMotion(0, 0, 0, 8.0f);
        m_unk40++;
    }
    case 1:
        PlayerProc proc = &CPlayer::procSettle;
        m_proc = proc;
        m_unk40++;
        break;
    }
}

// Did not finish: same turn to the camera
void m513::CPlayer::procLose()
{
    switch (m_unk40) {
    case 0: {
        CCameraObj *cam = CCameraObj::GetSingletonPtr();
        float angle0 = cam->m_angle;
        float angle = angle0;
        m_rot.y = m_rot.y + (angle - m_rot.y) / 12.0f;
        setMotion(1, 0, 0, 8.0f);
        m_unk44 += 0.016666666666666666;
        if (m_unk44 < 1.0f) {
            break;
        }
        setMotion(0, 0, 0, 8.0f);
        m_unk40++;
    }
    case 1:
        PlayerProc proc = &CPlayer::procSettle;
        m_proc = proc;
        m_unk40++;
        break;
    }
}

void m513::CPlayer::procSettle()
{
    CCameraObj *cam = CCameraObj::GetSingletonPtr();
    float angle0 = cam->m_angle;
    float angle = angle0;
    m_rot.y = m_rot.y + (angle - m_rot.y) / 60.0f;
    if (m_rot.y - angle < 1.0f) {
        m_state = 0;
    }
}

int m513::CPlayer::fn_12E88()
{
    return m_motNo;
}

void m513::CPlayer::fn_12E90(u8 win)
{
    if (win != 0) {
        setMotion(4, 0, 1, 8.0f);
        CMinigameCore::AddWinner(m_idx);
        return;
    }
    setMotion(5, 0, 1, 8.0f);
}

void m513::CPlayer::fn_12FDC()
{
    if (m_unk51 == 1) {
        int pl = m_idx;
        GwPlayer[pl].mgScore = 0;
    }
    PlayerProc proc = &CPlayer::procLose;
    m_proc = proc;
}

u8 m513::CPlayer::fn_13050()
{
    return GwPlayerConf[m_idx].type != 0;
}

// NONMATCHING: code identical; only the config/symbols.txt label sm_ptr__26CASet<Q24m51311CHeihoList> differs from the
// mangled name of our CASet<CHeihoList> (the class name is 10 chars: a naming slip in symbols.txt, nothing to fix here)
void m513::CPlayer::hitHeiho()
{
    CHeihoList *list = CASet<CHeihoList>::GetPtr();
    CHeiho *h = list->Begin();
    CHeiho *end = list->End();
    while (h != end) {
        if (m_idx == h->getIdx()) {
            h->onHit();
            return;
        }
        h = h->next();
    }
}

static CTickTimer lbl_1_bss_A38(120);
static CTickTimer lbl_1_bss_A3C(210);
static CTickTimer lbl_1_bss_A40(210);
