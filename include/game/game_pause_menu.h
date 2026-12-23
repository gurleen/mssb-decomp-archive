#ifndef __GAME_GAME_PAUSE_MENU_H_
#define __GAME_GAME_PAUSE_MENU_H_

#include "mssbTypes.h"

void PauseMenuPageViewInput(void);
void PauseMenuPageViewStep(void);
void PauseMenuControlOptionsInput(void);
void PauseMenuControlOptionsStep(int arg0);
void PauseMenuApplyLineupChanges(void);
void PauseMenuTeamScreenInput(void);
void PauseMenuTeamScreenStep(void);
void PauseMenuChangePitcherStep(void);
void PauseMenuFieldingMenuInput(void);
void PauseMenuFieldingMenuStep(void);
void PauseMenuResumePlay(void);
void PauseMenuBattingMenuInput(void);
void PauseMenuBattingMenuStep(void);
void PauseMenuResetBatterySwap(void);
void PauseMenuOpenStep(void);
void PauseMenuLoadNewBattery(void);
void GameTickPauseMenu(void);
void PauseMenuWaitToOpen(void);
void PauseMenuCheckStart(void);
s32 PauseMenuSimulateButtonPress(u16 buttons);
void PauseMenuSetState(u8);
void PauseMenuClearState(void);

#endif // !__GAME_GAME_PAUSE_MENU_H_
