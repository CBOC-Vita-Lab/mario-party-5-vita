#ifndef M568_EFFECT_H
#define M568_EFFECT_H

// effect.cpp: snow (CEffectMan), dust ring (CDustFx) and burst (CBurstFx) particle effects.
// The classes themselves (CEffectMan, CDustFx, CBurstFx) are declared in REL/m568Dll.h (owned by another worker);
// CEffectMan::m_unk14 is the frame counter (set_phase resets it).
#include "REL/m568Dll.h"

namespace m568 {
// fn_1_B92C: sets the amount of snow particles that are active (0..1)
void setSnowDensity(float rate);
} // namespace m568

#endif
