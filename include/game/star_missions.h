#ifndef __GAME_STAR_MISSIONS_H_
#define __GAME_STAR_MISSIONS_H_

#include "mssbTypes.h"

void StarMissionEvent(s32 event, s32 player);
void StarMissionCheckPitchEvents(void);
void StarMissionCheckAtBatEvents(s32 result, s32 streak);
void StarMissionCheckGameEndEvents(void);
void StarMissionRaiseRosterBests(void);
BOOL ScoutFlagSnapshotHasRoom(void);
BOOL MatchupPlayerHasScoutFlags(void);
BOOL RosterHasScoutFlagsLeft(void);
void SnapshotRosterScoutFlags(void);
void RecordTeamScoutFlagAwards(void);
void RecordSoloScoutFlagAward(void);
void ApplyPendingScoutFlagAwards(void);
void GiveScoutFlagsInRosterOrder(void);
void StarMissionCheckPlayEnd(void);
void ClearScoutFlagAwardRecords(void);
void ClearScoutFlagAltOddsUnused(void);
void ClearScoutFlagAltOdds(void);
BOOL RollScoutFlagChance(s32 type);
BOOL TryStartScoutFlagChance(void);
void PracticeLauncherModelUpdate(void);

#endif // !__GAME_STAR_MISSIONS_H_
