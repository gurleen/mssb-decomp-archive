#ifndef __GAME_PRACTICE_HUD_H_
#define __GAME_PRACTICE_HUD_H_

#include "mssbTypes.h"

struct PracticeHudTask;

void PracticeTipWindowTask(void);
void PracticeTipWindowInit(void);
void PracticeClearBannerTask(void);
void PracticeClearBannerInit(void);
void PracticeCounterDigitsUpdate(struct PracticeHudTask* task);
void PracticeCounterIconsTask(void);
void PracticeCounterIconsInit(void);
void PracticeGoalHudSpawnCheck(void);
void PracticeDiagramTextTask(void);
void PracticeDiagramTextInit(void);
void PracticeDiagramTextSpawnCheck(void);
void PracticeCharPanelTask(void);
void PracticeCharPanelInit(void);
void PracticeLessonMenuTask(void);
void PracticeLessonMenuInit(void);
void PracticeTypeMenuTask(void);
void PracticeTypeMenuInit(void);
void PracticeHudMenuUpdate(void);
void PracticeHudCreateElements(void);
void PracticeHudUpdate(void);

#endif // !__GAME_PRACTICE_HUD_H_
