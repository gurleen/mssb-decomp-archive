#include "game/practice_running.h"
#include "game/hud_state.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/game_loop.h"
#include "game/practice_mode.h"
#include "game/practice_menu.h"
#include "game/game_flow.h"
#include "game/game_scene.h"
#include "game/baserunning.h"
#include "game/play_motion.h"
#include "game/ball_physics.h"
#include "game/pitcher.h"
#include "game/game_batter.h"
#include "game/fielding.h"
#include "game/play_call_queue.h"
#include "game/player_constants.h"
#include "game/practice_instruction_end.h"
#include "game/ai_game.h"
#include "static/screen_fade.h"
#include "static/model.h"
#include "game/play_state.h"
#include "static/model_work.h"

extern u8 lbl_3_data_FAF4[4][4];
extern u8 lbl_3_data_FC08[4][4];
extern void* lbl_3_data_FC20[4];
extern void* lbl_3_data_10010[4];
extern u8 lbl_803CBC3C[];

extern struct {
    /* 0x0000 */ u8 _0000[0xCF4E];
    /* 0xCF4E */ u8 _CF4E[4][4];
} lbl_80354768;

// .text:0x000B77DC size:0x1D0 mapped:0x806F6870
void PracticeRunningTick(void) {
    switch (g_Practice.tutorialState) {
    case 0:
        PracticeRunningSetup();
        break;
    case 1:
        PracticeRunningUpdate();
        break;
    case 2:
        if (PracticeSkipInstructionStep() == 0) {
            PracticeRunningUpdate();
        } else {
            PracticeShowTip(g_Practice.practiceLevel + 12, 0);
            SetGameStatus(7);
        }
        break;
    case 3:
        PracticeRunningUpdate();
        break;
    }
}

// .text:0x000B7794 size:0x48 mapped:0x806F6828
void PracticeRunningEnter(void) {
    g_Practice._1E8 = 1;
    g_Practice._1E9 = 1;
    g_Practice._1EA = 0;
    g_Practice._1EB = 0;
    g_Practice._1E7 = 0;
    SetTutorialState(0);
}

// .text:0x000B777C size:0x18 mapped:0x806F6810
void fn_3_B777C(u8 arg0) {
    g_Practice._1E5 = arg0;
    g_Practice.maybeCommandData[2] = 0;
}

// .text:0x000B7620 size:0x15C mapped:0x806F66B4
void PracticeRunningSetup(void) {
    switch (g_Practice.practiceState) {
    case 0:
        g_GameLogic.currentBatterPerTeam[0] = 1;
        g_GameLogic.currentBatterPerTeam[1] = 1;
        gModelSystem._307D = 0;
        g_Practice._1AB[0] = lbl_3_data_FC08[g_Practice.practiceLevel][0];
        g_Practice._1AB[1] = lbl_3_data_FC08[g_Practice.practiceLevel][1];
        g_Practice._1AB[2] = lbl_3_data_FC08[g_Practice.practiceLevel][2];
        g_Practice._1AB[3] = lbl_3_data_FC08[g_Practice.practiceLevel][3];
        PracticePlaceRunners();
        gGameScene._9A = 0;
        lbl_803CBC3C[2] = 0;
        g_Practice._1D9 = 0;
        SetPracticeState(1);
        break;
    case 1:
        if (LoadRunnerModels() != 0) {
            SetPracticeState(4);
        }
        break;
    case 4:
        if (PracticeLoadCharSounds() != 0) {
            SetPracticeState(7);
        }
        break;
    case 7:
        PracticeSetupSceneState();
        PracticeResetInstruction();
        g_Practice.commandList = lbl_3_data_10010[g_Practice.practiceLevel];
        changeScene(1, 6);
        SetGameStatus(7);
        SetTutorialState(1);
        break;
    }
}

// .text:0x000B7184 size:0x49C mapped:0x806F6218
void PracticeRunningUpdate(void) {
    g_GameLogic.hudElementLoadingInd = 0;
    if (g_Ball.totalFramesAtPlay < 0x7FFE) {
        g_Ball.totalFramesAtPlay++;
    } else {
        g_Ball.totalFramesAtPlay = 0x7FFF;
    }
    if (g_Practice._1C7 != 0) {
        PostGameMenuStep();
        return;
    }
    if (PracticeTipUpdate() != 0) {
        RunnersUpdate();
        return;
    }
    if (g_Practice.instructionNumber >= 0) {
        PracticeInstructionUpdate();
        if (g_Practice.readyToMoveToNextInstruction != 0) {
            return;
        }
        if (g_Practice.tutorialState == 2) {
            return;
        }
    } else if (PracticeRunningCheckClear() != 0) {
        return;
    }
    if (g_Practice.frames_sinceMovedToFromMenu < 0xFFFE) {
        g_Practice.frames_sinceMovedToFromMenu++;
    } else {
        g_Practice.frames_sinceMovedToFromMenu = 0xFFFF;
    }
    switch (g_GameLogic.gameStatus) {
    case GAME_STATUS_DEFAULT:
        PracticeRunningNewPlay();
        break;
    case GAME_STATUS_LIVE_BALL:
        PracticeRunningStep();
        break;
    case GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY:
        PracticeRunningResetPlay();
        break;
    }
    g_Strikes.strikes = 0;
    g_Strikes.balls = 0;
    g_Strikes.outs = 0;
}

// .text:0x000B707C size:0x108 mapped:0x806F6110
int PracticeRunningCheckClear(void) {
    if (g_Practice.pauseMenuLoading != 0) {
        return 0;
    }
    if (g_Practice.guidedPracticeCompletionRelated == 0) {
        return 0;
    }
    if (g_PlayCallQueue._07 != 0) {
        return 0;
    }
    if (++g_Practice._186 > 150) {
        if (g_Practice._1B2[g_Practice.practiceType_2][g_Practice.practiceLevel] == 0) {
            g_Practice._1B1 = 1;
            g_Practice._1B2[g_Practice.practiceType_2][g_Practice.practiceLevel] = 1;
            lbl_80354768._CF4E[g_Practice.practiceType_2][g_Practice.practiceLevel] = 1;
        }
        g_Practice._1C7 = 1;
        PracticeResetPause();
        PracticeShowTip(g_Practice.practiceLevel + 12, 1);
        return 1;
    }
    return 0;
}

// .text:0x000B6F6C size:0x110 mapped:0x806F6000
void PracticeRunningResetPlay(void) {
    RunnersPlaceOnBases();
    GameSceneResetPitcherCueFlag();
    g_Strikes.strikes = 0;
    g_Strikes.balls = 0;
    g_GameLogic._125 = 1;
    g_GameLogic.pre_PostMiniGameInd = 1;
    g_GameLogic.minigameLastTurnSuccessInd = 1;
    PracticeRunningNewPlay();
    ResetPlayMotionState(0);
}

// .text:0x000B6E98 size:0xD4 mapped:0x806F5F2C
void PracticeRunningNewPlay(void) {
    ResetPlayersForNewPlay();
    g_Strikes.storedOuts = g_Strikes.outs;
    g_Strikes.runnerIndexForEachOutThisPitch[0] = -1;
    g_Strikes.runnerIndexForEachOutThisPitch[1] = -1;
    g_Strikes.runnerIndexForEachOutThisPitch[2] = -1;
    g_Strikes.GameControls_StrikeBallBitVector = g_Strikes.balls + g_Strikes.strikes * 16;
    g_Strikes.allForcedRunnersReachedTheirBaseInd = 0;
    g_Ball.totalFramesAtPlay = 0;
    g_FieldingLogic._10E = 0;
    g_FieldingLogic._0EE = 0;
    g_FieldingLogic._10F = 0;
    g_FieldingLogic._110 = 0;
    g_FieldingLogic._128 = 0;
    g_FieldingLogic._129 = 0;
    g_RunningLogic._13 = 0;
    g_GameLogic.pre_PostMiniGameInd = 0;
    g_GameLogic.minigameLastTurnSuccessInd = 0;
    g_Practice._1EC = 0;
    g_Practice._1ED = 0;
    changeScene(1, 6);
    SetGameStatus(2);
    GameSceneClearPlayState();
}

// .text:0x000B6D80 size:0x118 mapped:0x806F5E14
void PracticeRunningStep(void) {
    if (g_Practice.instructionNumber < 0 && PracticeCheckStartPause() != 0) {
        return;
    }
    RunnersUpdate();
    PracticeRunningPlayTimeout();
}

// .text:0x000B6C9C size:0xE4 mapped:0x806F5D30
void PracticeRunningPlayTimeout(void) {
    if (g_Practice.instructionNumber >= 0) {
        if (g_Practice.allowPlayToEndIndicator == 0) {
            g_FieldingLogic._0AE = 0;
            return;
        }
    } else {
        if (g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
            g_Practice.guidedPracticeCompletionRelated = 1;
        }
        return;
    }
    if (g_FieldingLogic._0AE < 0x7FFE) {
        g_FieldingLogic._0AE++;
    } else {
        g_FieldingLogic._0AE = 0x7FFF;
    }
    if (g_FieldingLogic._0AE >= 60) {
        PracticeRunningEndPlay();
    } else if (g_FieldingLogic._0AE == 54) {
        changeScene(3, 6);
    }
}

// .text:0x000B6C50 size:0x4C mapped:0x806F5CE4
void PracticeRunningEndPlay(void) {
    g_Practice.allowPlayToEndIndicator = 0;
    g_GameLogic.pre_PostMiniGameInd = 1;
    g_GameLogic.minigameLastTurnSuccessInd = 1;
    AiRecordPitch();
    SetGameStatus(7);
}

// .text:0x000B6BA4 size:0xAC mapped:0x806F5C38
void PracticePitchingTick(void) {
    switch (g_Practice.tutorialState) {
    case 0:
        PracticePitchingSetup();
        break;
    case 1:
        PracticePitchingUpdate();
        break;
    case 2:
        if (PracticeSkipInstructionStep() == 0) {
            PracticePitchingUpdate();
        } else {
            PracticeShowTip(g_Practice.practiceLevel, 0);
            SetGameStatus(7);
        }
        break;
    case 3:
        PracticePitchingUpdate();
        break;
    }
    g_GameLogic.TeamStars[1] = 5;
    g_GameLogic.TeamStars[0] = 5;
}

// .text:0x000B6B70 size:0x34 mapped:0x806F5C04
void PracticePitchingEnter(void) {
    g_Practice._1DB = 0;
    SetTutorialState(0);
}

// .text:0x000B6994 size:0x1DC mapped:0x806F5A28
void PracticePitchingSetup(void) {
    switch (g_Practice.practiceState) {
    case 0:
        if (g_Practice.practiceType_2 == PRACTICE_TYPE_FREEPLAY) {
            RosterSetCharacter(0, 0, g_Minigame._19E8[g_Practice.homeAway]._0, g_Minigame.battingHandedness[g_Practice.homeAway]);
            setInMemPitcherConstants(0);
            setInMemFielderConstants(0, 0);
        } else {
            setInMemPitcherConstants(0);
            setInMemFielderConstants(0, 0);
        }
        g_GameLogic.currentBatterPerTeam[0] = 1;
        g_GameLogic.currentBatterPerTeam[1] = 1;
        gModelSystem._307D = 1;
        gGameScene._9C = 0;
        gModelSystem._2D77 = 0;
        gModelSystem._2D7B = 0;
        g_Practice._1D9 = 0;
        if (g_Practice.practiceType_2 == PRACTICE_TYPE_FREEPLAY) {
            SetPracticeState(1);
        } else {
            SetPracticeState(2);
        }
        break;
    case 1:
        if (ModelsLoadStep(g_GameLogic.teamFielding) != 0) {
            SetPracticeState(2);
        }
        break;
    case 2:
        if (PracticeWaitPitcherLoad() != 0) {
            SetPracticeState(4);
        }
        break;
    case 4:
        if (PracticeLoadCharSounds() != 0) {
            SetPracticeState(7);
        }
        break;
    case 7:
        PracticeSetupSceneState();
        if (g_Practice.practiceType_2 == PRACTICE_TYPE_FREEPLAY) {
            PracticeEndInstruction();
            SetTutorialState(3);
        } else {
            PracticeResetInstruction();
            g_Practice.commandList = lbl_3_data_FC20[g_Practice.practiceLevel];
            SetTutorialState(1);
        }
        changeScene(1, 6);
        SetGameStatus(7);
        break;
    }
}

// .text:0x000B6440 size:0x554 mapped:0x806F54D4
void PracticePitchingUpdate(void) {
    g_GameLogic.hudElementLoadingInd = 0;
    if (g_Practice._1C7 != 0) {
        PostGameMenuStep();
        return;
    }
    if (PracticeTipUpdate() != 0) {
        return;
    }
    if (g_Practice.instructionNumber >= 0) {
        PracticeInstructionUpdate();
        if (g_Practice.readyToMoveToNextInstruction != 0) {
            return;
        }
        if (g_Practice.tutorialState == 2) {
            return;
        }
    } else if (PracticePitchingCheckClear() != 0) {
        return;
    }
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
    case GAME_STATUS_DEFAULT:
        PracticePitchingNewPlay();
        break;
    case GAME_STATUS_AT_BAT:
        PracticePitchingAtBatStep();
        break;
    case GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY:
        PracticePitchingResetPlay();
        break;
    }
    g_Strikes.strikes = 0;
    g_Strikes.balls = 0;
    g_Strikes.outs = 0;
}

// .text:0x000B6320 size:0x120 mapped:0x806F53B4
int PracticePitchingCheckClear(void) {
    if (g_Practice.pauseMenuLoading != 0) {
        return 0;
    }
    if (g_Practice.guidedPracticeCompletionRelated == 0) {
        return 0;
    }
    if (g_Pitcher.miniGameRelated == 0) {
        return 0;
    }
    if (g_PlayCallQueue._07 != 0) {
        return 0;
    }
    if (++g_Practice._186 > 90) {
        if (g_Practice._1B2[g_Practice.practiceType_2][g_Practice.practiceLevel] == 0) {
            g_Practice._1B1 = 1;
            g_Practice._1B2[g_Practice.practiceType_2][g_Practice.practiceLevel] = 1;
            lbl_80354768._CF4E[g_Practice.practiceType_2][g_Practice.practiceLevel] = 1;
        }
        g_Practice._1C7 = 1;
        PracticeResetPause();
        PracticeShowTip(g_Practice.practiceLevel, 1);
        return 1;
    }
    return 0;
}

// .text:0x000B61C0 size:0x160 mapped:0x806F5254
void PracticePitchingResetPlay(void) {
    BallReset();
    PitcherResetState(0);
    setBatterContactConstants();
    ResetRunnersToBases();
    RunnersInit();
    SetupMinigameFielders();
    FieldingResetState();
    AiResetPitcherAndBatter();
    ResetPlayCallQueue();
    GameSceneResetPitcherCueFlag();
    g_Strikes.strikes = 0;
    g_Strikes.balls = 0;
    g_GameLogic._125 = 1;
    if (g_GameLogic.pre_PostMiniGameInd != 0) {
        g_GameLogic.minigameLastTurnSuccessInd = 1;
        g_GameLogic.hudElementLoadingInd = 1;
    } else {
        g_GameLogic.minigameLastTurnSuccessInd = 0;
    }
    g_GameLogic.pre_PostMiniGameInd = 0;
    g_GameLogic.minigameLastTurnSuccessInd = 0;
    PracticePitchingNewPlay();
    ResetPlayMotionState(0);
}

// .text:0x000B60F0 size:0xD0 mapped:0x806F5184
void PracticePitchingNewPlay(void) {
    ResetPlayersForNewPlay();
    g_Strikes.storedOuts = g_Strikes.outs;
    g_Strikes.runnerIndexForEachOutThisPitch[0] = -1;
    g_Strikes.runnerIndexForEachOutThisPitch[1] = -1;
    g_Strikes.runnerIndexForEachOutThisPitch[2] = -1;
    g_Strikes.GameControls_StrikeBallBitVector = g_Strikes.balls + g_Strikes.strikes * 16;
    g_Strikes.allForcedRunnersReachedTheirBaseInd = 0;
    g_Ball.totalFramesAtPlay = 0;
    g_FieldingLogic._10E = 0;
    g_FieldingLogic._0EE = 0;
    g_FieldingLogic._10F = 0;
    g_FieldingLogic._110 = 0;
    g_FieldingLogic._128 = 0;
    g_FieldingLogic._129 = 0;
    g_RunningLogic._13 = 0;
    g_GameLogic.pre_PostMiniGameInd = 0;
    g_GameLogic.minigameLastTurnSuccessInd = 0;
    g_Practice.guidedPracticeCompletionRelated2 = 0;
    changeScene(1, 6);
    SetGameStatus(1);
    GameSceneClearPlayState();
}

// .text:0x000B5F7C size:0x174 mapped:0x806F5010
void PracticePitchingAtBatStep(void) {
    if (g_Practice.instructionNumber < 0 && PracticeCheckStartPause() != 0) {
        return;
    }
    PitcherUpdate();
    if (g_Practice._1DB != 0) {
        atBat_batter();
        RunnersUpdate();
    }
    FieldingUpdateInput();
    if (g_Practice.instructionNumber < 0 && g_Practice.guidedPracticeCompletionRelated2 == 0) {
        PracticePitchingCountPitch();
    }
}

// .text:0x000B5E7C size:0x100 mapped:0x806F4F10
void PracticePitchingCountPitch(void) {
    if (g_Practice.practiceType_2 == PRACTICE_TYPE_FREEPLAY) {
        return;
    }
    if (g_Pitcher.pitcherActionState != PITCHER_ACTION_STATE_NO_CONTACT) {
        return;
    }
    switch (g_Practice.practiceLevel) {
    case 0:
        g_Practice.guidedPracticeCounter++;
        break;
    case 1:
        if (g_Pitcher.ChargePitchType >= 2) {
            g_Practice.guidedPracticeCounter++;
        }
        break;
    case 2:
        if (g_Pitcher.TypeOfPitch == 2) {
            g_Practice.guidedPracticeCounter++;
        }
        break;
    case 3:
        if (g_Pitcher.starPitchType != 0) {
            g_Practice.guidedPracticeCounter++;
        }
        break;
    }
    if (g_Practice.guidedPracticeCounter >= lbl_3_data_FAF4[g_Practice.practiceType_2][g_Practice.practiceLevel]) {
        g_Practice.guidedPracticeCompletionRelated = 1;
    }
    g_Practice.guidedPracticeCompletionRelated2 = 1;
}
