#include "game/practice_select.h"
#include "game/pause_state.h"
#include "static/team_setup.h"
#include "static/scene.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "musyx/musyx.h"
#include "game/m_sound.h"
#include "game/practice_mode.h"
#include "game/game_loop.h"
#include "game/minigame_flow.h"
#include "static/screen_fade.h"
#include "static/static_80062578.h"
#include "static/voice_state.h"
#include "game/hud_state.h"
#include "static/model_work.h"
#include "static/model.h"
#include "static/sound_system.h"

extern u8 CharSelectGridPick(int);
extern void CharSelectSetCursors(int, int, int, int, int, int);
extern void CharSelectGridOpen(int, int, int, int, int, int);
extern void CharSelectSetCellOwner(int, int, int);
extern int CharSelectMoveCursor(int, u16, u16, u16, int);
extern void MessageWindowClose(void); // char_select.h return types change the code

extern u8 gSfxVolumes[0x10];

// In practice_menu's .data range
extern u8 lbl_3_data_FAC4[8];
extern u8 lbl_3_data_FACC[][5];
extern u8 lbl_3_data_FC18[4];

// .text:0x000B5D78 size:0x104 mapped:0x806F4E0C
void PracticeMenuTick(void) {
    if (g_Practice.returnToPracticeMenuState != 0) {
        PracticeMenuRestartMusic();
        return;
    }
    if (g_Practice.practiceMenu_framesOnCurrMenuScreen < 0xFFFE) {
        g_Practice.practiceMenu_framesOnCurrMenuScreen++;
    } else {
        g_Practice.practiceMenu_framesOnCurrMenuScreen = 0xFFFF;
    }
    switch (g_Practice.practiceType_1) {
    case 0:
        PracticeTopMenuStep();
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        PracticeLevelMenuStep();
        break;
    case 6:
        CharacterSelectStep();
        break;
    }
}

// .text:0x000B5D4C size:0x2C mapped:0x806F4DE0
void SetPracticeType(int type) {
    g_Practice.practiceType_1 = type;
    g_Practice.practiceState = 0;
    g_GamePauseState._1D2 = 0;
    g_Practice.practiceMenu_framesOnCurrMenuScreen = 0;
    g_Practice.framesInCurrTransitionState = 0;
}

// .text:0x000B5CB4 size:0x98 mapped:0x806F4D48
void PracticeMenuRestartMusic(void) {
    switch (g_Practice.returnToPracticeMenuState) {
    case 1:
        SoundSetVolumeMode(-1);
        g_Practice.returnToPracticeMenuState = 2;
        gMusicState._2C = 0;
        gMusicState._2A = 1;
        gMusicState._24 = 1;
    case 2:
        g_Practice.returnToPracticeMenuState = 3;
        break;
    default:
        InsertQueue(LoopSound0Task, 1);
        g_Practice.returnToPracticeMenuState = 0;
        break;
    }
}

// .text:0x000B5818 size:0x49C mapped:0x806F48AC
void PracticeTopMenuStep(void) {
    switch (g_Practice.practiceState) {
    case 0:
        g_Practice.subMenuCursor = 0;
        g_Practice.framesSincePracticeMenuDefaultTransition = 0;
        PracticeSetupTeams();
        if (g_Practice._1DA != 0) {
            SetPracticeState(1);
        } else {
            SetPracticeState(2);
        }
        g_Practice._1DA = 0;
        break;
    case 1:
        if (gModelSystem._2D7B >= 10) {
            SetPracticeState(2);
        }
        break;
    case 2:
        changeScene(6, 6);
        SetPracticeState(3);
        break;
    case 3:
        if (g_Practice.framesSincePracticeMenuDefaultTransition > 30) {
            SetPracticeState(4);
        }
        break;
    case 4:
        PracticeTopMenuInput();
        g_Practice.framesSincePracticeMenuDefaultTransition = 0;
        break;
    case 5:
        if (g_Practice._19C != 0) {
            SetPracticeState(6);
        }
        break;
    case 6:
        if (gGameScene._BB == 0) {
            switch (g_Practice.practiceType_2) {
            case PRACTICE_TYPE_PITCHING:
                SetPracticeType(1);
                break;
            case PRACTICE_TYPE_BATTING:
                SetPracticeType(2);
                break;
            case PRACTICE_TYPE_FIELDING:
                SetPracticeType(3);
                break;
            case PRACTICE_TYPE_BASERUNNING:
                SetPracticeType(4);
                break;
            case PRACTICE_TYPE_FREEPLAY:
                SetPracticeType(5);
                break;
            }
        }
        break;
    case 7:
        switch (ExitMenuPollYesNo(g_Controls[gSystem._27].newButtonInput)) {
        case 1:
            if (g_Practice._1B1 != 0) {
                MessageWindowClose();
                ResetEndGameStage();
            } else {
                changeScene(4, 6);
            }
            SetPracticeState(8);
            break;
        case 2:
            SetPracticeState(4);
            break;
        }
        break;
    case 8:
        if (g_Practice._19C != 0) {
            if (g_Practice._1B1 != 0) {
                if (GameEndSaveStep(3) != 0) {
                    changeScene(4, 6);
                    g_Practice._1B1 = 0;
                }
            } else if (gScreenFade._13 != 0) {
                LoopSound0Stop();
                MessageWindowClose();
                SetSecondaryGameMode(17);
                gModelSystem._307A = 0;
            }
        }
        break;
    }
    if (g_Practice._19C == 0 && ModelsLoadStep(g_GameLogic.teamFielding) != 0) {
        g_Practice._19C = 1;
    }
}

// .text:0x000B5694 size:0x184 mapped:0x806F4728
void PracticeTopMenuInput(void) {
    InputStruct* input = &g_Controls[g_Practice.homeAway];

    if (gGameScene._BB == 0) {
        if (input->newButtonInput & 0x100) {
            SetPracticeState(5);
            sndFXStartEx(440, gSfxVolumes[1], 63, 0);
        } else if (input->newButtonInput & 0x200) {
            ResetExitMenuTimer();
            SetPracticeState(7);
            sndFXStartEx(441, gSfxVolumes[2], 63, 0);
        } else if (input->repeatButtonInput & 1) {
            if (g_Practice.practiceType != 0) {
                g_Practice.practiceType--;
            } else {
                g_Practice.practiceType = 4;
            }
            gGameScene._BD = 1;
            sndFXStartEx(439, gSfxVolumes[0], 63, 0);
        } else if (input->repeatButtonInput & 2) {
            if (++g_Practice.practiceType >= 5) {
                g_Practice.practiceType = 0;
            }
            gGameScene._BD = 2;
            sndFXStartEx(439, gSfxVolumes[0], 63, 0);
        }
    }
    g_Practice.practiceType_2 = lbl_3_data_FAC4[g_Practice.practiceType];
    gGameScene._B9 = g_Practice.practiceType;
}

// .text:0x000B51E4 size:0x4B0 mapped:0x806F4278
void PracticeLevelMenuStep(void) {
    switch (g_Practice.practiceState) {
    case 0:
        g_Practice._19D = 0;
        gModelSystem._2D77 = 0;
        gModelSystem._2D7B = 0;
        gModelSystem._2D7C = 0;
        PracticeSetupTeams();
        if (g_Practice.practiceType_2 == PRACTICE_TYPE_PITCHING) {
            RosterSetCharacter(0, 0, 0, -1);
        } else if (g_Practice.practiceType_2 == PRACTICE_TYPE_BATTING) {
            RosterSetCharacter(0, 0, 1, -1);
            RosterSetCharacter(1, 0, 0, -1);
        } else if (g_Practice.practiceType_2 == PRACTICE_TYPE_FIELDING) {
            RosterSetCharacter(0, 0, 0, -1);
            RosterSetCharacter(1, 0, 1, -1);
        } else if (g_Practice.practiceType_2 == PRACTICE_TYPE_BASERUNNING) {
            RosterSetCharacter(1, 0, lbl_3_data_FC18[1], -1);
            RosterSetCharacter(1, 1, lbl_3_data_FC18[2], -1);
            RosterSetCharacter(1, 2, lbl_3_data_FC18[3], -1);
        }
        g_Practice.framesSincePracticeMenuDefaultTransition = 0;
        SetPracticeState(1);
        break;
    case 1:
        if (g_Practice._19C != 0 && g_Practice.framesSincePracticeMenuDefaultTransition > 30) {
            SetPracticeState(2);
        }
        break;
    case 2:
        PracticeLevelMenuInput();
        break;
    case 3:
        g_Practice.framesSincePracticeMenuDefaultTransition = 0;
        SetPracticeState(4);
        break;
    case 4:
        if (g_Practice._19D == 0) {
            g_Practice.framesSincePracticeMenuDefaultTransition = 0;
        } else if (g_Practice.framesSincePracticeMenuDefaultTransition >= 30) {
            if (g_Practice.framesSincePracticeMenuDefaultTransition == 30) {
                if (g_Practice.practiceType_2 != PRACTICE_TYPE_FREEPLAY) {
                    changeScene(3, 6);
                }
            } else if (gScreenFade._13 != 0 || g_Practice.practiceType_2 == PRACTICE_TYPE_FREEPLAY) {
                switch (g_Practice.practiceType_2) {
                case PRACTICE_TYPE_PITCHING:
                    SetSecondaryGameMode(11);
                    break;
                case PRACTICE_TYPE_BATTING:
                    SetSecondaryGameMode(12);
                    break;
                case PRACTICE_TYPE_FIELDING:
                    SetSecondaryGameMode(13);
                    break;
                case PRACTICE_TYPE_BASERUNNING:
                    SetSecondaryGameMode(14);
                    break;
                case PRACTICE_TYPE_FREEPLAY:
                    SetPracticeType(6);
                    break;
                }
                if (g_Practice.practiceType_2 != PRACTICE_TYPE_FREEPLAY) {
                    LoopSound0Stop();
                }
                SetTutorialState(0);
            }
        }
        break;
    case 5:
        if (g_Practice._19D != 0) {
            SetPracticeState(6);
        }
        break;
    case 6:
        g_Practice.framesSincePracticeMenuDefaultTransition = 0;
        SetPracticeState(7);
        break;
    case 7:
        if (g_Practice.framesSincePracticeMenuDefaultTransition >= 15) {
            SetPracticeType(0);
        }
        break;
    }
    if (g_Practice._19C == 0) {
        if (ModelsLoadStep(g_GameLogic.teamFielding) != 0) {
            g_Practice._19C = 1;
        }
    } else if (g_Practice._19D == 0 && ModelsLoadStep(g_GameLogic.teamFielding) != 0) {
        g_Practice._19D = 1;
    }
}

// .text:0x000B5090 size:0x154 mapped:0x806F4124
void PracticeLevelMenuInput(void) {
    InputStruct* input = &g_Controls[g_Practice.homeAway];
    int count = lbl_3_data_FACC[g_Practice.practiceType_2][0];

    if (input->newButtonInput & 0x100) {
        g_Practice.practiceLevel = lbl_3_data_FACC[g_Practice.practiceType_2][g_Practice.subMenuCursor + 1];
        sndFXStartEx(440, gSfxVolumes[1], 63, 0);
        SetPracticeState(3);
    } else if (input->newButtonInput & 0x200) {
        SetPracticeState(5);
        sndFXStartEx(441, gSfxVolumes[2], 63, 0);
    } else if (input->repeatButtonInput & 8) {
        if (g_Practice.subMenuCursor != 0) {
            g_Practice.subMenuCursor--;
        } else {
            g_Practice.subMenuCursor = count - 1;
        }
        sndFXStartEx(439, gSfxVolumes[0], 63, 0);
    } else if (input->repeatButtonInput & 4) {
        if (++g_Practice.subMenuCursor >= count) {
            g_Practice.subMenuCursor = 0;
        }
        sndFXStartEx(439, gSfxVolumes[0], 63, 0);
    }
}

// .text:0x000B4C40 size:0x450 mapped:0x806F3CD4
void CharacterSelectStep(void) {
    int i;
    int flags[4];

    if (g_GameLogic._125 <= 2) {
        for (i = 0; i < 4; i++) {
            g_Minigame._19E8[i]._8 = g_Minigame._19E8[i]._7;
            g_Minigame._19E8[i]._7 = 1;
        }
    }
    switch (g_Practice.practiceState) {
    case 0:
        for (i = 0; i < 4; i++) {
            flags[i] = 0;
        }
        flags[g_Practice.homeAway] = 1;
        CharSelectGridOpen(flags[0], flags[1], flags[2], flags[3], 1, 1);
        CharSelectSetCursors(0, 0, 0, 0, 0, 0);
        for (i = 0; i < 4; i++) {
            g_Minigame._19E8[i]._2 = -1;
            g_Minigame._19E8[i]._1 = 0;
            g_Minigame._19D2[i] = 20;
            {
                CharacterStats* stats = &gGameSetup.characters[g_Minigame._19E8[i]._0];
                g_Minigame.battingHandedness[i] = stats->stats.BattingStance + stats->stats.FieldingArm * 2;
            }
        }
        gModelSystem._2D77 = 0;
        gModelSystem._307A = 5;
        g_Minigame._1A0C = -1;
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        g_Practice._1D9 = 0;
        g_Practice.practiceState++;
        for (i = 0; i < 4; i++) {
            g_Minigame._1A13[i] = 1;
        }
        break;
    case 1:
        changeScene(1, 6);
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
            g_Minigame._19E8[g_Practice.homeAway]._0 =
                CharSelectMoveCursor(g_Practice.homeAway, g_Controls[g_Practice.homeAway].buttonInput,
                            g_Controls[g_Practice.homeAway].newButtonInput, g_Controls[g_Practice.homeAway].repeatButtonInput, 0);
            g_Minigame.battingHandedness[g_Practice.homeAway] =
                gGameSetup.characters[g_Minigame._19E8[g_Practice.homeAway]._0].stats.BattingStance +
                gGameSetup.characters[g_Minigame._19E8[g_Practice.homeAway]._0].stats.FieldingArm * 2;
        }
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > 30) {
            g_Minigame._19DE = 0;
            g_Practice.practiceState++;
        }
        break;
    case 2:
        PracticeCharSelectInput();
        RosterSetCharacter(0, 0, g_Minigame._19E8[g_Practice.homeAway]._0, g_Minigame.battingHandedness[g_Practice.homeAway]);
        gMusicState._2C = 0;
        break;
    case 3:
        if (PracticeLoadCharSounds()) {
            if (g_GameLogic.FrameCountOfCurrentAtBat_Copy >= 90) {
                changeScene(3, 6);
            }
            if (gScreenFade._13 != 0) {
                g_Practice.practiceState++;
            }
        }
        break;
    case 4:
        if (g_Practice.practiceLevel == 4) {
            SetSecondaryGameMode(12);
        } else if (g_Practice.practiceLevel == 5) {
            SetSecondaryGameMode(11);
        } else if (g_Practice.practiceLevel == 6) {
            SetSecondaryGameMode(15);
        } else {
            SetSecondaryGameMode(16);
        }
        LoopSound0Stop();
        SetTutorialState(0);
        break;
    case 5:
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        g_Practice.practiceState++;
        break;
    case 6:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy >= 15) {
            SetPracticeType(5);
        }
        break;
    }
    if (g_Practice.practiceState >= 2) {
        CharSelectLoadPickedModels();
    }
}

// .text:0x000B49D4 size:0x26C mapped:0x806F3A68
void PracticeCharSelectInput(void) {
    int i;
    int prev;
    int sel;

    for (i = 0; i < 4; i++) {
        if (i != g_Practice.homeAway) {
            continue;
        }
        if (g_Minigame._19D2[i] < 0xFFFE) {
            g_Minigame._19D2[i]++;
        } else {
            g_Minigame._19D2[i] = 0xFFFF;
        }
        if ((g_Controls[i].newButtonInput & 0x100) && g_Minigame._19E8[i]._0 >= 0 && g_Minigame._19E8[i]._6 == 0) {
            if (gCharSelectGrid._7F[i] < 0 && g_Minigame._19E8[i]._0 == g_Minigame._19E8[i]._2 &&
                g_Minigame._19E8[i]._4 == g_Minigame._19E8[i]._5 && g_Minigame._19E8[i]._7 != 0 && g_Minigame._19E8[i]._8 != 0) {
                g_Minigame._19E8[i]._1 = 1;
                CharSelectSetCellOwner(i, g_Minigame._19E8[i]._0, 1);
                PlayCharSelectVoice(g_Minigame._19E8[i]._0);
                g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
                g_Practice.practiceState = 3;
            }
        } else if (g_Controls[i].newButtonInput & 0x200) {
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            g_Practice.practiceState = 5;
            sndFXStartEx(441, gSfxVolumes[2], 63, 0);
            return;
        } else {
            prev = g_Minigame._19E8[i]._0;
            sel = CharSelectMoveCursor(i, g_Controls[i].buttonInput, g_Controls[i].newButtonInput, g_Controls[i].repeatButtonInput, 0);
            if (sel >= 0) {
                g_Minigame._19E8[i]._0 = sel;
                if (prev != g_Minigame._19E8[i]._0) {
                    g_Minigame._19D2[i] = 0;
                    g_Minigame.battingHandedness[i] =
                        gGameSetup.characters[g_Minigame._19E8[i]._0].stats.BattingStance +
                        gGameSetup.characters[g_Minigame._19E8[i]._0].stats.FieldingArm * 2;
                }
                g_Minigame._19E8[i]._6 = 0;
            } else {
                g_Minigame._19E8[i]._0 = CharSelectGridPick(i);
                g_Minigame._19E8[i]._6 = 1;
                g_Minigame._19E8[i]._7 = 0;
            }
        }
        if (g_Controls[i].newButtonInput & 0x400) {
            g_Minigame.battingHandedness[i]++;
            if (g_Minigame.battingHandedness[i] > 3) {
                g_Minigame.battingHandedness[i] = 0;
            }
            sndFXStartEx(439, gSfxVolumes[0], 63, 0);
        }
    }
}
