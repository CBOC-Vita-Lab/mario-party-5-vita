#include "REL/m501/m501_math.h"
#include <dolphin/types.h>

static inline int AngleToFix(double deg)
{
    return (int)deg;
}

static inline int WrapAngle(int a, int b)
{
    return (((a - b) - 0x8000) & 0xFFFF) - 0x8000;
}

static inline float FixToAngle(int fix)
{
    return 0.0054931640625 * fix;
}

extern "C" {

float fn_1_884(float a, float b)
{
    int ia = AngleToFix(182.04444444444445 * a);
    int ib = AngleToFix(182.04444444444445 * b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

float fn_1_93C(float a, float b, float max)
{
    float diff = fn_1_884(a, b);
    float ret;
    if (diff < -max) {
        ret = -max;
    }
    else if (diff > max) {
        ret = max;
    }
    else {
        ret = diff;
    }
    return ret;
}

float fn_1_AA0(float a, float b, float c)
{
    float ret = b - 0.27240694444444447;
    float d = c - a;
    if (d > 0.0f) {
        ret = ret + 0.0002777777777777778 * (0.1 * d);
    }
    return ret;
}

}
