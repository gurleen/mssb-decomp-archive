#ifndef __MENUS_YD_STEP_H_
#define __MENUS_YD_STEP_H_

#include "mssbTypes.h"

void MenuChildTaskFinishWith(s32 result);
void MenuChildTaskFinish(void);
void MenuStepIdle(void);
void MenuSetState_menus(s32 step);
void RunMenuState(void);
void StepRemovedPanic(void);

#endif // !__MENUS_YD_STEP_H_
