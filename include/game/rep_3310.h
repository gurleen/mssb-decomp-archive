#ifndef __GAME_rep_3310_H_
#define __GAME_rep_3310_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct UnkObj3310;
struct sHdr;

void fn_3_11669C(void);
void fn_3_1166CC(void);
void fn_3_11678C(void);
void PiranhaPanicPlantModelsInit(void);
void WallBallHideProps(void);
void PitchLauncherHide(void);
void MinigamePropModelsResultUpdate(void);
void fn_3_11741C(s32 i);
void fn_3_117494(void);
void StarDashLightDraw(s32 i);
void StarDashLightModelsUpdate(void);
void StarDashCentreModelUpdate(void);
void StarDashHazardDraw(s32 i);
void StarDashHazardModelUpdate(void);
void fn_3_1180A4(void);
void StarDashStarModelsUpdate(void);
void PiranhaPanicPlantMouthPos(s32 i, Vec* out);
void fn_3_1183FC(void);
void fn_3_118508(void);
void fn_3_118614(void);
void MinigameGroundMarkerModelsUpdate(void);
void fn_3_11881C(s32 i);
void fn_3_11887C(void);
void PiranhaPanicPlantApplyTexture(s32 i);
void PiranhaPanicPlantSetAnim(s32 i, s32 anim, s32 frame, s32 duration, u8 loop);
void PiranhaPanicPlantAnimStep(s32 i);
void PiranhaPanicPlantModelsUpdate(void);
void PiranhaPanicObjApplyTevHook(s32 i);
void PiranhaPanicObjApplyTexture(s32 i);
void PiranhaPanicObjModelsUpdate(void);
f32 GetMinigameMarkerScale(u8 index);
void fn_3_119878(void);
void ChainChompSprintItemModelsUpdate(void);
void BarrelBatterLauncherSetAnim(void);
void BarrelBatterModelResetAnim(s32 i);
f32 GetMinigameModelScale(void);
void BarrelBatterLauncherUpdate(void);
void BarrelBatterBarrelBlinkTexture(s32 i);
void BarrelBatterBarrelApplyTexture(s32 i);
void BarrelBatterBarrelModelsUpdate(void);
void fn_3_11A20C(void);
void WallBallPickupModelsUpdate(void);
u32 ModelAnimFramesLeft(s32 i);
void WallBallObjSetAnim(s32 i, u16 frame);
void WallBallObjModelsUpdate(void);
void PitchLauncherApplyRecoil(struct UnkObj3310* obj, s32 id);
void PitchLauncherUpdate(void);
void MinigamePropModelsUpdate(void);
void PiranhaPanicPropModelsCreate(void);
void StarDashPropModelsCreate(void);
void ChainChompSprintPropModelsCreate(void);
void BarrelBatterPropModelsCreate(void);
void WallBallPropModelsCreate(void);
void BobombDerbyPropModelsCreate(void);
void MinigameFreeStadiumAndSound(void);
void MinigameFreeScene(void);
void MinigamePropModelsCreate(void);
void GameSceneCreateActorRange(s32 model, s32 first, s32 count, void* anim, struct sHdr* skin);

#endif // !__GAME_rep_3310_H_
