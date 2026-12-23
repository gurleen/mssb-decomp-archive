#ifndef __GAME_FIELD_GEOMETRY_H_
#define __GAME_FIELD_GEOMETRY_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

struct _VecXYZ;

f32 FieldDistanceToWall(f32 x, f32 z);
BOOL SegmentHitsCollision(Vec* from, Vec* to);
BOOL CollideVerticalAt(f32 x, f32 z);
BOOL IsNearFoulLine(f32 x, f32 z);
BOOL IsBeyondBasepaths(f32 x, f32 z);
BOOL IsFoulGround(f32 x, f32 z);
int ClassifyBallDistance(f32 dist, s16 angle);
f32 vecDotProduct(struct _VecXYZ* a, struct _VecXYZ* b);
void VecCrossProduct(Vec* out, Vec* a, Vec* b);

#endif // !__GAME_FIELD_GEOMETRY_H_
