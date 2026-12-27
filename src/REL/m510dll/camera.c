#include "dolphin.h"
#include "game/hu3d.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "string.h"

#include "REL/m510dll.h"

static void fn_1_8B1C(M510Camera *camera, s32 camNo);

#define M510_CAM_CLAMP(v, lo, hi) ((v) > (hi) ? (hi) : ((v) < (lo) ? (lo) : (v)))

void fn_1_89B8(M510Camera *camera, M510Game *game)
{
    memset(camera, 0, sizeof(M510Camera));
    camera->game = game;
    camera->camNo = 1;
    fn_1_8B1C(camera, camera->camNo);
    camera->up = (Vec){ 0.0f, 1.0f, 0.0f };
    camera->posCur = (Vec){ 380.0f, 7300.0f, 29835.0f };
    camera->pos = camera->posCur;
    camera->atCur = (Vec){ 380.0f, 104.0f, 400.0f };
    camera->at = camera->atCur;
    camera->smooth = 0.4f;
}

static void fn_1_8B1C(M510Camera *camera, s32 camNo)
{
    Hu3DCameraCreate(camNo);
    Hu3DCameraPerspectiveSet(camNo, 2.0f, 400.0f, 100000.0f, 1.2f);
    Hu3DCameraViewportSet(camNo, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(camNo, 0, 0, 640, 480);
}

void fn_1_8BEC(M510Camera *volatile camera)
{
    memset(camera, 0, sizeof(M510Camera));
}

void fn_1_8C1C(M510Camera *camera)
{
    Vec dPos;
    Vec dAt;
    Vec outPos;
    Vec outAt;
    M510Game *game;
    OMOBJMAN *objman;

    game = camera->game;
    objman = game->objman;
    PSVECSubtract(&camera->pos, &camera->posCur, &dPos);
    PSVECSubtract(&camera->at, &camera->atCur, &dAt);
    PSVECScale(&dPos, &dPos, camera->smooth);
    PSVECScale(&dAt, &dAt, camera->smooth);
    PSVECAdd(&camera->posCur, &dPos, &camera->posCur);
    PSVECAdd(&camera->atCur, &dAt, &camera->atCur);
    {
        Vec zero = { 0.0f, 0.0f, 0.0f };
        Vec *zp = &zero;
        camera->shakeAt = *zp;
    }
    camera->shakePos = camera->shakeAt;
    PSVECAdd(&camera->posCur, &camera->shakePos, &outPos);
    PSVECAdd(&camera->atCur, &camera->shakeAt, &outAt);
    Hu3DCameraPosSetV(camera->camNo, &outPos, &camera->up, &outAt);
}

static float lbl_1_data_3D0 = 2.0f;

// debug free camera (pad driven); prints the camera values on screen
// NONMATCHING: register allocation / stack layout only
void fn_1_8D48(M510Camera *cam)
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

    look = cam->atCur;
    PSVECSubtract(&cam->posCur, &cam->atCur, &dir);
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
        cam->pos = look;
        cam->posCur = cam->pos;
        cam->atCur = cam->at;
        if ((HuPadBtn[0] & 0x800) != 0) {
            lbl_1_data_3D0 = M510_CAM_CLAMP(0.2f + lbl_1_data_3D0, 0.0f, 90.0f);
            Hu3DCameraPerspectiveSet(cam->camNo, lbl_1_data_3D0, 400.0f, 100000.0f, 1.2f);
        } else if ((HuPadBtn[0] & 0x400) != 0) {
            lbl_1_data_3D0 = M510_CAM_CLAMP(lbl_1_data_3D0 - 0.2f, 0.0f, 90.0f);
            Hu3DCameraPerspectiveSet(cam->camNo, lbl_1_data_3D0, 400.0f, 100000.0f, 1.2f);
        }
    } else if ((HuPadBtn[0] & 0x4000) == 0 && (HuPadBtn[0] & 0x2000) != 0) {
        sy = -(HuPadSubStkY[0] / 59.0f);
        scale = 1.0f + 0.02f * sy;
        PSVECScale(&dir, &dir, scale);
        PSVECAdd(&dir, &look, &look);
        cam->pos = look;
        cam->posCur = cam->pos;
        cam->atCur = cam->at;
    } else if ((HuPadBtn[0] & 0x4000) != 0 && (HuPadBtn[0] & 0x2000) != 0) {
        dx = HuPadSubStkX[0] / 59.0f;
        sy = HuPadSubStkY[0] / 59.0f;
        dx *= 50.0f;
        sy *= 50.0f;
        cam->pos.x += dx;
        cam->pos.y += sy;
        cam->at.x += dx;
        cam->at.y += sy;
    }
    fontcolor = 3;
    print8(0x1B8, 0x150, 1.5f, "PX:%f", cam->pos.x);
    print8(0x1B8, 0x15C, 1.5f, "PY:%f", cam->pos.y);
    print8(0x1B8, 0x168, 1.5f, "PZ:%f", cam->pos.z);
    print8(0x1B8, 0x174, 1.5f, "IX:%f", cam->at.x);
    print8(0x1B8, 0x180, 1.5f, "IY:%f", cam->at.y);
    print8(0x1B8, 0x18C, 1.5f, "IZ:%f", cam->at.z);
    print8(0x1B8, 0x198, 1.5f, "FOVY:%f", lbl_1_data_3D0);
}
