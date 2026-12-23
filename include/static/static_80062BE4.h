#ifndef __STATIC_STATIC_80062BE4_H_
#define __STATIC_STATIC_80062BE4_H_

#include "mssbTypes.h"
#include "C3/actor.h"

void fn_80062BE4(Vec* pos);
void fn_80062C24(Vec* pos);
void fn_80062C60(void* actor, s32 a, s32 b, f32 t);
void fn_80062D94(void* actor, s32 a, s32 b, f32 t);
void fn_80062E6C(void* actor, s32 a, s32 b, f32 t);
s32 MarkOddLetterItems(void* arg0, Actor** model);
BOOL fn_80062F38(sBone* bone, sBone* other, MtxPtr m, f32 weight);
s32 InstallObjectUpdateCallback(void* arg0, Actor** owner);

#endif // !__STATIC_STATIC_80062BE4_H_
