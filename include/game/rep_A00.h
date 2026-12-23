#ifndef __GAME_rep_A00_H_
#define __GAME_rep_A00_H_

#include "mssbTypes.h"

void fn_3_21C90(void);
void fn_3_21DE4(void);
BOOL fn_3_21F14(void);
BOOL fn_3_2273C(int unused);
BOOL fn_3_2281C(int i);
void CutsceneResetForHalfInning(void);
void fn_3_22944(void);
void fn_3_22948(void);
BOOL fn_3_22A20(void);
int fn_3_22ABC(void);
void fn_3_22C10(void);
void GameTickChampionship(void);
void fn_3_230D4(void);
void GameTickStarChanceVs(void);
void GameTickHomerunLap(void);
void GameTickHomerunEnd(void);
void GameTickBatterCelebration(void);
void fn_3_24598(void);
void CutsceneEnd(void);
void CutsceneUpdateActors(void);
void CutsceneSpawnFielderActor(int id);
void CutsceneSpawnActor(int id, BOOL queue);
void CutsceneBegin(u8 mode);
void fn_3_24EA0(void);
void fn_3_24F20(void);
void fn_3_24F24(int idx);
void CutsceneResetForMatch(void);

#endif // !__GAME_rep_A00_H_
