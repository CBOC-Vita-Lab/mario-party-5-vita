/* port/include/port/pose_math.h against the C library in double.
 * cc -O2 -Iport/include port/tests/pose_math_test.c -lm; for the console's path: arm-linux-gnueabihf-gcc -mfpu=neon -static, run with qemu-arm */
#include "port/pose_math.h"
#include <stdio.h>
#include <stdlib.h>
#define RAD(x) ((x) * 3.14159265358979323846 / 180.0)
static float rnd(float a) { return ((float)rand() / (float)RAND_MAX * 2.0f - 1.0f) * a; }
int main(void)
{
    double worst = 0, worstM = 0;
    int n, i, j;
    for (n = 0; n < 2000000; n++) {
        float d[4], s[4], c[4];
        for (i = 0; i < 4; i++) d[i] = n < 4000 ? (float)((n + i) - 2000) * 0.5f : rnd(n & 1 ? 400.0f : 8000.0f);
        PoseSinCos4(d, s, c);
        for (i = 0; i < 4; i++) {
            double e = fabs(s[i] - sin(RAD((double)d[i]))), f = fabs(c[i] - cos(RAD((double)d[i])));
            if (e > worst) worst = e;
            if (f > worst) worst = f;
        }
    }
    for (n = 0; n < 200000; n++) {
        float p[3], r[3], k[3], m[3][4], a[3][4], o[3][4];
        double sx, cx, sy, cy, sz, cz, w[3][4];
        for (i = 0; i < 3; i++) { p[i] = rnd(100); r[i] = rnd(720); k[i] = rnd(2); for (j = 0; j < 4; j++) a[i][j] = rnd(2); }
        PoseTrs(m, p, r, k);
        sx = sin(RAD(r[0])); cx = cos(RAD(r[0])); sy = sin(RAD(r[1])); cy = cos(RAD(r[1])); sz = sin(RAD(r[2])); cz = cos(RAD(r[2]));
        w[0][0] = cz*cy*k[0]; w[1][0] = sz*cy*k[0]; w[2][0] = -sy*k[0];
        w[0][1] = (cz*sy*sx - sz*cx)*k[1]; w[1][1] = (sz*sy*sx + cz*cx)*k[1]; w[2][1] = cy*sx*k[1];
        w[0][2] = (cz*sy*cx + sz*sx)*k[2]; w[1][2] = (sz*sy*cx - cz*sx)*k[2]; w[2][2] = cy*cx*k[2];
        for (i = 0; i < 3; i++) w[i][3] = p[i];
        PoseConcat((const float (*)[4])a, (const float (*)[4])m, o);
        for (i = 0; i < 3; i++) for (j = 0; j < 4; j++) {
            double e = fabs(a[i][0]*w[0][j] + a[i][1]*w[1][j] + a[i][2]*w[2][j] + (j == 3 ? a[i][3] : 0) - o[i][j]) / (j == 3 ? 100 : 1);
            if (e > worstM) worstM = e;
        }
    }
    printf("largest error: sine %.3g, matrix %.3g\n", worst, worstM);
    return !(worst < 2.5e-7 && worstM < 5e-6);
}
