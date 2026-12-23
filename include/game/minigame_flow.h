#ifndef __GAME_MINIGAME_FLOW_H_
#define __GAME_MINIGAME_FLOW_H_

#include "mssbTypes.h"
#include "static/minigame_records.h"

// Written by SortMinigameRanking
typedef struct MinigameRank {
    /* 0x0 */ u8 id;
    /* 0x1 */ u8 rank;
} MinigameRank; // size: 0x2

extern u8 lbl_3_data_21268[8];
// Indexed by AI strength (barrel_batter's BarrelBatterAiScoreBarrels)
extern s8 lbl_3_data_217BC[8];
extern u8 lbl_3_data_217C4[4];
extern s8 lbl_3_data_217C8[4];
extern s8 lbl_3_data_217CC[4];
extern s8 lbl_3_data_217D0[4];
extern s8 lbl_3_data_217D4[4];

void CameraAllocBuffers(void);
BOOL CameraLoadResources(void);
void PlayMinigameSE_30B(void);
void MinigameAwardCoinsAndSaveResults(void);
void GrandPrixSetWinnerFlag(void);
void GrandPrixResultsStep(void);
void GrandPrixStandingsStep(void);
void MinigameBuildResultRecord(StatBlock* stats);
void GrandPrixNextMinigameStep(void);
void GrandPrixHowToPlayStep(void);
void GrandPrixInit(void);
BOOL GrandPrixAlreadyPlayed(u32 id);
void SortMinigameRanking(struct MinigameRank* out, int mode);
int GrandPrixComparePrevPoints(const void* a, const void* b);
int GrandPrixComparePoints(const void* a, const void* b);
int MinigameCompareScores(const void* a, const void* b);
u32 MinigameFinalScoresAllTied(void);
u32 MinigameScoresAllTied(void);
s32 MinigameSortPlayers(void);
int MinigameCompareShownScores(const void* a, const void* b);
u32 MinigameFielderUsesAiPad(s8 port);
u32 MinigamePitcherUsesAiPad(s8 port);
u32 MinigameRunnerUsesAiPad(s8 port);
u32 minigame_checkIfAIInputIs_Algorithmic_Or_ControllerBased(s8 port);
void MinigamePauseHowToPlay(void);
void MinigamePauseInput(void);
void MinigamePauseStep(void);
int MinigameCheckPause(void);
void MinigamePostMenuInput(void);
void MinigamePostMenuStep(void);
void MinigameEndSaveStep(void);
void MinigameUpdateRecords(void);
u32 MinigameFindRecordRank(MinigameRecord* rec);
MinigameRecord* MinigameCurrentRecordTable(void);
void MinigameBuildRecordRow(MinigameRecord* rec);
void MinigameResultsModeUpdate(void);
void MinigameResultStep(void);
void MinigameShufflePlayers(void);
void MinigameShufflePlayOrder(void);
void MinigameFinishStep(void);
void MinigameUnloadStadium(void);
void MinigameHowToPlayPages(void);
void MinigameExitStep(void);
void MinigamePickCpuCharacters(void);
void MinigameCopyPlayerRoster(int player, int charID);
void MinigameBuildPlayerList(void);
void MinigameReleaseCharModels(void);
void CharSelectLoadPickedModels(void);
void MinigameCharSelectInput(void);
void MinigameCharSelectStep(void);
void MinigameSelectInput(void);
void MinigameSelectStep(void);
void MinigameLoadSceneStep(void);
void MinigameQueueBanner(u8, s16);
s32 IsMinigameStadiumLoading(void);
void MinigameReloadStadium(void);
void MinigameSetupChallengeOpponents(void);
void MinigameRestartStep(void);
void MinigameBeginLoad(void);
void MinigameMenuEnter(void);
void MinigameTick(void);
void MinigameAiClearBatterFlags(void);
void MinigameAiBatterInput(void);

#endif // !__GAME_MINIGAME_FLOW_H_
