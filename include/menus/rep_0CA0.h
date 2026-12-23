#ifndef __MENUS_rep_0CA0_H_
#define __MENUS_rep_0CA0_H_

#include "mssbTypes.h"

struct UnkTask0CA0;

void ChallengeLevelPanelTask(void);
void ChallengeLevelPanelInit(void);
void ChallengeLevelShowPanel(void);
void StadiumPanelStepRequestClose(struct UnkTask0CA0* task);
void StadiumPanelStepSlideIn26(struct UnkTask0CA0* task);
void StadiumPanelStepSlideIn25(struct UnkTask0CA0* task);
void StadiumPanelStepSelectLevel(struct UnkTask0CA0* task, s32 sel);
void StadiumPanelStepClose(struct UnkTask0CA0* task);
void StadiumPanelStepOpen(struct UnkTask0CA0* task);
void StadiumPanelTask(void);
void StadiumPanelTaskInit(void);
void StadiumSelectShowPanel(void);
void fn_2_8515C(void);
void TwoPagePromptCountdownTask(void);
void TwoPagePromptStepTask(void);
BOOL TwoPagePromptHandleInput(u16 held, u16 pressed, u16 repeat);

#endif // !__MENUS_rep_0CA0_H_
