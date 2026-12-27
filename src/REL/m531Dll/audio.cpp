#define HU_ORIG_HuAudFXPanning
#define HU_ORIG_CharModelVoicePanSet
#include "REL/m531Dll.h"
#include "game/disp.h"
#include "game/hsfex.h"
#include "humath.h"

extern "C" {
#include "game/audio.h"
#include "game/charman.h"
}

#define DISP_HALF_W (HU_DISP_WIDTH/2.0f)
#define DISP_HALF_H (HU_DISP_HEIGHT/2.0f)

// local copy of Hu3D3Dto2D (the inlined callee of the pan functions below)
void fn_1_CB98(HuVecF *src, s16 cameraBit, HuVecF *dst)
{
    Vec pos;
    HU3DCAMERA *cameraP;
    float width;
    float height;
    s16 i;
    Mtx lookAt;

    for (i = 0; i < HU3D_CAM_MAX; i++) {
        if (cameraBit & (1 << i)) {
            break;
        }
    }
    cameraP = &Hu3DCamera[i];
    MTXLookAt(lookAt, &cameraP->pos, &cameraP->up, &cameraP->target);
    MTXMultVec(lookAt, src, &pos);
    width = (HuSin(cameraP->fov/2) / HuCos(cameraP->fov/2)) * pos.z * HU_DISP_ASPECT;
    height = (HuSin(cameraP->fov/2) / HuCos(cameraP->fov/2)) * pos.z;
    dst->x = DISP_HALF_W + pos.x * (DISP_HALF_W / -width);
    dst->y = DISP_HALF_H + pos.y * (DISP_HALF_H / height);
    dst->z = 0.0f;
}

extern "C" int fn_1_CDF8(int seNo, HuVecF *pos)
{
    HuVecF screen;
    int pan;
    int se;
    float x;
    fn_1_CB98(pos, 1, &screen);
    x = screen.x / 640.0f;
    pan = 48.0f + 32.0f * x;
    se = HuAudFXPlay(seNo);
    HuAudFXPanning(se, pan);
    return se;
}

extern "C" void fn_1_D0C4(s16 charNo, HuVecF *pos)
{
    HuVecF screen;
    int pan;
    float x;
    fn_1_CB98(pos, 1, &screen);
    x = screen.x / 640.0f;
    pan = 48.0f + 32.0f * x;
    CharModelVoicePanSet(charNo, pan);
}

extern "C" void fn_1_D378(int se, HuVecF *pos)
{
    HuVecF screen;
    int pan;
    float x;
    fn_1_CB98(pos, 1, &screen);
    x = screen.x / 640.0f;
    pan = 48.0f + 32.0f * x;
    HuAudFXPanning(se, pan);
}
