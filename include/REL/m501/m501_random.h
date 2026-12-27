#ifndef M501_RANDOM_H
#define M501_RANDOM_H

// TODO(shared header): REL/mg_cpp/random.h only declares CRandom::frandom, but the module
// also uses setSeed/irandom/randomMantissa. Use this header instead of mg_cpp/random.h.
class CRandom {
public:
    static void setSeed(int seed);
    static int irandom();
    static float randomMantissa();
    static float frandom(float min, float max);
};

#endif
