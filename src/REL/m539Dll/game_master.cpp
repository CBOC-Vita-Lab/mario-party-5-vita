#include <math.h>
#include <string.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "game/gamework.h"
#include "game/charman.h"
#include "game/flag.h"
#include "REL/m539Dll.h"

using namespace m539;

static CTickTimer lbl_1_bss_9F8(120);
static CTickTimer lbl_1_bss_9FC(210);
static CTickTimer lbl_1_bss_A00(210);

MG_SPEC CScoreList *CASet<CScoreList>::sm_ptr MG_SPEC_INIT;
MG_SPEC CPlayerList *CASet<CPlayerList>::sm_ptr MG_SPEC_INIT;
MG_SPEC CModelCache *CSingleton<CModelCache>::ms_pointer MG_SPEC_INIT;

static int lbl_1_bss_A18;
static s8 lbl_1_bss_A1C;

// the original's CLinkNode::next() goes through CLinkNodeBase::getNextNode() (two inline levels)
template <typename T>
static inline T *NextNode(T *n)
{
    return (T *)((CLinkNodeBase *)n)->getNextNode();
}

// VARS OK (fn_1_8248, 8700, 8A80): hint-paired structdiff differs only in data labels (vtable, CASet::sm_ptr, bss) and callee names.
m539::CGameMaster::CGameMaster()
    : CSubThread(0x8000)
    , m_timer(0)
    , m_objs(new CObjListHolder())
{
    CRandom::setSeed(OSGetTick());
    new CModelCache();
}

m539::CGameMaster::~CGameMaster()
{
    delete CModelCache::GetSingletonPtrRaw(); // the original deletes the model cache singleton here
}

void m539::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    new CCameraObj();
    new CMapMan();
    new CScoreSprMan();
    for (int i = 0; i < 4; i++) {
        CScore *score = new CScore(i);
        m_scoreObj[i] = score;
        m_player[i] = new CPlayer(i, score);
    }
}

typedef void (CPlayer::*PlayerProc)();
typedef void (CScore::*ScoreProc)();

// NONMATCHING (fn_1_8C4C): logic proven equal by hint-paired structdiff (only data labels differ); the original's
// CLinkNode::next() expands one inline level deeper (an extra `this` temp), so the size is 0x178 instead of 0x1A4.
void m539::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    PlayerProc playerProc = &CPlayer::update;
    CPlayer *pBegin;
    CPlayer *pEnd;
    for (pBegin = players->Begin(), pEnd = players->End(); pBegin != pEnd; pBegin = pBegin->nextNode()) {
        (pBegin->*playerProc)();
    }
    CScoreList *scores = CASet<CScoreList>::GetPtr();
    ScoreProc scoreProc = &CScore::update;
    CScore *sBegin;
    CScore *sEnd;
    for (sBegin = scores->Begin(), sEnd = scores->End(); sBegin != sEnd; sBegin = sBegin->nextNode()) {
        (sBegin->*scoreProc)();
    }
}

// ---------------------------------------------------------------------------------------
// Sorting of the (player, score) pairs (the original is an inlined MSL std::sort)

typedef bool (*RankCmp)(CRankEntry *a, CRankEntry *b);
static void sortRange(CRankEntry *first, CRankEntry *last, RankCmp cmp);
static void medianToFront(CRankEntry *a, CRankEntry *b, CRankEntry *c, RankCmp cmp);
static void sortSmall(CRankEntry *first, CRankEntry *last, RankCmp cmp);

// orders by descending score
static bool rankLess(CRankEntry *a, CRankEntry *b)
{
    return a->m_score > b->m_score;
}











int m539::CGameMaster::rankPlayers()
{
    CRankEntry rank[4];
    for (int i = 0; i < 4; i++) {
        rank[i].m_index = i;
        rank[i].m_score = m_scoreObj[i]->getScore();
    }
    sortRange(rank, rank + 4, rankLess);
    if (rank[0].m_score == 0) {
        for (int i = 0; i < 4; i++) {
            if (_CheckFlag(0x1000F) == 0) {
                GwPlayer[i].mgCoinBonus = 3;
            }
            CharFXPlay(GwPlayerConf[i].charNo, 0x200);
            m_player[i]->lose();
        }
        return false;
    }
    register int top = rank[0].m_score;
    register int curScore = top;
    int place = 0;
    for (int i = 0; i < 4; i++) {
        int idx = rank[i].m_index;
        if (top == rank[i].m_score) {
            m_player[idx]->win();
        } else {
            m_player[idx]->lose();
        }
        if (curScore != rank[i].m_score) {
            curScore = rank[i].m_score;
            place++;
        }
        if (_CheckFlag(0x1000F) == 0) {
            GwPlayer[idx].mgCoinBonus = place;
        }
    }
    return true;
}



// NONMATCHING (fn_1_901C): logic proven equal by hint-paired structdiff (only data labels differ); same extra inline
// level in the two list loops (stack temps) as on_update.
void m539::CGameMaster::thread_exec(u32 code)
{
    int bgm = HuAudSStreamPlay(0x12);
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
    m_timer.setParam(0x258, 0, 0);
    m_timer.setModeOn(1);
    while (1) {
        if (m_timer.checkDone()) {
            break;
        }
        if (CScore::allDone()) {
            break;
        }
        sleepThread(0);
    }
    m_timer.stop();
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    HuAudSStreamFadeOut(bgm, 100);
    StartFinishGameMes();
    for (int i = 0; i < 108.0; i++) {
        sleepThread(0);
    }
    {
        CScoreList *scores = CASet<CScoreList>::GetPtr();
        ScoreProc proc = &CScore::jackpotStart;
        CScore *sBegin;
        CScore *sEnd;
        for (sBegin = scores->Begin(), sEnd = scores->End(); sBegin != sEnd; sBegin = sBegin->nextNode()) {
            (sBegin->*proc)();
        }
        proc = &CScore::flashDrums;
        for (sBegin = scores->Begin(), sEnd = scores->End(); sBegin != sEnd; sBegin = sBegin->nextNode()) {
            (sBegin->*proc)();
        }
    }
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    for (int i = 0; i < 48.0; i++) {
        sleepThread(0);
    }
    for (int line = 0; line < 8; line++) {
        int total = 0;
        for (int p = 0; p < 4; p++) {
            total += m_scoreObj[p]->checkLine(line);
        }
        if (total != 0) {
            for (int i = 0; (float)i < 30.0f; i++) {
                sleepThread(0);
            }
        }
    }
    HuAudFXPlay(0x7FA);
    for (int i = 0; i < 90.0; i++) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    bool nobody = !rankPlayers();
    HuAudJinglePlay(nobody ? 0x7B : 0x79);
    int wait = *(int *)&lbl_1_bss_A00;
    while (wait != 0) {
        sleepThread(0);
        wait--;
    }
    ExitReq();
    while (1) {
        sleepThread(-1);
    }
}

void m539::CGameMaster::on_close()
{
    CGameObject::Close();
}

static inline void swapEntry(CRankEntry *a, CRankEntry *b)
{
    CRankEntry t = *a;
    *a = *b;
    *b = t;
}

// NONMATCHING (fn_1_949C): MSL std::sort quicksort (median-of-3 with the static counter, recursion on the smaller side, selection sort
// for n <= 0x14); same algorithm and comparator calls as the original, only the inlined swap/iterator layout differs. With 4 players only
// the selection-sort path runs.
// NONMATCHING (fn_1_83FC ~CObjListHolder, inline in the header): same destruction order; the original additionally calls the two empty
// out-of-line hooks fn_1_86A4/86A8 (CMotVec dtor chain), which do nothing.
static void sortRange(CRankEntry *first, CRankEntry *last, RankCmp cmp)
{
    while (1) {
        int n = last - first;
        CRankEntry *lo;
        CRankEntry *hi;
        CRankEntry *pivot;
        if (n <= 1) {
            return;
        }
        if (n <= 0x14) {
            sortSmall(first, last, cmp);
            return;
        }
        if (lbl_1_bss_A1C == 0) {
            lbl_1_bss_A18 = -4;
            lbl_1_bss_A1C = 1;
        }
        lo = first + ((n / 4) + (lbl_1_bss_A18 % 5));
        if (++lbl_1_bss_A18 >= 5) {
            lbl_1_bss_A18 = -4;
        }
        hi = first + (((n * 3) / 4) + (lbl_1_bss_A18 % 5));
        if (++lbl_1_bss_A18 >= 5) {
            lbl_1_bss_A18 = -4;
        }
        pivot = last - 1;
        medianToFront(lo, hi, pivot, cmp);
        // partition around the pivot (kept in the last slot)
        lo = first;
        hi = pivot;
        while (cmp(lo, pivot)) {
            lo++;
        }
        do {
            hi--;
        } while (lo != hi && !cmp(hi, pivot));
        while (lo < hi) {
            swapEntry(lo, hi);
            lo++;
            while (cmp(lo, pivot)) {
                lo++;
            }
            do {
                hi--;
            } while (!cmp(hi, pivot));
        }
        if (lo == first) {
            // everything is >= pivot: move the pivot to the front and skip equal elements
            swapEntry(lo, pivot);
            lo++;
            hi = last - 1;
            if (!cmp(first, hi)) {
                while (lo != last && !cmp(first, lo)) {
                    lo++;
                }
                if (lo < hi) {
                    swapEntry(lo, hi);
                }
            }
            if (lo < hi) {
                while (!cmp(first, lo)) {
                    lo++;
                }
                do {
                    hi--;
                } while (cmp(first, hi));
                while (lo < hi) {
                    swapEntry(lo, hi);
                    lo++;
                    while (!cmp(first, lo)) {
                        lo++;
                    }
                    do {
                        hi--;
                    } while (cmp(first, hi));
                }
            }
            first = lo;
        } else if ((lo - first) < (last - lo)) {
            sortRange(first, lo, cmp);
            first = lo;
        } else {
            sortRange(lo, last, cmp);
            last = lo;
        }
    }
}

// moves the median of a, b, c into a
static void medianToFront(CRankEntry *a, CRankEntry *b, CRankEntry *c, RankCmp cmp)
{
    bool cLessA = !cmp(c, a);
    bool bLessC = !cmp(b, c);
    if (!cLessA || !bLessC) {
        if (!cLessA && !bLessC) {
            swapEntry(a, b);
            return;
        }
        if (cmp(b, a)) {
            swapEntry(a, b);
        }
        if (cLessA) {
            swapEntry(b, c);
            return;
        }
        swapEntry(a, c);
    }
}

static void sortSmall(CRankEntry *first, CRankEntry *last, RankCmp cmp)
{
    if (first == last) {
        return;
    }
    CRankEntry *end1 = last - 1;
    for (CRankEntry *cur = first; cur < end1; cur++) {
        CRankEntry *min = cur;
        if (cur != last) {
            for (CRankEntry *p = cur + 1; p != last; p++) {
                if (cmp(p, min)) {
                    min = p;
                }
            }
        }
        if (min != cur) {
            swapEntry(min, cur);
        }
    }
}
