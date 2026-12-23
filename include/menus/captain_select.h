#ifndef __MENUS_CAPTAIN_SELECT_H_
#define __MENUS_CAPTAIN_SELECT_H_

#include "mssbTypes.h"

void CaptainSelectCopyPicksToRoster(void);
void CaptainSelectResetPadStep(void);
void CaptainSelectAssignPorts(void);
void TeamSelectFindCaptain(void);
void CaptainSelectInit(void);
void ModeSelectSaveHeapBounds(void);
void CaptainSelectSaveHeapBounds(void);
void CaptainSelectClearPickState(void);
void CaptainSelectCheckDone(void);
void CaptainSelectPollPads(void);
void CaptainSelectAdvanceIdleTimer(void);
void CaptainSelectSetup(void);
void CaptainSelectStep(void);

#endif // !__MENUS_CAPTAIN_SELECT_H_
