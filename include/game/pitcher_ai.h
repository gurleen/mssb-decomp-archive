#ifndef __GAME_PITCHER_AI_H_
#define __GAME_PITCHER_AI_H_

#include "mssbTypes.h"

int PitcherAIGetCurveInput(f32 step);
void PitcherAIMoveOnMound(void);
void PitcherAIPickMoundLocation(void);
void PitcherAIPickPitchLocation(void);
void PitcherAIChoosePitchType(void);
void PitcherAIPlanPitch(void);
void PitcherAIPlanPitchCurve(void);
void PitcherAIReset(void);

#endif // !__GAME_PITCHER_AI_H_
