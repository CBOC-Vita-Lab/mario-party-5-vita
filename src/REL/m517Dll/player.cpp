// structdiff review 2026-12-19: every paired partial (fn_1_15500, 15698, 15724, 15A78, 15BF0, 15C6C, 168A0, 16918, 16A7C, 17614, 178D0, 17FCC,
// 183C4, 184E8, 19B60, 1A0B4) is STRUCT-equal; they differ only by call-name relocations (at()/insert() = fn_1_D778/D7F0, operator new 1E84,
// countOverlaps = fn_1_1A2B8, moveSolo = fn_1_19600). Exception fn_1_16848: original is a class dtor that calls the CGameObject dtor
// (fn_1_2DB4(this,0)) without storing a vptr; here the CInput dtor stores __vt__6CInput. Same observable behaviour (no virtual state used).
#include "REL/m501/m501_math.h"
#include <string.h>
#include <math.h>
#include "game/hu3d.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/flag.h"
#include "game/charman.h"
#include "game/audio.h"
#include "game/object.h"
extern "C" {
#include "game/sprite.h"
}
#include "REL/mg_cpp/assert.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/m517Dll/stage.h"
#include "REL/m517Dll/dust_cloud.h"
#include "REL/m517Dll/player.h"
#include "REL/m517Dll/choro.h"

extern "C" void fn_1_1B9B8(s16 charNo, HuVecF *pos); // audio unit
static inline void playCharSe(s16 charNo, HuVecF *pos)
{
    fn_1_1B9B8(charNo, pos);
}

// TODO(shared header): libc decls missing
extern "C" void abort(void);

// std::vector<short> helpers that live in kuribo.cpp
template <> short &std::__vector_pod<short, std::allocator<short> >::at(unsigned long idx);
template <> void std::__vector_pod<short, std::allocator<short> >::insert(short *pos, unsigned long n, const short &val);
#ifdef TARGET_PC
// GCC needs the explicit specialization declared before its first use (defined further down)
template <> void std::__vector_pod<short, std::allocator<short> >::reserve(unsigned long n);
#endif

// bss 4: singleton pointer of the hands
template <>
MG_SPEC m517::CHandModels *CSingleton<m517::CHandModels>::ms_pointer MG_SPEC_INIT;

static inline float getVecMag(HuVecF *vec)
{
    return VECMag(vec);
}

static const int lbl_1_data_6F4[4] = { 0x4B000D, 0x4B000F, 0x4B0010, 0x4B000E };
static const char *lbl_1_data_73C[4] = { "1p", "3p", "4p", "2p" };

static const GXColor lbl_1_rodata_5D8 = { 0xFF, 0xE0, 0x20, 0x00 };
static const GXColor lbl_1_rodata_610 = { 0xFF, 0xFF, 0xFF, 0x00 };
static const GXColor lbl_1_rodata_624 = { 0xFF, 0xFF, 0xFF, 0x00 };

m517::CHandModels::CHandModels()
{
    for(int i = 0; i < 4; i++) {
        m_model[i] = new CModel(lbl_1_data_6F4[i]);
    }
}

m517::CHandModels::~CHandModels()
{
}

bool m517::CHandModels::getTransform(int idx, HuVecF *pos, HuVecF *rot)
{
    HU3DMODELID mdl = *m_model[idx].get();
    HSFOBJECT *obj = Hu3DModelObjPtrGet(mdl, lbl_1_data_73C[idx]);
    if(obj != NULL) {
        pos->x = obj->mesh.curr.pos.x;
        pos->y = obj->mesh.curr.pos.y;
        pos->z = obj->mesh.curr.pos.z;
        rot->x = obj->mesh.curr.rot.x;
        rot->y = obj->mesh.curr.rot.y;
        rot->z = obj->mesh.curr.rot.z;
        rot->y += 90.0f;
    }
    return Hu3DMotionEndCheck(mdl) == 0;
}

static void countOverlap(int *count, CSphere *a, CSphere *b)
{
    if(a->checkOverlap(b)) {
        (*count)++;
    }
}

void m517::CPlayer::resetPos()
{
    setStartPos(250.0f, -300.0f);
}

void m517::CPlayer::finish()
{
    m_busy = 1;
    m_flagAC = 1;
    if(!m_caught) {
        if(m_isSolo) {
            m_ball.get()->clearVel();
            m_target.x = 0.0f;
        } else {
            m_target.x = 300.0f * (float)(m_slot - 2);
        }
        m_target.z = m_isSolo ? -300.0f : 100.0f;
        m_target.y = 0.0f;
        PlayerProc proc = &CPlayer::procEnd;
        m_proc = proc;
    }
}

static void countOverlaps(CSet<m517::CPlayer> *set, int *count);
static HuVecF getSpawnPos(m517::CPlayer *player);

void m517::CPlayer::setStartPos(float z, float soloZ)
{
    m_sphere.m_pos.y = 0.0f;
    m_sphere.m_pos.z = m_isSolo ? soloZ : z;
    if(m_isSolo) {
        m_sphere.m_pos.x = 0.0f;
        m_ball.get()->reset(&m_sphere.m_pos);
        m_sphere.m_pos.y = m_sphere.m_pos.y + 195.0f;
        return;
    }
    for(int i = -1; i <= 1;) {
        m_sphere.m_pos.x = 100.0f * (3.0f * (float)i);
        int count = 0;
        countOverlaps(CSet<CPlayer>::GetSet(), &count);
        if(count == 0) {
            break;
        }
        i++;
    }
}

static m517::CBall *createBall(int no)
{
    if(GwPlayerConf[no].grp != 0) {
        return NULL;
    }
    return new m517::CBall(no);
}

static CInput *createInput(int no)
{
    if(GwPlayerConf[no].grp == 0) {
        if(GwPlayerConf[no].type != 0) {
            return new CInputAI2(GwPlayerConf[no].dif);
        }
        return new CInputPad(no);
    }
    if(GwPlayerConf[no].type != 0) {
        return new CInputAI(no, GwPlayerConf[no].dif);
    }
    return new CInputPad(no);
}

m517::CPlayer::CPlayer(int no)
    : m_busy(0),
    m_caught(0),
    m_no(no),
    m_charNo(GwPlayerConf[no].charNo),
    m_motion(-1),
    m_isSolo(GwPlayerConf[no].grp == 0),
    m_flagA0(0),
    m_flagAC(0),
    m_arrived(0),
    m_model(new CModel(GwPlayerConf[no].charNo, 2)),
    m_input(createInput(no)),
    m_ball(createBall(no)),
    m_paper(0),
    m_fan(0)
{
    int slot = 0;
    if(GwPlayerConf[no].grp == 0) {
        slot = 0;
    } else {
        for(int i = 0; i <= no; i++) {
            if(GwPlayerConf[i].grp != 0) {
                slot++;
            }
        }
    }
    m_slot = slot;
    CSet<CPlayer>::GetSet()->InsertBack(this);
    m_sphere.m_radius = 60.000004f;
    m_mot_id.clear();
    m_mot_id.reserve(0xE);
    addMotion(0x8C0000);
    addMotion(0x8C0001);
    addMotion(0x8C0002);
    addMotion(0x8C0003);
    addMotion(0x8C0004);
    addMotion(0x8C003A);
    addMotion(0x8C0013);
    addMotion(0x8C0014);
    addMotion(0x8C0051);
    addMotion(0x87002D);
    addMotion(0x870097);
    addMotion(0x870098);
    addMotion(0x8C0030);
    if(!m_isSolo) {
        addMotion(0x8C0031);
    } else {
        addMotion(0x8C002E);
    }
    // 19 Dec review: the original keeps this check in release code (dolphin ASSERT compiled it out)
#define NUMBEROF_MOTION 14
    ((m_mot_id.size() == NUMBEROF_MOTION) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "player.cpp", 0xE3)));
    CharMotionDataClose(m_charNo);
    HU3DMODELID mdl = *m_model.get();
    Hu3DModelShadowSet(mdl);
    Hu3DModelShadowDispOn(mdl);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelCameraSet(mdl, 1);
    CharEffectLayerSet(5);
    if(!m_isSolo) {
        CharModelStepFxSet(m_charNo, 2);
        setMotion(0, 0, 8.0f);
    } else {
        CharModelFxFlagSet(m_charNo, 0);
        setMotion(9, 0, 8.0f);
        m_fan = new CDustFan();
    }
    setStartPos(250.0f, -300.0f);
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_vec70.x = 0.0f;
    m_vec70.y = 0.0f;
    m_vec70.z = 0.0f;
    m_target.x = 0.0f;
    m_target.y = 0.0f;
    m_target.z = 0.0f;
    m_delta.x = 0.0f;
    m_delta.y = 0.0f;
    m_delta.z = 0.0f;
    m_scale.x = 1.0f;
    m_scale.y = 1.0f;
    m_scale.z = 1.0f;
    m_step = 0;
    m_state = 0;
    m_time = 0.0f;
    m_wait = 0x2D;
    CharMotionVoiceOnSet(m_charNo, 0x13, 0);
    PlayerProc proc = &CPlayer::procNone;
    m_proc = proc;
}

void m517::CPlayer::addMotion(unsigned int dataNum)
{
    short mot = CharMotionCreate(m_charNo, dataNum);
    short **pd = &m_mot_id.m_data;
    short *end = *pd + m_mot_id.m_size;
    m_mot_id.insert(end, 1, mot);
}

void m517::CPlayer::update()
{
    CStage *stage;
    CDustFan *fan;
    if(m_proc != 0) {
        (this->*m_proc)();
    }
    m_model.get()->setPos(m_sphere.m_pos);
    m_model.get()->setRot(m_rot);
    if(m_isSolo) {
        stage = CStage::GetSingletonPtr();
        stage->m_pos.x = m_sphere.m_pos.x;
        stage->m_pos.y = m_sphere.m_pos.y;
        stage->m_pos.z = m_sphere.m_pos.z;
        stage->m_pos.y = 0.0f;
        HuVecF pos = m_sphere.m_pos;
        pos.y += 5.0f;
        fan = m_fan.get();
        fan->m_pos.x = pos.x;
        fan->m_pos.y = pos.y;
        fan->m_pos.z = pos.z;
    }
    HuVecF pos = m_sphere.m_pos;
    playCharSe(m_charNo, &pos);
}

void m517::CPlayer::setMotion(int idx, u8 once, float shift)
{
    if(m_motion != 5 || CharMotionEndCheck(m_charNo)) {
        HU3DMODELID mdl = *m_model.get();
        HU3DMOTID mot = m_mot_id.at(idx);
        if(m_motion != idx) {
            Hu3DModelAttrReset(mdl, 0x40000002);
            CharMotionShiftSet(m_charNo, mot, 0.0f, shift, once == 0 ? 0x40000001 : 0);
            m_motion = idx;
        }
    }
}

void m517::CPlayer::procNone()
{
}

void m517::CPlayer::procIntro()
{
    float k;
    switch(m_state) {
        case 0: {
            HuVecF prev = m_sphere.m_pos;
            CHandModels::GetSingletonPtr()->getTransform(m_slot, &m_sphere.m_pos, &m_rot);
            if(m_isSolo) {
                m_sphere.m_pos.y -= m_ball.get()->m_sphere.m_radius;
                m_ball.get()->reset(&m_sphere.m_pos);
                m_sphere.m_pos.y = m_sphere.m_pos.y + 195.0f;
                m_ball.get()->rotate(&prev, &m_sphere.m_pos);
                setMotion(10, 0, 8.0f);
            } else {
                setMotion(2, 0, 8.0f);
            }
            m_time += 1.0 / 60.0;
            if(m_time < 3.0f) {
                break;
            }
            if(m_isSolo) {
                m_goal.x = 0.0f;
                m_goal.y = 0.0f;
            } else {
                m_goal.x = 250.0f * (float)(m_slot - 2);
                m_goal.y = 0.0f;
                CharEffectShoeHitCreate(1, &m_sphere.m_pos, &m_rot);
                setMotion(6, 1, 8.0f);
            }
            float goalZ;
            if(m_isSolo) {
                goalZ = -200.0f;
            } else {
                goalZ = 250.0f;
            }
            m_goal.z = goalZ;
            m_time = 0.0f;
            CharFXPlay(m_charNo, 0x1FD);
            m_state++;
        }
        case 1:
            k = 18.0f;
            if(!m_isSolo) {
                m_sphere.m_pos.x = m_sphere.m_pos.x + (m_goal.x - m_sphere.m_pos.x) / k;
                m_sphere.m_pos.y = m_sphere.m_pos.y + (m_goal.y - m_sphere.m_pos.y) / k;
                m_sphere.m_pos.z = m_sphere.m_pos.z + (m_goal.z - m_sphere.m_pos.z) / k;
                if(m_flagA0 == 0 && m_time > 0.55f) {
                    GXColor color = lbl_1_rodata_5D8;
                    new CDustCloudB(&m_sphere.m_pos);
                    m_flagA0 = 1;
                }
            } else {
                HuVecF prev = m_sphere.m_pos;
                HuVecF pos = m_sphere.m_pos;
                m_sphere.m_pos.x = m_sphere.m_pos.x + (-m_sphere.m_pos.x) / k;
                m_sphere.m_pos.z = m_sphere.m_pos.z + (m_goal.z - m_sphere.m_pos.z) / k;
                pos.y = 0.0f;
                m_ball.get()->reset(&pos);
                m_ball.get()->rotate(&prev, &m_sphere.m_pos);
                HuVecF diff;
                // 19 Dec review fix: the original subtracts m_goal (this+0x94), not m_target (0x88)
                VECSubtract(&pos, &m_goal, &diff);
                if(VECMag(&diff) < 10.0f) {
                    setMotion(9, 1, 16.0f);
                } else {
                    setMotion(11, 0, 8.0f);
                }
            }
            m_time += 1.0 / 60.0;
            if(m_time < 1.8f) {
                break;
            }
            if(!m_isSolo) {
                m_sphere.m_pos = m_goal;
                setMotion(7, 1, 16.0f);
            } else {
                setMotion(9, 0, 8.0f);
            }
            m_rot.y = 0.0f;
            m_state++;
    }
}

void m517::CPlayer::procStart()
{
    if(!m_isSolo) {
        setMotion(0, 0, 16.0f);
    } else {
        setMotion(9, 0, 8.0f);
    }
    PlayerProc proc = &CPlayer::procPlay;
    m_proc = proc;
}

static float lerpAngle(float cur, float target, float rate)
{
    float diff = (float)fmod(target - cur, 360.0);
    if(diff < 0.0f) {
        diff += 360.0f;
    }
    if(diff > 180.0f) {
        diff -= 360.0f;
    }
    float res = (float)fmod(cur + rate * diff, 360.0);
    if(res < 0.0f) {
        res += 360.0f;
    }
    return res;
}

void m517::CPlayer::procPlay()
{
    CInput *input = m_input.get();
    input->poll();
    HuVecF in;
    in.x = input->m_vec.x;
    in.z = input->m_vec.y;
    in.y = input->m_vec.z;
    if(m_isSolo) {
        HuVecF v = in;
        HuVecF *pv = &v;
        moveSolo(pv);
        return;
    }
    HuVecF prev = m_sphere.m_pos;
    HuVecF v = in;
    HuVecF *pv = &v;
    moveRival(pv);
    VECSubtract(&m_sphere.m_pos, &prev, &m_delta);
}

void m517::CPlayer::procCaught()
{
    switch(m_step) {
        case 0:
            omVibrate(m_no, 0xC, 0xC, 0);
            m_timer += 1.0 / 60.0;
            if(m_timer < 0.2f) {
                break;
            }
            m_timer = 0.0f;
            m_step++;
        case 1: {
            m_scale.y += (-m_scale.y) / 12.0f;
            float y = m_scale.y;
            float a = y < 0.0f ? -y : y;
            if(a < 0.1f) {
                break;
            }
            m_scale.y = 0.0f;
            m_vec70.y = 800.0f;
            m_paper = new CPaper(&m_sphere.m_pos, &m_vec70, &m_rot, m_no);
            m_sphere.m_pos.x = m_vec70.x;
            m_sphere.m_pos.y = m_vec70.y;
            m_sphere.m_pos.z = m_vec70.z;
            m_model.get()->setAttr(1);
            m_step++;
        }
        case 2: {
            u8 done = m_paper.get()->getDone();
            if(done != 1) {
                break;
            }
            m_paper = 0;
            m_model.get()->resetAttr(1);
            m_scale.y = 1.0f;
            m_rot.y = 0.0f;
            CharModelAttrReset(m_charNo, 0x40000002);
            setMotion(3, 1, 8.0f);
            GXColor color = lbl_1_rodata_610;
            new CDustCloudA(&m_sphere.m_pos, color, 6);
            m_step++;
        }
        case 3:
            applyGravity();
            if(m_sphere.m_pos.y > 250.0f) {
                break;
            }
            setMotion(4, 1, 8.0f);
            m_step++;
        case 4:
            if(CharMotionEndCheck(m_charNo)) {
                setMotion(8, 0, 8.0f);
                m_sphere.m_pos.y = 250.0f;
                m_vel.y = 0.0f;
                PlayerProc proc = &CPlayer::procIdle;
                m_proc = proc;
            }
    }
    m_model.get()->setScale(m_scale);
}

void m517::CPlayer::procIdle()
{
    m_busy = 0;
}

void m517::CPlayer::hitBall(CBall *ball)
{
    float mag;
    if(m_caught == 0) {
        m_sphere.m_pos.y = 0.0f;
        if(getBusy() != 1) {
            if(m_flagAC == 1) {
                finish();
                return;
            }
            HuVecF delta = ball->m_delta;
            mag = getVecMag(&delta);
            if(!(mag < 6.666666666666667)) {
                setMotion(6, 1, 8.0f);
                m_vec70 = getSpawnPos(this);
                m_vel.x = 0.0f;
                m_vel.y = 0.0f;
                m_vel.z = 0.0f;
                m_timer = 0.0f;
                m_caught = 1;
                HuVecF pos = m_sphere.m_pos;
                pos.y += 100.0f;
                GXColor color = lbl_1_rodata_624;
                new CDustCloudA(&pos, color, 6);
                HU3DMODELID mdl = *m_model.get();
                Hu3DModelShadowDispOff(mdl);
                CharFXPlay(m_charNo, 0x202);
                PlayerProc proc = &CPlayer::procCaught;
                m_proc = proc;
            }
        }
    }
}

void m517::CPlayer::hitChoro(CChoro *choro)
{
    if(m_motion != 5) {
        setMotion(5, 1, 8.0f);
        CharEffectShoeHitCreate(1, &m_sphere.m_pos, &m_rot);
        CharModelCryCreate(m_charNo, 30.0f, 0.8f);
        CharFXPlay(m_charNo, 0x1FD);
        m_wait = 0;
    }
}

void m517::CPlayer::setResult(u8 win)
{
    if(win != 0) {
        setMotion(0xC, 1, 8.0f);
        GWMgCoinBonusSet(m_no, GWMgCoinBonusGet(m_no) + 10);
        CMinigameCore::AddWinner(m_no);
        if(m_isSolo) {
            CharFXPlay(m_charNo, 0x1FA);
        }
    } else {
        setMotion(0xD, 1, 8.0f);
    }
}

static HuVecF getSpawnPos(m517::CPlayer *player)
{
    HuVecF pos;
    int k = player->m_slot - 2;
    pos.x = 150.0f * (float)k;
    pos.y = 0.0f;
    pos.z = -800.0f;
    return pos;
}

void m517::CPlayer::procSoloEnd()
{
    m_sphere.m_pos.y = 0.0f;
    HuVecF prev = m_sphere.m_pos;
    HuVecF diff;
    VECSubtract(&m_target, &prev, &diff);
    float dist = VECMag(&diff);
    int motion = 10;
    if(m_arrived == 0) {
        float speed;
        if(dist < 50.0f) {
            float t = 1.0f - (50.0f - dist) / 50.0f;
            speed = 5.0 * t;
            motion = 11;
            float angle = 180.0 * (atan2(diff.x, diff.z) / 3.141592653589793);
            m_rot.y = lerpAngle(m_rot.y, angle, 0.2f * t);
        } else {
            speed = 10.0f;
            float angle = 180.0 * (atan2(diff.x, diff.z) / 3.141592653589793);
            m_rot.y = lerpAngle(m_rot.y, angle, 0.2f);
        }
        if(dist < 20.0f) {
            m_sphere.m_pos.x = m_target.x;
            m_sphere.m_pos.y = m_target.y;
            m_sphere.m_pos.z = m_target.z;
            m_arrived = 1;
        } else {
            float rad = (3.141592653589793 * m_rot.y) / 180.0;
            m_sphere.m_pos.x = m_sphere.m_pos.x + speed * sin(rad);
            m_sphere.m_pos.z = m_sphere.m_pos.z + speed * cos(rad);
            setMotion(motion, 0, 8.0f);
        }
    } else {
        m_rot.y = lerpAngle(m_rot.y, 0.0f, 0.1f);
        if(m_rot.y < 0.2f || m_rot.y > 359.8f) {
            m_rot.y = 0.0f;
            setMotion(9, 0, 8.0f);
            PlayerProc proc = &CPlayer::procIdle;
            m_proc = proc;
        }
    }
    float radius = m_ball.get()->m_sphere.m_radius;
    m_ball.get()->reset(&m_sphere.m_pos);
    m_sphere.m_pos.y = m_sphere.m_pos.y + 195.0f;
    m_ball.get()->rotate(&prev, &m_sphere.m_pos);
}

void m517::CPlayer::procRivalEnd()
{
    HuVecF pos = m_sphere.m_pos;
    pos.y = 0.0f;
    HuVecF diff;
    VECSubtract(&m_target, &pos, &diff);
    float dist = VECMag(&diff);
    float speed;
    if(dist < 50.0f) {
        float t = 1.0f - (50.0f - dist) / 50.0f;
        speed = 7.5 * t;
        float angle = 180.0 * (atan2(diff.x, diff.z) / 3.141592653589793);
        m_rot.y = lerpAngle(m_rot.y, angle, 0.2f * t);
        setMotion(1, 0, 8.0f);
    } else {
        speed = 10.0f;
        setMotion(2, 0, 8.0f);
        float angle = 180.0 * (atan2(diff.x, diff.z) / 3.141592653589793);
        m_rot.y = lerpAngle(m_rot.y, angle, 0.2f);
    }
    if(dist < 30.000002f) {
        m_sphere.m_pos.x = m_target.x;
        m_sphere.m_pos.y = m_target.y;
        m_sphere.m_pos.z = m_target.z;
        m_rot.y = 0.0f;
        setMotion(0, 0, 8.0f);
        PlayerProc proc = &CPlayer::procIdle;
        m_proc = proc;
        return;
    }
    float rad = (3.141592653589793 * m_rot.y) / 180.0;
    m_sphere.m_pos.x = m_sphere.m_pos.x + speed * sin(rad);
    m_sphere.m_pos.z = m_sphere.m_pos.z + speed * cos(rad);
}

void m517::CPlayer::procEnd()
{
    if(m_isSolo) {
        procSoloEnd();
        return;
    }
    procRivalEnd();
}

static float vecAngle(HuVecF *v)
{
    return (180.0 * atan2(v->x, v->z)) / 3.141592653589793;
}

void m517::CPlayer::moveSolo(HuVecF *in)
{
    HuVecF *src = m_ball.get()->getPos();
    HuVecF *dst = getPos();
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    m_sphere.m_pos.y += 95.0f;
    if(in->y > 0.2f) {
        m_rot.y = lerpAngle(m_rot.y, vecAngle(in), 0.2f);
    }
    float speed = m_ball.get()->getSpeed();
    if(speed < 0.05f) {
        setMotion(9, 0, 8.0f);
    } else {
        float rate = 2.0f * speed;
        if(rate > 1.0f) {
            rate = 1.0f;
        }
        CharMotionSpeedSet(m_charNo, rate);
        if(speed < 0.4f) {
            setMotion(11, 0, 8.0f);
        } else {
            setMotion(10, 0, 8.0f);
        }
    }
    in->y = 0.0f;
    m_ball.get()->setAccel(in);
}

void m517::CPlayer::applyGravity()
{
    HuVecF step = m_vel;
    m_vel.y += 0.27240694444444447;
    step.y = -(0.5f * (step.y + m_vel.y));
    HuVecF pos = m_sphere.m_pos;
    VECAdd(&step, &m_sphere.m_pos, &m_sphere.m_pos);
}

void m517::CPlayer::moveRival(HuVecF *in)
{
    float speed;
    if(m_wait < 0x2D) {
        m_wait++;
        in->y = 0.0f;
    } else if(in->y > 0.2f) {
        m_rot.y = lerpAngle(m_rot.y, vecAngle(in), 0.2f);
    }
    speed = 0.0f;
    float strength = in->y;
    if(strength < 0.1f) {
        setMotion(0, 0, 8.0f);
    } else if(strength < 0.6f) {
        setMotion(1, 0, 8.0f);
        speed = 7.5 * strength;
    } else {
        setMotion(2, 0, 8.0f);
        speed = 10.0f;
    }
    if(m_motion == 5) {
        speed = 4.1666665f;
        omVibrate(m_no, 0xC, 0xC, 0);
    }
    float rad = 0.017453292f * m_rot.y;
    m_vel.x = speed * sin(rad);
    m_vel.z = speed * cos(rad);
    m_sphere.m_pos.y = 0.0f;
    m_vel.y = 0.0f;
    applyGravity();
    clampArena();
}

static inline float getMag3(float x, float y, float z)
{
    HuVecF v;
    v.x = x;
    v.y = y;
    v.z = z;
    return VECMag(&v);
}

void m517::CPlayer::clampArena()
{
    float mag;
    float limit;
    float over;
    double x;
    double z;
    CStage *stage = CStage::GetSingletonPtr();
    z = m_sphere.m_pos.z;
    x = m_sphere.m_pos.x;
    HuVecF flat;
    flat.x = x;
    flat.y = 0.0f;
    flat.z = z;
    mag = getVecMag(&flat);
    limit = 550.0f;
    if(mag > limit) {
        over = limit - mag;
        HuVecF back;
        VECScale(&flat, &back, over / mag);
        VECAdd(&back, &m_sphere.m_pos, &m_sphere.m_pos);
        m_vel.x = 0.0f;
        m_vel.y = 0.0f;
        m_vel.z = 0.0f;
    }
}

void m517::CPlayer::collidePair(CPlayer *a, CPlayer *b)
{
    if(a->m_caught == 0 && b->m_caught == 0) {
        CSphere *other = &b->m_sphere;
        CSphere *self = &a->m_sphere;
        self->resolveOverlap(other, 0.5f, 1.0f);
    }
}

static inline bool overlapChk(CSphere *q, CSphere *p)
{
    return q->checkOverlap(p);
}

static void countOverlaps(CSet<m517::CPlayer> *set, int *count)
{
    m517::CPlayer *a = set->Begin();
    m517::CPlayer *end = set->End();
    m517::CPlayer *last = ((CSet<m517::CPlayer> *)end)->Last();
    for(; a != last;) {
        for(m517::CPlayer *b = a->next(); b != end;) {
            if(overlapChk(a->getSphere(), b->getSphere())) {
                (*count)++;
            }
            b = b->next();
        }
        a = a->next();
    }
}

template <>
void std::__vector_pod<short, std::allocator<short> >::reserve(unsigned long n)
{
    if(n > m_cap) {
        unsigned long max = 0x7FFFFFFF;
        if(n > max) {
            fprintf(&__files[2], "vector::reserve length error\n");
            abort();
        }
        short *old = m_data;
        short *newData = (short *)::operator new(n * sizeof(short));
        if(!newData) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        m_data = newData;
        if(old) {
            memcpy(m_data, old, ((old + m_size) - old) * sizeof(short));
            ::operator delete(old);
        }
        m_cap = n;
    }
}

static CTickTimer lbl_1_bss_A48(120);
static CTickTimer lbl_1_bss_A4C(210);
static CTickTimer lbl_1_bss_A50(210);
