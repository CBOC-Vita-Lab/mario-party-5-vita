#ifndef M517_MISC_H
#define M517_MISC_H

#include "humath.h"
#include "game/hu3d.h"

// Double precision vector types and helpers (misc.cpp; the original header is called mtx64.h)
struct Vec64 {
    double x;
    double y;
    double z;
};

struct Plane64 {
    Vec64 n;  // 0x0
    double d; // 0x18
};

extern "C" {
void fn_1_EBD0(HuVecF *out, HuVecF *a, HuVecF *b, HuVecF *c, float scale, float k1, float k2, float k3);
void fn_1_ED24(Qtrn *q, HuVecF *a, HuVecF *b);
void fn_1_F080(HuVecF *out, Qtrn *q, int axis);
void fn_1_F310(HuVecF *out, HuVecF *n, HuVecF *v);
void fn_1_F3B0(Plane64 *plane, HuVecF *a, HuVecF *b, HuVecF *c);
double fn_1_F444(Plane64 *plane, HuVecF *p);
void fn_1_F484(HuVecF *out, HuVecF *a, HuVecF *b, double d0, double d1);
int fn_1_F57C(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *p, Vec64 *normal);
void fn_1_F6AC(Vec64 *in, Vec64 *out);
Vec64 *fn_1_F738(Vec64 *in, Vec64 *out, double scale);
Vec64 *fn_1_F764(Vec64 *in, Vec64 *out, double scale);
double fn_1_F790(Vec64 *v);
double fn_1_F914(Vec64 *v);
Vec64 *fn_1_F948(Vec64 *a, Vec64 *b, Vec64 *out);
double fn_1_F9B0(Vec64 *a, Vec64 *b);
double fn_1_F9E0(Vec64 *a, Vec64 *b);
double fn_1_FA10(Vec64 *a, HuVecF *b);
Vec64 *fn_1_FA40(HuVecF *a, HuVecF *b, Vec64 *out);
Vec64 *fn_1_FA78(HuVecF *a, Vec64 *b, Vec64 *out);
}

#endif
