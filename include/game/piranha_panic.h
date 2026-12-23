#ifndef __GAME_PIRANHA_PANIC_H_
#define __GAME_PIRANHA_PANIC_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"

struct PiranhaPanicPlant;

void PiranhaPanicClearTevHookStep(void);
void PiranhaPanicTevHook(void* arg0, GXTevStageID* stage, GXTexCoordID* coord, GXTexMapID* map, u8* arg4, u8* arg5);
void PiranhaPanicTexAnimate(void);
s32 TiledTexelIndex(int x, int y, s32 width);
void PiranhaPanicTexInit(void);
void PiranhaPanicSetTevHook(void);
void PiranhaPanicAiInput(void);
s32 FramesUntilReach(s8 player);
u8 PiranhaPanicAiDecidePress(s8 player, u8 force);
void PiranhaPanicAiInit(void);
void PiranhaPanicTallyScores(void);
void PiranhaPanicSpawnShotAtPlantTarget(int idx);
void PiranhaPanicSpawnShot(s32 arg0, int player);
void PiranhaPanicShotStep(int idx);
void PiranhaPanicShotsUpdate(void);
s32 PiranhaPanicPlantPickTarget(struct PiranhaPanicPlant* entry);
void PiranhaPanicPlantShootStep(s32 idx);
void PiranhaPanicPlantUpStep(int idx);
void PiranhaPanicPlantSetTimer(int idx);
void PiranhaPanicSpecialPlantUpdate(void);
void PiranhaPanicPlantsUpdate(void);
void PiranhaPanicUpdateCarriedObj(int player);
void PiranhaPanicUpdatePlayerHeight(int player);
void PiranhaPanicMovePlayers(void);
void UpdateThrownBall(int coin);
void PiranhaPanicPlaceQueuedBall(int player);
void PiranhaPanicRefillBallQueues(void);
void PiranhaPanicBallsUpdate(void);
void PiranhaPanicEndRound(void);
void PiranhaPanicCheckTimeUp(void);
void PiranhaPanicUpdate(void);
void PiranhaPanicPlayInit(void);
void PiranhaPanicStartBannerStep(void);
void PiranhaPanicSetup(void);
void PiranhaPanicFrameStub(void);
void PiranhaPanicTick(void);
void ThrownBallTrailFree(void);

#endif // !__GAME_PIRANHA_PANIC_H_
