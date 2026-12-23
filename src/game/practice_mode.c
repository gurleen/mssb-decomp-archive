#include "game/practice_mode.h"
#include "game/hud_state.h"
#include "static/team_setup.h"
#include "static/text_state.h"
#include "static/lineup.h"
#include "static/scene.h"
#include "game/game_effects.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/player_constants.h"
#include "game/m_sound.h"
#include "game/fielding.h"
#include "game/stadium_render.h"
#include "string.h"
#include "game/practice_menu.h"
#include "game/practice_select.h"
#include "game/practice_running.h"
#include "game/practice_batting_fielding.h"
#include "game/practice_free.h"
#include "game/game_loop.h"
#include "static/dvd_work.h"
#include "static/model_work.h"
#include "static/model.h"
#include "static/text.h"
#include "static/cameras.h"
#include "static/sound_system.h"

extern struct {
    /* 0x0000 */ u8 _0000[0xCF4E];
    /* 0xCF4E */ u8 _CF4E[4][4];
} lbl_80354768;

// .data of practice_menu
extern u8 lbl_3_data_FAA8[3][9];
// .data of practice_mode's neighbours
extern u8 lbl_3_data_10578[0x20];

extern void* ARAMTransfer(void* entry, int arg1, int arg2, u32 aram);

// .text outside every unit

// .text:0x000B482C size:0x1A8 mapped:0x806F38C0
void PracticeTick(void) {
    g_Practice.readyToMoveToNextInstruction = 0;
    if (g_Practice._19F != 0) {
        BetweenGamesMenuStep();
        SoundUpdateBallFlight();
        return;
    }
    if (g_Practice.framesInCurrTransitionState < 0xFFFE) {
        g_Practice.framesInCurrTransitionState++;
    } else {
        g_Practice.framesInCurrTransitionState = 0xFFFF;
    }
    if (g_Practice.framesSincePracticeMenuDefaultTransition < 0xFFFE) {
        g_Practice.framesSincePracticeMenuDefaultTransition++;
    } else {
        g_Practice.framesSincePracticeMenuDefaultTransition = 0xFFFF;
    }
    if (g_Practice.totalFrames < 0xFFFE) {
        g_Practice.totalFrames++;
    } else {
        g_Practice.totalFrames = 0xFFFF;
    }
    switch (g_GameLogic.secondaryGameMode) {
    case SECONDARY_GAME_MODE_LOAD_PRACTICE_SCREEN:
        GameLoadStep();
        break;
    case SECONDARY_GAME_MODE_PRACTICE_MENU:
        PracticeMenuTick();
        break;
    case SECONDARY_GAME_MODE_PRACTICE_PITCHING:
        PracticePitchingTick();
        break;
    case SECONDARY_GAME_MODE_PRACTICE_BATTING:
        PracticeBattingTick();
        break;
    case SECONDARY_GAME_MODE_PRACTICE_FIELDING:
        PracticeFieldingTick();
        break;
    case SECONDARY_GAME_MODE_PRACTICE_BASERUNNING:
        PracticeRunningTick();
        break;
    case SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING:
    case SECONDARY_GAME_MODE_FREE_FIELDING:
        PracticeFreeTick();
        break;
    case SECONDARY_GAME_MODE_RETURN_TO_MENU:
        g_GameLogic.framesOfExitingToMenu = 1;
        break;
    }
    SoundUpdateBallFlight();
    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
        if (gGameScene._9E >= 0 && ModelPreloadRunnerModelStep(gGameScene._9E)) {
            gGameScene._9E = -1;
        }
        if (gGameScene._A0 >= 0 && ModelPreloadBatterAnimStep(gGameScene._A0)) {
            gGameScene._A0 = -1;
        }
    }
}

// .text:0x000B43E8 size:0x444 mapped:0x806F347C
void GameLoadStep(void) {
    u8 team;

    switch (g_GameLogic._125) {
    case 0:
        PracticeSetupTeams();
        team = gSystem._27;
        g_Practice.homeAway = team;
        g_Practice._192 = team;
        g_GameLogic.homeTeamInd = 0;
        g_GameLogic.teamBatting = 1;
        g_GameLogic.teamFielding = 0;
        g_GameLogic.homeTeamBattingInd_fieldingTeam = 1;
        g_GameLogic.awayTeamBattingInd_battingTeam = 0;
        g_GameLogic.teams[0] = team;
        g_GameLogic.teams[1] = team;
        g_GameLogic.Team_CaptainRosterLoc[0] = 0;
        g_GameLogic.Team_CaptainRosterLoc[1] = 0;
        g_GameLogic._125++;
        break;
    case 1:
        gText.fonts[5] = ARAMTransfer(lbl_3_data_10578, 0, 1, 0);
        g_GameLogic._125++;
        break;
    case 2:
        if (gDvdSys.transfer.idle == 1) {
            FixupOffsetTable(gText.fonts[5]);
            gMusicState._2C = 0;
            g_GameLogic._125++;
            TextSetPadMask(g_Practice._192, -1, -1, -1);
        }
        break;
    case 3:
        if (LoadCharSoundGroup(0)) {
            gMusicState._2C = 0;
            g_GameLogic._125++;
        }
        break;
    default:
        g_Practice._19C = 0;
        gModelSystem._2D77 = 0;
        gModelSystem._2D7B = 0;
        gModelSystem._2D7C = 0;
        ModelsLoadStep(g_GameLogic.teamFielding);
        g_Practice.lakituTextIndex = -1;
        g_Practice.returnToPracticeMenuState = 1;
        g_Practice.someCharID1 = -1;
        g_Practice.someCharID2 = -1;
        g_Practice._1B1 = 0;
        g_Practice._1DA = 1;
        SetGameStatus(5);
        SetSecondaryGameMode(10);
        SetPracticeType(0);
        PracticeInitSession();
        break;
    }
}

// .text:0x000B42A8 size:0x140 mapped:0x806F333C
void PracticeSetupTeams(void) {
    int i;
    int team;

    g_GameLogic.battingOrderAndPositionMapping[0][0][0] = lbl_3_data_FAA8[0][0];
    g_GameLogic.battingOrderAndPositionMapping[1][0][0] = lbl_3_data_FAA8[0][0];
    for (team = 0; team < 2; team++) {
        for (i = 0; i < 9; i++) {
            g_GameLogic.battingOrderAndPositionMapping[team][i + 1][0] = lbl_3_data_FAA8[1][i];
            g_GameLogic.battingOrderAndPositionMapping[team][i + 1][1] = lbl_3_data_FAA8[1][i];
            lbl_80354720[team][i].rosterIndex = i;
            lbl_80354720[team][i].battingSlot = i;
            lbl_80354720[team][i].position = i;
        }
    }
    for (team = 0; team < 2; team++) {
        for (i = 0; i < 9; i++) {
            memcpy(&inMemRoster[team][i],
                   &gGameSetup.characters[g_GameLogic.battingOrderAndPositionMapping[team][i + 1][0]],
                   sizeof(CharacterStats));
        }
    }
}

// .text:0x000B4124 size:0x184 mapped:0x806F31B8
void RosterSetCharacter(int team, int slot, int charID, int handedness) {
    if (team == 0 && slot == 0) {
        g_GameLogic.battingOrderAndPositionMapping[team][0][0] = slot;
    }
    g_GameLogic.battingOrderAndPositionMapping[team][slot + 1][0] = slot;
    g_GameLogic.battingOrderAndPositionMapping[team][slot + 1][1] = slot;
    lbl_80354720[team][slot].rosterIndex = slot;
    lbl_80354720[team][slot].battingSlot = slot;
    lbl_80354720[team][slot].position = slot;
    if (slot >= 0 && slot <= 8) {
        ModelRelease(slot);
    }
    memcpy(&inMemRoster[team][slot], &gGameSetup.characters[charID], sizeof(CharacterStats));
    if (handedness >= 0) {
        if (handedness == 0 || handedness == 1) {
            inMemRoster[team][slot].stats.FieldingArm = 0;
        } else {
            inMemRoster[team][slot].stats.FieldingArm = 1;
        }
        if (handedness == 0 || handedness == 2) {
            inMemRoster[team][slot].stats.BattingStance = BATTING_HAND_RIGHT;
        } else {
            inMemRoster[team][slot].stats.BattingStance = BATTING_HAND_LEFT;
        }
    }
}

// .text:0x000B3FE8 size:0x13C mapped:0x806F307C
void PracticeInitSession(void) {
    int i;
    int j;

    InsertQueue(possiblyTransitionBlackScreen, 2);
    InsertQueue(DrawStadiumSkyTask, 4);
    gModelSystem._307E = 0;
    g_Practice.practiceType = 0;
    g_Practice._1AB[0] = 0;
    g_Practice._1AB[1] = 0;
    g_Practice._1AB[2] = 0;
    g_Practice._1A6 = 0;
    g_Practice._1A8 = 0;
    g_Practice._1A9 = 0;
    g_Practice._19F = 0;
    g_Practice.aIEnabled = 0;
    g_Practice.practiceBatterHandedness = 0;
    g_Practice.freePracticeInd_writeOnly = 0;
    g_Practice._1A4 = 0;
    g_Practice.instructionNumber = -1;
    g_Practice.transitioningIndicator = 0;
    g_Practice.loadingGuidedPractice = 0;
    g_Practice._1D5 = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            g_Practice._1B2[i][j] = lbl_80354768._CF4E[i][j];
        }
    }
}

static inline u8 baseCharacter(int id) {
    u8 result = gCharInfoTable[id].baseId;
    return result;
}

static inline u8 characterSet(int id) {
    u8 result = gCharInfoTable[id].set;
    return result;
}

// .text:0x000B3CD4 size:0x314 mapped:0x806F2D68
BOOL PracticeLoadCharSounds(void) {
    int first = 0;
    int second = -1;
    u8 oldId;

    if (g_Practice._1D9 == 0) {
        g_Practice._1D9 = 1;
        g_Practice.someCharID3 = -1;
        g_Practice.someCharID4 = -1;
        switch (g_Practice.practiceType_2) {
        case PRACTICE_TYPE_PITCHING:
            break;
        case PRACTICE_TYPE_BATTING:
            second = 1;
            break;
        case PRACTICE_TYPE_FIELDING:
            second = 1;
            break;
        case PRACTICE_TYPE_BASERUNNING:
            return TRUE;
        case PRACTICE_TYPE_FREEPLAY:
            first = g_Minigame._19E8[g_Practice.homeAway]._0;
            break;
        }
        if (first == 0) {
            first = -1;
        }
        if (second == 0) {
            second = -1;
        }
        if (first < 0) {
            first = second;
            second = -1;
        }
        if (first < 0) {
            return TRUE;
        }
        if (second >= 0 && gCharInfoTable[first].set == gCharInfoTable[second].set) {
            second = -1;
        }
        if (second < 0) {
            if ((g_Practice.someCharID1 >= 0 && characterSet(g_Practice.someCharID1) == characterSet(first)) ||
                (g_Practice.someCharID2 >= 0 && characterSet(g_Practice.someCharID2) == characterSet(first))) {
                return TRUE;
            }
            if (g_Practice.someCharID2 >= 0) {
                FreeCharSoundGroup(baseCharacter(g_Practice.someCharID2));
                g_Practice.someCharID2 = baseCharacter(first);
            } else if (g_Practice.someCharID1 < 0) {
                g_Practice.someCharID1 = baseCharacter(first);
            } else {
                g_Practice.someCharID2 = baseCharacter(first);
            }
            g_Practice.someCharID3 = baseCharacter(first);
        } else if (g_Practice.someCharID1 >= 0) {
            if (baseCharacter(g_Practice.someCharID1) != baseCharacter(second)) {
                if (baseCharacter(g_Practice.someCharID1) == baseCharacter(first)) {
                    first = second;
                    goto replace_second;
                }
                FreeCharSoundGroup(baseCharacter(g_Practice.someCharID1));
                FreeCharSoundGroup(baseCharacter(g_Practice.someCharID2));
                g_Practice.someCharID3 = baseCharacter(first);
                g_Practice.someCharID4 = baseCharacter(second);
                g_Practice.someCharID1 = baseCharacter(first);
                g_Practice.someCharID2 = baseCharacter(second);
            } else {
            replace_second:
                oldId = baseCharacter(g_Practice.someCharID2);
                if (oldId != gCharInfoTable[first].baseId) {
                    FreeCharSoundGroup(baseCharacter(g_Practice.someCharID2));
                    g_Practice.someCharID3 = baseCharacter(first);
                    g_Practice.someCharID2 = baseCharacter(first);
                }
            }
        }
    }
    if (g_Practice.someCharID3 >= 0 && !LoadCharSoundGroupPair(g_Practice.someCharID3, g_Practice.someCharID4)) {
        return FALSE;
    }
    return TRUE;
}

// .text:0x000B3CAC size:0x28 mapped:0x806F2D40
void SetSecondaryGameMode(int mode) {
    g_GameLogic.secondaryGameMode = mode;
    g_Practice.totalFrames = 0;
    g_Practice.framesInCurrTransitionState = 0;
    g_Practice.practiceState = 0;
}

// .text:0x000B3C94 size:0x18 mapped:0x806F2D28
void SetPracticeState(int state) {
    g_Practice.practiceState = state;
    g_Practice.framesInCurrTransitionState = 0;
}

// .text:0x000B3C78 size:0x1C mapped:0x806F2D0C
void SetTutorialState(int state) {
    g_Practice.practiceState = 0;
    g_Practice.tutorialState = state;
    g_Practice.framesSincePracticeMenuDefaultTransition = 0;
}

// .text:0x000B3C64 size:0x14 mapped:0x806F2CF8
void BeginExitToMenu(void) {
    g_GameLogic.framesOfExitingToMenu = 1;
}

// .text:0x000B3BD0 size:0x94 mapped:0x806F2C64
void PracticePlaceRunners(void) {
    int i;

    for (i = 0; i < 4; i++) {
        InMemRunnerType* runner = &g_Runners[i];
        if (g_Practice._1AB[i] != 0) {
            if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BASERUNNING) {
                setInMemRunnerConstants(i - 1, i);
            }
            runner->runnerOnFieldOrOutOrScored = RUNNER_STATUS_ON_FIELD;
        } else {
            runner->runnerOnFieldOrOutOrScored = RUNNER_STATUS_NONE;
            runner->rosterID = -1;
        }
    }
}

// .text:0x000B3B70 size:0x60 mapped:0x806F2C04
void PracticeSetupSceneState(void) {
    g_GameLogic.freeFieldingPracticeInd = 0;
    g_Practice.instructionNumber = -1;
    g_Practice.transitioningIndicator = 0;
    gModelSystem._307E = 1;
    gModelSystem._307A = 1;
    GameSceneClearPitchEffects();
    MusicInitForScene();
    FieldersInitReaction();
}
