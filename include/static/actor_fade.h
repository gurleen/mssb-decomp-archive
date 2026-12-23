#ifndef __STATIC_ACTOR_FADE_H_
#define __STATIC_ACTOR_FADE_H_

#include "mssbTypes.h"

struct FadeActor;
struct FadeAnim;

void FadeTaskUpdate(void);
void ApplyMotionFadeAlpha(struct FadeActor* actor, struct FadeAnim* anim);
void* StartFadeTask(struct FadeActor* actor, struct FadeAnim* anim);

#endif // !__STATIC_ACTOR_FADE_H_
