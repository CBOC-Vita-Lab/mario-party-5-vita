#define private public // CTickTimer::m_tick is set directly by the original code
#include "REL/m537Dll.h"
#include "game/hu3d.h"
// VARS OK (structdiff 2026-12-19): fn_1_99D0, fn_1_9BFC, fn_1_B0F8, fn_1_B2D8, fn_1_B80C, fn_1_BC2C, fn_1_CBCC: only
// call-target names of still-unpaired neighbours (A164 ctor name aside), relocation symbols and the constant 0x200
// (CByteDequePod::s_block, read from .rodata 0x520 in the original) differ; no logic difference.
// NONMATCHING (unpaired by size, logic complete): CPlayer::fn_1_AC88 (orig keeps Min/Max results and the list
// iterator next() through stack temps), isPressed 0xB71C (the original inlines fn_1_B66C / fn_1_B6AC with an extra
// u8 re-clear on return and no clrlwi when storing into res: 2 instructions of difference, same logic) and the
// MSL deque template internals 0xC084..0xEE38 which are replaced by CBlockMap / CByteDequePod (same element
// semantics: block size 0x200, map keeps one spare null entry, front block freed once start >= 1.5 blocks).
// Read against the asm 2026-12-19 (worker m537r): C084 at (exact), C170 clear (= destroy no-op E004 + free blocks
// 0..mapsize-2), C420 popFront, C54C pushBack, C8A4 copy ctor, CF28 cdeque push_back (new cap = 2*max(cap,1) when
// full), D224 reserve, D448 resize (grow = EE38 insert at end; shrink = E944 erase tail), D6D4 (= add one block at the
// back: allocate block, if map full swap into a temp, double cap and re-insert via E538, then store block at
// at(size-1) and push a null via DD3C=CF28; E8D0 = swap of two cdeques, FE0C = min(0x7FFFFFFF,0x3FFFFFFF)) all do
// what CBlockMap / CByteDequePod do here. EE38 / E538 / E944 were checked only for the end-of-deque case used by
// this module (insert n at end == append; erase tail == size = n); the shift-front/shift-back branches are unused.
// Pairing: build/port/symmap/m537Dll.txt maps C170/C8A4/D224/D448 (they were mispaired by order before).
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/pad.h"
#include "game/audio.h"
#include "game/object.h"
#include "game/flag.h"
#include "game/gamework.h"
#include <stdio.h>
#include <string.h>

// TODO(shared header): libc decls missing
extern "C" void abort(void);
extern "C" double atan2(double, double);
#ifndef TARGET_PC
extern "C" void *memcpy(void *, const void *, unsigned long);
#endif

// The original inlines the MSL sqrt(double) (4 Newton iterations) from math.h.
extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    }
    else if (x == 0)
        return 0;
    else if (x)
        return NAN;

    return INFINITY;
}

// float wrapper around atan2 that the original inlines (MSL atan2f)
static inline float atan2f_(float y, float x)
{
    return atan2(y, x);
}

// exponential smoothing used for the power display (inlined in the original)
static inline double Smooth(double cur, double target)
{
    return 0.9 * cur + 0.1 * target;
}

#define ASSERT_MSG(cond, msg, line) ((cond) ? ((void)0) : (void)(__assert_fail(msg, "player.cpp", line)))

using namespace m537;

static void fn_1_C0B0(CLinkList<CPlayer> *list, void (*func)(CPlayer *));
static void fn_1_C110(CPlayer *begin, CLinkNodeBase *end, void (*func)(CPlayer *));

static CTickTimer lbl_1_bss_A28(120);
static CTickTimer lbl_1_bss_A2C(210);
static CTickTimer lbl_1_bss_A30(210);
static CLinkList<CPlayer> lbl_1_bss_A40;
static u8 lbl_1_data_4C5 = 0;  // the "false" the beat record is filled with (read from .data)
static int lbl_1_bss_A48;
static u8 lbl_1_bss_A4C;

static s16 fn_1_9930(HuVecF *pos)
{
    HuVecF pos2d;
    int ret;
    Hu3D3Dto2D(pos, 1, &pos2d);
    pos2d.x *= 0.055555556f;
    int pan = 48.0f + pos2d.x;
    if (pan < 0) {
        ret = 0;
    }
    else if (pan > 0x7F) {
        ret = 0x7F;
    }
    else {
        ret = pan;
    }
    return ret;
}

// Same code as fn_1_9930 but with `pan` declared first: this is how the original's copy inlined in
// fn_1_A67C allocates its registers.
static inline s16 fn_1_9930_inl(HuVecF *pos)
{
    HuVecF pos2d;
    int pan;
    int ret;
    Hu3D3Dto2D(pos, 1, &pos2d);
    pos2d.x *= 0.055555556f;
    pan = 48.0f + pos2d.x;
    if (pan < 0) {
        ret = 0;
    }
    else if (pan > 0x7F) {
        ret = 0x7F;
    }
    else {
        ret = pan;
    }
    return ret;
}

void CPlayer::fn_1_99D0()
{
    ASSERT_MSG(CSingleton<CStage>::GetSingletonPtrRaw() != 0, "CMapMan::GetSingletonPtr() != NULL", 0x34);
    for (int i = 0; i < 4; i++) {
        new CPlayer(i, CSingleton<CStage>::GetSingletonPtr()->getDorrie(i));
    }
    CharEffectLayerSet(5);
    lbl_1_bss_A48 = 4;
}

void CPlayer::fn_1_9ACC()
{
    fn_1_C0B0(&lbl_1_bss_A40, fn_1_A67C);
    fn_1_C0B0(&lbl_1_bss_A40, fn_1_A7E0);
    CPlayer *first = lbl_1_bss_A40.Begin();
    if (first != lbl_1_bss_A40.End()) {
        first->removeLink();
        lbl_1_bss_A40.InsertBack(first);
    }
}

void CPlayer::fn_1_9B64()
{
    CPlayer *p = lbl_1_bss_A40.Begin();
    CPlayer *end = lbl_1_bss_A40.End();
    for (; p != end; p = p->next()) {
        p->setProc(&CPlayer::procGame);
    }
    fn_1_AC88();
}

void CPlayer::fn_1_9BFC()
{
    CPlayer *p = lbl_1_bss_A40.Begin();
    CPlayer *end = lbl_1_bss_A40.End();
    for (; p != end; p = p->next()) {
        if (!p->m_dead) {
            if (lbl_1_bss_A48 < 4) {
                CMinigameCore::AddWinner(p->m_idx);
                GWMgCoinBonusSet(p->m_idx, 0);
            }
            else {
                GWMgCoinBonusSet(p->m_idx, 3);
            }
            p->setProc(&CPlayer::procEnd);
            p->setMotion(5, false);
        }
    }
    CSingleton<CCenterObj>::GetSingletonPtr()->startFall();
}

void CPlayer::fn_1_9D74()
{
    CPlayer *p = lbl_1_bss_A40.Begin();
    CPlayer *end = lbl_1_bss_A40.End();
    if (lbl_1_bss_A48 >= 4) {
        s16 ids[4] = { -1, -1, -1, -1 };
        s16 *id = ids;
        for (; p != end; p = p->next(), id++) {
            p->setMotion(9, false);
            p->setProc(&CPlayer::procNone);
            *id = p->m_charNo;
        }
        CharLoseVoicePlay(ids[0], ids[1], ids[2], ids[3]);
        return;
    }
    for (; p != end; p = p->next()) {
        if (!p->m_dead) {
            p->setMotion(8, false);
            p->setProc(&CPlayer::procNone);
        }
    }
}

void CPlayer::fn_1_9EE4()
{
    while (!lbl_1_bss_A40.IsEmpty()) {
        delete lbl_1_bss_A40.Last();
    }
}

HuVecF *CPlayer::fn_1_9F88(HuVecF *out)
{
    HuVecF pos;
    if (lbl_1_bss_A48 <= 1) {
        // Intended: *out is left untouched when fewer than two players are alive. The only caller passes
        // CCenterObj::m_pos (initialised to (0,1050,0)), so the centre keeps its last position. Do NOT zero it
        // for TARGET_PC (review_cpp_1, 19 Dec): that dropped the centre to y=0 when one player was left and fired
        // CCenterObj::update's water-splash/setLayer(2) path.
        return out;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    CPlayer *p = lbl_1_bss_A40.Begin();
    CPlayer *end = lbl_1_bss_A40.End();
    for (; p != end; p = p->next()) {
        if (!p->m_dead) {
            p->getHeadPos(&pos);
            PSVECAdd(&pos, out, out);
        }
    }
    float inv = 1.0 / lbl_1_bss_A48;
    PSVECScale(out, out, inv);
    return out;
}

int CPlayer::fn_1_A0C4()
{
    return lbl_1_bss_A48;
}

int CPlayer::fn_1_A0D4()
{
    if (lbl_1_bss_A48 != 1) {
        return -1;
    }
    CPlayer *p = lbl_1_bss_A40.Begin();
    CPlayer *end = lbl_1_bss_A40.End();
    for (; p != end; p = p->next()) {
        if (!p->m_dead) {
            return p->m_idx;
        }
    }
    return -1;
}

CPlayer::CPlayer(int idx, CDorrie *dorrie)
    : CModel(GwPlayerConf[idx].charNo, 2),
    m_proc(&CPlayer::procStart),
    m_idx(idx),
    m_charNo(GwPlayerConf[idx].charNo),
    m_padNo(GwPlayerConf[idx].type != 0 ? -1 : GwPlayerConf[idx].padNo),
    m_dif(GwPlayerConf[idx].dif),
    m_aiOffset(0),
    m_vibTimer(0),
    m_respawn(1),
    m_maxPower(170.0),
    m_basePower(80.0),
    m_minPower(-40.0),
    m_dorrie(dorrie),
    m_stun(0),
    m_dead(false),
    m_beatCount(0),
    m_beatRec(CByteDequePod()),
    m_power(0.0),
    m_powerSm(0.0),
    m_rot(0.0f),
    m_motion(),
    m_motIdx(-1),
    m_motTime(0.0f)
{
    lbl_1_bss_A40.InsertBack(this);
    setLayer(5);
    setShadow();
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    initMotions();
    initBeat();
}

CPlayer::~CPlayer()
{
}

void CPlayer::fn_1_A67C(CPlayer *p)
{
    (p->*p->m_proc)();
    HuVecF rot = { 0.0f, 0.0f, 0.0f };
    rot.y = p->m_rot;
    p->setRot(rot);
    p->setPos(p->m_pos);
    CharModelVoicePanSet(p->m_charNo, fn_1_9930_inl(&p->m_pos));
    p->m_vibTimer.update();
    p->m_stun.update();
    p->m_dorrie->update();
    p->m_motTime = p->getMotionTime();
}

void CPlayer::fn_1_A7E0(CPlayer *p)
{
    static const HuVecF lbl_1_rodata_32C[4] = {
        { 150.0f, 0.0f, -100.0f },
        { -150.0f, 0.0f, -100.0f },
        { 60.0f, 0.0f, -200.0f },
        { -60.0f, 0.0f, -200.0f },
    };
    if (!p->m_dead && p->m_stun.checkExpire() && !p->isUnderMax()) {
        const HuVecF *tgt = &lbl_1_rodata_32C[p->m_idx];
        double dx;
        double dz;
        dz = tgt->z - p->m_pos.z;
        dx = tgt->x - p->m_pos.x;
        p->m_vel.x = dx;
        p->m_vel.y = 0.0f;
        p->m_vel.z = dz;
        float v = (2.0f * p->m_pos.y) / 0.27240694f;
        float inv = 1.0 / sqrt(v);
        PSVECScale(&p->m_vel, &p->m_vel, inv);
        p->setProc(&CPlayer::procFall);
        p->setMotion(6, true);
        p->vibrate(1);
        p->playSe(0x7DA);
        p->m_dead = true;
        p->m_dorrie->setPending();
        lbl_1_bss_A48--;
        fn_1_AB34();
        GWMgCoinBonusSet(p->m_idx, lbl_1_bss_A48);
        fn_1_AC88();
    }
}

static inline int Secs(int s)
{
    return s * 60;
}

static inline void setTick(CTickTimer &t, int v)
{
    t.m_tick = v;
}

static inline int Min(int a, int b)
{
    int r;
    if (a < b) {
        r = a;
    }
    else {
        r = b;
    }
    return r;
}

static inline float MinF(float a, float b)
{
    float r;
    if (a < b) {
        r = a;
    }
    else {
        r = b;
    }
    return r;
}

static inline float MaxF(float a, float b)
{
    float r;
    if (a > b) {
        r = a;
    }
    else {
        r = b;
    }
    return r;
}

static inline double MaxD(double a, double b)
{
    double r;
    if (a > b) {
        r = a;
    }
    else {
        r = b;
    }
    return r;
}

static inline int Max(int a, int b)
{
    int r;
    if (a > b) {
        r = a;
    }
    else {
        r = b;
    }
    return r;
}

// Target angles of the four dorries for every combination of alive players (bit 3 - idx set = alive).
static const float lbl_1_rodata_378[16][4] = {
    { 45.0f, -45.0f, 135.0f, -135.0f },
    { 45.0f, -45.0f, 135.0f, 0.0f },
    { 45.0f, -45.0f, 0.0f, -135.0f },
    { 45.0f, -45.0f, 90.0f, -90.0f },
    { 45.0f, 0.0f, 135.0f, -135.0f },
    { 45.0f, 0.0f, 135.0f, -180.0f },
    { 45.0f, -90.0f, 90.0f, -135.0f },
    { 45.0f, 0.0f, 120.0f, -120.0f },
    { 0.0f, -45.0f, 135.0f, -135.0f },
    { 90.0f, -45.0f, 135.0f, -90.0f },
    { 0.0f, -45.0f, 180.0f, -135.0f },
    { 0.0f, -45.0f, 120.0f, -120.0f },
    { 90.0f, -90.0f, 135.0f, -135.0f },
    { 60.0f, -60.0f, 135.0f, -180.0f },
    { 60.0f, -60.0f, 180.0f, -135.0f },
    { 45.0f, -45.0f, 135.0f, -135.0f },
};

void CPlayer::fn_1_AB34()
{
    u8 mask = 0;
    CPlayer *p = lbl_1_bss_A40.Begin();
    CPlayer *end = lbl_1_bss_A40.End();
    for (; p != end; p = p->next()) {
        if (!p->m_dead) {
            mask |= 1 << (3 - p->m_idx);
        }
    }
    const float *row = lbl_1_rodata_378[mask];
    p = lbl_1_bss_A40.Begin();
    end = lbl_1_bss_A40.End();
    for (; p != end; p = p->next()) {
        if (p->m_dead || lbl_1_bss_A48 != 1) {
            float angle = row[p->m_idx];
            p->m_dorrie->setTarget(angle, p->m_respawn);
            setTick(p->m_stun, Secs(p->m_respawn));
            p->initBeat();
        }
    }
}

void CPlayer::fn_1_AC88()
{
    if (lbl_1_bss_A48 >= 2) {
        CPlayer *p;
        for (p = lbl_1_bss_A40.Begin(); p != lbl_1_bss_A40.End(); p = p->next()) {
            if (!p->m_dead && p->m_padNo >= 0) {
                return;
            }
        }
        int minDif = 3;
        int maxDif = 0;
        for (p = lbl_1_bss_A40.Begin(); p != lbl_1_bss_A40.End(); p = p->next()) {
            if (!p->m_dead && p->m_padNo < 0) {
                p->m_aiOffset = 0;
                minDif = Min(minDif, p->m_dif);
                maxDif = Max(maxDif, p->m_dif);
            }
        }
        if (maxDif - minDif < 2) {
            int base = 2;
            for (p = lbl_1_bss_A40.Begin(); p != lbl_1_bss_A40.End(); p = p->next()) {
                if (!p->m_dead && p->m_padNo < 0) {
                    p->m_aiOffset = base - p->m_dif;
                    base = 0;
                }
            }
        }
    }
}

void CPlayer::procStart()
{
    m_power = m_powerSm = m_basePower;
    setMotion(1, true);
    setProc(&CPlayer::procIdle);
}

void CPlayer::procIdle()
{
    updatePos(false);
    updateRope();
}

void CPlayer::procGame()
{
    u8 pressed = isPressed();
    if (m_beatRec.front() != 0) {
        m_beatCount--;
    }
    m_beatRec.popFront();
    m_beatRec.pushBack(pressed);
    if (pressed) {
        double rate = m_beatCount / 60.0;
        addPower(120.0 * rate);
        playSe(0x7D9);
        m_beatCount++;
    }
    double ratio = (m_power - m_basePower) / (m_maxPower - m_basePower);
    if (ratio < 0.2) {
        setMotion(m_beatCount > 0 ? 2 : 1, true);
    }
    else if (m_motTime >= getMotionTime()) {
        if (ratio < 0.6) {
            setMotion(3, true);
        }
        else if (ratio < 1.0) {
            setMotion(4, true);
        }
    }
    updatePos(!m_stun.checkExpire());
    updateRope();
}

void CPlayer::procFall()
{
    static const float lbl_1_rodata_498[13] = { 120.0f, 120.0f, 40.0f, 0.0f, 20.0f, 40.0f, 0.0f, 120.0f, 120.0f, 120.0f, 120.0f, 120.0f, 120.0f };
    const char *joint = "ske_head";
    int i;
    int c = m_charNo;
    if (c < 0) {
        i = 0;
    }
    else if (c > 13) {
        i = 13;
    }
    else {
        i = c;
    }
    float time = lbl_1_rodata_498[i];
    m_vel.y -= 0.27240694f;
    PSVECAdd(&m_vel, &m_pos, &m_pos);
    if (!(m_pos.y > -100.0f)) {
        Hu3DMotionForceSet(*this, joint, 0x200, time);
        CSingleton<CWater>::GetSingletonPtr()->splash(&m_pos, -0.5f);
        setLayer(2);
        vibrate(2);
        setMotion(7, true);
        m_vel.x = 0.0f;
        m_vel.y = 0.0f;
        m_vel.z = 0.0f;
        setProc(&CPlayer::procSwim);
    }
}

void CPlayer::procSwim()
{
    CAngleRangeF range(0.0f, 360.0f, m_rot);
    HuVecF head;
    m_rot = range.step(180.0 * (atan2f_(-m_pos.x, -m_pos.z) / 3.141592653589793), 0.01);
    const char *joint = "ske_head";
    float surf = CSingleton<CWater>::GetSingletonPtr()->getHeight(&m_pos);
    Hu3DModelObjPosGet(*this, joint, &head);
    m_pos.y += surf - head.y;
}

void CPlayer::procEnd()
{
    if (m_motIdx != 0 && CharMotionEndCheck(m_charNo)) {
        setMotion(0, true);
    }
    updatePos(false);
}

void CPlayer::procNone()
{
}

void CPlayer::updatePos(bool reset)
{
    if (reset) {
        m_power = m_basePower;
    }
    m_powerSm = Smooth(m_powerSm, m_power);
    HuVecF local = { 0.0f, 0.0f, 0.0f };
    Mtx mtx;
    local.z = m_powerSm;
    m_dorrie->getMtx(0, mtx);
    PSMTXMultVec(mtx, &local, &m_pos);
    m_rot = 180.0 * (atan2f_(-m_pos.x, -m_pos.z) / 3.141592653589793);
}

u8 fn_1_B66C(int pad);
u8 fn_1_B66C(int pad)
{
    u8 down = (HuPadBtnDown[pad] & 0x100) != 0;
    return down & 0xFF;
}

bool fn_1_B6AC(int n);
bool fn_1_B6AC(int n)
{
    return CRandom::randomMantissa() < 0.016666666666666666 * (n * 2 + 4);
}

static inline u8 padDownInl(int pad)
{
    u8 down = (HuPadBtnDown[pad] & 0x100) != 0;
    return down & 0xFF;
}

static inline u8 randHitInl(int n)
{
    bool b = CRandom::randomMantissa() < 0.016666666666666666 * (n * 2 + 4);
    return b;
}

u8 CPlayer::isPressed()
{
    u8 res;
    if (!m_stun.checkExpire()) {
        return 0;
    }
    if (m_padNo >= 0) {
        res = padDownInl(m_padNo);
    }
    else {
        int n = m_dif + m_aiOffset;
        res = randHitInl(n);
    }
    return res;
}

void CPlayer::initBeat()
{
    while (m_beatRec.size() != 0) {
        m_beatRec.popFront();
    }
    for (int i = 0; i < 60; i++) {
        m_beatRec.pushBack(lbl_1_data_4C5);
    }
    m_beatCount = 0;
    ASSERT_MSG(m_beatRec.size() == 60, "m_beat_rec.size() == FPS", 0x246);
}

void CPlayer::addPower(double amount)
{
    double share;
    double newPower;
    double v;
    double minP;
    minP = m_minPower;
    v = m_power - amount;
    newPower = MaxD(v, minP);
    m_power = newPower;
    if (lbl_1_bss_A48 >= 2) {
        share = amount / (lbl_1_bss_A48 - 1);
        CPlayer *p = lbl_1_bss_A40.Begin();
        CPlayer *end = lbl_1_bss_A40.End();
        for (; p != end; p = p->next()) {
            if (!p->m_dead && p->m_idx != m_idx) {
                p->m_power = p->m_power + share;
                p->vibrate(0);
            }
        }
    }
}

bool CPlayer::isUnderMax()
{
    return m_power < m_maxPower;
}

void CPlayer::updateRope()
{
    HuVecF pos;
    getHeadPos(&pos);
    CRope *rope = CSingleton<CCenterObj>::GetSingletonPtr()->getRope(m_idx);
    rope->reset(pos);
}

HuVecF *CPlayer::getHeadPos(HuVecF *out)
{
    char *hook = CharModelItemHookGet(m_charNo, 4, 0);
    Hu3DModelObjPosGet(*this, hook, out);
    return out;
}

void CPlayer::initMotions()
{
    m_motion.clear();
    m_motion.reserve(10);
    addMotion(0x8C0000);
    addMotion(0x87006E);
    addMotion(0x87006F);
    addMotion(0x8C0057);
    addMotion(0x8C0058);
    addMotion(0x870072);
    addMotion(0x8C002B);
    addMotion(0x8C001D);
    addMotion(0x8C002F);
    addMotion(0x8C0031);
    ASSERT_MSG(m_motion.size() == 10, "m_motion_id.size() == NUMBEROF_MOTION", 0x28A);
    CharMotionDataClose(m_charNo);
}

void CPlayer::addMotion(u32 dataNum)
{
    s16 mot = CharMotionCreate(m_charNo, dataNum);
    s16 **pd = &m_motion.m_data;
    s16 *pos = *pd + m_motion.m_size;
    m_motion.insert(pos, 1, mot);
}

void CPlayer::setMotion(int idx, bool loop)
{
    HU3DMODELID mdl = *this;
    s16 *pmot = m_motion.at(idx);
    int mot = (s16)*pmot;
    if (m_motIdx != idx || CharMotionEndCheck(m_charNo)) {
        setAttr(0x40000002);
        CharMotionShiftSet(m_charNo, mot, 0.0f, 16.0f, loop ? 0x40000001 : 0);
        m_motIdx = idx;
        m_motTime = 0.0f;
    }
}

float CPlayer::getMotionTime()
{
    if (CharMotionShiftIDGet(m_charNo) >= 0) {
        return CharMotionShiftTimeGet(m_charNo) - 1.0f;
    }
    return CharMotionTimeGet(m_charNo);
}

void CPlayer::vibrate(int type)
{
    switch (type) {
        case 0:
            if (m_vibTimer.checkExpire()) {
                omVibrate(m_idx, 6, 3, 3);
                int frames = 0x12;
                m_vibTimer.m_tick = frames;
            }
            break;

        case 1:
            omVibrate(m_idx, 0xC, 4, 2);
            break;

        case 2:
            omVibrate(m_idx, 0x18, 0xC, 0);
            break;
    }
}

void CPlayer::playSe(int seId)
{
    HuAudFXPlayPan(seId, fn_1_9930_inl(&m_pos));
}

float CAngleRangeF::step(float target, double rate)
{
    return m_value = wrap(m_value + rate * deltaTo(target));
}

float CAngleRangeF::wrap(float v)
{
    if (v < m_min) {
        return m_max - (float)fmod(m_min - v, m_range);
    }
    if (v >= m_max) {
        return m_min + (float)fmod(v - m_max, m_range);
    }
    return v;
}

u8 **CBlockMap::at(u32 idx)
{
    idx += m_start;
    if (idx >= m_cap) {
        idx -= m_cap;
    }
    return &m_data[idx];
}

static void fn_1_C0B0(CLinkList<CPlayer> *list, void (*func)(CPlayer *))
{
    fn_1_C110(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

static void fn_1_C110(CPlayer *begin, CLinkNodeBase *end, void (*func)(CPlayer *))
{
    while ((CLinkNodeBase *)begin != end) {
        func(begin);
        begin = begin->next();
    }
}

void CByteDequePod::clear()
{
    if (m_map.m_size != 0) {
        u8 **blk = m_map.at(0);
        for (u32 i = 0; i != m_map.m_size - 1; i++) {
            ::operator delete(*blk);
            blk++;
            if (blk == m_map.m_data + m_map.m_cap) {
                blk = m_map.m_data;
            }
        }
    }
}

void CByteDequePod::popFront()
{
    m_start++;
    m_size--;
    if (m_size == 0) {
        u32 n = m_map.m_size - 2;
        while (n != 0) {
            m_map.m_size--;
            u8 **p = m_map.at(m_map.m_size - 1);
            ::operator delete(*p);
            *p = 0;
            n--;
        }
        m_start = m_block >> 1;
    }
}

void CByteDequePod::pushBack(const u8 &val)
{
    if (m_size > 0xFFFFFFFEU) {
        fprintf(&__files[2], "deque::push_back length error\n");
        abort();
    }
    if (m_map.m_size == 0) {
        u8 *none = 0;
        m_map.reserve(2);
        m_map.resize(1, &none);
    }
    if (m_start + m_size == m_block * (m_map.m_size - 1)) {
        // add a block at the back: the map keeps one spare (null) entry after the last block
        u8 *blk = (u8 *)::operator new(m_block);
        if (blk == 0) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        u8 *none = 0;
        *m_map.at(m_map.m_size - 1) = blk;
        m_map.pushBack(&none);
    }
    u32 pos = m_start + m_size;
    u8 *dst;
    if (pos < m_block) {
        dst = *m_map.at(0) + pos;
    }
    else {
        dst = *m_map.at(pos / m_block) + pos % m_block;
    }
    if (dst != 0) {
        *dst = val;
    }
    m_size++;
    while (m_start >= (m_block * 3) >> 1) {
        ::operator delete(*m_map.at(0));
        m_map.popFront();
        m_start -= m_block;
    }
}























CByteDequePod::CByteDequePod(const CByteDequePod &src)
    : m_block(s_block),
    m_map(),
    m_start(0),
    m_size(src.m_size)
{
    if (m_size != 0) {
        u8 *none = 0;
        m_map.reserve(2);
        m_map.resize(1, &none);
        if (m_block < m_size) {
            m_block = m_size;
        }
        u8 *blk = (u8 *)::operator new(m_block);
        if (blk == 0) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        *m_map.at(0) = blk;
        u8 *none2 = 0;
        m_map.pushBack(&none2);
        m_start = (m_block - m_size) >> 1;
        u8 *dst = blk + m_start;
        for (u32 i = 0; i < src.m_size; i++) {
            u32 pos = src.m_start + i;
            *dst = (*((CBlockMap &)src.m_map).at(pos / src.m_block))[pos % src.m_block];
            dst++;
        }
    }
}

CByteDequePod::CByteDequePod(const CByteAlloc &alloc)
    : m_block(s_block),
    m_map(),
    m_start(0),
    m_size(0)
{
}

void CVecS16Pod::reserve(u32 n)
{
    if (n > m_cap) {
        if (n > 0x7FFFFFFF) {
            fprintf(&__files[2], "vector::reserve length error\n");
            abort();
        }
        s16 *old = m_data;
        s16 *mem = (s16 *)::operator new(n * 2);
        if (mem == 0) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        m_data = mem;
        if (old != 0) {
            memcpy(m_data, old, m_size * 2);
            ::operator delete(old);
        }
        m_cap = n;
    }
}

CAngleRangeF::CAngleRangeF(float a, float b, float v)
{
    m_min = MinF(a, b);
    m_max = MaxF(a, b);
    m_range = m_max - m_min;
    m_value = wrap(v);
}

float CAngleRangeF::deltaTo(float target)
{
    return delta(m_value, target);
}

void CBlockMap::popFront()
{
    m_size--;
    m_start++;
    if (m_start >= m_cap) {
        m_start -= m_cap;
    }
}

void CBlockMap::pushBack(u8 **val)
{
    if (m_size == maxSize()) {
        fprintf(&__files[2], "cdeque::push_back length error\n");
        abort();
    }
    if (m_size < m_cap) {
        *at(m_size) = *val;
        m_size++;
        return;
    }
    u32 newCap = m_cap < 1 ? 1 : m_cap;
    if (m_size + 1 > newCap) {
        newCap *= 2;
    }
    u8 **mem = (u8 **)::operator new(newCap * 4);
    if (mem == 0) {
        fprintf(&__files[2], "Memory allocation failure");
        abort();
    }
    mem[m_size] = *val;
    for (u32 i = 0; i < m_size; i++) {
        mem[i] = *at(i);
    }
    if (m_data != 0) {
        ::operator delete(m_data);
    }
    m_data = mem;
    m_size++;
    m_cap = newCap;
    m_start = 0;
}

void CBlockMap::reserve(u32 n)
{
    if (n > maxSize()) {
        fprintf(&__files[2], "cdeque::reserve length error\n");
        abort();
    }
    if (n > m_cap) {
        u8 **mem = (u8 **)::operator new(n * 4);
        if (mem == 0) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        if (m_data != 0) {
            for (u32 i = 0; i < m_size; i++) {
                mem[i] = *at(i);
            }
            ::operator delete(m_data);
        }
        m_cap = n;
        m_data = mem;
        m_start = 0;
    }
}

// NONMATCHING: the original grows with MSL cdeque::insert (EE38) / erases with E944; same result
void CBlockMap::resize(u32 n, u8 **val)
{
    if (n > m_size) {
        while (m_size < n) {
            pushBack(val);
        }
    }
    else if (n < m_size) {
        m_size = n;
    }
}


float CAngleRangeF::delta(float from, float to)
{
    float d = wrap(to) - wrap(from);
    float ad = d < 0.0f ? -d : d;
    float res;
    if (ad < m_range * 0.5f) {
        res = d;
    }
    else {
        int sign;
        if (d < 0.0f) {
            sign = 1;
        }
        else {
            sign = -1;
        }
        res = (m_range - ad) * sign;
    }
    return res;
}

u32 CBlockMap::maxSize()
{
    return 0x3FFFFFFF;
}

const u32 CByteDequePod::s_block = 0x200;
