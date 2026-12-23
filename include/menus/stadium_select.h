#ifndef __MENUS_STADIUM_SELECT_H_
#define __MENUS_STADIUM_SELECT_H_

#include "mssbTypes.h"

struct SpaniTask;

BOOL SpriteSwitchAnimAtSegmentEnd(struct SpaniTask* task, s32 slot, s32 index, const u16* frames, u16 value);
void StadiumSelectPadInput(u8 port);
void StadiumSelectStep(void);

#endif // !__MENUS_STADIUM_SELECT_H_
