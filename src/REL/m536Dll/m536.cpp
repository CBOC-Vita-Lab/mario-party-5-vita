#include "REL/mg_cpp/new.cpp"
#include "REL/mg_cpp/prolog.cpp"
#include "REL/mg_cpp/assert.cpp"
#include "REL/mg_cpp/camera.cpp"
// 19 Dec data sweep: handle.cpp (CHandleMan) is not in the original m536 (its asm has no handle.cpp/MAXCOUNT strings, no CHandleMan code)
#include "REL/mg_cpp/linknode.cpp"
#include "REL/mg_cpp/game_object.cpp"
#include "REL/mg_cpp/minigame_core.cpp"
#include "REL/mg_cpp/model.cpp"
#include "REL/mg_cpp/mt19937.cpp"
#include "REL/mg_cpp/om.cpp"

#include "REL/m536/random.h"

// CMT19937's own ctor seeds 5489; the original instance is seeded with 0x1571 in its static init.
class CMT19937Storage {
public:
    CMT19937Storage(u32 seed)
    {
        ((CMT19937 *)this)->setSeed(seed);
    }

private:
    u32 m_data[0x9C4 / 4];
};

static CMT19937Storage randInstance(0x1571);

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

float CRandom::frandom(float scale)
{
    return scale * ((CMT19937 *)&randInstance)->drandom();
}

float CRandom::frandom(float min, float max)
{
    return min + ((max - min) * ((CMT19937 *)&randInstance)->drandom());
}

#include "REL/mg_cpp/sphere.cpp"
#include "REL/mg_cpp/subthread.cpp"
#include "REL/mg_cpp/thread.cpp"
#include "REL/mg_cpp/timer.cpp"

MG_SPEC CMinigameCore *CSingleton<CMinigameCore>::ms_pointer MG_SPEC_INIT;
