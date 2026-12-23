#ifndef __STATIC_ORDER_CHANGE_SCREEN_H_
#define __STATIC_ORDER_CHANGE_SCREEN_H_

#include "mssbTypes.h"

struct SpaniTask;

void drawStarProgressionMenu(struct SpaniTask* task);
void someChallengeStarFunction(struct SpaniTask* task);
void someChallengeStarFunction2(struct SpaniTask* task);
void challengeCheckStarsMenuLoading(void);
void starMenu(void);
void StarMissionPanelTask(void);
void StarMissionPanelBuild(void);
void PauseOrderShowStarSkills(struct SpaniTask* task);
void PauseOrderShowPlayerStats(struct SpaniTask* task);
void OrderChangeShowStarSkills(struct SpaniTask* task, u8 team);
void OrderChangeShowPlayerStats(struct SpaniTask* task, u8 team);
void OrderChangeSetAbilityIcons(struct SpaniTask* task, u8 team, s32 mask);
void OrderChangeMoveStarMissionCursor(struct SpaniTask* task);
void starMissionRelated1(struct SpaniTask* task);
void OrderChangeUpdateTogglesAndPanels(struct SpaniTask* task, s32 team);
void PauseOrderInitFieldIcons(struct SpaniTask* task);
void PauseOrderInitLineupRows(struct SpaniTask* task);
void PauseOrderStartCursorFromConfirm(struct SpaniTask* task, s32 team);
void OrderChangeInitChallengeRows(struct SpaniTask* task);
void OrderChangeInitFieldIcons(struct SpaniTask* task);
void OrderChangeInitLineupRows(struct SpaniTask* task);
void OrderChangeStartTeamOutro(struct SpaniTask* task, s32 team);
void OrderChangeHighlightChemistry(struct SpaniTask* task, s32 team, s32 row);
void OrderChangeShowSwappedPlayers(struct SpaniTask* task, s32 team);
void OrderChangeMoveCursor(struct SpaniTask* task, s32 team);
void OrderChangeUpdateSelection(struct SpaniTask* task, s32 team);
void OrderChangeStartCursorFromConfirm(struct SpaniTask* task, s32 team);
void OrderChangeStartViewSwitch(struct SpaniTask* task, s32 team);
void OrderChangeStartSecondTurnIntro(struct SpaniTask* task, s32 team);
void OrderChangeWaitTeamIntro(struct SpaniTask* task, s32 team);
void OrderChangeStartTeamIntro(struct SpaniTask* task, s32 team);
void OrderChangeScreenTask(void);
void OrderChangeScreenBuild(void);
void SetMenuNumber(void);

#endif // !__STATIC_ORDER_CHANGE_SCREEN_H_
