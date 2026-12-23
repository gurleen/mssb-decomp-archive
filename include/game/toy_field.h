#ifndef __GAME_TOY_FIELD_H_
#define __GAME_TOY_FIELD_H_

#include "mssbTypes.h"

extern s16 lbl_3_data_18C48[10];

void ToyFieldAllSlotsBonusStep(void);
void ToyFieldApplySlotResult(void);
void ToyFieldPickSlotTargets(void);
void ToyFieldRollSlotResult(void);
void UpdatePellets(void);
void ToyFieldScatterPellets(s32 count, s32 idx);
void ToyFieldScorePlay(void);
void ToyFieldResolvePlay(void);
void ToyFieldClassifyBallLanding(void);
void ToyFieldPostMenuInput(void);
void ToyFieldPostMenuStep(void);
void ToyFieldPauseInput(void);
void ToyFieldPauseStep(void);
void ToyFieldPauseDelayStep(void);
void ToyFieldCheckPausePressed(void);
void ToyFieldEndOfGameStep(void);
void ToyFieldInningTransition(void);
void ToyFieldEndPlay(void);
void ToyFieldLiveBallCountdown(void);
void ToyFieldLiveBall(void);
void ToyFieldPlayEndCountdown(void);
void ToyFieldResetField(void);
void ToyFieldAtBat(void);
void ToyFieldAwardPoints(int type);
void MinigameRankPlayers(void);
void ToyFieldTransitionStep(void);
void ToyFieldPlayInit(void);
void PickNextPlayerOrder(void);
void ToyFieldPrepareNextPlay(void);
void ToyFieldNextInning(void);
void ToyFieldGameStartStep(void);
void ToyFieldSetupPlayersFromSettings(void);
void ToyFieldRestartFromSettings(void);
void ToyFieldWaitModels(void);
void ToyFieldInitMatch(void);
void ToyFieldEnter(void);
void ToyFieldTick(void);

#endif // !__GAME_TOY_FIELD_H_
