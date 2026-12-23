#ifndef __GAME_MINIGAME_PROP_MODELS_H_
#define __GAME_MINIGAME_PROP_MODELS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct PropModel3310;
struct sHdr;

void PiranhaPanicPlayerPropModelsHide(void);
void MinigameGroundMarkerModelsHide(void);
void PiranhaPanicShowPlantPipesOnly(void);
void PiranhaPanicPlantModelsInit(void);
void WallBallHideProps(void);
void PitchLauncherHide(void);
void MinigamePropModelsResultUpdate(void);
void BonusItemApplyTexture(s32 i);
void StarDashBonusBoxModelUpdate(void);
void StarDashLightDraw(s32 i);
void StarDashLightModelsUpdate(void);
void StarDashCentreModelUpdate(void);
void StarDashHazardDraw(s32 i);
void StarDashHazardModelUpdate(void);
void StarDashBigObjModelUpdate(void);
void StarDashStarModelsUpdate(void);
void PiranhaPanicPlantMouthPos(s32 i, Vec* out);
void PiranhaPanicPlayerPropModelsShow(void);
void PiranhaPanicMarkerSpritesTask(void);
void PiranhaPanicMarkerSpritesInit(void);
void MinigameGroundMarkerModelsUpdate(void);
void PiranhaPanicPipeApplyTexture(s32 i);
void PiranhaPanicPipeModelsUpdate(void);
void PiranhaPanicPlantApplyTexture(s32 i);
void PiranhaPanicPlantSetAnim(s32 i, s32 anim, s32 frame, s32 duration, u8 loop);
void PiranhaPanicPlantAnimStep(s32 i);
void PiranhaPanicPlantModelsUpdate(void);
void PiranhaPanicObjApplyTevHook(s32 i);
void PiranhaPanicObjApplyTexture(s32 i);
void PiranhaPanicObjModelsUpdate(void);
f32 GetMinigameMarkerScale(u8 index);
void ChainChompSprintMushroomModelUpdate(void);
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
void PitchLauncherApplyRecoil(struct PropModel3310* obj, s32 id);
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

#endif // !__GAME_MINIGAME_PROP_MODELS_H_
