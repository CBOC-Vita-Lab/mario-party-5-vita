#define _MATH_H
#include "game/esprite.h"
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

#include "REL/m575dll.h"

double sin(double);

static void fn_1_86A8(M575CameraData *cam, s32 cameraBit);

static s32 lbl_1_data_278[8] = { 1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80 };
static char lbl_1_data_298[6] = "PX:%f";
static char lbl_1_data_29E[6] = "PY:%f";
static char lbl_1_data_2A4[6] = "PZ:%f";
static char lbl_1_data_2AA[6] = "IX:%f";
static char lbl_1_data_2B0[6] = "IY:%f";
static char lbl_1_data_2B6[10] = "IZ:%f";

void fn_1_851C(M575CameraData *cam, s32 side, M575Player *volatile player)
{
    memset(cam, 0, 0x68);
    cam->player = player;
    cam->cameraBit = lbl_1_data_278[side * 4];
    fn_1_86A8(cam, cam->cameraBit);
    cam->up = (Vec){ 0.0f, 1.0f, 0.0f };
    cam->posCur = (Vec){ 0.0f, 1370.0f, 1270.0f };
    cam->pos = cam->posCur;
    cam->atCur = (Vec){ 0.0f, 200.0f, 0.0f };
    cam->at = cam->atCur;
    cam->smooth = 0.4f;
    if (side != 0) {
        Hu3DCameraScissorSet(cam->cameraBit, 0, 0, 0, 0);
    }
}

static void fn_1_86A8(M575CameraData *cam, s32 cameraBit)
{
    Hu3DCameraCreate(cameraBit);
    Hu3DCameraPerspectiveSet(cameraBit, 45.0f, 20.0f, 80000.0f, 1.2f);
    Hu3DCameraViewportSet(cameraBit, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(cameraBit, 0, 0, 640, 480);
}

void fn_1_8778(M575CameraData *volatile cam)
{
    memset(cam, 0, 0x68);
}

void fn_1_87A8(M575CameraData *cam)
{
    Vec dPos;
    Vec dAt;
    Vec outPos;
    Vec outAt;
    f32 amp;
    M575Player *player;
    M575Game *game;

    player = cam->player;
    game = player->game;
    PSVECSubtract(&cam->pos, &cam->posCur, &dPos);
    PSVECSubtract(&cam->at, &cam->atCur, &dAt);
    PSVECScale(&dPos, &dPos, cam->smooth);
    PSVECScale(&dAt, &dAt, cam->smooth);
    PSVECAdd(&cam->posCur, &dPos, &cam->posCur);
    PSVECAdd(&cam->atCur, &dAt, &cam->atCur);
    if (cam->shake != 0) {
        amp = (f32)((s32)game->frameCnt % 4) / 4.0f;
        amp = 3.0 * sin((3.141592653589793 * (f64)(360.0f * amp)) / 180.0) MUL_SHAKE;
        cam->shakeAt = (Vec){ amp, amp, 0.0f };
        cam->shakePos = cam->shakeAt;
    } else {
        cam->shakeAt = (Vec){ 0.0f, 0.0f, 0.0f };
        cam->shakePos = cam->shakeAt;
    }
    PSVECAdd(&cam->posCur, &cam->shakePos, &outPos);
    PSVECAdd(&cam->atCur, &cam->shakeAt, &outAt);
    Hu3DCameraPosSetV(cam->cameraBit, &outPos, &cam->up, &outAt);
}

void fn_1_89D8(M575CameraData *cam0, M575CameraData *cam1, f32 t)
{
    M575Game *game;
    M575Player *player;

    player = cam0->player;
    game = player->game;
    espDispOn(game->espId2602);
    espPosSet(game->espId2602, 576.0f * (1.0f - t), 240.0f);
    Hu3DCameraPerspectiveSet(cam0->cameraBit, 45.0f, 20.0f, 80000.0f, (576.0f * (1.0f - t)) / 480.0f);
    Hu3DCameraViewportSet(cam0->cameraBit, 0.0f, 0.0f, 640.0f * (1.0f - t), 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(cam0->cameraBit, 0, 0, (u32)(640.0f * (1.0f - t)), 480);
    Hu3DCameraPerspectiveSet(cam1->cameraBit, 45.0f, 20.0f, 80000.0f, (576.0f * t) / 480.0f);
    Hu3DCameraViewportSet(cam1->cameraBit, 640.0f * (1.0f - t), 0.0f, 640.0f * t, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(cam1->cameraBit, (u32)(640.0f * (1.0f - t)), 0, (u32)(640.0f * t), 480);
}

void fn_1_8C68(M575CameraData *cam)
{
    Mtx rotY;
    Mtx rotX;
    Vec offset;
    Vec base;
    f32 mag;
    f32 ty;
    f32 tx;
    f32 absX;
    f32 vx;
    f32 absY;
    f32 vy;
    f32 scale;

    base = cam->atCur;
    PSVECSubtract(&cam->posCur, &cam->atCur, &offset);
    mag = PSVECMag(&offset);
    if ((HuPadBtn[0] & 0x4000) != 0 && (HuPadBtn[0] & 0x2000) == 0) {
        tx = (f32)HuPadSubStkX[0] / 59.0f;
        ty = -((f32)HuPadSubStkY[0] / 59.0f);
        if (tx >= 0.0f) {
            absX = tx;
        } else {
            absX = -tx;
        }
        if (absX < 0.1f) {
            vx = 0.0f;
        } else {
            vx = tx;
        }
        tx = vx;
        if (ty >= 0.0f) {
            absY = ty;
        } else {
            absY = -ty;
        }
        if (absY < 0.1f) {
            vy = 0.0f;
        } else {
            vy = ty;
        }
        ty = vy;
        PSMTXRotRad(rotY, 'Y', 0.05f * tx);
        PSMTXRotRad(rotX, 'X', 0.05f * ty);
        PSMTXMultVec(rotY, &offset, &offset);
        PSMTXMultVec(rotX, &offset, &offset);
        PSVECAdd(&offset, &base, &base);
        cam->pos = base;
        cam->posCur = cam->pos;
        cam->atCur = cam->at;
    } else if ((HuPadBtn[0] & 0x4000) == 0 && (HuPadBtn[0] & 0x2000) != 0) {
        ty = -((f32)HuPadSubStkY[0] / 59.0f);
        scale = 1.0f + (0.02f * ty);
        PSVECScale(&offset, &offset, scale);
        PSVECAdd(&offset, &base, &base);
        cam->pos = base;
        cam->posCur = cam->pos;
        cam->atCur = cam->at;
    } else if ((HuPadBtn[0] & 0x4000) != 0 && (HuPadBtn[0] & 0x2000) != 0) {
        tx = (f32)HuPadSubStkX[0] / 59.0f;
        ty = (f32)HuPadSubStkY[0] / 59.0f;
        tx *= 50.0f;
        ty *= 50.0f;
        cam->pos.x += tx;
        cam->pos.y += ty;
        cam->at.x += tx;
        cam->at.y += ty;
    }
    fontcolor = 1;
    print8(0x28, 0x150, 1.5f, lbl_1_data_298, cam->pos.x);
    print8(0x28, 0x15C, 1.5f, lbl_1_data_29E, cam->pos.y);
    print8(0x28, 0x168, 1.5f, lbl_1_data_2A4, cam->pos.z);
    print8(0x28, 0x174, 1.5f, lbl_1_data_2AA, cam->at.x);
    print8(0x28, 0x180, 1.5f, lbl_1_data_2B0, cam->at.y);
    print8(0x28, 0x18C, 1.5f, lbl_1_data_2B6, cam->at.z);
}
