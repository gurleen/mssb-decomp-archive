#include "header_rep_data.h"
#include "game/hud_state.h"
#include "game/roster_state.h"
#include "game/pause_state.h"
#include "static/team_setup.h"
#include "static/mission_tables.h"
#include "static/challenge_missions.h"
#include "game/gameplay_tables.h"
#include "game/scoreboard.h"
#include "game/replay_scene.h"
#include "static/scene.h"
#include "game/play_state.h"
#include "game/pad_input.h"
#include "static/UnknownHomes_Static.h"
#include "static/character_effects.h"
#include "game/game_flow.h"
#include "musyx/musyx.h"
#include "Dolphin/rand.h"
#include "game/game_loop.h"
#include "game/pitcher.h"
#include "game/player_constants.h"
#include "game/game_scene.h"
#include "game/stadium_render.h"
#include "game/ball_physics.h"
#include "game/game_batter.h"
#include "game/baserunning.h"
#include "game/ai_game.h"
#include "game/fielding.h"
#include "game/cutscene.h"
#include "game/game_pause_menu.h"
#include "game/stadium_effects.h"
#include "game/match_stats.h"
#include "game/camera.h"
#include "game/m_sound.h"
#include "game/play_call_queue.h"
#include "game/play_motion.h"
#include "game/game_math.h"
#include "game/star_missions.h"
#include "game/practice_menu.h"
#include "game/replay.h"
#include "game/play_result.h"
#include "static/voice_state.h"
#include "static/dvd_work.h"
#include "static/cameras.h"
#include "static/sound_system.h"
#include "static/dvdsys.h"
#include "static/static_80062578.h"
#include "static/screen_fade.h"
#include "static/spani_default.h"
#include "static/mcard_tasks.h"
#include "static/char_select.h"
#include "game/game_enums.h"
#include "game/UnknownHomes_Game.h"

extern u8 lbl_803CBC3C[];

extern struct {
    /* 0x00 */ u32 _00;
} lbl_3_data_228;

extern BOOL ModelPreloadRunnerModelStep(s16 id);
extern BOOL ModelPreloadBatterAnimStep(s16 id);
extern BOOL ModelPreloadBatterModelStep(s16 id);
extern int ModelLoadCatcherAnimStep(s16);

extern struct {
    /* 0x0000 */ u8 _0000[0x2D77];
    /* 0x2D77 */ u8 _2D77;
    /* 0x2D78 */ u8 _2D78[0x2D7B - 0x2D78];
    /* 0x2D7B */ u8 _2D7B;
    /* 0x2D7C */ u8 _2D7C;
    /* 0x2D7D */ u8 _2D7D[0x3081 - 0x2D7D];
    /* 0x3081 */ u8 _3081;
    /* 0x3082 */ u8 _3082;
    /* 0x3083 */ u8 _3083[0x3087 - 0x3083];
    /* 0x3087 */ u8 _3087;
} gModelSystem;

extern u8 gSfxVolumes[0x10];

typedef struct {
    /* 0x0 */ u32 _0[4];
} FileEntryDB8; // size 0x10

extern struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
}* gCurrentTask;

FileEntryDB8 lbl_3_data_6130[62] = {
    { { 0x0000040B, 0x4013764C, 0x1A635000, 0x0007DB48 } },
    { { 0x0000040B, 0x4003E3DC, 0x1A6B3000, 0x00021420 } },
    { { 0x0000040B, 0x4002EC10, 0x1A6D4800, 0x00013108 } },
    { { 0x0000040B, 0x400E72C0, 0x1A6E8000, 0x00060768 } },
    { { 0x0000040B, 0x40049404, 0x1A748800, 0x00020E34 } },
    { { 0x0000040B, 0x40076AE0, 0x18ED7000, 0x00036BC8 } },
    { { 0x0000040B, 0x4010FD70, 0x1A769800, 0x0005E284 } },
    { { 0x0000040B, 0x400DB738, 0x1A7C8000, 0x00049AB4 } },
    { { 0x0000040B, 0x400E9864, 0x1A812000, 0x00059DC0 } },
    { { 0x0000040B, 0x400B7718, 0x1A86C000, 0x00050288 } },
    { { 0x0000040B, 0x400D87FC, 0x1A8BC800, 0x00047BC4 } },
    { { 0x0000040B, 0x400D643C, 0x1A904800, 0x0004E3AC } },
    { { 0x0000040B, 0x400D5C7C, 0x1A953000, 0x00048D9C } },
    { { 0x0000040B, 0x400B767C, 0x1A99C000, 0x00047518 } },
    { { 0x0000040B, 0x400441F8, 0x1A9E3800, 0x0001AA84 } },
    { { 0x0000040B, 0x40106568, 0x1A9FE800, 0x00068C10 } },
    { { 0x0000040B, 0x4010E5A0, 0x0E97A800, 0x0009BCAC } },
    { { 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4 } },
    { { 0x0000040B, 0x40016980, 0x0EA24000, 0x0000C944 } },
    { { 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700 } },
    { { 0x0000040B, 0x40016980, 0x0EA3F800, 0x0000D64C } },
    { { 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900 } },
    { { 0x0000040B, 0x40016980, 0x0EA5A000, 0x0000CFFC } },
    { { 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720 } },
    { { 0x0000040B, 0x40016980, 0x0EA74800, 0x0000D6CC } },
    { { 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C } },
    { { 0x0000040B, 0x40016980, 0x0EA8F800, 0x0000D0BC } },
    { { 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544 } },
    { { 0x0000040B, 0x40016980, 0x0EAA8800, 0x0000C4F8 } },
    { { 0x0000040B, 0x400ADFFC, 0x18AEE800, 0x0004BAB0 } },
    { { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 } },
    { { 0x0000040B, 0x4000A820, 0x18ED3800, 0x00003758 } },
    { { 0x0000040B, 0x4011EC24, 0x18F0E000, 0x000D8818 } },
    { { 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8 } },
    { { 0x0000040B, 0x4006C850, 0x06C96000, 0x0002C884 } },
    { { 0x0000040B, 0x4005B178, 0x06CC3000, 0x0003555C } },
    { { 0x0000040B, 0x401EB174, 0x18D43800, 0x000FB220 } },
    { { 0x0000040B, 0x4001ED60, 0x1AA67800, 0x0000CFF0 } },
    { { 0x0000040B, 0x4000BF30, 0x1AA74800, 0x000026E0 } },
    { { 0x0000040B, 0x40003498, 0x1AA77000, 0x00000E28 } },
    { { 0x0000040B, 0x4000BDE0, 0x1AA78000, 0x000024F4 } },
    { { 0x0000040B, 0x40006088, 0x1AA7A800, 0x00001290 } },
    { { 0x0000040B, 0x400049F0, 0x1AA7C000, 0x000018F4 } },
    { { 0x0000040B, 0x40005ECC, 0x1AA7E000, 0x00001D38 } },
    { { 0x0000040B, 0x40002670, 0x1AA80000, 0x00000BE8 } },
    { { 0x00000000, 0x00028240, 0x1AA81000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AAA9800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AAD2000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AAFA800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AB23000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AB4B800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AB74000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AB9C800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1ABC5000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1ABED800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AC16000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AC3E800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AC67000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AC8F800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1ACB8000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1ACE0800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AD09000, 0x00028240 } },
};

// .text:0x0006011C size:0x64C mapped:0x8069F1B0
void GameTickMatch(void) {
    g_GameLogic.hudElementLoadingInd = 0;
    g_GameLogic.hudLoadingRelated = 0;
    if (g_Ball.totalFramesAtPlay < 0x7FFE) {
        g_Ball.totalFramesAtPlay++;
    } else {
        g_Ball.totalFramesAtPlay = 0x7FFF;
    }
    if (g_Strikes.outs >= 3) {
        g_FieldingLogic._0E4++;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO && g_GameLogic.gameStatus != GAME_STATUS_GAME_START_MOVIE) {
        GameExitToMenuStep();
    }
    switch (g_GameLogic.gameStatus) {
    case GAME_STATUS_DEFAULT:
        InitPlayersForGame();
        break;
    case GAME_STATUS_AT_BAT:
        GameTickAtBat();
        break;
    case GAME_STATUS_LIVE_BALL:
        BallAndRunnersUpdate();
        break;
    case GAME_STATUS_LOAD_GAME:
        GameTickLoadGame();
        break;
    case GAME_STATUS_GAME_START_MOVIE:
        GameTickStartMovie();
        break;
    case GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY:
        GameTickPrepareNextPlay();
        break;
    case GAME_STATUS_TRANSITION:
        GameTickTransition();
        break;
    case GAME_STATUS_INNING_TRANSITION:
        GameTickInningTransition();
        break;
    case GAME_STATUS_END_OF_GAME:
        GameTickEndOfGame();
        break;
    case 10:
        GameReloadRunnersStep();
        break;
    case GAME_STATUS_PAUSED:
        GameTickPauseMenu();
        break;
    case GAME_STATUS_HOMERUN_END:
        GameTickHomerunEnd();
        break;
    case GAME_STATUS_HOMERUN_LAP:
        GameTickHomerunLap();
        break;
    case GAME_STATUS_BATTER_CELEBRATION:
        GameTickBatterCelebration();
        break;
    case GAME_STATUS_STAR_CHANCE_VS:
        GameTickStarChanceVs();
        break;
    case GAME_STATUS_CHAMPIONSHIP:
        GameTickChampionship();
        break;
    case 24:
        GameTickScript6BCutscene();
        break;
    case GAME_STATUS_MVP_END_GAME:
        ScoreBookStep();
        break;
    }
    UpdatePlayResult();
    CrowdUpdate();
    SoundUpdateBallFlight();
    if ((g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) &&
        (g_d_GameSettings.GameModeSelected != GAME_TYPE_DEMO || g_UnkSimulation_31AC0._08 == 0) && g_GamePauseState._1D5 == 0) {
        if (gGameScene._9E >= 0) {
            if (ModelPreloadRunnerModelStep(gGameScene._9E) != 0) {
                gGameScene._9E = -1;
            }
        } else if (gGameScene._A0 >= 0) {
            if (ModelPreloadBatterAnimStep(gGameScene._A0) != 0) {
                gGameScene._A0 = -1;
            }
        } else if (gGameScene._A2 >= 0 && ModelPreloadBatterModelStep(gGameScene._A2) != 0) {
            gGameScene._A2 = -1;
        }
    }
}

// .text:0x0005FF10 size:0x20C mapped:0x8069EFA4
void GameResetMatchState(void) {
    s32 i;

    InitTeamLineupsAndStatBoosts();
    g_GameLogic.currentBatterPerTeam[0] = 1;
    g_GameLogic.currentBatterPerTeam[1] = 1;
    g_GameLogic.TeamStars[0] = gGameSetup.stars[0];
    g_GameLogic.TeamStars[1] = gGameSetup.stars[1];
    if (gameInitOptions.starSkillsSetting == 0) {
        g_GameLogic.TeamStars[0] = 0;
        g_GameLogic.TeamStars[1] = 0;
    }
    g_GameLogic.IsStarChance = 0;
    g_GameLogic.freeFieldingPracticeInd = 0;
    g_GameLogic.gameOverInd = 0;
    g_GameLogic.scoutFlag_VsScreenInd = 0;
    g_GameLogic.playBatterWalkupAnimation = 0;
    g_Scores._A4 = -1;
    g_Scores._AE = 0;
    g_Scores._00 = 1;
    g_Scores._AD = 0;
    g_Scores._C6 = 0;
    for (i = 0; i < 19; i++) {
        g_Scores._04[0][i] = 0;
        g_Scores._04[1][i] = 0;
        g_Scores._04[2][i] = 0;
        g_Scores._04[3][i] = 0;
    }
    for (i = 0; i < 2; i++) {
        g_Scores._A8[i] = 0;
        g_Scores._B3[i] = -1;
        g_Scores._B5[i] = -1;
        g_Scores._B7[i] = -1;
        g_Scores._B9[i] = 0;
        g_Scores._AF[i] = g_GameLogic.battingOrderAndPositionMapping[i][0][0];
        g_Scores._BB[i] = 1;
        g_Scores._BD[i] = 1;
    }
    SetGameStatus(4);
    PitcherInitForMatch();
    initializeInMemBatter();
    BallInitForMatch();
    FieldersInit();
    RunnersInitConstants();
    AiInitForMatch();
    StatsResetMatch();
    ResetScoringMilestones();
    ReplayClearFlags();
    MusicStateReset();
    CutsceneResetForMatch();
    InitSoundListenerAndEmitters();
    LoopSound0Reset();
}

// .text:0x0005FE88 size:0x88 mapped:0x8069EF1C
void GameTickLoadGame(void) {
    switch (g_GameLogic._125) {
    case 0:
        InsertQueue(possiblyTransitionBlackScreen, 2);
        g_GameLogic._125 = 1;
        break;
    case 1:
        InsertQueue(DrawStadiumSkyTask, 4);
        g_GameLogic._125 = 2;
        break;
    default:
        SetGameStatus(5);
        break;
    }
}

// .text:0x0005F930 size:0x558 mapped:0x8069E9C4
void GameTickStartMovie(void) {
    s16 charID;
    int i;
    s32 j;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO) {
        if (g_UnkSimulation_31AC0._08 == 0) {
            if (gPadStates[0].pressed & 0x1000) {
                g_UnkSimulation_31AC0._08 = 1;
            }
        } else if (gDvdSys.transfer.idle == 1) {
            if (g_GameLogic._125 == 1) {
                gModelSystem._3082 = 1;
            }
            if (g_GameLogic._125 == 1 || g_GameLogic._125 >= 8 || g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
                changeScene(3, 6);
                if (g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
                    g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
                }
                if (gScreenFade._13 != 0) {
                    g_GameLogic.framesOfExitingToMenu = 1;
                }
                return;
            }
        }
    }
    switch (g_GameLogic._125) {
    case 0:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            SetupNewGame();
        }
        GameBeginHalfInning();
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        g_GameLogic._125 = 1;
        changeScene(13, 6);
        gGameScene._9A = 0;
        gGameScene._9C = 0;
        lbl_803CBC3C[2] = 0;
        lbl_803CBC3C[3] = 0;
        gModelSystem._2D77 = 0;
        gModelSystem._2D7B = 0;
        gModelSystem._2D7C = 0;
        break;
    case 1:
        if (GameWaitForModelLoad(g_GameLogic.FrameCountOfCurrentAtBat_Copy) != 0) {
            g_GameLogic._125 = 2;
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            gModelSystem._2D77 = 0;
            if (gGameScene._A4 != 0) {
                ScreenFadeFreeTexture();
            }
        }
        break;
    case 2:
        if (PracticeWaitPitcherLoad() != 0) {
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            g_GameLogic._125 = 5;
        }
        break;
    case 5:
        for (i = 1; i < 10; i++) {
            if (g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1] == 1) {
                charID = inMemRoster[g_GameLogic.teamFielding]
                                    [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]]
                                        .stats.CharID;
            }
        }
        if (ModelLoadCatcherAnimStep(charID) != 0) {
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            gModelSystem._3081 = 0;
            g_GameLogic._125 = 6;
        }
        break;
    case 6:
        if (LoadRunnerModels() != 0) {
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            g_GameLogic._125 = 7;
        }
        break;
    case 7:
        if (someAnimationIndFunction() != 0) {
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            g_GameLogic._125 = 8;
        }
        break;
    case 8:
        if (g_GameLogic.FrameCountOfCurrentPitch >= 240) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO || g_d_GameSettings._10 == 2) {
                g_GameLogic._125 = 9;
            } else if (FindPadPressed(1, 0x1300) != 0) {
                g_GameLogic._125 = 9;
            }
        }
        if (CameraMovieIsDone() != 0) {
            g_GameLogic._125 = 9;
        }
        break;
    case 9:
        changeScene(3, 6);
        if (gScreenFade._13 != 0) {
            g_GameLogic._125 = 10;
        }
        break;
    case 10:
        lbl_3_common_bss_1323C->active = 1;
        CameraScriptStop();
        SetGameStatus(22);
        break;
    }
    // An empty loop (its body presumably compiled out) leaves only the
    // first test of its s32 counter, li r0,0 and cmpwi r0,9.
    for (j = 0; j < 9; j++) {
    }
}

// .text:0x0005F7A8 size:0x188 mapped:0x8069E83C
void GameBeginHalfInning(void) {
    GameResetHalfInningState();
    ResetCountAndOuts();
    PitcherLoadCurrent();
    FieldersInitReaction();
    ResetRunnersToBases();
    AiSnapshotHalfInningLineup();
    PauseMenuClearState();
    ClearThreeOutCallFlag();
    StatsBeginHalfInning();
    setBatterContactConstants();
    RunnersInit();
    StatsBeginAtBat();
    AiResetPitcherAndBatter();
    GameSceneResetPitcherCueFlag();
    g_Strikes.strikes = 0;
    g_Strikes.balls = 0;
    g_Strikes._1E = -1;
    g_Strikes.stateRelated = 0;
    g_GameLogic.frameCountdownAtBeginningOfAtBatLockout = 90;
    g_GameLogic._13D = 0;
}

// .text:0x0005F720 size:0x88 mapped:0x8069E7B4
void ResetPlayersForNewPlay(void) {
    BallInit();
    PitcherInit();
    setDefaultInMemBatter();
    RunnersResetState();
    FieldingResetState();
    AiResetForNewPlay();
    SetModelEventsEnabled(1);
    setInMemPitcherConstants(g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]);
    g_FieldingLogic._0AE = 0;
    g_GameLogic.homeRunWordAnimationCompletedInd = 0;
    g_UnkSimulation_31AC0.delaySimulation = 0;
    g_UnkSimulation_31AC0.delayFrames = 4;
}

// .text:0x0005F3FC size:0x324 mapped:0x8069E490
void GameTickPrepareNextPlay(void) {
    switch (g_GameLogic._125) {
    case 0:
        gGameScene._9A = 0;
        g_GameLogic.scoutFlag_VsScreenInd = 0;
        g_GameLogic.playBatterWalkupAnimation = 1;
        BallReset();
        PitcherResetState(0);
        setBatterContactConstants();
        RunnersInit();
        RunnersResetState();
        SetupMinigameFielders();
        AiResetPitcherAndBatter();
        StatsBeginAtBat();
        ResetPlayCallQueue();
        GameSceneResetPitcherCueFlag();
        g_Strikes.strikes = 0;
        g_Strikes.balls = 0;
        g_Strikes._1E = -1;
        g_Strikes.stateRelated = 0;
        g_GameLogic.pre_PostMiniGameInd = 1;
        g_GameLogic.minigameLastTurnSuccessInd = 1;
        g_GameLogic.frameCountdownAtBeginningOfAtBatLockout = 90;
        g_GameLogic._133[0] = 0;
        g_GameLogic._133[1] = 0;
        if (g_Scores._C6 < 254) {
            g_Scores._C6++;
        } else {
            g_Scores._C6 = 255;
        }
        g_GameLogic._125++;
    case 1:
        if (LoadRunnerModels() == 0) {
            return;
        }
        lbl_803CBC3C[2] = 0;
        g_GameLogic._125++;
    case 2:
        if (someAnimationIndFunction() == 0) {
            return;
        }
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        g_GameLogic._125++;
    case 3:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.practiceLevel == 7) {
            if (g_GameLogic.FrameCountOfCurrentAtBat_Copy == 0) {
                FreeCharSoundGroup(g_Practice.someCharID2);
                g_Practice.someCharID2 =
                    inMemRoster[g_GameLogic.teamBatting]
                               [g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam] - 1]
                                   .stats.CharID;
                gMusicState._2C = 0;
            }
            if (LoadCharSoundGroup(g_Practice.someCharID2) == 0) {
                return;
            }
        }
        g_GameLogic._125++;
    default:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO && g_UnkSimulation_31AC0._08 != 0) {
            return;
        }
        if (g_GameLogic.freeFieldingPracticeInd != 0) {
            InitPlayersForGame();
            return;
        }
        SetGameStatus(22);
        AiCheckPitchingChange();
        g_GameLogic.IsStarChance = 0;
        gGameScene._AC = 0;
        if (gameInitOptions.starSkillsSetting != 0 &&
            (g_d_GameSettings.exhibitionMatchInd != 0 || lbl_3_common_bss_37400._46 == 0) &&
            (g_GameLogic.TeamStars[0] < 5 || g_GameLogic.TeamStars[1] < 5) && !(g_RunningLogic._02 & 0xFFF0) &&
            RandomInt_FrameSeeded(100) < lbl_3_data_60F0) {
            g_GameLogic.IsStarChance = 1;
            gGameScene._AC = 1;
        }
        break;
    }
}

// .text:0x0005F154 size:0x2A8 mapped:0x8069E1E8
void InitPlayersForGame(void) {
    int diff;

    ResetPlayersForNewPlay();
    g_GameLogic._12F = 0;
    g_GameLogic._123 = 0;
    g_GameLogic.CountdownUntilFade = 999;
    g_Scores._9C = 0;
    g_Scores._9E = g_Scores._04[g_Scores._AD][g_Scores._00];
    g_Scores._A2 = g_Scores._A0;
    g_GameLogic.PauseSimulationFrameCount = 0;
    g_GameLogic.playOver = 0;
    g_GameLogic.walkOffWinInd = 0;
    g_GameLogic.stadiumStarObtained = 0;
    g_Scores._A0 = g_Scores._04[g_Scores._AD][0];
    g_Scores._C2 = 0;
    g_Scores._C4 = 0;
    g_Scores._C5 = 0;
    diff = g_Scores._04[0][0] - g_Scores._04[1][0];
    if (diff < -0x8000) {
        diff = -0x8000;
    }
    if (diff > 0x7FFF) {
        diff = 0x7FFF;
    }
    g_Scores._A6 = __abs(diff);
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
    g_FieldingLogic._0E4 = 0;
    g_RunningLogic._13 = 0;
    g_GamePauseState._1D5 = 0;
    g_Practice._1B0 = 0;
    if (g_GameLogic.pre_PostMiniGameInd != 0) {
        g_GameLogic.minigameLastTurnSuccessInd = 1;
        g_GameLogic.hudElementLoadingInd = 1;
        changeScene(1, 6);
    } else {
        g_GameLogic.minigameLastTurnSuccessInd = 0;
    }
    g_GameLogic.pre_PostMiniGameInd = 0;
    SetGameStatus(1);
    if (g_GameLogic.playOverInd != 0) {
        g_GameLogic.playOverInd--;
    }
    if (g_GameLogic.freeFieldingPracticeInd == 0 && g_GameLogic.EventTriggers_GameHasStarted == 0) {
        QueuePlayCall(12, 0);
        g_GameLogic.EventTriggers_GameHasStarted = 1;
    }
    StatsSnapshotBaseRunners();
    ResetPlayResult();
    GameSceneClearPlayState();
    ResetBatterMotionState();
    CrowdVoiceStop();
    if (gMusicState._2A != 0) {
        gMusicState._2A = 2;
        gMusicState._24 = 120;
    }
}

// .text:0x0005EFEC size:0x168 mapped:0x8069E080
void GameTickAtBat(void) {
    if (g_GameLogic.freeFieldingPracticeInd != 0) {
        if (PracticeCheckStartPause() != 0) {
            return;
        }
        if (g_Practice.pauseMenuLoading != 0) {
            return;
        }
    } else {
        PauseMenuCheckStart();
        if (g_GamePauseState._1D5 != 0) {
            PauseMenuWaitToOpen();
            return;
        }
    }
    if (g_GameLogic.frameCountdownAtBeginningOfAtBatLockout != 0) {
        g_GameLogic.frameCountdownAtBeginningOfAtBatLockout--;
    }
    PitcherUpdate();
    atBat_batter();
    FieldingUpdateInput();
    RunnersUpdate();
    GameUpdateScoreAfterPlay(0);
    if (g_GameLogic.freeFieldingPracticeInd == 0 &&
        (g_Strikes.outs >= 3 || (g_Strikes.storedOuts == 2 && g_Pitcher.strikeOutOrWalk == 1)) &&
        g_GameLogic.EventTriggers_EndOfGame == 0) {
        GameCheckEndOfGame(0);
        if (g_GameLogic.EventTriggers_EndOfGame != 0) {
            QueuePlayCall(13, 0);
        } else if (g_Scores._C3 == 0) {
            QueuePlayCall(5, 0);
            g_Scores._C3 = 1;
        }
    }
    if (g_Pitcher.pitcherActionState == PITCHER_ACTION_STATE_POST_HIT) {
        GameFinishAtBat();
    }
}

// .text:0x0005EE58 size:0x194 mapped:0x8069DEEC
void GameFinishAtBat(void) {
    if (g_Stats.replayInd == 0) {
        ReplayRecordPlayResult();
        StatsFinishAtBat();
        g_GameLogic.playOverInd = 0;
        if (g_GameLogic.freeFieldingPracticeInd != 0) {
            RunnersSettleOnBases();
            AdvanceToNextBatter(g_GameLogic.homeTeamBattingInd_fieldingTeam);
        } else if (g_GameLogic.EventTriggers_EndOfGame != 0) {
            if (g_d_GameSettings.exhibitionMatchInd == 0 &&
                (g_GameLogic.homeTeamInd ^ (g_Scores._A4 == g_d_GameSettings.humanTeamNumber)) != 0) {
                ChallengeAwardRecruits();
            }
        } else if (g_Strikes.outs >= 3) {
            if (g_FieldingLogic._107 < 1 || g_FieldingLogic._107 > 3 || g_Strikes.balls >= 4) {
                AdvanceToNextBatter(g_GameLogic.homeTeamBattingInd_fieldingTeam);
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && (g_Practice.practiceLevel == 7 || g_Practice.practiceLevel == 6)) {
                RunnersSettleOnBases();
            }
        } else {
            RunnersSettleOnBases();
            AdvanceToNextBatter(g_GameLogic.homeTeamBattingInd_fieldingTeam);
        }
        SetGameStatus(8);
        if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_NONE && g_Stats._39 == 1) {
            g_Stats._39 = 2;
        }
        ResetStadiumEffects();
        SpawnStadiumEffects();
    }
}

// .text:0x0005EDD8 size:0x80 mapped:0x8069DE6C
void BallAndRunnersUpdate(void) {
    ballPhysica();
    FieldersUpdate();
    RunnersUpdate();
    if (g_Ball.deadBallReason != DEAD_BALL_REASON_NONE) {
        AddDeadBallRuns();
    }
    GameUpdateScoreAfterPlay(0);
    GameCheckPlayOver();
    if (g_GameLogic.freeFieldingPracticeInd == 0) {
        StatsUpdateLivePlay();
        if (g_Strikes.outs >= 3) {
            GameCheckEndOfGame(0);
        }
    }
}

// .text:0x0005ED98 size:0x40 mapped:0x8069DE2C
void GameStartLiveBall(void) {
    SetGameStatus(2);
    g_FieldingLogic._0AE = 0;
    g_Pitcher.peachDaisyStarAnimationOn = 0;
}

// .text:0x0005E2C4 size:0xAD4 mapped:0x8069D358
void GameCheckPlayOver(void) {
    int runners = 0;
    int allSafe = 1;
    s16 duration = 120;
    int i;
    int celebrate;
    int team;

    if (g_FieldingLogic._107 == 0 && g_Ball.AtBat_ContactResult == 0 && g_Ball.deadBallReason == DEAD_BALL_REASON_NONE) {
        g_FieldingLogic._0AE = 0;
        return;
    }
    if (g_FieldingLogic._128 != 0 && gGameScene._B1 == 0) {
        if (g_Strikes.outs < 3 && g_RunningLogic._00 != 0) {
            g_FieldingLogic._0AE = 0;
        }
        g_FieldingLogic._128 = 0;
    }
    if (g_FieldingLogic._0EE != 0) {
        if (g_FieldingLogic._0EE < 0x7FFE) {
            g_FieldingLogic._0EE++;
        } else {
            g_FieldingLogic._0EE = 0x7FFF;
        }
        if (g_FieldingLogic._0EE > 90) {
            g_FieldingLogic._0EE = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            if (g_Runners[i].baseStandingOn < 0) {
                allSafe = 0;
            } else if (g_Runners[i].runningDirectionCode == 1 && g_Runners[i].overRun1BStage == 0) {
                allSafe = 0;
            } else if (g_Runners[i].baseStandingOn != g_Runners[i].currentBase) {
                allSafe = 0;
            }
            if (g_Runners[i].tagUpInd == 2) {
                allSafe = 0;
            }
            if (g_Runners[i].forceOutCd == 1) {
                allSafe = 0;
            }
            runners++;
        }
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.practiceLevel != 6 && g_Practice.practiceLevel != 7) {
            if (g_Practice._1B0 == 0) {
                if (g_Controls[g_Practice.homeAway].newButtonInput & (INPUT_BUTTON_A | INPUT_BUTTON_START)) {
                    g_Practice._1B0 = 1;
                }
                duration = 300;
            } else {
                duration = 45;
            }
        } else {
            duration = 120;
            if (g_GameLogic.homeRunWordAnimationCompletedInd == 0 && g_FieldingLogic._0AE == 118) {
                g_GameLogic.homeRunWordAnimationCompletedInd = 1;
                ScoreRunnersOnHomeRun();
            }
        }
    } else if (g_Ball.AtBat_ContactResult == -1 && g_GameLogic.EventTriggers_EndOfGame == 0) {
        duration = 60;
    } else if (g_GameLogic.EventTriggers_EndOfGame != 0 && g_Ball.deadBallReason != DEAD_BALL_REASON_HOME_RUN) {
        duration = 210;
        if (g_Scores._00 >= g_Scores._AA && g_Scores._AD != 0) {
            QueuePlayCall(13, 0);
        }
    } else if (g_Strikes.outs >= 3) {
        duration = 120;
    } else if (runners == 0 && g_Ball.deadBallReason != DEAD_BALL_REASON_HOME_RUN && g_Ball.ballInitialHitDoneInd != 0 && g_Ball.ballState != BALL_STATE_HIT) {
        duration = 120;
    } else if (g_Ball.deadBallReason != DEAD_BALL_REASON_NONE) {
        if (g_Ball.deadBallReason == DEAD_BALL_REASON_GROUND_RULE_DOUBLE || g_Ball.deadBallReason == DEAD_BALL_REASON_OVERTHROW) {
            duration = 120;
        } else {
            duration = 60;
        }
    } else {
        if (g_GameLogic.playOver == 0 && g_Ball.ballState == BALL_STATE_LOOSE && g_GameLogic.walkOffWinInd == 0) {
            duration = 300;
        }
        if (g_GameLogic.walkOffWinInd == 0) {
            if (g_Ball.ballState == BALL_STATE_HIT && g_Runners[0].runnerOnFieldOrOutOrScored != RUNNER_STATUS_SCORED_DURING_PLAY) {
                g_FieldingLogic._0AE = 0;
                return;
            }
            if (!allSafe) {
                g_FieldingLogic._0AE = 0;
                return;
            }
        }
    }

    if (g_FieldingLogic._0AE < 0x7FFE) {
        g_FieldingLogic._0AE++;
    } else {
        g_FieldingLogic._0AE = 0x7FFF;
    }
    if (g_GameLogic.framePlayEnd > duration) {
        if (g_FieldingLogic._0AE > duration - 90) {
            g_FieldingLogic._0AE = 0;
            g_FieldingLogic._0EE = 0;
        }
    } else if (g_GameLogic.framePlayEnd < duration && g_FieldingLogic._10E != 0) {
        duration = g_GameLogic.framePlayEnd;
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN && g_Ball.matchFramesAndBallAngle.ballOverWallFrames == 180 && g_Stats.replayInd == 0) {
        ReplayRecordPlayResult();
    }
    if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._46 != 0 && g_Stats.replayInd == 0 &&
        g_GameLogic.playOver != 0 && g_Ball.deadBallReason != DEAD_BALL_REASON_HOME_RUN) {
        lbl_3_common_bss_37400._42--;
        if (g_FieldingLogic._0AE >= duration || lbl_3_common_bss_37400._42 <= 5) {
            ReplayRecordPlayResult();
        }
        if (lbl_3_common_bss_37400._42 == 5 && g_Ball.deadBallReason != DEAD_BALL_REASON_HOME_RUN) {
            g_GameLogic.walkOffWinInd = 1;
            changeScene(3, 6);
            if (lbl_3_common_bss_37400._47 != 0) {
                BgmFadeOut(6);
            }
        }
        if (lbl_3_common_bss_37400._42 <= 0) {
            GameFinishLivePlay();
        }
        if (g_Ball.deadBallReason != DEAD_BALL_REASON_HOME_RUN && g_Stats._39 != 0 && lbl_3_common_bss_37400._42 == 30) {
            gGameScene._B1 = 1;
        }
    } else if (g_FieldingLogic._0AE >= duration) {
        if (g_Stats.replayInd == 0) {
            ReplayRecordPlayResult();
        }
        GameFinishLivePlay();
    } else if (g_FieldingLogic._0AE == duration - 6 && g_Stats.replayInd == 0 && gGameScene._B1 == 0 &&
               g_Ball.deadBallReason != DEAD_BALL_REASON_HOME_RUN) {
        g_GameLogic.walkOffWinInd = 1;
        changeScene(3, 6);
    }
    if (g_FieldingLogic._0AE == duration - 30) {
        ReplayDecideKind();
        g_GameLogic.playOver = 1;
        celebrate = 1;
        if (g_Ball.AtBat_ContactResult == -1 && g_Ball.maybebuntOn2Strikes == 0) {
            celebrate = 0;
            g_GameLogic.playOver = 0;
        } else if (g_FieldingLogic._107 != 0 && g_FieldingLogic._107 != 4 && g_Pitcher.strikeOutOrWalk == 0) {
            celebrate = 0;
            if (g_Strikes.outs < g_Strikes.storedOuts) {
                g_GameLogic.playOver = 0;
            }
        }
        if (g_Stats._39 != 0) {
            celebrate = 1;
        }
        if (celebrate) {
            gMusicState._2A = 1;
            gMusicState._24 = 29;
        }
        g_FieldingLogic._10E = 1;
        g_FieldingLogic._0EE = 1;
        if (g_GameLogic.IsStarChance == 1 && (g_Ball.AtBat_ContactResult != -1 || g_Ball.maybebuntOn2Strikes != 0)) {
            if (g_Strikes.outs > g_Strikes.storedOuts) {
                g_GameLogic.IsStarChance = 2;
                team = g_GameLogic.teamFielding;
            } else {
                g_GameLogic.IsStarChance = 3;
                team = g_GameLogic.teamBatting;
            }
            if (g_GameLogic.TeamStars[team] < 5 && g_GameLogic.EventTriggers_EndOfGame == 0) {
                g_GameLogic.TeamStars[team]++;
                if (g_Stats.replayInd == 0) {
                    playSoundEffect(413);
                }
            }
        }
        if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._46 != 0 && g_Stats.replayInd == 0 &&
            g_GameLogic.playOver != 0) {
            StarMissionCheckPlayEnd();
            if (g_Ball.deadBallReason != DEAD_BALL_REASON_HOME_RUN) {
                lbl_3_common_bss_37400._42 = 120;
            }
            if (lbl_3_common_bss_37400._48 == 0) {
                if (g_FieldingLogic._107 == 0) {
                    gGameScene._B4 = 1;
                } else if (g_Strikes.outs >= 3 || lbl_3_common_bss_37400._47 != 0) {
                    gGameScene._B4 = 1;
                } else {
                    lbl_3_common_bss_37400._42 = 8;
                }
            } else if (g_Stats._39 != 0) {
                lbl_3_common_bss_37400._42 = duration - 76;
            } else {
                lbl_3_common_bss_37400._42 = 8;
            }
        }
        g_Stats._3B = 1;
    } else if (g_FieldingLogic._0AE - 1 == duration - 30 && lbl_3_common_bss_37400._47 == 0 &&
               g_Ball.deadBallReason != DEAD_BALL_REASON_HOME_RUN && g_Stats._39 != 0) {
        gGameScene._B1 = 1;
    }
    g_GameLogic.framePlayEnd = duration;
    g_GameLogic.CountdownUntilFade = duration - g_FieldingLogic._0AE;
}

// .text:0x0005DF54 size:0x370 mapped:0x8069CFE8
void GameFinishLivePlay(void) {
    int ret = 0;

    if (g_Stats.replayInd != 0) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO && g_UnkSimulation_31AC0._08 != 0) {
        return;
    }
    g_GameLogic.pre_PostMiniGameInd = 1;
    g_GameLogic.minigameLastTurnSuccessInd = 1;
    g_GameLogic.hudLoadingRelated = 1;
    g_GameLogic.playBatterWalkupAnimation = 0;
    StatsAdjustPitcherStamina(1);
    AiRecordPitch();
    if (g_FieldingLogic._107 != 0 && g_Strikes.outs < 3 && g_GameLogic.EventTriggers_EndOfGame == 0) {
        ret = GameApplyStrikeoutOrWalk();
    }
    StatsFinishAtBat();
    if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._47 != 0) {
        lbl_3_common_bss_37400._46 = 0;
        lbl_3_common_bss_37400._47 = 0;
    }
    if (g_GameLogic.EventTriggers_EndOfGame != 0) {
        SetGameStatus(8);
        ret = 1;
    } else if (g_Strikes.outs >= 3) {
        SetGameStatus(8);
        if (g_FieldingLogic._107 >= 1 && g_FieldingLogic._107 <= 3 && g_Strikes.balls < 4 && g_Strikes.strikes < 3) {
            if (g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam] == 1) {
                lbl_3_common_bss_32A94._44[g_GameLogic.homeTeamBattingInd_fieldingTeam]--;
            }
        } else {
            AdvanceToNextBatter(g_GameLogic.homeTeamBattingInd_fieldingTeam);
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && (g_Practice.practiceLevel == 7 || g_Practice.practiceLevel == 6)) {
            RunnersSettleOnBases();
        }
        ret = 1;
    } else if (g_Ball.AtBat_ContactResult == -1 && g_Ball.maybebuntOn2Strikes == 0) {
        RunnersPlaceOnBases();
        SetGameStatus(0);
        ret = 1;
    } else if (g_FieldingLogic._107 != 0 && g_FieldingLogic._107 != 4) {
        RunnersSettleOnBases();
        if (ret) {
            AdvanceToNextBatter(g_GameLogic.homeTeamBattingInd_fieldingTeam);
            SetGameStatus(8);
            ret = 1;
        } else {
            SetGameStatus(10);
            ret = 1;
        }
    } else {
        RunnersSettleOnBases();
        AdvanceToNextBatter(g_GameLogic.homeTeamBattingInd_fieldingTeam);
        SetGameStatus(8);
        ret = 1;
    }
    ResetStadiumEffects();
    SetModelEventsEnabled(0);
    SpawnStadiumEffects();
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_NONE && g_Stats._39 == 1 && ret) {
        if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN && g_Stats.replayInd == 0) {
            SetGameStatus(20);
        } else {
            g_Stats._39 = 2;
            QueueStreamStop();
        }
        SetModelEventsEnabled(1);
    }
}

#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
// .text:0x0005DD30 size:0x224 mapped:0x8069CDC4
void AddDeadBallRuns(void) {
    int count = 0;
    int runs;
    int lastInning;
    int inning;
    u8 battingSide;
    int i;

    if (g_Ball.deadBallRBIsAddedInd == 0) {
        if (g_Ball.deadBallReason == DEAD_BALL_REASON_GROUND_RULE_DOUBLE) {
            if (g_Runners[2].runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE) {
                g_Runners[2].scoredOnGRD = 1;
                count = 1;
            }
            if (g_Runners[3].runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE) {
                g_Runners[3].scoredOnGRD = 1;
                count++;
            }
            if (g_Scores._00 >= g_Scores._AA && g_Scores._AD != 0 && g_Scores._04[0][0] == g_Scores._9E && count == 2) {
                g_Runners[2].scoredOnGRD = 0;
                count = 1;
            }
            g_Scores._04[g_Scores._AD][g_Scores._00] = g_Scores._9E;
            g_Ball.deadBallRBIsAddedInd = 1;
            lbl_3_common_bss_32A94._26 = count;
            g_Scores._9C = count;
            if (g_Ball.AtBat_ContactResult == 0) {
                g_Ball.AtBat_ContactResult = 1;
            }
        } else if (g_Ball.deadBallReason == DEAD_BALL_REASON_OVERTHROW) {
#ifdef __MWERKS__
            // Retain the original load order of the runner and score addresses.
            InMemRunnerType* runners = g_Runners;
            (void)runners;
#endif
            runs = g_Scores._04[1][0];
            lastInning = g_Scores._AA;
            inning = g_Scores._00;
            battingSide = g_Scores._AD;
            for (i = 3; i >= 0; i--) {
                if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && (i >= 2 || g_Runners[i].baseReachedAtTimeOfThrow >= 2)) {
                    g_Runners[i].scoredOnGRD = 1;
                    runs++;
                    count++;
                }
                if (inning >= lastInning && battingSide != 0 && g_Scores._04[0][0] < runs) {
                    break;
                }
            }
            g_Scores._9C = count;
            g_Ball.deadBallRBIsAddedInd = 1;
            lbl_3_common_bss_32A94._26 = count;
            if (g_Ball.AtBat_ContactResult == 0) {
                g_Ball.AtBat_ContactResult = 1;
            }
        }
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x0005DCE0 size:0x50 mapped:0x8069CD74
int GameApplyStrikeoutOrWalk(void) {
    int ret = 0;
    if (g_Pitcher.strikeOutOrWalk == 1) {
        RecordStrikeoutOut();
        ret = 1;
    } else if (g_Pitcher.strikeOutOrWalk == 2) {
        RunnersAdvanceOnWalk();
        ret = 1;
    }
    return ret;
}

// .text:0x0005DA9C size:0x244 mapped:0x8069CB30
void GameTickTransition(void) {
    ReleaseRunnerModels();
    if (g_GameLogic.EventTriggers_EndOfGame != 0) {
        if (g_d_GameSettings.exhibitionMatchInd == 0 &&
            (g_GameLogic.homeTeamInd ^ (g_Scores._A4 == g_d_GameSettings.humanTeamNumber)) != 0 &&
            (g_d_GameSettings.bJMatchInd != 1 ||
             (g_GameLogic.homeTeamInd ^ (g_Scores._A4 != g_d_GameSettings.humanTeamNumber)) == 0)) {
            ChallengeAwardRecruits();
        }
        StatsRecordGameEnd();
    }
    g_GameLogic._135 = 0;
    g_GameLogic._136 = 0;
    g_GameLogic.playOverInd = 0;
    g_Scores._C1 = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] - g_Scores._A0;
    g_Pitcher._15D = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO && (lbl_3_data_228._00 >= 10800 || g_UnkSimulation_31AC0._08 != 0)) {
        g_GameLogic.framesOfExitingToMenu = 1;
    } else if (g_GameLogic.EventTriggers_EndOfGame != 0) {
        GameEndHalfInningOrGame();
    } else if (g_Strikes.outs >= 3) {
        GameEndHalfInningOrGame();
    } else {
        SetGameStatus(7);
    }
}

// .text:0x0005D9F8 size:0xA4 mapped:0x8069CA8C
void GameEndHalfInningOrGame(void) {
    if (g_Stats.replayInd == 0) {
        g_Pitcher._15C = 0;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO && g_Scores._AD == 0) {
            g_GameLogic.framesOfExitingToMenu = 1;
        } else if (g_GameLogic.EventTriggers_EndOfGame != 0) {
            SetGameStatus(9);
        } else {
            SetGameStatus(3);
        }
    }
}

// .text:0x0005D5E8 size:0x410 mapped:0x8069C67C
void GameTickInningTransition(void) {
    s16 charID;
    int i;

    if (g_GameLogic._125 == 0) {
        changeScene(1, 6);
        ResetCountAndRunners();
        GameResetHalfInningState();
        gGameScene._9B = 0;
        gGameScene._9C = 0;
        lbl_803CBC3C[3] = 0;
        gModelSystem._3087 = 0;
        g_GameLogic._125 = 1;
    } else if (g_GameLogic._125 == 1) {
        if (LoadFieldingTeamModels() != 0) {
            gModelSystem._3081 = 0;
            g_GameLogic._125 = 2;
        }
    } else if (g_GameLogic._125 == 2) {
        for (i = 1; i < 10; i++) {
            if (g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1] == 1) {
                charID = inMemRoster[g_GameLogic.teamFielding]
                                    [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]]
                                        .stats.CharID;
            }
        }
        if (ModelLoadCatcherAnimStep(charID) != 0) {
            gModelSystem._3081 = 0;
            g_GameLogic._125 = 3;
        }
    } else if (g_GameLogic._125 == 3) {
        if (PracticeWaitPitcherLoad() != 0) {
            g_GameLogic._125 = 6;
        }
    } else if (g_GameLogic._125 == 6) {
        if (g_GameLogic.FrameCountOfCurrentPitch >= 120 && FindPadPressed(1, 0x1300) != 0) {
            g_GameLogic._125 = 7;
        }
        if (CameraMovieIsDone() != 0) {
            g_GameLogic._125 = 7;
        }
    } else if (g_GameLogic._125 == 7) {
        changeScene(3, 6);
        g_GameLogic._125 = 8;
    } else if (g_GameLogic._125 == 8) {
        if (gScreenFade._13 != 0) {
            g_GameLogic._125 = 9;
        }
    } else if (g_GameLogic._125 == 9) {
        ResetStadiumEffects();
        SpawnStadiumEffects();
        gModelSystem._3087 = 1;
        CameraScriptStop();
        CameraScriptClearFov();
        SetGameStatus(7);
    }
}

// .text:0x0005D51C size:0xCC mapped:0x8069C5B0
void ResetCountAndRunners(void) {
    if (g_Scores._AD == 0) {
        g_Scores._AD = 1;
    } else {
        g_Scores._AD = 0;
        g_Scores._00++;
    }
    g_GameLogic.homeTeamBattingInd_fieldingTeam ^= 1;
    g_GameLogic.awayTeamBattingInd_battingTeam ^= 1;
    g_GameLogic.teamBatting ^= 1;
    g_GameLogic.teamFielding ^= 1;
    g_GameLogic._131[0] = 0;
    g_GameLogic._131[1] = 0;
    g_Scores._A0 = g_Scores._04[g_Scores._AD][0];
    ResetCountAndOuts();
    ResetRunnersToBases();
    BallResetForHalfInning();
    PitcherLoadCurrent();
    FieldersInitReaction();
    StatsBeginHalfInning();
    CutsceneResetForHalfInning();
}

// .text:0x0005D3FC size:0x120 mapped:0x8069C490
void GameResetHalfInningState(void) {
    GameInitVariables* settings = &g_d_GameSettings;

    g_GameLogic._135 = 0;
    g_GameLogic._136 = 0;
    g_RunningLogic._11 = 0;
    g_RunningLogic._13 = 0;
    g_RunningLogic._02 = 0;
    g_Scores._AC = GetInningStage(g_Scores._00);
    g_Scores._C1 = 0;
    g_Scores._C6 = 0;
    lbl_3_common_bss_37400._48 = 0;
    ClearThreeOutCallFlag();
    if (settings->exhibitionMatchInd == 0) {
        ClearScoutFlagAltOdds();
    }
}

// .text:0x0005D094 size:0x368 mapped:0x8069C128
void GameCheckEndOfGame(int arg) {
    int diff;

    if (g_GameLogic.EventTriggers_EndOfGame != 0) {
        return;
    }
    if (arg == 0) {
        if (g_Scores._00 >= g_Scores._AA) {
            if (g_Scores._AD == 0) {
                if (g_Scores._04[0][0] < g_Scores._04[1][0]) {
                    g_Scores._A4 = 1;
                    g_GameLogic.EventTriggers_EndOfGame = 1;
                    g_GameLogic.winType = 2;
                    goto ended;
                }
            } else if (g_Scores._04[0][0] < g_Scores._04[1][0]) {
                g_Scores._A4 = 1;
                g_GameLogic.EventTriggers_EndOfGame = 1;
                g_GameLogic.winType = 2;
                goto ended;
            } else if (g_Scores._04[0][0] > g_Scores._04[1][0]) {
                g_Scores._A4 = 0;
                g_GameLogic.EventTriggers_EndOfGame = 1;
                g_GameLogic.winType = 1;
                goto ended;
            } else if (g_Scores._00 >= g_Scores._AB) {
                g_Scores._A4 = 2;
                g_GameLogic.EventTriggers_EndOfGame = 1;
                g_GameLogic.winType = 4;
                goto ended;
            }
        } else if (g_Scores._C7 != 0 && g_Scores._AD != 0) {
            diff = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] -
                   g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0];
            if (diff >= g_Scores._C7) {
                g_Scores._A4 = 1;
                g_GameLogic.EventTriggers_EndOfGame = 1;
                g_GameLogic.winType = 6;
                QueuePlayCall(17, 0);
                goto ended;
            } else if (diff <= -g_Scores._C7) {
                g_Scores._A4 = 0;
                g_GameLogic.EventTriggers_EndOfGame = 1;
                g_GameLogic.winType = 5;
                QueuePlayCall(17, 0);
                goto ended;
            }
        }
    } else if (arg == 1) {
        if (g_Scores._00 >= g_Scores._AA && g_Scores._AD == 1) {
            if (g_Scores._04[0][0] < g_Scores._04[1][0]) {
                g_Scores._A4 = 1;
                g_GameLogic.EventTriggers_EndOfGame = 1;
                g_GameLogic.winType = 3;
                goto ended;
            }
        } else if (g_Scores._AD != 0 && g_Scores._C7 != 0) {
            if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] -
                    g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0] >=
                g_Scores._C7) {
                g_Scores._A4 = 1;
                g_GameLogic.EventTriggers_EndOfGame = 1;
                g_GameLogic.winType = 6;
                QueuePlayCall(17, 0);
                goto ended;
            }
        }
    }
    return;

ended:
    GameApplyChallengeWin();
    if ((g_GameLogic.winType == 5 || g_GameLogic.winType == 6) && g_d_GameSettings.exhibitionMatchInd == 0 &&
        g_d_GameSettings.humanTeamNumber == (g_Scores._A4 ^ g_GameLogic.homeTeamInd)) {
        StarMissionRaiseRosterBests();
        g_d_GameSettings.someChallengeModeFlag = 1;
    }
}

// .text:0x0005CFD0 size:0xC4 mapped:0x8069C064
void GameApplyChallengeWin(void) {
    StarMissionCompletionTracker* t = &starMissionCompletionTracker;
    int a = t->_441C;
    int b = t->_441E;
    int c;

    if (g_d_GameSettings.exhibitionMatchInd == 0 && g_Scores._A4 <= 1 &&
        (g_Scores._A4 ^ (g_GameLogic.homeTeamInd == lbl_3_common_bss_37400._40)) != 0) {
        if ((t->_4422 >= 4 && b == 5) ||
            (t->_4422 >= 5 && (c = (u8)t->_44EF) == 1 && a == 5)) {
            g_GameLogic.playOverFadeOutStarted = 0;
        }
        starMissionRelated2();
    }
}

// .text:0x0005CDB4 size:0x21C mapped:0x8069BE48
void GameTickEndOfGame(void) {
    switch (g_GameLogic._125) {
    case 0:
        changeScene(1, 6);
        g_GameLogic.scoreBook_teamDisplayed = 0;
        gGameScene._9B = 0;
        gGameScene._9A = 0;
        g_GameLogic._125 = 1;
        break;
    case 1:
        if (g_GameLogic.playOverFadeOutStarted < 0 || g_GameLogic.scoreBook_teamDisplayed != 0) {
            if (g_GameLogic.FrameCountOfCurrentPitch >= 40 && FindPadPressed(1, 0x1300) != 0) {
                g_GameLogic._125 = 2;
            }
            if (CameraMovieIsDone() != 0) {
                g_GameLogic._125 = 2;
            }
        }
        break;
    case 2:
        if (g_d_GameSettings.exhibitionMatchInd == 0 && g_d_GameSettings.bJMatchInd == 1) {
            changeSceneQuick(12, lbl_3_data_6104[starMissionCompletionTracker._441C]);
        } else {
            changeScene(3, 6);
        }
        BgmFadeOut(-1);
        g_GameLogic._125 = 3;
        break;
    case 3:
        if (gScreenFade._13 != 0) {
            CameraScriptStop();
            CameraScriptClearFov();
            g_GameLogic._125 = 4;
        }
        break;
    case 4:
        if (g_GameLogic.playOverFadeOutStarted >= 0) {
            SetGameStatus(14);
            QueueStreamStop();
        } else if (g_d_GameSettings.exhibitionMatchInd == 0 && g_d_GameSettings.bJMatchInd == 1) {
            g_GameLogic._125 = 5;
        } else {
            SetGameStatus(14);
            QueueStreamStop();
        }
        break;
    case 5:
        QueueStreamStop();
        g_GameLogic._125 = 6;
        break;
    case 6:
        g_GameLogic._128 = 1;
        g_GameLogic.framesOfExitingToMenu = 1;
        break;
    }
    if (g_GameLogic.playOverFadeOutStarted >= 0 && g_GameLogic.scoreBook_teamDisplayed == 0) {
        g_GameLogic.teamFielding = g_GameLogic.playOverFadeOutStarted;
        g_GameLogic.scoreBook_teamDisplayed = LoadFieldingTeamModels();
    }
}

// .text:0x0005CD24 size:0x90 mapped:0x8069BDB8
void GameReloadRunnersStep(void) {
    if (g_GameLogic._125 == 0) {
        gGameScene._9A = 0;
        RunnersInit();
        GameSceneResetPitcherCueFlag();
        ReleaseRunnerModels();
        g_GameLogic._125++;
    } else if (g_GameLogic._125 == 1) {
        if (LoadRunnerModels() != 0) {
            lbl_803CBC3C[2] = 0;
            SetGameStatus(0);
        }
    }
}

// .text:0x0005C74C size:0x5D8 mapped:0x8069B7E0
void GameUpdateScoreAfterPlay(int arg) {
    int forced = 0;
    u64 total = 0;
    s32 i;
    const inMemStrikes* strikes;
    int diff;
    s16 fielding;
    int limit;

    if ((g_Pitcher.strikeOutOrWalk == 2 || g_Pitcher.strikeOutOrWalk == 3) && g_Scores._9C > 0) {
        goto score;
    }
    if (!(g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL)) {
        return;
    }
    if (g_Scores._9C <= 0) {
        return;
    }
    strikes = &g_Strikes;
    if (g_Strikes.outs >= 3 && arg != 1) {
        return;
    }
    if (g_Stats.replayInd != 0 && g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
        return;
    }
    if (g_Scores._00 >= g_Scores._AA && g_Scores._AD != 0 && g_Ball.deadBallReason == DEAD_BALL_REASON_NONE) {
        fielding = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0];
        limit = g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0] + 1;
        if (fielding + g_Scores._9C > limit) {
            g_Scores._9C = limit - fielding;
        }
        if (g_Scores._9C < 0) {
            g_Scores._9C = 0;
        }
    }
    if (g_FieldingLogic._107 == 0 &&
        (g_Ball.ballInitialHitDoneInd == 0 || g_Ball.AtBat_ContactResult == 0 || g_Ball.AtBat_ContactResult == -1)) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[i].forceOutCd == 1) {
            forced++;
        }
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_NONE) {
        if (g_Strikes.outs >= 3) {
            if (g_Strikes.forcedOutToEndInningInd == 1) {
                return;
            }
            if (g_Strikes.storedOuts == 2 && g_Ball.AtBat_ContactResult == 3) {
                return;
            }
        } else if (strikes->outs + forced >= 3) {
            return;
        }
    }

score:
    if (g_Ball.deadBallReason != DEAD_BALL_REASON_GROUND_RULE_DOUBLE) {
        for (i = 0; i < 4; i++) {
            if (g_Runners[i].isEligibleToScore != 0 && g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                if (g_Stats.replayInd == 0) {
                    lbl_3_common_bss_32A94._26++;
                }
                g_Runners[i].isEligibleToScore = 0;
            }
        }
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
        g_Scores._04[g_Scores._AD][g_Scores._00] = g_Scores._9E + g_RunningLogic._12;
        g_Scores._C2 = g_RunningLogic._12;
    } else {
        g_Scores._04[g_Scores._AD][g_Scores._00] += g_Scores._9C;
        g_Scores._C2 += g_Scores._9C;
    }
    if (g_Scores._04[g_Scores._AD][g_Scores._00] > 99) {
        g_Scores._04[g_Scores._AD][g_Scores._00] = 99;
    }
    for (i = 1; i < 19; i++) {
        total += g_Scores._04[g_Scores._AD][i];
    }
    if (total > 99) {
        total = 99;
    }
    g_Scores._04[g_Scores._AD][0] = total;
    diff = g_Scores._04[0][0] - g_Scores._04[1][0];
    if (diff < -0x8000) {
        diff = -0x8000;
    }
    if (diff > 0x7FFF) {
        diff = 0x7FFF;
    }
    g_Scores._A6 = __abs(diff);
    StatsUpdatePitcherDecisions();
    g_Scores._9C = 0;
    if (g_Pitcher.strikeOutOrWalk != 2 && g_Pitcher.strikeOutOrWalk != 3 && g_Ball.deadBallReason != DEAD_BALL_REASON_HOME_RUN) {
        gGameScene._99 = 1;
    }
    if (g_Stats.replayInd == 0 && g_Pitcher.strikeOutOrWalk != 2 && g_Pitcher.strikeOutOrWalk != 3) {
        playSoundEffect(408);
    }
    GameCheckEndOfGame(1);
}

// .text:0x0005C69C size:0xB0 mapped:0x8069B730
void StartLiveBallWithoutHit(int base) {
    g_Ball.framesSinceHit = 100;
    g_Ball.framesSincePickOff = 0;
    g_FieldingLogic._107 = base + 1;
    g_FieldingLogic.throwSpeedType = 3;
    GameStartLiveBall();
    FieldersAssignRolesNoHit();
    RunnersClearLeadOff();
    if (g_Strikes.balls >= 4) {
        g_Runners[0].runnerOnFieldOrOutOrScored = RUNNER_STATUS_WALK_WHILE_STEALING;
    } else {
        g_Runners[0].runnerOnFieldOrOutOrScored = RUNNER_STATUS_SCORED_DEAD_BALL;
    }
}

// .text:0x0005C5C8 size:0xD4 mapped:0x8069B65C
void ScoreRunnersOnHomeRun(void) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD || g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY ||
            g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DEAD_BALL) {
            g_Scores._9C++;
            g_Runners[i].runnerOnFieldOrOutOrScored = RUNNER_STATUS_SCORED_DURING_PLAY;
        }
    }
}

// .text:0x0005C530 size:0x98 mapped:0x8069B5C4
u8 GetInningStage(int inning) {
    if (inning > g_Scores._AA) {
        return 5;
    }
    if (g_Scores._AA <= 3) {
        if (g_Scores._AA == inning && g_Scores._AD != 0) {
            return 4;
        }
        return 0;
    }
    if (inning == g_Scores._AA) {
        return 4;
    }
    if ((g_Scores._AA == 9 && inning >= 7) || (g_Scores._AA == 7 && inning >= 6)) {
        return 3;
    }
    if (inning >= 4) {
        return 2;
    }
    return 1;
}

// .text:0x0005C418 size:0x118 mapped:0x8069B4AC
void GameExitToMenuStep(void) {
    int flag = 0;

    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL ||
        (u8)(g_GameLogic.gameStatus - GAME_STATUS_HOMERUN_END) <= 3 ||
        g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY) {
        flag = 1;
    }
    if (g_UnkSimulation_31AC0._08 == 0) {
        if (gPadStates[0].pressed & 0x1000) {
            g_UnkSimulation_31AC0._08 = 1;
        }
    } else {
        if (flag) {
            changeScene(3, 6);
        }
        if (gScreenFade._13 != 0 && flag) {
            if (gDvdSys.transfer.idle == 1) {
                gGameScene._96 = 1;
                g_GameLogic.framesOfExitingToMenu = 1;
            } else if (g_UnkSimulation_31AC0._09 == 0) {
                DvdSysCancel();
                g_UnkSimulation_31AC0._09 = 1;
            }
        }
    }
}

static inline int stepEndGameStage(u8 port) {
    s16 status;

    switch (g_GameLogic.endGameStage) {
    case 0:
        McardTaskStart(port, 0, 0, 1, 0, 4, 5, 0, 0);
        g_GameLogic.endGameStage++;
        break;
    case 1:
        status = gCurrentTask->_10;
        if (status == 1 || status == 11 || status == 12 || status == 7) {
            g_GameLogic.endGameStage++;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

// .text:0x0005BD40 size:0x6D8 mapped:0x8069ADD4
void ScoreBookStep(void) {
    u8 port = gSystem._27;
    InputStruct* input = &g_Controls[port];

    if (g_GameLogic._125 >= 3) {
        if (g_GamePauseState._012 < 0x7FFE) {
            g_GamePauseState._012++;
        } else {
            g_GamePauseState._012 = 0x7FFF;
        }
    }
    switch (g_GameLogic._125) {
    case 0:
        g_GamePauseState._1DA = 0;
        g_GamePauseState._1DB = 0;
        g_GamePauseState._1D8 = 0;
        g_GamePauseState._012 = 0;
        g_GameLogic.scoreBook_teamDisplayed = 0;
        g_GameLogic.scoreBook_batter_pitcherStatsDisplayed = 0;
        g_GameLogic.scoreBook_scrollIndex = 0;
        g_GameLogic.scoreBook_logoFadeDirectionLeft_Right = 0;
        g_GameLogic._118 = 0;
        g_GameLogic._11A = -1;
        if (g_d_GameSettings.exhibitionMatchInd == 0) {
            ChallengeAwardGameCoins();
        }
        g_GameLogic._125 = 1;
        break;
    case 1:
        if (SpaniLoad(&lbl_3_data_6130[1], 12) != 0) {
            gGameScene._9A = 0;
            gGameScene._D1 = 1;
            g_GameLogic._125 = 2;
        }
        break;
    case 2:
        if (LoadMvpModel() != 0) {
            QueueStadiumStream(-1);
            g_GameLogic._125 = 3;
        }
        break;
    case 3:
        changeScene(1, 6);
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        g_GameLogic._125 = 4;
        break;
    case 4:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > 180) {
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            if (g_GameLogic._13D != 0) {
                if (g_d_GameSettings.exhibitionMatchInd == 0) {
                    g_GameLogic._125 = 7;
                } else {
                    g_GameLogic._125 = 6;
                }
            } else {
                g_GameLogic._125 = 7;
            }
        }
        break;
    case 5:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
            MessageWindowOpen(7, 0, 0, 0, 139);
            if (lbl_80353A90.mvpRosterID[0] >= 0) {
                MessageWindowSetStringArgs(inMemRoster[0][lbl_80353A90.mvpRosterID[0]].stats.CharID, 0, 0, 0);
            } else if (lbl_80353A90.mvpRosterID[1] >= 0) {
                MessageWindowSetStringArgs(inMemRoster[0][lbl_80353A90.mvpRosterID[1]].stats.CharID, 0, 0, 0);
            }
        }
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy >= 20 && (input->newButtonInput & INPUT_BUTTON_A)) {
            MessageWindowRequestClose();
        }
        if (gMessageWindow._03 == 4) {
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            g_GameLogic._125 = 6;
        }
        break;
    case 6:
        if (g_GameLogic.frames_memoryCardWriteOnMVP < 0x7FFE) {
            g_GameLogic.frames_memoryCardWriteOnMVP++;
        } else {
            g_GameLogic.frames_memoryCardWriteOnMVP = 0x7FFF;
        }
        if (stepEndGameStage(port)) {
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            g_GameLogic._125 = 7;
        }
        break;
    case 7:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > 45) {
            ScoreBookUpdate();
        }
        break;
    case 8:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > 45) {
            g_GamePauseState._1D8 ^= 1;
            g_GamePauseState._012 = 0;
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            g_GameLogic._125 = 7;
        }
        break;
    case 9:
        if (g_GameLogic.playOverFadeOutStarted >= 0) {
            changeScene(3, 6);
        } else if (g_d_GameSettings.exhibitionMatchInd == 0) {
            if (g_d_GameSettings.bJMatchInd == 1) {
                changeSceneQuick(12, lbl_3_data_6104[starMissionCompletionTracker._441C]);
            } else {
                changeSceneQuick(12, lbl_3_data_6104[starMissionCompletionTracker._441E]);
            }
        } else {
            changeScene(4, 6);
        }
        if (gScreenFade._13 != 0) {
            CameraScriptStop();
            CameraScriptClearFov();
            g_GameLogic._125 = 10;
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        }
        break;
    case 10:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > 10) {
            QueueStreamStop();
            g_GameLogic._125 = 11;
            gGameScene._CD = 1;
        }
        break;
    case 11:
        if (g_GameLogic.playOverFadeOutStarted >= 0) {
            SetGameStatus(23);
        } else {
            g_GameLogic._128 = 1;
            g_GameLogic.framesOfExitingToMenu = 1;
        }
        break;
    }
}

// .text:0x0005BA2C size:0x314 mapped:0x8069AAC0
void ScoreBookUpdate(void) {
    InputStruct* input = &g_Controls[gSystem._27];

    if (g_GamePauseState._1D8 == 0) {
        if (input->newButtonInput & INPUT_BUTTON_A) {
            if (g_GamePauseState._1DA == 0) {
                g_GameLogic._125 = 9;
                sndFXStartEx(440, gSfxVolumes[1], 63, 0);
            } else {
                gGameScene._CE = 1;
                g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
                g_GameLogic._125 = 8;
                sndFXStartEx(440, gSfxVolumes[1], 63, 0);
            }
        } else if (input->newButtonInput & INPUT_BUTTON_RIGHT) {
            if (g_GamePauseState._1DA == 0) {
                g_GamePauseState._1DA = 1;
                sndFXStartEx(439, gSfxVolumes[0], 63, 0);
            }
        } else if (input->newButtonInput & INPUT_BUTTON_LEFT) {
            if (g_GamePauseState._1DA == 1) {
                g_GamePauseState._1DA = 0;
                sndFXStartEx(439, gSfxVolumes[0], 63, 0);
            }
        }
    } else if (gGameScene._D2 == 0) {
        if (input->newButtonInput & INPUT_BUTTON_B) {
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            g_GameLogic._125 = 8;
            sndFXStartEx(441, gSfxVolumes[2], 63, 0);
        } else if ((input->newButtonInput & INPUT_TRIGGER_R) || (input->newButtonInput & INPUT_TRIGGER_L)) {
            if (input->newButtonInput & INPUT_TRIGGER_L) {
                g_GameLogic.scoreBook_logoFadeDirectionLeft_Right = 0;
            } else {
                g_GameLogic.scoreBook_logoFadeDirectionLeft_Right = 1;
            }
            g_GameLogic.scoreBook_teamDisplayed ^= 1;
            sndFXStartEx(439, gSfxVolumes[0], 63, 0);
        } else if (input->newButtonInput & INPUT_BUTTON_RIGHT) {
            if (g_GameLogic.scoreBook_batter_pitcherStatsDisplayed == 0) {
                g_GameLogic.scoreBook_batter_pitcherStatsDisplayed = 1;
                sndFXStartEx(439, gSfxVolumes[0], 63, 0);
            }
        } else if (input->newButtonInput & INPUT_BUTTON_LEFT) {
            if (g_GameLogic.scoreBook_batter_pitcherStatsDisplayed == 1) {
                g_GameLogic.scoreBook_batter_pitcherStatsDisplayed = 0;
                sndFXStartEx(439, gSfxVolumes[0], 63, 0);
            }
        } else if (input->buttonInput & INPUT_BUTTON_UP) {
            if (g_GameLogic.scoreBook_scrollIndex != 0) {
                g_GameLogic.scoreBook_scrollIndex--;
                sndFXStartEx(439, gSfxVolumes[0], 63, 0);
            }
        } else if (input->buttonInput & INPUT_BUTTON_DOWN) {
            if (g_GameLogic.scoreBook_scrollIndex < 4) {
                g_GameLogic.scoreBook_scrollIndex++;
                sndFXStartEx(439, gSfxVolumes[0], 63, 0);
            }
        }
    }
}

// .text:0x0005B5A0 size:0x48C mapped:0x8069A634
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void SetupNewGame(void) {
    InMemRunnerType* runners;
    int battingTeam;
    int r;
    s16 bases;
    int batter;
    int i;
    int j;

    g_d_GameSettings.challengeMinigame_baseCoinsEarned = 0;
    g_d_GameSettings.bJMatchRelated = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        if (g_GameLogic._13E[g_GameLogic.homeTeamInd] != 0) {
            g_GameLogic.AIDifficulty0Special3Weak[0] = lbl_3_data_6074[g_d_GameSettings.challengeDifficulty];
        } else {
            g_GameLogic.AIDifficulty0Special3Weak[1] = lbl_3_data_6074[g_d_GameSettings.challengeDifficulty];
        }
        if (g_d_GameSettings.bJMatchInd == 1) {
            g_Scores._00 = 9;
            g_Scores._AA = 9;
            g_Scores._AB = 9;
            g_Scores._AD = 1;
            g_GameLogic.homeTeamBattingInd_fieldingTeam ^= 1;
            g_GameLogic.awayTeamBattingInd_battingTeam ^= 1;
            g_GameLogic.teamBatting ^= 1;
            g_GameLogic.teamFielding ^= 1;
            r = rand() % 2;
            g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam] =
                lbl_3_data_5FF4[g_d_GameSettings.home_AwaySetting][g_d_GameSettings.challengeDifficulty][r].batter;
            g_Strikes.outs = g_Strikes.storedOuts =
                lbl_3_data_5FF4[g_d_GameSettings.home_AwaySetting][g_d_GameSettings.challengeDifficulty][r].outs;
            battingTeam = g_GameLogic.homeTeamBattingInd_fieldingTeam;
            g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] =
                lbl_3_data_5FF4[g_d_GameSettings.home_AwaySetting][g_d_GameSettings.challengeDifficulty][r].scoreDifference;
            if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] < 0) {
                g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0] =
                    -g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0];
                g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] = 0;
            }
#ifdef __MWERKS__
            // Keep the batter slot address live across the runner reset.
            {
                int* batterSlot = &g_GameLogic.currentBatterPerTeam[battingTeam];
                (void)batterSlot;
            }
#endif
            runners = g_Runners;
            bases = lbl_3_data_5FF4[g_d_GameSettings.home_AwaySetting][g_d_GameSettings.challengeDifficulty][r].occupiedBases;
            for (i = 1; i < 4; i++) {
#ifdef __MWERKS__
                // Reusing the base index for the empty ID keeps the three stores in r8.
                int index = runners[i].currentBase;
                runners[i].rosterID = index = -1;
#else
                runners[i].rosterID = -1;
#endif
            }
            batter = g_GameLogic.currentBatterPerTeam[battingTeam];
            if (bases & 0x1) {
                if (--batter < 1) {
                    batter = 9;
                }
                g_Runners[1].rosterID =
                    g_GameLogic.battingOrderAndPositionMapping[battingTeam][batter][0];
            }
            if (bases & 0x10) {
                if (--batter < 1) {
                    batter = 9;
                }
                g_Runners[2].rosterID =
                    g_GameLogic.battingOrderAndPositionMapping[battingTeam][batter][0];
            }
            if (bases & 0x100) {
                if (--batter < 1) {
                    batter = 9;
                }
                g_Runners[3].rosterID =
                    g_GameLogic.battingOrderAndPositionMapping[battingTeam][batter][0];
            }
            setBatterContactConstants();
            RunnersInit();
            g_d_GameSettings.home_AwaySetting ^= 1;
        } else {
            if (gGameSetup.captains[1] == 9 || starMissionCompletionTracker._16C2 == 42) {
                g_Scores._AA = lbl_8010B600[g_d_GameSettings.challengeDifficulty].bowser;
            } else {
                g_Scores._AA = lbl_8010B600[g_d_GameSettings.challengeDifficulty].regular;
            }
            g_Scores._AB = g_Scores._AA + 3;
        }
        g_Scores._C7 = lbl_8010B600[g_d_GameSettings.challengeDifficulty]._2;
    }
    for (i = 0; i < 54; i++) {
        for (j = 0; j < 10; j++) {
            if (starMissionCompletionTracker.characters[i].inGameMissionTracker[j].starMissionStatus != -2) {
                starMissionCompletionTracker.characters[i].inGameMissionTracker[j].starMissionStatus = 0;
            }
        }
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x0005B41C size:0x184 mapped:0x8069A4B0
void ChallengeAwardGameCoins(void) {
    int result = 2;
    int diff;

    if (g_Scores._A4 == 2) {
        result = 1;
    } else if (g_Scores._A4 == g_GameLogic.homeTeamInd) {
        result = 0;
    }
    if (g_d_GameSettings.bJMatchInd == 0) {
        g_d_GameSettings.challengeMinigame_baseCoinsEarned += lbl_3_data_607C[result];
        diff = __abs(g_Scores._04[g_GameLogic.homeTeamInd][0] - g_Scores._04[g_GameLogic.homeTeamInd ^ 1][0]);
        if (result == 0) {
            g_d_GameSettings.challengeMinigame_baseCoinsEarned += diff * lbl_3_data_607C[3] / 100;
        } else if (result == 2) {
            g_d_GameSettings.challengeMinigame_baseCoinsEarned += diff * lbl_3_data_607C[4] / 100;
        }
        g_d_GameSettings.challengeMinigame_baseCoinsEarned += g_GameLogic.TeamStars[0] * lbl_3_data_607C[5] / 100;
    } else {
        g_d_GameSettings.challengeMinigame_baseCoinsEarned += lbl_3_data_607C[result + 9];
        g_d_GameSettings.bJMatchRelated += lbl_3_data_607C[result + 12];
    }
}
