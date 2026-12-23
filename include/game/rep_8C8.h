#ifndef __GAME_rep_8C8_H_
#define __GAME_rep_8C8_H_

#include "mssbTypes.h"

void BatterAIDecideBunt(void);
void BatterAIDecideSteal(void);
BOOL fn_3_1E724(void);
BOOL BatterAITrackPitch(void);
void BatterAIPlanSwing(void);
BOOL BatterAIShouldSwing(void);
void BatterAIPickBoxPosition(void);
void BatterAIGuessPitchZone(void);
void BatterAIUpdatePitchTracking(void);
void BatterAIMoveInBox(void);
void batterAIControlled(void);
void AiRecordPitchInfo(void);
void BatterAICheckPitchGuess(void);
void BatterAIGuessPitch(void);
void BatterAIChooseSwingType(void);
void BatterAIReset(void);
void AiResetLastPitchMemory(void);
void fn_3_20AE0(void);
BOOL PitcherAIChoosePickoffBase(void);
void PitcherAIDecidePickoff(void);

#endif // !__GAME_rep_8C8_H_
