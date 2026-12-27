#include "REL/mg_cpp/new.cpp"
#include "REL/mg_cpp/prolog.cpp"
#include "REL/mg_cpp/assert.cpp"
#include "REL/mg_cpp/camera.cpp"
// 19 Dec data sweep: handle.cpp (CHandleMan) is not in the original m512 (its asm has no handle.cpp/MAXCOUNT strings, no CHandleMan code)
#include "REL/mg_cpp/linknode.cpp"
#include "REL/mg_cpp/game_object.cpp"
#include "REL/mg_cpp/minigame_core.cpp"
#include "REL/mg_cpp/model.cpp"
#include "REL/mg_cpp/mt19937.cpp"
#include "REL/mg_cpp/om.cpp"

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

CMT19937 CRandom::randInstance;

void CRandom::setSeed(int seed)
{
    randInstance.setSeed(seed);
}

int CRandom::irandom()
{
    return randInstance.random() >> 1;
}

float CRandom::randomMantissa()
{
    return randInstance.randomMantissa();
}

float CRandom::frandom(float max)
{
    return max * randInstance.drandom();
}

float CRandom::frandom(float min, float max)
{
    return min + ((max - min) * randInstance.drandom());
}

#include "REL/mg_cpp/sphere.cpp"
#include "REL/mg_cpp/subthread.cpp"
#include "REL/mg_cpp/thread.cpp"
#include "REL/mg_cpp/timer.cpp"

MG_SPEC CMinigameCore *CSingleton<CMinigameCore>::ms_pointer MG_SPEC_INIT;
