#include "REL/m521Dll.h"
#include "game/audio.h"
#include "game/gamework.h"
#include "game/wipe.h"

// VARS OK: the ctor (11520), on_setup (11BA0), on_update (11E70), 1204C, 1214C, 122C4, 12448,
// sinit (1400C) differ from the original only in DATA/CONST labels (strings live in .data
// there) and the __construct_array callee name.
// NONMATCHING: ~CGameMaster (117D8), ~CLinkList<CPlayer> (11B08) and ~CDriver (11AB0): the
// original inlines the member dtors (CModelPtr/CPlayerSet/CLinkNode, empty helpers 1194C/
// 11950); MWCC did not reproduce that. SortKeys/Partition/SelectionSort (MSL std::sort) are
// re-implemented. playRound (12640) / thread_exec (12CA8): MWCC auto_inline will not inline
// startPress here although the original does (explicit `inline` inlines it but then drops
// the out-of-line copies); so their size differs from the original (0x64c/0x764 vs 0x668/0x7e0).

#pragma inline_max_size(2000)

// TODO(shared header): operator new / delete declarations
void *operator new(unsigned long);
void operator delete(void *);

// pairwise collision of two players (player.cpp)
void fn_1_15D94(m521::CPlayer *a, m521::CPlayer *b);

#undef ASSERT_LINE
#define ASSERT_LINE(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "singleton.h", line)))
#define ASSERT_SET(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "a_set.h", line)))

// frame timers (initialised by the static constructor)
static int lbl_1_bss_A18;
static int lbl_1_bss_A1C;
static int lbl_1_bss_A20;

struct CTimerInit {
    CTimerInit()
    {
        lbl_1_bss_A18 = 120;
        lbl_1_bss_A1C = 210;
        lbl_1_bss_A20 = 210;
    }
};
static CTimerInit g_timerInit;

// the two door models (global objects with destructors)
m521::COwnPtr<CModel> lbl_1_bss_A30;
m521::COwnPtr<CModel> lbl_1_bss_A40;

int lbl_1_bss_A44;  // round index
int lbl_1_bss_A48;  // random bits of the round
u8 lbl_1_bss_A4C;   // 1 = draw
m521::CClock *lbl_1_bss_A50;
m521::CClock *lbl_1_bss_A54;
m521::CClock *lbl_1_bss_A58;
u8 lbl_1_bss_A5C;   // 1 while the clocks are accepting presses
static float lbl_1_bss_A60[2];

// CPlayerSet: a_set.h
m521::CPlayerSet *m521::CPlayerSet::sm_ptr;

static inline m521::CPlayerSet *GetSet()
{
    (m521::CPlayerSet::sm_ptr != 0) ? ((void)0) : (void)(__assert_fail("sm_ptr != 0", "a_set.h", 0x24));
    return m521::CPlayerSet::sm_ptr;
}

m521::CGameMaster::CGameMaster()
    : CSubThread(0x8000),
      m_timer(0),
      m_set(new m521::CPlayerSet())
{
    CRandom::setSeed(OSGetTick());
    lbl_1_bss_A30 = new CModel(0x4F0002U);
    lbl_1_bss_A40 = new CModel(0x4F0003U);
    lbl_1_bss_A30->dispOffObjChild("dasu");
    lbl_1_bss_A40->dispOffObjChild("dasu");
    lbl_1_bss_A5C = 0;
    m_door[0].m_busy = 0;
    m_door[1].m_busy = 0;
    m_door[0].m_se = -1;
    m_door[1].m_se = -1;
    m_door[0].m_model = lbl_1_bss_A30;
    m_door[1].m_model = lbl_1_bss_A40;
}

m521::CGameMaster::~CGameMaster()
{
}

m521::CPlayerSet::~CPlayerSet()
{
    while (!IsEmpty()) {
        delete Last();
    }
}

// NONMATCHING: the original std::sort is replaced below by the same algorithm; see the helpers
#define SwapKey(pa, pb)       \
    do {                      \
        u32 t_ = *(pa);       \
        *(pa) = *(pb);        \
        *(pb) = t_;           \
    } while (0)

static void ForEachPair(CLinkList<m521::CPlayer> *list, void (*func)(m521::CPlayer *, m521::CPlayer *));
static void SortKeys(u32 *first, u32 *last);

void m521::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    new m521::CStage();
    new m521::CCameraObj();
    new m521::CScore();
    lbl_1_bss_A58->setAngleB(11, 55);
    u32 keys[4];
    for (int i = 0; i < 4; i++) {
        keys[i] = i | (GwPlayerConf[i].grp << 16);
    }
    SortKeys(&keys[0], &keys[4]);
    lbl_1_bss_A60[0] = 0.0f;
    lbl_1_bss_A60[1] = 0.0f;
    for (int i = 0; i < 4; i++) {
        int no = keys[i] & 3;
        m521::CPlayer *player = new m521::CPlayer(no, i);
        int team = i / 2;
        int side = i % 2;
        m_player[team][side] = player;
        m_pno[team][side] = no;
        lbl_1_bss_A60[team] += (float)(GwPlayerConf[no].dif + 1) / 4.0f;
    }
    for (int i = 0; i < 2; i++) {
        m_player[i][0]->setPartner(m_player[i][1]);
        m_player[i][1]->setPartner(m_player[i][0]);
    }
    lbl_1_bss_A60[0] *= 0.5f;
    lbl_1_bss_A60[1] *= 0.5f;
    m_score[0] = 0;
    m_score[1] = 0;
}

void m521::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    CPlayerSet *set = GetSet();
    void (CPlayer::*update)() = &CPlayer::update;
    CPlayer *p = set->Begin();
    CPlayer *end = set->End();
    while (p != end) {
        (p->*update)();
        p = p->next();
    }
    ForEachPair(set, fn_1_15D94);
    for (int i = 0; i < 2; i++) {
        bool done = false;
        if (m_door[i].m_seTime > 0) {
            if (--m_door[i].m_seTime == 0) {
                done = true;
            }
        }
        if (done) {
            HuAudFXStop(m_door[i].m_se);
            m_door[i].m_se = -1;
        }
        if (m_door[i].m_busy != 0) {
            s16 id = *m_door[i].m_model;
            if (Hu3DMotionEndCheck(id)) {
                int se;
                if (i == 0) {
                    se = 0x72D;
                } else {
                    se = 0x72E;
                }
                HuAudFXPlay(se);
                m_door[i].m_busy = 0;
            }
        }
    }
}

// The original inlines pollPress/getPressMask/startPress/openDoor into playRound/thread_exec and also keeps the
// out-of-line copies: auto_inline reproduces both.
#pragma auto_inline on
int m521::CGameMaster::pollPress()
{
    if (m_timer.checkDone()) {
        return 1;
    }
    if (lbl_1_bss_A50->IsReady() || lbl_1_bss_A54->IsReady()) {
        m_timer.setModeOff();
        int mask = m_lastPress = getPressMask();
        lbl_1_bss_A5C = 0;
        if (lbl_1_bss_A44 < 4) {
            while (m_door[0].m_busy != 0 || m_door[1].m_busy != 0) {
                sleepThread(0);
            }
            startPress(mask);
        }
        return 1;
    }
    return 0;
}

int m521::CGameMaster::getPressMask()
{
    static int s_flip;
    static s8 s_flipInit;
    int mask = 0;
    if (lbl_1_bss_A50->IsReady()) {
        mask |= 1;
    }
    if (lbl_1_bss_A54->IsReady()) {
        mask |= 2;
    }
    if (mask == 3) {
        if (s_flipInit == 0) {
            s_flip = 0;
            s_flipInit = 1;
        }
        s_flip ^= 1;
        mask = s_flip + 1;
    }
    if ((mask & 1) != 0) {
        m_score[0]++;
    }
    if ((mask & 2) != 0) {
        m_score[1]++;
    }
    CScore *score = CScore::GetSingletonPtr();
    score->setCount(0, m_score[0]);
    score->setCount(1, m_score[1]);
    return mask;
}

MG_SPEC m521::CScore *CSingleton<m521::CScore>::ms_pointer MG_SPEC_INIT;
MG_SPEC m521::CStage *CSingleton<m521::CStage>::ms_pointer MG_SPEC_INIT;
MG_SPEC m521::CCameraObj *CSingleton<m521::CCameraObj>::ms_pointer MG_SPEC_INIT;

void m521::CGameMaster::startPress(int mask)
{
    int seTime = 0x14A;
    if ((mask & 4) != 0) {
        m_door[0].m_se = HuAudFXPlay(0x72F);
        m_door[0].m_seTime = seTime;
    }
    for (int i = 0; i < 2; i++) {
        if (m_score[i] < 3) {
            if ((mask & (1 << i)) != 0) {
                s16 id = *m_door[i].m_model;
                Hu3DMotionTimeSet(id, 0.0f);
                Hu3DMotionSpeedSet(id, 1.2727273f);
                int se;
                if (i == 0) {
                    se = 0x72B;
                } else {
                    se = 0x72C;
                }
                HuAudFXPlay(se);
                if ((mask & 4) == 0) {
                    int se2;
                    if (i == 0) {
                        se2 = 0x730;
                    } else {
                        se2 = 0x731;
                    }
                    m_door[i].m_se = HuAudFXPlay(se2);
                    m_door[i].m_seTime = seTime;
                    m_door[i].m_busy = 1;
                    m_player[i][0]->reqWin();
                    m_player[i][1]->reqWin();
                }
            } else {
                m_player[i][0]->reqLose();
                m_player[i][1]->reqLose();
            }
        }
    }
}

void m521::CGameMaster::openDoor(int idx)
{
    if (idx == 0) {
        Hu3DMotionTimeSet(*lbl_1_bss_A30, 0.0f);
        HuAudFXPlay(0x72B);
        lbl_1_bss_A30->dispOffObjChild("hazusuR");
        lbl_1_bss_A30->dispOnObjChild("dasu");
        Hu3DMotionForceSet(*lbl_1_bss_A30, "daizaR", 0x100, 0.0f);
    }
    if (idx == 1) {
        Hu3DMotionTimeSet(*lbl_1_bss_A40, 0.0f);
        HuAudFXPlay(0x72C);
        lbl_1_bss_A40->dispOffObjChild("hazusuB");
        lbl_1_bss_A40->dispOnObjChild("dasu");
        Hu3DMotionForceSet(*lbl_1_bss_A40, "daizaB", 0x100, 0.0f);
    }
    m_player[idx][0]->setHide();
    m_player[idx][1]->setHide();
}
#pragma auto_inline reset

void m521::CGameMaster::playRound()
{
    lbl_1_bss_A50->enable();
    lbl_1_bss_A54->enable();
    int tries = 0;
    do {
        int hour = CRandom::irandom() % 12;
        int minute = CRandom::irandom() % 60;
        lbl_1_bss_A58->setAngleB(hour, minute);
        lbl_1_bss_A50->setAngleB(hour, minute);
        lbl_1_bss_A54->setAngleB(hour, minute);
        tries++;
    } while ((tries <= 1000 || lbl_1_bss_A58->checkOverlap(60.0f))
        && (lbl_1_bss_A58->checkOverlap(60.0f) || lbl_1_bss_A50->checkNear(20.0f) || lbl_1_bss_A54->checkNear(20.0f)));
    lbl_1_bss_A58->copyAngleB();
    HuAudFXPlay(0x732);
    lbl_1_bss_A58->start();
    while (!lbl_1_bss_A58->isIdle()) {
        sleepThread(0);
    }
    HuAudFXPlay(0x733);
    m_timer.setParam(0x384, 0, 0);
    m_timer.setModeOn(1);
    lbl_1_bss_A50->disable();
    lbl_1_bss_A54->disable();
    lbl_1_bss_A5C = 1;
    while (!pollPress()) {
        sleepThread(0);
    }
    lbl_1_bss_A5C = 0;
    lbl_1_bss_A50->enable();
    lbl_1_bss_A54->enable();
    m_timer.stop();
    if (lbl_1_bss_A44 < 4 && m_score[0] < 3 && m_score[1] < 3) {
        for (int i = 0; i < 0xB4; i++) {
            sleepThread(0);
        }
    }
}

void m521::CGameMaster::thread_exec(u32 code)
{
    int se = HuAudFXPlay(0x72A);
    int bgm = HuAudSStreamPlay(0x51);
    startPress(7);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    while (!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    for (int round = 0; round < 5;) {
        lbl_1_bss_A44 = round;
        lbl_1_bss_A48 = CRandom::irandom();
        playRound();
        if (m_score[0] < 3 && m_score[1] < 3) {
            round++;
        } else {
            break;
        }
    }
    m_timer.stop();
    HuAudFXStop(se);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    u32 win = -1U;
    if (m_score[0] != m_score[1]) {
        u32 w;
        if (m_score[0] > m_score[1]) {
            w = 0;
        } else {
            w = 1;
        }
        win = w;
    }
    lbl_1_bss_A4C = win >> 31;
    HuAudSStreamFadeOut(bgm, 100);
    StartFinishGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    if (lbl_1_bss_A4C == 0) {
        WipeCreate(2, 6, 60);
        for (int i = 0; i < 60; i++) {
            sleepThread(0);
        }
        CCameraObj::GetSingletonPtr()->setFocus(win);
    }
    CPlayerSet *set = GetSet();
    // 19 Dec review fix: the original calls CPlayer::reset (PTMF data_520 = fn_1_17840) on every player here,
    // not update (was a bug: players were not reset to state 0 before the result poses).
    void (CPlayer::*reset)() = &CPlayer::reset;
    CPlayer *p = set->Begin();
    CPlayer *end = set->End();
    while (p != end) {
        (p->*reset)();
        p = p->next();
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    if (lbl_1_bss_A4C == 0) {
        WipeCreate(1, 6, 60);
        for (int i = 0; i < 60; i++) {
            sleepThread(0);
        }
        openDoor(win);
        for (int i = 0; i < 39.0; i++) {
            sleepThread(0);
        }
        for (int i = 0; i < 2; i++) {
            AddWinner(m_pno[win][i]);
            m_player[win][i]->setWin();
            m_player[win ^ 1][i]->setLose();
        }
    } else {
        // 19 Dec review fix: draw -> the original calls CPlayer::setLose (PTMF data_52C = fn_1_17920) on every
        // player (lose motion + draw voice), not update.
        void (CPlayer::*lose)() = &CPlayer::setLose;
        CPlayer *q = set->Begin();
        CPlayer *qend = set->End();
        while (q != qend) {
            (q->*lose)();
            q = q->next();
        }
    }
    int jingle;
    if (lbl_1_bss_A4C != 0) {
        jingle = 0x7B;
    } else {
        jingle = 0x79;
    }
    HuAudJinglePlay(jingle);
    StartWinnerGameMes();
    for (int i = 0; i < 210.0; i++) {
        sleepThread(0);
    }
    ExitReq();
    while (1) {
        sleepThread(-1);
    }
}

void m521::CGameMaster::on_close()
{
    CGameObject::Close();
}

// pairwise visit of a player list (a, b) with a before b
static void ForEachPair(CLinkList<m521::CPlayer> *list, void (*func)(m521::CPlayer *, m521::CPlayer *))
{
    m521::CPlayer *a = list->Begin();
    m521::CPlayer *end = list->End();
    m521::CPlayer *last = list->Last();
    while (a != last) {
        m521::CPlayer *b = a->next();
        while (b != end) {
            func(a, b);
            b = b->next();
        }
        a = a->next();
    }
}

// ---- sorting of the four team keys (MSL std::sort) ----
// NONMATCHING: written directly instead of through the MSL template instances

// median of three: moves the median into *b
static void Median3(u32 *a, u32 *b, u32 *c)
{
    bool ac = *c >= *a;
    bool cb = *b >= *c;
    if (!ac || !cb) {
        if (!ac && !cb) {
            SwapKey(a, b);
            return;
        }
        if (*b < *a) {
            SwapKey(a, b);
        }
        if (ac) {
            SwapKey(b, c);
            return;
        }
        SwapKey(a, c);
    }
}

// unguarded Hoare partition around *pivot: elements "before" the pivot (key < pivot, or key <= pivot when
// orEqual) end up on the left
static u32 *Partition(u32 *first, u32 *last, u32 *pivot, bool orEqual)
{
    if (first == last) {
        return first;
    }
    u32 *back = last - 1;
    bool a = orEqual ? (*first <= *pivot) : (*first < *pivot);
    bool b = orEqual ? (*back <= *pivot) : (*back < *pivot);
    u32 *l;
    u32 *r;
    if (a && !b) {
        l = first + 1;
        r = back;
    } else {
        if (!b) {
            if (first == back) {
                return first;
            }
            do {
                back--;
            } while (first != back && !(orEqual ? (*back <= *pivot) : (*back < *pivot)));
            if (first == back) {
                return first;
            }
        } else if (a) {
            u32 *end = back + 1;
            first++;
            while (first != end && (orEqual ? (*first <= *pivot) : (*first < *pivot))) {
                first++;
            }
            if (first == end) {
                return first;
            }
            back = end - 1;
        }
        SwapKey(first, back);
        l = first + 1;
        r = back;
    }
    for (;;) {
        while (orEqual ? (*l <= *pivot) : (*l < *pivot)) {
            l++;
        }
        do {
            r--;
        } while (!(orEqual ? (*r <= *pivot) : (*r < *pivot)));
        if (l < r) {
            SwapKey(l, r);
            l++;
            continue;
        }
        return l;
    }
}

// selection sort used for short ranges (n <= 20)
static inline u32 *MinElement(u32 *first, u32 *last)
{
    u32 *m = first;
    if (first != last) {
        first++;
        while (first != last) {
            if (*first < *m) {
                m = first;
            }
            first++;
        }
    }
    return m;
}

static void SelectionSort(u32 *first, u32 *last)
{
    if (first != last) {
        u32 *lm1 = last - 1;
        for (; first < lm1; first++) {
            u32 *m = MinElement(first, last);
            if (m != first) {
                u32 t_ = *m;
                *m = *first;
                *first = t_;
            }
        }
    }
}

static void SortKeys(u32 *first, u32 *last)
{
    static int s_cnt;
    static u8 s_cntInit;
    for (;;) {
        int n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            SelectionSort(first, last);
            return;
        }
        if (s_cntInit == 0) {
            s_cnt = -4;
            s_cntInit = 1;
        }
        u32 *m1 = first + n / 4 + (s_cnt % 5);
        s_cnt++;
        if (s_cnt >= 5) {
            s_cnt = -4;
        }
        u32 *m2 = first + (n * 3) / 4 + (s_cnt % 5);
        s_cnt++;
        if (s_cnt >= 5) {
            s_cnt = -4;
        }
        u32 *pivot = last - 1;
        Median3(m1, m2, pivot);
        u32 *p = Partition(first, pivot, pivot, false);
        if (p == first) {
            SwapKey(p, pivot);
            first = Partition(p + 1, last, first, true);
        } else if (p - first < last - p) {
            SortKeys(first, p);
            first = p;
        } else {
            SortKeys(p, last);
            last = p;
        }
    }
}
