#ifndef M501_MATH_H
#define M501_MATH_H

// The original units for this module (except m501.cpp) contain no weak sqrtf statics,
// so include/math.h (which defines sqrtf inline) is replaced by plain declarations.
#define _MATH_H
#define M_PI 3.141592653589793
extern int __float_nan[];
extern int __float_huge[];
extern int __double_huge[];
#define INFINITY (*(float*)__float_huge)
#define NAN      (*(float*)__float_nan)
#define HUGE_VAL (*(double*)__double_huge)

extern "C" {
double __frsqrte(double);
double atan(double x);
double copysign(double x, double y);
double cos(double x);
double floor(double x);
double frexp(double x, int *exp);
double ldexp(double x, int exp);
double modf(double x, double *intpart);
double sin(double x);
double tan(double x);
double acos(double x);
double asin(double x);
double atan2(double y, double x);
double fmod(double x, double y);
double log(double x);
double pow(double x, double y);
float tanf(float x);
}

// MSL style inline sqrtf (non-static constants), used by inlined stick/vector math
extern inline float sqrtf(float x)
{
    const double _half = .5;
    const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

#endif
