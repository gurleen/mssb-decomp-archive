#ifndef __GAME_rep_DB8_H_
#define __GAME_rep_DB8_H_

#include "mssbTypes.h"

void fn_3_5B41C(void);
void SetupNewGame(void);
void ScoreBookUpdate(void);
void ScoreBookStep(void);
void GameExitToMenuStep(void);
u8 GetInningStage(int inning);
void fn_3_5C5C8(void);
void StartLiveBallWithoutHit(int base);
void GameUpdateScoreAfterPlay(int arg);
void GameReloadRunnersStep(void);
void GameTickEndOfGame(void);
void fn_3_5CFD0(void);
void GameCheckEndOfGame(int arg);
void fn_3_5D3FC(void);
void ResetCountAndRunners(void);
void GameTickInningTransition(void);
void fn_3_5D9F8(void);
void GameTickTransition(void);
int GameApplyStrikeoutOrWalk(void);
void AddDeadBallRuns(void);
void GameFinishLivePlay(void);
void GameCheckPlayOver(void);
void GameStartLiveBall(void);
void BallAndRunnersUpdate(void);
void GameFinishAtBat(void);
void GameTickAtBat(void);
void InitPlayersForGame(void);
void GameTickPrepareNextPlay(void);
void ResetPlayersForNewPlay(void);
void GameBeginHalfInning(void);
void GameTickStartMovie(void);
void GameTickLoadGame(void);
void GameResetMatchState(void);
void GameTickMatch(void);

#endif // !__GAME_rep_DB8_H_
