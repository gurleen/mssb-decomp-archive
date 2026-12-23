#ifndef __MENUS_CHALLENGE_MAP_ENTER_H_
#define __MENUS_CHALLENGE_MAP_ENTER_H_

#include "mssbTypes.h"

void ChallengeWaitForConfirmTask(void);
s32 ChallengeCheckJustCleared(void);
void MenuGridResetAllCells(void);
void MapTexturesLoadTask(void);
void MapModelsLoadPhase(void);
void ChallengeMapLoadPanelsTask(void);
void ChallengeMapEnterLoadResumeTask(void);
void ChallengeMapEnterLoadNewTask(void);
void ChallengeMapEnterStep(void);
void ChallengeMapIntroRelease(void);
void MapSceneRelease(void);
void ChallengeMapInitSceneWork(void);
void MapWalkerPeekPos(void);
void MenuGridScanUpperCells(void);

#endif // !__MENUS_CHALLENGE_MAP_ENTER_H_
