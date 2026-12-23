#ifndef __GAME_GAME_LOOP_H_
#define __GAME_GAME_LOOP_H_

#include "mssbTypes.h"

void PracticeSceneLoadTask(void);
void MinigameSceneLoadTask(void);
void GameSceneLoadTask(void);
void ResetCountAndOuts(void);
void SetBattingTeams(int battingInd, int homeTeam, int arg2, int arg3);
void SetGameStatus(u8 status);
void GameExitCleanup(void);
void GameInitMatchState(void);
void GameFrameTick(void);
void GameSceneFinishLoad(void);
void GameSceneBeginLoad(void);
void GameUpdatePause(void);
int GameEndSaveStep(int arg);
void ResetEndGameStage(void);
int ExitMenuPollYesNo(u16 buttons);
void ResetExitMenuTimer(void);

#endif // !__GAME_GAME_LOOP_H_
