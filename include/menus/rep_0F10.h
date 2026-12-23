#ifndef __MENUS_rep_0F10_H_
#define __MENUS_rep_0F10_H_

#include "mssbTypes.h"

struct MenuTask0F10;

void fn_2_87998(struct MenuTask0F10* task);
void fn_2_87FB0(struct MenuTask0F10* task);
void fn_2_88250(struct MenuTask0F10* task);
void fn_2_883C8(struct MenuTask0F10* task);
void fn_2_887F8(struct MenuTask0F10* task);
void fn_2_88D90(struct MenuTask0F10* task);
void fn_2_89038(struct MenuTask0F10* task);
s32 ChallengeSaveFilePanelSelIndex(u8 useSaved);
void ChallengeSaveFilePanelTask(void);
void ChallengeSaveFilePanelCreate(void);
void ChallengeSaveSlotPanelBuild(struct MenuTask0F10* task);
void ChallengeSaveSlotPanelTask(void);
void ChallengeSaveSlotPanelCreate(void);

#endif // !__MENUS_rep_0F10_H_
