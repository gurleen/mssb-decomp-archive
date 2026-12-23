#ifndef __STATIC_EFFECT_PUFF_H_
#define __STATIC_EFFECT_PUFF_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

void EffectSpawnPuff(Vec* pos);
void EffectSpawnColoredPuff(Vec* pos, u8 kind);
void EffectMontyPeriodicPuffs(void* actor, s32 a, s32 b, f32 t);
void EffectTimedGroundPuff(void* actor, s32 a, s32 b, f32 t);

// In a unit not set up yet
void SpawnModelJointBeam(void* actor, s32 a, s32 b, f32 t);

#endif
