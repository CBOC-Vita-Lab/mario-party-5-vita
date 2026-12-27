// structdiff triage (m532r, 2026-12-19): fn_1_CB30, fn_1_CD5C, fn_1_CDE8, fn_1_D178 DIFF = only DATA/CONST symbol noise
// (vtable / singleton / s_objectList labels). fn_1_DC78 (updateFinish): the original evaluates t*1.0 without folding, ours
// folds it to t (same value); stack/FPR layout differs, logic equal.
// NONMATCHING: ctor (fn_1_CB30), set_phase (D048), on_update (D0DC), draw (D1EC), setupGX (D238), CScoreIcon::init (D398),
// CScoreIcon::draw (D4B0), CScoreTeam::init (D71C), setAnims (D924), finish (DBA4), updateFinish (DC78), draw (DDDC):
// logic follows the asm; remaining differences are register allocation / constant-load order / how the
// original inlines the icon helpers (sizes differ so check.py cannot pair them).
#define private public // CTickTimer::m_tick is read directly by the original code
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "game/gamemes.h"
#include "REL/m532Dll.h"
#include <dolphin/gx.h>

// TODO(shared header): include/dolphin/gx/GXGeometry.h lacks GXSetVtxAttrFmtv
extern "C" void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);

static CTickTimer lbl_1_bss_A58(300);
static CTickTimer lbl_1_bss_A5C(60);
static CTickTimer lbl_1_bss_A60(30);
static CTickTimer lbl_1_bss_A64(12);

static const int scoreAnimIds[3] = { 0x5A0015, 0x5A0016, 0x5A0017 };

static const GXVtxDescList scoreVtxDesc[3] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};

static const GXVtxAttrFmtList scoreVtxAttr[3] = {
    { GX_VA_POS, GX_POS_XY, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

static const GXColor scoreColor = { 0, 0, 0, 0 };

m532::CScoreMan::CScoreMan()
    : m_active(0),
    m_tween(0, 0.0f)
{
    int grp;
    int func;

    for (int i = 0; i < 3; i++) {
        m_anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(scoreAnimIds[i], 0x10000000, HEAP_MODEL));
    }
    grp = HuSprGrpCreate(1);
    func = HuSprFuncCreate(sprFunc, 99);
    HuSprGrpMemberSet(grp, 0, func);
    m_team[0].init(60.0f, 60.0f, 250, 0, 30);
    m_team[1].init(516.0f, 60.0f, 0, 50, 250);
    m_team[0].setAnims(m_anim[1], m_anim[0]);
    m_team[1].setAnims(m_anim[2], m_anim[0]);
}

m532::CScoreMan::~CScoreMan()
{
}

void m532::CScoreMan::addPoint(int team)
{
    m_team[team].add();
}

int m532::CScoreMan::getPoint(int team)
{
    return m_team[team].getCount();
}

void m532::CScoreMan::finish()
{
    m_team[0].finish();
    m_team[1].finish();
}

// Returns 0/1 = winning team, 2 = draw, 3 = nobody scored, -1 = undecided
int m532::CScoreMan::judge(int round)
{
    int a = m_team[0].getCount();
    int b = m_team[1].getCount();
    if (a >= 3 && b < 3) {
        return 0;
    }
    if (a < 3 && b >= 3) {
        return 1;
    }
    if (a >= 3 && b >= 3) {
        return 2;
    }
    if (round < 5) {
        return -1;
    }
    if (a > b) {
        return 0;
    }
    if (a < b) {
        return 1;
    }
    if (a <= 0) {
        return 3;
    }
    return 2;
}

void m532::CScoreMan::set_phase(int phase)
{
    switch (phase) {
        case 2:
            m_active = 1;
            m_tween.reset(1.0f, lbl_1_bss_A64.m_tick);
            m_phaseBit &= ~(1 << phase);
            break;

        default:
            m_phaseBit &= ~(1 << phase);
            break;
    }
}

void m532::CScoreMan::on_update()
{
    if (m_active) {
        if (m_tween.m_cur <= m_tween.m_dur) {
            float alpha = m_tween.getVal();
            m_team[0].setAlpha(alpha);
            m_team[1].setAlpha(alpha);
            m_tween.update();
        }
        m_team[0].updateFinish();
        m_team[1].updateFinish();
    }
}

void m532::CScoreMan::sprFunc(HUSPRITE *spr)
{
    CScoreMan::GetSingletonPtr()->draw();
}

void m532::CScoreMan::draw()
{
    if (m_active) {
        setupGX();
        m_team[0].draw();
        m_team[1].draw();
    }
}

void m532::CScoreMan::setupGX()
{
    Mtx mtx;

    PSMTXIdentity(mtx);
    MtxPtr pm = mtx;
    GXLoadPosMtxImm(pm, 0);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)scoreVtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)scoreVtxAttr);
}

void m532::CScoreIcon::init(ANIMDATA *anim)
{
    m_anim = anim;
    m_halfW = (double)anim->bmp->sizeX * 0.5;
    m_halfH = (double)anim->bmp->sizeY * 0.5;
}

void m532::CScoreIcon::setPos(float x, float y)
{
    m_x = x;
    m_y = y;
}

void m532::CScoreIcon::setScale(float scale)
{
    m_scale = scale;
}

void m532::CScoreIcon::setAlpha(float alpha)
{
    float a;
    if (alpha < 0.0f) {
        a = 0.0f;
    } else if (alpha > 1.0f) {
        a = 1.0f;
    } else {
        a = alpha;
    }
    m_alpha = a;
}

void m532::CScoreIcon::draw()
{
    float w;
    float h;
    float x0;
    float x1;
    float y0;
    float y1;

    if (m_alpha <= 0.0f) {
        return;
    }
    HuSprTexLoad(m_anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXColor color = scoreColor;
    color.a = (u8)(255.0f * m_alpha);
    GXSetTevColor(GX_TEVREG0, color);
    w = m_scale * m_halfW;
    h = m_scale * m_halfH;
    x0 = m_x - w;
    x1 = m_x + w;
    y0 = m_y - h;
    y1 = m_y + h;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition2f32(x0, y0);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2f32(x1, y0);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(x1, y1);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition2f32(x0, y1);
    GXTexCoord2f32(0.0f, 1.0f);
}

void m532::CScoreTeam::init(float x, float y, u8 r, u8 g, u8 b)
{
    m_win = MgScoreWinCreate(88, 40);
    MgScoreWinPosSet(m_win, x, y);
    MgScoreWinColorSet(m_win, r, g, b);
    MgScoreWinTPLvlSet(m_win, 0.0f);
    MgScoreWinDispSet(m_win, 1);
    for (int i = 0; i < 3; i++) {
        float px = (float)((double)x + 24.0 * ((double)i - 1.0));
        m_empty[i].setPos(px, y);
        m_empty[i].setAlpha(0.0f);
        m_empty[i].setScale(1.0f);
        m_hit[i].setPos(px, y);
        m_hit[i].setAlpha(0.0f);
        m_hit[i].setScale(3.0f);
    }
    m_count = 0;
    m_shown = 0;
}

void m532::CScoreTeam::setAnims(ANIMDATA *empty, ANIMDATA *hit)
{
    for (int i = 0; i < 3; i++) {
        m_empty[i].init(empty);
        m_hit[i].init(hit);
    }
}

void m532::CScoreTeam::setAlpha(float alpha)
{
    MgScoreWinTPLvlSet(m_win, 0.7f * alpha);
    for (int i = 0; i < 3; i++) {
        m_empty[i].setAlpha(alpha);
    }
}

void m532::CScoreTeam::add()
{
    if (m_count < 3) {
        m_count++;
    }
}

int m532::CScoreTeam::getCount()
{
    return m_count;
}

void m532::CScoreTeam::finish()
{
    if (m_shown < m_count) {
        m_shown = m_count;
        // ORIGINAL BUG(?): the original loops to m_shown - 2 (asm: subi r0, r3, 2), so the last two hit icons are not set to
        // alpha/scale 1 here. It only under-iterates (never indexes out of bounds), so no TARGET_PC guard is needed.
        for (int i = 0; i < m_shown - 2; i++) {
            CScoreIcon *icon = &m_hit[i];
            float a = 1.0f;
            icon->m_alpha = a;
            icon->m_scale = 1.0f;
        }
        m_tween.start(0.0f, 1.0f, lbl_1_bss_A60.m_tick);
    }
}

void m532::CScoreTeam::updateFinish()
{
    if (m_shown > 0 && m_tween.m_cur <= m_tween.m_dur) {
        float t = m_tween.getVal();
        float s = (1.0 - t) * 4.0 + 1.0 * t;
        m_hit[m_shown - 1].setAlphaScale(t, s);
        m_tween.update();
    }
}

void m532::CScoreTeam::draw()
{
#ifdef TARGET_PC
    /* 16:9: the icons are drawn at sprite coordinates of their own: they follow their window */
    Mtx mtx;
    PSMTXIdentity(mtx);
    mtx[0][3] = PortWsGroupShift(m_win);
    GXLoadPosMtxImm(mtx, 0);
#endif
    for (int i = 0; i < 3; i++) {
        m_empty[i].draw();
    }
    for (int i = 0; i < m_shown; i++) {
        m_hit[i].draw();
    }
}

float m532::CScoreTween::update()
{
    float v = m_val;
    if (m_cur <= m_dur) {
        double n = (double)(m_cur = m_cur + 1);
        double t = n / (double)(m_dur + 1);
        v = (float)((double)m_from * (1.0 - t) + (double)m_to * t);
        m_val = v;
    }
    return v;
}

void m532::CScoreTween::reset(float to, int dur)
{
    start(m_val, to, dur);
}

void m532::CScoreTween::start(float from, float to, int dur)
{
    m_dur = dur;
    m_cur = 0;
    if (dur == 0) {
        m_val = to;
        m_from = to;
        m_to = to;
        return;
    }
    m_val = from;
    m_from = from;
    m_to = to;
}
