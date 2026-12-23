#ifndef __GAME_TOY_FIELD_HUD_H_
#define __GAME_TOY_FIELD_HUD_H_

#include "mssbTypes.h"

void GrandPrixStandingsTask(void);
void MinigameHudEdgeMarkersTask(void);
void MinigameHudEdgeMarkersCreate(void);
void MinigameResultRanksTask(void);
void ToyFieldPointChangeTask(void);
void ToyFieldPlayResultsTask(void);
u32 ToyFieldResultsHudShouldClose(void);
void MinigameHudScoreTask(void);
u32 ToyFieldScoreHudShouldClose(void);
void ToyFieldSlotsTask(void);
void ToyFieldSlotsTakeFromOneTask(void);
void ToyFieldSlotsSwapPointsTask(void);
void ToyFieldSlotsCollectFromAllTask(void);
void ToyFieldRunsBannerUpdate(void);
void ToyFieldRunsBannerCreate(void);
void ToyFieldAllSlotsBannerUpdate(void);
void ToyFieldAllSlotsBannerCreate(void);
void ToyFieldMultiplierBannerUpdate(void);
void ToyFieldMultiplierBannerCreate(void);
void ToyFieldTurnCounterUpdate(void);
void ToyFieldTurnCounterCreate(void);
void ToyFieldResultBannerUpdate(void);
void ToyFieldResultBannerCreate(void);
void ToyFieldHudFadeUpdate(void);
void ToyFieldHudMenuUpdate(void);
void ToyFieldHudUpdate(void);

#endif // !__GAME_TOY_FIELD_HUD_H_
