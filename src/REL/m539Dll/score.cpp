#include <math.h>
#include <stdio.h>
#include "game/audio.h"
#include "game/data.h"
#include "REL/m539Dll.h"

using namespace m539;

extern "C" {
void PSMTXRotRad(Mtx m, char axis, float rad);
void PSMTXTrans(Mtx m, float x, float y, float z);
void PSMTXScaleApply(const Mtx src, Mtx dst, float x, float y, float z);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void PSMTXTransApply(const Mtx src, Mtx dst, float x, float y, float z);
}

static const int lbl_1_rodata_390[4] = { 0x7F6, 0x7F8, 0x7F7, 0x7F9 };
static const int lbl_1_rodata_3A0[4] = { 0x7E6, 0x7E8, 0x7E7, 0x7E9 };
// order in which the drums stop (row << 4 | column)
static const u8 lbl_1_rodata_3B0[8] = { 0x00, 0x01, 0x02, 0x10, 0x12, 0x20, 0x21, 0x22 };
static const int lbl_1_rodata_3B8[4] = { 0x7EA, 0x7EC, 0x7EB, 0x7ED };
static const int lbl_1_rodata_3C8[4] = { 0x7EE, 0x7F0, 0x7EF, 0x7F1 };
// the eight pay lines (row << 4 | column)
static const u8 lbl_1_rodata_3D8[8][3] = {
    { 0x00, 0x01, 0x02 }, { 0x10, 0x11, 0x12 }, { 0x20, 0x21, 0x22 }, { 0x00, 0x10, 0x20 },
    { 0x01, 0x11, 0x21 }, { 0x02, 0x12, 0x22 }, { 0x00, 0x11, 0x22 }, { 0x02, 0x11, 0x20 },
};
static const int lbl_1_rodata_420[4] = { 0x7F2, 0x7F4, 0x7F3, 0x7F5 };

// fn_1_FAB4 (never called in the original): returns the cached model if there is one, else loads it
CModel *loadCachedModel(unsigned int fileId, CModel **cache)
{
    if (*cache != 0) {
        return new CModel(**cache);
    }
    *cache = new CModel(fileId);
    return *cache;
}

// fn_1_FB54 (inlined into the CScore constructor in the original): digit lamp "sd0".."sd2" on the arm
CModel *createLamp(CModel *arm, int i)
{
    CModel *lamp = fn_1_72E8(0x610008);
    char objName[8];
    sprintf(objName, "sd%02d", i);
    Mtx mtx;
    Hu3DModelObjMtxGet(arm->getMdlId(), objName, mtx);
    HuVecF pos;
    pos.x = mtx[0][3];
    pos.y = mtx[1][3];
    pos.z = mtx[2][3];
    lamp->setPos(pos);
    lamp->setAttr(0x40000002);
    return lamp;
}

static inline void setDigitFrame(CModel *digit, register float t)
{
    t = (float)fmod(t, 10.0);
    t = 10.0f * -t;
    t = (float)fmod(t, 100.0);
    if (t < 0.0f) {
        t += 100.0f;
    }
    Hu3DMotionTimeSet(digit->getMdlId(), t);
    // (digit: raw pointer, callers pass CModelPtr::get())
}

void m539::CScore::setDigit(int idx, register float t)
{
    // same as setDigitFrame (written out: the original keeps the argument in f31 directly)
    CModel *digit = m_digit[idx];
    t = (float)fmod(t, 10.0);
    t = 10.0f * -t;
    t = (float)fmod(t, 100.0);
    if (t < 0.0f) {
        t += 100.0f;
    }
    Hu3DMotionTimeSet(digit->getMdlId(), t);
}

// NONMATCHING (fn_1_FCF0): structdiff differs only in data labels (CASet<CScoreList>::sm_ptr, dtor addresses for the array-new
// helper, the rodata "d??" initializer of name[] and the "012" table) plus 0x18 bytes of inline temps of the original.
m539::CScore::CScore(int index)
    : m_index(index),
      m_body(fn_1_72E8(0x610002)),
      m_arm(fn_1_72E8(0x610003)),
      m_lever(fn_1_72E8(0x610009)),
      m_head(fn_1_72E8(0x610004))
{
    m_leverFade.setup(0.0f, 0);
    m_counter.setup(0.0f, 0);
    m_pop.m_ptr = 0;
    m_unkB8 = 0;
    m_tick = 0;
    CASet<CScoreList>::GetPtr()->InsertBack(this);
    m_body->setAttr(0x40000001);
    m_head->setAttr(0x40000002);
    m_lever->resetAttr(0x40000001);
    m_lever->setAttr(0x40000002);
    m_lever->setMotTime(0);
    CModel *arm = m_arm.get();
    signed char name[4] = { 'd', '?', '?', 0 };
    for (int r = 0; r < 3; r++) {
        name[1] = "012"[r];
        for (int c = 0; c < 3; c++) {
            name[2] = "012"[c];
            m_drum[r][c].reset(new CDrum(arm, (const char *)name, index));
        }
    }
    m_drum[1][1].m_ptr->killModel();
    m_body->setCamera(1 << index);
    m_head->setShadow();
    m_lever->setCamera(1 << index);
    for (int i = 0; i < 3; i++) {
        CModel *lamp = createLamp(arm, i);
        m_digit[i].reset(lamp);
        m_digit[i]->setCamera(1 << index);
        setDigitFrame(m_digit[i], (float)i);
    }
    m_stopped = 0;
    m_leverAngle = 3.1415927f;
    m_score = 0;
    m_lastValue = 0;
}

// wrappers the original emitted out of line (fn_1_10388 / 103B0 / 103D8) and inlined into the loops
void drumUpdate(m539::CDrum *drum)
{
    drum->update();
}

void drumStart(m539::CDrum *drum)
{
    drum->start();
}

void drumFlash(m539::CDrum *drum)
{
    drum->flash();
}

void m539::CScore::hitHead()
{
    m_head->resetAttr(0x40000002);
    HuAudFXPlay(0x7E4);
}

void m539::CScore::jackpotStart()
{
    m_leverFade.setup(0.0f, 0x12);
    HuAudFXPlay(0x7E5);
    if (m_index == 0) {
        spawnBurst();
    }
}

void m539::CScore::jackpotEnd()
{
    m_leverFade.setup(1.0f, 0x12);
    if (m_index == 0) {
        HuAudFXPlay(0x7E5);
        spawnBurst();
    }
}

void m539::CScore::spawnBurst()
{
    HSFOBJECT *block = m_lever->getObjPtr("block");
    // verified: +0x1C/0x20/0x24 == block->mesh.base.pos (HSFOBJECT mesh at 0x10, base at 0xC)
    float x, y, z;
    z = 100.0f + block->mesh.base.pos.z;
    y = block->mesh.base.pos.y;
    x = block->mesh.base.pos.x - 20.0f;
    HuVecF pos;
    pos.x = (double)x;
    pos.y = (double)y;
    pos.z = (double)z;
    new CBurstEffect(&pos);
}

void m539::CScore::update()
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            CDrumPtr *dp = &m_drum[r][c];
            CDrum *drum = dp->get();
            if (drum != 0) {
                drumUpdate(drum);
            }
        }
    }
    Mtx mtx;
    Hu3DModelObjMtxGet(m_head->getMdlId(), "head", mtx);
    HuVecF *hp = &m_headPos;
    hp->x = mtx[0][3];
    hp->y = mtx[1][3];
    hp->z = mtx[2][3];
    VECSubtract(&m_headPos, &m_headPrev, &m_headVel);
    m_headPrev.x = m_headPos.x;
    m_headPrev.y = m_headPos.y;
    m_headPrev.z = m_headPos.z;
    updateLever();
    register float value = m_counter.update();
    int hundreds = (int)(value / 100.0f);
    int tens = (int)(value / 10.0f);
    int ones = (int)fmod((double)value, 10.0);
    int tickDone = 0;
    if (m_tick > 0) {
        if (--m_tick == 0) {
            tickDone = 1;
        }
    }
    if ((int)value != m_lastValue) {
        m_lastValue = (int)value;
        HuAudFXPlay(lbl_1_rodata_390[m_index]);
        m_tick = 3;
    }
    if (m_pop.get() != 0) {
        m_pop->m_value = (int)value;
    }
    setDigitFrame(m_digit[2].get(), (float)hundreds);
    setDigitFrame(m_digit[1].get(), (float)tens);
    setDigitFrame(m_digit[0].get(), (float)ones);
}

void m539::CScore::startDrums()
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            CDrumPtr *dp = &m_drum[r][c];
            CDrum *drum = dp->get();
            if (drum != 0) {
                drumStart(drum);
            }
        }
    }
    m_head->setCamera(1 << m_index);
    m_sndHandle = HuAudFXPlay(lbl_1_rodata_3A0[m_index]);
}

void m539::CScore::flashDrums()
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            CDrumPtr *dp = &m_drum[r][c];
            CDrum *drum = dp->get();
            if (drum != 0) {
                drumFlash(drum);
            }
        }
    }
}

void m539::CScore::stopNextDrum()
{
    int idx = m_stopped;
    if (idx < 8) {
        HuAudFXPlay(lbl_1_rodata_3B8[m_index]);
        int col = lbl_1_rodata_3B0[idx] & 3;
        int row = (lbl_1_rodata_3B0[idx] >> 4) & 3;
        m_drum[row][col].get()->stop();
        m_stopped = ++idx;
        if (idx == 8) {
            HuAudFXStop(m_sndHandle);
        }
        m_leverAngle = 0.0f;
        m_lever->resetAttr(0x40000002);
        m_lever->setMotTime(0);
        HuAudFXPlay(lbl_1_rodata_3C8[m_index]);
    }
}

int m539::CScore::checkLine(int line)
{
    CDrum *drums[3];
    for (int i = 0; i < 3; i++) {
        int col = lbl_1_rodata_3D8[line][i] & 3;
        int row = (lbl_1_rodata_3D8[line][i] >> 4) & 3;
        drums[i] = m_drum[row][col].get();
    }
    CPayout payout;
    payout.reset();
    int sym2 = drums[2]->getSymbol();
    int sym1 = drums[1]->getSymbol();
    if (payout.add(drums[0]->getSymbol(), sym1, sym2) != 0) {
        for (int i = 0; i < 3; i++) {
            drums[i]->hitEffect();
        }
    }
    if (payout.m_total != 0) {
        m_score += payout.m_total;
        m_counter.setup((float)m_score, 0x24);
        HuAudFXPlay(lbl_1_rodata_420[m_index]);
    }
    return payout.m_total;
}

// VARS OK (fn_1_10E64): only the CASet<CScoreList>::sm_ptr label differs (bss A04 in the original)
bool m539::CScore::allDone()
{
    CScoreList *list = CASet<CScoreList>::GetPtr();
    CScore *score = list->Begin();
    CScore *end = list->End();
    for (; score != end; score = score->next()) {
        if (score->m_stopped != 8) {
            return false;
        }
    }
    return true;
}

void m539::CScore::updateLever()
{
    HSFOBJECT *block = m_lever->getObjPtr("block");
    Mtx &mtx = m_lever->getMatrix();
    // verified: block->mesh.base.pos (see spawnBurst)
    float x = block->mesh.base.pos.x;
    float y = block->mesh.base.pos.y;
    float z = block->mesh.base.pos.z;
    float scale = m_leverFade.update();
    Mtx rot;
    PSMTXRotRad(rot, 'Y', -0.2617994f);
    PSMTXTrans(mtx, -x, -y, -z);
    PSMTXScaleApply(mtx, mtx, scale, scale, scale);
    PSMTXConcat(mtx, rot, mtx);
    PSMTXTransApply(mtx, mtx, x, y, z);
}

m539::CDrumPtr::CDrumPtr(CDrum *ptr)
{
    m_ptr = ptr;
}
