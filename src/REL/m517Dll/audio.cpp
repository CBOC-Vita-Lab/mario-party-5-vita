#include "REL/m501/m501_math.h"
#include "game/disp.h"
#include "game/hu3d.h"
#include "humath.h"

extern "C" {
#include "game/audio.h"
#include "game/charman.h"
}

#define DISP_HALF_W (HU_DISP_WIDTH/2.0f)
#define DISP_HALF_H (HU_DISP_HEIGHT/2.0f)

extern "C" void fn_1_1B48C(HuVecF *src, s16 cameraBit, HuVecF *dst);
extern "C" int fn_1_1B6EC(int seNo, HuVecF *pos);
extern "C" void fn_1_1B9B8(s16 charNo, HuVecF *pos);
extern "C" void fn_1_1BC6C(int se, HuVecF *pos);

// local copy of Hu3D3Dto2D (the inlined callee of the pan functions below)
extern "C" void fn_1_1B48C(HuVecF *src, s16 cameraBit, HuVecF *dst)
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

// play a sound effect panned according to the screen position of pos
extern "C" int fn_1_1B6EC(int seNo, HuVecF *pos)
{
    HuVecF screen;
    float panRate;
    s16 pan;
    int se;
    Vec cpos;
    HU3DCAMERA *cameraP;
    float height;
    float width;
    s16 i;
    Mtx lookAt;
    for (i = 0; i < HU3D_CAM_MAX; i++) {
        if ((1 << i) & 1) {
            break;
        }
    }
    cameraP = &Hu3DCamera[i];
    MTXLookAt(lookAt, &cameraP->pos, &cameraP->up, &cameraP->target);
    MTXMultVec(lookAt, pos, &cpos);
    width = (HuSin(cameraP->fov/2) / HuCos(cameraP->fov/2)) * cpos.z * HU_DISP_ASPECT;
    height = (HuSin(cameraP->fov/2) / HuCos(cameraP->fov/2)) * cpos.z;
    screen.x = DISP_HALF_W + cpos.x * (DISP_HALF_W / -width);
    screen.y = DISP_HALF_H + cpos.y * (DISP_HALF_H / height);
    screen.z = 0.0f;
    panRate = screen.x/640.0f;
    pan = (s16)(40.0f + 48.0f*panRate);
    se = HuAudFXPlay(seNo);
    HuAudFXPanning(se, pan);
    return se;
}

extern "C" void fn_1_1B9B8(s16 charNo, HuVecF *pos)
{
    HuVecF screen;
    float panRate;
    s16 pan;
    Vec cpos;
    HU3DCAMERA *cameraP;
    float height;
    float width;
    s16 i;
    Mtx lookAt;
    for (i = 0; i < HU3D_CAM_MAX; i++) {
        if ((1 << i) & 1) {
            break;
        }
    }
    cameraP = &Hu3DCamera[i];
    MTXLookAt(lookAt, &cameraP->pos, &cameraP->up, &cameraP->target);
    MTXMultVec(lookAt, pos, &cpos);
    width = (HuSin(cameraP->fov/2) / HuCos(cameraP->fov/2)) * cpos.z * HU_DISP_ASPECT;
    height = (HuSin(cameraP->fov/2) / HuCos(cameraP->fov/2)) * cpos.z;
    screen.x = DISP_HALF_W + cpos.x * (DISP_HALF_W / -width);
    screen.y = DISP_HALF_H + cpos.y * (DISP_HALF_H / height);
    screen.z = 0.0f;
    panRate = screen.x/640.0f;
    pan = (s16)(40.0f + 48.0f*panRate);
    CharModelVoicePanSet(charNo, pan);
}

extern "C" void fn_1_1BC6C(int se, HuVecF *pos)
{
    HuVecF screen;
    float panRate;
    s16 pan;
    Vec cpos;
    HU3DCAMERA *cameraP;
    float height;
    float width;
    s16 i;
    Mtx lookAt;
    for (i = 0; i < HU3D_CAM_MAX; i++) {
        if ((1 << i) & 1) {
            break;
        }
    }
    cameraP = &Hu3DCamera[i];
    MTXLookAt(lookAt, &cameraP->pos, &cameraP->up, &cameraP->target);
    MTXMultVec(lookAt, pos, &cpos);
    width = (HuSin(cameraP->fov/2) / HuCos(cameraP->fov/2)) * cpos.z * HU_DISP_ASPECT;
    height = (HuSin(cameraP->fov/2) / HuCos(cameraP->fov/2)) * cpos.z;
    screen.x = DISP_HALF_W + cpos.x * (DISP_HALF_W / -width);
    screen.y = DISP_HALF_H + cpos.y * (DISP_HALF_H / height);
    screen.z = 0.0f;
    panRate = screen.x/640.0f;
    pan = (s16)(40.0f + 48.0f*panRate);
    HuAudFXPanning(se, pan);
}
