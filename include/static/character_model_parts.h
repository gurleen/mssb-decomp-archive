#ifndef __STATIC_CHARACTER_MODEL_PARTS_H_
#define __STATIC_CHARACTER_MODEL_PARTS_H_

#include "mssbTypes.h"

struct EffectPlayer;
struct EffectActorRef;

void ModelUpdateBowserJrBones(struct EffectPlayer* player, struct EffectActorRef* ref);
s32 ModelHideBowserJrAltBone(struct EffectPlayer* player, struct EffectActorRef* ref);
void ModelUpdateGoombaParts(struct EffectPlayer* player);
void ModelUpdatePeteyMontyParts(struct EffectPlayer* player);
s32 ModelBindCharExtraParts(struct EffectPlayer* player, struct EffectActorRef* ref);
void EffectAnimTripleBurst(void* actor, s32 a, s32 b, f32 t);

#endif
