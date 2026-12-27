#ifndef M517_RANDOM_H
#define M517_RANDOM_H

// Global Mersenne twister instance used by the m517 minigame code.
class CRandom {
public:
    static void setSeed(int seed);
    static int irandom();
    static float randomMantissa();
    static float frandom(float scale);
    static float frandom(float min, float max);
};

#endif
