#ifndef __STATIC_ORDERCHANGE_H_
#define __STATIC_ORDERCHANGE_H_

#include "mssbTypes.h"

struct SpaniTask;
struct DebugMenu;

s32 FindBattingSlotByPosition(u8 team, s32 charId);
void transferStatsToInMemRoster(u8 team);
s32 RandRangeInclusive(s32 min, s32 max);
void sndFXRelated(u16 id);
void MenuSetState(u16 scene);
s32 SlotObjStopPastFrame(struct SpaniTask* group, s32 index, s32 frame);
s32 SlotObjStopAtFrame(struct SpaniTask* group, s32 index, s32 frame);
void challengeStarMenu(void);
void starMenuCursor(void);
void OrderChangeCursorPosition(u8 dir, u8 player);
void OrderChangeCursorVertical(u8 dir, u8 player);
void OrderChangeInput(s32 team);
u8 OrderChangeSwapBatter(u8 mode, u8 player);
void PauseMenuSelectionInit(void);
void pauseMenuSelection(void);
void OpenPauseMenuSelection(s32 priority, s8 team, u8 player);
void OrderChangeMenuStep(void);
s32 DebugValueMenuInput(struct DebugMenu* menu, u16 held, u16 pressed, u16 repeat, u8 trigger);
void DebugValueMenuDraw(struct DebugMenu* menu);

#endif // !__STATIC_ORDERCHANGE_H_
