#ifndef M579_RANDOM_H
#define M579_RANDOM_H

// Global Mersenne twister instance used by the m579 minigame code.
class CRandom {
public:
    static void setSeed(int seed);
    static int irandom();
    static float randomMantissa();
    static float frandom(float scale);
    static float frandom(float min, float max);
};

#endif
