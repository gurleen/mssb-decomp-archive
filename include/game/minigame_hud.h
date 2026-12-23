#ifndef __GAME_MINIGAME_HUD_H_
#define __GAME_MINIGAME_HUD_H_

#include "mssbTypes.h"

struct HudTask3448;

void GameScene_SetupResources(void);
BOOL GameScene_LoadResources(void);
void MinigameRecordCodeTask(void);
void MinigameBuildRecordCode(u8* out, u8* buf, u8 seed, u8 key);
u16 Crc16(u8* data, u32 len);
void GrandPrixHudNextGameUpdate(void);
void GrandPrixNextGameTask(void);
void GrandPrixHudStandingsUpdate(void);
void PiranhaPanicHudScoreTask(void);
void StarDashHudScoreTask(void);
void ChainChompSprintHudMarkersTask(void);
void ChainChompSprintHudScoreTask(void);
void ChainChompSprintSaveScores(void);
void ChainChompSprintAddShownScore(s32 player, BOOL bonus);
void BarrelBatterHudBonusPitchTask(void);
void BarrelBatterHudComboTask(void);
void BarrelBatterHudHitScoreTask(void);
void BarrelBatterHudChargeMeterTask(void);
void WallBallHudBowserPenaltyTask(void);
void WallBallHudPitchPointsTask(void);
s32 WallBallGetPitchPoints(void);
void WallBallHudRoundsLeftTask(void);
void WallBallHudScoreTask(void);
void BobombDerbyHudPitchRouletteTask(void);
void BobombDerbyHudDistanceTask(void);
void BobombDerbyHudPowerTask(void);
void BobombDerbyHudStreakBonusTask(void);
void BobombDerbyHudKingBombBonusTask(void);
void BobombDerbyHudStreakTask(void);
void MinigameHudPlayerMarkersTask(void);
void MinigameHudTimerTask(void);
void MinigameHudRoundTask(void);
void MinigameHudPitchesLeftTask(void);
void MinigameHudTargetScoreTask(void);
u32 MinigameHudShouldClose(void);
u32 SlotObjWaitFrame(struct HudTask3448* task, s32 i, u32 frame);
u32 SlotTaskAnyPlaying(struct HudTask3448* task);
void MinigameLoadingIconTask(void);
void MinigameBannerUpdate(void);
void MinigameBannerTask(void);
void MinigameHowToPlayPageUpdate(void);
void MinigameHowToPlayTask(void);
void MinigameResultTopFiveTask(void);
void MinigameResultRecordsTask(void);
void MinigameHowToPlayTitleUpdate(void);
void MinigameHowToPlayTitleTask(void);
void MinigameOutcomeLabelUpdate(void);
void MinigameOutcomeLabelTask(void);
void GrandPrixHudResultUpdate(void);
void ToyFieldHudResultUpdate(void);
void MinigameSelectListUpdate(void);
void MinigameSelectListTask(void);
void MinigameChallengeLevelSelectUpdate(void);
void MinigameChallengeLevelSelectTask(void);
void MinigameLevelSelectUpdate(void);
void MinigameLevelSelectTask(void);
void MinigameCpuCountSelectUpdate(void);
void MinigameCpuCountSelectTask(void);
void MinigameCharSelectPanelUpdate(void);
void MinigameCharSelectPanelTask(void);
void MinigameSelectInfoPanelUpdate(void);
void MinigameSelectInfoPanelTask(void);
void MinigameMenuHeaderUpdate(void);
void MinigameMenuHeaderTask(void);
void PiranhaPanicHudUpdate(void);
void StarDashHudUpdate(void);
void ChainChompSprintHudUpdate(void);
void BarrelBatterHudUpdate(void);
void WallBallHudUpdate(void);
void BobombDerbyHudUpdate(void);
void MinigameHudMenuUpdate(void);
void MinigameHudUpdate(void);

#endif // !__GAME_MINIGAME_HUD_H_
