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

// The global random generator of this module: the original compiled CRandom with the
// Mersenne twister methods inlined (only drandom stays a call into CMT19937).
class CMT19937Inl {
public:
    inline void setSeed(u32 seed)
    {
        m_state[0] = seed;
        for (m_stateOfs = 1; m_stateOfs < 624; m_stateOfs++) {
            m_state[m_stateOfs] = m_stateOfs + ((m_state[m_stateOfs - 1] ^ (m_state[m_stateOfs - 1] >> 30)) * 1812433253);
        }
    }
    inline u32 random()
    {
        static const u32 maskTbl[2] = { 0, 0x9908B0DF };
        u32 temp;
        u32 i;
        if (m_stateOfs >= 624) {
            for (i = 0; i < 227; i++) {
                temp = (m_state[i] & 0x80000000) | (m_state[i + 1] & 0x7FFFFFFF);
                m_state[i] = maskTbl[temp & 0x1] ^ ((temp >> 1) ^ m_state[i + 397]);
            }
            for (; i < 623; i++) {
                temp = (m_state[i] & 0x80000000) | (m_state[i + 1] & 0x7FFFFFFF);
                m_state[i] = maskTbl[temp & 0x1] ^ ((temp >> 1) ^ m_state[i - 227]);
            }
            temp = (m_state[623] & 0x80000000) | (m_state[0] & 0x7FFFFFFF);
            m_state[623] = (temp >> 1) ^ m_state[396] ^ maskTbl[temp & 0x1];
            m_stateOfs = 0;
        }
        temp = m_state[m_stateOfs++];
        temp ^= (temp >> 11);
        temp ^= ((temp << 7) & 0x9D2C5680);
        temp ^= (temp << 15) & 0xEFC60000;
        temp ^= temp >> 18;
        return temp;
    }
    inline int irandom()
    {
        return random() >> 1;
    }
    inline float randomMantissa()
    {
        u32 temp = random() >> 9;
        return temp * 1.1920929e-7f;
    }
    u32 m_state[624];
    u32 m_stateOfs;
};

class CMT19937Storage {
public:
    CMT19937Storage(u32 seed)
    {
        ((CMT19937Inl *)this)->setSeed(seed);
    }

private:
    u32 m_data[0x9C4 / 4];
};

class CRandom {
public:
    static void setSeed(int seed);
    static int irandom();
    static float randomMantissa();
    static float frandom(float scale);
    static float frandom(float min, float max);

private:
    static CMT19937Storage randInstance;
};

CMT19937Storage CRandom::randInstance(0x1571);

void CRandom::setSeed(int seed)
{
    ((CMT19937Inl *)&randInstance)->setSeed(seed);
}

int CRandom::irandom()
{
    return ((CMT19937Inl *)&randInstance)->irandom();
}

float CRandom::randomMantissa()
{
    return ((CMT19937Inl *)&randInstance)->randomMantissa();
}

float CRandom::frandom(float scale)
{
    return scale * ((CMT19937 *)&randInstance)->drandom();
}

float CRandom::frandom(float min, float max)
{
    return min + ((max - min) * ((CMT19937 *)&randInstance)->drandom());
}

#include "REL/mg_cpp/subthread.cpp"
#include "REL/mg_cpp/thread.cpp"
#include "REL/mg_cpp/timer.cpp"

MG_SPEC CMinigameCore *CSingleton<CMinigameCore>::ms_pointer MG_SPEC_INIT;
