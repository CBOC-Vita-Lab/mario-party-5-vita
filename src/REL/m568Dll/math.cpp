#include <math.h>
#include "game/hu3d.h"
#include "REL/mg_cpp/assert.h"
#include "REL/m568Dll.h"

// The original source file is called misc.cpp (assert file name)
#define ASSERT_FILE(x, file, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, file, line)))

// Quaternion rotating normalized vector a onto b
extern "C" void fn_1_ED98(Quaternion *q, HuVecF *a, HuVecF *b)
{
    HuVecF na;
    HuVecF nb;
    HuVecF cross;
    double dot;
    double s;
    double inv;
    VECNormalize(a, &na);
    VECNormalize(b, &nb);
    dot = VECDotProduct(&na, &nb);
    s = sqrt(2.0 + (2.0 * dot));
    q->w = s * 0.5;
    inv = 1.0 / s;
    VECCrossProduct(&na, &nb, &cross);
    q->x = cross.x * inv;
    q->y = cross.y * inv;
    q->z = cross.z * inv;
}

// Rotated basis axis of quaternion q: axis is 'X', 'Y' or 'Z' (negative = inverted)
extern "C" void fn_1_F0F4(HuVecF *out, Quaternion *q, int axis)
{
    double qx = q->x;
    double qy = q->y;
    double qz = q->z;
    double qw = q->w;
    double x, y, z;
    u32 neg = (u32)axis >> 31;
    int a = (u8)neg ? -axis : axis;
    switch (a) {
    case 'X':
        x = 1.0 + (-2.0 * ((qy * qy) + (qz * qz)));
        y = 2.0 * ((qx * qy) - (qw * qz));
        z = 2.0 * ((qx * qz) + (qw * qy));
        break;
    case 'Y':
        x = 2.0 * ((qx * qy) + (qw * qz));
        // ORIGINAL BUG: should be (qx*qx + qz*qz)
        y = 1.0 + (-2.0 * ((qx * qx) - (qz * qz)));
        z = 2.0 * ((qy * qz) + (qw * qx));
        break;
    case 'Z':
        x = 2.0 * ((qx * qz) + (qw * qy));
        y = 2.0 * ((qy * qz) - (qw * qx));
        z = 1.0 + (-2.0 * ((qx * qx) + (qy * qy)));
        break;
    default:
        ASSERT_FILE(!"Invalid Axis", "misc.cpp", 0x52);
        return;
    }
    if ((u8)neg) {
        x = -x;
        y = -y;
        z = -z;
    }
    out->x = x;
    out->y = y;
    out->z = z;
}

// Reflect v about the plane with normal n
extern "C" void fn_1_F384(HuVecF *out, HuVecF *n, HuVecF *v)
{
    float k;
    float dot;
    dot = VECDotProduct(n, v);
    k = -2.0f * dot;
    VECScale(n, out, k);
    VECAdd(v, out, out);
}

static inline float Dot(HuVecF *a, HuVecF *b)
{
    return VECDotProduct(a, b);
}

// Plane through three points
extern "C" void fn_1_F424(m568::Plane *plane, HuVecF *a, HuVecF *b, HuVecF *c)
{
    HuVecF ab;
    HuVecF bc;
    VECSubtract(a, b, &ab);
    VECSubtract(b, c, &bc);
    VECCrossProduct(&ab, &bc, &plane->n);
    VECNormalize(&plane->n, &plane->n);
    plane->d = -Dot(&plane->n, a);
}

extern "C" float fn_1_F4C4(m568::Plane *plane, HuVecF *p)
{
    return plane->d + Dot(&plane->n, p);
}

// Intersection of the line a->b with a plane: d0/d1 are the signed distances of the end points
extern "C" void fn_1_F518(HuVecF *out, HuVecF *a, HuVecF *b, float d0, float d1)
{
    HuVecF ba;
    float diff = d1 - d0;
    if (diff != 0.0f) {
        VECSubtract(b, a, &ba);
        VECScale(&ba, &ba, -d0 / diff);
        VECAdd(a, &ba, out);
    } else {
        out->x = b->x;
        out->y = b->y;
        out->z = b->z;
    }
}

static inline float DotCopy(HuVecF *a, HuVecF *b)
{
    float r = VECDotProduct(a, b);
    return r;
}

extern "C" int fn_1_F5EC(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *p, HuVecF *normal)
{
    HuVecF va;
    HuVecF vb;
    HuVecF vc;
    HuVecF cross;
    int result;
    u8 ok;
    VECSubtract(a, p, &va);
    VECSubtract(b, p, &vb);
    VECSubtract(c, p, &vc);
    result = 0;
    ok = 0;
    VECCrossProduct(&va, &vb, &cross);
    float d1 = Dot(&cross, normal);
    if (d1 >= 0.0f) {
        VECCrossProduct(&vb, &vc, &cross);
        float d2 = Dot(&cross, normal);
        if (d2 >= 0.0f) {
            ok = 1;
        }
    }
    if (ok) {
        VECCrossProduct(&vc, &va, &cross);
        float d3 = Dot(&cross, normal);
        if (d3 >= 0.0f) {
            result = 1;
        }
    }
    return result;
}
