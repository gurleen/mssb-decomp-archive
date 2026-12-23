#ifndef __GAME_HUD_ELEMENTS_H_
#define __GAME_HUD_ELEMENTS_H_

#include "mssbTypes.h"

struct HudSpriteTask;

void BallPopupsUpdate(void);
void BallPopupsCreate(void);
void ReplayPendingIconUpdate(void);
void ReplayPendingIconCreate(void);
void ReplayOverlayUpdate(void);
void ReplayOverlayCreate(void);
void DueUpPanelUpdate(void);
void DueUpPanelCreate(void);
void HudLineScoreUpdate(void);
void HudLineScoreCreate(void);
void HudScoreUpdateDigits(struct HudSpriteTask* task);
void HudScoreUpdate(void);
void HudScoreCreate(void);
void HudScoreRefresh(struct HudSpriteTask* task);
void HudScorePopupUpdate(void);
void HudScorePopupCreate(void);
void FinalScorePanelUpdate(void);
void FinalScorePanelCreate(void);
void GameStartMatchupUpdate(void);
void GameStartMatchupCreate(void);
void ChampionshipSpriteUpdate(void);
void ChampionshipSpriteCreate(void);
void ScoutFlagPanelUpdate(void);
void ScoutFlagPanelCreate(void);
void StarMissionIconUpdate(void);
void StarMissionIconCreate(void);
void StarMissionBannerUpdate(void);
void StarMissionBannerCreate(void);
void StarMissionResultUpdate(void);
void StarMissionResultCreate(void);
void ChallengeVsScreenUpdate(void);
void ChallengeVsScreenCreate(void);
void VsScreenUpdate(void);
void VsScreenCreate(void);
void StarChanceBannerUpdate(void);
void StarChanceBannerCreate(void);
void FielderCursorUpdate(void);
void FielderCursorCreate(void);
void HudDiamondUpdate(void);
void HudDiamondCreate(void);
void HudDiamondSpawn(void);
void HudPlayCallUpdate(void);
void HudPlayCallTask(void);
void UpdatePlayCallQueue(void);
void SlotObjSetDigitCell(struct HudSpriteTask* task, s32, s32, s32);
void GameExitUnregisterSpani(void);
void HudMainUpdate(void);
void GameScene_ClearFlags(void);

#endif // !__GAME_HUD_ELEMENTS_H_
