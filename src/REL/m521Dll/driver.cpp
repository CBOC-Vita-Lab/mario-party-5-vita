#include "REL/m521Dll.h"
#include "game/pad.h"

// VARS OK: proc00, proc01, setNextHand (C060) differ only in DATA/CONST label offsets
// (static PTMFs / data layout).
// NONMATCHING: proc02, proc0e, isOtherHand (C164), AsAI::ctrl (B768), ctor, replaceStep,
// pushStep, draw, ~CDriverAsAI, ~CDriverStack differ via the MSL deque representation
// (CDriverStack is re-implemented; the original deque fns DB10..114DC and B590 are not
// written). Also the same cause: proc03/04/05 (C51C/C790/C9C8: only the pop_back call differs,
// out-of-line DDEC in the original), D0F0/D1F8/D2B0/D9D4/B3CC/B4FC (deque index/push/dtor
// inlining; structdiff shows only deque-field loads and the DB10/DB3C/DFE0 callee).
// getFacing is named fn_1_17578 in the original (player.cpp).

// MSL inline sqrt(double) as in include/math.h (m501_math.h only provides sqrtf)
extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0)
        return 0;
    else if (x)
        return NAN;

    return INFINITY;
}

// the original inlines a one-line CClock position accessor (param copy + result copy temps)
static inline HuVecF *clockPos(m521::CClock *c)
{
    return &c->m_pos;
}

// game_master.cpp globals (bss labels of the original)
extern int lbl_1_bss_A48;
extern u8 lbl_1_bss_A5C;

static int lbl_1_bss_A00;
static int lbl_1_bss_A04;
static int lbl_1_bss_A08;
static int lbl_1_bss_A0C;

struct CTimerInit {
    CTimerInit()
    {
        lbl_1_bss_A00 = 120;
        lbl_1_bss_A04 = 210;
        lbl_1_bss_A08 = 210;
        lbl_1_bss_A0C = 150;
    }
};
static CTimerInit g_timerInit;

static float lbl_1_data_2A8 = 50.0f;

// countdown helper: true on the frame the counter reaches 0
static inline bool Countdown(int &t)
{
    bool done = false;
    if (t > 0) {
        if (--t == 0) {
            done = true;
        }
    }
    return done;
}

#undef ASSERT_LINE
#define ASSERT_LINE(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "driver.cpp", line)))

// level -> frames the AI waits before it reacts (60 at lv 0)
static int CalcWait(float lv)
{
    ASSERT_LINE(lv >= 0 && lv <= 1, 0x4B);
    float t = 1.0f - lv;
    float c;
    float w;
    float a;
    a = CRandom::frandom(1.0f, 6.0f);
    c = a + CRandom::frandom(0.5f, 1.0f);
    w = 60.0f * (t + (c * t));
    return (int)w;
}

void m521::CDriver::update()
{
    m_info.m_x = 0.0f;
    m_info.m_y = 0.0f;
    m_info.m_mag = 0.0f;
    m_info.m_btn = 0;
    ctrl(m_info);
}

m521::CDriverAsPad::CDriverAsPad(int playerNo)
{
    m_player = playerNo;
    m_padNo = GwPlayerConf[playerNo].padNo;
}

void m521::CDriverAsPad::ctrl(INFO &info)
{
    int pad = m_padNo;
    float sx = 0.017857144f * (float)(s8)HuPadStkX[pad];
    float sy = 0.017857144f * (float)(s8)HuPadStkY[pad];
    double x = sin(M_PI * (double)sx * 0.5);
    double y = sin((M_PI * (double)sy) / -2.0);
    double len = sqrt(x * x + y * y);
    if (len > 1.0) {
        double inv = 1.0 / len;
        x *= inv;
        y *= inv;
        len = 1.0;
    }
    info.m_x = (float)x;
    info.m_y = (float)y;
    info.m_mag = (float)len;
    info.m_btn = (HuPadBtnDown[pad] & 0x100) != 0;
}

static void DrawHookNull(HU3DMODEL *model, Mtx *mtx)
{
}

m521::CDriverAsAI::CDriverAsAI(CPlayer *player)
    : m_dbgModel(DrawHookNull)
{
    m_player = player;
    m_timer = 0;
    m_wait = 0;
    m_timer2 = 0;
    m_trace = -1;
    m_dbgModel.setHookData(this);
    m_dbgModel.setLayer(5);
    m_dbgModel.setCamera(1);
    m_hard = 0;
}

m521::CDriverAsAI::~CDriverAsAI()
{
}


void m521::CDriverAsAI::ctrl(INFO &info)
{
    m_frames++;
    if (!lbl_1_bss_A5C) {
        m_wait = lbl_1_bss_A0C;
        return;
    }
    CPlayer *player = m_player;
    CPlayer *partner = player->getPartner();
    int hand = lbl_1_bss_A48;
    hand >>= ((player->m_slot >> 1) & 1);
    hand &= 1;
    hand ^= (player->m_slot & 1);
    m_hand = hand;
    CClock *clock = player->getClock();
    if (!partner->isCPU()) {
        if (m_hard) {
            m_hard = clock->checkSpan(80.0f);
        } else {
            m_hard = clock->checkSpan(40.0f);
        }
    }
    if (!m_hard) {
        if (clock->isEnabled(m_hand)) {
            if (!partner->isCPU() && partner->m_cooldown <= 0) {
                if (player->m_slot < 2) {
                    lbl_1_bss_A48 ^= 1;
                } else {
                    lbl_1_bss_A48 ^= 2;
                }
            }
            return;
        }
        if (partner->isCPU()) {
            if (clock->fixHand(m_hand) != 0) {
                return;
            }
        }
    } else {
        m_hand = 1;
    }
    HuVecF face;
    player->getFacing(&face);
    PSVECScale(&face, &face, 20.0f);
    HuVecF pt;
    PSVECAdd(&player->m_pos, &face, &pt);
    m_hit = clock->checkPush(&pt, &m_hitDir, &m_hitDepth);
    if (m_steps.size() == 0) {
        m_timer = CalcWait(info.m_lv);
        m_angle = player->m_angle;
        pushStep(&CDriverAsAI::proc00);
    }
    CDriverStep *step = m_steps.back();
    (step->m_obj->*step->m_proc)(info);
    if (info.m_mag != 0.0f || !info.m_btn) {
        m_wait = lbl_1_bss_A0C;
    }
    if (Countdown(m_wait)) {
        m_wait = lbl_1_bss_A0C;
        pushStep(&CDriverAsAI::proc04);
    }
}

void m521::CDriverAsAI::proc00(INFO &info)
{
    int a;
    trace(0xA2, "m521::CDriverAsAI::proc00(m521::CDriver::INFO &)");
    if (Countdown(m_timer) || m_timer <= 0) {
        replaceStep(&CDriverAsAI::proc01);
        return;
    }
    int t = m_timer;
    a = t % 360;
    float v = (float)((M_PI * (double)(a * 2)) / 180.0);
    v = (float)(45.0 * sin(v));
    v = v + m_angle;
    CPlayer *p = m_player;
    p->m_angleTo = v;
}

void m521::CDriverAsAI::proc01(INFO &info)
{
    trace(0xB2, "m521::CDriverAsAI::proc01(m521::CDriver::INFO &)");
    CPlayer *player = m_player;
    CClock *clock = player->getClock();
    float dir = (float)clock->swapDir(m_hand);
    float a;
    if (!m_hard) {
        a = 0.5f;
    } else {
        a = 0.8f;
    }
    HuVecF pt;
    clock->getHandPoint(&pt, m_hand, a, 0.5f * (100.0f * dir));
    m_target = pt;
    HuVecF d;
    PSVECSubtract(&pt, &player->m_pos, &d);
    d.y = 0.0f;
    float sq = PSVECSquareMag(&d);
    float lim = lbl_1_data_2A8 * lbl_1_data_2A8;
    if (sq < lim && clock->checkHand(&player->m_pos, m_hand)) {
        setNextHand();
        return;
    }
    PSVECNormalize(&d, &d);
    if (m_hit >= 0 && !m_hard) {
        if (clock->checkHand(&player->m_pos, m_hand) || m_hard) {
            setNextHand();
            return;
        }
        if (m_hitDepth > 0.0f) {
            PSVECScale(&m_hitDir, &m_hitDir, -1.0f);
        }
        m_dir.x = m_hitDir.x;
        m_dir.y = m_hitDir.y;
        m_dir.z = m_hitDir.z;
        m_timer = 6;
        pushStep(&CDriverAsAI::proc0f);
        return;
    }
    info.m_x = d.x;
    info.m_y = d.z;
    info.m_mag = 1.0f;
}

void m521::CDriverAsAI::setNextHand()
{
    CPlayer *player = m_player;
    CClock *clock = player->getClock();
    replaceStep(&CDriverAsAI::proc02);
    clock->getHandDir(&m_dir, m_hand);
    float s = (float)-clock->swapDir(m_hand);
    PSVECScale(&m_dir, &m_dir, s);
    pushStep(&CDriverAsAI::proc0e);
}

bool m521::CDriverAsAI::isOtherHand()
{
    CPlayer *player = m_player;
    CClock *clock = player->getClock();
    HuVecF face;
    player->getFacing(&face);
    PSVECScale(&face, &face, 20.0f);
    HuVecF pt;
    PSVECAdd(&player->m_pos, &face, &pt);
    float depth;
    int hit = clock->checkPush(&pt, &m_hitDir, &depth);
    bool other = false;
    if (hit >= 0 && hit != m_hand) {
        other = true;
    }
    return other;
}

void m521::CDriverAsAI::proc02(INFO &info)
{
    trace(0x103, "m521::CDriverAsAI::proc02(m521::CDriver::INFO &)");
    CPlayer *player = m_player;
    CClock *clock = player->getClock();
    if (!clock->checkHand(&player->m_pos, m_hand)) {
        while (m_steps.size() != 0) {
            m_steps.pop_back();
        }
        return;
    }
    bool other = isOtherHand();
    if (other && !m_hard) {
        replaceStep(&CDriverAsAI::proc01);
        HuVecF pt;
        clock->getHandPoint(&pt, m_hand, 1.0f, 0.0f);
        PSVECSubtract(&pt, &player->m_pos, &m_dir);
        m_dir.y = 0.0f;
        PSVECNormalize(&m_dir, &m_dir);
        pushStep(&CDriverAsAI::proc0e);
        pushStep(&CDriverAsAI::proc05);
        return;
    }
    float dir = (float)clock->swapDir(m_hand);
    if (!m_hard) {
        float len;
        if (m_hand == 0) {
            len = 200.0f;
        } else {
            len = 250.0f;
        }
        approach(info, (int)-dir, len);
        if (clock->isEnabled(m_hand)) {
            while (m_steps.size() != 0) {
                m_steps.pop_back();
            }
        }
    } else {
        approach(info, (int)-dir, 280.0f);
    }
}

// moves around the clock centre (tangent) while correcting the distance towards len
void m521::CDriverAsAI::approach(INFO &info, int dir, float len)
{
    CPlayer *player = m_player;
    HuVecF d;
    PSVECSubtract(&player->m_pos, clockPos(player->getClock()), &d);
    float dist = sqrt(PSVECSquareMag(&d));
    PSVECNormalize(&d, &d);
    d.y = 0.0f;
    HuVecF up;
    up.x = 0.0f;
    up.y = (float)dir;
    up.z = 0.0f;
    HuVecF tangent;
    PSVECCrossProduct(&d, &up, &tangent);
    float diff = len - dist;
    float tmp;
    if (diff < -0.1f) {
        tmp = -0.1f;
    } else if (diff > 0.1f) {
        tmp = 0.1f;
    } else {
        tmp = diff;
    }
    diff = tmp;
    PSVECScale(&d, &d, diff);
    PSVECAdd(&d, &tangent, &tangent);
    PSVECNormalize(&tangent, &tangent);
    info.m_x = tangent.x;
    info.m_y = tangent.z;
    info.m_mag = 1.0f;
}

// walk back towards the clock until the distance gets below the limit
void m521::CDriverAsAI::proc03(INFO &info)
{
    if (Countdown(m_timer2) || m_timer2 <= 0) {
        m_steps.pop_back();
    }
    CPlayer *player = m_player;
    HuVecF d;
    PSVECSubtract(&player->m_pos, clockPos(player->getClock()), &d);
    d.y = 0.0f;
    float len = sqrt(PSVECSquareMag(&d));
    if (!(len <= 120.0)) {
        PSVECNormalize(&d, &d);
        info.m_x = -d.x;
        info.m_y = -d.z;
        info.m_mag = 1.0f;
    }
}

void m521::CDriverAsAI::proc04(INFO &info)
{
    CPlayer *player = m_player;
    HuVecF d;
    PSVECSubtract(&player->m_pos, clockPos(player->getClock()), &d);
    d.y = 0.0f;
    float len = sqrt(PSVECSquareMag(&d));
    PSVECNormalize(&d, &d);
    if (len <= 120.0) {
        m_steps.pop_back();
        return;
    }
    info.m_x = -d.x;
    info.m_y = -d.z;
    info.m_mag = 1.0f;
}

void m521::CDriverAsAI::proc05(INFO &info)
{
    CPlayer *player = m_player;
    HuVecF d;
    PSVECSubtract(&player->m_pos, clockPos(player->getClock()), &d);
    d.y = 0.0f;
    float len = sqrt(PSVECSquareMag(&d));
    PSVECNormalize(&d, &d);
    if (len >= 300.0f) {
        m_steps.pop_back();
        return;
    }
    info.m_x = d.x;
    info.m_y = d.z;
    info.m_mag = 1.0f;
}

void m521::CDriverAsAI::proc0e(INFO &info)
{
    trace(0x173, "m521::CDriverAsAI::proc0e(m521::CDriver::INFO &)");
    HuVecF face;
    CPlayer *player = m_player;
    player->getFacing(&face);
    float dot = PSVECDotProduct(&m_dir, &face);
    if (dot >= 0.9f) {
        m_steps.pop_back();
        m_frames = 0;
        return;
    }
    info.m_x = m_dir.x;
    info.m_y = m_dir.z;
    info.m_mag = 0.8f;
}

void m521::CDriverAsAI::proc0f(INFO &info)
{
    trace(0x184, "m521::CDriverAsAI::proc0f(m521::CDriver::INFO &)");
    m_dir.y = 0.0f;
    float mag = PSVECMag(&m_dir);
    if (0.0 == mag) {
        m_dir.x = 1.0f;
    } else {
        PSVECNormalize(&m_dir, &m_dir);
    }
    info.m_x = m_dir.x;
    info.m_y = m_dir.z;
    info.m_mag = 1.0f;
    if (Countdown(m_timer)) {
        info.m_btn = 1;
        popStep();
        return;
    }
}

// overwrite the step on top (push when empty)
void m521::CDriverAsAI::replaceStep(CDriverProc proc)
{
    if (m_steps.size() == 0) {
        pushStep(proc);
        return;
    }
    CDriverStep *top = m_steps.back();
    top->m_proc = proc;
}

void m521::CDriverAsAI::pushStep(CDriverProc proc)
{
    CDriverStep step;
    step.m_obj = this;
    step.m_proc = proc;
    m_steps.push_back(&step);
}

void m521::CDriverAsAI::popStep()
{
    m_steps.pop_back();
}

void m521::CDriverStack::pop_back()
{
    m_size--;
}

void m521::CDriverAsAI::trace(int line, const char *name)
{
    if (m_trace != line) {
        m_trace = line;
    }
}

void m521::CDriverStack::push_back(CDriverStep *step)
{
    if (m_size == m_cap) {
        u32 newCap = (m_cap == 0) ? 8 : m_cap * 2;
        CDriverStep *buf = (CDriverStep *)::operator new(newCap * sizeof(CDriverStep));
        if (m_buf) {
            memcpy(buf, m_buf, m_size * sizeof(CDriverStep));
            ::operator delete(m_buf);
        }
        m_buf = buf;
        m_cap = newCap;
    }
    m_buf[m_size] = *step;
    m_size++;
}

// debug draw of the AI target and direction (the model hook that would call this is the empty DrawHookNull)
void m521::CDriverAsAI::draw(Mtx mtx)
{
    GXLoadPosMtxImm(mtx, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(0, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetAlphaUpdate(1);
    GXSetLineWidth(30, GX_TO_ZERO);
    CPlayer *player = m_player;
    HuVecF *p = &player->m_pos;
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
    GXPosition3f32(m_target.x, m_target.y, m_target.z);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
    GXPosition3f32(p->x, p->y, p->z);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
    HuVecF end;
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
    PSVECScale(&m_hitDir, &end, 300.0f);
    PSVECAdd(p, &end, &end);
    GXPosition3f32(end.x, end.y, end.z);
    GXColor4u8(0xFF, 0x00, 0x00, 0xFF);
    GXPosition3f32(p->x, p->y, p->z);
    GXColor4u8(0xFF, 0x00, 0x00, 0xFF);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
    CDriver::INFO *pinfo = &player->m_driver->m_info;
    HuVecF dir;
    dir.x = pinfo->m_x;
    dir.y = 0.0f;
    dir.z = pinfo->m_y;
    PSVECScale(&dir, &dir, 300.0f * pinfo->m_mag);
    PSVECAdd(p, &dir, &dir);
    GXPosition3f32(dir.x, dir.y, dir.z);
    GXColor4u8(0xFF, 0x00, 0xFF, 0xC0);
    GXPosition3f32(p->x, p->y, p->z);
    GXColor4u8(0xFF, 0x00, 0xFF, 0xC0);
}
