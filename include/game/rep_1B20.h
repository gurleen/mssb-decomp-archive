#ifndef __GAME_rep_1B20_H_
#define __GAME_rep_1B20_H_

#include "mssbTypes.h"

int PracticeTipUpdate(void);
void PracticeShowTip(int level, int arg1);
void PracticeRunInstructionScript(void);
int PracticeSkipInstructionStep(void);
void PracticeInstructionUpdate(void);
void PracticeClearInputSlots(void);
void PracticeResetInstruction(void);
void fn_3_B28A8(void);
void PracticePauseInput(void);
void BetweenGamesMenuStep(void);
void PracticeOpenPause(void);
int PracticeCheckStartPause(void);
void PostGameMenuInput(void);
void PostGameMenuStep(void);
void PracticeResetPause(void);

#endif // !__GAME_rep_1B20_H_
