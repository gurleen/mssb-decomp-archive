#ifndef __GAME_rep_12D0_H_
#define __GAME_rep_12D0_H_

#include "game/scoreboard.h"

void StatsPickMvp(void);
void fn_3_76174(void);
void StatsRecordGameEnd(void);
void fn_3_76A9C(void);
void fn_3_76C78(void);
void StatsRecordAtBatResult(s32 rosterID, s32 result, s16 fielder, s32 streak);
void StatsFinishAtBat(void);
void fn_3_78574(s32 fielder);
void fn_3_78730(void);
void fn_3_78AC4(void);
void fn_3_79040(void);
void fn_3_79338(void);
void fn_3_79414(void);
void fn_3_795A8(void);
void fn_3_7976C(void);
void fn_3_79A00(void);
void StatsUpdateLivePlay(void);
void fn_3_79DD4(void);
void fn_3_79EF4(void);
void StatsAdjustPitcherStamina(int arg0);
void StatsCountPitch(void);
void fn_3_7AB78(int countAppearance);
void fn_3_7AD68(void);
int fn_3_7AEA8(void);
void fn_3_7AEE8(void);
void fn_3_7AEEC(void);
void fn_3_7AF68(void);
void StatsBeginAtBat(void);
void StatsBeginHalfInning(void);
void StatsResetMatch(void);
struct Unk12D0PlayerStats* StatsCurrentBatterEntry(void);
struct Unk12D0PitcherStats* StatsCurrentPitcherEntry(void);
void fn_3_7BBF8(void);
void fn_3_7BC0C(void);
void ReplayDecideKind(void);
void fn_3_7C190(void);
BOOL ReplayCheckSkip(void);

#endif // !__GAME_rep_12D0_H_
