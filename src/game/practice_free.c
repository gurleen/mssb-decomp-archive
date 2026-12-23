#include "game/practice_free.h"
#include "game/hud_state.h"
#include "game/game_scene.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/pitcher.h"
#include "game/game_loop.h"
#include "game/game_flow.h"
#include "game/baserunning.h"
#include "game/ball_physics.h"
#include "game/fielding.h"
#include "game/practice_mode.h"
#include "static/model_work.h"

// .data of practice_menu
extern s16 lbl_3_data_FC1C[2];
extern u8 lbl_3_data_FAA8[3][9];


// .text outside every unit

// .text:0x0015B610 size:0x18C mapped:0x8079A6A4
void PracticeFreeTick(void) {
    switch (g_Practice.tutorialState) {
    case 0:
        PracticeFreeSetup();
        break;
    case 3:
        PracticeFreeUpdate();
        break;
    }
}

static inline int currentBattingOrder(int team) {
    return g_GameLogic.currentBatterPerTeam[team];
}

static inline int currentBatterRosterIndex(void) {
    int order = currentBattingOrder(g_GameLogic.homeTeamBattingInd_fieldingTeam);

    return g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][order][0];
}

// .text:0x0015B494 size:0x17C mapped:0x8079A528
void PracticeFreeSetup(void) {
    switch (g_Practice.practiceState) {
    case 0:
        gModelSystem._2D77 = 0;
        gModelSystem._2D7B = 0;
        gModelSystem._2D7C = 0;
        gGameScene._9C = 0;
        g_Practice._1D9 = 0;
        g_Practice._1C7 = 0;
        gModelSystem._307D = 0;
        PracticeFreeSetupRoster();
        PracticeFreeInitTeams();
        ModelRelease(9);
        SetPracticeState(1);
        break;
    case 1:
        if (ModelsLoadStep(g_GameLogic.teamFielding)) {
            SetPracticeState(2);
        }
        break;
    case 2:
        if (PracticeWaitPitcherLoad()) {
            SetPracticeState(3);
        }
        break;
    case 3:
        if (ModelPreloadBatterAnimStep(inMemRoster[g_GameLogic.teamBatting][currentBatterRosterIndex()].stats.CharID)) {
            SetPracticeState(4);
        }
        break;
    case 4:
        if (PracticeLoadCharSounds()) {
            SetPracticeState(7);
        }
        break;
    case 7:
        PracticeSetupSceneState();
        g_GameLogic.freeFieldingPracticeInd = 1;
        g_GameLogic.TeamStars[0] = 5;
        g_GameLogic.TeamStars[1] = 5;
        SetGameStatus(7);
        SetTutorialState(3);
        break;
    }
}

// .text:0x0015B204 size:0x290 mapped:0x8079A298
void PracticeFreeSetupRoster(void) {
    int i;
    int found;

    for (i = 0; i < 9; i++) {
        RosterSetCharacter(0, i, lbl_3_data_FAA8[1][i], -1);
        if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_FIELDING) {
            RosterSetCharacter(1, i, lbl_3_data_FAA8[2][i], -1);
        } else {
            RosterSetCharacter(1, i, lbl_3_data_FAA8[0][i], -1);
        }
    }
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING) {
        if (g_Minigame._19E8[g_Practice.homeAway]._0 == 1) {
            RosterSetCharacter(0, 0, 0, -1);
        } else {
            RosterSetCharacter(0, 0, 1, -1);
        }
        RosterSetCharacter(1, 0, g_Minigame._19E8[g_Practice.homeAway]._0, g_Minigame.battingHandedness[g_Practice.homeAway]);
    } else {
        RosterSetCharacter(0, 0, g_Minigame._19E8[g_Practice.homeAway]._0, g_Minigame.battingHandedness[g_Practice.homeAway]);
        found = 0;
        for (i = 1; i < 9; i++) {
            if (g_Minigame._19E8[g_Practice.homeAway]._0 == inMemRoster[0][i].stats.CharID) {
                RosterSetCharacter(0, i, 0x2E, -1);
                found = 1;
                break;
            }
        }
        if (!found) {
            for (i = 0; i < 9; i++) {
                if (inMemRoster[1][i].stats.CharID == g_Minigame._19E8[g_Practice.homeAway]._0) {
                    if (i == 0 || i == 1 || i == 8) {
                        RosterSetCharacter(1, i, 3, -1);
                    } else if (i == 2 || i == 3 || i == 4) {
                        RosterSetCharacter(1, i, 0x13, -1);
                    } else {
                        RosterSetCharacter(1, i, 0x11, -1);
                    }
                    break;
                }
            }
        }
    }
}

// .text:0x0015B0D8 size:0x12C mapped:0x8079A16C
void PracticeFreeInitTeams(void) {
    int i;

    for (i = 0; i < 2; i++) {
        g_GameLogic._13E[i] = 0;
        g_GameLogic._140[i] = 0;
        g_GameLogic.teamAIInd[i] = 0;
        g_GameLogic.autoFielding[i] = 0;
        g_GameLogic.batterHandedness[i] = 0;
        g_GameLogic.battingAIInd[i] = 0;
    }
    g_Practice.aIEnabled = 0;
    g_Practice.practiceBatterHandedness = 0;
    g_Practice.freePracticeInd_writeOnly = 0;
    g_Practice._1A4 = 0;
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING) {
        g_Practice.aIEnabled = 1;
        g_GameLogic._13E[g_GameLogic.teamFielding] = 1;
        g_Practice.freePracticeInd_writeOnly = 1;
        g_GameLogic._140[g_GameLogic.awayTeamBattingInd_battingTeam] = 1;
        g_Practice.rosterID = 1;
        g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] = 1;
        g_GameLogic.autoFielding[g_GameLogic.awayTeamBattingInd_battingTeam] = 1;
    } else {
        g_Practice.practiceBatterHandedness = 1;
        g_GameLogic._13E[g_GameLogic.teamBatting] = 1;
        g_Practice._1A4 = 1;
        g_GameLogic.batterHandedness[g_GameLogic.homeTeamBattingInd_fieldingTeam] = 1;
        g_GameLogic.battingAIInd[g_GameLogic.homeTeamBattingInd_fieldingTeam] = 1;
    }
    g_Practice._186 = 0;
    ResetCountAndOuts();
    ResetRunnersToBases();
    BallResetForHalfInning();
    PitcherLoadCurrent();
    FieldersInitReaction();
    g_GameLogic.EventTriggers_GameHasStarted = 0;
    g_GameLogic.currentBatterPerTeam[0] = 1;
    g_GameLogic.currentBatterPerTeam[1] = 1;
}

// .text:0x0015AF78 size:0x160 mapped:0x8079A00C
void PracticeFreeUpdate(void) {
    g_GameLogic.hudElementLoadingInd = 0;
    g_GameLogic.hudLoadingRelated = 0;
    if (g_Ball.totalFramesAtPlay < 0x7FFE) {
        g_Ball.totalFramesAtPlay++;
    } else {
        g_Ball.totalFramesAtPlay = 0x7FFF;
    }
    if (g_Practice.frames_sinceMovedToFromMenu < 0xFFFE) {
        g_Practice.frames_sinceMovedToFromMenu++;
    } else {
        g_Practice.frames_sinceMovedToFromMenu = 0xFFFF;
    }
    switch (g_GameLogic.gameStatus) {
    case 0:
        InitPlayersForGame();
        break;
    case 1:
        GameTickAtBat();
        break;
    case 2:
        BallAndRunnersUpdate();
        break;
    case 7:
        GameTickPrepareNextPlay();
        if (g_GameLogic.FrameCountOfCurrentPitch == 1) {
            PracticeFreeRefillRunners();
        }
        break;
    case 8:
        PracticeFreeEndPlay();
        break;
    case 10:
        GameReloadRunnersStep();
        break;
    }
    if (g_Practice.practiceLevel != 7 && g_Practice.practiceLevel != 6) {
        g_Strikes.outs = 0;
    }
}

// .text:0x0015AE34 size:0x144 mapped:0x80799EC8
void PracticeFreeRefillRunners(void) {
    int rosterIDs[4];
    int i;
    int j;

    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING) {
        for (i = 0; i < 4; i++) {
            rosterIDs[i] = i + 1;
        }
        for (i = 0; i < 4; i++) {
            for (j = 1; j < 4; j++) {
                if (g_Runners[j].rosterID == rosterIDs[i]) {
                    rosterIDs[i] = -1;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (rosterIDs[i] >= 0) {
                g_Practice.rosterID = rosterIDs[i];
                break;
            }
        }
    }
    if (g_GameLogic.TeamStars[0] == 0) {
        g_GameLogic.TeamStars[0] = 5;
    }
    if (g_GameLogic.TeamStars[1] == 0) {
        g_GameLogic.TeamStars[1] = 5;
    }
    if (g_Strikes.outs >= 3) {
        g_Strikes.outs = 0;
    }
    g_Practice.guidedPracticeCompletionRelated = 0;
}

// .text:0x0015ADD4 size:0x60 mapped:0x80799E68
void PracticeFreeEndPlay(void) {
    ReleaseRunnerModels();
    g_GameLogic._135 = 0;
    g_GameLogic._136 = 0;
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING && g_Strikes.outs >= 3) {
        g_Strikes.outs = 0;
    }
    SetGameStatus(7);
}

// .text:0x0015AD94 size:0x40 mapped:0x80799E28
void PracticeAutoPitch(void) {
    if (g_Pitcher.currentStateFrameCounter > lbl_3_data_FC1C[0]) {
        SetPitcherActionState(2);
    }
}
