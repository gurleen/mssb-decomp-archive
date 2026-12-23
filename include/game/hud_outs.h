#ifndef __GAME_HUD_OUTS_H_
#define __GAME_HUD_OUTS_H_

#include "mssbTypes.h"

struct HudOutsTask;

void HudOutsRefresh(struct HudOutsTask* task);
void HudOutsUpdate(void);
void HudOutsCreate(void);

#endif // !__GAME_HUD_OUTS_H_
