#ifndef _C3_ACTORANIM_H_
#define _C3_ACTORANIM_H_

#include "C3/charPipeline.h"

f32 ACTGetBoneAnimTimeLeft(Actor *actor, u16 boneIndex);
f32 ACTGetAnimTimeLeft(Actor *actor);
void ACTSetAnimFlag(Actor *actor, u8 value);
void AnimateActorBones(Actor *actor);
void ACTSetAnimMode(Actor *actor, u8 value);
void ACTSetAnimSpeed(Actor *actor, f32 speed);
f32 ACTGetAnimTime(Actor *actor);
void ACTSetAnimTime(Actor *actor, f32 time);
void ACTFreeAnims(Actor *actor);

#endif // _C3_ACTORANIM_H_
