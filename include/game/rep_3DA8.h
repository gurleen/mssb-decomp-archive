#ifndef __GAME_rep_3DA8_H_
#define __GAME_rep_3DA8_H_

#include "mssbTypes.h"

void StarMissionEvent(s32 event, s32 player);
void StarMissionCheckPitchEvents(void);
void StarMissionCheckAtBatEvents(s32 result, s32 streak);
void StarMissionCheckGameEndEvents(void);
void StarMissionRaiseRosterBests(void);
BOOL fn_3_163948(void);
BOOL fn_3_163A7C(void);
BOOL fn_3_163BD4(void);
void fn_3_163D34(void);
void fn_3_163E94(void);
void fn_3_16440C(void);
void fn_3_164554(void);
void fn_3_164664(void);
void StarMissionCheckPlayEnd(void);
void fn_3_1658F0(void);
void fn_3_165978(void);
void fn_3_16598C(void);
BOOL fn_3_1659A0(s32 type);
BOOL fn_3_165D24(void);
void PracticeLauncherModelUpdate(void);

#endif // !__GAME_rep_3DA8_H_
