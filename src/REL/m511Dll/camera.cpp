#include "REL/m511Dll.h"
#include "game/hsfex.h"
#include "game/pad.h"

// Functions of the player unit (names not recovered): target/pos of the camera for a player
extern "C" {
void fn_1_9A98(m511::CCameraObj *self, int idx, float x, float y, float w, float h);
void fn_1_9F98(m511::CCameraObj *self, int idx, HuVecF *target, HuVecF *pos);
void fn_1_A060(m511::CCameraObj *self, int idx, HuVecF *target, HuVecF *pos);
void fn_1_A16C(m511::CCameraObj *self, int idx, HuVecF *target, HuVecF *pos);
void fn_1_A278(m511::CCameraObj *self);
void fn_1_A3B4(m511::CCameraObj *self);
void fn_1_A4F0(m511::CCameraObj *self);
void fn_1_A580(m511::CCameraObj *self);
void fn_1_ABA8(m511::CCameraObj *self);
void fn_1_AD04(m511::CCameraObj *self);
void fn_1_B2D4(m511::CCameraObj *self, int focusPlayer);
short fn_1_B508(HuVecF *pos, int playerNo);
int fn_1_B6C0(HuVecF *pos, int seNo, int playerNo);
int fn_1_B864(HuVecF *pos, int seNo, int playerNo);
void fn_1_BA18(HuVecF *pos, int seHandle, int playerNo, float pitch);
}

static const int s_camBits[4] = { 1, 2, 4, 8 };
static const HuVecF s_camPos = { 0.0f, 2800.0f, 3000.0f };
static const HuVecF s_camUp = { 0.0f, 1.0f, 0.0f };
static const HuVecF s_camTarget = { 0.0f, 0.0f, 200.0f };

float lbl_1_bss_A50[4];
static float lbl_1_bss_A60;
static u8 lbl_1_bss_A64;
static float lbl_1_bss_A68;
static u8 lbl_1_bss_A6C;
int lbl_1_bss_A70;


m511::CCameraObj::CCameraObj()
{
    m_proc = &proc_fn_A278;
    m_focusPlayer = -1;
    float init[12] = {
        0.0f, 0.0f, 0.0f, 320.0f,
        0.0f, 0.0f, 0.0f, 240.0f,
        0.0f, 320.0f, 240.0f, 0.0f
    };
    for (int i = 0; i < 4; i++) {
        m511::CCameraRaw *raw = (m511::CCameraRaw *)&m_view[i];
        raw->pos.x = s_camPos.x;
        raw->pos.y = s_camPos.y;
        raw->pos.z = s_camPos.z;
        raw->up.x = s_camUp.x;
        raw->up.y = s_camUp.y;
        raw->up.z = s_camUp.z;
        raw->target.x = s_camTarget.x;
        raw->target.y = s_camTarget.y;
        raw->target.z = s_camTarget.z;
        ((m511::CCamViewport *)raw)->m_enabled = 0;
        m_timer = 0;
    }
    for (int i = 0; i < 4; i++) {
        lbl_1_bss_A50[i] = 1.0f;
    }
}

#pragma auto_inline off
extern "C" void fn_1_9A98(m511::CCameraObj *self, int idx, float x, float y, float w, float h)
{
    m511::CCamViewport *vp = &self->m_view[idx];
    if (x < 0.0f) {
        x = 0.0f;
    }
    if (y < 0.0f) {
        y = 0.0f;
    }
    if (x > 640.0f) {
        x = 640.0f;
    }
    if (y > 480.0f) {
        y = 480.0f;
    }
    if (w < 0.0f) {
        w = 0.0f;
    }
    if (h < 0.0f) {
        h = 0.0f;
    }
    if (w > 640.0f) {
        w = 640.0f;
    }
    if (h > 480.0f) {
        h = 480.0f;
    }
    vp->m_x = x;
    vp->m_y = y;
    vp->m_w = w;
    vp->m_h = h;
    if (w != 0.0f && h != 0.0f) {
        if (vp->m_enabled == 0) {
            Hu3DCameraCreate(s_camBits[idx]);
            vp->m_enabled = 1;
        }
    }
    else if (vp->m_enabled == 1) {
        Hu3DCameraKill(s_camBits[idx]);
        vp->m_enabled = 0;
    }
    if (vp->m_enabled != 0) {
        Hu3DCameraPerspectiveSet(s_camBits[idx], 45.0f, 100.0f, 35000.0f, 1.2f);
        Hu3DCameraViewportSet(s_camBits[idx], x, y, w, h, 0.0f, 1.0f);
        Hu3DCameraScissorSet(s_camBits[idx], (u32)x, (u32)y, (u32)w, (u32)h);
    }
}

#pragma auto_inline reset

void m511::CCameraObj::setSplit(float splitX, float splitY)
{
    float x, y, w, h;
    m_splitX = splitX;
    m_splitY = splitY;
    x = y = 0.0f;
    w = splitX - 1.0f;
    h = splitY - 1.0f;
    fn_1_9A98(this, 0, x, y, w, h);
    x = 1.0f + splitX;
    y = 0.0f;
    w = 639.0f - splitX;
    h = splitY - 1.0f;
    fn_1_9A98(this, 1, x, y, w, h);
    x = 0.0f;
    y = 1.0f + splitY;
    w = splitX - 1.0f;
    h = 479.0f - splitY;
    fn_1_9A98(this, 2, x, y, w, h);
    x = 1.0f + splitX;
    y = 1.0f + splitY;
    w = 639.0f - splitX;
    h = 479.0f - splitY;
    fn_1_9A98(this, 3, x, y, w, h);
}

static inline void vSub(const HuVecF *a, const HuVecF *b, HuVecF *c) { PSVECSubtract(a, b, c); }
static inline void vScale(const HuVecF *a, HuVecF *b, float s) { PSVECScale(a, b, s); }
static inline void vAdd(const HuVecF *a, const HuVecF *b, HuVecF *c) { PSVECAdd(a, b, c); }

extern "C" void fn_1_9F98(m511::CCameraObj *self, int idx, HuVecF *target, HuVecF *pos)
{
    m511::CCameraRaw *raw = (m511::CCameraRaw *)&self->m_view[idx];
    vSub(target, &raw->target, target);
    vScale(target, target, 0.1f);
    vAdd(target, &raw->target, target);
    vSub(pos, &raw->pos, pos);
    vScale(pos, pos, 0.05f);
    vAdd(pos, &raw->pos, pos);
}

extern "C" void fn_1_A060(m511::CCameraObj *self, int idx, HuVecF *outTarget, HuVecF *outPos)
{
    HuVecF target;
    HuVecF pos;
    m511::CPlayer::getCameraA(idx, &target, &pos);
    fn_1_9F98(self, idx, &target, &pos);
    outTarget->x = target.x;
    outTarget->y = target.y;
    outTarget->z = target.z;
    outPos->x = pos.x;
    outPos->y = pos.y;
    outPos->z = pos.z;
}

extern "C" void fn_1_A16C(m511::CCameraObj *self, int idx, HuVecF *outTarget, HuVecF *outPos)
{
    HuVecF target;
    HuVecF pos;
    m511::CPlayer::getCameraB(idx, &target, &pos);
    fn_1_9F98(self, idx, &target, &pos);
    *outTarget = target;
    *outPos = pos;
}


extern "C" void fn_1_A278(m511::CCameraObj *self)
{
    HuVecF pos;
    HuVecF target;
    m511::CCamViewport *vp;
    for (int i = 0; i < 4; i++) {
        vp = &self->m_view[i];
        m511::CPlayer::getCameraA(i, &target, &pos);
        fn_1_9F98(self, i, &target, &pos);
        ((m511::CCameraRaw *)vp)->target = target;
        ((m511::CCameraRaw *)vp)->pos = pos;
        vp->m_camera.writePos(s_camBits[i]);
    }
}

extern "C" void fn_1_A3B4(m511::CCameraObj *self)
{
    HuVecF pos;
    HuVecF target;
    m511::CCamViewport *vp;
    for (int i = 0; i < 4; i++) {
        vp = &self->m_view[i];
        m511::CPlayer::getCameraA(i, &target, &pos);
        fn_1_9F98(self, i, &target, &pos);
        ((m511::CCameraRaw *)vp)->target = target;
        ((m511::CCameraRaw *)vp)->pos = pos;
        vp->m_camera.writePos(s_camBits[i]);
    }
}

extern "C" void fn_1_A4F0(m511::CCameraObj *self)
{
    self->m_debugCamera.debugView(0);
    if (HuPadBtnDown[0] & 0x800) {
        m511::CCameraObj::CameraProc proc = &m511::CCameraObj::proc_fn_A3B4;
        self->m_proc = proc;
    }
    self->m_debugCamera.writePos(1);
}

extern "C" void fn_1_A580(m511::CCameraObj *self)
{
    HuVecF target;
    HuVecF pos;
    float h, w, y, x;
    static float maxTime = 60.0f;
    float t = (float)self->m_timer++;
    if (t > maxTime) {
        t = maxTime;
    }
    // setSplit() inlined; the original re-evaluates the split expressions at each use
#define A580_SX (640.0f - ((320.0f * t) / maxTime))
#define A580_SY (480.0f - ((240.0f * t) / maxTime))
    self->m_splitX = A580_SX;
    self->m_splitY = A580_SY;
    x = y = 0.0f;
    w = A580_SX - 1.0f;
    h = A580_SY - 1.0f;
    fn_1_9A98(self, 0, x, y, w, h);
    x = 1.0f + A580_SX;
    y = 0.0f;
    w = 639.0f - A580_SX;
    h = A580_SY - 1.0f;
    fn_1_9A98(self, 1, x, y, w, h);
    x = 0.0f;
    y = 1.0f + A580_SY;
    w = A580_SX - 1.0f;
    h = 479.0f - A580_SY;
    fn_1_9A98(self, 2, x, y, w, h);
    x = 1.0f + A580_SX;
    y = 1.0f + A580_SY;
    w = 639.0f - A580_SX;
    h = 479.0f - A580_SY;
    fn_1_9A98(self, 3, x, y, w, h);
#undef A580_SX
#undef A580_SY
    m511::CCamViewport *vp;
    for (int i = 0; i < 4; i++) {
        vp = &self->m_view[i];
        HuVecF *outTarget;
        HuVecF *outPos;
        int idx;
        outPos = &((m511::CCameraRaw *)vp)->pos;
        outTarget = &((m511::CCameraRaw *)vp)->target;
        idx = i;
        fn_1_A060(self, idx, outTarget, outPos);
        vp->m_camera.writePos(s_camBits[i]);
    }
}

extern "C" void fn_1_ABA8(m511::CCameraObj *self)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    if (Hu3DMotionEndCheck(self->m_motionModel)) {
        self->m_timer = 0;
        m511::CCameraObj::CameraProc proc = &m511::CCameraObj::proc_fn_A580;
        self->m_proc = proc;
        self->clearPhaseBit(1);
        for (int i = 0; i < 4; i++) {
            m511::CCameraRaw *raw = (m511::CCameraRaw *)&self->m_view[i];
            Hu3DCameraPosGet(s_camBits[0], &pos, &up, &target);
            raw->pos = pos;
            raw->up = up;
            raw->target = target;
        }
    }
    self->m_timer++;
    Hu3DCameraPerspectiveSet(1, 45.0f, 100.0f, 35000.0f, 1.2f);
}

extern "C" void fn_1_AD04(m511::CCameraObj *self)
{
    HuVecF pos;
    HuVecF target;
    m511::CCamViewport *vp;
    for (int i = 0; i < 4; i++) {
        vp = &self->m_view[i];
        m511::CPlayer::getCameraB(i, &target, &pos);
        fn_1_9F98(self, i, &target, &pos);
        ((m511::CCameraRaw *)vp)->target = target;
        ((m511::CCameraRaw *)vp)->pos = pos;
        vp->m_camera.writePos(s_camBits[i]);
    }
    if (self->m_focusPlayer >= 0) {
        float h, w, y, x;
        static float maxTime = 120.0f;
        float t = (float)self->m_timer++;
        if (t > maxTime) {
            t = maxTime;
        }
        t = t / maxTime;
        float splitX = 320.0f;
        float splitY = 240.0f;
        switch (self->m_focusPlayer) {
            case 0:
                splitX = 320.0 + (320.0 * t);
                splitY = 240.0 + (240.0 * t);
                break;
            case 1:
                splitX = 320.0 - (320.0 * t);
                splitY = 240.0 + (240.0 * t);
                break;
            case 2:
                splitX = 320.0 + (320.0 * t);
                splitY = 240.0 - (240.0 * t);
                break;
            case 3:
                splitX = 320.0 - (320.0 * t);
                splitY = 240.0 - (240.0 * t);
                break;
        }
        // setSplit(splitX, splitY) inlined
        self->m_splitX = splitX;
        self->m_splitY = splitY;
        x = y = 0.0f;
        w = splitX - 1.0f;
        h = splitY - 1.0f;
        fn_1_9A98(self, 0, x, y, w, h);
        x = 1.0f + splitX;
        y = 0.0f;
        w = 639.0f - splitX;
        h = splitY - 1.0f;
        fn_1_9A98(self, 1, x, y, w, h);
        x = 0.0f;
        y = 1.0f + splitY;
        w = splitX - 1.0f;
        h = 479.0f - splitY;
        fn_1_9A98(self, 2, x, y, w, h);
        x = 1.0f + splitX;
        y = 1.0f + splitY;
        w = 639.0f - splitX;
        h = 479.0f - splitY;
        fn_1_9A98(self, 3, x, y, w, h);
        for (int i = 0; i < 4; i++) {
            lbl_1_bss_A50[i] = 1.0 - t;
            if (lbl_1_bss_A50[i] < 0.0f) {
                lbl_1_bss_A50[i] = 0.0f;
            }
        }
        lbl_1_bss_A50[self->m_focusPlayer] = 1.0f;
    }
}

extern "C" void fn_1_B2D4(m511::CCameraObj *self, int focusPlayer)
{
    self->m_focusPlayer = focusPlayer;
    m511::CCameraObj::CameraProc proc = &m511::CCameraObj::proc_fn_AD04;
    self->m_proc = proc;
    self->m_timer = 0;
}

void m511::CCameraObj::proc_fn_A278() { fn_1_A278(this); }
void m511::CCameraObj::proc_fn_A3B4() { fn_1_A3B4(this); }
void m511::CCameraObj::proc_fn_A4F0() { fn_1_A4F0(this); }
void m511::CCameraObj::proc_fn_A580() { fn_1_A580(this); }
void m511::CCameraObj::proc_fn_ABA8() { fn_1_ABA8(this); }
void m511::CCameraObj::proc_fn_AD04() { fn_1_AD04(this); }

void m511::CCameraObj::set_phase(int phase)
{
    lbl_1_bss_A70 = phase;
    switch (phase) {
        case 0:
            m_timer = 0;
            {
                CameraProc proc = &proc_fn_ABA8;
                m_proc = proc;
            }
            {
                CCamViewport *view = m_view;  // unused in the original (stored to the stack only)
                HU3DMOTID motion;
                Hu3DCameraCreate(1);
                motion = Hu3DMotionCreate(HuDataSelHeapReadNum(0x45001F, 0x10000000, HEAP_MODEL));
                m_motionModel = Hu3DModelCameraCreate(motion, 1);
            }
            Hu3DCameraMotionStart(m_motionModel, 1);
            break;
        case 1:
            Hu3DModelKill(m_motionModel);
            m_phaseBit &= ~(1 << phase);
            break;
        case 2:
            {
                CameraProc proc = &proc_fn_A3B4;
                m_proc = proc;
            }
            m_phaseBit &= ~(1 << phase);
            break;
        case 3:
            m_phaseBit &= ~(1 << phase);
            break;
        case 4:
            m_phaseBit &= ~(1 << phase);
            break;
    }
}

void m511::CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}


extern "C" short fn_1_B508(HuVecF *pos, int playerNo)
{
    HuVecF screen;
    m511::CCameraObj *cam = m511::CCameraObj::GetSingletonPtr();
    int view = playerNo;
    if (lbl_1_bss_A70 == 1) {
        view = 0;
    }
    if (lbl_1_bss_A70 == 3 && cam->m_focusPlayer >= 0) {
        view = cam->m_focusPlayer;
    }
    Hu3D3Dto2D(pos, s_camBits[view], &screen);
    float ratio = screen.x / 576.0f;
    float pan = cam->m_view[view].m_x + (ratio * cam->m_view[view].m_w);
    pan *= 0.11111111f;
    int ret;
    if ((int)(32.0f + pan) < 0) {
        ret = 0;
    }
    else if ((int)(32.0f + pan) > 0x7F) {
        ret = 0x7F;
    }
    else {
        ret = (int)(32.0f + pan);
    }
    return ret;
}

extern "C" int fn_1_B6C0(HuVecF *pos, int seNo, int playerNo)
{
    HuVecF screen;
    int se = HuAudFXPlay(seNo);
    m511::CCameraObj *cam = m511::CCameraObj::GetSingletonPtr();
    int view = playerNo;
    if (lbl_1_bss_A70 == 1) {
        view = 0;
    }
    if (lbl_1_bss_A70 == 3 && cam->m_focusPlayer >= 0) {
        view = cam->m_focusPlayer;
    }
    Hu3D3Dto2D(pos, s_camBits[view], &screen);
    float ratio = screen.x / 576.0f;
    float p = cam->m_view[view].m_x + (ratio * cam->m_view[view].m_w);
    p *= 0.11111111f;
    int clamped;
    int pan = (int)(32.0f + p);
    if (pan < 0) {
        clamped = 0;
    }
    else if (pan > 0x7F) {
        clamped = 0x7F;
    }
    else {
        clamped = pan;
    }
    short fxPan = clamped;
    HuAudFXPanning(se, fxPan);
    return se;
}

extern "C" int fn_1_B864(HuVecF *pos, int seNo, int playerNo)
{
    HuVecF screen;
    int se = -1;
    if (CGameObject::GetGlobalPhase() == 2) {
        se = HuAudFXPlay(seNo);
        m511::CCameraObj *cam = m511::CCameraObj::GetSingletonPtr();
        int view = playerNo;
        if (lbl_1_bss_A70 == 1) {
            view = 0;
        }
        if (lbl_1_bss_A70 == 3 && cam->m_focusPlayer >= 0) {
            view = cam->m_focusPlayer;
        }
        Hu3D3Dto2D(pos, s_camBits[view], &screen);
        float ratio = screen.x / 576.0f;
        float p = cam->m_view[view].m_x + (ratio * cam->m_view[view].m_w);
        p *= 0.11111111f;
        int clamped;
        int pan = (int)(32.0f + p);
        if (pan < 0) {
            clamped = 0;
        }
        else if (pan > 0x7F) {
            clamped = 0x7F;
        }
        else {
            clamped = pan;
        }
        short fxPan = clamped;
        HuAudFXPanning(se, fxPan);
    }
    return se;
}

extern "C" void fn_1_BA18(HuVecF *pos, int seHandle, int playerNo, float pitch)
{
    HuVecF screen;
    int pitchVal = (int)(8191.0 * (2.0 * (pitch - 0.5)));
    if (pitchVal > 0x1FFF) {
        pitchVal = 0x1FFF;
    }
    if (pitchVal < -0x2000) {
        pitchVal = -0x2000;
    }
    m511::CCameraObj *cam = m511::CCameraObj::GetSingletonPtr();
    int view = playerNo;
    if (lbl_1_bss_A70 == 1) {
        view = 0;
    }
    if (lbl_1_bss_A70 == 3 && cam->m_focusPlayer >= 0) {
        view = cam->m_focusPlayer;
    }
    Hu3D3Dto2D(pos, s_camBits[view], &screen);
    float ratio = screen.x / 576.0f;
    float p = cam->m_view[view].m_x + (ratio * cam->m_view[view].m_w);
    p *= 0.11111111f;
    int clamped;
    int pan = (int)(32.0f + p);
    if (pan < 0) {
        clamped = 0;
    }
    else if (pan > 0x7F) {
        clamped = 0x7F;
    }
    else {
        clamped = pan;
    }
    short fxPan = clamped;
    HuAudFXPanning(seHandle, fxPan);
    HuAudFXPitchSet(seHandle, pitchVal);
    HuAudFXVolSet(seHandle, (short)(112.0f * lbl_1_bss_A50[playerNo]));
}

m511::CCameraObj::~CCameraObj()
{
}
