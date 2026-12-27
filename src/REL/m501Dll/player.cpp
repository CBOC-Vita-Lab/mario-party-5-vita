#define private public // CTickTimer::m_tick is set directly by the original code
// The original code treats plain char as signed (stick values), although the module is built with -char unsigned.
#pragma unsigned_char off
#include "REL/m501/m501_math.h"
// TODO(shared header): include/string.h lacks extern "C" guards
extern "C" {
#include <string.h>
}
#include <stdio.h>
#include "game/hu3d.h"
#include "game/charman.h"
// TODO(shared header): include/game/hsfex.h lacks extern "C" guards
extern "C" {
#include "game/hsfex.h"
}
#include "game/pad.h"
#include "game/object.h"
#include "game/gamework.h"
#include "REL/m501/m501_singleton.h"
#include "REL/m501/m501_gameobj.h"
#include "REL/m501/player.h"
#include "REL/m501/aisu.h"
#include "REL/m501/asiato.h"
#include "REL/m501/camera.h"
#include "REL/m501/game_master.h"
#include "REL/m501/m501_random.h"
#undef private

extern "C" void UpdatePlayerEnding__Q24m5017CPlayerFPQ24m5017CPlayer(m501::CPlayer *a, m501::CPlayer *b);
extern "C" void execPlayerListReverse__Q24m5017CPlayerFP13CLinkNodeBasePFPQ24m5017CPlayer_v(CLinkNodeBase *list, void (*func)(m501::CPlayer *, m501::CPlayer *));

static inline void SetVec(HuVecF *vec, double x, double y, double z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline float sq(const float &x)
{
    return x*x;
}

static CTickTimer lbl_1_bss_D8(120);
static CTickTimer lbl_1_bss_DC(210);
static CTickTimer lbl_1_bss_E0(210);

CLinkList<m501::CPlayer> m501::CPlayer::playerList;
static m501::CPlayer *lbl_1_bss_F8;

// Initialised dynamically from a const defined at the end of the file (matches __sinit).
extern const float lbl_1_rodata_36C;
static float lbl_1_bss_FC = lbl_1_rodata_36C;



// TODO(shared header): libc decls missing
extern "C" {
void abort(void);
}
#define NUMBEROF_MOTION 6
extern "C" unsigned int fn_1_F588(std::vector<unsigned int> &list, HuVecF *pos);
extern "C" void fn_1_FBAC(m501::CPlayer *self, std::vector<unsigned int> *list);

s16 m501::CPlayer::getVoicePan(HuVecF *pos)
{
    HuVecF pos2d;
    int pan;
    int ret;
    Hu3D3Dto2D(pos, 1, &pos2d);
    pos2d.x *= 0.11111111f;
    pan = 32.0f+pos2d.x;
    if(pan < 0) {
        ret = 0;
    } else if(pan > 127) {
        ret = 127;
    } else {
        ret = pan;
    }
    return ret;
}

// NONMATCHING: only the .data offsets of the Vec literal differ (structdiff base-offset artifact); logic identical
m501::CPlayer::CPlayer(int no)
    : m_model(GwPlayerConf[no].charNo, 2),
    m_coneModel(m501::CGameMaster::GetConeModel()),
    m_joint(),
    m_mot_id(),
    m_comWait(0),
    m_unk12C(0)
{
    playerList.InsertBack(this);
    m_sphere.m_radius = 80.0f;
    m_no = no;
    m_charNo = GwPlayerConf[no].charNo;
    m_comLevel = (float)(GwPlayerConf[no].dif+1)*0.25f;
    m_padNo = GwPlayerConf[no].type != 0 ? -1 : GwPlayerConf[no].padNo;
    m_angle = m_targetAngle = 53.26265f;
    m_coneJoint = &m_joint;
    m_aisuNum = 0;
    m_winner = false;
    m_motNo = -1;
    m_coneScale = 1.0f;
    MTXIdentity(m_mtx);
    Hu3DModelShadowSet(m_model);
    Hu3DModelShadowDispOn(m_model);
    Hu3DModelLayerSet(m_model, 0);
    Hu3DModelCameraSet(m_model, HU3D_CAM0);
    m_model.setAttr(1);
    m_mot_id.clear();
    m_mot_id.reserve(NUMBEROF_MOTION);
    for(int i=0; i<4; i++) {
        createMotion(0x8C0040+i);
    }
    createMotion(0x8C0007);
    createMotion(0x8C0021);
    ((m_mot_id.size() == NUMBEROF_MOTION) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "player.cpp", 97)));
    CharMotionVoiceOnSet(m_charNo, 0x43, 0);
    CharMotionVoiceOnSet(m_charNo, 7, 0);
    char *hook = CharModelItemHookGet(m_charNo, 4, 0);
    Hu3DModelHookSet(m_model, hook, m_coneModel);
    CharMotionDataClose(m_charNo);
    CharModelFxFlagSet(m_charNo, 0);
    GetStartPos(&m_sphere.m_pos, no);
    m_lastAsiatoPos.x = m_sphere.m_pos.x;
    m_lastAsiatoPos.y = m_sphere.m_pos.y;
    m_lastAsiatoPos.z = m_sphere.m_pos.z;
    m_asiatoCount = 0;
    setProc(&proc_hold_cone);
    memset(&m_comWait, 0, 0x24);
    m_coneHandle = 0;
}

void m501::CPlayer::createMotion(int dataNum)
{
    HU3DMOTID motId = CharMotionCreate(m_charNo, dataNum);
    unsigned long val = motId;
    unsigned long **pd = &m_mot_id.m_data;
    unsigned long *pos = *pd + m_mot_id.m_size;
    m_mot_id.insert(pos, 1, val);
}

void m501::CPlayer::GetStartPos(HuVecF *pos, int no)
{
    float angle = -0.9296086f;
    float step = 1.8f;
    float t = (float)no*step-1.5*step;
    float x = 100.0*(t*cos(angle));
    float z = 100.0*(t*sin(angle));
    SetVec(pos, 1578.489f+x, 5060.02f, 414.244f+z);
}

void m501::CPlayer::PlayerShow()
{
    m501::CPlayer *begin;
    m501::CPlayer *end;
    for(begin=playerList.Begin(), end=playerList.End(); begin != end; begin=begin->next()) {
        begin->m_model.resetAttr(1);
    }
}

void m501::CPlayer::Close()
{
    while(!playerList.IsEmpty()) {
        delete playerList.Last();
    }
}

void m501::CPlayer::UpdateAll()
{
    execPlayerList((CLinkNodeBase *)&playerList, UpdatePlayer);
    execPlayerListReverse__Q24m5017CPlayerFP13CLinkNodeBasePFPQ24m5017CPlayer_v((CLinkNodeBase *)&playerList, UpdatePlayerEnding__Q24m5017CPlayerFPQ24m5017CPlayer);
    execPlayerList((CLinkNodeBase *)&playerList, CheckAisu);
    CPlayer *first = playerList.Begin();
    if(first != playerList.End()) {
        first->removeLink();
        playerList.InsertBack(first);
    }
}

void m501::CPlayer::UpdatePlayer(CPlayer *player)
{
    CharModelVoicePanSet(player->m_charNo, getVoicePan(&player->m_sphere.m_pos));
    (player->*player->m_proc)();
    player->doStageCollide();
    MTXRotRad(player->m_mtx, 'Y', 0.017453292f*player->m_angle);
    MTXTransApply(player->m_mtx, player->m_mtx, player->m_sphere.m_pos.x, player->m_sphere.m_pos.y, player->m_sphere.m_pos.z);
    HuVecF rot;
    SetVec(&rot, 0.0f, player->m_angle, 0.0f);
    player->m_model.setRot(rot);
    player->m_model.setPos(player->m_sphere.m_pos);
    player->shrinkCone();
    player->m_idleTimer.update();
    if(player->m_idleTimer.checkExpire()) {
        player->updateComTargetPos();
    }
}

void m501::CPlayer::doStageCollide()
{
    // Player center of the stage
    static const HuVecF lbl_1_rodata_2A4 = { 1578.489f, 5060.02f, 414.244f };
    HuVecF delta;
    VECSubtract(&m_sphere.m_pos, &lbl_1_rodata_2A4, &delta);
    float mag = VECMag(&delta);
    float dist = mag;
    if(!(dist < 474.2f)) {
        VECScale(&delta, &delta, 1.0f+((474.2f-dist)/dist));
        VECAdd(&lbl_1_rodata_2A4, &delta, &m_sphere.m_pos);
    }
}

void m501::CPlayer::getJointPos(HuVecF *pos)
{
    Mtx *mtx = m_coneJoint->getMatrix();
    SetVec(pos, (*mtx)[0][3], (*mtx)[1][3], (*mtx)[2][3]);
}

void m501::CPlayer::CheckAisu(CPlayer *player)
{
    HuVecF pos;
    m501::CAisu *aisu;
    int idx;
    CJoint *joint;
    int handle;
    player->centerAisu();
    player->getJointPos(&pos);
    aisu = m501::CAisu::getTakeAisu(&pos, 20.0f);
    if(!aisu) {
        pos.y += 200.0f;
        aisu = m501::CAisu::getTakeAisu(&pos, 20.0f);
        if(aisu) {
            handle = aisu->m_handle;
            player->startConeDrop(handle);
        }
    } else {
        idx = player->m_aisuNum++;
        joint = aisu->doTake(player->m_coneJoint, idx);
        player->m_coneJoint = joint;
        omVibrate(player->m_no, 12, 6, 6);
        player->m_coneHandle = 0;
    }
}

void m501::CPlayer::startConeDrop(int handle)
{
    CPlayer *begin;
    CPlayer *end;
    for(begin=playerList.Begin(), end=playerList.End(); begin != end; begin=begin->next()) {
        if(begin->m_coneHandle == handle) {
            return;
        }
    }
    m_coneHandle = handle;
    if(CGameObject::GetGlobalPhase() == 2) {
        setProc(&proc_drop_cone_start);
    }
}

int m501::CPlayer::centerAisu()
{
    HuVecF pos;
    getJointPos(&pos);
    m501::CAisu *aisu = m501::CAisu::GetPtr(m_coneHandle);
    if(!aisu) {
        return 0;
    }
    aisu->setPos(&pos, 0.6f);
    return 1;
}

void m501::CPlayer::updateComTargetPos()
{
    Mtx inv;
    MTXInverse(m_mtx, inv);
    HuVecF pos;
    getJointPos(&pos);
    MTXMultVec(inv, &pos, &m_comLocalPos);
}

// Unnamed helpers (fn_1_C400 / fn_1_C59C in the original), inlined into UpdatePlayerEnding.
extern "C" HuVecF *fn_1_C400(m501::CPlayer *player, HuVecF *out)
{
    m501::CPlayer::GetStartPos(out, player->m_no);
    VECSubtract(out, &player->m_sphere.m_pos, out);
    return out;
}

extern "C" float fn_1_C59C(m501::CPlayer *player)
{
    HuVecF delta;
    m501::CPlayer::GetStartPos(&delta, player->m_no);
    VECSubtract(&delta, &player->m_sphere.m_pos, &delta);
    return VECMag(&delta);
}

// NONMATCHING: original keeps float locals/constants in FPRs (more callee-saved regs) where this spills to the stack;
// the dead dot/(magA+magB) is reproduced. Control flow and values are identical.
// The original symbol mangles as if it took one argument (MWCC quirk with a member-like signature),
// so it is emitted as an extern "C" function with the exact original symbol name.
extern "C" void UpdatePlayerEnding__Q24m5017CPlayerFPQ24m5017CPlayer(m501::CPlayer *a, m501::CPlayer *b)
{
    float t = 0.5f;
    if(CGameObject::GetGlobalPhase() == 3) {
        float distA = fn_1_C59C(a);
        float distB = fn_1_C59C(b);
        float sum = distA+distB;
        if(sum != 0) {
            t = distB/sum;
        }
    } else {
        float sum = a->m_moveMag+b->m_moveMag;
        if(sum != 0) {
            t = a->m_moveMag/sum;
        }
    }
    if(a->m_sphere.resolveOverlap(&b->m_sphere, t, 1.05f) && CGameObject::GetGlobalPhase() == 3) {
        HuVecF startB;
        fn_1_C400(b, &startB);
        HuVecF startA;
        fn_1_C400(a, &startA);
        float dot = VECDotProduct(&startA, &startB);
        float magB = VECMag(&startB);
        float magA = VECMag(&startA);
        // NOTE: the original also evaluates a dead dot/(magA+magB) here (no effect on the result)
        float magSum = magA+magB;
        if(magSum != 0) {
          dot/magSum;
          if(!(dot > -0.95f)) {
            HuVecF away;
            VECSubtract(&a->m_sphere.m_pos, &b->m_sphere.m_pos, &away);
            away.y = 0;
            VECNormalize(&away, &away);
            HuVecF up;
            up.x = 0;
            up.y = 1;
            up.z = 0;
            VECCrossProduct(&away, &up, &away);
            VECScale(&away, &away, 0);
            a->m_sphere.m_pos.x += away.x;
            a->m_sphere.m_pos.z += away.z;
            b->m_sphere.m_pos.x -= away.x;
            b->m_sphere.m_pos.z -= away.z;
          }
        }
    }
}

void m501::CPlayer::shrinkCone()
{
    char *hook = CharModelItemHookGet(m_charNo, 4, 0);
    m_joint.lockMatrix();
    Mtx *jointMtx = m_joint.getLocalMatrix();
    Hu3DModelObjMtxGet(m_model, hook, *jointMtx);
    if(m_coneScale < 1.0f) {
        Mtx *coneMtx = &m_coneModel.getMatrix();
        Mtx scale;
        MTXScale(scale, m_coneScale, m_coneScale, m_coneScale);
        MTXConcat(scale, *coneMtx, *coneMtx);
        MTXConcat(*jointMtx, scale, *jointMtx);
    }
    m_joint.lockMatrixChain();
}

void m501::CPlayer::setMotion(int no, bool loop)
{
    HU3DMODELID mdl = m_model;
    HU3DMOTID mot = m_mot_id.at(no);
    if(m_motNo != no) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        CharMotionShiftSet(m_charNo, mot, 0, 8, !loop ? 0x40000001 : 0);
        m_motNo = no;
    }
}

static inline int AngleToFix(double deg)
{
    return (int)deg;
}

static inline int WrapAngle(int a, int b)
{
    return (((a-b)-0x8000) & 0xFFFF)-0x8000;
}

static inline float FixToAngle(int fix)
{
    return 0.0054931640625*fix;
}

float m501::CPlayer::SubAngle(float a, float b)
{
    int ia = AngleToFix(182.04444444444445*a);
    int ib = AngleToFix(182.04444444444445*b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

float m501::CPlayer::SubAngleMax(float a, float b, float max)
{
    float diff = SubAngle(a, b);
    float ret;
    if(diff < -max) {
        ret = -max;
    } else if(diff > max) {
        ret = max;
    } else {
        ret = diff;
    }
    return ret;
}

void m501::CPlayer::proc_hold_cone()
{
    setMotion(0, false);
    setProc(&proc_main);
}

void m501::CPlayer::proc_main()
{
    HuVecF dir;
    getMoveDir(&dir);
    movePlayer(&dir);
}

void m501::CPlayer::proc_drop_cone_start()
{
    setMotion(2, true);
    Hu3DMotionShiftStartEndSet(m_model, 0, 24);
    setProc(&proc_drop_cone);
}

void m501::CPlayer::proc_drop_cone()
{
    if(CharMotionEndCheck(m_charNo)) {
        setProc(&proc_main);
    }
}

void m501::CPlayer::startWinnerMove()
{
    CPlayer *begin;
    CPlayer *end;
    for(begin=playerList.Begin(), end=playerList.End(); begin != end; begin=begin->next()) {
        begin->setProc(&proc_winner_move);
        begin->m_idleTimer.m_tick = 1;
    }
}

void m501::CPlayer::proc_winner_move()
{
    HuVecF start;
    GetStartPos(&start, m_no);
    VECSubtract(&start, &m_sphere.m_pos, &start);
    float dist = VECMag(&start);
    m_moveMag = 1.0f;
    if(dist > 50.0f) {
        VECScale(&start, &start, 1.0f/dist);
        movePlayer(&start);
        return;
    }
    GetStartPos(&m_sphere.m_pos, m_no);
    float speed = getWinAngleSpeed(13.666667f, 1.3333334f);
    float diff = SubAngleMax(53.265f, m_angle, speed);
    m_angle += diff;
    float absDiff;
    if(diff < 0) {
        absDiff = -diff;
    } else {
        absDiff = diff;
    }
    if(absDiff < 0.01f) {
        setMotion(0, false);
    } else {
        m_idleTimer.m_tick = 18;
    }
    m_moveMag = 0;
}

void m501::CPlayer::SortPlayerList()
{
    ((CLinkNodeBase *)&playerList)->sortList(ComparePlayer);
    CPlayer *cur = playerList.Begin();
    CPlayer *end = playerList.End();
    int topScore = cur->m_aisuNum;
    lbl_1_bss_F8 = nullptr;
    if(topScore != 0) {
        lbl_1_bss_F8 = cur;
        int count = 0;
        for(; cur != end; cur = cur->next()) {
            if(cur->m_aisuNum == topScore) {
                CMinigameCore::AddWinner(cur->m_no);
                cur->m_winner = true;
                count++;
            }
        }
        if(count != 1) {
            lbl_1_bss_F8 = nullptr;
        }
    }
}

bool m501::CPlayer::ComparePlayer(CLinkNodeBase *a, CLinkNodeBase *b)
{
    return ((CPlayer *)a)->m_aisuNum > ((CPlayer *)b)->m_aisuNum;
}

// NONMATCHING: Vec literal .data offsets (base-offset artifact) and 30 kept in a register in the original; logic identical
bool m501::CPlayer::StartPlayerWin()
{
    SortPlayerList();
    CPlayer *player = playerList.Begin();
    int winnerNum = 0;
    for(; player != playerList.End(); player = player->next()) {
        if(player->m_winner) {
            player->setProc(&proc_lose);
            player->m_winTimer.m_tick = 30;
            CharWinLoseVoicePlay(player->m_charNo, 0x8C0030, 0x1FA);
            winnerNum++;
        } else {
            player->setProc(&proc_win);
        }
        if(player == lbl_1_bss_F8) {
            CCameraObj *camera = CSingleton<CCameraObj>::GetSingletonPtr();
            camera->set_focus_player(&player->m_sphere.m_pos);
        }
    }
    if(winnerNum == 0) {
        CPlayer *p = playerList.Begin();
        for(; p != playerList.End(); p = p->next()) {
            CharWinLoseVoicePlay(p->m_charNo, 0x8C0030, 0x200);
        }
    }
    return winnerNum == 0;
}

void m501::CPlayer::proc_lose()
{
    Hu3DMotionSpeedSet(m_model, 1.0f);
    setMotion(3, true);
}

void m501::CPlayer::proc_win()
{
    Hu3DMotionSpeedSet(m_model, 1.0f);
    setMotion(4, true);
    setProc(&proc_shrink_cone);
}

void m501::CPlayer::proc_shrink_cone()
{
    m_coneScale -= lbl_1_bss_FC;
    if(m_coneScale <= 0) {
        m_coneScale = 0;
    }
}

float m501::CPlayer::getWinAngleSpeed(float a, float b)
{
    float t = (float)m_aisuNum/8.0f;
    if(t > 1.0f) {
        t = 1.0f;
    }
    float inv = 1.0f-t;
    return (a*inv)+(b*t);
}

static float lbl_1_data_510 = 60.000004f;
static float lbl_1_data_514 = 30.000002f;

// NONMATCHING: original keeps the +-20 ternary in a float register and widens/narrows it (float->double->float, lossless)
bool m501::CPlayer::movePlayer(HuVecF *dir)
{
    if(m_moveMag < 0.3f) {
        Hu3DMotionSpeedSet(m_model, 1.0f);
        setMotion(0, false);
        return false;
    }
    m_idleTimer.m_tick = 48;
    m_targetAngle = 180.0*(atan2(dir->x, dir->z)/3.141592653589793);
    float turnSpeed = getWinAngleSpeed(13.666667f, 1.3333334f);
    m_angle += SubAngleMax(m_targetAngle, m_angle, turnSpeed);
    float rad = (3.141592653589793*m_angle)/180.0;
    HuVecF forward;
    SetVec(&forward, sin(rad), 0, cos(rad));
    float dot = VECDotProduct(&forward, dir);
    if(dot < 0.0f) {
        return true;
    }
    float baseSpeed = getWinAngleSpeed(9.0f, 3.0f);
    float speed = baseSpeed*(m_moveMag*(1.6666666666666667*dot));
    if(m501::CAisu::checkSlowMove(&m_sphere.m_pos)) {
        speed *= 0.3f;
    }
    HuVecF move;
    VECScale(&forward, &move, speed);
    VECAdd(&move, &m_sphere.m_pos, &m_sphere.m_pos);
    m_running = speed > 4.5f;
    if(m_running) {
        setMotion(1, false);
    } else {
        setMotion(5, false);
    }
    if(m_charNo != 8) {
        float limit;
        if(m_running) {
            limit = lbl_1_data_510*lbl_1_data_510;
        } else {
            limit = lbl_1_data_514*lbl_1_data_514;
        }
        if(VECSquareDistance(&m_sphere.m_pos, &m_lastAsiatoPos) >= limit) {
            m_lastAsiatoPos.x = m_sphere.m_pos.x;
            m_lastAsiatoPos.y = m_sphere.m_pos.y;
            m_lastAsiatoPos.z = m_sphere.m_pos.z;
            int idx = m_asiatoCount;
            m_asiatoCount++;
            HuVecF ofs;
            if((idx & 1) == 0) {
                ofs.x = -20;
            } else {
                ofs.x = 20;
            }
            ofs.y = 0;
            ofs.z = 0;
            MTXMultVec(m_mtx, &ofs, &ofs);
            new m501::CAsiato(&ofs, m_angle);
        }
    }
    return true;
}

// VARS OK: sqx/sqy come out of the inlined sq() via different temp registers (f18/f26 vs f26/f25); values and uses identical
void m501::CPlayer::GetStickData(char *x, char *y, char deadZone, char maxVal)
{
    float sqx = sq((float)*x);
    float sqy = sq((float)*y);
    float mag = sqrtf(sqx+sqy);
    if(mag < deadZone) {
        *x = 0;
        *y = 0;
        return;
    }
    if(mag > maxVal) {
        *x = (char)((float)(*x*maxVal)/mag);
        *y = (char)((float)(*y*maxVal)/mag);
        float sqx2 = sq((float)*x);
        float sqy2 = sq((float)*y);
        mag = sqrtf(sqx2+sqy2);
    }
    if(mag > 0.000001f) {
        *x = (char)((float)*x-((float)(*x*deadZone)/mag));
        *y = (char)((float)*y-((float)(*y*deadZone)/mag));
    }
}

// NONMATCHING: original re-evaluates (sqx+sqy) inside the inlined sqrt and adds float<->double rounding (same values)
void m501::CPlayer::getMoveDir(HuVecF *dir)
{
    m_moveMag = 0;
    dir->x = 0;
    dir->y = 0;
    dir->z = 0;
    if(CGameObject::GetGlobalPhase() == 2) {
        if(m_padNo < 0) {
            getComMoveDir(dir);
            clampMag();
            return;
        }
        char stickX = HuPadStkX[m_padNo];
        char stickY = HuPadStkY[m_padNo];
        GetStickData(&stickX, &stickY, 0, 28);
        dir->x = (float)stickX/28.0f;
        dir->y = 0;
        dir->z = -((float)stickY/28.0f);
        Mtx rot;
        MTXRotRad(rot, 'Y', 0.9296086f);
        MTXMultVecSR(rot, dir, dir);
        m_moveMag = VECMag(dir);
        clampMag();
    }
}

void m501::CPlayer::clampMag()
{
    float mag = m_moveMag;
    if(mag >= 0.8f) {
        mag = 1.0f;
    } else if(mag >= 0.3f) {
        mag = 0.5f;
    } else {
        mag = 0.0f;
    }
    m_moveMag = mag;
}

// Returns the handle of the aisu nearest to pos (0 if none).
extern "C" unsigned int fn_1_F588(std::vector<unsigned int> &list, HuVecF *pos)
{
    double best = 2e+120;
    unsigned long *it = list.begin();
    unsigned long *end = list.end();
    unsigned int bestHandle = 0;
    for(; it != end; it++) {
        m501::CAisu *aisu = m501::CAisu::GetPtr(*it);
        if(aisu) {
            HuVecF *pm = &aisu->m_pos;
            HuVecF *pv = pm;
            float dz = sq(pv->z-pos->z);
            float dx = sq(pv->x-pos->x);
            float distSq = dx+dz;
            if(!(best < distSq)) {
                best = distSq;
                bestHandle = *it;
            }
        }
    }
    return bestHandle;
}

// NONMATCHING: only vector begin()/dtor accessors differ (direct member loads vs &m_data pointer); logic identical
void m501::CPlayer::getComMoveDir(HuVecF *dir)
{
    HuVecF myPos;
    MTXMultVec(m_mtx, &m_comLocalPos, &myPos);
    if(!m501::CAisu::GetPtr(m_comAisuHandle)) {
        std::vector<unsigned int> handles;
        m501::CAisu::GetHandleList(handles);
        fn_1_FBAC(this, &handles);
        m_comAisuHandle = fn_1_F588(handles, &myPos);
        float lvl = 0.25f+(0.75f*(1.0f-m_comLevel));
        m_comWait = (int)(lvl*(60.0f*CRandom::frandom(1.5f, 2.0f)));
    }
    bool waitDone = false; // dead in the original (set but never read)
    if(m_comWait > 0) {
        if(--m_comWait == 0) {
            waitDone = true;
        }
    }
    if(m_comWait <= 0) {
        HuVecF *target = &m_comTarget;
        m501::CAisu *aisu = m501::CAisu::GetPtr(m_comAisuHandle);
        if(aisu) {
            HuVecF *p = &aisu->m_pos;
            target->x = p->x;
            target->y = p->y;
            target->z = p->z;
            VECSubtract(target, &myPos, dir);
            dir->y = 0;
            float dist = VECMag(dir);
            if(!(dist < 10.0f)) {
                if(dist > 1.0f) {
                    VECScale(dir, dir, 1.0f/dist);
                    dist = 1.0f;
                }
                m_moveMag = dist;
            }
        }
    }
}

static inline unsigned long *findHandle(unsigned long *first, unsigned long *last, unsigned long val)
{
    for(; first != last && *first != val; first++) {
    }
    return first;
}

static inline void replaceHandle(unsigned long *first, unsigned long *last, unsigned long val, unsigned long newVal)
{
    while(first != last) {
        first = findHandle(first, last, val);
        if(first != last) {
            *first = newVal;
            first++;
        }
    }
}

// Clears the aisu handles that the other players are already heading for.
extern "C" void fn_1_FBAC(m501::CPlayer *self, std::vector<unsigned int> *list)
{
    using m501::CPlayer;
    CPlayer *begin;
    CPlayer *end;
    unsigned int handle;
    unsigned long *first;
    unsigned long *last;
    for(begin=CPlayer::playerList.Begin(), end=CPlayer::playerList.End(); begin != end; begin=begin->next()) {
        if(begin != self) {
            handle = begin->m_comAisuHandle;
            unsigned long **pd = &list->m_data;
            unsigned long *p = *pd;
            unsigned long *ret = p;
            first = ret;
            last = list->end();
            while(first != last) {
                first = findHandle(first, last, handle);
                if(first != last) {
                    *first = 0;
                    first++;
                }
            }
        }
    }
}

void m501::CPlayer::GetXZPos(std::vector<HuVec2f> *list)
{
    CPlayer *begin;
    CPlayer *end;
    for(begin=playerList.Begin(), end=playerList.End(); begin != end; begin=begin->next()) {
        HuVec2f v = { 0, 0 };
        v.x = begin->m_sphere.m_pos.x;
        v.y = begin->m_sphere.m_pos.z;
        HuVec2f **pd = &list->m_data;
        HuVec2f *pos = *pd+list->m_size;
        list->insert(pos, 1, v);
    }
}

bool m501::CPlayer::CheckWinIdle()
{
    CPlayer *begin;
    CPlayer *end;
    for(begin=playerList.Begin(), end=playerList.End(); begin != end; begin=begin->next()) {
        if(!begin->m_idleTimer.checkExpire()) {
            return false;
        }
    }
    return true;
}

void m501::CPlayer::execPlayerList(CLinkNodeBase *list, void (*func)(CPlayer *))
{
    CPlayer *end = (CPlayer *)list;
    CPlayer *begin = (CPlayer *)list->getNextNode();
    execPlayerList(begin, end, func);
}

void m501::CPlayer::execPlayerList(CPlayer *begin, CPlayer *end, void (*func)(CPlayer *))
{
    while(begin != end) {
        func(begin);
        begin = begin->next();
    }
}

extern "C" void execPlayerListReverse__Q24m5017CPlayerFP13CLinkNodeBasePFPQ24m5017CPlayer_v(CLinkNodeBase *list, void (*func)(m501::CPlayer *, m501::CPlayer *))
{
    using m501::CPlayer;
    CPlayer *a = ((CLinkList<CPlayer> *)list)->Begin();
    CPlayer *end = ((CLinkList<CPlayer> *)list)->End();
    CPlayer *last = (CPlayer *)((CLinkNodeBase *)end)->getPrevNode();
    for(; a != last; a = a->next()) {
        CPlayer *b = a->next();
        for(; b != end; b = b->next()) {
            func(a, b);
        }
    }
}

template <> unsigned long &std::__vector_pod<unsigned long, std::allocator<unsigned long> >::at(unsigned long idx)
{
    if(idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    unsigned long **pd = &m_data;
    return (*pd)[idx];
}

// The original object has its own (linker-discarded) copy of insert(); see aisu.cpp for the kept one.
// NONMATCHING: the original is a deeply inlined MSL template; this is functionally equivalent
#ifndef TARGET_PC // GCC: one definition only (aisu.cpp keeps it)
template <> void std::__vector_pod<unsigned long, std::allocator<unsigned long> >::insert(unsigned long *pos, unsigned long n, const unsigned long &val)
{
    std::__vector_insert<unsigned long>(m_cap, m_size, m_data, pos, n, val);
}
#endif

template <> void std::__vector_pod<unsigned long, std::allocator<unsigned long> >::reserve(unsigned long n)
{
    if(n > m_cap) {
        if(n > 0x3FFFFFFF) {
            fprintf(&__files[2], "vector::reserve length error\n");
            abort();
        }
        unsigned long **pd = &m_data;
        unsigned long *old = *pd;
        unsigned long *newData = (unsigned long *)::operator new(n*sizeof(unsigned long));
        if(!newData) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        unsigned long **pd2 = &m_data;
        *pd2 = newData;
        if(old) {
            unsigned long **pd3 = &m_data;
            unsigned long *dst0 = *pd3;
            unsigned long *last = old + m_size;
            unsigned long *dst = dst0;
            unsigned long *src = old;
            for(; src < last; src++, dst++) {
                *dst = *src;
            }
            ::operator delete(old);
        }
        m_cap = n;
    }
}

const float lbl_1_rodata_36C = 0.033333335f;
