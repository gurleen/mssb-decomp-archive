#ifndef __GAME_rep_37A8_H_
#define __GAME_rep_37A8_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"

struct Unk37A8Entry;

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
void fn_3_142DB4(int idx);
void PiranhaPanicSpawnGroundMarker(s32 arg0, int player);
void PiranhaPanicGroundMarkerStep(int idx);
void PiranhaPanicGroundMarkersUpdate(void);
s32 PiranhaPanicPlantPickTarget(struct Unk37A8Entry* entry);
void PiranhaPanicPlantShootStep(s32 idx);
void fn_3_143FAC(int idx);
void PiranhaPanicPlantSetTimer(int idx);
void fn_3_14423C(void);
void PiranhaPanicPlantsUpdate(void);
void PiranhaPanicUpdateCarriedObj(int player);
void PiranhaPanicUpdatePlayerHeight(int player);
void PiranhaPanicMovePlayers(void);
void UpdateThrownBall(int coin);
void fn_3_145AD0(int player);
void fn_3_145B98(void);
void PiranhaPanicBallsUpdate(void);
void PiranhaPanicEndRound(void);
void PiranhaPanicCheckTimeUp(void);
void PiranhaPanicUpdate(void);
void PiranhaPanicPlayInit(void);
void PiranhaPanicStartBannerStep(void);
void PiranhaPanicSetup(void);
void fn_3_1471C0(void);
void PiranhaPanicTick(void);
void fn_3_147358(void);

#endif // !__GAME_rep_37A8_H_
