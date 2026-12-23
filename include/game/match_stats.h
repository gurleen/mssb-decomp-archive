#ifndef __GAME_MATCH_STATS_H_
#define __GAME_MATCH_STATS_H_

#include "game/scoreboard.h"

void StatsPickMvp(void);
void StatsPickWinningPitcher(void);
void StatsRecordGameEnd(void);
void StatsRecordStealsAndRuns(void);
void StatsRecordHomeRunHitter(void);
void StatsRecordAtBatResult(s32 rosterID, s32 result, s16 fielder, s32 streak);
void StatsFinishAtBat(void);
void StatsMarkThrowForError(s32 fielder);
void StatsJudgeErrors(void);
void StatsResolveFieldersChoice(void);
void StatsCheckThrowForFieldersChoice(void);
void StatsJudgeSacrificeFly(void);
void StatsJudgeSacrificeBunt(void);
void StatsUpdateHitBases(void);
void StatsJudgeBatterHit(void);
void StatsTrackDoublePlay(void);
void StatsUpdateLivePlay(void);
void StatsCheckSaveSituation(void);
void StatsUpdatePitcherDecisions(void);
void StatsAdjustPitcherStamina(int arg0);
void StatsCountPitch(void);
void StatsRecordBattery(int countAppearance);
void StatsRecordPitcherPositions(void);
int StatsGetPlateAppearanceIndex(void);
void fn_3_7AEE8(void);
void StatsSnapshotBaseRunnersDuplicate(void);
void StatsSnapshotBaseRunners(void);
void StatsBeginAtBat(void);
void StatsBeginHalfInning(void);
void StatsResetMatch(void);
struct PlayerGameStats* StatsCurrentBatterEntry(void);
struct PitcherGameStats* StatsCurrentPitcherEntry(void);
void ReplayRequestDuplicate(void);
void ReplayRequest(void);
void ReplayDecideKind(void);
void fn_3_7C190(void);
BOOL ReplayCheckSkip(void);

#endif // !__GAME_MATCH_STATS_H_
