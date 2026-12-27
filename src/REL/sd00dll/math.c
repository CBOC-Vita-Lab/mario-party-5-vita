#include "game/hsfex.h"
#include "game/hu3d.h"

#include <math.h>

#include "REL/sd00dll.h"

#define MATH_RAD(deg) (3.141592653589793 * (deg) / 180.0)

void MathMtxRotGet(Mtx mtx, Vec *rot)
{
    float tmp;

    Hu3DMtxRotGet(mtx, rot);
    if (rot->y == -90.0f) {
        tmp = -rot->z;
        rot->z = -rot->x;
        rot->x = tmp;
    }
}

void MathMtxRotSet(Vec *rot, Vec *dst, Mtx outMtx)
{
    Mtx localMtx;
    Mtx rotMtx;
    MtxPtr resMtx;
    float tmp;

    resMtx = outMtx ? outMtx : localMtx;
    PSMTXIdentity(resMtx);
    PSMTXRotRad(rotMtx, 'y', 0.017453292f * rot->y);
    PSMTXConcat(resMtx, rotMtx, resMtx);
    PSMTXRotRad(rotMtx, 'x', 0.017453292f * rot->x);
    PSMTXConcat(resMtx, rotMtx, resMtx);
    PSMTXRotRad(rotMtx, 'z', 0.017453292f * rot->z);
    PSMTXConcat(resMtx, rotMtx, resMtx);
    Hu3DMtxRotGet(resMtx, dst);
    if (dst->y == -90.0f) {
        tmp = -dst->z;
        dst->z = -dst->x;
        dst->x = tmp;
    }
}

void MathPlaneRotMtxGet(Vec *dir, Vec *up, Mtx dst, float angle)
{
    Mtx rotMtx;
    Vec axes[2] = { { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
    Vec right;
    Vec upVec;
    Vec fwd;
    Vec ref;
    float absY;

    PSVECNormalize(dir, &fwd);
    if (up) {
        PSVECNormalize(up, &ref);
    } else {
        absY = (fwd.y > 0.0f) ? fwd.y : -fwd.y;
        if (absY < 0.98f) {
            ref = axes[0];
        } else {
            ref = axes[1];
        }
    }
    PSVECCrossProduct(&ref, &fwd, &right);
    PSVECNormalize(&right, &right);
    PSVECCrossProduct(&fwd, &right, &upVec);
    PSVECNormalize(&upVec, &upVec);
    dst[0][0] = right.x;
    dst[1][0] = right.y;
    dst[2][0] = right.z;
    dst[0][1] = upVec.x;
    dst[1][1] = upVec.y;
    dst[2][1] = upVec.z;
    dst[0][2] = fwd.x;
    dst[1][2] = fwd.y;
    dst[2][2] = fwd.z;
    if (!up) {
        PSMTXRotRad(rotMtx, 'z', 0.017453292f * angle);
        PSMTXConcat(dst, rotMtx, dst);
    }
}

Vec *MathVecInterpolate(Vec *dst, Vec a, Vec b, float f1, float f2)
{
    Vec up = { 0.0f, 1.0f, 0.0f };

    MathVecInterpolate2(dst, a, b, up, f1, f2);
    return dst;
}

void MathVecInterpolate2(Vec *dst, Vec a, Vec b, Vec c, float f1, float f2)
{
    Vec result;
    float len;
    float scale;

    PSVECSubtract(&b, &a, &result);
    len = PSVECMag(&result);
    if (len > 0.0f) {
        PSVECNormalize(&result, &result);
        PSVECScale(&result, &result, len * f2);
        PSVECAdd(&result, &a, &result);
    } else {
        result = a;
    }
    len = 0.5f - f2;
    if (len < 0.0f) {
        len = -len;
    }
    scale = 2.0f * (len * sqrtf(f1));
    scale = f1 - (scale * scale);
    PSVECNormalize(&c, &c);
    PSVECScale(&c, &c, scale);
    PSVECAdd(&result, &c, &result);
    *dst = result;
}

void LightColorSet(s16 modelId, s32 matNo, u8 r, u8 g, u8 b)
{
    HSFDATA *hsf;
    HSFMATERIAL *mat;
    s32 i;

    if (modelId == -1) {
        return;
    }
    hsf = Hu3DData[modelId].hsf;
    mat = hsf->material;
    if (matNo == 0xFF) {
        for (i = 0; i < hsf->materialNum; i++, mat++) {
            mat->color[0] = r;
            mat->color[1] = g;
            mat->color[2] = b;
        }
    } else if (hsf->materialNum >= matNo) {
        mat[matNo].color[0] = r;
        mat[matNo].color[1] = g;
        mat[matNo].color[2] = b;
    }
}

float MathLerp(s32 type, float t)
{
    float res;

    t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
    switch (type) {
        case 0:
            res = 1.0 - cos(MATH_RAD(90.0f * t));
            break;
        case 1:
            res = sin(MATH_RAD(90.0f * t));
            break;
        case 2:
            res = (1.0 - cos(MATH_RAD(180.0f * t))) / 2.0;
            break;
        case 3:
            if (t < 0.5) {
                res = sin(MATH_RAD(90.0f * t));
            } else {
                res = 2.0 - cos(MATH_RAD(90.0f * t));
            }
            res *= 0.5f;
            break;
        case 4:
            res = t;
            break;
        case 5:
            res = sin(MATH_RAD(180.0f * t));
            break;
    }
    return res;
}

void MathRotVecMulti(Vec *rot, s32 num, Vec *src, Vec *dst)
{
    Mtx mtx;
    Mtx rotMtx;
    s32 i;

    PSMTXIdentity(mtx);
    PSMTXRotRad(rotMtx, 'y', 0.017453292f * rot->y);
    PSMTXConcat(mtx, rotMtx, mtx);
    PSMTXRotRad(rotMtx, 'x', 0.017453292f * rot->x);
    PSMTXConcat(mtx, rotMtx, mtx);
    PSMTXRotRad(rotMtx, 'z', 0.017453292f * rot->z);
    PSMTXConcat(mtx, rotMtx, mtx);
    for (i = 0; i < num; i++) {
        PSMTXMultVec(mtx, &src[i], &dst[i]);
    }
}

void MathMultVecMulti(Mtx mtx, s32 num, Vec *src, Vec *dst)
{
    s32 i;

    for (i = 0; i < num; i++) {
        PSMTXMultVec(mtx, &src[i], &dst[i]);
    }
}
