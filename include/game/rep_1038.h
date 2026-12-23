#ifndef __GAME_rep_1038_H_
#define __GAME_rep_1038_H_

#include "mssbTypes.h"

BOOL LoadChampionshipModels(void);
BOOL LoadMvpModel(void);
void ModelsUpdateShadowModes(void);
void ReleaseRunnerModels(void);
BOOL LoadRunnerModels(void);
BOOL LoadFieldingTeamModels(void);
void fn_3_6BEA4(void);
void fn_3_6C000(void);
void GameSceneClearPlayState(void);
void fn_3_6C108(void);
void ClearThreeOutCallFlag(void);
void GameSceneInitRuntime(void);
void GameSceneFrameUpdate(void);

#endif // !__GAME_rep_1038_H_
