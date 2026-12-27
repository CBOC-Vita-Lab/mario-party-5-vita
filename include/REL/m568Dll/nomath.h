#ifndef M568DLL_NOMATH_H
#define M568DLL_NOMATH_H
// The original .rodata of m568Dll (except math.cpp, which inlines sqrt) has no sqrtf pool constants (0.5/3.0):
// block include/math.h's inline sqrt and declare the libm functions this module calls.
// Must be included before anything that pulls in math.h (dolphin.h, game/hu3d.h, ...).
#ifndef _MATH_H
#define _MATH_H
extern "C" {
double sin(double);
double cos(double);
double atan2(double, double);
}
#endif
#endif
