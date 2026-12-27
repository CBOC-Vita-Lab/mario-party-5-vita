#include "REL/m568Dll/nomath.h"
#include "REL/mg_cpp/new.cpp"
#include "REL/m517Dll/cpp/prolog.cpp"
#include "REL/m517Dll/cpp/assert.cpp"
#include "REL/mg_cpp/camera.cpp"
#include "REL/m517Dll/cpp/handle.cpp"
#include "REL/m517Dll/cpp/linknode.cpp"
#include "REL/m517Dll/cpp/game_object.cpp"
#include "REL/m517Dll/cpp/minigame_core.cpp"
#include "REL/m517Dll/cpp/model.cpp"
#include "REL/m517Dll/cpp/mt19937.cpp"
#include "REL/m517Dll/cpp/om.cpp"

#include "REL/m517Dll/random.h"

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

#include "REL/m517Dll/cpp/sphere.cpp"
#include "REL/m517Dll/cpp/subthread.cpp"
#include "REL/m517Dll/cpp/thread.cpp"
#include "REL/m517Dll/cpp/timer.cpp"

MG_SPEC CMinigameCore *CSingleton<CMinigameCore>::ms_pointer MG_SPEC_INIT;
