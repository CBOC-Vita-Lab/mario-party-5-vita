#ifndef MGCPP_RANDOM_H
#define MGCPP_RANDOM_H

class CRandom {
public:
    static void setSeed(int seed);
    static int irandom();
    static float randomMantissa();
    static float frandom(float max);
    static float frandom(float min, float max);
};

#endif