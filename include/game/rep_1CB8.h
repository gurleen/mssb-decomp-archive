#ifndef __GAME_rep_1CB8_H_
#define __GAME_rep_1CB8_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

struct _VecXYZ;

f32 fn_3_B79AC(f32 x, f32 z);
BOOL fn_3_B7C2C(Vec* from, Vec* to);
BOOL fn_3_B7CDC(f32 x, f32 z);
BOOL fn_3_B7D6C(f32 x, f32 z);
BOOL fn_3_B7DD8(f32 x, f32 z);
BOOL fn_3_B7E10(f32 x, f32 z);
int fn_3_B7E44(f32 dist, s16 angle);
f32 vecDotProduct(struct _VecXYZ* a, struct _VecXYZ* b);
void fn_3_B7F18(Vec* out, Vec* a, Vec* b);

#endif // !__GAME_rep_1CB8_H_
