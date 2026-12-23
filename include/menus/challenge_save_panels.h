#ifndef __MENUS_CHALLENGE_SAVE_PANELS_H_
#define __MENUS_CHALLENGE_SAVE_PANELS_H_

#include "mssbTypes.h"

struct MenuTask0F10;

void ChallengeSaveSlotPanelShowCopiedSlot(struct MenuTask0F10* task);
void ChallengeSaveSlotPanelClearCopySource(struct MenuTask0F10* task);
void ChallengeSaveSlotPanelMarkCopySource(struct MenuTask0F10* task);
void ChallengeSaveSlotPanelMoveCursor(struct MenuTask0F10* task);
void ChallengeSaveSlotPanelRefresh(struct MenuTask0F10* task);
void ChallengeSaveSlotPanelAnimateOut(struct MenuTask0F10* task);
void ChallengeSaveSlotPanelAnimateIn(struct MenuTask0F10* task);
s32 ChallengeSaveFilePanelSelIndex(u8 useSaved);
void ChallengeSaveFilePanelTask(void);
void ChallengeSaveFilePanelCreate(void);
void ChallengeSaveSlotPanelBuild(struct MenuTask0F10* task);
void ChallengeSaveSlotPanelTask(void);
void ChallengeSaveSlotPanelCreate(void);

#endif // !__MENUS_CHALLENGE_SAVE_PANELS_H_
