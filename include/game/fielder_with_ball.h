#ifndef __GAME_FIELDER_WITH_BALL_H_
#define __GAME_FIELDER_WITH_BALL_H_

#include "mssbTypes.h"

void AiChooseThrowTarget(s32 fielder);
s32 FindBunchedRunner(void);
BOOL AiTryThrowHome(void);
BOOL AiTryLeadRunnerThrow(void);
BOOL AiTryThrowByBallAngle(void);
BOOL AiTryShortTagUpThrow(void);
BOOL AiTryTagUpThrow(void);
BOOL ThrowToFurthestBase(void);
BOOL AiTryRunnerOnSecondThrow(void);
BOOL AiTryRunnerOnThirdThrow(void);
BOOL AiTryRunnerOnFirstThrow(void);
BOOL AiTryFirstAndThirdThrow(void);
BOOL AiTryBasesLoadedThrow(void);
BOOL AiTryStopLateCloseRun(void);
BOOL AiTryStopWinningRun(void);
BOOL AiTryOutfieldThrowToRunner(void);
BOOL IsBallOnFirstBaseLineAheadOfBatter(void);
BOOL IsBallShallowInfield(void);
BOOL IsBallAtShortstopSide(void);
BOOL IsBallNearSecondOrDeepShortSide(void);
void AiCheckDoublePlayChance(void);
void AiRateGameUrgency(void);
void BuildRunnerDirectionMask(void);
void FielderMoveWithBall(void);
void FielderSetRunnerChaseTarget(s32 runner);
void FielderRunOrThrowToBase(s32 base);
BOOL AiChooseThrowForRunner(s32 runner);
void AiEvaluateRunnerThrows(void);
void AiEvaluateRunnerRetreating(s32 runner);
void AiEvaluateRunnerTagUp(s32 runner);
void AiEvaluateRunnerAdvancing(s32 runner);
void AiEvaluateRunnerUnforced(s32 runner);
s32 AiEstimateThrowOut(s32 runner, s32 toNext, s32* out0, s32* out1);
void AiSetRunnerPlayToChase(s32 idx);
s32 EstimateTravelFrames(f32 x0, f32 z0, f32 x1, f32 z1);
int EstimateThrowFrames(f32 x, f32 z);
void BuildRunnerBaseMap(void);
void FielderUpdateTagPlay(s32 fielder);
void FielderCheckTagPlay(s32 fielder);
void FielderReadThrowInput(void);
void FielderBufferThrowInput(void);
void FielderTrackStickHoldFrames(void);
void FielderPickRunnerToChase(s32 fielder);
void FielderRunWithBallToTarget(s32 fielder);
BOOL ThrowGetRunnerFramesToBase(s32* runnerOut, s32* framesOut);
void ThrowAdjustSpeedForRunner(f32 dist);
void ThrowChooseSpeedType(void);
void FielderDropBall(s32 fielder, s32 mode);
void FielderUpdateBodyCheckHit(s32 fielder);
void FielderUpdateCatchPushback(s32 fielder);
void FielderSetThrowDelay(s32 fielder);
void FielderStateWithBall(s32 fielder);
void FielderCheckSnapThrow(s32 fielder);
BOOL CanThrowToCutoffMan(void);
void ThrowAimAtFielder(f32* x, f32* z);
void ThrowAimAheadOfFielder(f32* x, f32* z);
void FielderFlagEarlyThrow(void);
void ThrowSolveLaunchAngle(s32 maxFrames, f32* angleOut, f32* speedOut);
void FielderReleaseThrow(s32 fielder);

#endif // !__GAME_FIELDER_WITH_BALL_H_
