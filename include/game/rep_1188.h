#ifndef __GAME_rep_1188_H_
#define __GAME_rep_1188_H_

#include "mssbTypes.h"

int fn_3_6D564(int team, int rosterID, int delta);
BOOL checkFieldingStat(int team, int rosterID, E(int, FIELDING_ABILITY) ability);
int fn_3_6D658(int team, int charID, int otherCharID);
void fn_3_6D6D4(int runnerIdx);
void fn_3_6D964(int rosterID, int runnerIdx);
void setInMemBatterConstants(int rosterID);
u8 fn_3_6E1D4(u8 value);
void fn_3_6E24C(int rosterID, int fielderIdx);
void fn_3_6EBB4(int rosterID);
void fn_3_6EF1C(void);

#endif // !__GAME_rep_1188_H_
