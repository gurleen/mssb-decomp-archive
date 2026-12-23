#ifndef __MENUS_MENUS_MAIN_H_
#define __MENUS_MENUS_MAIN_H_

#include "mssbTypes.h"

struct MenusLoadQueue;

void MenuDrawSetAlphaTest(void);
void MenuDrawQueueAlphaTest(void);
void _epilog(void);
void _prolog(void);
void MenuPadLatchClearTask(void);
void MenuPadLatchTask(void);
s32 MenuPadButtonToCode(u8 port, u8 kind, u16 mask);
void fn_2_2D8(void);
void MenusQueueFreeAram(void);
void MenusQueueStadiumLoad(void);
void MenusLoadQueueTask(void);
BOOL MenusLoadQueuePush(struct MenusLoadQueue* queue, s8 command);
s8 MenusLoadQueuePop(struct MenusLoadQueue* queue);
void MenusBootLoadTask(void);
void MenusMaskRefusedPads(void);
void MenusEntryTask(void);
void MenusMainTask(void);
void MenusPhaseExitWatchTask(void);
void MenusSelectEntryState(void);
void MenusStartPadLatchTasks(void);

#endif // !__MENUS_MENUS_MAIN_H_
