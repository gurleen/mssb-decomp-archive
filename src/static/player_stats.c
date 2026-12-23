#include "game/scoreboard.h"

// MWCC places these objects in .bss in reverse declaration order.
// replay copies the player and pitcher tables into ReplayState.
GameScoreboard lbl_80353A90;
PlayerGameStats lbl_803537E4[2][9];
PitcherGameStats lbl_803535C8[2][9];
AtBatRecord lbl_803532A8[2][100];
LineupRecord lbl_80353260[2][9];
