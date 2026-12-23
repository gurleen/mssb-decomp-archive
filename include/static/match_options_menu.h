#ifndef __STATIC_MATCH_OPTIONS_MENU_H_
#define __STATIC_MATCH_OPTIONS_MENU_H_

#include "mssbTypes.h"

void MatchOptionsCommit(void);
void MatchOptionsControlPageInput(u8 team);
void MatchOptionsGamePageInput(u8 team);
void MatchOptionsLoad(void);
void MatchOptionsOpen(void);
void MatchOptionsEmptyPlayerLoop(void);
void MatchOptionsChangeValue(u8 dir, u8 team);
void ResetMatchOptions(void);

#endif // !__STATIC_MATCH_OPTIONS_MENU_H_
