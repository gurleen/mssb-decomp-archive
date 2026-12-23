#ifndef __GAME_rep_1770_H_
#define __GAME_rep_1770_H_

#include "mssbTypes.h"

struct UnkTask1770;

void HudBatChargeUpdate(void);
void HudBatChargeCreate(void);
void HudPitchChargeUpdate(void);
void HudPitchChargeCreate(void);
void HudBasesFadeUpdate(void);
void HudBasesCreate(void);
void fn_3_99E10(void);
void HudBatterPitcherPanelCreate(void);
void HudScoreDigitsRefresh(struct UnkTask1770* task);
void HudInningScoreUpdate(void);
void HudInningScoreCreate(void);
void HudCountLampsUpdate(struct UnkTask1770* task);
void HudCountLampsTick(void);
void HudCountLampsCreate(void);
void HudSpawnAtBatElements(void);
void fn_3_9C794(void);

#endif // !__GAME_rep_1770_H_
