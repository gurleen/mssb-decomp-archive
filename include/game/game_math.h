#ifndef __GAME_GAME_MATH_H_
#define __GAME_GAME_MATH_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

#define SANG_MAX_ANGLE (0x1000)

#define SANG_ANG_90 (SANG_MAX_ANGLE / 4)
#define SANG_ANG_180 (SANG_MAX_ANGLE / 2)
#define SANG_ANG_270 (SANG_ANG_90 * 3)
#define SANG_ANG_360 (SANG_MAX_ANGLE)

void ShuffleBytes(u8* list, int count, BOOL useGameRandom);
void ShuffleList(int* order, int count, BOOL useGameRandom);
int PickWeightedIndex(int* weights, int count);
int RandomIndexFromWeights(u8* weights, int count);
void AdvanceToNextBatter(int team);
BOOL AnyCharacterMissionRewardUnlocked(void);
BOOL TeamLineupHasDH(int team);
f32 RandomF32_UNK_Range(f32 a, f32 b);
f32 RandomF32_Game_Range(f32 a, f32 b);
int RandomInt_Game_Range(int min, int max);
int RandomInt_FrameSeeded(int max);
int RandomInt_Game(int max);
// void static_clamp(void);
f32 DistPointToSegment(VecXYZ* a, VecXYZ* b, VecXYZ* c, VecXYZ* d);
bool calculateLineIntersection(VecXZ* out, VecXZ* a, VecXZ* b);
void normalizeVector(VecXYZ* out, VecXYZ* v);
void Rotate2D(f32 a, f32 b, f32 c, f32* x, f32* y);
void getComponentsFromRad(f32 v, f32* x, f32* y);
void getComponentsFromSAng(s16 ang, f32* x, f32* y);
f32 Atan2Angle4096(f32 x, f32 y);
f32 game_atan2(f32 x, f32 y);
s16 Atan2Angle(f32 x, f32 y);
s16 AbsAngleDiff(f32 a, f32 b);
s16 AngleDiffSigned(s16 a, s16 b);
s16 AngleDiff(s16 a, s16 b);
s16 WrapAngleSigned(s16 ang);
s16 WrapAngle4096(s16 ang);
f32 Angle4096ToRad(f32);
s16 NormalizeAngle(s16);
f32 NormalizeAngleRad(f32 v);
s16 radToAngle4096(f32 v);
s16 radToShortAngle(f32 v);
f32 shortAngleToRad(s16 ang);
f32 shortAngleToRad_Capped(s16);

#endif // !__GAME_GAME_MATH_H_
