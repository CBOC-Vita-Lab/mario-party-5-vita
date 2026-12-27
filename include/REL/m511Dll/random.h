#ifndef M511_RANDOM_H
#define M511_RANDOM_H

#include "REL/mg_cpp/mt19937.h"

// TODO(shared header): REL/mg_cpp/random.h lacks setSeed/irandom/randomMantissa/frandom(float)
// and the randInstance member, so CRandom is declared here.
class CRandom {
public:
    static void setSeed(int seed);
    static int irandom();
    static float randomMantissa();
    static float frandom(float max);
    static float frandom(float min, float max);

private:
    static CMT19937 randInstance;
};

#endif
