#ifndef __GAME_END_GAME_HUD_H_
#define __GAME_END_GAME_HUD_H_

#include "mssbTypes.h"

struct EndGameHudTask;

void EndGameResultBannerTask(void);
void EndGameResultBannerInit(void);
void SlotObjSetStatDigits(struct EndGameHudTask* task, s32 id, s32 value, s32 type);
void BoxScoreFillRows(struct EndGameHudTask* task);
void BoxScoreStep(void);
void BoxScoreCreate(void);
void EndGameMenuTask(void);
void EndGameMenuInit(void);
void EndGamePersistentSpriteTask(void);
void EndGamePersistentSpriteInit(void);
void EndGameHudSequence(void);

#endif // !__GAME_END_GAME_HUD_H_
