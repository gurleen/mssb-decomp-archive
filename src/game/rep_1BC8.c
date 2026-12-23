#include "game/rep_1BC8.h"
#include "game/hud_state.h"
#include "static/team_setup.h"
#include "static/text_state.h"
#include "static/lineup.h"
#include "static/scene.h"
#include "game/rep_F80.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/rep_1188.h"
#include "game/m_sound.h"
#include "game/rep_AC8.h"
#include "game/rep_1C0.h"
#include "string.h"
#include "game/rep_1B20.h"
#include "game/rep_1C18.h"
#include "game/rep_1C68.h"
#include "game/rep_1AD0.h"
#include "game/rep_3A98.h"
#include "game/rep_D18.h"
#include "static/dvd_work.h"

extern struct {
    /* 0x0000 */ u8 _0000[0x2D77];
    /* 0x2D77 */ u8 _2D77;
    /* 0x2D78 */ u8 _2D78[0x2D7B - 0x2D78];
    /* 0x2D7B */ u8 _2D7B;
    /* 0x2D7C */ u8 _2D7C;
    /* 0x2D7D */ u8 _2D7D[0x307A - 0x2D7D];
    /* 0x307A */ u8 _307A;
    /* 0x307B */ u8 _307B[0x307E - 0x307B];
    /* 0x307E */ u8 _307E;
} lbl_8036E548;

extern struct {
    /* 0x0000 */ u8 _0000[0xCF4E];
    /* 0xCF4E */ u8 _CF4E[4][4];
} lbl_80354768;

// .data of rep_1B20
extern u8 lbl_3_data_FAA8[3][9];
// .data of rep_1BC8's neighbours
extern u8 lbl_3_data_10578[0x20];

extern void* ARAMTransfer(void* entry, int arg1, int arg2, u32 aram);
extern void TextSetPadMask(int arg0, int arg1, int arg2, int arg3);

extern BOOL ModelsLoadStep(int team);

extern void possiblyTransitionBlackScreen(void);
extern void* fn_800B0A5C_insertQueue(void (*callback)(void), s32 arg1);
extern void ModelRelease(int arg);
extern BOOL fn_80014F40(s16 id);
extern BOOL fn_80014D4C(s16 id);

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
    case 18:
        GameLoadStep();
        break;
    case 10:
        PracticeMenuTick();
        break;
    case 11:
        PracticePitchingTick();
        break;
    case 12:
        PracticeBattingTick();
        break;
    case 13:
        PracticeFieldingTick();
        break;
    case 14:
        PracticeRunningTick();
        break;
    case 15:
    case 16:
        PracticeFreeTick();
        break;
    case 17:
        g_GameLogic.framesOfExitingToMenu = 1;
        break;
    }
    SoundUpdateBallFlight();
    if (g_GameLogic.gameStatus == 1 || g_GameLogic.gameStatus == 2) {
        if (lbl_3_common_bss_32724._9E >= 0 && fn_80014F40(lbl_3_common_bss_32724._9E)) {
            lbl_3_common_bss_32724._9E = -1;
        }
        if (lbl_3_common_bss_32724._A0 >= 0 && fn_80014D4C(lbl_3_common_bss_32724._A0)) {
            lbl_3_common_bss_32724._A0 = -1;
        }
    }
}

// .text:0x000B43E8 size:0x444 mapped:0x806F347C
void GameLoadStep(void) {
    u8 team;

    switch (g_GameLogic._125) {
    case 0:
        PracticeSetupTeams();
        team = lbl_80366158._27;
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
        lbl_80366B18.fonts[5] = ARAMTransfer(lbl_3_data_10578, 0, 1, 0);
        g_GameLogic._125++;
        break;
    case 2:
        if (lbl_803C6CF8.transfer.idle == 1) {
            FixupOffsetTable(lbl_80366B18.fonts[5]);
            lbl_3_common_bss_34C58._2C = 0;
            g_GameLogic._125++;
            TextSetPadMask(g_Practice._192, -1, -1, -1);
        }
        break;
    case 3:
        if (LoadCharSoundGroup(0)) {
            lbl_3_common_bss_34C58._2C = 0;
            g_GameLogic._125++;
        }
        break;
    default:
        g_Practice._19C = 0;
        lbl_8036E548._2D77 = 0;
        lbl_8036E548._2D7B = 0;
        lbl_8036E548._2D7C = 0;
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
                   &lbl_8034E9A0.characters[g_GameLogic.battingOrderAndPositionMapping[team][i + 1][0]],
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
    memcpy(&inMemRoster[team][slot], &lbl_8034E9A0.characters[charID], sizeof(CharacterStats));
    if (handedness >= 0) {
        if (handedness == 0 || handedness == 1) {
            inMemRoster[team][slot].stats.FieldingArm = 0;
        } else {
            inMemRoster[team][slot].stats.FieldingArm = 1;
        }
        if (handedness == 0 || handedness == 2) {
            inMemRoster[team][slot].stats.BattingStance = 0;
        } else {
            inMemRoster[team][slot].stats.BattingStance = 1;
        }
    }
}

// .text:0x000B3FE8 size:0x13C mapped:0x806F307C
void PracticeInitSession(void) {
    int i;
    int j;

    fn_800B0A5C_insertQueue(possiblyTransitionBlackScreen, 2);
    fn_800B0A5C_insertQueue(DrawStadiumSkyTask, 4);
    lbl_8036E548._307E = 0;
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
    u8 result = lbl_800E8558[id].baseId;
    return result;
}

static inline u8 characterSet(int id) {
    u8 result = lbl_800E8558[id].set;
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
        case 0:
            break;
        case 1:
            second = 1;
            break;
        case 2:
            second = 1;
            break;
        case 3:
            return TRUE;
        case 4:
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
        if (second >= 0 && lbl_800E8558[first].set == lbl_800E8558[second].set) {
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
                if (oldId != lbl_800E8558[first].baseId) {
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
            if (g_GameLogic.secondaryGameMode == 14) {
                setInMemRunnerConstants(i - 1, i);
            }
            runner->runnerOnFieldOrOutOrScored = 1;
        } else {
            runner->runnerOnFieldOrOutOrScored = 0;
            runner->rosterID = -1;
        }
    }
}

// .text:0x000B3B70 size:0x60 mapped:0x806F2C04
void PracticeSetupSceneState(void) {
    g_GameLogic.freeFieldingPracticeInd = 0;
    g_Practice.instructionNumber = -1;
    g_Practice.transitioningIndicator = 0;
    lbl_8036E548._307E = 1;
    lbl_8036E548._307A = 1;
    GameSceneClearPitchEffects();
    MusicInitForScene();
    FieldersInitReaction();
}
