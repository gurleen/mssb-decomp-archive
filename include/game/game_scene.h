#ifndef __GAME_GAME_SCENE_H_
#define __GAME_GAME_SCENE_H_

#include "mssbTypes.h"

BOOL LoadChampionshipModels(void);
BOOL LoadMvpModel(void);
void ModelsUpdateShadowModes(void);
void ReleaseRunnerModels(void);
BOOL LoadRunnerModels(void);
BOOL LoadFieldingTeamModels(void);
void GameSceneUpdateCutsceneActors(void);
void GameSceneShowPracticeCharPreview(void);
void GameSceneClearPlayState(void);
void GameSceneResetPitcherCueFlag(void);
void ClearThreeOutCallFlag(void);
void GameSceneInitRuntime(void);
void GameSceneFrameUpdate(void);

#endif // !__GAME_GAME_SCENE_H_
