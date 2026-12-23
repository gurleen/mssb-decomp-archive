#ifndef __STATIC_GAME_RULES_MENU_H_
#define __STATIC_GAME_RULES_MENU_H_

#include "mssbTypes.h"

struct SpaniTask;

void ScreenBannerUpdateLines(struct SpaniTask* task);
void ScreenBannerTaskUpdate(void);
void ScreenBannerTaskInit(void);
void MatchOptionsViewAnimateOptionRow(u8 row, u8 cur, struct SpaniTask* task);
void MatchOptionsViewWaitChangeAnim(void* task, s32 port);
void MatchOptionsViewAnimateChange(struct SpaniTask* task, s32 port);
void MatchOptionsViewShowControlPage(struct SpaniTask* task, s32 port);
void MatchOptionsViewAnimateOpen(struct SpaniTask* task, s32 port);
void MatchOptionsViewTask(void);
void MatchOptionsViewCreate(void);
void MatchOptionsViewOpen(void);

#endif // !__STATIC_GAME_RULES_MENU_H_
