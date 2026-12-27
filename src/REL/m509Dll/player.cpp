#define M509_REAL_MATH
#include <math.h>
#include "REL/m509Dll.h"
#include "game/charman.h"
#include "game/audio.h"
#include "game/object.h"
#include "game/pad.h"

// TODO(shared header): libc decl missing
extern "C" {
void abort(void);
#ifndef TARGET_PC
void *memmove(void *dst, const void *src, unsigned long n);
#endif
}
#ifdef TARGET_PC
#include <string.h>
#include <stdio.h>
#endif

#define NUMBEROF_MOTION 6

extern "C" {
// camera.cpp
s16 fn_1_E1A0(HuVecF *pos);
s16 fn_1_E4B4(HuVecF *pos);
}

static CTickTimer lbl_1_bss_88(120);
static CTickTimer lbl_1_bss_8C(210);
static CTickTimer lbl_1_bss_90(210);
static m509::CPlayer *lbl_1_bss_94;
CLinkList<m509::CPlayer> m509::CPlayer::playerList;

static void fn_1_101E4(m509::CPlayer *player);
static void fn_1_102D4(m509::CPlayer *player);
static void fn_1_11EA8(m509::CPlayer *player);
static void fn_1_123E4(m509::CPlayer *player, float ox, float oz, float lx, float lz, int cx, int cz);
static bool fn_1_10F78(m509::CPlayer *player, float x, float z);
static u8 fn_1_111C8(float x, float z);
static void fn_1_12744(CLinkNodeBase *list, void (*func)(m509::CPlayer *));
static void fn_1_127A4(m509::CPlayer *begin, CLinkNodeBase *end, void (*func)(m509::CPlayer *));

static inline int AngleToFix(double deg)
{
    return (int)deg;
}

static inline int WrapAngle(int a, int b)
{
    return (((a - b) - 0x8000) & 0xFFFF) - 0x8000;
}

static inline float FixToAngle(int fix)
{
    return 0.0054931640625 * fix;
}

static inline float SubAngleI(float a, float b)
{
    int ia = AngleToFix(182.04444444444445 * a);
    int ib = AngleToFix(182.04444444444445 * b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

static float fn_1_EE38(float a, float b)
{
    int ia = AngleToFix(182.04444444444445 * a);
    int ib = AngleToFix(182.04444444444445 * b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

static inline float SubAngleMaxI(float a, float b, float max)
{
    float diff = SubAngleI(a, b);
    float ret;
    if (diff < -max) {
        ret = -max;
    } else if (diff > max) {
        ret = max;
    } else {
        ret = diff;
    }
    return ret;
}

static float fn_1_EEF0(float a, float b, float max)
{
    float diff = SubAngleI(a, b);
    float ret;
    if (diff < -max) {
        ret = -max;
    } else if (diff > max) {
        ret = max;
    } else {
        ret = diff;
    }
    return ret;
}

static inline void SetVec(HuVecF *vec, double x, double y, double z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static void fn_1_F054(HuVecF *pos, int no)
{
    float x = 1540.0f;
    float z = 1100.0f;
    switch (no) {
    case 0:
        z = -z;
        x = -x;
        break;
    case 1:
        z = -z;
        break;
    case 2:
        x = -x;
        break;
    }
    SetVec(pos, x, 125.0f, z);
}

void m509::CPlayer::removePlayer()
{
    while (!playerList.IsEmpty()) {
        delete playerList.Last();
    }
}

m509::CPlayer::CPlayer(int no)
    : m_unk40(0),
      m_model(GwPlayerConf[no].charNo, 1),
      m_mot_id()
{
    playerList.InsertBack(this);
    m_no = no;
    m_charNo = GwPlayerConf[no].charNo;
    m_dif = GwPlayerConf[no].dif;
    m_padNo = GwPlayerConf[no].type != 0 ? -1 : GwPlayerConf[no].padNo;
    m_rotY = m_targetRotY = 0.0f;
    m_unk20 = 0;
    m_motNo = -1;
    m_hitTimer = 0;
    m_stunTimer = 0;
    m_cell = -1;
    m_reached = 0;
    m_blink = 0;
    m_frame = 0;
    m_thinkTimer = 0;
    m_mot_id.clear();
    m_mot_id.reserve(6);
    createMotion(0x8C0000);
    s16 mot;
    mot = createMotion(0x8C0001);
    CharNpcDustVoiceOffSet(m_model, mot, 0);
    mot = createMotion(0x8C0002);
    CharNpcDustVoiceOffSet(m_model, mot, 1);
    createMotion(0x8C0006);
    createMotion(0x8C0031);
    createMotion(0x8C0024);
    ((m_mot_id.size() == NUMBEROF_MOTION) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "player.cpp", 148)));
    CharMotionDataClose(m_charNo);
    Hu3DModelLayerSet(m_model, 3);
    Hu3DModelCameraSet(m_model, 1);
    fn_1_F054(&m_pos, no);
    m_model.setPos(m_pos);
    setProc(&proc_start);
}

s16 m509::CPlayer::createMotion(int dataNum)
{
    s16 motId = CharMotionCreate(m_charNo, dataNum);
    short **pd = &m_mot_id.m_data;
    short *pos = *pd + m_mot_id.m_size;
    m_mot_id.insert(pos, 1, motId);
    return motId;
}

void m509::CPlayer::UpdateAll()
{
    fn_1_12744((CLinkNodeBase *)&playerList, fn_1_101E4);
    CPlayer *first = playerList.Begin();
    if (first != playerList.End()) {
        first->removeLink();
        playerList.InsertBack(first);
    }
}

bool m509::CPlayer::CheckGoal()
{
    CPlayer *p = playerList.Begin();
    CPlayer *end = playerList.End();
    int count;
    lbl_1_bss_94 = 0;
    count = 0;
    for (; p != end; p = p->next()) {
        if (p->m_reached) {
            CMinigameCore::AddWinner(p->m_no);
            lbl_1_bss_94 = p;
            count++;
        }
    }
    if (count == 0) {
        return false;
    }
    if (count != 1) {
        lbl_1_bss_94 = 0;
    }
    return true;
}

void m509::CPlayer::StartGoal()
{
    if (lbl_1_bss_94 != 0) {
        m509::CCameraObj::GetSingletonPtr()->setProc_E560();
    }
    CPlayer *p = playerList.Begin();
    CPlayer *end = playerList.End();
    for (; p != end; p = p->next()) {
        s16 mdl = p->m_model;
        Hu3DModelAttrReset(mdl, 1);
        p->m_blink = 0;
        p->setProc(&CPlayer::proc_goal);
        p->m_unk40 = 1;
    }
}

void m509::CPlayer::ResetCells()
{
    CPlayer *p;
    CPlayer *end;
    for (p = playerList.Begin(), end = playerList.End(); p != end; p = p->next()) {
        p->m_cell = -1;
    }
}

void m509::CPlayer::proc_goal()
{
    float dist;
    if (lbl_1_bss_94 != 0 && m_reached) {
        static const HuVecF center = { 0.0f, 125.0f, 0.0f };
        HuVecF c = center;
        HuVecF d;
        PSVECSubtract(&c, &m_pos, &d);
        dist = PSVECMag(&d);
        m_speed = 0.6f;
        if (dist > 10.0f) {
            PSVECScale(&d, &d, 1.0f / dist);
            move(&d);
            setMotion(2, false);
            return;
        }
        m_pos.x = 0.0f;
        m_pos.z = 0.0f;
    }
    {
        float v = SubAngleMaxI(0.0f, m_rotY, 13.666667f);
        float av;
        m_rotY = m_rotY + v;
        if (v < 0.0f) {
            av = -v;
        } else {
            av = v;
        }
        if (av < 0.01f) {
            setMotion(0, false);
        } else {
            m_unk40 = 0x12;
        }
        m_speed = 0.0f;
    }
}

bool m509::CPlayer::StartEnd()
{
    s16 charNos[4];
    CPlayer *p = playerList.Begin();
    CPlayer *end = playerList.End();
    bool ret = true;
    int n = 0;
    for (; p != end; p = p->next()) {
        charNos[n++] = p->m_charNo;
        s16 mdl = p->m_model;
        Hu3DModelAttrReset(mdl, 1);
        p->m_blink = 0;
        p->m_stunTimer = 0;
        if (p->m_reached) {
            p->setProc(&CPlayer::proc_win);
            ret = false;
        } else {
            p->setProc(&CPlayer::proc_lose);
        }
    }
    if (ret) {
        CharLoseVoicePlay(charNos[0], charNos[1], charNos[2], charNos[3]);
    }
    return ret;
}

void m509::CPlayer::proc_win()
{
    setMotion(3, true);
}

void m509::CPlayer::proc_lose()
{
    setMotion(4, true);
}

void m509::CPlayer::createStartSpr()
{
    int charNos[4];
    CPlayer *p = playerList.Begin();
    CPlayer *end = playerList.End();
    int n = 0;
    for (; p != end; p = p->next()) {
        charNos[n++] = p->m_charNo;
    }
    new CStartSpr(charNos);
}

void m509::CPlayer::GetCameraPos(HuVecF *out)
{
    CPlayer *p = playerList.Begin();
    CPlayer *end = playerList.End();
    float maxX = 770.0f;
    float minX = -770.0f;
    float maxZ = 880.0f;
    float minZ = -1100.0f;
    for (; p != end; p = p->next()) {
        float x = p->m_pos.x;
        float z = p->m_pos.z;
        float t = 550.0 + x;
        if (t > maxX) {
            maxX = t;
        }
        t = x - 550.0;
        if (t < minX) {
            minX = t;
        }
        t = 660.0f + z;
        if (t > maxZ) {
            maxZ = t;
        }
        t = z - 880.0f;
        if (t < minZ) {
            minZ = t;
        }
    }
    out->x = 0.5f * (maxX + minX);
    out->z = 0.5f * (maxZ + minZ);
    float w = maxX - minX;
    float h = maxZ - minZ;
    if (w > h) {
        out->y = w;
        return;
    }
    out->y = h;
}

static void fn_1_101E4(m509::CPlayer *p)
{
    HuVecF rot;
    p->m_prevPos.x = p->m_pos.x;
    p->m_prevPos.y = p->m_pos.y;
    p->m_prevPos.z = p->m_pos.z;
    (p->*p->m_proc)();
    p->m_frame++;
    fn_1_102D4(p);
    fn_1_11EA8(p);
    double angle = p->m_rotY;
    rot.x = 0.0f;
    rot.y = angle;
    rot.z = 0.0f;
    p->m_model.setRot(rot);
    p->m_model.setPos(p->m_pos);
    CharModelVoicePanSet(p->m_charNo, fn_1_E4B4(&p->m_pos));
    CharModelVoiceVolSet(p->m_charNo, fn_1_E1A0(&p->m_pos));
}

static void fn_1_102D4(m509::CPlayer *self)
{
    using m509::CPlayer;
    HuVecF selfPos;
    HuVecF oPos;
    HuVecF diff;
    HuVecF a;
    HuVecF b;
    selfPos = self->m_pos;
    if (self->m_hitTimer > 0) {
        self->m_hitTimer--;
    }
    CPlayer *o = CPlayer::playerList.Begin();
    CPlayer *end = CPlayer::playerList.End();
    for (; o != end; o = o->next()) {
        if (self != o) {
            oPos = o->m_pos;
            PSVECSubtract(&o->m_pos, &self->m_pos, &diff);
            float dist = PSVECMag(&diff);
            if (!(dist >= 120.0f)) {
                float half = 0.5f;
                float other = 1.0f - half;
                PSVECScale(&diff, &diff, (120.0f - dist) / dist);
                PSVECScale(&diff, &a, 1.05f * -half);
                PSVECScale(&diff, &b, 1.05f * other);
                PSVECAdd(&a, &self->m_pos, &self->m_pos);
                PSVECAdd(&b, &o->m_pos, &o->m_pos);
                o->m_hitTimer = other >= 0.5f ? 5 : 0;
                float cx = (1650.0f + oPos.x) / 100.0f;
                float cz = (1210.0f + oPos.z) / 100.0f;
                int ox = (int)(cx / 2.2f);
                int oz = (int)(cz / 2.2f);
                float nx = (1650.0f + o->m_pos.x) / 100.0f;
                float nz = (1210.0f + o->m_pos.z) / 100.0f;
                int ox2 = (int)(nx / 2.2f);
                int oz2 = (int)(nz / 2.2f);
                if (ox != ox2) {
                    o->m_pos.x = oPos.x;
                }
                if (oz != oz2) {
                    o->m_pos.z = oPos.z;
                }
            }
        }
    }
}

void m509::CPlayer::setMotion(int no, bool loop)
{
    HU3DMODELID mdl = m_model;
    short *pmot = &m_mot_id.at(no);
    HU3DMOTID mot = *pmot;
    if (m_motNo != no) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        CharMotionShiftSet(m_charNo, mot, 0.0f, 8.0f, !loop ? 0x40000001 : 0);
        m_motNo = no;
    }
}

void m509::CPlayer::blink(bool on)
{
    HU3DMODELID mdl = m_model;
    if (on) {
        if (m_frame & 1) {
            Hu3DModelAttrSet(mdl, 1);
        } else {
            Hu3DModelAttrReset(mdl, 1);
        }
        m_blink = 1;
        return;
    }
    if (m_blink) {
        Hu3DModelAttrReset(mdl, 1);
        m_blink = 0;
    }
}

void m509::CPlayer::proc_start()
{
    setMotion(0, false);
    setProc(&proc_main);
}

void m509::CPlayer::proc_main()
{
    HuVecF dir;
    getMoveDir(&dir);
    if (m_stunTimer > 0) {
        setMotion(5, false);
        if (m_stunTimer > 15.0) {
            omVibrate(m_no, 12, 12, 0);
        }
        m_pos.x = m_pos.x + dir.x;
        m_pos.z = m_pos.z + dir.z;
        blink(true);
        return;
    }
    blink(false);
    if (move(&dir)) {
        if (m_stunTimer == 0) {
            int mot;
            if (m_speed > 0.5f) {
                mot = 2;
            } else {
                mot = 1;
            }
            setMotion(mot, false);
        }
    } else {
        setMotion(0, false);
    }
}

void m509::CPlayer::proc_10B34()
{
    setMotion(3, true);
}

bool m509::CPlayer::move(HuVecF *dir)
{
    HuVecF fwd;
    HuVecF d;
    if (m_speed < 0.01f) {
        Hu3DMotionSpeedSet(m_model, 1.0f);
        return false;
    }
    Hu3DMotionSpeedSet(m_model, 0.75 * (1.5f * m_speed));
    m_targetRotY = 180.0 * (atan2(dir->x, dir->z) / 3.141592653589793);
    {
        float v = SubAngleMaxI(m_targetRotY, m_rotY, 13.666667f);
        m_rotY = m_rotY + v;
    }
    float rad = (3.141592653589793 * m_rotY) / 180.0;
    double c = cos(rad);
    fwd.x = sin(rad);
    fwd.y = 0.0f;
    fwd.z = c;
    float dot = PSVECDotProduct(&fwd, dir);
    if (dot < 0.0f) {
        return true;
    }
    float scale = 6.75f;
    scale *= 1.6666666666666667 * dot;
    PSVECScale(&fwd, &d, scale * m_speed);
    PSVECAdd(&d, &m_pos, &m_pos);
    return true;
}

static bool fn_1_10F78(m509::CPlayer *p, float x, float z)
{
    int cell;
    bool changed;
    int ci;
    int cj;
    ci = (int)((1650.0f + x) / 220.0f);
    cj = (int)((1210.0f + z) / 220.0f);
    changed = false;
    cell = ci + (cj << 8);
    if (cell != p->m_cell) {
        p->m_cell = cell;
        changed = true;
    }
    return changed;
}

static u8 fn_1_11020(m509::CPlayer *p)
{
    u8 ret = m509::CMaze::GetSingletonPtr()->getWall(p->m_pos.x, p->m_pos.z);
    u8 walls = m509::CMaze::GetSingletonPtr()->getWallBits(p->m_pos.x, p->m_pos.z);
    int n = (u8)((walls & 0x80) > 0) + (u8)((walls & 0x40) > 0) + (u8)((walls & 8) > 0) + (u8)((walls & 4) > 0);
    if (n < 2) {
        switch (p->m_dif) {
        case 0:
            p->m_thinkTimer = 0x3C;
            break;
        case 1:
            p->m_thinkTimer = 0x24;
            break;
        case 2:
            p->m_thinkTimer = 0x12;
            break;
        case 3:
            p->m_thinkTimer = 0;
            break;
        }
    }
    return ret;
}

static u8 fn_1_111C8(float x, float z)
{
    float fx = 1650.0f + x;
    float fz = 1210.0f + z;
    int ci = (int)(fx / 220.0f);
    int cj = (int)(fz / 220.0f);
    u8 bits = 0;
    fx = (fx - 220.0f * (float)ci) / 220.0f - 0.5;
    fz = (fz - 220.0f * (float)cj) / 220.0f - 0.5;
    if (fx > 0.2) {
        bits |= 1;
    }
    if (fx < -0.2) {
        bits |= 2;
    }
    if (fz > 0.2) {
        bits |= 4;
    }
    if (fz < -0.2) {
        bits |= 8;
    }
    return bits;
}

void m509::CPlayer::getMoveDir(HuVecF *dir)
{
    m_speed = 0.0f;
    dir->x = 0.0f;
    dir->y = 0.0f;
    dir->z = 0.0f;
    if (CGameObject::GetGlobalPhase() == 2) {
        float vx = 0.0f;
        float vz = 0.0f;
        if (m_padNo < 0) {
            if (fn_1_10F78(this, m_pos.x, m_pos.z)) {
                m_dirBits = fn_1_11020(this);
            }
            switch (m_dirBits & 7) {
            case 1:
                vx = 0.0f;
                vz = 1.0f;
                break;
            case 2:
                vx = 0.0f;
                vz = -1.0f;
                break;
            case 3:
                vx = -1.0f;
                vz = 0.0f;
                break;
            case 4:
                vx = 1.0f;
                vz = 0.0f;
                break;
            case 5:
                if (m_pos.x > 30.0) {
                    vx = -1.0f;
                }
                if (m_pos.x < -30.0) {
                    vx = 1.0f;
                }
                if (m_pos.z > 30.0) {
                    vz = 1.0f;
                }
                if (m_pos.z < -30.0) {
                    vz = -1.0f;
                }
                break;
            }
            if (m_thinkTimer > 0) {
                m_thinkTimer--;
                vx = vz = 0.0f;
                u8 bits = fn_1_111C8(m_pos.x, m_pos.z);
                if (bits & 1) {
                    vx = -1.0f;
                }
                if (bits & 2) {
                    vx = 1.0f;
                }
                if (bits & 4) {
                    vz = 1.0f;
                }
                if (bits & 8) {
                    vz = -1.0f;
                }
            }
        } else {
            vx = 0.017857144f * HuPadStkX[m_padNo];
            vz = 0.017857144f * HuPadStkY[m_padNo];
        }
        if (m_stunTimer == 0) {
            CMaze *maze = CMaze::GetSingletonPtr();
            if (maze->checkHit(m_pos.x, m_pos.z)) {
                m_stunTimer = 0x3C;
                m_cell = -1;
                s16 pan = fn_1_E4B4(&m_pos);
                HuAudFXPlayVolPan(0x691, fn_1_E1A0(&m_pos), pan);
            }
        }
        if (m_stunTimer > 0) {
            m_stunTimer--;
            float fx = 1650.0f + m_pos.x;
            float fz = 1210.0f + m_pos.z;
            int cx = (int)(fx / 220.0f);
            int cz = (int)(fz / 220.0f);
            fx = (fx - 220.0f * (float)cx) / 220.0f;
            fz = (fz - 220.0f * (float)cz) / 220.0f;
            vx = 4.0f * -(fx - 0.5f);
            vz = 4.0f * (fz - 0.5f);
        }
        dir->x = vx;
        dir->y = 0.0f;
        dir->z = -vz;
        m_speed = PSVECMag(dir);
    }
}

static void fn_1_11D1C(m509::CPlayer *p)
{
    float fpx = (1650.0f + p->m_prevPos.x) / 100.0f;
    float fpz = (1210.0f + p->m_prevPos.z) / 100.0f;
    int cpx = (int)(fpx / 2.2f);
    int cpz = (int)(fpz / 2.2f);
    float fx = (1650.0f + p->m_pos.x) / 100.0f;
    float fz = (1210.0f + p->m_pos.z) / 100.0f;
    int cx = (int)(fx / 2.2f);
    int cz = (int)(fz / 2.2f);
    if (cpx != cx) {
        p->m_pos.x = p->m_prevPos.x;
    }
    if (cpz != cz) {
        p->m_pos.z = p->m_prevPos.z;
    }
}

static void fn_1_11EA8(m509::CPlayer *p)
{
    if (p->m_stunTimer > 0) {
        fn_1_11D1C(p);
    }
    if (p->m_pos.x < -1630.0f) {
        p->m_pos.x = -1630.0f;
    }
    if (p->m_pos.x > 1630.0f) {
        p->m_pos.x = 1630.0f;
    }
    if (p->m_pos.z < -1190.0f) {
        p->m_pos.z = -1190.0f;
    }
    if (p->m_pos.z > 1190.0f) {
        p->m_pos.z = 1190.0f;
    }
    float fx = (1650.0f + p->m_pos.x) / 100.0f;
    float fz = (1210.0f + p->m_pos.z) / 100.0f;
    int cx = (int)(fx / 2.2f);
    int cz = (int)(fz / 2.2f);
    float lx = fx - 2.2f * (float)cx;
    float lz = fz - 2.2f * (float)cz;
    fn_1_123E4(p, 0.0f, 0.0f, lx, lz, cx, cz);
    fn_1_123E4(p, 2.2f, 0.0f, lx, lz, cx, cz);
    fn_1_123E4(p, 0.0f, 2.2f, lx, lz, cx, cz);
    fn_1_123E4(p, 2.2f, 2.2f, lx, lz, cx, cz);
    if (p->m_pos.x < 80.0 && p->m_pos.x > -80.0 && p->m_pos.z < 80.0 && p->m_pos.z > -80.0) {
        p->m_reached = 1;
        m509::CMaze::GetSingletonPtr()->startReach(p->m_charNo);
    }
    m509::CMaze::GetSingletonPtr()->markCell(p->m_charNo, p->m_pos.x, p->m_pos.z);
}

static void fn_1_123E4(m509::CPlayer *p, float ox, float oz, float lx, float lz, int cx, int cz)
{
    float dx = lx - ox;
    float dz = lz - oz;
    float len = sqrt(dx * dx + dz * dz);
    if (len < 1.0f && len > 0.001f) {
        dx = ox + dx / len + 2.2f * (float)cx;
        dz = oz + dz / len + 2.2f * (float)cz;
        p->m_pos.x = 100.0f * (dx - 16.5f);
        p->m_pos.z = 100.0f * (dz - 12.1f);
    }
}

short &m509::ShortVecPod::at(unsigned long idx)
{
    if (idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    short **pd = &m_data;
    return (*pd)[idx];
}

static void fn_1_12744(CLinkNodeBase *list, void (*func)(m509::CPlayer *))
{
    m509::CPlayer *end = (m509::CPlayer *)list;
    m509::CPlayer *begin = (m509::CPlayer *)list->getNextNode();
    fn_1_127A4(begin, (CLinkNodeBase *)end, func);
}

static void fn_1_127A4(m509::CPlayer *begin, CLinkNodeBase *end, void (*func)(m509::CPlayer *))
{
    while ((CLinkNodeBase *)begin != end) {
        func(begin);
        begin = begin->next();
    }
}

// NONMATCHING: the original is a deeply inlined MSL template; this is functionally equivalent
void m509::ShortVecPod::insert(short *pos, unsigned long n, const short &val)
{
    if (n == 0) {
        return;
    }
    unsigned long max = 0x7FFFFFFF;
    if (n > max || m_size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (m_size + n <= m_cap) {
        short *end = m_data + m_size;
        long cnt = end - pos;
        const short *x = &val;
        if (pos + n <= x && x < end) {
            x += n;
        }
        if (cnt != 0) {
            memmove(pos + n, pos, cnt * 2);
        }
        short *d = pos;
        for (unsigned long i = n; i != 0; i--) {
            *d = *x;
            d++;
        }
        m_size += n;
    } else {
        long idx = pos - m_data;
        short *old = m_data;
        unsigned long newSize = m_size + n;
        unsigned long newCap = m_cap ? m_cap : 1;
        while (newSize > newCap) {
            if (newCap < max / 2) {
                newCap *= 2;
            } else {
                newCap = max;
            }
        }
        short *nd = (short *)::operator new(newCap * 2);
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        m_data = nd;
        short *d = nd + idx;
        for (unsigned long i = n; i != 0; i--) {
            *d = val;
            d++;
        }
        if (old) {
            memcpy(m_data, old, idx * 2);
            memcpy(m_data + idx + n, old + idx, (m_size - idx) * 2);
            ::operator delete(old);
        }
        m_size = newSize;
        m_cap = newCap;
    }
}

void m509::ShortVecPod::reserve(unsigned long n)
{
    if (n > m_cap) {
        if (n > 0x7FFFFFFF) {
            fprintf(&__files[2], "vector::reserve length error\n");
            abort();
        }
        short *old = m_data;
        short *nd = (short *)::operator new(n * 2);
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        m_data = nd;
        if (old) {
            memcpy(m_data, old, m_size * 2);
            ::operator delete(old);
        }
        m_cap = n;
    }
}
