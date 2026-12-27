#include "REL/mg_cpp/new.cpp"
#include "REL/mg_cpp/prolog.cpp"
#include "REL/mg_cpp/assert.cpp"
#include "REL/mg_cpp/camera.cpp"
#include "REL/mg_cpp/handle.cpp"
#include "REL/mg_cpp/linknode.cpp"
// bss_10: singleton pointer of the unk.cpp game-object class (m532::CActorMan, unk.cpp)
#include "REL/mg_cpp/singleton.h"
namespace m532 { class CActorMan; }
MG_SPEC m532::CActorMan *CSingleton<m532::CActorMan>::ms_pointer MG_SPEC_INIT;

#include "REL/mg_cpp/game_object.cpp"
#include "REL/mg_cpp/minigame_core.cpp"
#include "REL/mg_cpp/model.cpp"
#include "REL/mg_cpp/mt19937.cpp"
#include "REL/mg_cpp/om.cpp"

#include "REL/m517Dll/random.h"

extern "C" double tan(double);
extern "C" double fabs(double);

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

static inline HuVecF *scaleVec(HuVecF *src, HuVecF *dst, float by)
{
    VECScale(src, dst, by);
    return dst;
}

static inline void subSelf(HuVecF *a, HuVecF *v)
{
    VECSubtract(a, v, v);
}

// Distance from `target` along `dir` needed to frame a region of height `h` with a 10 degree FOV.
// Writes the shadow camera position to `out`, returns the distance.
extern "C" float fn_1_6FDC(HuVecF *out, HuVecF *dir, HuVecF *target, float h)
{
    float dist = h / tan(0.0872664600610733);
    subSelf(target, scaleVec(dir, out, dist));
    return dist;
}

static const HuVecF upTbl[2] = { { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };

// Sets up the shadow camera for the cameras in `camBit`, looking along `dir` at `pos`.
// NONMATCHING: same logic (structdiff OK~); only register allocation of the inlined temporaries differs.
extern "C" void fn_1_7084(s16 camBit, HuVecF *dir, HuVecF *pos, float depth, float range)
{
    HuVecF shadowPos;
    HuVecF norm;
    float ny;
    double absY;
    double absY2;
    int upIdx;
    HuVecF *up;
    float d1, d2, d3;
    float nearZ;
    float farZ;
    float dist;
    int count;
    int i;

    depth *= 0.5f;
    range *= 0.5f;
    VECNormalize(dir, &norm);
    ny = norm.y;
    absY = fabs(ny);
    absY2 = absY;
    upIdx = (absY2 < 0.5) ? 0 : 1;
    up = (HuVecF *)&upTbl[upIdx];
    dist = depth / tan(0.0872664600610733);
    VECScale(&norm, &shadowPos, dist);
    VECSubtract(pos, &shadowPos, &shadowPos);
    d1 = dist;
    d2 = d1;
    d3 = d2;
    nearZ = d3 - range;
    farZ = d3 + range;
    count = 0;
    for (i = 0; i < 16; i++) {
        if (camBit & (1 << i)) {
            count++;
        }
    }
    if (count < 2) {
        Hu3DShadowCreate(10.0f, nearZ, farZ);
        Hu3DShadowPosSet(&shadowPos, up, pos);
        Hu3DShadowSizeSet(0x1E0);
        Hu3DShadowTPLvlSet(0.4f);
    } else {
        Hu3DShadowMultiCreate(10.0f, nearZ, farZ, camBit);
        Hu3DShadowMultiPosSet(&shadowPos, up, pos, camBit);
        Hu3DShadowMultiSizeSet(0x1E0, camBit);
        Hu3DShadowMultiTPLvlSet(0.4f, camBit);
    }
}

#include "REL/mg_cpp/subthread.cpp"
#include "REL/mg_cpp/thread.cpp"
#include "REL/mg_cpp/timer.cpp"

MG_SPEC CMinigameCore *CSingleton<CMinigameCore>::ms_pointer MG_SPEC_INIT;
