#ifndef __GAME_BATTER_AI_H_
#define __GAME_BATTER_AI_H_

#include "mssbTypes.h"

void BatterAIDecideBunt(void);
void BatterAIDecideSteal(void);
BOOL BatterAIShouldBunt(void);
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
void BatterAIResetBoxTargets(void);
BOOL PitcherAIChoosePickoffBase(void);
void PitcherAIDecidePickoff(void);

#endif // !__GAME_BATTER_AI_H_
