#include "REL/mg_cpp/mt19937.h"

// TODO(shared header): REL/mg_cpp/random.h lacks setSeed/irandom/randomMantissa and the
// randInstance member, and CMT19937 lacks a seeded constructor, so CRandom is declared here
// with a raw CMT19937-sized storage object that is seeded in its constructor.
class CMT19937Storage {
public:
    CMT19937Storage(u32 seed)
    {
        ((CMT19937 *)this)->setSeed(seed);
    }
    CMT19937 *get()
    {
        return (CMT19937 *)this;
    }

private:
    u32 m_data[0x9C4 / 4];
};

class CRandom {
public:
    static void setSeed(int seed);
    static int irandom();
    static float randomMantissa();
    static float frandom(float min, float max);
    static float frandom(float max);

private:
    static CMT19937Storage randInstance;
};

CMT19937Storage CRandom::randInstance(0x1571);

void CRandom::setSeed(int seed)
{
    ((CMT19937 *)&randInstance)->setSeed(seed);
}

int CRandom::irandom()
{
    return ((CMT19937 *)&randInstance)->random() >> 1;
}

float CRandom::randomMantissa()
{
    return ((CMT19937 *)&randInstance)->randomMantissa();
}

float CRandom::frandom(float max)
{
    return max * ((CMT19937 *)&randInstance)->drandom();
}

float CRandom::frandom(float min, float max)
{
    return min + ((max - min) * ((CMT19937 *)&randInstance)->drandom());
}
