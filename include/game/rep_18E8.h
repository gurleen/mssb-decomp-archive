#ifndef __GAME_rep_18E8_H_
#define __GAME_rep_18E8_H_

#include "mssbTypes.h"

void AiChooseThrowTarget(s32 fielder);
s32 fn_3_A1D04(void);
BOOL fn_3_A1DA0(void);
BOOL fn_3_A1F3C(void);
BOOL PickTagPlay(void);
BOOL fn_3_A222C(void);
BOOL fn_3_A2404(void);
BOOL ThrowToFurthestBase(void);
BOOL fn_3_A295C(void);
BOOL fn_3_A2B6C(void);
BOOL fn_3_A2C9C(void);
BOOL fn_3_A2DDC(void);
BOOL fn_3_A2FD8(void);
BOOL fn_3_A31E8(void);
BOOL fn_3_A32B8(void);
BOOL fn_3_A3374(void);
BOOL fn_3_A36BC(void);
BOOL fn_3_A372C(void);
BOOL fn_3_A3768(void);
BOOL fn_3_A37BC(void);
void fn_3_A384C(void);
void fn_3_A3B30(void);
void fn_3_A3C00(void);
void fn_3_A3CC0(void);
void fn_3_A4158(s32 runner);
void fn_3_A41E8(s32 base);
BOOL AiChooseThrowForRunner(s32 runner);
void AiEvaluateRunnerThrows(void);
void AiEvaluateRunnerRetreating(s32 runner);
void Fielder3TimeMove(s32 runner);
void AiEvaluateRunnerAdvancing(s32 runner);
void FielderPickBallAction(s32 runner);
s32 AiEstimateThrowOut(s32 runner, s32 toNext, s32* out0, s32* out1);
void fn_3_A67E8(s32 idx);
s32 EstimateTravelFrames(f32 x0, f32 z0, f32 x1, f32 z1);
int fn_3_A6ABC(f32 x, f32 z);
void fn_3_A6D48(void);
void fn_3_A6E98(s32 fielder);
void FielderCheckTagPlay(s32 fielder);
void FielderReadThrowInput(void);
void fn_3_A7C88(void);
void fn_3_A7EF8(void);
void fn_3_A8074(s32 fielder);
void fn_3_A8338(s32 fielder);
BOOL fn_3_A8478(s32* runnerOut, s32* framesOut);
void fn_3_A85C8(f32 dist);
void ThrowChooseSpeedType(void);
void FielderDropBall(s32 fielder, s32 mode);
void FielderUpdateBodyCheckHit(s32 fielder);
void fn_3_A9984(s32 fielder);
void fn_3_A9C74(s32 fielder);
void FielderStateWithBall(s32 fielder);
void fn_3_AAA3C(s32 fielder);
BOOL fn_3_AABF8(void);
void ThrowAimAtFielder(f32* x, f32* z);
void ThrowAimAheadOfFielder(f32* x, f32* z);
void fn_3_AB554(void);
void ThrowSolveLaunchAngle(s32 maxFrames, f32* angleOut, f32* speedOut);
void FielderReleaseThrow(s32 fielder);

#endif // !__GAME_rep_18E8_H_
