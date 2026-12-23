#ifndef __MENUS_TEAM_ROSTER_SELECT_H_
#define __MENUS_TEAM_ROSTER_SELECT_H_

#include "mssbTypes.h"

void TeamRosterFillDefaultPicks(void);
void TeamRosterSetDefaultPicks(void);
void GameRostersFinalize(u8 arg0, s32 arg1, s32 arg2);
void TeamRosterFinalizeRosters(void);
void TeamRosterQuitPrompt(void);
s32 ChallengeIsFirstSlotPositionUnique(void);
void TeamRosterApplyDisabledCharGroups(void);
u8 TeamSelectClosePopup(u8 port);
void BattingOrderPadInput(u8 port);
void TeamRosterRemoveChar(u8 port, s32 id);
void TeamRosterClearPicks(u8 port);
void TeamRosterStartSecondTeamPick(void);
void TeamRosterConfirmPicks(u8 port);
void TeamRosterSlotCursorInput(u8 port, u16 held, u16 trg, u16 rep);
s32 CastSecondArgToS8(s32 arg0, s32 arg1);
void TeamRostersToPicks(void);
void TeamRosterJumpToDone(u8 port);
s32 TeamRosterGetCaptain(u8 port);
void TeamRosterRequestExit(void);
void TeamRosterSelectExit(void);
void TeamRosterReadyMenuUpdate(void);
void TeamRosterSelectUpdate(void);
void TeamRosterCpuRandomPicks(void);
void TeamRosterLoadMissionPlayerPicks(void);
void TeamRosterLoadMissionOpponentPicks(void);
void TeamRosterLoadStep(void);
void TeamRosterInitPicks(void);
void TeamRosterResetState(void);
void TeamRosterSelectInit(void);
void TeamRosterEnter(void);
s32 SelectNineOrNineteen(s32 arg0);
s32 AddTenIfFlagSet(s32 arg0, s32 arg1);
void TeamRosterOptionCursorInput(void);
void fn_2_893C(void);
void TeamPicksToRosters(void);
void TeamRosterSaveOrRestorePlayers(u16 team);
void TeamRosterDebugDrawGrid(void);
void TeamRosterCopySavedPlayers(u16 team);
s32 TeamRosterChooseLineupSide(s8 port);
void TeamPickCycleCharVariant(s32 group, s32 slot, u8 team, u8 idx);
void TeamRosterFillDefaultChar(u8 idx, u8 team);
void TeamRosterFindUsableLineups(void);
s32 TeamPicksOverlap(void);
s32 TeamPicksOverlapIgnoringEmpty(void);
void TeamRosterUpdateLineupChoices(void);
void TeamRankCharsByChemistry(u8 port);
void TeamRankCharsByChemistryBoth(void);
void TeamRosterInitDefaultRosters(void);
void TeamRosterClearAwayPicks(void);
void TeamRosterPickAwayLineup(void);
void TeamRosterPickHomeLineup(void);
void TeamRosterLoadChallengeTeam(void);
s8 TeamRosterFindTakenVariantGroup(s32 charID);
void TeamRosterReleaseChar(u8 team, s16 charID);
void TeamRosterClaimSlotChar(u8 idx, u8 team);
void TeamRosterFillSlotRandom(u8 idx, u8 team);
void TeamRosterFillSlotFromPick(u8 idx, u8 team);
void TeamRosterReinit(void);
void TeamRosterCheckPicksComplete(u8 port);
void BattingOrderButtonB(s32 port);
void TeamRosterGridConfirm(s32 port);
void TeamRosterStepCharCursors(void);
void TeamRosterSetOrderClosedFlag(void);
void TeamAutoFillBalanced(u8 port);
void TeamAutoFillRandom(u8 port);
void TeamAutoFillByChemistry(u8 port);
void TeamRosterAutoFill(u8 port);
void TeamRosterSelectStep(void);
void TeamRosterPadInput(u16 port);
void TeamRosterCloseOrderScreens(s32 port);
s32 TeamRosterGridInput(u8 port, u16 held, u16 trg, u16 rep);

#endif // !__MENUS_TEAM_ROSTER_SELECT_H_
