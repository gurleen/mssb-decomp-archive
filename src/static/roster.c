#include "static/character_stats.h"
#include "static/lineup.h"

// MWCC emits .bss in reverse declaration order.
LineupEntry lbl_80354720[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
CharacterStats inMemRoster[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
LineupEntry lbl_80353B98[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
