#ifndef __GAME_rep_3E58_H_
#define __GAME_rep_3E58_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct UnkPlayer3E58;

void WallBallSpawnFlowFx(Vec* src);
void CatchEffectTask(void);
void SpawnCatchEffect(void);
void CatchEffectSpawnFlow(void);
void ObjEffectSpawnAtJoint(struct UnkPlayer3E58* player, s8 id);
void fn_3_166D40(void);
void fn_3_166E04(void);
void ObjEffectTask(void);
void fn_3_167178(void);
void fn_3_1674D0(void);
void fn_3_1678A8(void);
void fn_3_167CC4(void);
void fn_3_167D4C(void);
void fn_3_167F14(void);
void fn_3_1680D4(void);
void SpawnObjEffectTask(struct UnkPlayer3E58* player, s8 type);

#endif // !__GAME_rep_3E58_H_
