#ifndef __STATIC_MODEL_EFFECT_EVENTS_H_
#define __STATIC_MODEL_EFFECT_EVENTS_H_

#include "mssbTypes.h"
#include "C3/actor.h"

void SpawnBeamEffectAt(Vec* pos);
void SpawnSparkEffectAt(Vec* pos);
void SpawnJointBeamAndRunCallback(void* actor, s32 a, s32 b, f32 t);
void SpawnModelJointBeam(void* actor, s32 a, s32 b, f32 t);
void RunCharacterSpecificEvent(void* actor, s32 a, s32 b, f32 t);
s32 SetShyGuyBoneFlips(void* arg0, Actor** model);
BOOL MagikoopaFlipBoneCallback(sBone* bone, sBone* other, MtxPtr m, f32 weight);
s32 InstallObjectUpdateCallback(void* arg0, Actor** owner);

#endif // !__STATIC_MODEL_EFFECT_EVENTS_H_
