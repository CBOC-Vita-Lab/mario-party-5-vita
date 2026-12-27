// VARS OK: the 12 structdiff DIFFs (fn_1_69A8, 6A78, 6B34, 6DD8, 6ED8, 6FC4, 7098, 716C,
// 7224, 72DC, 73B0, 757C) are only DATA/CONST label names (CSingleton ms_pointer, bss
// offsets); instruction streams are identical. Code lives in shared REL/mg_cpp/*.cpp.
#include "REL/mg_cpp/new.cpp"
#include "REL/mg_cpp/prolog.cpp"
#include "REL/mg_cpp/assert.cpp"
#include "REL/mg_cpp/camera.cpp"
#include "REL/mg_cpp/linknode.cpp"
#include "REL/mg_cpp/game_object.cpp"
#include "REL/mg_cpp/minigame_core.cpp"
#include "REL/mg_cpp/model.cpp"
#include "REL/mg_cpp/mt19937.cpp"
#include "REL/mg_cpp/om.cpp"
#include "REL/m511Dll/random.h"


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

// CSingleton<CMinigameCore>::ms_pointer (lbl_1_bss_C) is defined in clock.cpp, the first unit of the module.
