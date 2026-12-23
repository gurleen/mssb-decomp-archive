#ifndef __GAME_rep_28A8_H_
#define __GAME_rep_28A8_H_

#include "mssbTypes.h"

extern s16 lbl_3_data_18C48[10];

void fn_3_D8A10(void);
void fn_3_D8CD0(void);
void fn_3_D9868(void);
void fn_3_D9A30(void);
void UpdatePellets(void);
void ToyFieldScatterPellets(s32 count, s32 idx);
void ToyFieldScorePlay(void);
void ToyFieldResolvePlay(void);
void ToyFieldClassifyBallLanding(void);
void ToyFieldPostMenuInput(void);
void ToyFieldPostMenuStep(void);
void ToyFieldPauseInput(void);
void ToyFieldPauseStep(void);
void fn_3_DCED0(void);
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
void fn_3_DE610(void);
void ToyFieldPlayInit(void);
void PickNextPlayerOrder(void);
void ToyFieldPrepareNextPlay(void);
void ToyFieldNextInning(void);
void ToyFieldGameStartStep(void);
void fn_3_DF608(void);
void ToyFieldRestartFromSettings(void);
void ToyFieldWaitModels(void);
void ToyFieldInitMatch(void);
void ToyFieldEnter(void);
void ToyFieldTick(void);

#endif // !__GAME_rep_28A8_H_
