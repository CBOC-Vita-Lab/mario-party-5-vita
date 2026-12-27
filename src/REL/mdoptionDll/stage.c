#include "REL/mdoptionDll.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "game/gamework.h"
#include "game/audio.h"
#include "game/mgdata.h"
#include "game/pad.h"
#include "game/hsfex.h"
#include "game/wipe.h"
#include "humath.h"
#include "game/memory.h"
#include "game/frand.h"

// TODO(shared header): include/game/sprite.h (HuSprTexLoad is commented out there)
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

void MdOptionWaveEffectIndTexMtxSet(HuVecF trans, HuVecF scale);
void MdOptionWaveEffectColorSet(GXColor color);
void MdOptionWaveEffectSpeedSet(float speed);
void WaveEffectHook(s16 layerNo);
void WaveEffectDrawHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
void FontBGFilter(HU3DMODEL *modelP, Mtx *mtx);

static unsigned int SpriteAnimFile[MDSPR_ANIM_MAX] = {
    DATANUM(DATA_mdoption, 0x26),
    DATANUM(DATA_mdoption, 0x27),
    DATANUM(DATA_mdoption, 0x33),
    DATANUM(DATA_mdoption, 0x4B),
    DATANUM(DATA_mdoption, 0x28),
    DATANUM(DATA_mdoption, 0x4E),
    DATANUM(DATA_mdoption, 0x2C),
    DATANUM(DATA_mdoption, 0x2D),
    DATANUM(DATA_mdoption, 0x2E),
    DATANUM(DATA_mdoption, 0x2F),
    DATANUM(DATA_mdoption, 0x29),
    DATANUM(DATA_mdoption, 0x2A),
    DATANUM(DATA_mdoption, 0x2B),
    DATANUM(DATA_mdoption, 0x30),
    DATANUM(DATA_mdoption, 0x31),
    DATANUM(DATA_mdoption, 0x32),
    DATANUM(DATA_mdoption, 0x34),
    DATANUM(DATA_mdoption, 0x35),
    DATANUM(DATA_mdoption, 0x36),
    DATANUM(DATA_mdoption, 0x37),
    DATANUM(DATA_mdoption, 0x38),
    DATANUM(DATA_mdoption, 0x39),
    DATANUM(DATA_mdoption, 0x3A),
    DATANUM(DATA_mdoption, 0x3B),
    DATANUM(DATA_mdoption, 0x3C),
    DATANUM(DATA_mdoption, 0x3D),
    DATANUM(DATA_mdoption, 0x3E),
    DATANUM(DATA_mdoption, 0x3F),
    DATANUM(DATA_mdoption, 0x40),
    DATANUM(DATA_mdoption, 0x41),
    DATANUM(DATA_mdoption, 0x42),
    DATANUM(DATA_mdoption, 0x4A),
    DATANUM(DATA_mdoption, 0x43),
    DATANUM(DATA_mdoption, 0x44),
    DATANUM(DATA_mdoption, 0x45),
    DATANUM(DATA_mdoption, 0x46),
    DATANUM(DATA_mdoption, 0x48),
    DATANUM(DATA_mdoption, 0x47),
    DATANUM(DATA_mdoption, 0x49),
    DATANUM(DATA_mdoption, 0x4F)
};

static MDSPR_INFO SpriteInfo[MDSPR_MAX] = {
    { 0, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 1, 2, { 0, -126 }, { 1, 1 }, 1, 0 },
    { 2, 2, { 0, -128 }, { 1, 1 }, 1, 0 },
    { 4, 2, { -206, -108 }, { 1, 1 }, 1, 0 },
    { 4, 2, { 206, -108 }, { 1, 1 }, 1, 2 },
    { 16, 2, { -188, -132 }, { 1, 1 }, 1, 0 },
    { 16, 2, { 188, -132 }, { 1, 1 }, 1, 2 },
    { 17, 2, { -188, -132 }, { 1, 1 }, 1, 0 },
    { 17, 2, { 188, -132 }, { 1, 1 }, 1, 2 },
    { 3, 2, { 0, 0 }, { 72, 60 }, 0.5f, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 15, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 5, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 5, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 5, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 5, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 5, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 5, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 5, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 6, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 7, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 8, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 14, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 14, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 28, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 13, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 18, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 11, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 29, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 30, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 31, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 32, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 33, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 34, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 35, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 36, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 37, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 38, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 10, 2, { 0, 0 }, { 1, 1 }, 1, 0 },
    { 39, 2, { 0, 0 }, { 1, 1 }, 1, 0 }
};

static MDSPR_GRP_INFO SpriteGrpInfo[MDSPR_GRP_MAX] = {
    { 0, 8, 288.0f, 190.0f },
    { 9, 9, 288.0f, 240.0f },
    { 10, 49, 288.0f, 190.0f },
    { 50, 89, 288.0f, 190.0f },
    { 90, 118, 288.0f, 190.0f },
    { 119, 188, 288.0f, 190.0f },
    { 189, 245, 288.0f, 190.0f },
    { 246, 246, 288.0f, -60.0f }
};

void MdSpriteCreate(MDSPRITE_WORK *sprite)
{
    int i;
    for(i=0; i<MDSPR_ANIM_MAX; i++) {
        sprite->animP[i] = HuSprAnimRead(HuDataReadNum(SpriteAnimFile[i], HU_MEMNUM_OVL));
        HuSprAnimLock(sprite->animP[i]);
    }
    MdOptionSprGrpCreate(sprite, 0);
    MdOptionSprGrpCreate(sprite, 1);
    MdOptionSprGrpCreate(sprite, 7);
    HuSprDrawNoSet(sprite->grpId[1], 0, 0x3F);
    sprite->unk2A0 = 0.6f;
    HuSprExecLayerCameraSet(0x40, sysP->camera->camera[0].bit, 5);
    HuSprExecLayerCameraSet(0x3F, sysP->camera->camera[0].bit, 2);
}

void MdSpriteFadeDispSet(BOOL dispF)
{
    if(dispF == FALSE) {
        HuSprAttrSet(sysP->sprite->grpId[1], 0, 4);
    } else {
        HuSprAttrReset(sysP->sprite->grpId[1], 0, 4);
    }
}

void MdOptionModeSpriteKill(MDSPRITE_WORK *sprite)
{
    MDMESS *mess = sysP->mess;
    MDMODEL_WORK *model = sysP->model;
    int j;
    HUSPRGRPID grpId = sprite->grpId[0];
    int i;
    switch(sysP->optionMode) {
        case 0:
            break;
        
        case 1:
        case 2:
            MdOptionSprGrpKill(sprite, 2);
            break;
        
        case 3:
        case 4:
            MdOptionSprGrpKill(sprite, 3);
            break;
        
        case 7:
            MdOptionSprGrpKill(sprite, 4);
            break;
        
        case 5:
            MdOptionSprGrpKill(sprite, 5);
            break;
        
        case 6:
            MdOptionSprGrpKill(sprite, 6);
            break;
        
        case 8:
            break;
    }
    HuSprAttrSet(grpId, 0, 4);
    HuSprAttrSet(grpId, 1, 4);
    HuSprAttrSet(grpId, 2, 4);
    HuSprAttrSet(grpId, 3, 4);
    HuSprAttrSet(grpId, 4, 4);
    HuSprAttrSet(grpId, 5, 4);
    HuSprAttrSet(grpId, 6, 4);
    HuSprAttrSet(grpId, 7, 4);
    HuSprAttrSet(grpId, 8, 4);
    for(i=2; i<MDMESS_WIN_MAX; i++) {
        MdMessWinAttrSet(mess, i, 8);
        MdMessWinScaleSet(mess, i, 0, 0);
        MdMessWinHomeClear(mess, i);
    }
    for(i=0; i<4; i++) {
        for(j=0; j<7; j++) {
            Hu3DModelAttrSet(model->mdlId[0x1D+(i*7)+j], HU3D_ATTR_DISPOFF);
        }
    }
    for(i=0; i<2; i++) {
        for(j=0; j<0x23; j++) {
            Hu3DModelAttrSet(model->mdlId[0x39+(i*0x23)+j], HU3D_ATTR_DISPOFF);
        }
    }
    sysP->optionMode = 0;
}

void MdOptionSprGrpCreate(MDSPRITE_WORK *sprite, int grpNo)
{
    MDSPR_GRP_INFO *grpInfo;
    int grpNum;
    HUSPRGRPID grpId;
    MDSPR_INFO *info;
    int i;

    grpInfo = &SpriteGrpInfo[grpNo];
    grpNum = (grpInfo->end-grpInfo->start)+1;
    grpId = HuSprGrpCreate(grpNum);
    sprite->grpId[grpNo] = grpId;
    info = &SpriteInfo[grpInfo->start];
    switch(grpNo) {
        case 4:
            info[1].animNo = 7;
            info[2].animNo = 8;
            break;
        
        case 5:
            for(i=0; i<10; i++) {
                if(GwCommon.decaScore[i].charNo == -1) {
                    info[(i*7)+1].animNo = 0xC;
                } else {
                    info[(i*7)+1].animNo = 0x1C;
                }
            }
            break;
        
        case 6:
            info[1].animNo = GwCommon.decaScore[sysP->unkC].charNo+0x12;
            break;
    }
    for(i=0; i<grpNum; i++, info++) {
        sprite->sprId[i] = HuSprCreate(sprite->animP[info->animNo], 0, info->bank);
        HuSprGrpMemberSet(grpId, i, sprite->sprId[i]);
        HuSprPriSet(grpId, i, info->pri);
        HuSprAttrSet(grpId, i, 4);
        HuSprPosSet(grpId, i, info->pos.x, info->pos.y);
        HuSprZRotSet(grpId, i, 0);
        HuSprScaleSet(grpId, i, info->scale.x, info->scale.y);
        HuSprColorSet(grpId, i, 255, 255, 255);
        HuSprTPLvlSet(grpId, i, info->tpLvl);
    }
    HuSprGrpPosSet(grpId, grpInfo->posX, grpInfo->posY);
    HuSprGrpCenterSet(grpId, 0, 0);
    HuSprGrpZRotSet(grpId, 0);
    HuSprGrpScaleSet(grpId, 1, 1);
    HuSprGrpDrawNoSet(grpId, 0x40);
    HuSprGrpScissorSet(grpId, 0, 0, 640, 480);
}

void MdOptionSprGrpKill(MDSPRITE_WORK *sprite, int grpNo)
{
    HuSprGrpKill(sprite->grpId[grpNo]);
}

void MdOptionTitlePosSet(MDSPRITE_WORK *sprite, HuVec2f *pos)
{
    HUSPRGRPID grpId = sprite->grpId[7];
    HuVec2f *grpPos = MdSpriteGrpPosGet(sprite, 7);
    grpPos->x = pos->x;
    grpPos->y = pos->y;
    if(pos->y < -56) {
        HuSprAttrSet(grpId, 0, 4);
    } else {
        HuSprAttrReset(grpId, 0, 4);
    }
}

static HuVecF BoardRecordSprPosTbl[4] = {
    { 0, 0, 0 },
    { -16, 46, 0 },
    { 0, 46, 0 },
    { 16, 46, 0 },
};

void MdOptionBoardRecordUpdate(MDSPRITE_WORK *sprite, int boardNo)
{
    MDMESS *mess = sysP->mess;
    HUSPRGRPID grpId = sprite->grpId[0];
    HuVecF *grpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 0);
    HuVecF *grpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 0);
    HUSPRGRPID recGrpId;
    HuVecF *recGrpPos;
    HuVecF *recGrpScale;
    int i;
    int j;
    int winNum;
    if(sysP->optionMode != 1) {
        MdOptionModeSpriteKill(sprite);
        MdOptionSprGrpCreate(sprite, 2);
        HuSprAttrReset(grpId, 0, 4);
        HuSprAttrReset(grpId, 1, 4);
        HuSprAttrReset(grpId, 3, 4);
        HuSprAttrReset(grpId, 4, 4);
        MdMessWinAttrReset(mess, 2, 8);
        MdMessWinAttrReset(mess, 3, 8);
        MdMessWinAttrSet(mess, 2, 0x800);
        MdMessWinAttrSet(mess, 3, 0x800);
        sysP->optionMode = 1;
    }
    recGrpId = sprite->grpId[2];
    recGrpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 2);
    recGrpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 2);
    *recGrpPos = *grpPos;
    *recGrpScale = *grpScale;
    for(i=0; i<10; i++) {
        HuSprAttrReset(recGrpId, i, 4);
        HuSprPosSet(recGrpId, i, BoardRecordSprPosTbl[0].x+(float)(((i%5)*95)-190), BoardRecordSprPosTbl[0].y+(float)(((i/5)*110)-40));
        HuSprBankSet(recGrpId, i, i);
        winNum = GwCommon.charPlayNum[boardNo][i];
        if(winNum > 999) {
            winNum = 999;
        }
        for(j=0; j<3; j++) {
            HuSprAttrReset(recGrpId, 10+(i*3)+j, 4);
            HuSprPosSet(recGrpId, 10+(i*3)+j, (float)(((i%5)*95)-190)+BoardRecordSprPosTbl[j+1].x, (float)(((i/5)*110)-40)+BoardRecordSprPosTbl[j+1].y);
            if(j == 0) {
                HuSprBankSet(recGrpId, 10+(i*3)+j, winNum/100);
            } else if(j == 1) {
                HuSprBankSet(recGrpId, 10+(i*3)+j, (winNum%100)/10);
            } else if(j == 2) {
                HuSprBankSet(recGrpId, 10+(i*3)+j, winNum%10);
            }
        }
    }
    MdMessWinScaleSet(mess, 2, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 2, (-155*grpScale->x)+grpPos->x, (-147*grpScale->y)+grpPos->y);
    MdMessWinScaleSet(mess, 3, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 3, (-288*grpScale->x)+grpPos->x, (-112*grpScale->y)+grpPos->y);
    if(boardNo == 6 && GW_UNLOCKED(GwCommon.w07Unlock) == 0) {
        MdMessWinMesSet(mess, 2, 0x1F0051);
    } else {
        MdMessWinMesSet(mess, 2, boardNo+0x1F001D);
    }
    winNum = GwCommon.playNum[boardNo];
    if(winNum > 9999) {
        winNum = 9999;
    }
    MdOptionTextListUpdate(10, 0x1F003F, winNum);
    MdMessWinInsertMesSet(mess, 3, 0x1F0025, 0x1F003F);
}

void MdOptionBoardTotalRecordUpdate(MDSPRITE_WORK *sprite)
{
    MDMESS *mess = sysP->mess;
    HUSPRGRPID grpId = sprite->grpId[0];
    HuVecF *grpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 0);
    HuVecF *grpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 0);
    HUSPRGRPID recGrpId;
    HuVecF *recGrpPos;
    HuVecF *recGrpScale;
    int i;
    int j;
    int winNum;
    if(sysP->optionMode != 2) {
        MdOptionModeSpriteKill(sprite);
        MdOptionSprGrpCreate(sprite, 2);
        HuSprAttrReset(grpId, 0, 4);
        HuSprAttrReset(grpId, 1, 4);
        HuSprAttrReset(grpId, 3, 4);
        HuSprAttrReset(grpId, 4, 4);
        MdMessWinAttrReset(mess, 2, 8);
        MdMessWinAttrReset(mess, 3, 8);
        MdMessWinAttrSet(mess, 2, 0x800);
        MdMessWinAttrSet(mess, 3, 0x800);
        MdMessWinMesSet(mess, 2, 0x1F0024);
        winNum = 0;
        for(i=0; i<7; i++) {
            winNum += GwCommon.playNum[i];
        }
        if(winNum > 9999) {
            winNum = 9999;
        }
        MdOptionTextListUpdate(10, 0x1F003F, winNum);
        MdMessWinInsertMesSet(mess, 3, 0x1F0025, 0x1F003F);
        sysP->optionMode = 2;
    }
    recGrpId = sprite->grpId[2];
    recGrpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 2);
    recGrpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 2);
    *recGrpPos = *grpPos;
    *recGrpScale = *grpScale;
    for(i=0; i<10; i++) {
        HuSprAttrReset(recGrpId, i, 4);
        HuSprPosSet(recGrpId, i, BoardRecordSprPosTbl[0].x+(float)(((i%5)*95)-190), BoardRecordSprPosTbl[0].y+(float)(((i/5)*110)-40));
        HuSprBankSet(recGrpId, i, i);
        winNum = 0;
        for(j=0; j<7; j++) {
            winNum += GwCommon.charPlayNum[j][i];
        }
        if(winNum > 999) {
            winNum = 999;
        }
        for(j=0; j<3; j++) {
            HuSprAttrReset(recGrpId, 10+(i*3)+j, 4);
            HuSprPosSet(recGrpId, 10+(i*3)+j, (float)(((i%5)*95)-190)+BoardRecordSprPosTbl[j+1].x, (float)(((i/5)*110)-40)+BoardRecordSprPosTbl[j+1].y);
            if(j == 0) {
                HuSprBankSet(recGrpId, 10+(i*3)+j, winNum/100);
            } else if(j == 1) {
                HuSprBankSet(recGrpId, 10+(i*3)+j, (winNum%100)/10);
            } else if(j == 2) {
                HuSprBankSet(recGrpId, 10+(i*3)+j, winNum%10);
            }
        }
    }
    MdMessWinScaleSet(mess, 2, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 2, (-155*grpScale->x)+grpPos->x, (-147*grpScale->y)+grpPos->y);
    MdMessWinScaleSet(mess, 3, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 3, (-288*grpScale->x)+grpPos->x, (-112*grpScale->y)+grpPos->y);
}

int MdOptionStoryRankCalc(int charNo)
{
    int total;
    int i;
    total = 0;
    for(i=0; i<7; i++) {
        if(GwCommon.charStoryPlayNum[i][charNo] != 0) {
            total += GwCommon.charStoryRank[i][charNo]+1;
        }
    }
    if(total == 0) {
        total = 0;
    } else if(total <= 8) {
        total = 1;
    } else if(total <= 15) {
        total = 2;
    } else if(total <= 22) {
        total = 3;
    } else if(total <= 27) {
        total = 4;
    } else {
        total = 5;
    }
    return total;
}

static HuVecF StoryRecordSprPosTbl[9] = {
    { 0, 0, 0 },
    { -16, 43, 0 },
    { 0, 43, 0 },
    { 16, 43, 0 },
    { -18, -34, 0 },
    { 0, -34, 0 },
    { 18, -34, 0 },
    { -9, -49, 0 },
    { 9, -49, 0 },
};

void MdOptionStoryRecordUpdate(MDSPRITE_WORK *sprite)
{
    MDMODEL_WORK *model = sysP->model;
    MDCAMERA_WORK *camera = sysP->camera;
    MDMESS *mess = sysP->mess;
    HUSPRGRPID grpId = sprite->grpId[0];
    HuVecF *grpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 0);
    HuVecF *grpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 0);
    HUSPRGRPID recGrpId;
    HuVecF *recGrpPos;
    HuVecF *recGrpScale;
    int i;
    int j;
    int k;
    int winNum;
    float x;
    float y;
    int rank;
    int starNo;

    if(sysP->optionMode != 3) {
        MdOptionModeSpriteKill(sprite);
        MdOptionSprGrpCreate(sprite, 3);
        HuSprAttrReset(grpId, 0, 4);
        HuSprAttrReset(grpId, 1, 4);
        MdMessWinAttrReset(mess, 2, 8);
        MdMessWinAttrReset(mess, 3, 8);
        MdMessWinAttrSet(mess, 2, 0x800);
        MdMessWinAttrSet(mess, 3, 0x800);
        MdMessWinMesSet(mess, 2, 0x1F0028);
        i = winNum = 0;
        for(; i<7; i++) {
            winNum += GwCommon.storyPlayNum[i];
        }
        if(winNum > 9999) {
            winNum = 9999;
        }
        MdOptionTextListUpdate(10, 0x1F003F, winNum);
        MdMessWinInsertMesSet(mess, 3, 0x1F0025, 0x1F003F);
        sysP->optionMode = 3;
    }
    recGrpId = sprite->grpId[3];
    recGrpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 3);
    recGrpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 3);
    *recGrpPos = *grpPos;
    *recGrpScale = *grpScale;
    for(i=0; i<7; i++) {
        x = (float)(((i%4)*96)+((i/4)*48)-144);
        y = (float)(((i/4)*110)-18);
        HuSprAttrReset(recGrpId, (i*4)+1, 4);
        HuSprPosSet(recGrpId, (i*4)+1, x+StoryRecordSprPosTbl[0].x, y+StoryRecordSprPosTbl[0].y);
        HuSprBankSet(recGrpId, (i*4)+1, i);
        winNum = GwCommon.storyPlayNum[i];
        if(winNum > 999) {
            winNum = 999;
        }
        for(j=0; j<3; j++) {
            if(j == 0) {
                HuSprBankSet(recGrpId, 2+(i*4)+j, winNum/100);
            } else if(j == 1) {
                HuSprBankSet(recGrpId, 2+(i*4)+j, (winNum%100)/10);
            } else {
                HuSprBankSet(recGrpId, 2+(i*4)+j, winNum%10);
            }
            HuSprAttrReset(recGrpId, 2+(i*4)+j, 4);
            HuSprPosSet(recGrpId, 2+(i*4)+j, x+StoryRecordSprPosTbl[j+1].x, y+StoryRecordSprPosTbl[j+1].y);
        }
        rank = MdOptionStoryRankCalc(i);
        for(k=0; k<5; k++) {
            if(k < rank) {
                starNo = 0x39+(i*5)+k;
            } else {
                starNo = 0x5C+(i*5)+k;
            }
            Hu3DModelAttrReset(model->mdlId[starNo], HU3D_ATTR_DISPOFF);
            {
                HuVecF pos = { 0, 0, 2000.0f };
                HuVecF *posP;
                HuVecF pos3d;
                pos.x = grpPos->x+(grpScale->x*(x+StoryRecordSprPosTbl[k+4].x));
                pos.y = grpPos->y+(grpScale->y*(y+StoryRecordSprPosTbl[k+4].y));
                posP = &pos;
                pos3d = *posP;
                Hu3D2Dto3D(&pos3d, camera->camera[0].bit, &pos3d);
                Hu3DModelPosSetV(model->mdlId[starNo], &pos3d);
            }
            Hu3DModelScaleSet(model->mdlId[starNo], 0.28f*grpScale->x, 0.28f*grpScale->y, 0.28f*grpScale->y);
        }
    }
    MdMessWinScaleSet(mess, 2, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 2, (-155*grpScale->x)+grpPos->x, (-147*grpScale->y)+grpPos->y);
    MdMessWinScaleSet(mess, 3, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 3, (-288*grpScale->x)+grpPos->x, (-112*grpScale->y)+grpPos->y);
}

static HuVecF StoryTotalRecordSprPosTbl[11] = {
    { 0, 0, 0 },
    { -16, 52, 0 },
    { 0, 52, 0 },
    { 16, 52, 0 },
    { 288, 144, 0 },
    { 260, 140, 0 },
    { 288, 140, 0 },
    { 316, 140, 0 },
    { 274, 114, 0 },
    { 302, 114, 0 },
    { 0, -10, 0 },
};

void MdOptionStoryTotalRecordUpdate(MDSPRITE_WORK *sprite, int charNo)
{
    MDMODEL_WORK *model = sysP->model;
    MDCAMERA_WORK *camera = sysP->camera;
    MDMESS *mess = sysP->mess;
    HUSPRGRPID grpId = sprite->grpId[0];
    HUSPRGRPID recGrpId;
    int i;
    int j = 0;
    int winNum;
    int rank;
    int starNo;
    int hideF;
    float x;
    float y;

    if(sysP->optionMode != 4) {
        MdOptionModeSpriteKill(sprite);
        MdOptionSprGrpCreate(sprite, 3);
        MdMessWinScaleSet(mess, 2, 1, 1);
        MdMessWinAttrReset(mess, 2, 8);
        MdMessWinAttrSet(mess, 2, 0x800);
        MdMessWinMesSet(mess, 2, 0x1F0029);
        sysP->optionMode = 4;
        recGrpId = sprite->grpId[3];
        HuSprAttrReset(grpId, 0, 4);
        HuSprAttrReset(grpId, 1, 4);
        HuSprAttrReset(recGrpId, 0, 4);
        x = -204;
        y = 15;
        HuSprPosSet(recGrpId, 0, x+StoryTotalRecordSprPosTbl[10].x, y+StoryTotalRecordSprPosTbl[10].y);
        HuSprAttrReset(recGrpId, 0x1D, 4);
        HuSprPosSet(recGrpId, 0x1D, x+StoryTotalRecordSprPosTbl[0].x, y+StoryTotalRecordSprPosTbl[0].y);
        HuSprBankSet(recGrpId, 0x1D, charNo);
        winNum = GwCommon.storyPlayNum[charNo];
        if(winNum > 999) {
            winNum = 999;
        }
        rank = MdOptionStoryRankCalc(charNo);
        for(i=0; i<5; i++) {
            if(i < rank) {
                starNo = i+0x39;
            } else {
                starNo = i+0x5C;
            }
            Hu3DModelAttrReset(model->mdlId[starNo], HU3D_ATTR_DISPOFF);
            {
                HuVecF pos = { 0, 0, 2000.0f };
                HuVecF *posP;
                HuVecF pos3d;
                pos.x = x+StoryTotalRecordSprPosTbl[i+5].x;
                pos.y = y+StoryTotalRecordSprPosTbl[i+5].y;
                posP = &pos;
                pos3d = *posP;
                Hu3D2Dto3D(&pos3d, camera->camera[0].bit, &pos3d);
                Hu3DModelPosSetV(model->mdlId[starNo], &pos3d);
            }
            Hu3DModelScaleSet(model->mdlId[starNo], 0.4f, 0.4f, 0.4f);
        }
        for(i=0; i<3; i++) {
            if(i == 0) {
                HuSprBankSet(recGrpId, i+0x1E, winNum/100);
            } else if(i == 1) {
                HuSprBankSet(recGrpId, i+0x1E, (winNum%100)/10);
            } else {
                HuSprBankSet(recGrpId, i+0x1E, winNum%10);
            }
            HuSprAttrReset(recGrpId, i+0x1E, 4);
            HuSprPosSet(recGrpId, i+0x1E, x+StoryTotalRecordSprPosTbl[i+1].x, y+StoryTotalRecordSprPosTbl[i+1].y);
        }
        j = 0;
        for(i=0; i<7; i++) {
            if(GW_UNLOCKED(GwCommon.charStoryPlayNum[6][i] != 0)) {
                j = 1;
            }
        }
        for(i=0; i<7; i++) {
            if(i < 3) {
                x = (i*104)-80;
                y = -10;
            } else {
                x = ((i-3)*104)-128;
                y = 115;
            }
            HuSprAttrReset(recGrpId, i+0x21, 4);
            HuSprPosSet(recGrpId, i+0x21, x+StoryTotalRecordSprPosTbl[0].x, y+StoryTotalRecordSprPosTbl[0].y);
            hideF = 0;
            if(i == 6 && j == 0) {
                hideF = 1;
            }
            HuSprBankSet(recGrpId, i+0x21, hideF ? 7 : i);
            if(GwCommon.charStoryPlayNum[i][charNo] != 0) {
                starNo = (GwCommon.charStoryRank[i][charNo]*7)+0x1D;
                Hu3DModelAttrReset(model->mdlId[starNo+i], HU3D_ATTR_DISPOFF);
                {
                    HuVecF pos = { 0, 0, 1000.0f };
                    HuVecF *posP;
                    HuVecF pos3d;
                    pos.x = x+StoryTotalRecordSprPosTbl[4].x;
                    pos.y = y+StoryTotalRecordSprPosTbl[4].y;
                    posP = &pos;
                    pos3d = *posP;
                    Hu3D2Dto3D(&pos3d, camera->camera[1].bit, &pos3d);
                    Hu3DModelPosSetV(model->mdlId[starNo+i], &pos3d);
                    Hu3DModelScaleSet(model->mdlId[starNo+i], 0.75f, 0.75f, 0.75f);
                }
            }
        }
    }
}

int MdOptionDecaGetBestRecord(int no)
{
    int i;
    int best;
    for(i=0, best=0; i<=no; i++) {
        if(i > 0 && GwCommon.decaScore[i-1].finalScore > GwCommon.decaScore[i].finalScore) {
            best = i;
        }
    }
    return best;
}

static HuVecF DecaRecordSprPosTbl[7] = {
    { 0, 0, 0 },
    { -32, 44, 0 },
    { -16, 44, 0 },
    { 0, 44, 0 },
    { 16, 44, 0 },
    { 32, 44, 0 },
    { 0, -44, 0 },
};

void MdOptionDecaRecordUpdate(MDSPRITE_WORK *sprite)
{
    u32 digit;
    MDMESS *mess = sysP->mess;
    int best;
    HUSPRGRPID grpId = sprite->grpId[0];
    HuVecF *grpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 0);
    HuVecF *grpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 0);
    HUSPRGRPID recGrpId;
    HuVecF *recGrpPos;
    HuVecF *recGrpScale;
    GWDECASCORE *score;
    int i;
    int j;
    int k;
    float x;
    float y;
    if(sysP->optionMode != 5) {
        MdOptionModeSpriteKill(sprite);
        MdOptionSprGrpCreate(sprite, 5);
        HuSprAttrReset(grpId, 0, 4);
        HuSprAttrReset(grpId, 1, 4);
        MdMessWinAttrReset(mess, 2, 8);
        MdMessWinAttrSet(mess, 2, 0x800);
        MdMessWinMesSet(mess, 2, 0x1F002C);
        sysP->optionMode = 5;
    }
    recGrpId = sprite->grpId[5];
    recGrpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 5);
    recGrpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 5);
    *recGrpPos = *grpPos;
    *recGrpScale = *grpScale;
    for(i=0, best=0; i<10; i++) {
        score = &GwCommon.decaScore[i];
        x = (float)(((i%5)*96)-194);
        y = (float)(((i/5)*126)-42);
        HuSprAttrReset(recGrpId, (i*7)+1, 4);
        HuSprPosSet(recGrpId, (i*7)+1, x+DecaRecordSprPosTbl[0].x, y+DecaRecordSprPosTbl[0].y);
        if(score->charNo != -1) {
            HuSprBankSet(recGrpId, (i*7)+1, score->charNo);
        }
        best = MdOptionDecaGetBestRecord(i);
        HuSprAttrReset(recGrpId, i*7, 4);
        HuSprPosSet(recGrpId, i*7, x+DecaRecordSprPosTbl[6].x, y+DecaRecordSprPosTbl[6].y);
        HuSprBankSet(recGrpId, i*7, best);
        for(j=0; j<5; j++) {
            if(j == 0) {
                digit = score->finalScore/10000;
            } else if(j == 1) {
                digit = (score->finalScore%10000)/1000;
            } else if(j == 2) {
                digit = (score->finalScore%1000)/100;
            } else if(j == 3) {
                digit = (score->finalScore%100)/10;
            } else {
                digit = score->finalScore%10;
            }
            HuSprAttrReset(recGrpId, 2+(i*7)+j, 4);
            HuSprPosSet(recGrpId, 2+(i*7)+j, x+DecaRecordSprPosTbl[j+1].x, y+DecaRecordSprPosTbl[j+1].y);
            HuSprBankSet(recGrpId, 2+(i*7)+j, digit);
        }
    }
    MdMessWinScaleSet(mess, 2, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 2, (-155*grpScale->x)+grpPos->x, (-147*grpScale->y)+grpPos->y);
}

static HuVecF DecaTotalRecordSprPosTbl[12] = {
    { 0, 0, 0 },
    { -24, 54, 0 },
    { -8, 54, 0 },
    { 8, 54, 0 },
    { 24, 54, 0 },
    { 0, 0, 0 },
    { 60, 0, 0 },
    { 112, 0, 0 },
    { 132, 0, 0 },
    { 152, 0, 0 },
    { 172, 0, 0 },
    { 192, 0, 0 },
};

void MdOptionDecaTotalRecordUpdate(MDSPRITE_WORK *sprite, int no)
{
    MDMESS *mess = sysP->mess;
    HUSPRGRPID grpId = sprite->grpId[0];
    HuVecF *grpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 0);
    HuVecF *grpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 0);
    HUSPRGRPID recGrpId;
    GWDECASCORE *score;
    int best;
    int j;
    int k;
    u32 mgScore;
    int digit;
    float x;
    float y;

    if(sysP->optionMode != 6) {
        MdOptionModeSpriteKill(sprite);
        MdOptionSprGrpCreate(sprite, 6);
        HuSprAttrReset(grpId, 0, 4);
        HuSprAttrReset(grpId, 1, 4);
        MdMessWinScaleSet(mess, 2, 1, 1);
        MdMessWinAttrReset(mess, 2, 8);
        MdMessWinAttrSet(mess, 2, 0x800);
        MdMessWinMesSet(mess, 2, 0x1F002D);
        sysP->optionMode = 6;
        recGrpId = sprite->grpId[6];
        x = -94;
        y = -88;
        best = MdOptionDecaGetBestRecord(no);
        score = &GwCommon.decaScore[no];
        HuSprAttrReset(recGrpId, 0, 4);
        HuSprPosSet(recGrpId, 0, x+DecaTotalRecordSprPosTbl[5].x, y+DecaTotalRecordSprPosTbl[5].y);
        HuSprBankSet(recGrpId, 0, best);
        HuSprAttrReset(recGrpId, 1, 4);
        HuSprPosSet(recGrpId, 1, x+DecaTotalRecordSprPosTbl[6].x, y+DecaTotalRecordSprPosTbl[6].y);
        for(j=0; j<5; j++) {
            if(j == 0) {
                digit = score->finalScore/10000;
            } else if(j == 1) {
                digit = (score->finalScore%10000)/1000;
            } else if(j == 2) {
                digit = (score->finalScore%1000)/100;
            } else if(j == 3) {
                digit = (score->finalScore%100)/10;
            } else {
                digit = score->finalScore%10;
            }
            HuSprAttrReset(recGrpId, j+2, 4);
            HuSprPosSet(recGrpId, j+2, x+DecaTotalRecordSprPosTbl[j+7].x, y+DecaTotalRecordSprPosTbl[j+7].y);
            HuSprBankSet(recGrpId, j+2, digit);
        }
        for(j=0; j<10; j++) {
            x = (float)(((j%5)*96)-194);
            y = (float)(((j/5)*110)-26);
            HuSprAttrReset(recGrpId, (j*5)+7, 4);
            HuSprPosSet(recGrpId, (j*5)+7, x+DecaTotalRecordSprPosTbl[0].x, y+DecaTotalRecordSprPosTbl[0].y);
            HuSprScaleSet(recGrpId, (j*5)+7, 0.84f, 0.84f);
            mgScore = MgDecaScoreCalc(j, score->mgScore[j]);
            for(k=0; k<4; k++) {
                if(k == 0) {
                    digit = (mgScore%10000)/1000;
                } else if(k == 1) {
                    digit = (mgScore%1000)/100;
                } else if(k == 2) {
                    digit = (mgScore%100)/10;
                } else {
                    digit = mgScore%10;
                }
                HuSprAttrReset(recGrpId, 8+(j*5)+k, 4);
                HuSprPosSet(recGrpId, 8+(j*5)+k, x+DecaTotalRecordSprPosTbl[k+1].x, y+DecaTotalRecordSprPosTbl[k+1].y);
                HuSprBankSet(recGrpId, 8+(j*5)+k, digit);
            }
        }
    }
}

static HuVecF SdRecordSprPosTbl[5] = {
    { 0, 0, 0 },
    { -40, 66, 0 },
    { 0, 66, 0 },
    { 20, 66, 0 },
    { 40, 66, 0 },
};

void MdOptionSdRecordUpdate(MDSPRITE_WORK *sprite)
{
    MDMESS *mess = sysP->mess;
    HUSPRGRPID grpId = sprite->grpId[0];
    HuVecF *grpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 0);
    HuVecF *grpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 0);
    int num;
    HUSPRGRPID recGrpId;
    HuVecF *recGrpPos;
    HuVecF *recGrpScale;
    int i;
    int j;
    int k;
    int digit;
    float x;
    float y;
    if(sysP->optionMode != 7) {
        MdOptionModeSpriteKill(sprite);
        MdOptionSprGrpCreate(sprite, 4);
        HuSprAttrReset(grpId, 0, 4);
        HuSprAttrReset(grpId, 1, 4);
        MdMessWinAttrReset(mess, 2, 8);
        MdMessWinAttrSet(mess, 2, 0x800);
        MdMessWinAttrSet(mess, 3, 0x800);
        MdMessWinMesSet(mess, 2, 0x1F0030);
        MdMessWinAttrReset(mess, 3, 8);
        digit = GwCommon.sdVsPlayCnt;
        if(digit > 999) {
            digit = 999;
        }
        MdOptionTextListUpdate(11, 0x1F003F, digit);
        MdMessWinInsertMesSet(mess, 3, 0x1F0031, 0x1F003F);
        sysP->optionMode = 7;
    }
    recGrpId = sprite->grpId[4];
    recGrpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 4);
    recGrpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 4);
    *recGrpPos = *grpPos;
    *recGrpScale = *grpScale;
    for(i=0; i<2; i++) {
        x = -180;
        y = (i*50)+44;
        HuSprAttrReset(recGrpId, i+0x1B, 4);
        HuSprPosSet(recGrpId, i+0x1B, x, y);
        HuSprBankSet(recGrpId, i+0x1B, i);
    }
    for(i=0; i<3; i++) {
        x = (i*120)-80;
        y = -20;
        HuSprAttrReset(recGrpId, i, 4);
        HuSprPosSet(recGrpId, i, x+SdRecordSprPosTbl[0].x, y+SdRecordSprPosTbl[0].y);
        for(k=0; k<4; k++) {
            num = GwCommon.sdVsWinCnt[i][0];
            if(num > 999) {
                num = 999;
            }
            if(k == 0) {
                digit = 10;
            } else if(k == 1) {
                digit = num/100;
            } else if(k == 2) {
                digit = (num%100)/10;
            } else {
                digit = num%10;
            }
            HuSprBankSet(recGrpId, 3+(i*4)+k, digit);
            HuSprAttrReset(recGrpId, 3+(i*4)+k, 4);
            HuSprPosSet(recGrpId, 3+(i*4)+k, x+SdRecordSprPosTbl[k+1].x, y+SdRecordSprPosTbl[k+1].y);
            num = GwCommon.sdVsWinCnt[i][1];
            if(num > 999) {
                num = 999;
            }
            if(k == 0) {
                digit = 10;
            } else if(k == 1) {
                digit = num/100;
            } else if(k == 2) {
                digit = (num%100)/10;
            } else {
                digit = num%10;
            }
            HuSprBankSet(recGrpId, 0xF+(i*4)+k, digit);
            HuSprAttrReset(recGrpId, 0xF+(i*4)+k, 4);
            HuSprPosSet(recGrpId, 0xF+(i*4)+k, x+SdRecordSprPosTbl[k+1].x, 50+(y+SdRecordSprPosTbl[k+1].y));
        }
    }
    MdMessWinScaleSet(mess, 2, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 2, (-155*grpScale->x)+grpPos->x, (-147*grpScale->y)+grpPos->y);
    MdMessWinScaleSet(mess, 3, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 3, (-288*grpScale->x)+grpPos->x, (-112*grpScale->y)+grpPos->y);
}

typedef struct MdMgRecord_s {
    u32 nameMes; //0x00
    u32 recMes; //0x04
    s32 listType; //0x08
    s32 recNo; //0x0C
} MDMG_RECORD;

static MDMG_RECORD MgRecordTbl[13] = {
    { 0x430005, 0x430005, 2, 0 },
    { 0x430009, 0x430009, 1, 1 },
    { 0x43000A, 0x43000A, 7, 2 },
    { 0x43000B, 0x43000B, 7, 3 },
    { 0x43000C, 0x43000C, 7, 4 },
    { 0x43000D, 0x43000D, 13, 5 },
    { 0x43001C, 0x43001C, 1, 6 },
    { 0x430049, 0x430049, 4, 9 },
    { 0x43002E, 0x43002E, 2, 7 },
    { 0x430033, 0x430033, 5, 8 },
    { 0x430033, 0x1F0052, 5, 10 },
    { 0x430033, 0x1F0053, 5, 11 },
    { -1, -1, 0, 0 },
};

u32 lbl_1_data_25C0[24] = {
    0x00430000, 0x00430001, 0x00430002, 0x00430003, 0x0043003E, 0x0043003F, 0x00430040, 0x0043004B, 0x00430004, 0x00430005, 0x00430006, 0x00430007, 0x00430008, 0x00430009, 0x0043004E, 0x0043000A, 0x0043000B, 0x0043000C, 0x0043000D, 0x0043000E, 0x00430017, 0x0043000F, 0x00430041, 0xFFFFFFFF
};

u32 lbl_1_data_2620[13] = {
    0x00430010, 0x00430011, 0x00430012, 0x00430013, 0x00430015, 0x00430016, 0x00430018, 0x00430042, 0x00430043, 0x00430044, 0x00430045, 0x0043004C, 0xFFFFFFFF
};

u32 lbl_1_data_2654[13] = {
    0x00430019, 0x0043001A, 0x0043001B, 0x00430014, 0x0043001C, 0x0043001D, 0x0043001E, 0x00430049, 0x0043001F, 0x00430020, 0x00430021, 0x0043004A, 0xFFFFFFFF
};

u32 lbl_1_data_2688[7] = {
    0x00430022, 0x00430023, 0x00430024, 0x00430025, 0x00430026, 0x00430027, 0xFFFFFFFF
};

u32 lbl_1_data_26A4[16] = {
    0x00430028, 0x00430029, 0x0043002A, 0x0043002B, 0x0043002C, 0x0043002D, 0x0043002E, 0x0043002F, 0x00430030, 0x00430031, 0x00430032, 0x00430033, 0x00430034, 0x00430035, 0x00430036, 0xFFFFFFFF
};

u32 lbl_1_data_26E4[19] = {
    0x00430000, 0x00430001, 0x00430002, 0x0043003E, 0x0043003F, 0x00430040, 0x0043004B, 0x00430004, 0x00430005, 0x00430006, 0x00430007, 0x00430008, 0x00430009, 0x0043004E, 0x0043000C, 0x00430017, 0x0043000F, 0x00430041, 0xFFFFFFFF
};

u32 lbl_1_data_2730[10] = {
    0x00430010, 0x00430011, 0x00430013, 0x00430015, 0x00430016, 0x00430043, 0x00430044, 0x00430045, 0x0043004C, 0xFFFFFFFF
};

u32 lbl_1_data_2758[10] = {
    0x00430019, 0x0043001B, 0x00430014, 0x0043001C, 0x00430049, 0x0043001F, 0x00430020, 0x00430021, 0x0043004A, 0xFFFFFFFF
};

u32 lbl_1_data_2780[5] = {
    0x00430022, 0x00430025, 0x00430026, 0x00430027, 0xFFFFFFFF
};

u32 lbl_1_data_2794[11] = {
    0x00430028, 0x00430029, 0x0043002B, 0x0043002D, 0x0043002E, 0x0043002F, 0x00430031, 0x00430032, 0x00430034, 0x00430035, 0xFFFFFFFF
};

u32 lbl_1_data_27C0[11] = {
    0x00430001, 0x00430002, 0x0043003E, 0x0043003F, 0x00430040, 0x0043004B, 0x0043000A, 0x0043000B, 0x00430017, 0x0043000F, 0xFFFFFFFF
};

u32 lbl_1_data_27EC[7] = {
    0x00430010, 0x00430011, 0x00430012, 0x00430013, 0x00430043, 0x00430044, 0xFFFFFFFF
};

u32 lbl_1_data_2808[7] = {
    0x00430019, 0x0043001A, 0x00430014, 0x0043001E, 0x00430021, 0x0043004A, 0xFFFFFFFF
};

u32 lbl_1_data_2824[4] = {
    0x00430023, 0x00430024, 0x00430025, 0xFFFFFFFF
};

u32 lbl_1_data_2834[6] = {
    0x00430028, 0x0043002A, 0x00430030, 0x00430032, 0x00430034, 0xFFFFFFFF
};

u32 lbl_1_data_284C[11] = {
    0x00430000, 0x00430003, 0x00430004, 0x00430005, 0x00430006, 0x00430008, 0x00430009, 0x0043000E, 0x00430017, 0x0043000F, 0xFFFFFFFF
};

u32 lbl_1_data_2878[7] = {
    0x00430015, 0x00430016, 0x00430018, 0x00430042, 0x00430044, 0x0043004C, 0xFFFFFFFF
};

u32 lbl_1_data_2894[7] = {
    0x00430019, 0x0043001B, 0x0043001C, 0x0043001D, 0x0043001F, 0x0043004A, 0xFFFFFFFF
};

u32 lbl_1_data_28B0[4] = {
    0x00430022, 0x00430026, 0x00430027, 0xFFFFFFFF
};

u32 lbl_1_data_28C0[6] = {
    0x00430029, 0x0043002B, 0x0043002F, 0x00430033, 0x00430036, 0xFFFFFFFF
};

u32 lbl_1_data_28D8[11] = {
    0x00430000, 0x00430001, 0x00430007, 0x0043004E, 0x0043000C, 0x0043000D, 0x0043000E, 0x00430017, 0x0043000F, 0x00430041, 0xFFFFFFFF
};

u32 lbl_1_data_2904[7] = {
    0x00430011, 0x00430015, 0x00430016, 0x00430042, 0x00430044, 0x00430045, 0xFFFFFFFF
};

u32 lbl_1_data_2920[7] = {
    0x0043001A, 0x0043001C, 0x00430049, 0x00430020, 0x00430021, 0x0043004A, 0xFFFFFFFF
};

u32 lbl_1_data_293C[4] = {
    0x00430023, 0x00430024, 0x00430027, 0xFFFFFFFF
};

u32 lbl_1_data_294C[6] = {
    0x0043002C, 0x0043002D, 0x0043002E, 0x00430031, 0x00430035, 0xFFFFFFFF
};

static u32 *ListTbl[25] = {
    lbl_1_data_25C0, lbl_1_data_2620, lbl_1_data_2654, lbl_1_data_2688, lbl_1_data_26A4,
    lbl_1_data_26E4, lbl_1_data_2730, lbl_1_data_2758, lbl_1_data_2780, lbl_1_data_2794,
    lbl_1_data_27C0, lbl_1_data_27EC, lbl_1_data_2808, lbl_1_data_2824, lbl_1_data_2834,
    lbl_1_data_284C, lbl_1_data_2878, lbl_1_data_2894, lbl_1_data_28B0, lbl_1_data_28C0,
    lbl_1_data_28D8, lbl_1_data_2904, lbl_1_data_2920, lbl_1_data_293C, lbl_1_data_294C,
};

static s32 ListNumTbl[25] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

static s32 ListMgNumTbl[25] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

#define MD_MESS_TO_MGNO(mes) ((mes)-0x42FE0B)

void MdOptionMgListInit(void)
{
    int i;
    int j;
    int k;
    int mgNo;
    for(i=0; i<5; i++) {
        for(j=0; j<5; j++) {
            ListMgNumTbl[j+(i*5)] = 0;
            for(k=0; ListTbl[j+(i*5)][k] != -1; k++) {
                mgNo = MD_MESS_TO_MGNO(ListTbl[j+(i*5)][k]);
                if(GWMgUnlockGet(mgNo)) {
                    ListMgNumTbl[j+(i*5)]++;
                }
            }
            ListNumTbl[j+(i*5)] = k;
        }
    }
}

int MdOptionTextListNameGet(int i, int j, int k)
{
    int mgNo;

    if(k >= ListNumTbl[j+(i*5)]) {
        return 0x1F0043;
    }
    mgNo = MD_MESS_TO_MGNO(ListTbl[j+(i*5)][k]);
    if(GWMgUnlockGet(mgNo)) {
        return ListTbl[j+(i*5)][k];
    }
    return 0x1F004F;
}

void MdOptionTextListUpdate(u32 list, u32 mes, u32 value)
{
    char *str = HuWinMesPtrGet(mes);
    int i;
    int hour;
    int min;
    int centi;
    switch(list) {
        case 0:
            for(i=0; i<7; i++) {
                if(i < 6) {
                    str[i] = 0x20;
                } else {
                    str[i] = (value%10)+0x30;
                }
            }
            break;
        
        case 1:
            for(i=0; i<7; i++) {
                if(i < 5) {
                    str[i] = 0x20;
                } else if(i == 5) {
                    str[i] = ((value%100)/10)+0x30;
                } else {
                    str[i] = (value%10)+0x30;
                }
            }
            break;
        
        case 2:
            for(i=0; i<7; i++) {
                if(i < 4) {
                    str[i] = 0x20;
                } else if(i == 4) {
                    str[i] = ((value%1000)/100)+0x30;
                } else if(i == 5) {
                    str[i] = ((value%100)/10)+0x30;
                } else {
                    str[i] = (value%10)+0x30;
                }
            }
            break;
        
        case 3:
            for(i=0; i<7; i++) {
                if(i < 3) {
                    str[i] = 0x20;
                } else if(i == 3) {
                    str[i] = ((value%10000)/1000)+0x30;
                } else if(i == 4) {
                    str[i] = ((value%1000)/100)+0x30;
                } else if(i == 5) {
                    str[i] = ((value%100)/10)+0x30;
                } else {
                    str[i] = (value%10)+0x30;
                }
            }
            break;
        
        case 4:
            for(i=0; i<7; i++) {
                if(i < 2) {
                    str[i] = 0x20;
                } else if(i == 2) {
                    str[i] = ((value%100000)/10000)+0x30;
                } else if(i == 3) {
                    str[i] = ((value%10000)/1000)+0x30;
                } else if(i == 4) {
                    str[i] = ((value%1000)/100)+0x30;
                } else if(i == 5) {
                    str[i] = ((value%100)/10)+0x30;
                } else {
                    str[i] = (value%10)+0x30;
                }
            }
            break;
        
        case 5:
            for(i=0; i<7; i++) {
                if(i == 0) {
                    str[i] = 0x20;
                } else if(i == 1) {
                    str[i] = ((value%1000000)/100000)+0x30;
                } else if(i == 2) {
                    str[i] = ((value%100000)/10000)+0x30;
                } else if(i == 3) {
                    str[i] = ((value%10000)/1000)+0x30;
                } else if(i == 4) {
                    str[i] = ((value%1000)/100)+0x30;
                } else if(i == 5) {
                    str[i] = ((value%100)/10)+0x30;
                } else {
                    str[i] = (value%10)+0x30;
                }
            }
            break;
        
        case 6:
            for(i=0; i<7; i++) {
                if(i == 0) {
                    str[i] = ((value%10000000)/1000000)+0x30;
                } else if(i == 1) {
                    str[i] = ((value%1000000)/100000)+0x30;
                } else if(i == 2) {
                    str[i] = ((value%100000)/10000)+0x30;
                } else if(i == 3) {
                    str[i] = ((value%10000)/1000)+0x30;
                } else if(i == 4) {
                    str[i] = ((value%1000)/100)+0x30;
                } else if(i == 5) {
                    str[i] = ((value%100)/10)+0x30;
                } else {
                    str[i] = (value%10)+0x30;
                }
            }
            break;
        
        case 7:
            hour = value/3600;
            min = (value%3600)/60;
            centi = 1.6666666f*(float)((value%3600)%60);
            for(i=0; i<7; i++) {
                if(i == 0) {
                    str[i] = (hour%10)+0x30;
                } else if(i == 1) {
                    str[i] = 0x5C;
                } else if(i == 2) {
                    str[i] = ((min%100)/10)+0x30;
                } else if(i == 3) {
                    str[i] = (min%10)+0x30;
                } else if(i == 4) {
                    str[i] = 0x5B;
                } else if(i == 5) {
                    str[i] = ((centi%100)/10)+0x30;
                } else {
                    str[i] = (centi%10)+0x30;
                }
            }
            break;
        
        case 8:
            for(i=0; i<7; i++) {
                if(i < 2) {
                    str[i] = 0x20;
                } else if(i == 2) {
                    str[i] = ((value%10000)/1000)+0x30;
                } else if(i == 3) {
                    str[i] = ((value%1000)/100)+0x30;
                } else if(i == 4) {
                    str[i] = 0x85;
                } else if(i == 5) {
                    str[i] = ((value%100)/10)+0x30;
                } else {
                    str[i] = (value%10)+0x30;
                }
            }
            break;
        
        case 9:
            for(i=0; i<7; i++) {
                if(i == 0) {
                    str[i] = (value%10)+0x30;
                } else {
                    str[i] = 0;
                }
            }
            break;
        
        case 10:
            for(i=0; i<7; i++) {
                if(i == 0) {
                    str[i] = ((value%10000)/1000)+0x30;
                } else if(i == 1) {
                    str[i] = ((value%1000)/100)+0x30;
                } else if(i == 2) {
                    str[i] = ((value%100)/10)+0x30;
                } else if(i == 3) {
                    str[i] = (value%10)+0x30;
                } else {
                    str[i] = 0;
                }
            }
            break;
        
        case 11:
            for(i=0; i<7; i++) {
                if(i == 0) {
                    str[i] = ((value%1000)/100)+0x30;
                } else if(i == 1) {
                    str[i] = ((value%100)/10)+0x30;
                } else if(i == 2) {
                    str[i] = (value%10)+0x30;
                } else {
                    str[i] = 0;
                }
            }
            break;
        
        case 12:
            for(i=0; i<7; i++) {
                str[i] = 0x20;
            }
            break;
        
        case 13:
            for(i=0; i<7; i++) {
                if(i == 0) {
                    str[i] = 0x20;
                } else if(i == 1) {
                    str[i] = ((value%100000)/10000)+0x30;
                } else if(i == 2) {
                    str[i] = ((value%10000)/1000)+0x30;
                } else if(i == 3) {
                    str[i] = ((value%1000)/100)+0x30;
                } else if(i == 4) {
                    str[i] = 0x85;
                } else if(i == 5) {
                    str[i] = ((value%100)/10)+0x30;
                } else {
                    str[i] = (value%10)+0x30;
                }
            }
            break;
    }
}

void MdOptionMgCopyName(u32 mes, u8 *name)
{
    u8 *str = (u8 *)HuWinMesPtrGet(mes);
    int i;
    for(i=0; i<7; i++) {
        if(i == 0) {
            str[i] = name[0];
        } else if(i == 1) {
            str[i] = name[1];
        } else if(i == 2) {
            str[i] = name[2];
        } else if(i == 3) {
            str[i] = name[3];
        } else {
            str[i] = 0;
        }
    }
}

void MdOptionMgListUpdate(MDSPRITE_WORK *sprite)
{
    MDMESS *mess = sysP->mess;
    HUSPRGRPID grpId = sprite->grpId[0];
    HuVecF *grpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 0);
    HuVecF *grpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 0);
    int i;
    u32 mesNo;
    float x;
    float y;
    int mgNo;
    if(sysP->optionMode != 8) {
        MdOptionModeSpriteKill(sprite);
        sysP->optionMode = 8;
    }
    HuSprAttrReset(grpId, 0, 4);
    HuSprAttrReset(grpId, 1, 4);
    MdMessWinScaleSet(mess, 2, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 2, (-155*grpScale->x)+grpPos->x, (-147*grpScale->y)+grpPos->y);
    for(i=0; i<2; i++) {
        x = 0;
        y = (i*0xDC)-0x5A;
        HuSprAttrReset(grpId, i+5, 4);
        HuSprBankSet(grpId, i+5, i);
        HuSprPosSet(grpId, i+5, x, y);
        HuSprAttrReset(grpId, i+7, 4);
        HuSprTPLvlSet(grpId, i+7, 0);
        HuSprAttrSet(grpId, i+7, 0x80);
        HuSprBankSet(grpId, i+7, i);
        HuSprPosSet(grpId, i+7, x, y);
    }
    MdMessWinAttrReset(mess, 2, 8);
    MdMessWinAttrReset(mess, 3, 8);
    if(sysP->unk4 == 0) {
        HuSprAttrReset(grpId, 3, 4);
        HuSprAttrReset(grpId, 4, 4);
        MdOptionMgListInit();
        MdOptionListCursorPosSet(0, 0, 0);
        MdMessWinAttrSet(mess, 2, 0x800);
        MdMessWinMesSet(mess, 2, 0x1F0039);
        MdOptionTextListUpdate(12, 0x1F0043, 0);
        for(i=0; i<7; i++) {
            MdMessWinClose(mess, i+4);
            mesNo = MdOptionTextListNameGet(0, 0, i);
            MdMessHelpWinCreate(mess, i+4, mesNo, 150, 116, 260, 32, 0, 0);
            MdMessWinAttrSet(mess, i+4, 0xC00);
            MdMessWinMesSet(mess, i+4, mesNo);
            MdMessWinSpeedSet(mess, i+4, 0);
            MdMessWinScaleSet(mess, i+4, grpScale->x, grpScale->y);
            MdMessWinPosSet(mess, i+4, (-138*grpScale->x)+grpPos->x, grpPos->y+((-80.0f+(26.0f*i))*grpScale->y));
        }
        {
            u32 insertMes[8] = { 0x1F003F, 0x1F0040, 0x1F0041, 0x1F0042, -1, -1, -1, -1 };
            MdOptionTextListUpdate(9, insertMes[0], ListMgNumTbl[0]/10);
            MdOptionTextListUpdate(9, insertMes[1], ListMgNumTbl[0]%10);
            MdOptionTextListUpdate(9, insertMes[2], ListNumTbl[0]/10);
            MdOptionTextListUpdate(9, insertMes[3], ListNumTbl[0]%10);
            MdMessWinClose(mess, 0xB);
            MdMessHelpWinCreate(mess, 0xB, 0x20000B, 402, 300, 0x73, 0x1C, 0, 0);
            MdMessWinInsertMultiMesSet(mess, 0xB, 0x1F004D, insertMes);
            MdMessWinSpeedSet(mess, 0xB, 0);
            MdMessWinScaleSet(mess, 0xB, grpScale->x, grpScale->y);
            MdMessWinPosSet(mess, 0xB, (114*grpScale->x)+grpPos->x, (108*grpScale->y)+grpPos->y);
        }
        return;
    }
    if(sysP->unk4 == 2 && sysP->unk8 == 1) {
        fn_1_1A7C0();
        return;
    }
    if(sysP->unk4 == 3 && sysP->unk8 == 0) {
        u32 insertMes[8] = { 0x1F003F, 0x1F0040, 0x1F0041, 0x1F0042, 0x1F0043, 0x1F0044, 0x1F0045, -1 };
        MdOptionRecordCursorPosSet(0);
        HuSprAttrSet(grpId, 3, 4);
        HuSprAttrSet(grpId, 4, 4);
        MdMessWinAttrSet(mess, 2, 0x800);
        MdMessWinMesSet(mess, 2, 0x1F001C);
        for(i=0; i<7; i++) {
            MdMessWinClose(mess, i+0xB);
            mgNo = MD_MESS_TO_MGNO(MgRecordTbl[i].nameMes);
            if(GWMgUnlockGet(mgNo)) {
                MdOptionTextListUpdate(MgRecordTbl[i].listType, insertMes[i], GwCommon.mgRecord[MgRecordTbl[i].recNo]);
            } else {
                insertMes[i] = 0x1F0051;
            }
            MdMessHelpWinCreate(mess, i+0xB, 0x1F003E, 350, 116, 0x96, 0x20, 0, 0);
            MdMessWinAttrSet(mess, i+0xB, 0x1000);
            MdMessWinMesSet(mess, i+0xB, insertMes[i]);
            MdMessWinScaleSet(mess, i+0xB, grpScale->x, grpScale->y);
            MdMessWinPosSet(mess, i+0xB, (62*grpScale->x)+grpPos->x, grpPos->y+((-80.0f+(26.0f*i))*grpScale->y));
            MdMessWinSpeedSet(mess, i+0xB, 0);
        }
        MdMessWinClose(mess, 4);
        MdMessHelpWinCreate(mess, 4, 0x1F003E, 60, 116, 0x104, 0xB4, 0, 0);
        for(i=0; i<7; i++) {
            mgNo = MD_MESS_TO_MGNO(MgRecordTbl[i].nameMes);
            if(GWMgUnlockGet(mgNo)) {
                insertMes[i] = MgRecordTbl[i].recMes;
            } else {
                insertMes[i] = 0x1F004F;
            }
        }
        MdMessWinInsertMultiMesSet(mess, 4, 0x1F003E, insertMes);
        MdMessWinScaleSet(mess, 4, grpScale->x, grpScale->y);
        MdMessWinPosSet(mess, 4, (-228*grpScale->x)+grpPos->x, (-80*grpScale->y)+grpPos->y);
        MdMessWinSpeedSet(mess, 4, 0);
    }
}

void MdOptionMgListWinUpdate(MDSPRITE_WORK *sprite, int i, int j, int ofs)
{
    HUSPRGRPID grpId = sprite->grpId[0];
    MDMESS *mess = sysP->mess;
    HuVecF *grpPos = (HuVecF *)MdSpriteGrpPosGet(sysP->sprite, 0);
    HuVecF *grpScale = (HuVecF *)MdSpriteGrpScaleGet(sysP->sprite, 0);
    int k;
    u32 mesNo;
    int mgNo;
    MdMessWinScaleSet(mess, 2, grpScale->x, grpScale->y);
    MdMessWinPosSet(mess, 2, (-155*grpScale->x)+grpPos->x, (-147*grpScale->y)+grpPos->y);
    if(sysP->unk4 == 0) {
        MdOptionTextListUpdate(12, 0x1F0043, 0);
        MdMessWinAttrSet(mess, 2, 0x800);
        MdMessWinMesSet(mess, 2, j+0x1F0039);
        for(k=0; k<7; k++) {
            mesNo = MdOptionTextListNameGet(i, j, ofs+k);
            MdMessWinMesSet(mess, k+4, mesNo);
            MdMessWinAttrSet(mess, k+4, 0x800);
            MdMessWinScaleSet(mess, k+4, grpScale->x, grpScale->y);
            MdMessWinPosSet(mess, k+4, (-138*grpScale->x)+grpPos->x, grpPos->y+((-80.0f+(26.0f*k))*grpScale->y));
        }
        {
        u32 insertMes[8] = { 0x1F003F, 0x1F0040, 0x1F0041, 0x1F0042, -1, -1, -1, -1 };
        MdOptionTextListUpdate(9, insertMes[0], ListMgNumTbl[j+(i*5)]/10);
        MdOptionTextListUpdate(9, insertMes[1], ListMgNumTbl[j+(i*5)]%10);
        MdOptionTextListUpdate(9, insertMes[2], ListNumTbl[j+(i*5)]/10);
        MdOptionTextListUpdate(9, insertMes[3], ListNumTbl[j+(i*5)]%10);
        MdMessWinInsertMultiMesSet(mess, 0xB, 0x1F004D, insertMes);
        MdMessWinScaleSet(mess, 0xB, grpScale->x, grpScale->y);
        MdMessWinPosSet(mess, 0xB, (114*grpScale->x)+grpPos->x, (108*grpScale->y)+grpPos->y);
        }
        return;
    }
    if(sysP->unk4 == 2 && sysP->unk8 == 1) {
        fn_1_1AD88();
        return;
    }
    if(sysP->unk4 == 3 && sysP->unk8 == 0) {
        u32 insertMes[8] = { 0x1F003F, 0x1F0040, 0x1F0041, 0x1F0042, 0x1F0043, 0x1F0044, 0x1F0045, -1 };
        for(k=0; k<7; k++) {
            mgNo = MD_MESS_TO_MGNO(MgRecordTbl[k+i].nameMes);
            if(GWMgUnlockGet(mgNo)) {
                MdOptionTextListUpdate(MgRecordTbl[k+i].listType, insertMes[k], GwCommon.mgRecord[MgRecordTbl[k+i].recNo]);
            } else {
                insertMes[k] = 0x1F0051;
            }
            MdMessWinMesSet(mess, k+0xB, insertMes[k]);
            MdMessWinScaleSet(mess, k+0xB, grpScale->x, grpScale->y);
            MdMessWinPosSet(mess, k+0xB, (62*grpScale->x)+grpPos->x, grpPos->y+((-80.0f+(26.0f*k))*grpScale->y));
        }
        for(k=0; k<7; k++) {
            mgNo = MD_MESS_TO_MGNO(MgRecordTbl[k+i].nameMes);
            if(GWMgUnlockGet(mgNo)) {
                insertMes[k] = MgRecordTbl[k+i].recMes;
            } else {
                insertMes[k] = 0x1F004F;
            }
        }
        MdMessWinInsertMultiMesSet(mess, 4, 0x1F003E, insertMes);
        MdMessWinScaleSet(mess, 4, grpScale->x, grpScale->y);
        MdMessWinPosSet(mess, 4, (-228*grpScale->x)+grpPos->x, (-80*grpScale->y)+grpPos->y);
    }
}

#ifndef TARGET_PC
void MdSpriteGrpDispSet(MDSPRITE_WORK *sprite, int grpNo, int dispF)
#else
void MdSpriteGrpDispSet(MDSPRITE_WORK *sprite, int grpNo, BOOL dispF) // TARGET_PC: matches the header (BOOL is bool here)
#endif
{
    MDSPR_GRP_INFO *grpInfo = &SpriteGrpInfo[grpNo];
    HUSPRGRPID grpId = sprite->grpId[grpNo];
    int grpNum = (grpInfo->end-grpInfo->start)+1;
    int i;
    for(i=0; i<grpNum; i++) {
        if(dispF == 0) {
            HuSprAttrSet(grpId, i, 4);
        } else if(dispF == 1) {
            HuSprAttrReset(grpId, i, 4);
        }
    }
}

HuVec2f *MdSpriteGrpPosGet(MDSPRITE_WORK *sprite, int grpNo)
{
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    return &grp->pos;
}

HuVec2f *MdSpriteGrpScaleGet(MDSPRITE_WORK *sprite, int grpNo)
{
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    return &grp->scale;
}

HuVec2f *MdSpritePosGet(MDSPRITE_WORK *sprite, int grpNo, int sprNo)
{
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    HUSPRITE *spr = &HuSprData[grp->sprId[sprNo]];
    return &spr->pos;
}

HuVec2f *MdSpriteScaleGet(MDSPRITE_WORK *sprite, int grpNo, int sprNo)
{
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    HUSPRITE *spr = &HuSprData[grp->sprId[sprNo]];
    return &spr->scale;
}

float *MdSpriteAlphaGet(MDSPRITE_WORK *sprite, int grpNo, int sprNo)
{
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    HUSPRITE *spr = &HuSprData[grp->sprId[sprNo]];
    return &spr->a;
}

static u32 StarMotTbl[2] = {
    DATANUM(DATA_mdoption, 0x24),
    DATANUM(DATA_mdoption, 0x25)
};

#ifdef TARGET_PC
void mp5_gcart_orb_gear(int on);
#endif

void MdModelCreate(MDMODEL_WORK *model, MDCAMERA_WORK *camera)
{
    float scale = sysP->unk3E0;
    int i;
    int j;
    int idx;
    HU3DMODEL *modelP;
    HuVecF pos;
    model->unkB74 = 1;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        model->unkB78[i] = -1;
    }
    model->mdlId[0] = Hu3DModelCreateData(0x920000);
    Hu3DModelAttrReset(model->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[0], 7);
    Hu3DModelCameraSet(model->mdlId[0], camera->camera[1].bit);
    Hu3DModelPosSet(model->mdlId[0], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[0], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[0], 0, 0, 0);
    Hu3DModelAttrSet(model->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(model->mdlId[0], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[0], 1);
    model->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x920001, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrReset(model->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(model->mdlId[1], HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(model->mdlId[1], 0);
    Hu3DModelCameraSet(model->mdlId[1], camera->camera[0].bit);
    Hu3DModelPosSet(model->mdlId[1], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[1], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[1], scale, scale, scale);
    model->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x920002, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrReset(model->mdlId[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(model->mdlId[2], HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(model->mdlId[2], 0);
    Hu3DModelCameraSet(model->mdlId[2], camera->camera[0].bit);
    Hu3DModelPosSet(model->mdlId[2], 0, 50, 0);
    Hu3DModelRotSet(model->mdlId[2], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[2], 0, 0, 0);
    {
    u32 modelIds[26] = {
        0x920003, 0x920004, 0x920005, 0x920006, 0x920018, 0x920007, 0x920008, 0x920009,
        0x92000A, 0x92000B, 0x92000C, 0x92000D, 0x92000E, 0x920011, 0x92000E, 0x92000F,
        0x920010, 0x920013, 0x920012, 0x920016, 0x920017, 0x920014, 0x920015, 0x92000E,
        0x92000F, 0x920010
    };
#ifdef TARGET_PC
    float zTbl[5] = { -260, -380, -500, -635, 0 }; /* a fifth is asked for, for a model that is not on the wheel */
#else
    float zTbl[4] = { -260, -380, -500, -635 };
#endif
    for(i=0; i<=0x19; i++) {
#ifdef TARGET_PC
        // Vita port: wheel item 1 (the old Rumble slot) is Settings; its orb gets a generated gear instead of the controller mesh
        mp5_gcart_orb_gear(i == 1);
#endif
        model->mdlId[i+3] = Hu3DModelCreate(HuDataSelHeapReadNum(modelIds[i], HU_MEMNUM_OVL, HEAP_MODEL));
#ifdef TARGET_PC
        mp5_gcart_orb_gear(0);
#endif
        Hu3DModelAttrReset(model->mdlId[i+3], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(model->mdlId[i+3], HU3D_MOTATTR_LOOP|HU3D_MOTATTR_SHAPE_LOOP);
        Hu3DModelAttrReset(model->mdlId[i+3], HU3D_MOTATTR_PAUSE|HU3D_MOTATTR_SHAPE_PAUSE);
        Hu3DModelLayerSet(model->mdlId[i+3], 3);
        Hu3DModelCameraSet(model->mdlId[i+3], camera->camera[0].bit);
        Hu3DModelRotSet(model->mdlId[i+3], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[i+3], 0, 0, 0);
        if(i >= 5) {
            Hu3DModelAttrSet(model->mdlId[i+3], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelPosSet(model->mdlId[i+3], 0, 0, zTbl[i]);
        }
    }
    }
    for(i=0; i<2; i++) {
        u32 dataTbl[2] = { 0x920019, 0x92001A };
        for(j=0; j<0x23; j++) {
            idx = j+(i*0x23)+0x39;
            if(j == 0) {
                model->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(dataTbl[i], HU_MEMNUM_OVL, HEAP_MODEL));
            } else {
                model->mdlId[idx] = Hu3DModelLink(model->mdlId[idx-j]);
            }
            Hu3DModelAttrSet(model->mdlId[idx], HU3D_ATTR_DISPOFF);
            Hu3DModelLayerSet(model->mdlId[idx], 7);
            Hu3DModelCameraSet(model->mdlId[idx], camera->camera[0].bit);
            Hu3DModelPosSet(model->mdlId[idx], 0, 0, 0);
            Hu3DModelRotSet(model->mdlId[idx], 0, 0, 0);
            Hu3DModelScaleSet(model->mdlId[idx], 1, 1, 1);
            Hu3DModelAttrSet(model->mdlId[idx], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(model->mdlId[idx], HU3D_MOTATTR_PAUSE);
            Hu3DMotionSpeedSet(model->mdlId[idx], 1);
        }
    }
    for(i=0; i<4; i++) {
        u32 dataTbl[4] = { 0x92001E, 0x92001D, 0x92001C, 0x92001B };
        for(j=0; j<7; j++) {
            if(j == 0) {
                model->mdlId[0x1D+(i*7)+j] = Hu3DModelCreate(HuDataSelHeapReadNum(dataTbl[i], HU_MEMNUM_OVL, HEAP_MODEL));
            } else {
                model->mdlId[0x1D+(i*7)+j] = Hu3DModelLink(model->mdlId[(i*7)+0x1D]);
            }
            Hu3DModelAttrSet(model->mdlId[0x1D+(i*7)+j], HU3D_ATTR_DISPOFF);
            Hu3DModelLayerSet(model->mdlId[0x1D+(i*7)+j], 7);
            Hu3DModelCameraSet(model->mdlId[0x1D+(i*7)+j], camera->camera[1].bit);
            Hu3DModelPosSet(model->mdlId[0x1D+(i*7)+j], 0, 0, 0);
            Hu3DModelRotSet(model->mdlId[0x1D+(i*7)+j], 0, 0, 0);
            Hu3DModelScaleSet(model->mdlId[0x1D+(i*7)+j], 1, 1, 1);
            Hu3DModelAttrSet(model->mdlId[0x1D+(i*7)+j], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(model->mdlId[0x1D+(i*7)+j], HU3D_MOTATTR_PAUSE);
            Hu3DMotionSpeedSet(model->mdlId[0x1D+(i*7)+j], 1);
        }
    }
    model->mdlId[0x83] = Hu3DModelCreate(HuDataSelHeapReadNum(0x92001F, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrReset(model->mdlId[0x83], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[0x83], 7);
    Hu3DModelCameraSet(model->mdlId[0x83], camera->camera[0].bit);
    Hu3DModelPosSet(model->mdlId[0x83], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[0x83], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[0x83], 1, 1, 1);
    Hu3DModelAttrSet(model->mdlId[0x83], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[0x83], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[0x83], 1);
    model->mdlId[0x80] = Hu3DModelCreate(HuDataSelHeapReadNum(0x920021, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(model->mdlId[0x80], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[0x80], 0);
    Hu3DModelCameraSet(model->mdlId[0x80], camera->camera[0].bit);
    Hu3DModelPosSet(model->mdlId[0x80], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[0x80], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[0x80], scale, scale, scale);
    Hu3DModelAttrReset(model->mdlId[0x80], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[0x80], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[0x80], 1);
    model->mdlId[0x82] = Hu3DModelCreate(HuDataSelHeapReadNum(0x920023, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(model->mdlId[0x82], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[0x82], 6);
    Hu3DModelCameraSet(model->mdlId[0x82], camera->camera[0].bit);
    Hu3DModelPosSet(model->mdlId[0x82], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[0x82], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[0x82], 1, 1, 1);
    Hu3DModelAttrReset(model->mdlId[0x82], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[0x82], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[0x82], 1);
    model->mdlId[0x81] = Hu3DModelCreate(HuDataSelHeapReadNum(0x920022, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(model->mdlId[0x81], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[0x81], 0);
    Hu3DModelCameraSet(model->mdlId[0x81], camera->camera[0].bit);
    Hu3DModelPosSet(model->mdlId[0x81], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[0x81], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[0x81], scale, scale, scale);
    Hu3DModelAttrReset(model->mdlId[0x81], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[0x81], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[0x81], 1);
    model->mdlId[0x84] = Hu3DHookFuncCreate(FontBGFilter);
    Hu3DModelLayerSet(model->mdlId[0x84], 7);
    Hu3DModelCameraSet(model->mdlId[0x84], camera->camera[0].bit);
    Hu3DModelAttrReset(model->mdlId[0x84], HU3D_ATTR_DISPOFF);
    for(i=0; i<MDMODEL_MOT_MAX; i++) {
        model->motId[i] = Hu3DJointMotionData(model->mdlId[0], StarMotTbl[i]);
    }
    Hu3DMotionSet(model->mdlId[0], model->motId[0]);
    Hu3DModelAttrReset(model->mdlId[0], HU3D_MOTATTR_PAUSE);
    MdOptionWaveEffectModelCreate();
    model->mdlId[0x7F] = Hu3DModelCreate(HuDataSelHeapReadNum(0x920020, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(model->mdlId[0x7F], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[0x7F], 4);
    Hu3DModelCameraSet(model->mdlId[0x7F], camera->camera[0].bit);
    {
        HuVecF posTmp = { 288, 200, 1000 };
        HuVecF *posTmpP = &posTmp;
        pos = *posTmpP;
    }
    Hu3D2Dto3D(&pos, camera->camera[0].bit, &pos);
    Hu3DModelPosSetV(model->mdlId[0x7F], &pos);
    Hu3DModelRotSet(model->mdlId[0x7F], 90, 0, 0);
    Hu3DModelScaleSet(model->mdlId[0x7F], 0.5f, 0.5f, 0.5f);
    Hu3DModelAttrSet(model->mdlId[0x7F], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[0x7F], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[0x7F], 1);
    Hu3DModelMatHookSet(model->mdlId[0x7F], WaveEffectDrawHook);
    Hu3DLayerHookSet(0xB, WaveEffectHook);
    {
        HuVecF indScaleTmp = { 0, 0, 0.06f };
        HuVecF *indScaleP = &indScaleTmp;
        HuVecF indScale = *indScaleP;
        HuVecF indTransTmp = { 0, 0, 0.06f };
        HuVecF *indTransP = &indTransTmp;
        HuVecF indTrans = *indTransP;
        GXColor colorTmp = { 0, 0, 0, 0 };
        GXColor *colorP = &colorTmp;
        GXColor color = *colorP;
        MdOptionWaveEffectIndTexMtxSet(indTrans, indScale);
        MdOptionWaveEffectColorSet(color);
        MdOptionWaveEffectSpeedSet(-0.005f);
    }
    for(i=0; i<MDMODEL_MAX; i++) {
        modelP = &Hu3DData[model->mdlId[i]];
        model->posP[i] = &modelP->pos;
        model->rotP[i] = &modelP->rot;
        model->scaleP[i] = &modelP->scale;
    }
    Hu3DLayerHookSet(8, LayerHook);
    Hu3DLayerHookSet(9, LayerHook);
    Hu3DLayerHookSet(0xA, LayerHook);
    Hu3DLayerHookSet(0xD, LayerHook);
    MdModelUpdateAmb(model);
    MdModelRumbleSet((GwCommon.rumbleF^1)*2);
    if(GwCommon.rumbleF == 0) {
        Hu3DModelAttrSet(model->mdlId[4], HU3D_MOTATTR_PAUSE);
    }
}

void MdModelSoundTypeSet(int type)
{
    MDMODEL_WORK *model = sysP->model;
    float timeTbl[3] = { 0, 12, 0 };
    HU3DMODEL *modelP;
    int i;
    int no;
    Hu3DModelAttrSet(model->mdlId[15], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(model->mdlId[0x1A], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(model->mdlId[0x1B], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(model->mdlId[0x1C], HU3D_ATTR_DISPOFF);
    modelP = &Hu3DData[model->mdlId[type+0x1A]];
    modelP->pos = *model->posP[15];
    model->posP[15] = &modelP->pos;
    modelP->rot = *model->rotP[15];
    model->rotP[15] = &modelP->rot;
    modelP->scale = *model->scaleP[15];
    model->scaleP[15] = &modelP->scale;
    model->mdlId[15] = model->mdlId[type+0x1A];
    for(i=0; i<3; i++) {
        no = (type+i)%3;
        Hu3DMotionTimeSet(model->mdlId[no+0x11], timeTbl[no]);
        Hu3DModelAttrSet(model->mdlId[no+0x11], HU3D_MOTATTR_PAUSE);
    }
    Hu3DModelAttrReset(model->mdlId[type+0x11], HU3D_MOTATTR_PAUSE);
}

void MdModelRumbleSet(int mode)
{
    MDMODEL_WORK *model = sysP->model;
    SYS *sysWk = sysP;
    if(mode == 0) {
        if(sysWk->rumbleMode != 0) {
            sysWk->rumbleMode = 3;
        }
    } else if(mode == 1) {
        if(sysWk->rumbleMode == 0) {
            sysWk->rumbleMode = 1;
        }
    } else {
        sysWk->rumbleMode = 2;
    }
}

void MdModelRumbleUpdate(void)
{
    SYS *sysWk = sysP;
    MDMODEL_WORK *model = sysWk->model;
    HuVecF scale;
    switch(sysWk->rumbleMode) {
        case 0:
            Hu3DModelAttrSet(model->mdlId[7], HU3D_ATTR_DISPOFF);
            sysWk->rumbleT[0] = sysWk->rumbleT[1] = sysWk->rumbleOsc[0] = sysWk->rumbleOsc[1] = 0;
            break;
        
        case 1:
            Hu3DModelAttrReset(model->mdlId[7], HU3D_ATTR_DISPOFF);
            MdMathOscillate(1, &sysWk->rumbleT[0], &sysWk->rumbleOsc[0], 20);
            MdMathOscillate(3, &sysWk->rumbleT[1], &sysWk->rumbleOsc[1], 20);
            scale = *model->scaleP[4];
            PSVECScale(&scale, &scale, sysWk->rumbleOsc[0]+(0.75f*sysWk->rumbleOsc[1]));
            scale.z = model->scaleP[4]->z;
            *model->scaleP[7] = scale;
            if(sysWk->rumbleT[0] >= 1) {
                sysWk->rumbleMode++;
            }
            break;
        
        case 2:
            Hu3DModelAttrReset(model->mdlId[7], HU3D_ATTR_DISPOFF);
            *model->scaleP[7] = *model->scaleP[4];
            sysWk->rumbleT[0] = sysWk->rumbleT[1] = sysWk->rumbleOsc[0] = sysWk->rumbleOsc[1] = 0;
            break;
        
        case 3:
            Hu3DModelAttrReset(model->mdlId[7], HU3D_ATTR_DISPOFF);
            MdMathOscillate(1, &sysWk->rumbleT[0], &sysWk->rumbleOsc[0], 20);
            MdMathOscillate(3, &sysWk->rumbleT[1], &sysWk->rumbleOsc[1], 20);
            scale = *model->scaleP[4];
            PSVECScale(&scale, &scale, (1-sysWk->rumbleOsc[0])+sysWk->rumbleOsc[1]);
            scale.z = model->scaleP[4]->z;
            *model->scaleP[7] = scale;
            if(sysWk->rumbleT[0] >= 1) {
                sysWk->rumbleMode = 0;
            }
            break;
    }
}

void FontBGFilter(HU3DMODEL *modelP, Mtx *mtx)
{
    MDDEBUGFONT_WORK *debugFont = sysP->debugFont;
    s16 w;
    GXColor color = { 0, 0, 0, 128 };
    Mtx44 proj;

    w = 0;
    if(debugFont->printF == 1) {
        w = debugFont->maxLen*(int)(8*debugFont->size);
        GXSetViewport(0, 0, 640, 480, 0, 1);
        C_MTXOrtho(proj, 0, 480, 0, 640, 0, -16777215);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        PSMTXIdentity(*mtx);
        GXLoadPosMtxImm(*mtx, 0);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaUpdate(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_SPEC);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_SPEC);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3s16(debugFont->posX, debugFont->posY+debugFont->ofsY, 0);
        GXPosition3s16(debugFont->posX+w, debugFont->posY+debugFont->ofsY, 0);
        GXPosition3s16(debugFont->posX+w, debugFont->posY+debugFont->rowOfsY, 0);
        GXPosition3s16(debugFont->posX, debugFont->posY+debugFont->rowOfsY, 0);
    }
}

void LayerHook(s16 layerNo)
{
    Hu3DZClear();
}

void MdModelAddAmb(MDMODEL_WORK *model, s16 mdlId)
{
    int i;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        if(model->unkB78[i] == -1) {
            model->unkB78[i] = mdlId;
            return;
        }
    }
}

void MdModelRemoveAmb(MDMODEL_WORK *model, s16 mdlId)
{
    int i;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        if(model->unkB78[i] == mdlId) {
            model->unkB78[i] = -1;
            return;
        }
    }
}

void MdModelUpdateAmb(MDMODEL_WORK *model)
{
    int i;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        if(model->unkB78[i] != -1) {
            Hu3DModelAmbSet(model->unkB78[i], model->unkB74, model->unkB74, model->unkB74);
        }
    }
}

void fn_1_17C54(void)
{
}

void MdOptionCursorReset(void)
{
    SYS *sysWk = sysP;
    MDSPRITE_WORK *sprite = sysWk->sprite;
    HUSPRGRPID grpId = sprite->grpId[0];
    sysWk->cursorMode = 0;
    sysWk->cursorT = sysWk->cursorOsc = 0;
    HuSprScaleSet(grpId, 5, 1, 1);
    HuSprScaleSet(grpId, 7, 1, 1);
    HuSprScaleSet(grpId, 6, 1, 1);
    HuSprScaleSet(grpId, 8, 1, 1);
    HuSprAttrSet(grpId, 7, 4);
    HuSprAttrSet(grpId, 8, 4);
    HuSprPosSet(grpId, 5, 0, -90);
    HuSprPosSet(grpId, 7, 0, -90);
    HuSprPosSet(grpId, 6, 0, 130);
    HuSprPosSet(grpId, 8, 0, 130);
}

void MdOptionCursorSet(int *cursor, int dir, int listNo, int pageNo)
{
    SYS *sysWk = sysP;
    MDSPRITE_WORK *sprite = sysWk->sprite;
    int oldCursor = *cursor;
    if(dir == 0) {
        (*cursor)--;
    } else {
        (*cursor)++;
    }
    if(sysWk->unk4 == 0) {
        MdOptionListCursorClamp(listNo, pageNo, cursor);
        MdOptionMgListWinUpdate(sysWk->sprite, listNo, pageNo, *cursor);
    } else if(sysWk->unk4 == 3) {
        MdOptionRecordCursorClamp(cursor);
        MdOptionMgListWinUpdate(sysWk->sprite, *cursor, 0, 0);
    }
    if(oldCursor != *cursor) {
        fn_1_A930(9);
        MdOptionCursorReset();
        if(sysWk->unk4 == 0) {
            MdOptionListCursorPosSet(listNo, pageNo, oldCursor);
        } else if(sysWk->unk4 == 3) {
            MdOptionRecordCursorPosSet(oldCursor);
        }
    }
    sysWk->cursorMode = dir+1;
}

void MdOptionCursorUpdate(void)
{
    SYS *sysWk = sysP;
    MDSPRITE_WORK *sprite = sysP->sprite;
    HUSPRGRPID grpId = sprite->grpId[0];
    int i;
    if(sysWk->cursorMode != 0) {
        MdMathOscillate(3, &sysWk->cursorT, &sysWk->cursorOsc, 20);
        if(sysWk->cursorMode == 1) {
            for(i=0; i<2; i++) {
                HuSprPosSet(grpId, (i*2)+5, 0, -90+(-10*sysWk->cursorOsc));
                HuSprScaleSet(grpId, (i*2)+5, 1+(0.6f*sysWk->cursorOsc), 1+(0.25f*sysWk->cursorOsc));
                if(i == 1) {
                    HuSprTPLvlSet(grpId, (i*2)+5, sysWk->cursorOsc);
                }
            }
        } else {
            for(i=0; i<2; i++) {
                HuSprPosSet(grpId, (i*2)+6, 0, 130+(10*sysWk->cursorOsc));
                HuSprScaleSet(grpId, (i*2)+6, 1+(0.6f*sysWk->cursorOsc), 1+(0.25f*sysWk->cursorOsc));
                if(i == 1) {
                    HuSprTPLvlSet(grpId, (i*2)+6, sysWk->cursorOsc);
                }
            }
        }
        if(sysWk->cursorT >= 1) {
            if(sysWk->unk4 == 0) {
                MdOptionListCursorPosSet(sysWk->unk8, sysWk->unkC, sysWk->unk10);
            } else if(sysWk->unk4 == 3) {
                MdOptionRecordCursorPosSet(sysWk->unkC);
            }
            sysWk->cursorMode = 0;
        }
    }
}

void MdOptionListCursorClamp(int listNo, int pageNo, int *cursor)
{
    int num = ListNumTbl[pageNo+(listNo*5)];
    if(*cursor < 0) {
        *cursor = 0;
        return;
    }
    if(num <= 7) {
        *cursor = 0;
        return;
    }
    if(*cursor > num-7) {
        *cursor = num-7;
    }
}

void MdOptionListCursorPosSet(int i, int j, int cursor)
{
    int num = ListNumTbl[j+(i*5)];
    HUSPRGRPID grpId = sysP->sprite->grpId[0];
    HuSprAttrReset(grpId, 5, 4);
    HuSprAttrReset(grpId, 6, 4);
    HuSprAttrReset(grpId, 7, 4);
    HuSprAttrReset(grpId, 8, 4);
    HuSprTPLvlSet(grpId, 7, 0);
    HuSprTPLvlSet(grpId, 8, 0);
    if(num <= 7) {
        HuSprAttrSet(grpId, 5, 4);
        HuSprAttrSet(grpId, 6, 4);
        HuSprAttrSet(grpId, 7, 4);
        HuSprAttrSet(grpId, 8, 4);
        return;
    }
    if(cursor == 0) {
        HuSprAttrSet(grpId, 5, 4);
        HuSprAttrSet(grpId, 7, 4);
        return;
    }
    if(cursor >= num-7) {
        HuSprAttrSet(grpId, 6, 4);
        HuSprAttrSet(grpId, 8, 4);
    }
}

void MdOptionRecordCursorClamp(int *cursor)
{
    int num = 12;
    if(*cursor < 0) {
        *cursor = 0;
        return;
    }
    if(num <= 7) {
        *cursor = 0;
        return;
    }
    if(*cursor > num-7) {
        *cursor = num-7;
    }
}

void MdOptionRecordCursorPosSet(int cursor)
{
    int recNum = 12;
    HUSPRGRPID grpId = sysP->sprite->grpId[0];
    HuSprAttrReset(grpId, 5, 4);
    HuSprAttrReset(grpId, 6, 4);
    HuSprAttrReset(grpId, 7, 4);
    HuSprAttrReset(grpId, 8, 4);
    HuSprTPLvlSet(grpId, 7, 0);
    HuSprTPLvlSet(grpId, 8, 0);
    if(cursor == 0) {
        HuSprAttrSet(grpId, 5, 4);
        HuSprAttrSet(grpId, 7, 4);
        return;
    }
    if(cursor >= recNum-7) {
        HuSprAttrSet(grpId, 6, 4);
        HuSprAttrSet(grpId, 8, 4);
    }
}

void MdOptionStoryRankUpdate(void)
{
    float angle = 0;
    SYS *sysWk = sysP;
    MDMODEL_WORK *model = sysP->model;
    int i;
    int j;
    HuVecF dir;
    HuVecF axis;
    HuVecF *axisP;
    Mtx mtx;
    Mtx rotMtx;
    switch(sysWk->rankStep) {
        case 0:
            angle = 0;
            if(++sysWk->rankTime >= 0xB4) {
                sysWk->rankTime = 0;
                sysWk->rankStep++;
            }
            break;
        
        case 1:
            sysWk->rankTime++;
            angle = -(2.0f*sysWk->rankTime);
            if(angle < -20) {
                angle = -20;
                sysWk->rankTime = 0;
                sysWk->rankStep++;
            }
            break;
        
        case 2:
            sysWk->rankTime++;
            angle = -20+(10.0f*sysWk->rankTime);
            if(angle > 380) {
                angle = 380;
                sysWk->rankTime = 0;
                sysWk->rankStep++;
            }
            break;
        
        case 3:
            sysWk->rankTime++;
            angle = 380.0f-sysWk->rankTime;
            if(angle < 360) {
                angle = 0;
                sysWk->rankTime = sysWk->rankStep = 0;
            }
            break;
    }
    for(i=0; i<4; i++) {
        for(j=0; j<7; j++) {
            PSVECSubtract(&Hu3DCamera[1].pos, model->posP[0x1D+(i*7)+j], &dir);
            MdMathMtxRotCalc(&dir, &Hu3DCamera[1].up, mtx, 0);
            {
                HuVecF axisTmp = { 0, 0, 0 };
                axisTmp.x = mtx[0][1];
                axisTmp.y = mtx[1][1];
                axisTmp.z = mtx[2][1];
                axisP = &axisTmp;
                axis = *axisP;
            }
            PSMTXRotAxisRad(rotMtx, &axis, 0.017453292f*angle);
            PSMTXConcat(rotMtx, mtx, mtx);
            MdMathMtxRotGet(&mtx, &dir);
            Hu3DModelRotSetV(model->mdlId[0x1D+(i*7)+j], &dir);
        }
    }
}

void MdOptionStoryRankStarUpdate(void)
{
    float angle = 0;
    float swing = 0;
    SYS *sysWk = sysP;
    MDMODEL_WORK *model = sysP->model;
    int i;
    int j;
    HuVecF dir;
    HuVecF axis;
    HuVecF axis2;
    HuVecF *axisP;
    HuVecF *axis2P;
    Mtx mtx;
    Mtx rotMtx;
    switch(sysWk->starStep) {
        case 0:
            angle = 0;
            if(++sysWk->starTime >= 0xB4) {
                sysWk->starTime = 0;
                sysWk->starStep++;
            }
            swing = 5*HuSin((2160.0f*sysWk->starTime)/180.0f);
            break;
        
        case 1:
            sysWk->starTime++;
            angle = -(4.0f*sysWk->starTime);
            if(angle < -40) {
                angle = -40;
                sysWk->starTime = 0;
                sysWk->starStep++;
            }
            break;
        
        case 2:
            sysWk->starTime++;
            angle = -40.0f+(11.0f*sysWk->starTime);
            if(angle > 400) {
                angle = 400;
                sysWk->starTime = 0;
                sysWk->starStep++;
            }
            break;
        
        case 3:
            sysWk->starTime++;
            angle = 400.0f-(2.0f*sysWk->starTime);
            if(angle < 360) {
                angle = 0;
                sysWk->starTime = sysWk->starStep = sysWk->rankTime = sysWk->rankStep = 0;
            }
            break;
    }
    for(i=0; i<2; i++) {
        for(j=0; j<0x23; j++) {
            PSVECSubtract(&Hu3DCamera[0].pos, model->posP[0x39+(i*0x23)+j], &dir);
            MdMathMtxRotCalc(&dir, &Hu3DCamera[0].up, mtx, 0.0f);
            {
                HuVecF axisTmp = { 0, 0, 0 };
                axisTmp.x = mtx[0][1];
                axisTmp.y = mtx[1][1];
                axisTmp.z = mtx[2][1];
                axisP = &axisTmp;
                axis = *axisP;
            }
            {
                HuVecF axis2Tmp = { 0, 0, 0 };
                axis2Tmp.x = mtx[0][2];
                axis2Tmp.y = mtx[1][2];
                axis2Tmp.z = mtx[2][2];
                axis2P = &axis2Tmp;
                axis2 = *axis2P;
            }
            PSMTXRotAxisRad(rotMtx, &axis, 0.017453292f*angle);
            PSMTXConcat(rotMtx, mtx, mtx);
            PSMTXRotAxisRad(rotMtx, &axis2, 0.017453292f*swing);
            PSMTXConcat(rotMtx, mtx, mtx);
            MdMathMtxRotGet(&mtx, &dir);
            Hu3DModelRotSetV(model->mdlId[0x39+(i*0x23)+j], &dir);
        }
    }
}

void MdOptionTrigSprReset(void)
{
    SYS *sysWk = sysP;
    MDSPRITE_WORK *sprite = sysWk->sprite;
    HUSPRGRPID grpId = sprite->grpId[0];
    HuSprBankSet(grpId, 3, 0);
    HuSprBankSet(grpId, 4, 2);
    sysWk->trigMode = sysWk->trigTime = 0;
}

void MdOptionTrigSprSet(int mode)
{
    SYS *sysWk = sysP;
    MDSPRITE_WORK *sprite = sysWk->sprite;
    HUSPRGRPID grpId = sprite->grpId[0];
    MdOptionTrigSprReset();
    sysWk->trigMode = mode+1;
}

void MdOptionTrigSprUpdate(void)
{
    SYS *sysWk = sysP;
    MDSPRITE_WORK *sprite = sysP->sprite;
    HUSPRGRPID grpId = sprite->grpId[0];
    if(sysWk->trigMode != 0) {
        sysWk->trigTime++;
        if(sysWk->trigTime < 10) {
            if(sysWk->trigMode == 1) {
                HuSprBankSet(grpId, 3, 1);
                return;
            }
            HuSprBankSet(grpId, 4, 3);
            return;
        }
        HuSprBankSet(grpId, 3, 0);
        HuSprBankSet(grpId, 4, 2);
        sysWk->trigMode = sysWk->trigTime = 0;
    }
}

void MdOptionWaveEffectSet(int mdlNo, int type)
{
    SYS *sysWk = sysP;
    if(sysWk->waveActiveF == 0) {
        sysWk->waveActiveF = 1;
        sysWk->waveMdlNo = mdlNo;
        sysWk->waveType = type;
        sysWk->waveTime = 90;
    }
}

void MdOptionWaveEffectUpdate(void)
{
    SYS *sysWk = sysP;
    MDMODEL_WORK *model = sysWk->model;
    MDCAMERA_WORK *camera = sysWk->camera;
    HuVecF scale;
    HuVecF pos;
    HuVecF out;
    if(sysWk->waveMdlNo != 0) {
        pos = *model->posP[sysWk->waveMdlNo+2];
        scale = *model->scaleP[sysWk->waveMdlNo+2];
        Hu3DModelAttrReset(model->mdlId[0x7F], HU3D_ATTR_DISPOFF);
        MdMath3Dto2D(&pos, camera->camera[0].bit, &out);
        if(sysWk->waveType == 1) {
            out.y -= 15;
        } else if(sysWk->waveType == 2) {
            out.y -= 30;
        }
        out.z *= -1;
        out.z -= 500;
        Hu3D2Dto3D(&out, camera->camera[0].bit, &out);
        Hu3DModelPosSetV(model->mdlId[0x7F], &out);
        if(sysWk->waveType == 0) {
            Hu3DModelRotSet(model->mdlId[0x7F], 90, 0, 0);
        } else if(sysWk->waveType == 1) {
            Hu3DModelRotSet(model->mdlId[0x7F], 45, 0, 0);
        } else if(sysWk->waveType == 2) {
            Hu3DModelRotSet(model->mdlId[0x7F], 30, 0, 0);
        }
        Hu3DModelScaleSet(model->mdlId[0x7F], 0.25f, 1, 0.25f);
        {
        HuVecF indScaleTmp = { 0, 0, 0 };
        HuVecF *indScaleP;
        indScaleTmp.z = (0.09f*sysWk->waveTime)/90;
        indScaleP = &indScaleTmp;
        {
        HuVecF indScale = *indScaleP;
        HuVecF indTransTmp = { 0, 0, 0 };
        HuVecF *indTransP;
        indTransTmp.z = (0.09f*sysWk->waveTime)/90;
        indTransP = &indTransTmp;
        {
        HuVecF indTrans = *indTransP;
        MdOptionWaveEffectIndTexMtxSet(indTrans, indScale);
        MdOptionWaveEffectSpeedSet((-0.02f*sysWk->waveTime)/90);
        }
        }
        }
        if(--sysWk->waveTime <= 0) {
            sysWk->waveMdlNo = sysWk->waveType = sysWk->waveTime = 0;
            Hu3DModelAttrSet(model->mdlId[0x7F], HU3D_ATTR_DISPOFF);
        }
    }
}

void MdOptionWaveEffectModelCreate(void)
{
    SYS *sysWk = sysP;
    sysWk->waveTex = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    sysWk->waveAnim[0] = HuSprAnimRead(HuDataSelHeapReadNum(0x92004C, HU_MEMNUM_OVL, HEAP_MODEL));
    sysWk->waveAnim[1] = HuSprAnimRead(HuDataSelHeapReadNum(0x92004D, HU_MEMNUM_OVL, HEAP_MODEL));
    sysWk->waveIndMtx[0][0] = sysWk->waveIndMtx[0][1] = sysWk->waveIndMtx[0][2] = sysWk->waveIndMtx[1][0] = sysWk->waveIndMtx[1][1] = sysWk->waveIndMtx[1][2] = 0;
    {
        GXColor color = { 0, 0, 0, 0 };
        GXColor *colorP = &color;
        sysWk->waveColor = *colorP;
    }
    sysWk->waveScroll = 0;
    sysWk->waveSpeed = -0.02f;
}

void MdOptionWaveEffectModelKill(void)
{
    SYS *sysWk = sysP;
    if(sysWk->waveTex != 0) {
        HuMemDirectFree(sysWk->waveTex);
        sysWk->waveTex = NULL;
        HuSprAnimKill(sysWk->waveAnim[0]);
        HuSprAnimKill(sysWk->waveAnim[1]);
    }
}

void WaveEffectHook(s16 layerNo)
{
    SYS *sysWk = sysP;
    HU3DWATER *water = &Hu3DWaterData;
    if(Hu3DCameraBit & 1) {
        GXSetTexCopySrc(0, 0, 640, 480);
        GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
        GXCopyTex(sysWk->waveTex, GX_FALSE);
        if(omUPauseFlag+omPauseChk() == 0) {
            // ORIGINAL: empty body (the no-op below only keeps the original branch shape)
            sysWk = sysWk;
        }
    }
}

void MdOptionWaveEffectIndTexMtxSet(HuVecF trans, HuVecF scale)
{
    SYS *sysWk = sysP;
    sysWk->waveIndMtx[0][0] = trans.x;
    sysWk->waveIndMtx[0][1] = trans.y;
    sysWk->waveIndMtx[0][2] = trans.z;
    sysWk->waveIndMtx[1][0] = scale.x;
    sysWk->waveIndMtx[1][1] = scale.y;
    sysWk->waveIndMtx[1][2] = scale.z;
}

void MdOptionWaveEffectColorSet(GXColor color)
{
    sysP->waveColor = color;
}

void MdOptionWaveEffectSpeedSet(float speed)
{
    sysP->waveSpeed = speed;
}

void WaveEffectDrawHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sysWk = sysP;
    HU3DCAMERA *camera = Hu3DCamera;
    float transS;
    GXColor color;
    int pauseF;
    GXTexObj texObj;
    Mtx camInv;
    Mtx lightMtx;
    Mtx texMtx;
    Mtx scaleMtx;
    Mtx transMtx;
    pauseF = omUPauseFlag+omPauseChk();
    if(pauseF == 0) {
        sysWk->waveScroll += sysWk->waveSpeed;
    }
    GXInitTexObj(&texObj, sysWk->waveTex, 0x140, 0xF0, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    HuSprTexLoad(sysWk->waveAnim[0], 0, 2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(sysWk->waveAnim[1], 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(3);
    GXSetNumTevStages(3);
    transS = ((float)Hu3DCamera->scissorX+((float)Hu3DCamera->scissorW*0.5f))/640.0f;
#ifdef TARGET_PC
    C_MTXLightPerspective(lightMtx, camera->fov, PortWsViewAspect(1.2f, camera->viewportX, camera->viewportY, camera->viewportW, camera->viewportH), 0.5f, -0.5f, transS, 0.5f); /* the screen copy holds the widened view */
#else
    C_MTXLightPerspective(lightMtx, camera->fov, 1.2f, 0.5f, -0.5f, transS, 0.5f);
#endif
    PSMTXInverse(Hu3DCameraMtx, camInv);
    PSMTXConcat(camInv, drawObj->matrix, transMtx);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    PSMTXConcat(texMtx, transMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    PSMTXTrans(transMtx, 0, sysWk->waveScroll, 0);
    PSMTXScale(scaleMtx, 0.8f, 0.8f, 1);
    PSMTXConcat(scaleMtx, transMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    color = sysWk->waveColor;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD1, GX_TEXMAP3, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_A0, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, sysWk->waveIndMtx, -1);
}

void MdOptionCapsuleOrbitUpdate(void)
{
    SYS *sysWk = sysP;
    MDMODEL_WORK *model = sysWk->model;
    MDCAMERA_WORK *camera = sysWk->camera;
    int i;
    s16 mdlId;
    for(i=0; i<2; i++) {
        mdlId = (i == 0) ? model->mdlId[128] : model->mdlId[129];
        switch(sysWk->orbitStep[i]) {
            case 0:
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(mdlId, 0, -1*(float)(s32)frandmod(0x4B0), 0);
                sysWk->orbitTime[i] = 0;
                sysWk->orbitWait[i] = frandmod(0x960)+0x960;
                sysWk->orbitStep[i]++;
                break;
            
            case 1:
                if(++sysWk->orbitTime[i] > sysWk->orbitWait[i]) {
                    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DMotionTimeSet(mdlId, 0);
                    sysWk->orbitStep[i]++;
                }
                break;
            
            case 2:
                if(Hu3DMotionEndCheck(mdlId)) {
                    sysWk->orbitStep[i] = 0;
                }
                break;
        }
    }
}

void MdOptionCapsuleOrbitOutSet(int mdlNo)
{
    sysP->orbitOutF = 1;
    sysP->orbitOutNo = mdlNo;
}

void MdOptionCapsuleOrbitHideSet(void)
{
    sysP->orbitOutF = 0;
}

void MdOptionCapsuleOrbitOutUpdate(void)
{
    SYS *sysWk = sysP;
    MDMODEL_WORK *model = sysWk->model;
    HuVecF dir;
    Mtx mtx;
    if(sysWk->orbitOutF == 0) {
        Hu3DModelAttrSet(model->mdlId[130], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(model->mdlId[130], HU3D_ATTR_DISPOFF);
    }
    PSVECSubtract(&Hu3DCamera[0].pos, model->posP[sysWk->orbitOutNo], &dir);
    PSVECNormalize(&dir, &dir);
    MdMathMtxRotCalc(&dir, &Hu3DCamera[0].up, mtx, 0.0f);
    MdMathMtxRotGet(&mtx, &dir);
    Hu3DModelRotSetV(model->mdlId[130], &dir);
    Hu3DModelScaleSet(model->mdlId[130], model->scaleP[sysWk->orbitOutNo]->x, model->scaleP[sysWk->orbitOutNo]->y, model->scaleP[sysWk->orbitOutNo]->z);
    Hu3DModelLayerSet(model->mdlId[130], Hu3DData[model->mdlId[sysWk->orbitOutNo]].layerNo);
    *model->posP[130] = *model->posP[sysWk->orbitOutNo];
}

void MdOptionSpriteTitleUpdate(void)
{
    SYS *sysWk = sysP;
    MDSPRITE_WORK *sprite = sysWk->sprite;
    HuVecF tmp;
    if(sysWk->titleMode == 0) {
        sysWk->titleT = sysWk->titleOsc = 0;
        return;
    }
    if(sysWk->titleMode == 1) {
        HuVecF pos;
        HUSPRGRPID grpId;
        HuVec2f *grpPos;
        MdMathOscillate(MDMATH_OSC_90, &sysWk->titleT, &sysWk->titleOsc, 15);
        tmp.x = 288;
        tmp.y = -128+(192*sysWk->titleOsc);
        pos = tmp;
        grpId = sprite->grpId[7];
        grpPos = MdSpriteGrpPosGet(sprite, 7);
        grpPos->x = pos.x;
        grpPos->y = pos.y;
        if(pos.y < -56) {
            HuSprAttrSet(grpId, 0, 4);
        } else {
            HuSprAttrReset(grpId, 0, 4);
        }
        if(sysWk->titleT >= 1) {
            sysWk->titleMode = 0;
            sysWk->titleT = sysWk->titleOsc = 0;
        }
    } else {
        HuVecF pos;
        HUSPRGRPID grpId;
        HuVec2f *grpPos;
        MdMathOscillate(MDMATH_OSC_90_REV, &sysWk->titleT, &sysWk->titleOsc, 15);
        tmp.x = 288;
        tmp.y = 64-(192*sysWk->titleOsc);
        pos = tmp;
        grpId = sprite->grpId[7];
        grpPos = MdSpriteGrpPosGet(sprite, 7);
        grpPos->x = pos.x;
        grpPos->y = pos.y;
        if(pos.y < -56) {
            HuSprAttrSet(grpId, 0, 4);
        } else {
            HuSprAttrReset(grpId, 0, 4);
        }
        if(sysWk->titleT >= 1) {
            sysWk->titleMode = 0;
            sysWk->titleT = sysWk->titleOsc = 0;
        }
    }
}
