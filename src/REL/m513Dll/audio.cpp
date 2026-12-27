#define HU_ORIG_HuAudFXPanning
#define HU_ORIG_HuAudFXVolSet
#define HU_ORIG_CharModelVoicePanSet
#include "game/disp.h"
#include "humath.h"
#include "game/hu3d.h"
#include "game/charman.h"
#include "game/audio.h"
#include "REL/m513Dll.h"

#define DISP_HALF_W (HU_DISP_WIDTH / 2.0f)
#define DISP_HALF_H (HU_DISP_HEIGHT / 2.0f)

extern "C" {
void fn_1_14348(HuVecF *pos, s16 camBit, HuVecF *out);
int fn_1_145A8(int se, HuVecF *pos);
void fn_1_14918(s16 charNo, HuVecF *pos);
}

// Projects a world position onto the 640x480 screen (x/y only)
extern "C" void fn_1_14348(HuVecF *pos, s16 camBit, HuVecF *out)
{
    Vec local;
    HU3DCAMERA *camera;
    float width;
    float height;
    s16 i;
    Mtx mtx;

    for (i = 0; i < HU3D_CAM_MAX; i++) {
        if (camBit & (1 << i)) {
            break;
        }
    }
    camera = &Hu3DCamera[i];
    MTXLookAt(mtx, &camera->pos, &camera->up, &camera->target);
    MTXMultVec(mtx, pos, &local);
    width = (HuSin(camera->fov / 2) / HuCos(camera->fov / 2)) * local.z * HU_DISP_ASPECT;
    height = (HuSin(camera->fov / 2) / HuCos(camera->fov / 2)) * local.z;
    out->x = DISP_HALF_W + local.x * (DISP_HALF_W / -width);
    out->y = DISP_HALF_H + local.y * (DISP_HALF_H / height);
    out->z = 0.0f;
}

extern "C" int fn_1_145A8(int se, HuVecF *pos)
{
    HuVecF scr;
    HU3DCAMERA *camera = Hu3DCamera;
    fn_1_14348(pos, HU3D_CAM0, &scr);
    float fx = scr.x / 640.0f;
    int pan = 32.0f + (64.0f * fx);
    VECSubtract(pos, &camera->pos, pos);
    float dist = VECMag(pos);
    float rate = (3000.0f - dist) / 3000.0f;
    int vol = 0;
    if (rate > 0.0f) {
        vol = 104.0f + (23.0f * rate);
    }
    int handle = HuAudFXPlay(se);
    HuAudFXPanning(handle, pan);
    HuAudFXVolSet(handle, vol);
    return handle;
}

extern "C" void fn_1_14918(s16 charNo, HuVecF *pos)
{
    HuVecF scr;
    fn_1_14348(pos, HU3D_CAM0, &scr);
    float fx = scr.x / 640.0f;
    int pan;
    pan = 32.0f + (64.0f * fx);
    CharModelVoicePanSet(charNo, pan);
}
