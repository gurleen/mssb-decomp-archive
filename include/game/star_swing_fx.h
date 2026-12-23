#ifndef __GAME_STAR_SWING_FX_H_
#define __GAME_STAR_SWING_FX_H_

#include "mssbTypes.h"

struct Rep1F58Effect;

void StadiumFxStarSwingReset(void);
void StadiumFxStarSwingDrawEntry(struct Rep1F58Effect* effect);
void StadiumFxStarSwingDrawTask(void);
void StadiumFxStarSwingDrawStart(s32 idx);
void StadiumFxStartStarSwing(int type, f32 x, f32 y, f32 z);
void StadiumFxStarSwingSetColor(s32 idx, u8 r, u8 g, u8 b, u8 a);
void StadiumFxStarSwingTevHook(void* arg0, s32* tevStage, s32* texCoord, s32* texMap, u8* arg4, u8* arg5);
void StadiumFxStarSwingTexInit(void);
void StadiumFxStarSwingFadeTask(void);
void StadiumFxStarSwingStop(s32 idx, BOOL remove);
void StadiumFxStarSwingUpdate(s32 idx, f32 chargeUp, f32 chargeDown, BOOL full);
void StadiumFxStarSwingClaimSlot(s32 idx);
s32 StadiumFxStarSwingFindSlot(s32 id);

#endif // !__GAME_STAR_SWING_FX_H_
