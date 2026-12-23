#ifndef __GAME_SPLINE_H_
#define __GAME_SPLINE_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

struct VecRing;

f32 SplineInterpolate(f32 frame, const f32* timings, const f32* values, const f32* curvature, int keyCount);
void SplineSecondDerivatives(f32* timings, f32* values, f32* curve, int count);
void SplineEval2D(f32 distance, VecXZ* out, const f32* valuesX, const f32* valuesZ, const f32* endLengths,
               const f32* curvatureX, const f32* curvatureZ, int keyCount);
void ComputeChordSplines(f32* valuesX, f32* valuesZ, f32* timings, f32* curveX, f32* curveZ, int count);
void running_roundBasePosition(f32 frame, VecXZ* outPos, VecXZ* points, int count);
void SplineEvalPoint3D(Vec* out, Vec* points, int count, f32 distance);
void SplineSampleRing3D(Vec* out, struct VecRing* ring, int outCount);
void SplineSample3D(Vec* out, Vec* points, int count, int outCount);

#endif // !__GAME_SPLINE_H_
