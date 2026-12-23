#ifndef __GAME_FIELDING_EFFECTS_H_
#define __GAME_FIELDING_EFFECTS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct ObjEffectPlayer;

void WallBallSpawnFlowFx(Vec* src);
void CatchEffectTask(void);
void SpawnCatchEffect(void);
void CatchEffectSpawnFlow(void);
void ObjEffectSpawnAtJoint(struct ObjEffectPlayer* player, s8 id);
void MagicalCatchEffectTask(void);
void BallDashEffectTask(void);
void ObjEffectTask(void);
void BodyCheckEffectTask(void);
void TongueSuctionCatchEffectTask(void);
void SuperCatchEffectTask(void);
void LaserThrowEffectTask(void);
void SlidingCatchEffectTask(void);
void WallClamberEffectTask(void);
void WallJumpEffectTask(void);
void SpawnObjEffectTask(struct ObjEffectPlayer* player, s8 type);

#endif // !__GAME_FIELDING_EFFECTS_H_
