#ifndef __GAME_rep_1188_H_
#define __GAME_rep_1188_H_

#include "mssbTypes.h"

int AdjustPitcherStamina(int team, int rosterID, int delta);
BOOL checkFieldingStat(int team, int rosterID, E(int, FIELDING_ABILITY) ability);
int GetCharChemistry(int team, int charID, int otherCharID);
void setRunnerSpeedConstants(int runnerIdx);
void setInMemRunnerConstants(int rosterID, int runnerIdx);
void setInMemBatterConstants(int rosterID);
u8 StatCurveLookup(u8 value);
void setInMemFielderConstants(int rosterID, int fielderIdx);
void setInMemPitcherConstants(int rosterID);
void fn_3_6EF1C(void);

#endif // !__GAME_rep_1188_H_
