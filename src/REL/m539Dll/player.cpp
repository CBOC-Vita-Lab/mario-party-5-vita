#include <string.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "game/gamework.h"
#include "game/charman.h"
#include "game/object.h"
#include "REL/m539Dll.h"

using namespace m539;

#ifndef TARGET_PC
extern "C" {
void *memmove(void *dst, const void *src, unsigned long n); // TODO(shared header): string.h lacks memmove
void abort(void);
int fprintf(void *file, const char *s, ...);
extern char __files[];
}
#else
#include <stdio.h>
#include <stdlib.h>
#endif

#define PLAYER_ASSERT(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "player.cpp", line)))
#define NUMBEROF_MOTION 7

static CTickTimer lbl_1_bss_A48(120);
static CTickTimer lbl_1_bss_A4C(210);
static CTickTimer lbl_1_bss_A50(210);







// ---------------------------------------------------------------------------------------
// CPlayer

CInput *m539::CPlayer::createInput(int index)
{
    if (GwPlayerConf[index].type != 0) {
        return new CInputCom();
    }
    return new CInputMan(index);
}

// NONMATCHING (fn_1_D0B4): structdiff differs only in the CASet<CPlayerList>::sm_ptr / PTMF .data labels and 0x18 bytes of extra
// inline-temp layers in the original (vector reserve/addMotion inlines); the assert text and every call/store match.
m539::CPlayer::CPlayer(int index, CScore *score)
    : m_input(createInput(index))
    , m_motId()
    , m_model(new CModel(GwPlayerConf[index].charNo, 3))
{
    m_timer = 0;
    m_score = score;
    m_model->setCamera(1 << index);
    CASet<CPlayerList>::GetPtr()->InsertBack(this);
    m_index = index;
    m_charNo = GwPlayerConf[index].charNo;
    m_height = CharModelHeightGet(m_charNo);
    m_motion = 0;
    m_motId.m_size = 0; // vector clear()
    m_motId.reserve(7);
    addMotion(0x8C0000);
    addMotion(0x8C0003);
    addMotion(0x8C000B);
    addMotion(0x8700DD);
    addMotion(0x8C0004);
    addMotion(0x8C0030);
    addMotion(0x8C0031);
    ((m_motId.m_size == NUMBEROF_MOTION) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "player.cpp", 0x30)));
    CharMotionDataClose(m_charNo);
    CharModelFxFlagSet(m_charNo, 0);
    HU3DMODELID shadowId = m_model->getMdlId();
    Hu3DModelShadowSet(shadowId);
    Hu3DModelShadowDispOn(shadowId);
    PlayerProc startProc = &proc_E308;
    m_proc = startProc;
    CharMotionShiftSet(m_charNo, m_motId.at(0), 0.0f, 0.0f, 0x40000001);
    setState(0);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_acc.x = 0.0f;
    m_acc.y = 0.0f;
    m_acc.z = 0.0f;
    m_model->setLayer(2);
    m_flag68 = 0;
    m_rotY = 270.0f;
}

void m539::CPlayer::addMotion(u32 id)
{
    s16 mot = CharMotionCreate(m_charNo, id);
    m_motId.insert(m_motId.end(), 1, mot);
}

void m539::CPlayer::update()
{
    register CScore *score;
    register int pan;
    if ((m_index & 1) == 0) {
        pan = 0x30;
    } else {
        pan = 0x50;
    }
    CharModelVoicePanSet(m_charNo, pan);
    CInput *input = m_input.get();
    if (CGameObject::GetGlobalPhase() == CGameObject::PHASE_GAME && (score = m_score, score->m_stopped != 8)) {
        input->read();
    } else {
        input->clearPressed();
    }
    if (m_proc) {
        (this->*m_proc)();
    }
    physics();
    m_model->setPos(m_pos);
    register double ry = m_rotY;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = ry;
    rot.z = 0.0f;
    m_model->setRot(rot);
}

void m539::CPlayer::setMotion(int idx, bool loop)
{
    HU3DMODELID mdlId = m_model->getMdlId(); // result unused by the original
    s16 &motRef = m_motId.at(idx);
    s16 mot = motRef;
    if (m_motion != idx) {
        int start = 0;
        int blend = 3;
        if (idx == 1) {
            switch (GwPlayerConf[m_index].charNo) {
            case 2:
            case 5:
                start = (int)Hu3DMotionMotionMaxTimeGet(mot);
                blend = 2;
                break;
            }
        }
        CharMotionShiftSet(m_charNo, mot, (float)start, (float)blend, !loop ? 0x40000001 : 0);
        m_motion = idx;
    }
}

void m539::CPlayer::physics()
{
    m_acc.y += -3.3333333333333335;
    HuVecF avg;
    avg.x = m_vel.x;
    avg.y = m_vel.y;
    avg.z = m_vel.z;
    VECAdd(&m_acc, &m_vel, &m_vel);
    m_acc.x = 0.0f;
    m_acc.y = 0.0f;
    m_acc.z = 0.0f;
    VECAdd(&m_vel, &avg, &avg);
    VECScale(&avg, &avg, 0.5f);
    VECAdd(&avg, &m_pos, &m_pos);
    if (m_pos.y < 0.0f) {
        m_pos.y = 0.0f;
        m_vel.y = 0.0f;
    }
}

void m539::CPlayer::setState(int state)
{
    switch (state) {
    case 2:
        break;
    case 0:
        setMotion(0, false);
        break;
    case 1:
        setMotion(1, true);
        switch (GwPlayerConf[m_index].charNo) {
        case 5:
        case 2:
            m_acc.y = m_acc.y + 27.5;
            break;
        case 6:
            m_acc.y = m_acc.y + 30.833333333333336;
            break;
        default:
            m_acc.y = m_acc.y + 33.333333333333336;
            break;
        }
        break;
    case 3:
        Hu3DMotionSpeedSet(m_model->getMdlId(), 1.0f);
        setMotion(4, true);
        break;
    case 4:
        m_vel.x = 0.0f;
        m_vel.y = 0.0f;
        m_vel.z = 0.0f;
        break;
    }
    m_unk38 = state;
    m_unk30 = 0;
}

#pragma inline_max_size(100)
void m539::CPlayer::stateIdle()
{
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    if (m_input->getData().isPressed()) {
        setState(1);
        return;
    }
}

void m539::CPlayer::stateJump()
{
    if (m_vel.y < 0.0f) {
        if (m_flag68 == 0) {
            m_score->stopNextDrum();
            if (GwPlayerConf[m_index].type == 0) {
                omVibrate(m_index, 10, 4, 2);
            }
        }
        setState(2);
        return;
    }
}

void m539::CPlayer::stateFall()
{
    register float d = m_pos.y - 30.000002f;
    if (d <= 0.0f) {
        setState(3);
        return;
    }
}

void m539::CPlayer::stateLand()
{
    if (m_pos.y <= 0.0f) {
        m_vel.x = 0.0f;
        m_vel.y = 0.0f;
        m_vel.z = 0.0f;
        if (CharMotionEndCheck(m_charNo)) {
            setState(0);
            return;
        }
    }
}
#pragma inline_max_size(256)

void m539::CPlayer::win()
{
    setMotion(5, true);
    setState(4);
    register int pan;
    if ((m_index & 1) == 0) {
        pan = 0x30;
    } else {
        pan = 0x50;
    }
    CharFXPlayPan(m_charNo, 0x1FA, pan);
}

void m539::CPlayer::lose()
{
    setMotion(6, true);
    setState(4);
}

void m539::CPlayer::proc_E304()
{
}

void m539::CPlayer::proc_E308()
{
    m_pos.x = 125.0f;
    m_pos.y = 0.0f;
    m_pos.z = -210.0f;
    register int timer = 0x78;
    m_timer = timer;
    PlayerProc next = &proc_E394;
    m_proc = next;
    m_flag68 = 1;
}

// VARS OK (fn_1_E394, E554, E6C0): structdiff differs only in the .data label of the PTMF constant used for setState
void m539::CPlayer::proc_E394()
{
    bool expired = false;
    if (m_timer > 0) {
        if (--m_timer == 0) {
            expired = true;
        }
    }
    if (expired) {
        m_acc.x = m_acc.x - 8.333333333333334;
        m_acc.y += 58.333333333333336;
        setMotion(1, true);
        PlayerProc next = &proc_E554;
        m_proc = next;
    }
}

void m539::CPlayer::proc_E554()
{
    if (m_vel.y > 0.0f && m_pos.y > 250.0f) {
        setMotion(3, true);
    }
    if (m_vel.y < 0.0f) {
        HuVecF &headPos = m_score->getHeadPos(); // unused by the original
        m_score->hitHead();
        PlayerProc p = &proc_E6C0;
        m_proc = p;
    }
}

void m539::CPlayer::proc_E6C0()
{
    m_pos = m_score->getHeadPos();
    if (m_score->getHeadVel().y > 0.0f) {
        m_pos.x = 50.0f;
        PlayerProc p = &proc_E864;
        m_proc = p;
        setMotion(4, true);
        m_score->startDrums();
    }
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
}

void m539::CPlayer::proc_E864()
{
    m_rotY += 10.0f;
    if (m_rotY >= 345.0f) {
        m_rotY = 345.0f;
    }
    if (m_pos.y <= 0.0f) {
        PlayerProc next = &proc_E940;
        m_proc = next;
        setState(0);
        register int timer = 0x1E;
        m_timer = timer;
    }
}

void m539::CPlayer::proc_E940()
{
    bool expired = false;
    if (m_timer > 0) {
        if (--m_timer == 0) {
            expired = true;
        }
    }
    if (expired) {
        PlayerProc next = &proc_E9EC;
        m_proc = next;
        m_flag68 = 0;
        m_score->jackpotEnd();
    }
}

#pragma dont_inline on
void m539::CPlayer::proc_E9EC()
{
    switch (m_unk38) {
    case 0:
        stateIdle();
        break;
    case 1:
        stateJump();
        break;
    case 2:
        stateFall();
        break;
    case 3:
        stateLand();
        break;
    case 4:
        break;
    }
}
#pragma dont_inline reset

// ---------------------------------------------------------------------------------------
// Motion id vector (the original is an inlined MSL std::vector<s16>)

s16 &m539::CMotVec::at(u32 idx)
{
    if (idx >= m_size) {
        fprintf(&__files[0xA0], "vector::at index out of range");
        abort();
    }
    return dataRef()[idx];
}

// NONMATCHING (fn_1_EAE8 insert, fn_1_EE98 reserve): same algorithm as the original MSL vector (checked against the asm: length-error
// abort, in-place memmove + fill, or realloc with doubling capacity, memcpy of the old data). The original has extra inline layers
// (max_size()/capacity() through stack temps, element copy via u16) so it is 0x2C/0x130 bytes longer; no logic difference.
void m539::CMotVec::insert(s16 *pos, u32 n, const s16 &val)
{
    if (n == 0) {
        return;
    }
    const u32 max = 0x7FFFFFFF;
    if (n > max || m_size > max - n) {
        fprintf(&__files[0xA0], "vector::insert length error\n");
        abort();
    }
    if (m_size + n <= m_cap) {
        s16 *end = m_data + m_size;
        int count = end - pos;
        const s16 *x = &val;
        if (end - (count - n) <= x && x < end) {
            x += n;
        }
        if (count != 0) {
            memmove(end + n - count, pos, count * 2);
        }
        for (u32 i = n; i != 0; i--) {
            *pos++ = *x;
        }
        m_size += n;
        return;
    }
    int idx = pos - m_data;
    s16 *old = m_data;
    u32 newSize = m_size + n;
    u32 newCap = m_cap != 0 ? m_cap : 1;
    while (newSize > newCap) {
        if (newCap < (max >> 1)) {
            newCap *= 2;
        } else {
            newCap = max;
        }
    }
    s16 *buf = (s16 *)operator new(newCap * 2);
    if (buf == 0) {
        fprintf(&__files[0xA0], "Memory allocation failure");
        abort();
    }
    m_data = buf;
    s16 *dst = m_data + idx;
    for (u32 i = n; i != 0; i--) {
        *dst++ = val;
    }
    if (old != 0) {
        memcpy(m_data, old, idx * 2);
        memcpy(m_data + idx + n, old + idx, (old + m_size - (old + idx)) * 2);
        operator delete(old);
    }
    m_size = newSize;
    m_cap = newCap;
}

void m539::CMotVec::reserve(u32 n)
{
    if (n > m_cap) {
        if (n > 0x7FFFFFFF) {
            fprintf(&__files[0xA0], "vector::reserve length error\n");
            abort();
        }
        s16 *old = m_data;
        s16 *buf = (s16 *)operator new(n * 2);
        if (buf == 0) {
            fprintf(&__files[0xA0], "Memory allocation failure");
            abort();
        }
        m_data = buf;
        if (old != 0) {
            memcpy(m_data, old, (&old[m_size] - old) * 2);
            operator delete(old);
        }
        m_cap = n;
    }
}
