#ifndef __GAME_PLAYER_CONSTANTS_H_
#define __GAME_PLAYER_CONSTANTS_H_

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
void InitTeamLineupsAndStatBoosts(void);

#endif // !__GAME_PLAYER_CONSTANTS_H_
