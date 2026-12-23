#ifndef __GAME_WINNER_SPOTLIGHT_H_
#define __GAME_WINNER_SPOTLIGHT_H_

#include "mssbTypes.h"

void FillScreenDepth(BOOL arg0);
void WinnerSpotlightStop(void);
void WinnerSpotlightShowBeams(void);
void WinnerSpotlightFadeTask(void);
void WinnerSpotlightStart(s32 count, s32* ids);
void WinnerSpotlightQueueDraw(s32 count, ...);
void WinnerSpotlightDraw(void* arg);

#endif // !__GAME_WINNER_SPOTLIGHT_H_
