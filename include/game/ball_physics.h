#ifndef __GAME_BALL_PHYSICS_H_
#define __GAME_BALL_PHYSICS_H_

#include "mssbTypes.h"

struct _VecXYZ;

void BallDeflectByStadiumObject(void);
void SetBallHeldIfThrown(void);
void CountBallInPlantFrames(void);
void ReleaseBallFromPlant(void);
void BallCaughtByPlant(void);
void BallHandleCollisionResult(void);
void BallCollideAndBounce(void);
void BallCalcBounceVelocity(f32* speed, int frames, u8* stopped, BOOL noKnockout);
void BallHandleOutOfPlayHit(void);
void BallHandleWallBounce(int collision);
void BallHandleLaterBounce(void);
void BallHandleFirstBounce(void);
void UpdateBallHowFoul(void);
f32 DistToBallPath(f32 x, f32 z);
void BallDeadOverthrow(void);
void BallDeadGroundRuleDouble(void);
void BallDeadHomeRun(void);
void BallDeadFoulStrike(void);
void CountFoulStrike(void);
void BallUpdateGarlicSplit(void);
void RecordBallPositionHistory(void);
void BallFlightStep(int mode);
void RefineThrowArrivalFrames(void);
void BallFollowFielderHand(void);
s32 BallFindNearestPathFrame(struct _VecXYZ* out, s32 count, s32 step, f32 x, f32 z);
void CheckFoulBallCall(void);
void ClassifyHitByDirectionAndRange(void);
void BallClassifyHitZone(void);
void BallUpdateTrail(void);
void estimateAndSetFutureCoords(int);
void UpdateBallGroundSpeed(void);
void ApplyBallDrag(void);
void BallTracePathCollision(BOOL fromPitcher);
void BallUpdateDerivedState(void);
void BallStartHitFlight(void);
void BallInit(void);
void BallReset(void);
void BallResetForHalfInning(void);
void ResetBallPositionAndMotion(void);
void BallInitForMatch(void);
void StepBallRandomSeeds(void);
void ReseedBallRandomIntsForPitch(void);
void ReseedBallRandomInts(void);
void ballPhysica(void);

#endif // !__GAME_BALL_PHYSICS_H_
