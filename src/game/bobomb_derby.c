#include "game/bobomb_derby.h"
#include "game/hud_state.h"
#include "game/roster_state.h"
#include "game/gameplay_tables.h"
#include "static/scene.h"
#include "game/UnknownHomes_Game.h"
#include "game/animation_state.h"
#include "game/pad_input.h"
#define REP_HEADER_DATA repHeaderData_3_31F0
#include "header_rep_data.h"
#include "game/game_math.h"
#include "game/minigame_fx.h"
#include "game/player_constants.h"
#include "game/ball_physics.h"
#include "game/fielding.h"
#include "game/baserunning.h"
#include "game/toy_field.h"
#include "game/game_batter.h"
#include "game/m_sound.h"
#include "game/pitcher.h"
#include "game/stadium_effects.h"
#include "game/minigame_flow.h"
#include "game/play_call_queue.h"
#include "game/game_loop.h"
#include "game/camera.h"
#include "static/UnknownHomes_Static.h"
#include "static/character_effects.h"
#include "musyx/musyx.h"
#include "Dolphin/mtx.h"
#include "Dolphin/rand.h"
#include "string.h"
#include "game/star_mission_events.h"
#include "static/particle.h"
#include "static/screen_fade.h"
#include "static/mcard_tasks.h"
#include "static/cameras.h"
#include "game/play_state.h"
#include "game/game_enums.h"

extern u8 gSfxVolumes[0x10];
extern u8 lbl_803CBC3C[];

extern s16 lbl_3_data_18C48[10];
extern u8 lbl_3_data_2127C[][5];
extern u8 lbl_3_data_2139C[8];
extern u8 lbl_3_data_213A4[][5];
extern u8 lbl_3_data_213D4[4][2];
extern u8 lbl_3_data_213DC[4];
extern u8 lbl_3_data_213E0[4];
extern u8 lbl_3_data_213E4[][2];
extern s16 lbl_3_data_213EC[10];
extern s16 lbl_3_data_21400[4][2];
extern f32 lbl_3_data_21438[4];
extern s16 lbl_3_data_21448[10];
extern u8 lbl_3_data_21488[][3];
extern s8 lbl_3_data_214A0[4][3][2];
extern s8 lbl_3_data_214B8[4][3];
extern s8 lbl_3_data_214C4[4][3];
extern s8 lbl_3_data_214D0[4][3];
extern s8 lbl_3_data_214DC[4][3];
extern s8 lbl_3_data_214E8[4][3];
extern s8 lbl_3_data_214F4[4][3];
extern s16 lbl_3_data_217A4[12];

extern void minigamesGXStuff(void);

static const Vec lbl_3_rodata_3240 = { 0.0f, -45.0f, 160.0f };
static u8 lbl_3_bss_B69C[0x1C]; // unreferenced, like the block at B67C in camera
static u8 lbl_3_bss_B699;
static u8 lbl_3_bss_B698;

static inline void setCpuInputFlags(u8 value) {
    s8 i = 0;
    do {
        g_Minigame.battingCpuInput[i] = value;
    } while (++i < 4);
}

static inline void updateCpuBatter(MiniGameStruct* mg, s8 slot) {
    s8 c;

    if ((c = g_Minigame.minigameControlStruct.characterIndex[slot]) >= 0 && c < 4 &&
        slot == g_Minigame.rosterID && g_Minigame.minigameControlStruct.cpuControlled[slot]) {
        g_Minigame.battingCpuInput[c] = 1;
        memset(&g_Minigame._1D7C[c], 0, sizeof(InputStruct));
        switch (g_Pitcher.pitcherActionState) {
        case 2:
            if (mg->_1DD0_u8 == 0) {
                MinigameAiPickSwingFrame();
                mg->_1DD0_u8 = 1;
            }
            if (g_Pitcher.windupCountdownUntilBallReleased <= mg->_1DCC) {
                g_Minigame._1D7C[c].buttonInput |= INPUT_BUTTON_A;
            }
            break;
        case 3:
            if (g_Ball.pitchHangtimeCounter < g_Pitcher.frameWhenUnhittable - mg->_1DCE_s16) {
                g_Minigame._1D7C[c].buttonInput |= INPUT_BUTTON_A;
            }
            break;
        }
    }
}

// Keep the slot loop in each caller so both copies use the same saved registers.
#define UPDATE_AT_BAT()                                                           \
    do {                                                                          \
        MiniGameStruct* mg;                                                       \
        s8 i;                                                                     \
                                                                                  \
        if (g_Minigame.turnOverStatus == 0) {                                     \
            if (MinigameCheckPause()) {                                                  \
                break;                                                            \
            }                                                                     \
            PitcherUpdate();                                                         \
            mg = &g_Minigame;                                                     \
            setCpuInputFlags(0);                                                  \
            i = 0;                                                                \
            do {                                                                  \
                updateCpuBatter(mg, i);                                           \
            } while (++i < 4);                                                    \
            atBat_batter();                                                       \
            setCpuInputFlags(0);                                                  \
            FieldersUpdateControlled();                                                         \
            RunnersUpdate();                                                         \
        }                                                                         \
        BobombDerbyCheckTurnEnd();                                                            \
    } while (0)

// .text:0x00112BD8 size:0x7C0 mapped:0x80751C6C
void BobombDerbyTick(void) {
    switch (g_GameLogic.gameStatus) {
    case GAME_STATUS_LOAD_GAME:
        BobombDerbyLoad();
        break;
    case GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING:
        BobombDerbyIntro();
        break;
    case GAME_STATUS_TRANSITION_TO_MINIGAME_START:
        BobombDerbyStartRound();
        break;
    case GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY:
        BobombDerbyNextBatter();
        break;
    case GAME_STATUS_DEFAULT:
        BobombDerbyPlayInit();
        break;
    case GAME_STATUS_AT_BAT:
        UPDATE_AT_BAT();
        break;
    case GAME_STATUS_LIVE_BALL:
        BobombDerbyLiveBall();
        break;
    case GAME_STATUS_TRANSITION:
        BobombDerbyEndTurn();
        break;
    case GAME_STATUS_MINIGAME_NEW_ROUND:
        BobombDerbyCheckRoundsDone();
        break;
    case GAME_STATUS_INNING_TRANSITION:
        BobombDerbyTurnFade();
        break;
    case GAME_STATUS_TRANSITION_MINIGAME_POSTGAME:
        BobombDerbyFinish();
        break;
    }
}

// .text:0x001128EC size:0x2EC mapped:0x80751980
void BobombDerbyResultFx(void) {
    CameraView* camera = GetCameraSnapshot(0);
    Vec eye;
    Vec pos;
    Mtx inv;
    Vec offset;
    u8 type;

    if (g_Minigame._18A6 <= 0) {
        eye = camera->eye;
        pos = camera->target;
        PSVECSubtract(&pos, &eye, &pos);
        PSVECNormalize(&pos, &pos);
        PSVECScale(&pos, 200.0f, &pos);
        PSVECAdd(&eye, &pos, &pos);
        if (pos.y > 55.0f) {
            pos.y = 55.0f;
        }
        PSMTXInverse(camera->view, inv);
        offset.x = (rand() % 10000 - 5000) / 250.0f;
        offset.y = (rand() % 1000 - 500) / 100.0f;
        offset.z = 0.0f;
        PSMTXMultVecSR(inv, &offset, &offset);
        PSVECAdd(&pos, &offset, &pos);
        if (pos.y > -55.0f) {
            pos.y = -55.0f + -10.0f * (rand() / 32767.0f);
        }
        if (lbl_3_bss_B699) {
            type = rand() % 5 + 8;
        } else {
            type = rand() % 4 + 4;
        }
        StadiumSpawnStreakBurst(&pos, &camera->eye, type, FALSE);
        lbl_3_bss_B699 = !lbl_3_bss_B699;
        g_Minigame._18A6 = rand() % 60 + 60;
    } else {
        g_Minigame._18A6--;
    }
    ParticleSetView(camera->view);
}

// .text:0x001128E8 size:0x4 mapped:0x8075197C
void BobombDerbyFrameStub(void) {
    return;
}

// .text:0x00112610 size:0x2D8 mapped:0x807516A4
void BobombDerbyLoad(void) {
    int i;

    if (g_GameLogic._125 == 0) {
        ResetPlayCallQueue();
        g_GameLogic.secondaryGameMode = SECONDARY_GAME_MODE_BOBOMB_DERBY;
        g_Minigame._17C0 = 0;
        for (i = 0; i < 4; i++) {
            g_Minigame.miniGameCurrentPoints[i] = 0;
            g_Minigame.miniGameLatestPoints[i] = 0;
            g_Minigame.minigamePoints_current_Latest[i][0] = 0;
            g_Minigame.minigamePoints_current_Latest[i][1] = 0;
            g_Minigame.minigameControlStruct._28[i] = -1;
            g_Minigame._18FC[i] = -1;
            g_Minigame._1900[i] = -1;
            g_Minigame.minigameControlStruct._24[i] = 1;
            g_Minigame.minigameFielderIndex[i] = -1;
            g_Minigame.bOD_HitPowerOfEachChar[i] = 0;
            g_Minigame.bODCharacterHRStreakTracker[i][0] = 0;
            g_Minigame.bODCharacterHRStreakTracker[i][1] = 0;
        }
        g_Scores._00 = 0;
        g_Minigame.turnNumberWithinRound = 0;
        g_Minigame.pointsReqToWin_challenge = 0;
        g_Minigame._1A37 = 0;
        g_Minigame.minigamePlayerSelectedOrder = -1;
        g_Minigame.rosterID = -1;
        g_Minigame._17C0 = 0;
        g_Minigame.bOD_KingBombInd = 0;
        g_Minigame.bODAngleIndexBasedOnHitPower = 0;
        g_Minigame._18A0 = 0;
        g_Minigame.bB_bombBarrelHitInd = 0;
        g_Minigame.bB_bombBarrelID = 0;
        g_Minigame._18A6 = 30;
        g_Minigame.bODControllerInputAllowedInd = 0;
        if (!g_Minigame.multiPlayerInd) {
            g_Scores._AA = 1;
            g_Minigame.bODRoundStartingNumPitches = lbl_3_data_21400[g_Minigame.soloMinigameDifficulty][0];
            g_Minigame.pointsReqToWin_challenge = lbl_3_data_21400[g_Minigame.soloMinigameDifficulty][1];
            for (i = 0; i < 4; i++) {
                g_Minigame.minigameControlStruct.aIStrength[i] = lbl_3_data_2127C[g_Minigame.GameMode_MiniGame][g_Minigame.soloMinigameDifficulty];
            }
        } else {
            if (g_Minigame._1A3C) {
                for (i = 0; i < 4; i++) {
                    g_Minigame.minigameControlStruct.aIStrength[i] = lbl_3_data_2127C[7][0];
                }
            }
            g_Scores._AA = lbl_3_data_213E4[g_Minigame.miniGameNumberOfParticipants - 2][0];
            g_Minigame.bODRoundStartingNumPitches = lbl_3_data_213E4[g_Minigame.miniGameNumberOfParticipants - 2][1];
        }
        if (!g_Minigame.multiPlayerInd && !g_Minigame._1A3C) {
            if (!g_Minigame.multiPlayerInd && !g_Minigame._1A3C &&
                g_Minigame.soloMinigameDifficulty == MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
                g_Minigame._1AD8 = 9;
            } else {
                g_Minigame._1AD8 = RandomInt_Game_Range(4, 9);
            }
            g_Minigame._1AD9 = 1;
        } else if (g_Minigame._1A3C) {
            g_Minigame._1AD8 = RandomInt_Game_Range(0, 2);
            g_Minigame._1AD9 = RandomInt_Game_Range(2, 3);
        } else {
            g_Minigame._1AD8 = 9;
            g_Minigame._1AD9 = 1;
        }
        g_GameLogic._125++;
    } else {
        SetGameStatus(GAME_STATUS_GAME_START_MOVIE);
    }
}

// .text:0x001125D0 size:0x40 mapped:0x80751664
void BobombDerbyIntro(void) {
    sndFXStart(0x1BD, gSfxVolumes[6], 0x3F);
    SetGameStatus(GAME_STATUS_TRANSITION_TO_MINIGAME_START);
}

// .text:0x00112558 size:0x78 mapped:0x807515EC
void BobombDerbyStartRound(void) {
    g_Scores._00++;
    g_Minigame.turnNumberWithinRound = 0;
    if (!g_Minigame.multiPlayerInd) {
        SetGameStatus(GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY);
    } else {
        if (g_Scores._00 == 1) {
            MinigameShufflePlayers();
        }
        SetGameStatus(GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY);
        MinigameQueueBanner(4, 0);
    }
}

// .text:0x00112450 size:0x108 mapped:0x807514E4
void BobombDerbyNextBatter(void) {
    switch (g_GameLogic._125) {
    case 0:
        g_Minigame.rosterID = g_Minigame.minigameControlStruct._14[g_Minigame.turnNumberWithinRound];
        g_GameLogic.pre_PostMiniGameInd = 1;
        g_Minigame.miniGameTurnCounter = 0;
        g_Minigame.pointsTargetReachedInd = 0;
        g_Minigame.bOD_HRStreak = 0;
        BallReset();
        PitcherResetState(FALSE);
        setInMemPitcherConstants(-1);
        setBatterContactConstants();
        setInMemBatterConstants(g_Minigame.rosterID);
        lbl_803CBC3C[2] = 0;
        g_GameLogic._125++;
        break;
    case 1:
        if (someAnimationIndFunction()) {
            lbl_3_common_bss_32234[1] = 1;
            g_GameLogic._125++;
        }
        break;
    default:
        gGameScene._B6 = 1;
        SetGameStatus(GAME_STATUS_DEFAULT);
        break;
    }
}

// .text:0x00112230 size:0x220 mapped:0x807512C4
void BobombDerbyPlayInit(void) {
    s32 i;
    int type;

    BobombDerbyResetField();
    g_Minigame.turnOverStatus = 0;
    g_Minigame.bODRelated2 = 0;
    g_Minigame.bODRelated3 = 0;
    g_Minigame.bODControllerInputAllowedInd = 1;
    g_Minigame.bOD_KingBombInd = 0;
    g_Minigame.bOD_hitFinishedInd = 0;
    for (i = 0; i < 10; i++) {
        g_Minigame._1A96[i] = 0;
    }
    g_Ball.totalFramesAtPlay = 0;
    g_FieldingLogic._110 = 0;
    g_Pitcher.windupCountdownUntilBallReleased = lbl_3_data_21448[4];
    if (g_GameLogic.pre_PostMiniGameInd) {
        g_GameLogic.minigameLastTurnSuccessInd = 1;
        g_GameLogic.hudElementLoadingInd = 1;
    } else {
        g_GameLogic.minigameLastTurnSuccessInd = 0;
    }
    g_GameLogic.pre_PostMiniGameInd = 0;
    if (g_Minigame.miniGameNumberOfParticipants > 1) {
        g_Minigame.barrelBatter_BODPitchSelectionType = lbl_3_data_213DC[g_Scores._00 - 1];
    } else if (g_Minigame.soloMinigameDifficulty == MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
        type = g_Minigame.miniGameTurnCounter / 5;
        if (type > 4) {
            type = 4;
        }
        g_Minigame.barrelBatter_BODPitchSelectionType = type;
    } else if (g_Minigame.miniGameTurnCounter < 5) {
        g_Minigame.barrelBatter_BODPitchSelectionType = lbl_3_data_213D4[g_Minigame.soloMinigameDifficulty][0];
    } else {
        g_Minigame.barrelBatter_BODPitchSelectionType = lbl_3_data_213D4[g_Minigame.soloMinigameDifficulty][1];
    }
    minigamesSetSomePointers();
    minigamesGXStuff();
    minigamesSetSomePointers2();
    CrowdVoiceStop();
    changeScene(1, 6);
    SetGameStatus(GAME_STATUS_AT_BAT);
}

// .text:0x001121A4 size:0x8C mapped:0x80751238
void BobombDerbyResetField(void) {
    setInMemBatterConstants(g_Minigame.rosterID);
    BallInit();
    PitcherInit();
    setDefaultInMemBatter();
    RunnersResetState();
    FieldingResetState();
    BobombDerbyClearAiPads();
    ResetStadiumEffects();
    SetModelEventsEnabled(1);
    g_FieldingLogic._0AE = 0;
    g_UnkSimulation_31AC0.delaySimulation = 0;
    g_UnkSimulation_31AC0.delayFrames = 4;
}

// .text:0x00112128 size:0x7C mapped:0x807511BC
void BobombDerbyEndTurn(void) {
    g_Minigame.turnNumberWithinRound++;
    if (!g_Minigame.multiPlayerInd) {
        SetGameStatus(GAME_STATUS_TRANSITION_MINIGAME_POSTGAME);
    } else if (g_Minigame.turnNumberWithinRound >= g_Minigame.miniGameNumberOfParticipants) {
        SetGameStatus(GAME_STATUS_MINIGAME_NEW_ROUND);
    } else {
        SetGameStatus(GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY);
    }
    gGameScene._B7 = 1;
}

// .text:0x001120E0 size:0x48 mapped:0x80751174
void BobombDerbyCheckRoundsDone(void) {
    if (g_Scores._00 >= g_Scores._AA) {
        SetGameStatus(GAME_STATUS_TRANSITION_MINIGAME_POSTGAME);
    } else {
        SetGameStatus(GAME_STATUS_TRANSITION_TO_MINIGAME_START);
    }
}

// .text:0x00112070 size:0x70 mapped:0x80751104
void BobombDerbyFinish(void) {
    MinigameRankPlayers();
    SetGameStatus(GAME_STATUS_MVP_END_GAME);
    g_Minigame._18A6 = rand() % 30 + 15;
    ParticleChargePitchFree();
    minigamesSetSomePointers();
    minigamesGXStuff();
    minigamesSetSomePointers2();
}

// .text:0x00111F80 size:0xF0 mapped:0x80751014
void BobombDerbyTurnFade(void) {
    switch (g_GameLogic._125) {
    case 0:
        changeScene(1, 6);
        g_GameLogic._125 = 1;
        break;
    case 1:
        if (g_GameLogic.FrameCountOfCurrentPitch >= lbl_3_data_18C48[2] ||
            (g_GameLogic.FrameCountOfCurrentPitch >= lbl_3_data_18C48[1] && FindPadPressed(1, 0x1100))) {
            changeScene(3, 6);
            g_GameLogic._125 = 2;
        }
        break;
    case 2:
        if (gScreenFade._13) {
            CameraScriptStop();
            CameraScriptClearFov();
            g_GameLogic._125 = 3;
        }
        break;
    case 3:
        SetGameStatus(GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY);
        break;
    }
}

// .text:0x00111C5C size:0x324 mapped:0x80750CF0
void BobombDerbyAtBat(void) {
    UPDATE_AT_BAT();
}

#undef UPDATE_AT_BAT

// .text:0x00111AC4 size:0x198 mapped:0x80750B58
void BobombDerbyCheckTurnEnd(void) {
    if (g_Minigame.turnOverStatus == 0) {
        if (g_Pitcher.pitcherActionState == 4) {
            if (g_Minigame.miniGameTurnCounter >= g_Minigame.bODRoundStartingNumPitches) {
                g_Minigame.turnOverStatus = 1;
                g_Minigame.pointsTargetReachedInd = 1;
            }
            g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] = 0;
            ParticleChargePitchFree();
        }
        return;
    }
    if (g_Minigame.turnOverStatus == 1) {
        g_Minigame.turnOverStatus = 2;
        g_GameLogic.CountdownUntilFade = lbl_3_data_21448[0];
    }
    g_GameLogic.CountdownUntilFade--;
    if (g_Minigame.pointsTargetReachedInd &&
        (!g_Minigame.multiPlayerInd ||
         (g_Minigame.multiPlayerInd && g_Minigame.turnNumberWithinRound + 1 >= g_Minigame.miniGameNumberOfParticipants &&
          g_Scores._00 >= g_Scores._AA)) &&
        !g_Minigame._1A37 && g_GameLogic.CountdownUntilFade == 0x43) {
        sndFXStart(0x1BE, gSfxVolumes[7], 0x3F);
    }
    if (g_GameLogic.CountdownUntilFade == 7) {
        changeScene(3, 6);
    }
    if (g_GameLogic.CountdownUntilFade <= 0) {
        BobombDerbyStartTransition();
    }
}

// .text:0x00111A88 size:0x3C mapped:0x80750B1C
void BobombDerbyStartTransition(void) {
    g_GameLogic.pre_PostMiniGameInd = 1;
    g_GameLogic.minigameLastTurnSuccessInd = 1;
    g_GameLogic.hudLoadingRelated = 1;
    SetGameStatus(GAME_STATUS_TRANSITION);
}

// .text:0x001118B4 size:0x1D4 mapped:0x80750948
void MinigamePitcherAutoPitch(void) {
    int frame = lbl_3_data_21448[3];
    u8 mode = g_Minigame.GameMode_MiniGame;
    u8 ready = 1;
    BOOL barrel = g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BARREL_BATTER;
    int idx;
    int sel;

    if (barrel) {
        frame = lbl_3_data_217A4[6];
    }
    if (!barrel) {
        ready = g_Minigame._1DF4;
    }
    if (g_Pitcher.currentStateFrameCounter > frame && ready) {
        if (mode == MINI_GAME_ID_BARREL_BATTER) {
            g_Minigame.minigamePitchSpeedAdjustment = lbl_3_data_217A4[9];
        } else {
            sel = g_Minigame._1DF5;
            if (sel < 3) {
                if (sel < 2) {
                    idx = sel * 2;
                    idx += RandomIndexFromWeights(&lbl_3_data_213A4[g_Minigame.barrelBatter_BODPitchSelectionType][idx], 2);
                } else {
                    idx = 4;
                }
                g_Minigame.minigamePitchSpeedAdjustment = lbl_3_data_2139C[idx] + rand() % 7 - 3;
            } else if (sel == 3) {
                g_Minigame.bOD_KingBombInd = 1;
                idx = RandomIndexFromWeights(lbl_3_data_213A4[g_Minigame.barrelBatter_BODPitchSelectionType], 5);
                g_Minigame.minigamePitchSpeedAdjustment = lbl_3_data_2139C[idx] + rand() % 7 - 3;
            } else {
                g_Pitcher.starPitchInd = 1;
                g_Pitcher.starPitchType = 1;
            }
        }
        SetPitcherActionState(2);
    }
}

// .text:0x00111738 size:0x17C mapped:0x807507CC
void BobombDerbyLiveBall(void) {
    int i;

    ballPhysica();
    BobombDerbyAimBatterRunner();
    if (g_Ball.bODQualifyingHitInd && g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN &&
        (g_Ball.ballDistanceFromHome > lbl_3_data_21438[3] || g_Minigame.bODRelated3)) {
        BobombDerbyBallFxUpdate();
        g_Minigame.bOD_hitFinishedInd = 1;
    }
    for (i = 0; i < 10; i++) {
        if (g_Minigame._1A96[i] != 0) {
            g_Minigame._1A96[i]--;
            if (g_Minigame._1A96[i] == 0) {
                RumblePlayer(g_Minigame.minigameControlStruct.characterIndex[g_Minigame.rosterID], 0);
            }
        }
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_FOUL) {
        g_Minigame.bOD_hitFinishedInd = 1;
    }
    CrowdUpdate();
    BobombDerbyScoreHit();
}

// .text:0x001112B4 size:0x484 mapped:0x80750348
void BobombDerbyScoreHit(void) {
    if (g_Minigame.turnOverStatus == 0) {
        if (g_Ball.framesOnGroundUntilPickedUp) {
            g_GameLogic.CountdownUntilFade = lbl_3_data_21448[1];
            g_Minigame.turnOverStatus = 1;
            g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] = 0;
        } else if (g_Ball.deadBallReason) {
            if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
                g_GameLogic.CountdownUntilFade = lbl_3_data_21448[2];
                g_Minigame.bOD_HRStreak++;
                BobombDerbyRecordSwing();
            } else {
                g_GameLogic.CountdownUntilFade = lbl_3_data_21448[2];
                g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] = 0;
            }
            g_Minigame.turnOverStatus = 1;
        }
        return;
    }
    if (g_Minigame.turnOverStatus == 1) {
        g_Minigame.turnOverStatus = 2;
        if (!g_Minigame.multiPlayerInd && g_Minigame.soloMinigameDifficulty <= 2 &&
            g_Minigame.miniGameCurrentPoints[g_Minigame.rosterID] >= g_Minigame.pointsReqToWin_challenge) {
            g_Minigame.pointsTargetReachedInd = 1;
            g_Minigame._1A37 = 1;
            g_Minigame.challenge_minigame_haven_tWonYetIndicator = 0;
            MinigameQueueBanner(1, lbl_3_data_21448[9]);
        } else if (g_Minigame.miniGameTurnCounter >= g_Minigame.bODRoundStartingNumPitches) {
            if (!g_Minigame.multiPlayerInd && g_Minigame.soloMinigameDifficulty == 3 && g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN &&
                g_Minigame.miniGameTurnCounter < 20) {
                if (g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] < g_Minigame.miniGameTurnCounter) {
                    g_Minigame.pointsTargetReachedInd = 1;
                }
            } else {
                g_Minigame.pointsTargetReachedInd = 1;
            }
        }
    }
    if (g_Minigame.bODControllerInputAllowedInd && !g_Minigame.bODRelated) {
        g_GameLogic.CountdownUntilFade--;
        if (g_Minigame.pointsTargetReachedInd &&
            (!g_Minigame.multiPlayerInd ||
             (g_Minigame.multiPlayerInd && g_Minigame.turnNumberWithinRound + 1 >= g_Minigame.miniGameNumberOfParticipants &&
              g_Scores._00 >= g_Scores._AA)) &&
            !g_Minigame._1A37 && g_GameLogic.CountdownUntilFade == 0x43) {
            sndFXStart(0x1BE, gSfxVolumes[7], 0x3F);
        }
        if (g_GameLogic.CountdownUntilFade == 7) {
            changeScene(3, 6);
        }
        if (g_GameLogic.CountdownUntilFade <= 0) {
            BobombDerbyEndPlay();
        }
    }
}

// .text:0x00111250 size:0x64 mapped:0x807502E4
void BobombDerbyEndPlay(void) {
    g_GameLogic.pre_PostMiniGameInd = 1;
    g_GameLogic.minigameLastTurnSuccessInd = 1;
    g_GameLogic.hudLoadingRelated = 1;
    SetShadowsOff(0);
    if (g_Minigame.pointsTargetReachedInd == 1) {
        SetGameStatus(GAME_STATUS_TRANSITION);
    } else {
        SetGameStatus(GAME_STATUS_DEFAULT);
    }
}

// .text:0x001111D0 size:0x80 mapped:0x80750264
void BobombDerbyAimBatterRunner(void) {
    InMemRunnerType* runner = &g_Runners[0];
    int angle;

    if (lbl_3_common_bss_32220._8 == 4) {
        angle = g_Ball.Hit_HorizontalAngle;
        if (angle < 0x200) {
            angle = 0x200;
        }
        if (angle > 0x600) {
            angle = 0x600;
        }
        runner->runningAngle = -shortAngleToRad(angle) - 1.5707964f;
    }
}

// .text:0x00111038 size:0x198 mapped:0x807500CC
void BobombDerbyRecordSwing(void) {
    s16 power = g_Ball.Hit_HorizontalPower;
    f32 points;

    g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0]++;
    if (g_Minigame.bOD_HitPowerOfEachChar[g_Minigame.rosterID] < power) {
        g_Minigame.bOD_HitPowerOfEachChar[g_Minigame.rosterID] = power;
    }
    points = power;
    if (g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] > 1) {
        points += lbl_3_data_213EC[8] * g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0];
    }
    if (g_Minigame.bOD_KingBombInd) {
        points += lbl_3_data_213EC[7];
    }
    g_Minigame.miniGameLatestPoints[g_Minigame.rosterID] = points;
    g_Minigame.miniGameCurrentPoints[g_Minigame.rosterID] += (s16)points;
    if (!g_d_GameSettings.exhibitionMatchInd && g_Minigame.rosterID == lbl_3_common_bss_37400._40) {
        StarMissionCheckEvent(0, points, g_Minigame.bOD_KingBombInd);
    }
}

// .text:0x00110AD4 size:0x564 mapped:0x8074FB68
void BobombDerbyBallFxUpdate(void) {
    Vec pos;
    f32 x;
    int i;
    int horizontal;
    int vertical;
    int type;

    if (!g_Minigame.bODRelated3) {
        for (i = 9; i > 0; i--) {
            g_Minigame._1AA0[g_Minigame.rosterID][i] = g_Minigame._1AA0[g_Minigame.rosterID][i - 1];
        }
        g_Minigame._1AA0[g_Minigame.rosterID][0] = g_Minigame.bODAngleIndexBasedOnHitPower;
        pos.x = g_Ball.AtBat_Contact_BallPos.x;
        pos.y = -g_Ball.AtBat_Contact_BallPos.y;
        pos.z = g_Ball.AtBat_Contact_BallPos.z;
        g_Minigame.bB_bombBarrelHitInd = Atan2Angle(pos.x, pos.z);
        g_Minigame.bB_bombBarrelID = Atan2Angle(g_Ball.ballDistanceFromHome, -pos.y);
        if (g_Pitcher.starPitchInd) {
            StadiumSpawnStreakBurst(&pos, &GetCamera(0)->eye, RandomInt_Game_Range(0, 3), TRUE);
        } else if (g_Minigame.bOD_KingBombInd) {
            StadiumSpawnStreakBurst(&pos, &GetCamera(0)->eye, 13, TRUE);
        } else {
            StadiumSpawnStreakBurst(&pos, &GetCamera(0)->eye, RandomInt_Game_Range(8, 12), TRUE);
        }
        g_Minigame.bODRelated3 = 1;
        g_Minigame._1DF7 = 1;
        g_Minigame._18A0 = 1;
        g_Minigame._18A6 = RandomInt_Game_Range(lbl_3_data_213E0[0], lbl_3_data_213E0[1]);
        if (g_Pitcher.starPitchInd) {
            g_Minigame.bODControllerInputAllowedInd = 0;
        } else if (g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] <= 1 || g_Minigame.bOD_KingBombInd) {
            g_Minigame.bODControllerInputAllowedInd = 1;
            g_Minigame._1DF8 = 1;
        } else {
            g_Minigame.bODControllerInputAllowedInd = 0;
        }
        ParticleChargePitchFree();
        for (i = 0; i < 10; i++) {
            if (g_Minigame._1A96[i] == 0) {
                g_Minigame._1A96[i] = lbl_3_data_21448[8];
                break;
            }
        }
    } else if (!g_Minigame.bODControllerInputAllowedInd) {
        if (--g_Minigame._18A6 > 0) {
            return;
        }
        horizontal = rand() % lbl_3_data_21448[5];
        if (rand() & 1) {
            horizontal = -horizontal;
        }
        horizontal += g_Minigame.bB_bombBarrelHitInd;
        vertical = rand() % lbl_3_data_21448[6];
        if (rand() & 1) {
            vertical = -vertical;
        }
        vertical += g_Minigame.bB_bombBarrelID;
        getComponentsFromSAng(horizontal, &pos.x, &pos.z);
        getComponentsFromSAng(vertical, &x, &pos.y);
        pos.x *= lbl_3_data_21438[3];
        pos.z *= lbl_3_data_21438[3];
        pos.y = pos.y / x;
        pos.y *= -lbl_3_data_21438[3];
        if (g_Pitcher.starPitchInd) {
            StadiumSpawnStreakBurst(&pos, &GetCamera(0)->eye, RandomInt_Game_Range(0, 3), TRUE);
        } else if (g_Minigame._18A0 & 1) {
            StadiumSpawnStreakBurst(&pos, &GetCamera(0)->eye, RandomInt_Game_Range(4, 7), TRUE);
        } else {
            StadiumSpawnStreakBurst(&pos, &GetCamera(0)->eye, RandomInt_Game_Range(8, 12), TRUE);
        }
        g_Minigame._18A6 = RandomInt_Game_Range(lbl_3_data_213E0[2], lbl_3_data_213E0[3]);
        g_Minigame._18A0++;
        if (g_Pitcher.starPitchInd) {
            if (g_Minigame._18A0 >= 10) {
                g_Minigame.bODControllerInputAllowedInd = 1;
                g_Minigame._1DF8 = 1;
            }
        } else if (g_Minigame._18A0 >= g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] ||
                   g_Minigame._18A0 >= lbl_3_data_21448[7]) {
            g_Minigame.bODControllerInputAllowedInd = 1;
            g_Minigame._1DF8 = 1;
        }
        for (i = 0; i < 10; i++) {
            if (g_Minigame._1A96[i] == 0) {
                g_Minigame._1A96[i] = lbl_3_data_21448[8];
                break;
            }
        }
    }
}

// .text:0x00110A38 size:0x9C mapped:0x8074FACC
int MinigameGetPitchTravelFrames(void) {
    if (g_Pitcher.starPitchInd) {
        switch (g_Pitcher.starPitchType) {
        case 1:
            return 20;
        default:
            return 20;
        }
    }
    return 35.0f + -0.18867925f * (g_Minigame.minigamePitchSpeedAdjustment - 138.0f);
}

// .text:0x00110A04 size:0x34 mapped:0x8074FA98
void BobombDerbyClearAiPads(void) {
    memset(g_Minigame._1D7C, 0, 0x78);
}

// .text:0x00110634 size:0x3D0 mapped:0x8074F6C8
void MinigameAiPickSwingFrame(void) {
    MiniGameStruct* mg = &g_Minigame;
    int swing[3];
    int timing[3];
    s8 i;
    u8 strength = g_Minigame.minigameControlStruct.aIStrength[g_Minigame.rosterID];
    s16 frame;
    int idx;

    i = 0;
    do {
        swing[i] = lbl_3_data_21488[strength][i];
        swing[i] += g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] * lbl_3_data_214B8[strength][i];
        if (g_Minigame._1DF6) {
            swing[i] += lbl_3_data_214E8[strength][i];
        } else if (g_Minigame.bOD_KingBombInd) {
            swing[i] += lbl_3_data_214D0[strength][i];
        }
        if (swing[i] < 0) {
            swing[i] = 0;
        }
    } while (++i < 3);
    i = 0;
    do {
        timing[i] = lbl_3_data_21488[strength][i];
        timing[i] += g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] * lbl_3_data_214C4[strength][i];
        if (g_Minigame._1DF6) {
            timing[i] += lbl_3_data_214F4[strength][i];
        } else if (g_Minigame.bOD_KingBombInd) {
            timing[i] += lbl_3_data_214DC[strength][i];
        }
        if (timing[i] < 0) {
            timing[i] = 0;
        }
    } while (++i < 3);
    frame = g_hitShorts.framesUntilChargeIsEnabled;
    switch (PickWeightedIndex(swing, 3)) {
    case 0:
    default:
        frame += RandomInt_Game_Range(3, g_Batter.frameFullyCharged - 3);
        break;
    case 1:
        frame += RandomInt_Game_Range(3, g_Batter.frameChargeDownBegins - g_Batter.frameFullyCharged - 3) + g_Batter.frameFullyCharged;
        break;
    case 2:
        frame += RandomInt_Game_Range(3, g_hitShorts.frameChargeDownEnds) + g_Batter.frameChargeDownBegins;
        break;
    }
    idx = PickWeightedIndex(timing, 3);
    mg->_1DCE_s16 = swingSoundFrame[1][idx] + RandomInt_Game_Range(lbl_3_data_214A0[strength][idx][0], lbl_3_data_214A0[strength][idx][1]);
    mg->_1DCC = (s16)frame - (MinigameGetPitchTravelFrames() - mg->_1DCE_s16);
    if (mg->_1DCC < g_hitShorts.framesUntilChargeIsEnabled + 1) {
        mg->_1DCC = g_hitShorts.framesUntilChargeIsEnabled + 1;
    }
}
