#define M511_REAL_MATH
#include "REL/m511Dll.h"
#include "dolphin/mtx.h"
#include "game/charman.h"
#include "game/pad.h"

// TODO(shared header): memmove is not declared in string.h
#ifndef TARGET_PC
extern "C" void *memmove(void *dst, const void *src, unsigned long n);
#else
#include <string.h>
#endif

extern "C" {
void fn_1_1533C(CLinkList<m511::CPlayer> *list, void (*func)(m511::CPlayer *));
void fn_1_1539C(m511::CPlayer *begin, m511::CPlayer *end, void (*func)(m511::CPlayer *));

void fn_1_1652C(m511::CMgStatus *status, int idx, int arg2);
void fn_1_16604(m511::CMgStatus *status, int idx, int count, int value);
void fn_1_17544(m511::CBoatSplash *splash, HuVecF *pos, HuVecF *rot, float speed);
void fn_1_17D1C(m511::CBoatTrail *trail, HuVecF *pos, HuVecF *rot, float speed);
void fn_1_17E6C(m511::CBoatTrail *trail);
unsigned char fn_1_19190(HuVecF *pos, int player);
float fn_1_1A150(m511::CWater *water, HuVecF *pos);
HuVecF fn_1_1A394(m511::CWater *water, HuVecF *pos);
void fn_1_504(int id, HuVecF *pos, float rotX, float rotY);
float fn_1_884(float a, float b);
void fn_1_B2D4(m511::CCameraObj *self, int focusPlayer);
int fn_1_B6C0(HuVecF *pos, int seNo, int playerNo);
int fn_1_B864(HuVecF *pos, int seNo, int playerNo);
void fn_1_BA18(HuVecF *pos, int seHandle, int playerNo, float pitch);
void fn_1_C180(m511::CBoatShadow *shadow, HuVecF *pos, HuVecF *rot);
void fn_1_DAB8(int idx, Vec *out);
void fn_1_EED8(int player, HuVecF *pos, int idx, float pitch);
void fn_1_F0D8(int player);
}

extern "C" void abort(void);

// The original builds Vec temps through an inline taking doubles (frsp on every store).
static inline void m511_setVec(HuVecF *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

namespace m511 {
class CStarYaji;
}

static int s_startOrder[4] = { 0, 1, 2, 3 };
static int s_aiOrder[4] = { 0, 1, 2, 3 };

typedef void (m511::CPlayer::*PlayerProc)();

// ptmf constants live in .data in the original (one per assignment site)

static const unsigned int s_boatFileIds[13] = { 0x450000, 0x450001, 0x450002, 0x450003, 0x450004, 0x450005, 0x450006,
    0x450007, 0x450008, 0x450009, 0x45000A, 0x45000B, 0x45000C };
static const int s_engineSe[8] = { 0x6A2, 0x6A3, 0x6A4, 0x6A5, 0x6A6, 0x6A7, 0x6A8, 0x6A9 };

static const float s_charOffset[13][3] = {
    { 0.0f, -5.8f, 23.6f }, { 0.0f, -5.0f, 27.0f }, { 0.0f, -15.0f, 20.0f }, { 0.0f, -23.0f, 25.0f },
    { 0.0f, -23.0f, -5.0f }, { 0.0f, -15.0f, 20.0f }, { 0.0f, -3.7f, 8.0f }, { 0.0f, 2.0f, 15.0f },
    { 0.0f, -17.5f, 7.0f }, { 0.0f, -9.0f, -7.0f }, { 0.0f, -9.0f, -7.0f }, { 0.0f, -9.0f, -7.0f },
    { 0.0f, -9.0f, -7.0f }
};

static const int s_hitOrder[5] = { 0, 1, 2, 3, 0 };
static const int s_starSe[5] = { 0x6AF, 0x6B0, 0x6B1, 0x6B2, 0x6B3 };
static const int s_hitSe[5] = { 0x6AA, 0x6AB, 0x6AC, 0x6AD, 0 };
static const float s_aiSpeed[4] = { 0.58f, 0.7f, 0.85f, 0.95f };
static const int s_wallSe[4] = { 0x6AA, 0x6AB, 0x6AC, 0x6AD };
static const float s_hitPoints[3][3] = { { 0.0f, 0.0f, 100.0f }, { 0.0f, 0.0f, 30.0f }, { 0.0f, 0.0f, -40.0f } };

// three ints that are initialised at startup (unused)
struct SInit1 {
    int a;
    SInit1(int x) { a = x; }
};
static SInit1 s_unusedA(0x78);
static SInit1 s_unusedB(0xD2);
static SInit1 s_unusedC(0xD2);

static m511::CPlayer *s_winner;

CLinkList<m511::CPlayer> m511::CPlayer::playerList;

void m511::CPlayer::GetStartPos(HuVecF *pos, int no)
{
    double x = (double)(s_startOrder[no] * 300 - 450);
    pos->x = (float)x;
    pos->y = 0.0f;
    pos->z = 7500.0f;
}

namespace std {
#pragma dont_inline on
template <class T> T &__vec_pod<T>::at(unsigned long idx)
{
    if (idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    T **pd = &m_data;
    return (*pd)[idx];
}

template <class T> void __vec_pod<T>::insert(T *pos, unsigned long n, const T &val)
{
    if (n != 0) {
        unsigned long max = 0x7FFFFFFFUL;
        if (n > max || m_size > max - n) {
            fprintf(&__files[2], "vector::insert length error\n");
            abort();
        }
        if (m_size + n <= m_cap) {
            T *end = m_data + m_size;
            long cnt = end - pos;
            const T *x = &val;
            if (pos + n <= x && x < end) {
                x += n;
            }
            if (cnt != 0) {
                memmove(end + n - cnt, pos, cnt * sizeof(T));
            }
            T *d = pos;
            for (unsigned long i = n; i != 0; i--) {
                *d = *x;
                d++;
            }
            m_size += n;
        } else {
            long idx = pos - m_data;
            T *old = m_data;
            unsigned long newSize = m_size + n;
            unsigned long newCap = m_cap ? m_cap : 1;
            while (newSize > newCap) {
                if (newCap < max / 2) {
                    newCap *= 2;
                } else {
                    newCap = max;
                }
            }
            T *nd = (T *)::operator new(newCap * sizeof(T));
            if (!nd) {
                fprintf(&__files[2], "Memory allocation failure");
                abort();
            }
            m_data = nd;
            T *d = m_data + idx;
            for (unsigned long i = n; i != 0; i--) {
                *d = val;
                d++;
            }
            if (old) {
                memcpy(m_data, old, ((old + idx) - old) * sizeof(T));
                memcpy(m_data + idx + n, old + idx, ((old + m_size) - (old + idx)) * sizeof(T));
                ::operator delete(old);
            }
            m_size = newSize;
            m_cap = newCap;
        }
    }
}

template <class T> void __vec_pod<T>::reserve(unsigned long n)
{
    __vec_pod<T> *self0 = this;
    if (n > self0->m_cap) {
        __vec_pod<T> *self1 = this;
        unsigned long max = max_size();
        if (n > max) {
            fprintf(&__files[2], "vector::reserve length error\n");
            abort();
        }
        T **pd = &m_data;
        T *old = *pd;
        T **pd2 = &m_data;
        T *nd = (T *)::operator new(n * sizeof(T));
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        T *nd2 = nd;
        *pd2 = nd2;
        if (old) {
            T **pd3 = &m_data;
            T *cur = *pd3;
            T *end = old + m_size;
            long cnt = end - old;
            memcpy(cur, old, cnt * sizeof(T));
            ::operator delete(old);
        }
        m_cap = n;
    }
}
#pragma dont_inline reset
} // namespace std

void m511::CPlayer::shuffleOrder()
{
    for (int i = 0; i < 4; i++) {
        int r = CRandom::irandom() & 3;
        int a0 = s_startOrder[i];
        int a1 = s_startOrder[r];
        s_startOrder[i] = a1;
        s_startOrder[r] = a0;
        int r2 = CRandom::irandom() & 3;
        int b0 = s_aiOrder[i];
        int b1 = s_aiOrder[r2];
        s_aiOrder[i] = b1;
        s_aiOrder[r2] = b0;
    }
}

void m511::CPlayer::deleteAll()
{
    while (!m511::CPlayer::playerList.IsEmpty()) {
        delete m511::CPlayer::playerList.Last();
    }
}

m511::CPlayer::CPlayer(int no)
    : m_hitTimer(0),
      m_boost(0.0f),
      m_unk80(0),
      m_wall(0),
      m_speed(0.0f),
      m_speedKmh(0.0f),
      m_score(1),
      m_rank(0),
      m_steer(0.0f),
      m_boatModel(s_boatFileIds[GwPlayerConf[no].charNo]),
      m_charModel(GwPlayerConf[no].charNo, 1),
      m_inWater(0),
      m_dead(0),
      m_escape(0),
      m_starNum(0),
      m_hitCooldown(60),
      m_vibTimer(0),
      m_splash(0),
      m_shadow(0),
      m_mot_id()
{
    playerList.InsertBack(this);
    m_no = no;
    m_charNo = GwPlayerConf[no].charNo;
    m_dif = GwPlayerConf[no].dif;
    m_padNo = GwPlayerConf[no].type != 0 ? -1 : GwPlayerConf[no].padNo;
    m_motNo = -1;
    m_mot_id.m_size = 0;
    m_mot_id.reserve(1);
    createMotion(0x8700BE);
    ((m_mot_id.size() == 1) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "player.cpp", 161)));
    CharMotionDataClose(m_charNo);
    {
        short &mot0 = m_mot_id.at(0);
        Hu3DMotionAttrSet(mot0, 1);
    }
    {
        HU3DMODELID id = m_boatModel;
        Hu3DModelLayerSet(id, 4);
        Hu3DModelCameraSet(id, 0xF);
        Hu3DModelAttrSet(id, 0x40000002);
        Hu3DModelAttrSet(id, 0x40000080);
        Hu3DModelAttrSet(id, 0x40000010);
        Hu3DModelAttrSet(id, 0x4000);
    }
    {
        HU3DMODELID id = m_charModel;
        Hu3DModelLayerSet(id, 4);
        Hu3DModelCameraSet(id, 0xF);
    }
    CharModelAttrSet(m_charNo, 0x40000002);
    CharModelAttrSet(m_charNo, 0x4000);
    GetStartPos(&m_pos, no);
    m_oldPos.x = m_pos.x;
    m_oldPos.y = m_pos.y;
    m_oldPos.z = m_pos.z;
    m_rotY = 180.0f;
    m_rotVel = 0.0f;
    m_vel.x = m_vel.y = m_vel.z = 0.0f;
    m_unkC0 = 750.0f;
    m_boatModel.setPos(m_pos);
    PlayerProc proc = &CPlayer::proc_start;
    m_proc = proc;
    fn_1_1652C(CMgStatus::GetSingletonPtr(), m_no, m_charNo);
    fn_1_16604(CMgStatus::GetSingletonPtr(), m_no, m_starNum, m_score);
    new CStarYaji(no, m_charNo);
    m_splash.reset(new CBoatSplash());
    m_shadow.reset(new CBoatShadow());
    for (int i = 0; i < 4; i++) {
        m_trail[i].reset(new CBoatTrail());
        m_trailTimer = 0;
        m_trailIdx = 0;
    }
    m_seHandle0 = fn_1_B6C0(&m_pos, s_engineSe[m_no], m_no);
    m_seHandle1 = fn_1_B6C0(&m_pos, s_engineSe[m_no + 4], m_no);
}

m511::CPlayer::~CPlayer() {}

short m511::CPlayer::createMotion(unsigned int fileId)
{
    short mot = CharMotionCreate(m_charNo, fileId);
    short **pd = &m_mot_id.m_data;
    short *pos = *pd + m_mot_id.m_size;
    m_mot_id.insert(pos, 1, mot);
    return mot;
}

void m511::CPlayer::updateAll()
{
    fn_1_1533C(&m511::CPlayer::playerList, m511::CPlayer::s_savePos);
    fn_1_1533C(&m511::CPlayer::playerList, m511::CPlayer::s_move);
    fn_1_1533C(&m511::CPlayer::playerList, m511::CPlayer::s_collide);
    fn_1_1533C(&m511::CPlayer::playerList, m511::CPlayer::s_goal);
    s_rank();
    m511::CPlayer *first = m511::CPlayer::playerList.Begin();
    if (first != m511::CPlayer::playerList.End()) {
        first->removeLink();
        m511::CPlayer::playerList.InsertBack(first);
    }
}

void m511::CPlayer::s_savePos(CPlayer *p)
{
    p->m_oldPos.x = p->m_pos.x;
    p->m_oldPos.y = p->m_pos.y;
    p->m_oldPos.z = p->m_pos.z;
}

void m511::CPlayer::s_rank()
{
    m511::CPlayer *plist[4];
    double key[4];
    m511::CPlayer *p;
    m511::CPlayer *end;
    p = m511::CPlayer::playerList.Begin();
    end = m511::CPlayer::playerList.End();
    int order[4] = { 0, 1, 2, 3 };
    for (int n = 0; p != end; p = p->next()) {
        plist[n] = p;
        HuVecF target;
        fn_1_DAB8(p->m_starNum, &target);
        float dx = target.x - p->m_pos.x;
        float dz = target.z - p->m_pos.z;
        double t = 40000.0 - sqrt((double)dx * (double)dx + (double)dz * (double)dz);
        key[n] = t + (double)(p->m_starNum * 40000);
        p->m_rank = 0;
        n++;
    }
    if (CGameObject::GetGlobalPhase() == 2) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (key[j] < key[j + 1]) {
                    float t0 = (float)key[j];
                    float t1 = (float)key[j + 1];
                    key[j] = t1;
                    key[j + 1] = t0;
                    t0 = (float)order[j];
                    t1 = (float)order[j + 1];
                    order[j] = (int)t1;
                    order[j + 1] = (int)t0;
                }
            }
        }
        int rank = 0;
        for (int i = 0; i < 4; i++) {
            plist[order[i]]->m_rank = rank;
            if (i < 3 && key[rank] != key[rank + 1]) {
                rank++;
            }
        }
    }
}

unsigned char m511::CPlayer::checkFinish(bool isRecord)
{
    m511::CPlayer *p = m511::CPlayer::playerList.Begin();
    m511::CPlayer *end = m511::CPlayer::playerList.End();
    int n = 0;
    s_winner = 0;
    if (isRecord) {
        for (; p != end; p = p->next()) {
            if (p->m_dead) {
                n++;
            }
        }
        if (n >= 4) {
            return 1;
        }
    } else {
        float best = 1.0f;
        for (; p != end; p = p->next()) {
            if (p->m_dead && p->m_deadPos < best) {
                if (s_winner) {
                    s_winner->m_dead = 0;
                }
                best = p->m_deadPos;
                s_winner = p;
                n++;
            }
        }
        if (n == 0) {
            return 0;
        }
        PlayerProc proc = &m511::CPlayer::proc_win;
        m511::CPlayer *w = s_winner;
        w->m_proc = proc;
        CMinigameCore::AddWinner(s_winner->m_no);
        fn_1_B2D4(m511::CCameraObj::GetSingletonPtr(), s_winner->m_no);
        return 1;
    }
    return 0;
}

void m511::CPlayer::winnerVoice()
{
    if (s_winner) {
        CharFXPlay(s_winner->m_charNo, 0x1FA);
    }
}

unsigned char m511::CPlayer::setScores(bool isRecord)
{
    m511::CPlayer *p = m511::CPlayer::playerList.Begin();
    m511::CPlayer *end = m511::CPlayer::playerList.End();
    int n = 0;
    if (isRecord) {
        for (; p != end; p = p->next()) {
            if (p->m_dead) {
                GwPlayer[p->m_no].mgScore = p->m_score;
                n++;
            } else {
                GwPlayer[p->m_no].mgScore = 0;
            }
        }
    } else {
        for (; p != end; p = p->next()) {
            if (p->m_dead) {
                n++;
            }
        }
    }
    if (n > 0) {
        return 0;
    }
    return 1;
}

void m511::CPlayer::loseVoice()
{
    s16 ids[4];
    m511::CPlayer *p = m511::CPlayer::playerList.Begin();
    m511::CPlayer *end = m511::CPlayer::playerList.End();
    int n = 0;
    for (; p != end; p = p->next()) {
        ids[n++] = p->m_charNo;
    }
    CharLoseVoicePlay(ids[0], ids[1], ids[2], ids[3]);
}

void m511::CPlayer::winnerVoice2()
{
    if (s_winner) {
        CharFXPlay(s_winner->m_charNo, 0x1FA);
    }
}

unsigned long m511::CPlayer::getBestScore()
{
    int best = 0x4650;
    m511::CPlayer *p = m511::CPlayer::playerList.Begin();
    m511::CPlayer *end = m511::CPlayer::playerList.End();
    for (; p != end; p = p->next()) {
        if (p->m_dead && p->m_padNo >= 0 && p->m_score < best) {
            best = p->m_score;
        }
    }
    return best;
}

void m511::CPlayer::focusWinner()
{
    if (s_winner) {
        fn_1_B2D4(m511::CCameraObj::GetSingletonPtr(), s_winner->m_no);
    }
}

void m511::CPlayer::getCameraA(int playerNo, HuVecF *target, HuVecF *pos)
{
    m511::CPlayer *p = m511::CPlayer::playerList.Begin();
    m511::CPlayer *end = m511::CPlayer::playerList.End();
    for (; p != end; p = p->next()) {
        if (p->m_no == playerNo) {
            if (p->m_dead) {
                float ang = 90.0f + -p->m_rotY;
                target->x = p->m_pos.x;
                target->y = (float)(100.0 + (double)p->m_pos.y);
                target->z = p->m_pos.z;
                pos->x = (float)((double)p->m_pos.x + 100.0 * (8.0 * cos((3.141592653589793 * (double)ang) / 180.0)));
                pos->y = 300.0f;
                pos->z = (float)((double)p->m_pos.z + 100.0 * (8.0 * sin((3.141592653589793 * (double)ang) / 180.0)));
            } else {
                float ang = -p->m_rotY - 90.0f;
                target->x = (float)((double)p->m_pos.x - 100.0 * (2.0 * cos((3.141592653589793 * (double)ang) / 180.0)));
                target->y = (float)(100.0 + (double)p->m_pos.y);
                target->z = (float)((double)p->m_pos.z - 100.0 * (2.0 * sin((3.141592653589793 * (double)ang) / 180.0)));
                pos->x = (float)((double)p->m_pos.x + 100.0 * (5.0 * cos((3.141592653589793 * (double)ang) / 180.0)));
                pos->y = 300.0f + p->m_pos.y;
                pos->z = (float)((double)p->m_pos.z + 100.0 * (5.0 * sin((3.141592653589793 * (double)ang) / 180.0)));
                float mag = PSVECMag(pos);
                if (mag < 700.0f && pos->y < 160.0f) {
                    pos->y = 160.0f;
                }
            }
            return;
        }
    }
}

void m511::CPlayer::getCameraB(int playerNo, HuVecF *target, HuVecF *pos)
{
    m511::CPlayer *p = m511::CPlayer::playerList.Begin();
    m511::CPlayer *end = m511::CPlayer::playerList.End();
    for (; p != end; p = p->next()) {
        if (p->m_no == playerNo) {
            float ang = 90.0f + -p->m_rotY;
            target->x = p->m_pos.x;
            target->y = (float)(100.0 + (double)p->m_pos.y);
            target->z = p->m_pos.z;
            pos->x = (float)((double)p->m_pos.x + 100.0 * (8.0 * cos((3.141592653589793 * (double)ang) / 180.0)));
            pos->y = 600.0f;
            pos->z = (float)((double)p->m_pos.z + 100.0 * (8.0 * sin((3.141592653589793 * (double)ang) / 180.0)));
            return;
        }
    }
}

void m511::CPlayer::s_move(CPlayer *p)
{
    (p->*(p->m_proc))();
    float speed = p->m_speed;
    m511::CWater *water = m511::CWater::GetSingletonPtr();
    float h = fn_1_1A150(water, &p->m_pos);
    p->m_pos.y = (float)((double)p->m_pos.y + 0.15 * (double)(h - p->m_pos.y));
    HuVecF pos;
    HuVecF rot;
    m511_setVec(&pos, p->m_pos.x, h, p->m_pos.z);
    m511_setVec(&rot, 0.0f, p->m_rotY, 0.0f);
    m511::CBoatSplash *splash = p->m_splash.get();
    fn_1_17544(splash, &pos, &rot, speed);
    if (speed > 0.023148147f) {
        splash->m_emit = 1;
    } else {
        splash->m_emit = 0;
    }
    m511::CBoatShadow *shadow = p->m_shadow.get();
    fn_1_C180(shadow, &pos, &rot);
    float k = 1.0f + 0.001f * (216.0f * speed - 5.0f);
    if (k >= 1.01f) {
        unsigned int &timer = p->m_trailTimer;
        int &idx = p->m_trailIdx;
        if ((timer & 7) == 0) {
            fn_1_17D1C(p->m_trail[idx].get(), &pos, &rot, speed);
            idx = idx + 1;
            idx = idx & 3;
        }
        timer = timer + 1;
    }
    for (int i = 0; i < 4; i++) {
        fn_1_17E6C(p->m_trail[i].get());
    }
    HuVecF normal = fn_1_1A394(water, &p->m_pos);
}

void m511::CPlayer::s_collide(CPlayer *p)
{
    p->m_wall = 0;
    p->collidePlayers();
    unsigned char &wall = p->m_wall;
    wall |= p->checkWall();
    if (CGameObject::GetGlobalPhase() == 2) {
        if (p->m_vibTimer > 0) {
            p->m_vibTimer--;
            if (p->m_dead == 0) {
                omVibrate(p->m_no, 12, 4, 2);
            }
        } else if ((float)p->m_hitCooldown < 6.0f && p->m_padNo >= 0 && p->m_dead == 0) {
            omVibrate(p->m_no, 12, 12, 0);
        }
        p->m_hitCooldown = p->m_hitCooldown + 1;
    }
}

void m511::CPlayer::updateModel()
{
    HU3DMODELID id;
    HuVecF rot;
    HuVecF pos = m_pos;
    float tilt = -m_speedKmh;
    tilt *= 0.5f;
    if (tilt < -20.0f) {
        tilt = -20.0f;
    }
    m511_setVec(&rot, tilt, m_rotY, 0.0f);
    pos.y = (float)((double)m_pos.y - 1.5 * (double)tilt);
    if (m_inWater) {
        id = m_boatModel;
        Hu3DModelAttrSet(id, 1);
        id = m_charModel;
        CharModelAttrReset(m_charNo, 1);
        m_charModel.setRot(rot);
        Mtx a, b, c;
        PSMTXRotRad(a, 'X', 0.017453292f * rot.x);
        PSMTXRotRad(b, 'Y', 0.017453292f * rot.y);
        PSMTXConcat(b, a, a);
        PSMTXRotRad(c, 'Z', 0.017453292f * rot.z);
        PSMTXConcat(c, a, a);
        HuVecF off;
        PSMTXMultVec(a, (Vec *)s_charOffset[m_charNo], &off);
        PSVECAdd(&pos, &off, &off);
        m_charModel.setPos(off);
        setMotion(0, 0);
    } else {
        id = m_boatModel;
        Hu3DModelAttrReset(id, 1);
        id = m_charModel;
        CharModelAttrSet(m_charNo, 1);
        m_boatModel.setRot(rot);
        m_boatModel.setPos(pos);
    }
    fn_1_504(m_no, &pos, tilt, m_rotY);
    fn_1_BA18(&m_pos, m_seHandle0, m_no, m_speedKmh / 60.0f);
    fn_1_BA18(&m_pos, m_seHandle1, m_no, m_speedKmh / 60.0f);
}

void m511::CPlayer::s_goal(CPlayer *p)
{
    p->updateGoal();
}

void m511::CPlayer::updateGoal()
{
    float vx, vy, vz;
    vx = m_vel.x = m_pos.x - m_oldPos.x;
    vy = m_vel.y = m_pos.y - m_oldPos.y;
    vz = m_vel.z = m_pos.z - m_oldPos.z;
    m_speed = (float)(sqrt(vx * vx + vz * vz) / 100.0);
    m_speedKmh = (m_speed * 216000.0f) / 1000.0f;
    if (CGameObject::GetGlobalPhase() == 2) {
        if (m_starNum < 5) {
            HuVecF t;
            fn_1_DAB8(m_starNum, &t);
            float dx = t.x - m_pos.x;
            float dz = t.z - m_pos.z;
            double d = sqrt((double)dx * (double)dx + (double)dz * (double)dz);
            if (d < 150.0) {
                HuAudFXPlay(s_starSe[m_starNum]);
                m_starNum = m_starNum + 1;
                m_vibTimer = 60;
                fn_1_16604(CMgStatus::GetSingletonPtr(), m_no, m_starNum, m_score);
                int idx = m_starNum - 1;
                CStarMan *sm = CStarMan::GetSingletonPtr();
                sm->m_bounce[idx] += 1;
                sm->m_scale[idx] = 0x12;
                new CGlow(this);
            }
        } else if (m_dead == 0 && m_pos.z < -5000.0f) {
            m_dead = 1;
            m_deadPos = m_pos.z;
            m_starNum = m_starNum + 1;
            fn_1_F0D8(m_no);
            fn_1_16604(CMgStatus::GetSingletonPtr(), m_no, m_starNum, m_score);
        }
    }
    updateModel();
    if (CGameObject::GetGlobalPhase() != 2 || m_dead == 1) {
        return;
    }
    fn_1_EED8(m_no, &m_pos, m_starNum, m_rotY);
    m_score = m_score + 1;
}

bool m511::CPlayer::calcPush(HuVecF *a, HuVecF *b, HuVecF *outA, HuVecF *outB)
{
    static double s_range = 160.0;
    float dx = b->x - a->x;
    float dz = b->z - a->z;
    double d = sqrt((double)dx * (double)dx + (double)dz * (double)dz);
    if (d > s_range || 0.0 == d) {
        outA->x = 0.0f;
        outA->y = 0.0f;
        outA->z = 0.0f;
        outB->x = 0.0f;
        outB->y = 0.0f;
        outB->z = 0.0f;
        return 0;
    }
    double ox = ((double)dx * s_range) / d;
    double oz = ((double)dz * s_range) / d;
    double mx = 0.5 * (double)(b->x + a->x);
    double mz = 0.5 * (double)(b->z + a->z);
    ox = ox * 0.5;
    oz = oz * 0.5;
    outA->x = (float)((mx - ox) - (double)a->x);
    outA->z = (float)((mz - oz) - (double)a->z);
    outB->x = (float)((mx + ox) - (double)b->x);
    outB->z = (float)((mz + oz) - (double)b->z);
    return 1;
}

#pragma inline_max_size(2000)
void m511::CPlayer::collidePlayers()
{
    HuVecF pts[3] = { { 0.0f, 0.0f, 100.0f }, { 0.0f, 0.0f, 30.0f }, { 0.0f, 0.0f, -40.0f } };
    CPlayer *o = playerList.Begin();
    CPlayer *end = playerList.End();
    for (; o != end; o = o->next()) {
        if (this != o) {
            float dx = o->m_pos.x - m_pos.x;
            float dz = o->m_pos.z - m_pos.z;
            double d = sqrt((double)dx * (double)dx + (double)dz * (double)dz);
            if (!(d > 400.0) && 0.0 != d) {
                Mtx ma, mb;
                HuVecF mine[3], other[3];
                PSMTXRotRad(ma, 'y', 0.017453292f * m_rotY);
                PSMTXRotRad(mb, 'y', 0.017453292f * o->m_rotY);
                for (int i = 0; i < 3; i++) {
                    PSMTXMultVec(ma, &pts[i], &mine[i]);
                    PSMTXMultVec(mb, &pts[i], &other[i]);
                    mine[i].x += m_pos.x;
                    mine[i].z += m_pos.z;
                    other[i].x += o->m_pos.x;
                    other[i].z += o->m_pos.z;
                }
                for (int i = 0; i < 3; i++) {
                    for (int j = 0; j < 3; j++) {
                        HuVecF pa, pb;
                        bool hit = calcPush(&mine[i], &other[j], &pa, &pb);
                        m_pos.x += pa.x;
                        m_pos.z += pa.z;
                        o->m_pos.x += pb.x;
                        o->m_pos.z += pb.z;
                        for (int k = 0; k < 3; k++) {
                            mine[k].x += pa.x;
                            mine[k].z += pa.z;
                            other[k].x += pb.x;
                            other[k].z += pb.z;
                        }
                        if (hit) {
                            unsigned char snd = 0;
                            if ((float)m_hitCooldown > 30.0f) {
                                m_hitCooldown = 0;
                                snd = 1;
                            }
                            if ((float)o->m_hitCooldown > 30.0f) {
                                o->m_hitCooldown = 0;
                                snd = 1;
                            }
                            if (snd) {
                                HuAudFXPlay(0x6AE);
                            }
                        }
                    }
                }
                checkWall();
                o->checkWall();
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        Mtx m;
        HuVecF pt;
        PSMTXRotRad(m, 'y', 0.017453292f * m_rotY);
        PSMTXMultVec(m, &pts[i], &pt);
        pt.x += m_pos.x;
        pt.z += m_pos.z;
        if (fn_1_19190(&pt, m_no) != 0) {
            m_hitTimer = 60;
            m_boost = 0.0f;
            if ((float)m_hitCooldown > 18.0f) {
                m_hitCooldown = 0;
                fn_1_B864(&m_pos, s_hitSe[m_no], m_no);
            }
        }
    }
}

void m511::CPlayer::setMotion(int motNo, unsigned char loop)
{
    if (m_motNo != motNo) {
        HU3DMODELID id = m_charModel;
        short *ref = &m_mot_id.at(motNo);
        short mot = *ref;
        CharMotionSet(m_charNo, mot);
        CharModelAttrReset(m_charNo, 0x40000002);
        CharMotionTimeSet(m_charNo, 0.0f);
        CharMotionSpeedSet(m_charNo, 1.0f);
        if (loop) {
            CharModelAttrReset(m_charNo, 0x40000001);
        } else {
            CharModelAttrSet(m_charNo, 0x40000001);
        }
        m_motNo = motNo;
    }
}

void m511::CPlayer::proc_start()
{
    m_pos.z = (float)((double)m_pos.z - 8.75);
    if (m_pos.z < 4500.0f) {
        PlayerProc proc = &CPlayer::proc_sail;
        m_proc = proc;
    }
}

void m511::CPlayer::proc_win()
{
    m_inWater = 1;
    updateSteer();
    m_rotY = (float)((double)m_rotY + ((double)(1.5f * m_rotVel) / 60.0));
    if (m_rotY > 180.0f) {
        m_rotY = m_rotY - 360.0f;
    }
    if (m_rotY < -180.0f) {
        m_rotY = m_rotY + 360.0f;
    }
    updateSpeed();
    updateMove();
}

void m511::CPlayer::proc_sail()
{
    updateSteer();
    m_rotY = (float)((double)m_rotY + ((double)(1.5f * m_rotVel) / 60.0));
    if (m_rotY > 180.0f) {
        m_rotY = m_rotY - 360.0f;
    }
    if (m_rotY < -180.0f) {
        m_rotY = m_rotY + 360.0f;
    }
    updateSpeed();
    updateMove();
}

void m511::CPlayer::updateSpeed()
{
    if (m_accel != 0) {
        m_boost = 1.0f;
    } else {
        m_boost = (float)((double)m_boost - 0.15);
        if (m_boost < 0.0f) {
            m_boost = 0.0f;
        }
    }
    if (m_boost > 1.0f) {
        m_boost = 1.0f;
    }
}

void m511::CPlayer::updateMove()
{
    static double s_scale = 60.0;
    double vx = (s_scale * (double)m_vel.x) / 100.0;
    double vy = (s_scale * (double)m_vel.y) / 100.0;
    double vz = (s_scale * (double)m_vel.z) / 100.0;
    HuVecF out, in;
    double len = sqrt(vx * vx + vz * vz);
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = len;
    Mtx m, inv;
    PSMTXRotRad(m, 'y', 0.017453292f * m_rotY);
    PSMTXMultVec(m, &in, &out);
    vx = 0.01 * (99.0 * vx + out.x);
    vy = 0.01 * (99.0 * vy + out.y);
    vz = 0.01 * (99.0 * vz + out.z);
    float acc = 1.0f + 0.1f * (float)m_rank;
    float maxAcc = 1.0f;
    if (m_padNo < 0) {
        float lvl[4] = { 0.58f, 0.7f, 0.85f, 0.95f };
        maxAcc = lvl[m_dif];
    }
    if (m_escape != 0) {
        maxAcc = 0.8f;
    }
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = (double)maxAcc * (0.002 * m_boost * acc);
    float rot2 = m_rotY + 0.05 * m_rotVel;
    if (m_rotY > 180.0f) {
        m_rotY = m_rotY - 360.0f;
    }
    if (m_rotY < -180.0f) {
        m_rotY += 360.0f;
    }
    PSMTXRotRad(m, 'y', 0.017453292f * rot2);
    PSMTXMultVec(m, &in, &out);
    static double s_kick = 3000.0 / s_scale;
    vx = vx + s_kick * out.x;
    vy = vy + s_kick * out.y;
    vz = vz + s_kick * out.z;
    float f = 1.0f;
    in.x = vx;
    in.y = vy;
    in.z = vz;
    PSMTXInverse(m, inv);
    PSMTXMultVec(inv, &in, &out);
    if (m_wall != 0) {
        if ((float)m_hitCooldown > 60.0f) {
            m_hitCooldown = 0;
            fn_1_B864(&m_pos, s_wallSe[m_no], m_no);
        }
        f *= 3.0f;
    }
    m_hitTimer--;
    if (m_hitTimer < 0) {
        m_hitTimer = 0;
    } else {
        f *= 20.0f;
    }
    if (m_brake != 0) {
        f = f * 5.0;
    }
    HuVecF v2;
    v2.z = out.z - 0.005 * out.z * f;
    v2.x = out.x - 0.007 * out.x * f;
    v2.y = 0.0f;
    float px = out.x;
    PSMTXMultVec(m, &v2, &out);
    m_pos.x = m_pos.x + 100.0 * (out.x / s_scale);
    m_pos.y = m_pos.y + 100.0 * (out.y / s_scale);
    m_pos.z = m_pos.z + 100.0 * (out.z / s_scale);
    m_wall = 0;
    ((px < 0.0f) ? -px : px) > 5.0f;
}

float m511::CPlayer::calcAiSteer()
{
    float steer = 0.0f;
    unsigned char free = 1;
    HuVecF t;
    fn_1_DAB8(m_starNum, &t);
    if (m_starNum > 4) {
        float x = m_pos.x;
        float ax;
        if (x < 0.0f) {
            ax = -x;
        } else {
            ax = x;
        }
        if (ax > 500.0f) {
            t.z = -4500.0f;
        }
    }
    float sq = m_pos.x * m_pos.x + m_pos.z * m_pos.z;
    float r = sqrt(sq);
    if (r < 1250.0) {
        float ang = 180.0 * (atan2(-m_pos.x, -m_pos.z) / 3.141592653589793);
        steer = fn_1_884(ang, m_rotY);
        float a;
        if (steer < 0.0f) {
            a = -steer;
        } else {
            a = steer;
        }
        if (a < 75.0f) {
            free = 0;
            if (steer >= 0.0f) {
                steer = 75.0f - steer;
            } else {
                steer = -75.0f + steer;
            }
        }
    }
    if (free != 0) {
        float ang2 = 180.0 * (atan2(t.x - m_pos.x, t.z - m_pos.z) / 3.141592653589793);
        steer = -fn_1_884(ang2, m_rotY);
    }
    float out = steer / 20.0f;
    if (out > 1.0f) {
        out = 1.0f;
    }
    if (out < -1.0f) {
        out = -1.0f;
    }
    if (free == 0) {
        m_accel = 1;
        return out;
    }
    float a2;
    if (steer < 0.0f) {
        a2 = -steer;
    } else {
        a2 = steer;
    }
    if (a2 < 30.0f) {
        m_accel = 1;
    } else {
        m_accel = 0;
    }
    float lim = (float)(s_aiOrder[m_no] * 15 + 60);
    float a3;
    if (steer < 0.0f) {
        a3 = -steer;
    } else {
        a3 = steer;
    }
    if (a3 > lim) {
        m_brake = 1;
    }
    return out;
}

float m511::CPlayer::calcAiReturn()
{
    m_escape = 1;
    HuVecF t;
    float steer = 0.0f;
    int zone = 4;
    if (m_pos.x < 5200.0f && m_pos.z < -5000.0f) {
        zone = 0;
    }
    if (m_pos.x > 5000.0f && m_pos.z < 5200.0f) {
        zone = 1;
    }
    if (m_pos.x > -5200.0f && m_pos.z > 5000.0f) {
        zone = 2;
    }
    if (m_pos.x < -5000.0f && m_pos.z > -5200.0f) {
        zone = 3;
    }
    float x = m_pos.x;
    float ax;
    if (x < 0.0f) {
        ax = -x;
    } else {
        ax = x;
    }
    if (ax < 5200.0f) {
        float z = m_pos.z;
        float az;
        if (z < 0.0f) {
            az = -z;
        } else {
            az = z;
        }
        if (az < 5200.0f) {
            zone = 4;
        }
    }
    switch (zone) {
    case 0:
        t.x = 1000.0f + m_pos.x;
        t.z = -5400.0f;
        break;
    case 1:
        t.x = 5400.0f;
        t.z = (float)(1000.0 + (double)m_pos.z);
        break;
    case 2:
        t.x = m_pos.x - 1000.0f;
        t.z = 5400.0f;
        break;
    case 3:
        t.x = -5400.0f;
        t.z = (float)((double)m_pos.z - 1000.0);
        break;
    case 4: {
        float x2 = m_pos.x;
        float ax2;
        if (x2 < 0.0f) {
            ax2 = -x2;
        } else {
            ax2 = x2;
        }
        float z2 = m_pos.z;
        float az2;
        if (z2 < 0.0f) {
            az2 = -z2;
        } else {
            az2 = z2;
        }
        if (ax2 > az2) {
            if (m_pos.x > 0.0f) {
                t.x = 5400.0f;
            } else {
                t.x = -5400.0f;
            }
            t.z = m_pos.z;
        } else {
            t.x = m_pos.x;
            if (m_pos.z > 0.0f) {
                t.z = 5400.0f;
            } else {
                t.z = -5400.0f;
            }
        }
        break;
    }
    }
    float ang = 180.0 * (atan2(t.x - m_pos.x, t.z - m_pos.z) / 3.141592653589793);
    steer = -fn_1_884(ang, m_rotY);
    float out = steer / 20.0f;
    if (out > 1.0f) {
        out = 1.0f;
    }
    if (out < -1.0f) {
        out = -1.0f;
    }
    float a;
    if (steer < 0.0f) {
        a = -steer;
    } else {
        a = steer;
    }
    if (a < 30.0f) {
        m_accel = 1;
    } else {
        m_accel = 0;
    }
    return out;
}

void m511::CPlayer::updateSteer()
{
#ifdef TARGET_PC
    unsigned int btn = (m_padNo < 0) ? 0 : HuPadBtn[m_padNo]; /* -1: a computer player */
#else
    unsigned int btn = HuPadBtn[m_padNo];
#endif
    m_accel = 0;
    m_brake = 0;
    int phase = CGameObject::GetGlobalPhase();
    if (phase == 0 || phase == 1) {
        return;
    }
    float steer = 0.0f;
    if (m_padNo < 0 || m_dead == 1 || phase != 2) {
        if (m_dead != 0 || phase != 2) {
            if (m_dead != 0) {
                steer = calcAiReturn();
            } else {
                m_accel = 0;
                m_accel = m_brake;
            }
        } else {
            steer = calcAiSteer();
        }
    } else {
        steer = 0.017857144f * (float)(s8)HuPadStkX[m_padNo];
        if ((btn & 0x100) != 0) {
            m_accel = 1;
        }
        if ((btn & 0x200) != 0) {
            m_brake = 1;
        }
    }
    m_steer = (float)((double)m_steer + (0.1 * (double)(steer - m_steer)));
    m_rotVel = m_rotVel - 8.0f * steer;
    m_rotVel *= 0.9f;
}

int m511::CPlayer::checkWall()
{
    if (m_escape != 0) {
        float x = m_pos.x;
        float ax = (x < 0.0f) ? -x : x;
        float z = m_pos.z;
        float az = (z < 0.0f) ? -z : z;
        if (ax < 5200.0f && ax > 500.0f && az < 5200.0f) {
            float dx = 5200.0f - ax;
            float dx2 = ax - 500.0f;
            float dz = 5200.0f - az;
            if (dz < dx && dz < dx2) {
                if (m_pos.z > 0.0f) {
                    m_pos.z = 5200.0f;
                } else {
                    m_pos.z = -5200.0f;
                }
            } else if (dx < dx2) {
                if (m_pos.x > 0.0f) {
                    m_pos.x = 5200.0f;
                } else {
                    m_pos.x = -5200.0f;
                }
            } else if (m_pos.x > 0.0f) {
                m_pos.x = 500.0f;
            } else {
                m_pos.x = -500.0f;
            }
        }
        return 0;
    }
    int phase = CGameObject::GetGlobalPhase();
    if (phase == 0 || phase == 1) {
        return 0;
    }
    int hit = 0;
    if (m_pos.x > 4800.0f) {
        m_pos.x = 4800.0f;
        hit = 1;
    }
    if (m_pos.x < -4800.0f) {
        m_pos.x = -4800.0f;
        hit = 1;
    }
    if (m_pos.z > 4800.0f) {
        m_pos.z = 4800.0f;
        hit = 1;
    }
    float cx = m_pos.x;
    float cz = m_pos.z;
    double r = sqrt((double)cx * (double)cx + (double)cz * (double)cz);
    if (r < 700.0) {
        m_pos.x = 700.0 * (cx / r);
        m_pos.z = 700.0 * (cz / r);
        hit = 1;
        return hit;
    }
    if (m_pos.z < -4800.0f) {
        if (m_starNum < 5) {
            m_pos.z = -4800.0f;
            hit = 1;
        } else {
            float depth = -m_pos.z - 4800.0f;
            float x = m_pos.x;
            float over = ((x < 0.0f) ? -x : x) - 500.0f;
            if (over > 0.0f) {
                if (depth <= over) {
                    m_pos.z = -4800.0f;
                    hit = 1;
                } else if (m_pos.x > 0.0f) {
                    m_pos.x = 500.0f;
                    hit = 1;
                } else {
                    m_pos.x = -500.0f;
                    hit = 1;
                }
            }
            if (m_pos.z < -8000.0f) {
                m_pos.z = -8000.0f;
            }
        }
    }
    return hit;
}

extern "C" void fn_1_1533C(CLinkList<m511::CPlayer> *list, void (*func)(m511::CPlayer *))
{
    fn_1_1539C(list->Begin(), list->End(), func);
}

extern "C" void fn_1_1539C(m511::CPlayer *begin, m511::CPlayer *end, void (*func)(m511::CPlayer *))
{
    while (begin != end) {
        func(begin);
        begin = begin->next();
    }
}
