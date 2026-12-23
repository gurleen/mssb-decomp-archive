#ifndef __GAME_GAME_FLOW_H_
#define __GAME_GAME_FLOW_H_

#include "mssbTypes.h"

void ChallengeAwardGameCoins(void);
void SetupNewGame(void);
void ScoreBookUpdate(void);
void ScoreBookStep(void);
void GameExitToMenuStep(void);
u8 GetInningStage(int inning);
void ScoreRunnersOnHomeRun(void);
void StartLiveBallWithoutHit(int base);
void GameUpdateScoreAfterPlay(int arg);
void GameReloadRunnersStep(void);
void GameTickEndOfGame(void);
void GameApplyChallengeWin(void);
void GameCheckEndOfGame(int arg);
void GameResetHalfInningState(void);
void ResetCountAndRunners(void);
void GameTickInningTransition(void);
void GameEndHalfInningOrGame(void);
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

#endif // !__GAME_GAME_FLOW_H_
