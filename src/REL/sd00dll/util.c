#define _MATH_H

#include "game/frand.h"
#include "game/hu3d.h"


#include "REL/sd00dll.h"

double sin(double x);
double cos(double x);

#define UTIL_RAD(deg) (3.141592653589793 * (deg) / 180.0)

// mode 0: random point on a circle (around dir if given, otherwise around the Y axis); else: random point on a sphere.
// ORIGINAL BUG: the dir branch uses &dir (address of the pointer parameter) instead of dir.
// All callers pass dir = NULL, so it is never reached.
void SdRandomPosGet(Vec *dst, s32 mode, Vec *base, Vec *dir, float max, float min)
{
    Mtx mtx;
    Mtx mtx2;
    Vec result = { 0.0f, 0.0f, 0.0f };
    Vec axes[2] = { { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } };
    Vec dirN;
    float dot;
    Vec *ref;

    if (mode == 0) {
        if (dir) {
            PSVECNormalize((Vec *)&dir, &dirN);
            dot = PSVECDotProduct(&dirN, &axes[0]);
            if (dot < 0.707f && dot > -0.707f) {
                ref = &axes[0];
            } else {
                ref = &axes[1];
            }
            PSVECCrossProduct(&dirN, ref, &result);
            PSVECNormalize(&result, &result);
            PSVECScale(&result, &result, min + (float)frandmod((u32)(max - min)));
            PSMTXRotAxisRad(mtx, &dirN, 0.017453292f * (float)frandmod(360));
            PSMTXMultVec(mtx, &result, &result);
        } else {
            result.x = min + (float)frandmod((u32)(max - min));
            PSMTXRotRad(mtx, 'y', 0.017453292f * (float)frandmod(360));
            PSMTXMultVec(mtx, &result, &result);
        }
    } else {
        result.x = min + (float)frandmod((u32)(max - min));
        PSMTXRotRad(mtx, 'x', 0.017453292f * ((float)frandmod(180) - 90.0f));
        PSMTXRotRad(mtx2, 'y', 0.017453292f * (float)frandmod(360));
        PSMTXConcat(mtx, mtx2, mtx);
        PSMTXMultVec(mtx, &result, &result);
    }
    PSVECAdd(&result, base, &result);
    *dst = result;
}

void SdModelGlowSet(s16 modelId)
{
    HSFDATA *hsf = Hu3DData[modelId].hsf;
    HSFMATERIAL *mat = hsf->material;

    mat[2].litColor[0] = 0;
    mat[2].litColor[1] = 0;
    mat[2].litColor[2] = 0;
    mat[2].color[0] = 0x19;
    mat[2].color[1] = 0x19;
    mat[2].color[2] = 0x4C;
    mat[2].shadowColor[0] = 0xFF;
    mat[2].shadowColor[1] = 0xFF;
    mat[2].shadowColor[2] = 0xFF;
    mat[3].litColor[0] = 0;
    mat[3].litColor[1] = 0;
    mat[3].litColor[2] = 0;
    mat[3].color[0] = 0x19;
    mat[3].color[1] = 0x19;
    mat[3].color[2] = 0x4C;
    mat[3].shadowColor[0] = 0xFF;
    mat[3].shadowColor[1] = 0xFF;
    mat[3].shadowColor[2] = 0xFF;
}

void SdScreenPosGet(Vec *pos, s16 camBits, Vec *out)
{
    Mtx mtx;
    Vec view;
    HU3DCAMERA *cam;
    float halfW;
    float halfH;
    s16 i;

    for (i = 0; i < 16; i++) {
        if (camBits & (1 << i)) {
            break;
        }
    }
    cam = &Hu3DCamera[i];
    C_MTXLookAt(mtx, &cam->pos, &cam->up, &cam->target);
    PSMTXMultVec(mtx, pos, &view);
    halfW = 1.2f * (view.z * (sin(UTIL_RAD(cam->fov / 2.0f)) / cos(UTIL_RAD(cam->fov / 2.0f))));
    halfH = view.z * (sin(UTIL_RAD(cam->fov / 2.0f)) / cos(UTIL_RAD(cam->fov / 2.0f)));
    out->x = 288.0f + (view.x * (288.0f / -halfW));
    out->y = 240.0f + (view.y * (240.0f / halfH));
    out->z = view.z;
}
