#include <math.h>
#include "game/hu3d.h"
#include "REL/mg_cpp/assert.h"
#include "REL/m517Dll/misc.h"

// ORIGINAL: double precision vector helpers (the original header is called mtx64.h)
#define ASSERT_FILE(x, file, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, file, line)))

extern "C" void fn_1_EBD0(HuVecF *out, HuVecF *a, HuVecF *b, HuVecF *c, float scale, float k1, float k2, float k3)
{
    HuVecF dir;
    HuVecF scaled;
    HuVecF rel;
    HuVecF *p;
    HuVecF *tmp;
    HuVecF *res;
    float k;
    float mag;
    float dot;
    float len;
    VECSubtract(a, b, &dir);
    VECSubtract(c, b, &rel);
    p = &rel;
    tmp = p;
    VECScale(tmp, &scaled, scale);
    mag = VECMag(&dir);
    dot = VECDotProduct(&dir, &scaled);
    len = VECMag(&dir);
    k = (k1 * (k3 - len)) + (k2 * (dot / mag));
    VECNormalize(&dir, &dir);
    VECScale(&dir, &dir, k);
    VECAdd(&dir, a, &rel);
    res = &rel;
    *out = *res; // NONMATCHING: struct copy emits lfs/stfs instead of lwz/stw, GPR order differs
}

// Quaternion rotating normalized vector a onto b
extern "C" void fn_1_ED24(Qtrn *q, HuVecF *a, HuVecF *b)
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
extern "C" void fn_1_F080(HuVecF *out, Qtrn *q, int axis)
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
        ASSERT_LINE(!"Invalid Axis", 0x51);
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

extern "C" void fn_1_F310(HuVecF *out, HuVecF *n, HuVecF *v)
{
    float k;
    float dot;
    dot = VECDotProduct(n, v);
    k = -2.0f * dot;
    VECScale(n, out, k);
    VECAdd(v, out, out);
}

// Plane through three points
extern "C" void fn_1_F3B0(Plane64 *plane, HuVecF *a, HuVecF *b, HuVecF *c)
{
    Vec64 ab;
    Vec64 bc;
    fn_1_FA40(a, b, &ab);
    fn_1_FA40(b, c, &bc);
    fn_1_F948(&ab, &bc, &plane->n);
    fn_1_F6AC(&plane->n, &plane->n);
    plane->d = -fn_1_FA10(&plane->n, a);
}

extern "C" double fn_1_F444(Plane64 *plane, HuVecF *p)
{
    return plane->d + fn_1_FA10(&plane->n, p);
}

// Intersection of the line a->b with a plane: d0/d1 are the signed distances of the end points
extern "C" void fn_1_F484(HuVecF *out, HuVecF *a, HuVecF *b, double d0, double d1)
{
    Vec64 ba;
    double diff = d1 - d0;
    if (diff != 0.0) {
        fn_1_FA40(b, a, &ba);
        fn_1_F764(&ba, &ba, -d0 / diff);
        fn_1_FA78(a, &ba, &ba);
        out->x = ba.x;
        out->y = ba.y;
        out->z = ba.z;
    } else {
        out->x = b->x;
        out->y = b->y;
        out->z = b->z;
    }
}

extern "C" int fn_1_F57C(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *p, Vec64 *normal)
{
    Vec64 va;
    Vec64 vb;
    Vec64 vc;
    Vec64 tmp;
    int result;
    u8 ok;
    fn_1_FA40(a, p, &va);
    fn_1_FA40(b, p, &vb);
    fn_1_FA40(c, p, &vc);
    result = 0;
    ok = 0;
    if (fn_1_F9E0(fn_1_F948(&va, &vb, &tmp), normal) >= 0.0) {
        if (fn_1_F9E0(fn_1_F948(&vb, &vc, &tmp), normal) >= 0.0) {
            ok = 1;
        }
    }
    if (ok) {
        if (fn_1_F9E0(fn_1_F948(&vc, &va, &tmp), normal) >= 0.0) {
            result = 1;
        }
    }
    return result;
}

extern "C" void fn_1_F6AC(Vec64 *in, Vec64 *out)
{
    double mag = fn_1_F790(in);
    ASSERT_FILE(mag != 0.0, "mtx64.h", 0x70);
    fn_1_F738(in, out, 1.0 / mag);
}

extern "C" Vec64 *fn_1_F738(Vec64 *in, Vec64 *out, double scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
    return out;
}

extern "C" Vec64 *fn_1_F764(Vec64 *in, Vec64 *out, double scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
    return out;
}

extern "C" double fn_1_F790(Vec64 *v)
{
    return sqrt(fn_1_F914(v));
}

extern "C" double fn_1_F914(Vec64 *v)
{
    return fn_1_F9B0(v, v);
}

extern "C" Vec64 *fn_1_F948(Vec64 *a, Vec64 *b, Vec64 *out)
{
    out->x = (a->y * b->z) - (a->z * b->y);
    out->y = (a->z * b->x) - (a->x * b->z);
    out->z = (a->x * b->y) - (a->y * b->x);
    return out;
}

extern "C" double fn_1_F9B0(Vec64 *a, Vec64 *b)
{
    return (a->z * b->z) + ((a->x * b->x) + (a->y * b->y));
}

extern "C" double fn_1_F9E0(Vec64 *a, Vec64 *b)
{
    return (a->z * b->z) + ((a->x * b->x) + (a->y * b->y));
}

extern "C" double fn_1_FA10(Vec64 *a, HuVecF *b)
{
    return (a->z * b->z) + ((a->x * b->x) + (a->y * b->y));
}

extern "C" Vec64 *fn_1_FA40(HuVecF *a, HuVecF *b, Vec64 *out)
{
    out->x = (double)a->x - (double)b->x;
    out->y = (double)a->y - (double)b->y;
    out->z = (double)a->z - (double)b->z;
    return out;
}

extern "C" Vec64 *fn_1_FA78(HuVecF *a, Vec64 *b, Vec64 *out)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    return out;
}
