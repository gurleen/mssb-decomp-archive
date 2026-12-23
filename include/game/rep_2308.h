#ifndef __GAME_rep_2308_H_
#define __GAME_rep_2308_H_

#include "mssbTypes.h"

struct Unk2308Draw;

void ChargePitchFxStopAll(void);
void ChargePitchFxDraw(struct Unk2308Draw* draw);
void ChargePitchFxTask(void);
void ChargePitchFxStart(void);
void fn_3_CB1B0(s32 idx, u8 starPitchType, s32 windup);
void StadiumFxStarSwingStopGuarded(s32 idx, s32 arg1);
void StadiumFxStarSwingUpdateGuarded(s32 idx, s32 windup, f32 proportion);
void StadiumFxStarSwingClaimGuarded(s32 idx, u8 starPitchType);

#endif // !__GAME_rep_2308_H_
