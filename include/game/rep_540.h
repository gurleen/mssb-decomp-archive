#ifndef __GAME_rep_540_H_
#define __GAME_rep_540_H_

#include "mssbTypes.h"

void fn_3_6530(void);
void SetBallHeldIfThrown(void);
void fn_3_65C8(void);
void ReleaseBallFromPlant(void);
void BallCaughtByPlant(void);
void BallHandleCollisionResult(void);
void BallCollideAndBounce(void);
void BallCalcBounceVelocity(f32* speed, int frames, u8* stopped, BOOL noKnockout);
void fn_3_904C(void);
void BallHandleWallBounce(int collision);
void BallHandleLaterBounce(void);
void BallHandleFirstBounce(void);
void fn_3_9B74(void);
f32 DistToBallPath(f32 x, f32 z);
void fn_3_9E18(void);
void fn_3_9E84(void);
void fn_3_9FA4(void);
void BallDeadFoulStrike(void);
void CountFoulStrike(void);
void BallUpdateGarlicSplit(void);
void fn_3_A83C(void);
void BallFlightStep(int mode);
void fn_3_B440(void);
void BallFollowFielderHand(void);
s32 BallFindNearestPathFrame(struct _VecXYZ* out, s32 count, s32 step, f32 x, f32 z);
void fn_3_BC54(void);
void fn_3_BD78(void);
void BallClassifyHitZone(void);
void BallUpdateTrail(void);
void estimateAndSetFutureCoords(int);
void fn_3_D9EC(void);
void ApplyBallDrag(void);
void BallTracePathCollision(BOOL fromPitcher);
void BallUpdateDerivedState(void);
void BallStartHitFlight(void);
void BallInit(void);
void BallReset(void);
void BallResetForHalfInning(void);
void fn_3_F9F8(void);
void BallInitForMatch(void);
void StepBallRandomSeeds(void);
void fn_3_FF98(void);
void ReseedBallRandomInts(void);
void ballPhysica(void);

#endif // !__GAME_rep_540_H_
