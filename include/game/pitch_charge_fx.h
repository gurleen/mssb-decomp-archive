#ifndef __GAME_PITCH_CHARGE_FX_H_
#define __GAME_PITCH_CHARGE_FX_H_

#include "mssbTypes.h"

struct ChargePitchFxDrawNode;

void ChargePitchFxStopAll(void);
void ChargePitchFxDraw(struct ChargePitchFxDrawNode* draw);
void ChargePitchFxTask(void);
void ChargePitchFxStart(void);
void StadiumFxStarPitchFlashGuarded(s32 idx, u8 starPitchType, s32 windup);
void StadiumFxStarSwingStopGuarded(s32 idx, s32 arg1);
void StadiumFxStarSwingUpdateGuarded(s32 idx, s32 windup, f32 proportion);
void StadiumFxStarSwingClaimGuarded(s32 idx, u8 starPitchType);

#endif // !__GAME_PITCH_CHARGE_FX_H_
