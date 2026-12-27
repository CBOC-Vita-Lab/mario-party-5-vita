#define _MATH_H
#include "REL/m562dll.h"
#ifdef TARGET_PC
#include "port/play_options.h"
#define MUL_SHAKE *PortShake() // Settings > Screen Shake
#else
#define MUL_SHAKE
#endif

#include "game/hu3d.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "string.h"

extern double sin(double x);

void fn_1_20CE0(M562Camera *cam, s32 camNo, s32 arg2, M562Work *work);
void fn_1_20EF4(M562Camera *cam, s32 camNo);
void fn_1_2102C(M562Camera *cam);
void fn_1_2105C(M562Camera *cam);
void fn_1_210F4(M562Camera *cam);
void fn_1_21280(M562Camera *cam);
void fn_1_21344(M562Camera *cam);
void fn_1_21700(M562Camera *cam);
void fn_1_2191C(M562Camera *cam);

float lbl_1_data_AE0 = 45.0f;

void fn_1_20CE0(M562Camera *cam, s32 camNo, s32 arg2, M562Work *work)
{
    memset(cam, 0, sizeof(M562Camera));
    cam->work = work;
    cam->camNo = camNo;
    cam->mode = cam->modeOld = 0;
    fn_1_20EF4(cam, cam->camNo);
    {
        Vec up = { 0.0f, 1.0f, 0.0f };
        Vec *p = &up;
        cam->up = *p;
    }
    {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec *p = &pos;
        cam->pos = *p;
        cam->posGoal = cam->pos;
    }
    {
        Vec look = { 0.0f, 0.0f, 0.0f };
        Vec *p = &look;
        cam->look = *p;
        cam->lookGoal = cam->look;
    }
    {
        Vec dir = { 0.0f, 0.0f, -1.0f };
        Vec *p = &dir;
        cam->dir = *p;
        cam->dirGoal = cam->dir;
    }
    if (arg2 == 0) {
        Hu3DCameraViewportSet(camNo, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    cam->rate = 0.4f;
}

// NONMATCHING: the two parameters get swapped nonvolatile registers (r30/r31); otherwise identical
void fn_1_20EF4(M562Camera *cam, s32 camNo)
{
    Hu3DCameraCreate(camNo);
    Hu3DCameraPerspectiveSet(camNo, 45.0f, 20.0f, 50000.0f, 1.2f);
    Hu3DCameraViewportSet(camNo, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(camNo, 0, 0, 640, 480);
    {
        Vec ofs = { 0.0f, 0.0f, 0.0f };
        Vec *p = &ofs;
        cam->lookOfs = *p;
        cam->posOfs = cam->lookOfs;
    }
}

void fn_1_2102C(M562Camera *cam)
{
    memset(cam, 0, sizeof(M562Camera));
}

void fn_1_2105C(M562Camera *cam)
{
    M562Work *work = cam->work;

    switch (cam->mode) {
        case 0:
            fn_1_21280(cam);
            break;
        case 1:
            fn_1_21344(cam);
            break;
        case 2:
            fn_1_21700(cam);
            break;
        case 3:
            fn_1_2191C(cam);
            break;
    }
    fn_1_210F4(cam);
    cam->modeOld = cam->mode;
}

void fn_1_210F4(M562Camera *cam)
{
    float shake;

    if (cam->shakeTime != 0) {
        shake = cam->shakeAmp * sin(3.141592653589793 * cam->shakePhase / 180.0) MUL_SHAKE;
        cam->shakePhase += cam->shakeSpeed;
        cam->shakeAmp *= cam->shakeDecay;
        if (cam->shakeAxis == 0 || cam->shakeAxis == 3) {
            cam->posOfs.x = shake;
            cam->lookOfs.x = shake;
        } else if (cam->shakeAxis == 1 || cam->shakeAxis == 3) {
            cam->posOfs.y = shake;
            cam->lookOfs.y = shake;
        } else if (cam->shakeAxis == 2 || cam->shakeAxis == 3) {
            cam->posOfs.z = shake;
            cam->lookOfs.z = shake;
        }
        if (--cam->shakeTime == 0) {
            {
                Vec zero = { 0.0f, 0.0f, 0.0f };
                Vec *p = &zero;
                cam->lookOfs = *p;
                cam->posOfs = cam->lookOfs;
            }
            cam->shakeAmp = cam->shakeDecay = cam->shakeSpeed = cam->shakePhase = 0.0f;
        }
    }
}

void fn_1_21280(M562Camera *cam)
{
    Vec posDelta;
    Vec lookDelta;
    Vec posFin;
    Vec lookFin;
    M562Work *work = cam->work;

    PSVECSubtract(&cam->posGoal, &cam->pos, &posDelta);
    PSVECSubtract(&cam->lookGoal, &cam->look, &lookDelta);
    PSVECScale(&posDelta, &posDelta, cam->rate);
    PSVECScale(&lookDelta, &lookDelta, cam->rate);
    PSVECAdd(&cam->pos, &posDelta, &cam->pos);
    PSVECAdd(&cam->look, &lookDelta, &cam->look);
    PSVECAdd(&cam->pos, &cam->posOfs, &posFin);
    PSVECAdd(&cam->look, &cam->lookOfs, &lookFin);
    Hu3DCameraPosSetV(cam->camNo, &posFin, &cam->up, &lookFin);
}

void fn_1_21344(M562Camera *cam)
{
    Mtx m;
    Vec posDelta;
    Vec posFin;
    Vec lookFin;
    Quaternion qDir;
    Quaternion qGoal;
    Quaternion qSlerp;
    Vec tmp;
    Vec right;
    Vec up;
    Vec fwd;
    float len;
    float baseLen;
    M562Work *work = cam->work;

    if (cam->modeOld != 1) {
        PSVECSubtract(&cam->look, &cam->pos, &tmp);
        PSVECNormalize(&tmp, &cam->dir);
        PSVECSubtract(&cam->lookGoal, &cam->posGoal, &tmp);
        PSVECNormalize(&tmp, &cam->dirGoal);
    }
    PSVECSubtract(&cam->look, &cam->pos, &tmp);
    baseLen = PSVECMag(&tmp);
    PSVECSubtract(&cam->posGoal, &cam->pos, &posDelta);
    PSVECScale(&posDelta, &posDelta, cam->rate);
    PSVECAdd(&cam->pos, &posDelta, &cam->pos);
    fwd.x = cam->dir.x;
    fwd.y = cam->dir.y;
    fwd.z = cam->dir.z;
    {
        Vec upInit = { 0.0f, 1.0f, 0.0f };
        Vec *p = &upInit;
        up = *p;
    }
    PSVECCrossProduct(&fwd, &up, &right);
    PSVECCrossProduct(&fwd, &right, &up);
    m[0][0] = right.x;
    m[1][0] = right.y;
    m[2][0] = right.z;
    m[0][1] = up.x;
    m[1][1] = up.y;
    m[2][1] = up.z;
    m[0][2] = fwd.x;
    m[1][2] = fwd.y;
    m[2][2] = fwd.z;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    C_QUATMtx(&qDir, m);
    fwd.x = cam->dirGoal.x;
    fwd.y = cam->dirGoal.y;
    fwd.z = cam->dirGoal.z;
    {
        Vec upInit = { 0.0f, 1.0f, 0.0f };
        Vec *p = &upInit;
        up = *p;
    }
    PSVECCrossProduct(&fwd, &up, &right);
    PSVECCrossProduct(&fwd, &right, &up);
    m[0][0] = right.x;
    m[1][0] = right.y;
    m[2][0] = right.z;
    m[0][1] = up.x;
    m[1][1] = up.y;
    m[2][1] = up.z;
    m[0][2] = fwd.x;
    m[1][2] = fwd.y;
    m[2][2] = fwd.z;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    C_QUATMtx(&qGoal, m);
    C_QUATSlerp(&qDir, &qGoal, &qSlerp, cam->slerpRate);
    PSMTXQuat(m, &qSlerp);
    cam->dir.x = m[0][2];
    cam->dir.y = m[1][2];
    cam->dir.z = m[2][2];
    PSVECScale(&cam->dir, &tmp, baseLen);
    len = PSVECMag(&tmp);
    if (len > 5.0f) {
        if (len < 20.0f) {
            PSVECScale(&tmp, &tmp, 20.0f / len);
        }
        PSVECAdd(&cam->pos, &tmp, &cam->look);
    }
    PSVECAdd(&cam->pos, &cam->posOfs, &posFin);
    PSVECAdd(&cam->look, &cam->lookOfs, &lookFin);
    Hu3DCameraPosSetV(cam->camNo, &posFin, &cam->up, &lookFin);
}

void fn_1_21700(M562Camera *cam)
{
    M562Work *work = cam->work;
    M562Player *player = &work->player;
    Vec dir;

    switch (cam->step) {
        case 0: {
            Vec p0 = { 0.0f, 1000.0f, 1400.0f };
            Vec *pp = &p0;
            cam->pos = *pp;
            cam->posGoal = cam->pos;
        }
            {
                Vec l0 = { 0.0f, 100.0f, -200.0f };
                Vec *pl = &l0;
                cam->look = *pl;
                cam->lookGoal = cam->look;
            }
            cam->step++;
            // fallthrough
        case 1: {
            Vec lookFin;
            Vec posFin;
            Vec lookDelta;
            Vec posDelta;
            M562Work *w;

            cam->posGoal.z = 1400.0f + 0.25f * player->pos.z;
            cam->lookGoal.z = 0.5f * player->pos.z - 200.0f;
            w = cam->work;
            PSVECSubtract(&cam->posGoal, &cam->pos, &posDelta);
            PSVECSubtract(&cam->lookGoal, &cam->look, &lookDelta);
            PSVECScale(&posDelta, &posDelta, cam->rate);
            PSVECScale(&lookDelta, &lookDelta, cam->rate);
            PSVECAdd(&cam->pos, &posDelta, &cam->pos);
            PSVECAdd(&cam->look, &lookDelta, &cam->look);
            PSVECAdd(&cam->pos, &cam->posOfs, &posFin);
            PSVECAdd(&cam->look, &cam->lookOfs, &lookFin);
            Hu3DCameraPosSetV(cam->camNo, &posFin, &cam->up, &lookFin);
            break;
        }
    }
    PSVECSubtract(&cam->look, &cam->pos, &dir);
    PSVECNormalize(&dir, &dir);
    fn_1_904(&cam->pos, &dir);
}

void fn_1_2191C(M562Camera *cam)
{
    M562Work *work = cam->work;
    M562Player *player = &work->player;
    Vec dir;

    switch (cam->step) {
        case 0: {
            Vec p0 = { 0.0f, 800.0f, 1400.0f };
            Vec *pp = &p0;
            cam->pos = *pp;
            cam->posGoal = cam->pos;
        }
            {
                Vec l0 = { 0.0f, 100.0f, -200.0f };
                Vec *pl = &l0;
                cam->look = *pl;
                cam->lookGoal = cam->look;
            }
            cam->step++;
            // fallthrough
        case 1: {
            Vec lookFin;
            Vec posFin;
            Vec lookDelta;
            Vec posDelta;
            M562Work *w;

            cam->posGoal.x = 0.8f * player->pos.x;
            cam->lookGoal.x = 0.6f * player->pos.x;
            cam->posGoal.z = 1400.0f + 0.25f * player->pos.z;
            cam->lookGoal.z = 0.5f * player->pos.z - 200.0f;
            w = cam->work;
            PSVECSubtract(&cam->posGoal, &cam->pos, &posDelta);
            PSVECSubtract(&cam->lookGoal, &cam->look, &lookDelta);
            PSVECScale(&posDelta, &posDelta, cam->rate);
            PSVECScale(&lookDelta, &lookDelta, cam->rate);
            PSVECAdd(&cam->pos, &posDelta, &cam->pos);
            PSVECAdd(&cam->look, &lookDelta, &cam->look);
            PSVECAdd(&cam->pos, &cam->posOfs, &posFin);
            PSVECAdd(&cam->look, &cam->lookOfs, &lookFin);
            Hu3DCameraPosSetV(cam->camNo, &posFin, &cam->up, &lookFin);
            break;
        }
    }
    PSVECSubtract(&cam->look, &cam->pos, &dir);
    PSVECNormalize(&dir, &dir);
    fn_1_904(&cam->pos, &dir);
}

void fn_1_21B68(M562Camera *cam, u16 axis, s32 time, float amp, float decay, float speed)
{
    cam->shakeAxis = axis;
    if (cam->shakeTime < time) {
        cam->shakeTime = time;
    }
    if (cam->shakeAmp < amp) {
        cam->shakeAmp = amp;
    }
    cam->shakeDecay = decay;
    cam->shakeSpeed = speed;
    cam->shakePhase = 90.0f;
}

#define M562_CLAMP(v, lo, hi) ((v) > (hi) ? (hi) : ((v) < (lo) ? (lo) : (v)))

// debug free camera (pad driven); prints the camera values on screen
void fn_1_21BA8(M562Camera *cam)
{
    Mtx rotY;
    Mtx rotX;
    Vec dir;
    Vec look;
    float dist;
    float sy;
    float sx;
    float dx;
    float scale;

    look = cam->look;
    PSVECSubtract(&cam->pos, &cam->look, &dir);
    dist = PSVECMag(&dir);
    if ((HuPadBtn[0] & 0x4000) != 0 && (HuPadBtn[0] & 0x2000) == 0) {
        sx = HuPadSubStkX[0] / 59.0f;
        sy = -(HuPadSubStkY[0] / 59.0f);
        sx = ((sx >= 0.0f ? sx : -sx) < 0.1f) ? 0.0f : sx;
        sy = ((sy >= 0.0f ? sy : -sy) < 0.1f) ? 0.0f : sy;
        PSMTXRotRad(rotY, 'Y', 0.05f * sx);
        PSMTXRotRad(rotX, 'X', 0.05f * sy);
        PSMTXMultVec(rotY, &dir, &dir);
        PSMTXMultVec(rotX, &dir, &dir);
        PSVECAdd(&dir, &look, &look);
        cam->posGoal = look;
        cam->pos = cam->posGoal;
        cam->look = cam->lookGoal;
        if ((HuPadBtn[0] & 0x800) != 0) {
            lbl_1_data_AE0 = M562_CLAMP(0.2f + lbl_1_data_AE0, 0.0f, 90.0f);
            Hu3DCameraPerspectiveSet(cam->camNo, lbl_1_data_AE0, 20.0f, 50000.0f, 1.2f);
        } else if ((HuPadBtn[0] & 0x400) != 0) {
            lbl_1_data_AE0 = M562_CLAMP(lbl_1_data_AE0 - 0.2f, 0.0f, 90.0f);
            Hu3DCameraPerspectiveSet(cam->camNo, lbl_1_data_AE0, 20.0f, 50000.0f, 1.2f);
        }
    } else if ((HuPadBtn[0] & 0x4000) == 0 && (HuPadBtn[0] & 0x2000) != 0) {
        sy = -(HuPadSubStkY[0] / 59.0f);
        scale = 1.0f + 0.02f * sy;
        PSVECScale(&dir, &dir, scale);
        PSVECAdd(&dir, &look, &look);
        cam->posGoal = look;
        cam->pos = cam->posGoal;
        cam->look = cam->lookGoal;
    } else if ((HuPadBtn[0] & 0x4000) != 0 && (HuPadBtn[0] & 0x2000) != 0) {
        dx = HuPadSubStkX[0] / 59.0f;
        sy = HuPadSubStkY[0] / 59.0f;
        dx *= 50.0f;
        sy *= 50.0f;
        cam->posGoal.z += dx;
        cam->posGoal.y += sy;
        cam->lookGoal.z += dx;
        cam->lookGoal.y += sy;
    }
    fontcolor = 1;
    print8(0x1BA, 0x152, 1.5f, "PX:%f", cam->posGoal.x);
    print8(0x1BA, 0x15E, 1.5f, "PY:%f", cam->posGoal.y);
    print8(0x1BA, 0x16A, 1.5f, "PZ:%f", cam->posGoal.z);
    print8(0x1BA, 0x176, 1.5f, "IX:%f", cam->lookGoal.x);
    print8(0x1BA, 0x182, 1.5f, "IY:%f", cam->lookGoal.y);
    print8(0x1BA, 0x18E, 1.5f, "IZ:%f", cam->lookGoal.z);
    print8(0x1BA, 0x19A, 1.5f, "FOVY:%f", lbl_1_data_AE0);
    fontcolor = 7;
    print8(0x1B8, 0x150, 1.5f, "PX:%f", cam->posGoal.x);
    print8(0x1B8, 0x15C, 1.5f, "PY:%f", cam->posGoal.y);
    print8(0x1B8, 0x168, 1.5f, "PZ:%f", cam->posGoal.z);
    print8(0x1B8, 0x174, 1.5f, "IX:%f", cam->lookGoal.x);
    print8(0x1B8, 0x180, 1.5f, "IY:%f", cam->lookGoal.y);
    print8(0x1B8, 0x18C, 1.5f, "IZ:%f", cam->lookGoal.z);
    print8(0x1B8, 0x198, 1.5f, "FOVY:%f", lbl_1_data_AE0);
}
