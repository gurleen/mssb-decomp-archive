#ifndef __GAME_rep_3448_H_
#define __GAME_rep_3448_H_

#include "mssbTypes.h"

struct UnkTask3448;

void GameScene_SetupResources(void);
BOOL GameScene_LoadResources(void);
void MinigameRecordCodeTask(void);
void MinigameBuildRecordCode(u8* out, u8* buf, u8 seed, u8 key);
u16 Crc16(u8* data, u32 len);
void fn_3_11DE80(void);
void GrandPrixNextGameTask(void);
void fn_3_11E308(void);
void PiranhaPanicHudScoreTask(void);
void StarDashHudScoreTask(void);
void ChainChompSprintHudMarkersTask(void);
void ChainChompSprintHudScoreTask(void);
void ChainChompSprintSaveScores(void);
void ChainChompSprintAddShownScore(s32 player, BOOL bonus);
void fn_3_11F508(void);
void fn_3_11F778(void);
void fn_3_11FA58(void);
void fn_3_11FDB0(void);
void fn_3_12026C(void);
void WallBallHudPitchSpeedTask(void);
s32 fn_3_120F5C(void);
void fn_3_120FF8(void);
void WallBallHudScoreTask(void);
void fn_3_121908(void);
void BobombDerbyHudDistanceTask(void);
void BobombDerbyHudPowerTask(void);
void fn_3_122D24(void);
void fn_3_1231D4(void);
void fn_3_1235B8(void);
void MinigameHudPlayerMarkersTask(void);
void fn_3_123EBC(void);
void MinigameHudRoundTask(void);
void fn_3_124738(void);
void fn_3_124CE0(void);
u32 MinigameHudShouldClose(void);
u32 SlotObjWaitFrame(struct UnkTask3448* task, s32 i, u32 frame);
u32 SlotTaskAnyPlaying(struct UnkTask3448* task);
void MinigameLoadingIconTask(void);
void fn_3_125604(void);
void fn_3_125850(void);
void MinigameHowToPlayPageUpdate(void);
void MinigameHowToPlayTask(void);
void MinigameResultTopFiveTask(void);
void MinigameResultRecordsTask(void);
void fn_3_128A38(void);
void MinigameHowToPlayTitleTask(void);
void fn_3_128C18(void);
void fn_3_129370(void);
void fn_3_1293D0(void);
void ToyFieldHudResultUpdate(void);
void fn_3_12955C(void);
void fn_3_129A18(void);
void fn_3_129C88(void);
void fn_3_129F48(void);
void fn_3_129FF8(void);
void fn_3_12A2B8(void);
void fn_3_12A3F0(void);
void fn_3_12A6C4(void);
void MinigameCharSelectPanelUpdate(void);
void MinigameCharSelectPanelTask(void);
void fn_3_12BB64(void);
void fn_3_12BFE8(void);
void fn_3_12C1AC(void);
void fn_3_12C3F0(void);
void PiranhaPanicHudUpdate(void);
void StarDashHudUpdate(void);
void ChainChompSprintHudUpdate(void);
void BarrelBatterHudUpdate(void);
void WallBallHudUpdate(void);
void BobombDerbyHudUpdate(void);
void MinigameHudMenuUpdate(void);
void MinigameHudUpdate(void);

#endif // !__GAME_rep_3448_H_
