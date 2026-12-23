#ifndef __STATIC_STATIC_8004B6EC_H_
#define __STATIC_STATIC_8004B6EC_H_

#include "mssbTypes.h"

struct EffectPlayer;
struct EffectActorRef;

void fn_8004B6EC(struct EffectPlayer* player, struct EffectActorRef* ref);
s32 fn_8004B7B4(struct EffectPlayer* player, struct EffectActorRef* ref);
void fn_8004B7F4(struct EffectPlayer* player);
void fn_8004BAEC(struct EffectPlayer* player);
s32 ModelBindCharExtraParts(struct EffectPlayer* player, struct EffectActorRef* ref);
void fn_8004BEB0(void* actor, s32 a, s32 b, f32 t);

#endif
