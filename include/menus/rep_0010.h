#ifndef __MENUS_rep_0010_H_
#define __MENUS_rep_0010_H_

#include "mssbTypes.h"

struct UnkQueue0010;

void MenuDrawSetAlphaTest(void);
void fn_2_3C(void);
void _epilog(void);
void _prolog(void);
void MenuPadLatchClearTask(void);
void MenuPadLatchTask(void);
s32 MenuPadButtonToCode(u8 port, u8 kind, u16 mask);
void fn_2_2D8(void);
void MenusQueueFreeAram(void);
void MenusQueueStadiumLoad(void);
void MenusLoadQueueTask(void);
BOOL MenusLoadQueuePush(struct UnkQueue0010* queue, s8 command);
s8 MenusLoadQueuePop(struct UnkQueue0010* queue);
void MenusBootLoadTask(void);
void MenusMaskRefusedPads(void);
void MenusEntryTask(void);
void MenusMainTask(void);
void fn_2_940(void);
void MenusSelectEntryState(void);
void MenusStartPadLatchTasks(void);

#endif // !__MENUS_rep_0010_H_
