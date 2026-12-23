#ifndef __STATIC_STATIC_800638CC_H_
#define __STATIC_STATIC_800638CC_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

void ClearAllContactSlots(void);
void ClearContactSlot(s8 index);
s32 ContactTestPlayer(s8 fielder, Vec* pos, Vec* prev);
void SpawnBallImpactRing(Vec* pos, Vec* vel);
void SpawnBallImpactEffect(Vec* pos, u8 glow, f32 size, f32 spread);

#endif // !__STATIC_STATIC_800638CC_H_
