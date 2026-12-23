#ifndef __GAME_rep_1200_H_
#define __GAME_rep_1200_H_

#include "mssbTypes.h"

BOOL PitcherStartLiveBallOnSteal(void);
BOOL PitcherStartLiveBallOnPickoff(void);
BOOL PitcherTryPickoff(void);
void fn_3_6FA28(void);
void StepBallFourBounce(void);
void PitchDeflectOffBatter(void);
void PitcherApplyHitByPitch(void);
void CheckHitByPitch(void);
void PitcherApplyBallStrikeCall(void);
BOOL PitchInStrikeZoneX(f32 x);
void PitchCheckStrikeZoneCross(int which);
int PitchPredictFlight(f32* outX, BOOL curve, f32 targetZ);
void PitchUpdateEggBall(void);
void PitchUpdateBulletLoop(void);
void PitchUpdateParabola(void);
void PitchUpdateHeight(void);
void PitchApplyCurveInput(void);
void PitchUpdateFlight(void);
void PitcherReadCurveInput(void);
void PitchCalcStats(void);
void PitcherReleasePitch(void);
void RunnersAdvanceOnWalk(void);
void RecordStrikeoutOut(void);
void fn_3_73718(void);
void fn_3_7372C(void);
void RecordCalledThirdOut(void);
void PitcherStateAtBatEnded(void);
void PitcherStatePostPitch(void);
void PitcherStateFlight(void);
void PitchInitCurveLimits(void);
void fn_3_740D0(void);
void PitcherUpdateChargePitch(void);
void PitcherMoveOnMound(void);
void PitcherStateReady(void);
void PitcherStateInit(void);
void SetPitcherActionState(u8 state);
BOOL PracticeWaitPitcherLoad(void);
void PitcherInit(void);
void PitcherResetState(BOOL keepAction);
void PitcherLoadCurrent(void);
void fn_3_754B8(void);
void PitcherUpdate(void);

#endif // !__GAME_rep_1200_H_
