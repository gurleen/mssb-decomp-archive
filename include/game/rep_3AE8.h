#ifndef __GAME_rep_3AE8_H_
#define __GAME_rep_3AE8_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

void PitchFxUpdateTargets(BOOL which);
void PitchFxSpawn(BOOL which);
void fn_3_15C000(void);
s32 fn_3_15C014(void);
void PitchPathApplyCurve(Vec* pos, Vec* vel, Vec* accel, BOOL curve);

#endif // !__GAME_rep_3AE8_H_
