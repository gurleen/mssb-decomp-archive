#ifndef __GAME_PRACTICE_MODE_H_
#define __GAME_PRACTICE_MODE_H_

#include "mssbTypes.h"

void PracticeSetupSceneState(void);
void PracticePlaceRunners(void);
void BeginExitToMenu(void);
void SetTutorialState(int state);
void SetPracticeState(int state);
void SetSecondaryGameMode(int mode);
BOOL PracticeLoadCharSounds(void);
void PracticeInitSession(void);
void RosterSetCharacter(int team, int slot, int charID, int handedness);
void PracticeSetupTeams(void);
void GameLoadStep(void);
void PracticeTick(void);

#endif // !__GAME_PRACTICE_MODE_H_
