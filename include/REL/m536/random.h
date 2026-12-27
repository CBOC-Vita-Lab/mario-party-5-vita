#ifndef M536_RANDOM_H
#define M536_RANDOM_H

// Global Mersenne twister instance used by the m536 minigame code.
// TODO(shared header): REL/mg_cpp/random.h lacks setSeed/irandom/randomMantissa/frandom(scale).
class CRandom {
public:
    static void setSeed(int seed);
    static int irandom();
    static float randomMantissa();
    static float frandom(float scale);
    static float frandom(float min, float max);
};

#endif
