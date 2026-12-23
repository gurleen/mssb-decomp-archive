#ifndef __GAME_BASERUNNING_H_
#define __GAME_BASERUNNING_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

void MinigameRunnerReturnToPath(int player);
void MinigameRunnerUpdateKnockback(int player);
void MinigameRunnerStartKnockback(int player);
void RunnerMinigameReadInput(int player);
void RunnerMinigameReadInputIfLive(int player);
void RunnersUpdateMinigame(void);
void RunnersReadBaserunningInput(void);
void RunnersReadStealInput(void);
void RunnerCheckRunToDugout(int runner);
int RunnerCheckRoundBase(int runner);
int BatterRunnerCheckOverrunFirst(void);
int RunnerCheckBodyCheck(int runner);
void RunnerUpdateRunningDecisions(int runner);
int RunnerForcedRunCommand(int runner);
void RunnerApplyRunCommand(int runner);
void RunnerSetDesiredDirection(int runner, int direction);
void RunnerGetPathPoint(VecXYZ* out, f32 pos, f32 t);
void GetPointBetweenBases(VecXYZ* out, int from, int to, f32 t);
void RunnerUpdatePathPosition(int runner);
void RunnerSetBase(int runner, int base);
void RunnerCheckReachedBase(int runner);
void RunnerStopOnBase(int runner);
void RunnerUpdateLeadoff(int runner);
int RunnerUpdateOverrunBase(int runner);
int RunnerUpdateOverrunFirst(int runner);
void RunnerUpdateBaseAction(int runner);
void RunnerUpdateSpeed(int runner);
void RunnerCalcFramesToBases(int runner, s16* framesBack, s16* framesForward);
void RunnerUpdateBaselineProgress(int runner);
void RunnerUpdateStep(int runner);
void RunnersUpdateMashInput(void);
void RunnerAIUpdateDuringPlay(void);
int RunnerAIDecideOnStoppedBall(int runner, int frame);
int RunnerAIDecideDuringThrow(int runner);
int RunnerAIDecideWithBallHeld(int runner);
int RunnerAIDecideOnLooseBall(int runner, int frame);
int RunnerAIDecideOnFlyBall(int runner, int risk);
void RunnerAIUpdatePositionFlag(int runner);
int RunnerAICheckRunnersAhead(int runner, int count, int* decisions);
int RunnerAIReactToBallCarrier(int runner);
void RunnerAICommandDirection(int runner, s32 direction);
void RunnerAIUpdateSteals(void);
void RunnerCommandDirection(int runner, int direction);
int RunnerAIGetEarliestPickupFrames(int* fielderOut);
int RunnerAIRateHitDifficulty(void);
void RunnersUpdateMovementRestrictions(void);
void RunnersEndSteals(void);
void RunnersUpdateSteals(void);
void RunnersUpdateTagType(void);
void RunnersUpdateStamina(void);
void RunnersStorePreviousFrame(void);
void FielderCatchUpdate(void);
void RunnersUpdateBaseFlags(void);
void RunnersUpdateBatterHoldAndVelocity(void);
void RunnersUpdateHeadings(void);
void RunnersUpdateFacing(void);
void RunnersCheckForceOut(void);
void RunnersCheckOuts(void);
void RunnersUpdateScoringEligibility(void);
void RunnersUpdateForceStates(void);
void RunnersUpdateAfterMovement(void);
void RunnerCallOut(int runner);
void RunnersStartOnHit(void);
void RunnersStartOnWalkOrStrikeout(void);
void RunnersClearLeadOff(void);
void RunnersResetState(void);
void RunnerAdvanceBases(int runner, int bases);
void RunnerAssignRosterPlayer(int runner, int rosterID);
void RunnerCarryOverToSlot(int from, int to);
void RunnersSettleOnBases(void);
void RunnersInit(void);
void ResetRunnersToBases(void);
void RunnerPlaceBatterAtPlate(void);
void RunnersPlaceOnBases(void);
void RunnersInitConstants(void);
void RunnersUpdateDuringPlay(void);
void RunnersUpdateDuringPitch(void);
void RunnersUpdate(void);

#endif // !__GAME_BASERUNNING_H_
