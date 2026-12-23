#ifndef __GAME_rep_3BD8_H_
#define __GAME_rep_3BD8_H_

#include "mssbTypes.h"

struct UnkTask3BD8;

void fn_3_15C5F4(void);
void fn_3_15C638(void);
void SlotObjSetStatDigits(struct UnkTask3BD8* task, s32 id, s32 value, s32 type);
void BoxScoreFillRows(struct UnkTask3BD8* task);
void BoxScoreStep(void);
void BoxScoreCreate(void);
void fn_3_15F088(void);
void fn_3_15F220(void);
void fn_3_15F380(void);
void fn_3_15F3C4(void);
void HudInningTransition(void);

#endif // !__GAME_rep_3BD8_H_
