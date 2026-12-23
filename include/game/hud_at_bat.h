#ifndef __GAME_HUD_AT_BAT_H_
#define __GAME_HUD_AT_BAT_H_

#include "mssbTypes.h"

struct HudSpriteTask;

void HudBatChargeUpdate(void);
void HudBatChargeCreate(void);
void HudPitchChargeUpdate(void);
void HudPitchChargeCreate(void);
void HudBasesFadeUpdate(void);
void HudBasesCreate(void);
void HudBatterPitcherPanelUpdate(void);
void HudBatterPitcherPanelCreate(void);
void HudScoreDigitsRefresh(struct HudSpriteTask* task);
void HudInningScoreUpdate(void);
void HudInningScoreCreate(void);
void HudCountLampsUpdate(struct HudSpriteTask* task);
void HudCountLampsTick(void);
void HudCountLampsCreate(void);
void HudSpawnAtBatElements(void);
void RecordScoringMilestones(void);

#endif // !__GAME_HUD_AT_BAT_H_
