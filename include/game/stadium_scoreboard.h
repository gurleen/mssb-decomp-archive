#ifndef __GAME_STADIUM_SCOREBOARD_H_
#define __GAME_STADIUM_SCOREBOARD_H_

#include "mssbTypes.h"

void StadiumScoreboardDrawDigit(s32 digit, f32 x, f32 y);
void StadiumScoreboardSetupGX(void);
void StadiumScoreboardDrawField(u8 idx);
void StadiumScoreboardDraw(void);
void StadiumScoreboardLatchValues(void);
void StadiumScoreboardTask(void);
void StadiumScoreboardSetTexture(u16* arg0, s32 arg1);
void StadiumScoreboardRequestStop(void);
void StadiumScoreboardInit(u16* arg0, s32 arg1);

#endif // !__GAME_STADIUM_SCOREBOARD_H_
