#ifndef __GAME_PITCH_FX_H_
#define __GAME_PITCH_FX_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

void PitchFxUpdateTargets(BOOL which);
void PitchFxSpawn(BOOL which);
void PitchFxShortenHitOrbit(void);
s32 PitchFxGetHitOrbitFrames(void);
void PitchPathApplyCurve(Vec* pos, Vec* vel, Vec* accel, BOOL curve);

#endif // !__GAME_PITCH_FX_H_
