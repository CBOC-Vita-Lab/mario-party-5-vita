#include "REL/m531Dll.h"

#define _MATH_H
extern "C" {
double atan2(double, double);
#include "game/audio.h"
#include "game/charman.h"
#include "game/gamemes.h"
#include "game/wipe.h"
}

// by-value getters nested twice: the original passes each result through two stack temporaries
static inline int passInt1(int v)
{
    return v;
}
static inline s16 passShort1(s16 v)
{
    return v;
}
static inline int playerIdx(CPlayer *p)
{
    return passInt1(p->m_idx);
}
static inline s16 playerChar(CPlayer *p)
{
    return passShort1(p->m_charNo);
}

// ---- tables
static const float lbl_1_rodata_26C[10] = { 3.279f, 2531.566f, 1651.557f, 3.279f, -570.875f, 28.275f, 0.0f, 25.0f, 20.0f, 32768.0f };
static const HuVecF lbl_1_rodata_254[2] = { { -325.0f, 300.0f, 1000.0f }, { -325.0f, 0.0f, -250.0f } };
struct CVecW {
    int x, y, z;
};
static const CVecW lbl_1_rodata_2A0 = { 0, 0x3F800000, 0 };

// ---- CFlowCamera: fixed camera that swoops from the intro view to the play view
void CFlowCamera::ObjFunc0(OMOBJ *obj)
{
    CFlowCamera *cam = (CFlowCamera *)obj->data;
    cam->on_intro();
}

void CFlowCamera::ObjFunc1(OMOBJ *obj)
{
    CFlowCamera *cam = (CFlowCamera *)obj->data;
    cam->on_follow();
}

CFlowCamera::CFlowCamera(OMOBJMAN *objman)
{
    m_objman = objman;
    m_tick = 0;
    m_angle = 0.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, lbl_1_rodata_26C[7], lbl_1_rodata_26C[8], lbl_1_rodata_26C[9], 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    m_obj = omAddObjEx(objman, 1, 0, 0, -1, CFlowCamera::ObjFunc0);
    m_obj->data = this;
    HuVecF up = *(HuVecF *)&lbl_1_rodata_2A0;
    m_pos.x = -325.0f;
    m_pos.y = lbl_1_rodata_254[0].y;
    m_pos.z = lbl_1_rodata_254[0].z;
    m_up = up;
    m_target.x = lbl_1_rodata_254[1].x;
    m_target.y = lbl_1_rodata_254[1].y;
    m_target.z = lbl_1_rodata_254[1].z;
    Hu3DCameraPosSetV(1, (HuVecF *)&lbl_1_rodata_254[0], &up, (HuVecF *)&lbl_1_rodata_254[1]);
    m_nextPos.x = -325.0f;
    m_nextPos.y = lbl_1_rodata_254[0].y;
    m_nextPos.z = lbl_1_rodata_254[0].z;
    m_nextTarget.x = lbl_1_rodata_254[1].x;
    m_nextTarget.y = lbl_1_rodata_254[1].y;
    m_nextTarget.z = lbl_1_rodata_254[1].z;
}

CFlowCamera::~CFlowCamera()
{
    m_obj->data = NULL;
    omDelObjEx(m_objman, m_obj);
}

void CFlowCamera::on_intro()
{
    float unused = 30.0f;
    HuVecF *pos = &m_pos;
    HuVecF *up = &m_up;
    HuVecF *target = &m_target;
    Hu3DCameraPosSetV(1, pos, up, target);
    m_tick++;
    if (m_tick >= 180) {
        m_nextTarget.x = lbl_1_rodata_26C[3];
        m_nextTarget.y = lbl_1_rodata_26C[4];
        m_nextTarget.z = lbl_1_rodata_26C[5];
        m_nextPos.x = 3.279f;
        m_nextPos.y = lbl_1_rodata_26C[1];
        m_nextPos.z = lbl_1_rodata_26C[2];
        m_obj->objFunc = CFlowCamera::ObjFunc1;
    }
}

void CFlowCamera::on_follow()
{
    float div = 30.0f;
    HuVecF *pos = &m_pos;
    HuVecF *up = &m_up;
    HuVecF *target = &m_target;
    pos->x += (m_nextPos.x - pos->x) / div;
    pos->y += (m_nextPos.y - pos->y) / div;
    pos->z += (m_nextPos.z - pos->z) / div;
    target->x += (m_nextTarget.x - target->x) / div;
    target->y += (m_nextTarget.y - target->y) / div;
    target->z += (m_nextTarget.z - target->z) / div;
    Hu3DCameraPosSetV(1, pos, up, target);
    calcAngle();
}

void CFlowCamera::calcAngle()
{
    HuVecF d;
    PSVECSubtract(&m_pos, &m_target, &d);
    m_angle = 180.0 * (atan2((double)d.x, (double)d.z) / 3.141592653589793);
}

// ---- sort helpers (MSL std::sort on 4 words, introsort step); declared first, defined below
struct CSortLess { // empty functor class (size 1), like std::less
};
struct CSortPivot {
    CSortLess lt; // empty comparator object (1 byte, copied from an uninitialised local)
    u32 *p;
    CSortPivot(const CSortLess &l, u32 *pp) : lt(l) { p = pp; }
    CSortPivot(const CSortPivot &o) : lt(o.lt) { p = o.p; }
    // functor: x < *pivot (the original's inlined compare keeps the bool in stack temps)
    u8 operator()(const u32 &x)
    {
        u32 *pp = p;
        u8 r = x < *pp;
        return r;
    }
    // reversed compare: *pivot < x
    u8 rev(const u32 &x)
    {
        u32 *pp = p;
        u8 r = *pp < x;
        return r;
    }
    // x <= *pivot
    u8 ge(const u32 &x)
    {
        return !rev(x);
    }
};
static void fn_1_4BFC(u32 *first, u32 *last);
static void fn_1_4E60(u32 *a, u32 *b, u32 *c);
static u32 *fn_1_4F58(u32 *first, u32 *last, CSortPivot cmp);
static u32 *fn_1_5264(u32 *first, u32 *last, CSortPivot cmp);
static void fn_1_562C(u32 *first, u32 *last);
static u8 fn_1_4A18(CFlow *flow, int timeLeft);

// ---- team order sorting statics (tiny struct used by the player ordering code)
struct CFlowColor {
    int v;
    CFlowColor(int x) { v = x; }
};

// NONMATCHING: 0x170 vs 0x15c; original inlines CGameBase dtor (inline in header breaks object_setup .data).
// 19 Dec mu_07: also tried `inline CGameBase::~CGameBase() {}` local to flow.cpp: dtor goes 93.5% -> 97.8% but the unit's
// .data drops 97.1% -> 0% (CGameBase vtable is then emitted in flow.o), so it was reverted.
CFlow::~CFlow()
{
    int i;
    for (i = 0; i < 4; i++) {
        delete m_player[i];
    }
    delete m_intro;
    delete m_camera;
    delete m_cleanMan;
    delete m_objMan;
    delete m_score;
}

static void fn_1_33D4() {}

static const CMotionInfo lbl_1_rodata_50[12] = {
    { 0x008C0000, 0x40000001, 8.0f },
    { 0x008C0001, 0x40000001, 8.0f },
    { 0x008C0002, 0x40000001, 8.0f },
    { 0x008C0003, 0, 8.0f },
    { 0x008C0004, 0, 8.0f },
    { 0x008C0009, 0, 8.0f },
    { 0x008C0010, 0, 8.0f },
    { 0x008C0011, 0, 8.0f },
    { 0x008C0006, 0, 1.0f },
    { 0x008C0007, 0, 1.0f },
    { 0x008C0029, 0x40000001, 8.0f },
    { 0x008C004D, 0x40000001, 8.0f },
};
static const CMotionInfo lbl_1_rodata_E0[5] = {
    { 0x0059000F, 0x40000001, 8.0f },
    { 0x0059000F, 0x40000001, 8.0f },
    { 0x0059000F, 0x40000001, 8.0f },
    { 0x0059000F, 0x40000001, 8.0f },
    { 0x0059000F, 0x40000001, 8.0f },
};
struct CStartPose {
    float x, y, z, rx, ry, rz;
};
static const CStartPose lbl_1_rodata_14C[4] = {
    { -450.0f, 1000.0f, -130.0f, 0.0f, 0.0f, 0.0f },
    { -200.0f, 1000.0f, 560.0f, 0.0f, 180.0f, 0.0f },
    { 200.0f, 1000.0f, 560.0f, 0.0f, 180.0f, 0.0f },
    { 450.0f, 1000.0f, -130.0f, 0.0f, 0.0f, 0.0f },
};
static const CStartPose lbl_1_rodata_1AC[4] = {
    { -420.0f, 10.0f, 560.0f, 0.0f, 180.0f, 0.0f },
    { -230.0f, 10.0f, 560.0f, 0.0f, 180.0f, 0.0f },
    { 230.0f, 10.0f, 560.0f, 0.0f, 180.0f, 0.0f },
    { 420.0f, 10.0f, 560.0f, 0.0f, 180.0f, 0.0f },
};
static const float lbl_1_rodata_20C[6] = { 0.0f, 300.0f, 2800.0f, 0.0f, 100.0f, 600.0f };
static const float lbl_1_rodata_224[6] = { -825.0f, 900.0f, 2600.0f, -325.0f, -100.0f, 600.0f };
static const float lbl_1_rodata_23C[6] = { 825.0f, 900.0f, 2600.0f, 325.0f, -100.0f, 600.0f };
static const HuVecF lbl_1_rodata_294 = { -4425.815f, 6717.712f, 5071.9f };
static const CVecW lbl_1_rodata_2D8 = { 0, 0x432B028F, 0x43EAECCD };
static const CVecW lbl_1_rodata_2E4 = { 0, (int)0xBF2E147B, (int)0xBF70A3D7 };
static const GXColor lbl_1_rodata_2F0 = { 0xFF, 0xFF, 0xFF, 0xFF };
static const CVecW lbl_1_rodata_2F4 = { 0, 0x3F800000, 0 };
static const CVecW lbl_1_rodata_300 = { 0, 0, 0 };
static const CVecW lbl_1_rodata_30C = { (int)0xC42F0000, 0x3E99999A, (int)0xC3480000 };
static const CVecW lbl_1_rodata_338 = { 0, 0, 0 };

// NONMATCHING: 0x83c vs 0x830; original inlines CFlowCamera ctor with 3-level stack pointer copies.
void CFlow::on_phase0()
{
    int i, j;
    u32 order[4];
    HuVecF shadowPos;
    HuVecF lightPos, lightDir, shadowUp, shadowTarget, introPos;
    GXColor lightCol;
    HU3DLIGHTID light;
    CCleanMan *clean;

    Hu3DBGColorSet(0x1D, 0x80, 0xFD);
    m_camera = new CFlowCamera(m_objman);
    *(CVecW *)&lightPos = lbl_1_rodata_2D8;
    *(CVecW *)&lightDir = lbl_1_rodata_2E4;
    lightCol = lbl_1_rodata_2F0;
    PSVECNormalize(&lightDir, &lightDir);
    light = Hu3DGLightCreateV(&lightPos, &lightDir, &lightCol);
    Hu3DGLightInfinitytSet(light);
    Hu3DGLightStaticSet(light, 1);
    Hu3DShadowCreate(lbl_1_rodata_26C[7], lbl_1_rodata_26C[8], lbl_1_rodata_26C[9]);
    Hu3DShadowTPLvlSet(0.2f);
    *(CVecW *)&shadowUp = lbl_1_rodata_2F4;
    *(CVecW *)&shadowTarget = lbl_1_rodata_300;
    PSVECNormalize((HuVecF *)&lbl_1_rodata_294, &shadowPos);
    PSVECScale(&shadowPos, &shadowPos, 3400.0f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    m_objMan = new CObjMan(m_objman);
    m_cleanMan = new CCleanMan(m_objman);
    for (i = 0; i < 4; i++) {
        order[i] = i | (GwPlayerConf[i].grp << 16);
    }
    fn_1_4BFC(&order[0], &order[4]);
    for (i = 0; i < 4; i++) {
        int playerNo = order[i] & 3;
        CClean *clean = m_cleanMan->getObj(i / 2);
        CPlayer *p = new CPlayer(this, clean, (CMotionInfo *)lbl_1_rodata_50, 12, (s16)playerNo, i);
        p->m_pos.x = lbl_1_rodata_14C[i].x;
        p->m_pos.y = lbl_1_rodata_14C[i].y;
        p->m_pos.z = lbl_1_rodata_14C[i].z;
        p->m_unk6C[0] = lbl_1_rodata_14C[i].x;
        p->m_unk6C[1] = lbl_1_rodata_14C[i].y;
        p->m_unk6C[2] = lbl_1_rodata_14C[i].z;
        p->m_unk6C[3] = lbl_1_rodata_1AC[i].x;
        p->m_unk6C[4] = lbl_1_rodata_1AC[i].y;
        p->m_unk6C[5] = lbl_1_rodata_1AC[i].z;
        p->m_rot.x = lbl_1_rodata_14C[i].rx;
        p->m_rot.y = lbl_1_rodata_14C[i].ry;
        p->m_rot.z = lbl_1_rodata_14C[i].rz;
        m_player[playerNo] = p;
    }
    *(CVecW *)&introPos = lbl_1_rodata_30C;
    m_intro = new CPlayerIntro(m_objman, (CMotionInfo *)lbl_1_rodata_E0, 5, 0x59000E);
    m_intro->m_pos = introPos;
    WipeCreate(1, 5, 0x3C);
    m_mesStart = -1;
    m_mesFinish = -1;
    m_mesResult = -1;
    m_tick = 0;
    m_winner = -1;
    m_mode = -1;
    m_score = new CScore(m_objman);
    m_score->hide();
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 5; j++) {
            m_unk54[i][j] = 0.0f;
            m_unk11C[i][j] = 0.0f;
        }
    }
    m_ratio[0] = 0.0f;
    m_ratio[1] = 0.0f;
    m_bgm = HuAudBGMPlay(0x32);
    SetPhase(1);
}

void CFlow::on_phase1()
{
    if (WipeCheckEnd() == 0) {
        m_tick++;
        if (m_tick >= 180) {
            m_tick = 0;
            m_mesStart = GameMesCreate(2, 0);
            SetPhase(2);
        }
    }
}

void CFlow::on_phase2()
{
    int i;
    if (GameMesStatGet(m_mesStart) == 0) {
        GameMesDispSet(m_mesStart, 2, -1);
        m_timer.setParam(0xE10, 0, 0);
        m_timer.setModeOn(1);
        for (i = 0; i < 4; i++) {
            m_player[i]->startPlayObj();
        }
        delete m_intro;
        m_intro = NULL;
        SetPhase(3);
    }
}

void CFlow::on_phase3()
{
    int i, j, k;
    CPlayer *p1;
    CPlayer *p2;
    int c;
    CClean *clean;
    CClean *cl2;
    int q;
    int a, b;
    HuVecF *pp;
    int t;
    for (i = 0; i < 4; i++) {
        p1 = m_player[i];
        a = p1->m_idx;
        b = a;
        c = b;
        clean = m_cleanMan->getObj(c / 2);
        p2 = m_player[i];
        HuVecF pos = p2->m_front;
        pp = &pos;
        clean->wipe(pp, 130.0f);
    }
    t = m_timer.getValue();
    if (fn_1_4A18(this, t) || m_timer.checkDone()) {
        if (m_mode == 1) {
            m_timer.setModeOff();
        }
        for (j = 0; j < 2; j++) {
            cl2 = m_cleanMan->getObj(j);
            q = (int)(100.0f * cl2->getRatio());
            m_ratio[j] = (float)q;
        }
        m_mesFinish = GameMesCreate(2, 1);
        m_timer.stop();
        for (k = 0; k < 4; k++) {
            m_player[k]->startFinishObj();
        }
        m_step = 0;
        m_tick = 0;
        HuAudSStreamFadeOut(m_bgm, 100);
        SetPhase(4);
    }
}

void CFlow::on_phase4()
{
    CFlowCamera *c1;
    CFlowCamera *c2;
    int j;
    int i;
    u8 ready;
    CPlayer *pl;
    CScore *sc;
    int v;
    switch (m_step) {
    case 0:
        if (GameMesStatGet(m_mesFinish) != 0) {
            break;
        }
        GameMesDispSet(m_mesFinish, 2, -1);
        c1 = m_camera;
        c1->m_nextPos.x = 0.0f;
        c1->m_nextPos.y = lbl_1_rodata_20C[1];
        c1->m_nextPos.z = lbl_1_rodata_20C[2];
        c2 = m_camera;
        c2->m_nextTarget.x = lbl_1_rodata_20C[3];
        c2->m_nextTarget.y = lbl_1_rodata_20C[4];
        c2->m_nextTarget.z = lbl_1_rodata_20C[5];
        m_step++;
    case 1:
        ready = 1;
        for (i = 0; i < 4; i++) {
            pl = m_player[i];
            if ((unsigned int)(u8)pl->m_flag55 == 0) {
                ready = 0;
            }
        }
        if (ready == 0) {
            break;
        }
        if (m_mode == 0) {
            m_score->show();
            HuAudFXPlay(0x1D);
            m_step++;
        } else {
            m_step = -1;
        }
    case 2:
        if (++m_tick < 90.0) {
            break;
        }
        for (j = 0; j < 2; j++) {
            v = (int)m_ratio[j];
            m_score->setValue(j, v);
        }
        sc = m_score;
        sc->m_stop = 1;
        m_tick = 0;
        if (m_mode == 0) {
            HuAudFXPlay(0x1E);
        }
        m_step++;
    case 3:
        if (++m_tick < 90.0) {
            break;
        }
        m_step++;
    default:
        m_step = 0;
        m_tick = 0;
        SetPhase(5);
        break;
    }
}

// NONMATCHING: 0x77c vs 0x730; logic equivalent, by-value copy hop counts of player idx/charNo differ.
void CFlow::on_phase5()
{
    int i, n;
    int winner[2];
    s16 chars[4];
    switch (m_step) {
    case 0:
        if (GameMesStatGet(m_mesFinish) != 0) {
            break;
        }
        GameMesDispSet(m_mesFinish, 2, -1);
        if (m_winner != -1) {
            CPlayer *pa;
            CPlayer *pb;
            CPlayer *q0;
            CPlayer *q1;
            n = 0;
            for (i = 0; i < 4; i++) {
                if (m_winner == 0) {
                    pa = m_player[i];
                    if (playerIdx(pa) < 2) {
                        m_player[i]->finish(0, 8);
                        winner[n] = i;
                        n++;
                    } else {
                        m_player[i]->finish(1, 9);
                    }
                } else {
                    pb = m_player[i];
                    if (playerIdx(pb) > 1) {
                        m_player[i]->finish(0, 8);
                        winner[n] = i;
                        n++;
                    } else {
                        m_player[i]->finish(1, 9);
                    }
                }
            }
            q1 = m_player[winner[1]];
            q0 = m_player[winner[0]];
            m_mesResult = GameMesCreate(4, 3, playerChar(q0), playerChar(q1), -1, -1);
            if (m_winner == 0) {
                CFlowCamera *c1 = m_camera;
                c1->m_nextPos.x = -825.0f;
                c1->m_nextPos.y = lbl_1_rodata_224[1];
                c1->m_nextPos.z = lbl_1_rodata_224[2];
                CFlowCamera *c2 = m_camera;
                c2->m_nextTarget.x = lbl_1_rodata_224[3];
                c2->m_nextTarget.y = lbl_1_rodata_224[4];
                c2->m_nextTarget.z = lbl_1_rodata_224[5];
            } else {
                CFlowCamera *c3 = m_camera;
                c3->m_nextPos.x = 825.0f;
                c3->m_nextPos.y = lbl_1_rodata_23C[1];
                c3->m_nextPos.z = lbl_1_rodata_23C[2];
                CFlowCamera *c4 = m_camera;
                c4->m_nextTarget.x = lbl_1_rodata_23C[3];
                c4->m_nextTarget.y = lbl_1_rodata_23C[4];
                c4->m_nextTarget.z = lbl_1_rodata_23C[5];
            }
            HuAudJinglePlay(0x79);
        } else {
            CPlayer *pc;
            m_mesResult = GameMesCreate(2, 2);
            for (i = 0; i < 4; i++) {
                m_player[i]->finish(-1, 9);
                pc = m_player[i];
                chars[i] = playerChar(pc);
            }
            HuAudJinglePlay(0x7B);
            CharLoseVoicePlay(chars[0], chars[1], chars[2], chars[3]);
        }
        HuAudFXPlay(0x7AA);
        m_step++;
    case 1:
        m_tick++;
        if ((m_ratio[0] == 100.0f || m_ratio[1] == 100.0f) && (m_tick % 15) == 0 && m_winner != -1) {
            float side;
            float s1;
            HuVecF zero;
            HuVecF pos;
            if (m_winner == 0) {
                s1 = -1.0f;
            } else {
                s1 = 1.0f;
            }
            side = s1;
            *(CVecW *)&zero = lbl_1_rodata_338;
            pos.x = side * (325.0f + 200.0f * (0.000030517578f * ((float)(u16)frand() - 32768.0f)));
            pos.y = -(200.0f * (0.000015258789f * (float)(u16)frand()));
            pos.z = 700.0f;
            new CSpark(10, pos, zero);
            pos.x = 550.0f * side;
            pos.y = -(200.0f * (0.000015258789f * (float)(u16)frand()));
            pos.z = -252.0f + 43.8f * (20.0f * (0.000015258789f * (float)(u16)frand()));
            new CSpark(10, pos, zero);
        }
        if (m_tick < 210.0) {
            break;
        }
        GameMesDispSet(m_mesResult, 2, -1);
    default:
        m_step = 0;
        SetPhase(6);
        break;
    }
}

void CFlow::on_phase6()
{
    switch (m_step) {
    case 0:
        WipeCreate(2, 6, 0x3C);
        delete m_score;
        m_score = NULL;
        m_step++;
    case 1:
        if (WipeCheckEnd() != 0) {
            break;
        }
        m_step++;
    default:
        delete this;
        GameMesClose();
        HuAudFadeOut(0x3C);
        omOvlReturnEx(1, 1);
        break;
    }
}

// who has won? returns 1 when the game is over
static u8 fn_1_4A18(CFlow *flow, int timeLeft)
{
    int r;
    CCleanMan *man = flow->m_cleanMan;
    CClean *c0;
    CClean *c1;
    if (timeLeft > 0) {
        r = man->compare(0);
        if (r != 2) {
            if (r == 0) {
                flow->m_winner = 0;
            } else {
                flow->m_winner = 1;
            }
            flow->m_mode = 1;
            return 1;
        }
        {
            c0 = man->getObj(0);
            c1 = man->getObj(1);
            if (c0->getRatio() >= 1.0f && c1->getRatio() >= 1.0f) {
                flow->m_winner = -1;
                flow->m_mode = 1;
                return 1;
            }
        }
    } else {
        r = man->compare(1);
        if (r != 2) {
            if (r == 0) {
                flow->m_winner = 0;
            } else {
                flow->m_winner = 1;
            }
        } else {
            flow->m_winner = -1;
        }
        flow->m_mode = 0;
        return 1;
    }
    return 0;
}

float CFlow::getScoreValue(int side, int col, int row)
{
    float v;
    if (side == 0) {
        v = m_unk54[row][col];
    } else {
        v = m_unk11C[row][col];
    }
    return v;
}

void CFlow::setScoreValue(int side, int col, int row, float val)
{
    if (side == 0) {
        m_unk54[row][col] = val;
        return;
    }
    m_unk11C[row][col] = val;
}

void CFlow::on_close() {}

// NONMATCHING: 0x25c vs 0x264; (n*3)/4 is evaluated after s_counter%5 in ours (orig before it), and the orig's inlined
// partition wrappers keep 3 pointer copies of the pivot temp (r26/r22/r21). Logic equivalent (19 Dec, mu_07).
static void fn_1_4BFC(u32 *first, u32 *last)
{
    static int s_counter;
    static s8 s_init;
    for (;;) {
        int n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            fn_1_562C(first, last);
            return;
        }
        if (s_init == 0) {
            s_counter = -4;
            s_init = 1;
        }
        u32 *m1 = &first[n / 4 + (s_counter % 5)];
        if (++s_counter >= 5) {
            s_counter = -4;
        }
        u32 *m2 = &first[(n * 3) / 4 + (s_counter % 5)];
        if (++s_counter >= 5) {
            s_counter = -4;
        }
        u32 *lastp;
        lastp = last - 1;
        fn_1_4E60(m1, m2, lastp);
        CSortLess l1;
        CSortLess l2;
        u32 *mid = fn_1_4F58(first, lastp, CSortPivot(l1, lastp));
        if (mid == first) {
            u32 t = *mid;
            *mid = *lastp;
            *lastp = t;
            mid++;
            CSortPivot c2(l2, first);
            first = mid = fn_1_5264(mid, last, c2);
        } else if ((mid - first) < (last - mid)) {
            fn_1_4BFC(first, mid);
            first = mid;
        } else {
            fn_1_4BFC(mid, last);
            last = mid;
        }
    }
}

// median of three: moves the median value into *c
static void fn_1_4E60(u32 *a, u32 *b, u32 *c)
{
    bool ac = *c >= *a;
    bool cb = *b >= *c;
    if (ac == 0 || cb == 0) {
        if (ac == 0 && cb == 0) {
            u32 t = *a;
            *a = *b;
            *b = t;
            return;
        }
        if (*b < *a) {
            u32 t = *a;
            *a = *b;
            *b = t;
        }
        if (ac != 0) {
            u32 t = *b;
            *b = *c;
            *c = t;
            return;
        }
        {
            u32 t = *a;
            *a = *c;
            *c = t;
        }
    }
}

// NONMATCHING: 0x2e4 vs 0x30c; MSL partition: orig keeps the pivot copy/ref temps of its inlined helpers (loop compares
// spill the pivot pointer to the stack, swap goes through a stack temp). Logic equivalent (structdiff: only branch targets
// shift because of the length difference). 19 Dec mu_07: 21% -> 51%.
static u32 *fn_1_4F58(u32 *first, u32 *last, CSortPivot cmp)
{
    u32 *l;
    u32 *r;
    u32 t;
    u8 fl;
    bool nb;
    if (first == last) {
        return first;
    }
    fl = cmp(*first);
    last--;
    nb = !cmp(*last);
    if (fl && nb) {
        r = last;
        first++;
        l = first;
        for (;;) {
            while (cmp(*l)) {
                l++;
            }
            do {
                r--;
            } while (!cmp(*r));
            if (l < r) {
                t = *l;
                *l = *r;
                *r = t;
                l++;
                continue;
            }
            return l;
        }
    }
    if (nb) {
        if (first == last) {
            return first;
        }
        for (;;) {
            last--;
            if (first == last) {
                break;
            }
            if (cmp(*last)) {
                break;
            }
        }
        if (first == last) {
            return first;
        }
    } else if (fl) {
        last++;
        first++;
        while (first != last && cmp(*first)) {
            first++;
        }
        if (first == last) {
            return first;
        }
        last--;
    }
    t = *first;
    *first = *last;
    *last = t;
    r = last;
    first++;
    l = first;
    for (;;) {
        while (cmp(*l)) {
            l++;
        }
        do {
            r--;
        } while (!cmp(*r));
        if (l < r) {
            t = *l;
            *l = *r;
            *r = t;
            l++;
            continue;
        }
        return l;
    }
}

// NONMATCHING: 0x34c vs 0x3c8; same as fn_1_4F58 with the reversed compare (x <= pivot = !(pivot < x), extra bool hops).
// Logic equivalent (structdiff STRUCT OK~). 19 Dec mu_07: 13.6% -> 48%.
static u32 *fn_1_5264(u32 *first, u32 *last, CSortPivot cmp)
{
    u32 *l;
    u32 *r;
    u32 t;
    u8 fl;
    bool nb;
    if (first == last) {
        return first;
    }
    fl = cmp.ge(*first);
    last--;
    nb = !cmp.ge(*last);
    if (fl && nb) {
        r = last;
        first++;
        l = first;
        for (;;) {
            while (cmp.ge(*l)) {
                l++;
            }
            do {
                r--;
            } while (cmp.rev(*r));
            if (l < r) {
                t = *l;
                *l = *r;
                *r = t;
                l++;
                continue;
            }
            return l;
        }
    }
    if (nb) {
        if (first == last) {
            return first;
        }
        for (;;) {
            last--;
            if (first == last) {
                break;
            }
            if (cmp.ge(*last)) {
                break;
            }
        }
        if (first == last) {
            return first;
        }
    } else if (fl) {
        last++;
        first++;
        while (first != last && cmp.ge(*first)) {
            first++;
        }
        if (first == last) {
            return first;
        }
        last--;
    }
    t = *first;
    *first = *last;
    *last = t;
    r = last;
    first++;
    l = first;
    for (;;) {
        while (cmp.ge(*l)) {
            l++;
        }
        do {
            r--;
        } while (cmp.rev(*r));
        if (l < r) {
            t = *l;
            *l = *r;
            *r = t;
            l++;
            continue;
        }
        return l;
    }
}

static void fn_1_562C(u32 *first, u32 *last)
{
    u32 *f;
    u32 *r2;
    u32 *min;
    u32 *e;
    u32 *r1;
    u32 t;
    if (first != last) {
        e = last - 1;
        while (first < e) {
            f = first;
            min = f;
            if (f != last) {
                f = f + 1;
                while (f != last) {
                    if (*f < *min) {
                        min = f;
                    }
                    f++;
                }
            }
            r1 = min;
            r2 = r1;
            if (r2 != first) {
                t = *r2;
                *r2 = *first;
                *first = t;
            }
            first++;
        }
    }
}

// three separate bss objects (r, g, b of a colour), each constructed in one static-init function (fn_1_56CC)
static CFlowColor lbl_1_bss_10(0x78);
static CFlowColor lbl_1_bss_14(0xD2);
static CFlowColor lbl_1_bss_18(0xD2);
