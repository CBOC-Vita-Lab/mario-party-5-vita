/* port/include/port/boxcull.h: a box called "outside" must have all its corners outside one plane, a box called "inside" none; and both
 * must be found often.  cc -O2 -Iport/include port/tests/boxcull_test.c -lm; NEON: as port/tests/envelope_test.sh does (clang, qemu-arm) */
#include "port/boxcull.h"
#include <stdio.h>
#include <stdlib.h>
static float rnd(float a) { return ((float)rand() / (float)RAND_MAX * 2.0f - 1.0f) * a; }
int main(void)
{
    unsigned count[3] = { 0, 0, 0 }, wrong = 0, loose = 0;
    int n, i, k;
    for (n = 0; n < 300000; n++) {
        float m[3][4] __attribute__((aligned(16))), box[18], tw, th = 0.1f + (float)rand() / RAND_MAX, nearZ = 10.0f, farZ = 5000.0f + rnd(3000);
        uint8_t out[3];
        BOXVIEW v;
        tw = th * 1.6f;
        for (i = 0; i < 3; i++) for (k = 0; k < 4; k++) m[i][k] = rnd(k == 3 ? (n & 1 ? 200.0f : 6000.0f) : 1.5f);
        for (i = 0; i < 18; i++) box[i] = i % 6 < 3 ? rnd(3000) : fabsf(rnd(n & 2 ? 100.0f : 1000.0f));
        BoxViewMake(&v, (const float (*)[4])m, tw, th, nearZ, farZ);
        BoxesOutOfView(&v, box, 3, out);
        for (i = 0; i < 3; i++) {
            const float *b = &box[i * 6];
            const int r = BoxInView(&v, b);
            double lo[6], hi[6];
            int allOut = 0, anyOut = 0;
            for (k = 0; k < 6; k++) { lo[k] = 1e30; hi[k] = -1e30; }
            for (k = 0; k < 8; k++) {
                const double x = b[0] + (k & 1 ? b[3] : -b[3]), y = b[1] + (k & 2 ? b[4] : -b[4]), z = b[2] + (k & 4 ? b[5] : -b[5]);
                const double vx = m[0][0]*x + (double)m[0][1]*y + (double)m[0][2]*z + m[0][3], vy = m[1][0]*x + (double)m[1][1]*y + (double)m[1][2]*z + m[1][3];
                const double d = -(m[2][0]*x + (double)m[2][1]*y + (double)m[2][2]*z + m[2][3]);
                const double p[6] = { tw*d - vx, tw*d + vx, th*d - vy, th*d + vy, d - nearZ, farZ - d };
                int j;
                for (j = 0; j < 6; j++) { if (p[j] < lo[j]) lo[j] = p[j]; if (p[j] > hi[j]) hi[j] = p[j]; }
            }
            for (k = 0; k < 6; k++) { allOut |= hi[k] < 0; anyOut |= lo[k] < -0.5; }
            count[r]++;
            if (out[i] != (r == 2)) wrong++;
            if (r == 2 && !allOut) wrong++;       /* a visible box would be left out */
            if (r == 0 && anyOut) wrong++;
            if (r != 2 && allOut) loose++;        /* allowed: only rounding room */
        }
    }
    printf("inside %u, cut %u, outside %u; wrong %u, outside but kept %u\n", count[0], count[1], count[2], wrong, loose);
    return wrong != 0 || count[0] < 1000 || count[2] < 1000 || loose > count[2] / 100;
}
