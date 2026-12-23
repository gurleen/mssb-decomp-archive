#include "game/chain_chomp_sprint.h"
#include "game/roster_state.h"
#include "game/UnknownHomes_Game.h"
#include "game/pad_input.h"
#define REP_HEADER_DATA repHeaderData_3_36D8
#include "header_rep_data.h"
#include "game/game_math.h"
#include "game/toy_field.h"
#include "game/minigame_hud.h"
#include "game/kinoko.h"
#include "game/player_constants.h"
#include "game/ball_physics.h"
#include "game/sta_c2.h"
#include "game/m_sound.h"
#include "game/baserunning.h"
#include "game/minigame_flow.h"
#include "game/minigame_fx.h"
#include "game/play_call_queue.h"
#include "game/game_loop.h"
#include "static/UnknownHomes_Static.h"
#include "musyx/musyx.h"
#include "Dolphin/mtx.h"
#include "Dolphin/rand.h"
#include "string.h"
#include "game/star_mission_events.h"
#include "static/sub.h"
#include "static/screen_fade.h"
#include "static/effect_puff.h"
#include "static/cameras.h"
#include "static/model.h"
#include "static/particle.h"

// The runner and coin calculations share one scale with both sort callbacks.
// Access it by address so MWCC does not emit a second copy of 100.0f.
static const f32 lbl_3_rodata_3728 = 100.0f;
#define DISTANCE_SCALE (*(const f32*)&lbl_3_rodata_3728)

// The chain chomp, at g_Minigame._CB0
typedef struct ChainChompSprintMushroom {
    /* 0x00 */ VecXYZ _00;
    /* 0x0C */ Vec _0C;
    /* 0x18 */ f32 _18;
    /* 0x1C */ s16 _1C;
    /* 0x1E */ u8 _1E;
} ChainChompSprintMushroom;

// One per player, at g_Minigame._1DCC
typedef struct {
    /* 0x0 */ s16 _0;
    /* 0x2 */ u8 _2;
    /* 0x3 */ s8 _3;
    /* 0x4 */ s8 _4;
    /* 0x5 */ u8 _5;
    /* 0x6 */ s8 _6;
    /* 0x7 */ s8 _7;
} ChainChompSprintCpu;

// A place a CPU runner could run to, sorted by distance
typedef struct {
    /* 0x0 */ f32 dist;
    /* 0x4 */ u8 dir;
    /* 0x5 */ s8 target;
} ChainChompSprintAiTarget;

extern u8 gSfxVolumes[0x10];
extern u16 lbl_3_data_81FC[0x39];
extern u8 lbl_3_data_21278[2];
extern u8 lbl_3_data_2127C[8][5];
extern f32 lbl_3_data_217F8[3];
extern s16 lbl_3_data_21804[5][9];
extern u8 lbl_3_data_21860[5][4];
extern u8 lbl_3_data_21874[8];
extern u8 lbl_3_data_2187C[4][2];
extern u8 lbl_3_data_21884[4][2];
extern f32 lbl_3_data_2188C[7];
extern s16 lbl_3_data_218A8;
extern u8 lbl_3_data_218AC[5][3];
extern f32 lbl_3_data_218BC[18];
extern s16 lbl_3_data_21904[12];
extern s16 lbl_3_data_21924[4];
extern s8 lbl_3_data_2192C[4][2];
extern f32 lbl_3_data_21934[4];
extern s8 lbl_3_data_21944[4][2];
extern s16 lbl_3_data_2194C[4][2];
extern s16 lbl_3_data_2195C[4][2];
extern s8 lbl_3_data_2196C[4][2];
extern s8 lbl_3_data_21974[4][2];
extern s8 lbl_3_data_2197C[4];
extern s8 lbl_3_data_21980[4];

extern void minigamesGXStuff(void);

s32 lbl_3_data_265F0 = -1;

// .bss is laid out in reverse declaration order
static u8 lbl_3_bss_B79C[0x24]; // Unreferenced storage before piranha_panic at 0xB7C0.
static s32 lbl_3_bss_B798;
static f32 lbl_3_bss_B794;
static u8 lbl_3_bss_B791;
static u8 lbl_3_bss_B790; // read by no code here, but B791 sits at an odd offset

// .text:0x00141A30 size:0x214 mapped:0x80780AC4
void ChainChompSprintTick(void) {
    switch (g_GameLogic.gameStatus) {
    case GAME_STATUS_LOAD_GAME:
        ChainChompSprintSetup();
        break;
    case GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING:
        ChainChompSprintIntro();
        break;
    case GAME_STATUS_DEFAULT:
        ChainChompSprintPlayInit();
        break;
    case GAME_STATUS_LIVE_BALL:
        ChainChompSprintUpdate();
        break;
    case GAME_STATUS_TRANSITION_MINIGAME_POSTGAME:
        ChainChompSprintFinish();
        break;
    }
}

// .text:0x00141A2C size:0x4 mapped:0x80780AC0
void ChainChompSprintFrameStub(void) {
}

// .text:0x001414AC size:0x580 mapped:0x80780540
void ChainChompSprintSetup(void) {
    int order[4];
    int n;
    s32 i;
    u8 strength;

    if (g_GameLogic._125 == 0) {
        ResetPlayCallQueue();
        g_GameLogic.secondaryGameMode = SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT;
        g_Minigame._17C0 = 0;
        g_Minigame._1A3A = 0;
        g_Minigame.turnOverStatus = 0;
        g_Minigame._1A37 = 0;
        for (i = 0; i < 4; i++) {
            g_Minigame.miniGameCurrentPoints[i] = 0;
            g_Minigame.miniGameLatestPoints[i] = 0;
            g_Minigame.minigamePoints_current_Latest[i][0] = 0;
            g_Minigame.minigamePoints_current_Latest[i][1] = 0;
            g_Minigame.minigameControlStruct._28[i] = -1;
            g_Minigame.minigameFielderIndex[i] = -1;
            g_Minigame._18FC[i] = -1;
            g_Minigame._1900[i] = -1;
            g_Minigame.minigameControlStruct._24[i] = 1;
        }
        g_Minigame.pointsReqToWin_challenge = 0;
        g_Minigame.minigamePlayerSelectedOrder = -1;
        g_Minigame.rosterID = -1;
        if (!g_Minigame.multiPlayerInd) {
            g_Minigame._17C4 = lbl_3_data_21874[g_Minigame.soloMinigameDifficulty] * 60;
            strength = lbl_3_data_2127C[g_Minigame.GameMode_MiniGame][g_Minigame.soloMinigameDifficulty];
            for (i = 0; i < 4; i++) {
                g_Minigame.minigameControlStruct.aIStrength[i] = strength;
            }
        } else {
            if (g_Minigame._1A3C) {
                for (i = 0; i < 4; i++) {
                    g_Minigame.minigameControlStruct.aIStrength[i] = lbl_3_data_2127C[7][0];
                }
            }
            g_Minigame._17C4 = lbl_3_data_21874[4] * 60;
        }
        RunnersResetState();
        n = 0;
        for (i = 0; i < 4; i++) {
            if (g_Minigame.minigameControlStruct.characterIndex[i] >= 0) {
                g_Minigame._18FC[n] = i;
                g_Minigame._1900[i] = n;
                g_Minigame._1AFE[n] = 0;
                g_Minigame.miniGameCurrentPoints[n] = 0;
                g_Minigame._1B15[i] = 0;
                g_Runners[n].miniGamePlayerNum = i;
                order[i] = n;
                setInMemRunnerConstants(i, n);
                g_Runners[n].runnerOnFieldOrOutOrScored = 1;
                if (g_Minigame.minigameControlStruct.cpuControlled[i] == 0) {
                    g_Runners[n].unused_batterHandednessForCCS = 0;
                } else {
                    g_Runners[n].unused_batterHandednessForCCS = 1;
                }
                g_Runners[n].leadOffStatus = 0;
                n++;
            }
        }
        if (g_Minigame.multiPlayerInd) {
            ShuffleList(order, g_Minigame.miniGameNumberOfParticipants, 0);
            for (i = 0; i < 4; i++) {
                if (g_Minigame._18FC[i] >= 0) {
                    RunnerSetBase(i, lbl_3_data_21860[4][order[i]]);
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (g_Minigame._18FC[i] >= 0) {
                    RunnerSetBase(i, lbl_3_data_21860[g_Minigame.soloMinigameDifficulty][i]);
                }
            }
        }
        minigamesSetSomePointers();
        minigamesGXStuff();
        minigamesSetSomePointers2();
        g_Minigame._1AF8 = 0;
        g_Minigame._1B19 = 0;
        g_Minigame._1AE0 = lbl_3_data_217F8[0];
        g_Minigame._1AE4 = lbl_3_data_217F8[1];
        g_Minigame._1AE8 = lbl_3_data_217F8[2];
        g_Minigame._1AEC = 0.0f;
        g_Minigame._1AF0 = 0.0f;
        g_Minigame._1AF4 = 0.0f;
        g_Minigame._1AFA = 0;
        g_Minigame._1AF8 = 0xE00;
        StaC2ChompSprintSpawn();
        g_Ball.AtBat_Contact_BallPos.x = g_Ball.AtBat_Contact_BallPos.y = g_Ball.AtBat_Contact_BallPos.z = 0.0f;
        lbl_3_bss_B791 = 0;
        lbl_3_data_265F0 = -1;
        for (i = 0; i < 100; i++) {
            g_Minigame.wallBall_coinsVisibleInd[i] = 0;
            g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
        }
        for (i = 0; i < 6; i++) {
            g_Minigame._1B1A[i] = 0;
            g_Minigame._1B08[i] = 0;
        }
        for (i = 0; i < 4; i++) {
            g_Minigame._1B26[i][0] = -1;
            g_Minigame._1B26[i][1] = -1;
        }
        g_Minigame._1B2E = 0;
        g_Minigame._18A2[0] = RandomInt_Game_Range(lbl_3_data_21904[5], lbl_3_data_21904[6]) * 60;
        g_Minigame._18A2[1] = RandomInt_Game_Range(lbl_3_data_21904[7], lbl_3_data_21904[8]) * 60;
        BallInit();
        g_Minigame._CCC = lbl_3_data_21924[0];
        g_Minigame._CCE[0] = 0;
        g_Minigame.playerIDWithPowerup[0] = -1;
        KinokoBuildTextures();
        g_GameLogic._125++;
    } else {
        SetGameStatus(GAME_STATUS_GAME_START_MOVIE);
    }
}

// .text:0x001413E4 size:0xC8 mapped:0x80780478
void ChainChompSprintIntro(void) {
    RunnersUpdateMinigame();
    switch (g_GameLogic._125) {
    case 0:
        MinigameQueueBanner(2, lbl_3_data_21278[0]);
        changeScene(1, 6);
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        g_GameLogic._125 = 1;
        break;
    case 1:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > lbl_3_data_21278[0] + lbl_3_data_21278[1]) {
            g_GameLogic._125 = 2;
        }
        break;
    case 2:
        SetGameStatus(GAME_STATUS_DEFAULT);
        break;
    }
}

// .text:0x001412BC size:0x128 mapped:0x80780350
void ChainChompSprintPlayInit(void) {
    ChainChompSprintInitAi();
    changeScene(1, 6);
    SetGameStatus(GAME_STATUS_LIVE_BALL);
}

// .text:0x001410F0 size:0x1CC mapped:0x80780184
void ChainChompSprintFinish(void) {
    u32 i;

    MinigameRankPlayers();
    SetGameStatus(GAME_STATUS_MVP_END_GAME);
    g_Minigame._1AF8 = 0;
    g_Minigame._1B19 = 0;
    g_Minigame._1AE0 = lbl_3_data_217F8[0];
    g_Minigame._1AE4 = lbl_3_data_217F8[1];
    g_Minigame._1AE8 = lbl_3_data_217F8[2];
    g_Minigame._1AEC = 0.0f;
    g_Minigame._1AF0 = 0.0f;
    g_Minigame._1AF4 = 0.0f;
    g_Minigame._1AFA = 0;
    g_Minigame._1AF8 = 0xE00;
    for (i = 0; i < 100; i++) {
        g_Minigame.wallBall_coinsVisibleInd[i] = 0;
        g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        g_Minigame._1B1A[i] = 0;
        g_Minigame._1B08[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        g_Minigame._1B26[i][0] = -1;
        g_Minigame._1B26[i][1] = -1;
    }
    g_Minigame._1B2E = 0;
    g_Minigame._CCE[0] = 0;
    ModelClearAllTevHooks();
    SetGameStatus(GAME_STATUS_MVP_END_GAME);
}

// .text:0x00140CE0 size:0x410 mapped:0x8077FD74
void ChainChompSprintUpdate(void) {
    if (MinigameCheckPause()) {
        return;
    }
    if (lbl_3_bss_B791) {
        lbl_3_bss_B791 = 0;
    }
    if (g_Minigame.turnOverStatus == 0) {
        if (++g_Minigame._17C0 >= 3600) {
            g_Minigame._1A3A = 2;
        } else if (g_Minigame._17C0 >= 1800) {
            g_Minigame._1A3A = 1;
        }
    }
    if (g_Minigame._17C4 != 0 && --g_Minigame._17C4 < 600 && g_Minigame._17C4 != 0 && g_Minigame._17C4 % 60 == 0) {
        PlayMinigameSE(lbl_3_data_81FC[40]);
    }
    ChainChompSprintAiPickTargets();
    RunnersUpdateMinigame();
    ChainChompSprintAiClearFlags();
    ChainChompSprintCountRunFrames();
    ChainChompSprintBallsUpdate();
    ChainChompSprintChompStep();
    ChainChompSprintMushroomUpdate();
    ChainChompSprintCheckTimeUp();
}

// .text:0x00140BCC size:0x114 mapped:0x8077FC60
void ChainChompSprintCheckTimeUp(void) {
    if (g_Minigame.turnOverStatus == 0) {
        if (g_Minigame._17C4 == 0) {
            MinigameQueueBanner(3, 0);
            sndFXStart(0x1BE, gSfxVolumes[7], 0x3F);
            ChainChompSprintItemFxFree();
            ChainChompSprintSaveScores();
            ModelClearAllTevHooks();
            g_Minigame._CCE[0] = 0;
            g_Minigame.turnOverStatus = 1;
        }
    } else {
        if (g_Minigame.turnOverStatus == 1) {
            g_Minigame.turnOverStatus = 2;
            g_GameLogic.CountdownUntilFade = lbl_3_data_21904[0];
        }
        if (g_Minigame._1B19 != 3) {
            g_GameLogic.CountdownUntilFade--;
        }
        if (g_GameLogic.CountdownUntilFade == 7) {
            changeScene(3, 6);
            ChainChompSprintFreeFx();
        }
        if (g_GameLogic.CountdownUntilFade <= 0) {
            ChainChompSprintEndRound();
        }
    }
}

// .text:0x001409AC size:0x220 mapped:0x8077FA40
void ChainChompSprintEndRound(void) {
    u32 i;

    MinigameRankPlayers();
    if (g_Minigame.soloMinigameDifficulty <= MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_HARD && !g_Minigame.multiPlayerInd) {
        if (g_Minigame.minigameControlStruct._1C[g_Minigame._1908] == 1 && !g_Minigame.challenge_minigame_haven_tWonYetIndicator) {
            g_Minigame._1A37 = 1;
        } else {
            g_Minigame._1A37 = 2;
        }
    }
    SetGameStatus(GAME_STATUS_MVP_END_GAME);
    g_Minigame._1AF8 = 0;
    g_Minigame._1B19 = 0;
    g_Minigame._1AE0 = lbl_3_data_217F8[0];
    g_Minigame._1AE4 = lbl_3_data_217F8[1];
    g_Minigame._1AE8 = lbl_3_data_217F8[2];
    g_Minigame._1AEC = 0.0f;
    g_Minigame._1AF0 = 0.0f;
    g_Minigame._1AF4 = 0.0f;
    g_Minigame._1AFA = 0;
    g_Minigame._1AF8 = 0xE00;
    for (i = 0; i < 100; i++) {
        g_Minigame.wallBall_coinsVisibleInd[i] = 0;
        g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        g_Minigame._1B1A[i] = 0;
        g_Minigame._1B08[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        g_Minigame._1B26[i][0] = -1;
        g_Minigame._1B26[i][1] = -1;
    }
    g_Minigame._1B2E = 0;
    g_Minigame._CCE[0] = 0;
}

// .text:0x001406F4 size:0x2B8 mapped:0x8077F788
void ChainChompSprintChompStep(void) {
    if (g_Minigame._1AFA < 0x7FFE) {
        g_Minigame._1AFA++;
    } else {
        g_Minigame._1AFA = 0x7FFF;
    }
    switch (g_Minigame._1B19) {
    case 0:
        ChainChompSprintChompPickAction();
        break;
    case 1:
        ChainChompSprintChompLand();
        break;
    case 2:
        ChainChompSprintChompPickVictims();
        break;
    case 3:
        ChainChompSprintChompAttack();
        break;
    case 4:
        ChainChompSprintChompReturn();
        break;
    }
}

// .text:0x001405D8 size:0x11C mapped:0x8077F66C
void ChainChompSprintChompPickAction(void) {
    u8 difficulty;
    s16 weight;

    if (g_Minigame._1AFA <= 1) {
        if (g_Minigame.multiPlayerInd) {
            difficulty = 4;
        } else {
            difficulty = g_Minigame.soloMinigameDifficulty;
        }
        weight = RandomInt_Game_Range(0, 1000);
        g_Minigame._1B06 = 0;
        do {
            weight -= lbl_3_data_21804[difficulty][g_Minigame._1B06++];
        } while (weight > 0 && lbl_3_data_21804[difficulty][g_Minigame._1B06] >= 0);
        g_Minigame._1B06 *= 120;
        g_Minigame._1B06 -= 48;
        ChainChompSprintPulseFxCreate(g_Minigame._1B06);
    } else {
        g_Minigame._1AF8 = 0xE00;
        if (g_Minigame._1AFA >= g_Minigame._1B06) {
            g_Minigame._1B19 = 1;
            g_Minigame._1AFA = 0;
            g_Minigame._1AF0 = lbl_3_data_218BC[3];
            ChainChompSprintChompFxCreate();
            PlayMinigameSE(0x2E0);
        }
    }
}

// .text:0x00140484 size:0x154 mapped:0x8077F518
void ChainChompSprintChompLand(void) {
    int i;

    if (g_Minigame.turnOverStatus == 0) {
        g_Minigame._1AE4 += g_Minigame._1AF0;
        if (g_Minigame._1AE4 <= 0.0f && g_Minigame._1AF0 < -lbl_3_data_218BC[6]) {
            g_Minigame._1AF0 = 0.0f;
            g_Minigame._1AE4 = 0.0f;
            EffectSpawnPuff((Vec*)&g_Minigame._1AE0);
            PlayMinigameSE(0x2DF);
            ChainChompSprintCameraShakeStart(0);
            for (i = 0; i < 4; i++) {
                RumblePlayer(i, 1);
            }
        } else if (g_Minigame._1AE4 > 0.0f) {
            g_Minigame._1AF0 -= lbl_3_data_218BC[6];
        }
        if (g_Minigame._1AFA >= lbl_3_data_21904[9]) {
            g_Minigame._1B19 = 2;
            g_Minigame._1AFA = 0;
            g_Minigame._1AF0 = lbl_3_data_218BC[4];
        }
    }
}

// .text:0x00140284 size:0x200 mapped:0x8077F318
void ChainChompSprintChompPickVictims(void) {
    s32 i;
    int best;
    int winner;
    int threshold;

    g_Minigame._1E00 = 1;
    for (i = 0; i < 4; i++) {
        g_Minigame._1B2F[i] = 0xFF;
    }
    g_Minigame._1B33 = 0;
    best = 0;
    winner = -1;
    if (g_Minigame.multiPlayerInd) {
        threshold = lbl_3_data_218AC[4][g_Minigame._1A3A];
    } else {
        threshold = lbl_3_data_218AC[g_Minigame.soloMinigameDifficulty][g_Minigame._1A3A];
    }
    for (i = 0; i < 4; i++) {
        if (g_Minigame._1900[i] >= 0 && g_Minigame._1AFE[i] > best) {
            best = g_Minigame._1AFE[i];
            winner = i;
        }
    }
    if (winner >= 0 && best * 100 / 60 <= threshold) {
        winner = -1;
    }
    if (winner < 0) {
        g_Minigame._1B19 = 0;
        g_Minigame._1AFA = 0;
        return;
    }
    g_Minigame._1B2F[winner] = 1;
    g_Minigame._1B33 = 1;
    for (i = winner + 1; i < 4; i++) {
        if (g_Minigame._1900[i] >= 0 && g_Minigame._1AFE[winner] == g_Minigame._1AFE[i]) {
            g_Minigame._1B2F[i] = 1;
            g_Minigame._1B33++;
        }
    }
    g_Minigame._1AFC = 0;
    g_Minigame._1B19 = 3;
    g_Minigame._1AFA = 0;
}

// .text:0x0013FC24 size:0x660 mapped:0x8077ECB8
void ChainChompSprintChompAttack(void) {
    InMemRunnerType* runner;
    int i;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 vy;

    if (g_Minigame._1AFC < 1) {
        for (i = 0; i < 4; i++) {
            if (g_Minigame._1B2F[i] == 1) {
                runner = &g_Runners[g_Minigame._1900[i]];
                dx = runner->position.x - runner->positionStored.x;
                dz = runner->position.z - runner->positionStored.z;
                if (fabsf(dx) > 0.01 || fabsf(dz) > 0.01) {
                    return;
                }
            }
        }
    }
    if (++g_Minigame._1AFC <= 1) {
        for (i = 0; i < 4; i++) {
            if (g_Minigame._1B2F[i] == 1) {
                g_Minigame._1B14 = i;
                g_Minigame._1B2F[i] = 0;
                break;
            }
        }
        runner = &g_Runners[g_Minigame._1900[i]];
        dx = runner->position.x - g_Minigame._1AE0;
        dz = runner->position.z - g_Minigame._1AE8;
        dist = dolsqrtf2(dx * dx + dz * dz);
        g_Minigame._1AF8 = Atan2Angle(dx, dz);
        if (dist < lbl_3_data_218BC[0]) {
            g_Minigame._1AEC = dx;
            g_Minigame._1AF4 = dz;
            goto hit;
        }
        dist = lbl_3_data_218BC[1] / dist;
        g_Minigame._1AEC = dx * dist;
        g_Minigame._1AF4 = dz * dist;
    }
    runner = &g_Runners[g_Minigame._1900[g_Minigame._1B14]];
    g_Minigame._1AE0 += g_Minigame._1AEC;
    g_Minigame._1AE4 += g_Minigame._1AF0;
    g_Minigame._1AE8 += g_Minigame._1AF4;
    if (g_Minigame._1AE4 <= 0.0f) {
        g_Minigame._1AE4 = 0.0f;
        g_Minigame._1AF0 = lbl_3_data_218BC[4];
        EffectSpawnPuff((Vec*)&g_Minigame._1AE0);
        PlayMinigameSE(0x2DF);
    } else {
        vy = g_Minigame._1AF0;
        g_Minigame._1AF0 -= lbl_3_data_218BC[6];
        if (vy > 0.0f && g_Minigame._1AF0 <= 0.0f) {
            PlayMinigameSE(0x2DE);
        }
    }
    dz = runner->position.z - g_Minigame._1AE8;
    dx = runner->position.x - g_Minigame._1AE0;
    if (dolsqrtf2(dx * dx + dz * dz) < lbl_3_data_218BC[0]) {
    hit:
        ChainChompSprintCameraShakeStart(1);
        g_Minigame._1B15[g_Minigame._1B14] = 1;
        MinigameRunnerStartKnockback(g_Minigame._1900[g_Minigame._1B14]);
        ChainChompSprintScatterItems(g_Minigame._1B14);
        if (g_Minigame.playerIDWithPowerup[0] == g_Minigame._1B14) {
            ModelSlotClearTevHook(g_Minigame.playerIDWithPowerup[0]);
            g_Minigame.playerIDWithPowerup[0] = -1;
        }
        g_Minigame.miniGameCurrentPoints[g_Minigame._1B14] /= 2;
        g_Minigame._1DFC[g_Minigame._1B14] = 1;
        RumblePlayer(g_Minigame._1B14, 2);
        if (--g_Minigame._1B33 == 0) {
            g_Minigame._1B19 = 4;
            g_Minigame._1AFA = 0;
            g_Minigame._1B14 = -1;
            g_Minigame._1AF0 = lbl_3_data_218BC[5];
        } else {
            g_Minigame._1AFC = 0;
        }
    }
}

// .text:0x0013F8C4 size:0x360 mapped:0x8077E958
void ChainChompSprintChompReturn(void) {
    f32 dx;
    f32 dz;
    f32 dist;

    if (g_Minigame._1AFA <= 1) {
        dz = lbl_3_data_217F8[2] - g_Minigame._1AE8;
        dx = lbl_3_data_217F8[0] - g_Minigame._1AE0;
        dist = dolsqrtf2(dx * dx + dz * dz);
        dist = lbl_3_data_218BC[2] / dist;
        g_Minigame._1AEC = dx * dist;
        g_Minigame._1AF4 = dz * dist;
        g_Minigame._1AF8 = Atan2Angle(dx, dz);
    }
    dz = lbl_3_data_217F8[2] - g_Minigame._1AE8;
    dx = lbl_3_data_217F8[0] - g_Minigame._1AE0;
    if (dolsqrtf2(dx * dx + dz * dz) <= lbl_3_data_218BC[2]) {
        g_Minigame._1AE0 = lbl_3_data_217F8[0];
        g_Minigame._1AE4 = lbl_3_data_217F8[1];
        g_Minigame._1AE8 = lbl_3_data_217F8[2];
        g_Minigame._1B19 = 0;
        g_Minigame._1AFA = 0;
    } else {
        g_Minigame._1AE0 += g_Minigame._1AEC;
        g_Minigame._1AE4 += g_Minigame._1AF0;
        g_Minigame._1AE8 += g_Minigame._1AF4;
        if (g_Minigame._1AE4 <= 0.0f) {
            g_Minigame._1AE4 = 0.0f;
            g_Minigame._1AF0 = lbl_3_data_218BC[5];
            EffectSpawnPuff((Vec*)&g_Minigame._1AE0);
            PlayMinigameSE(0x2DF);
        } else {
            g_Minigame._1AF0 -= lbl_3_data_218BC[6];
        }
    }
}

// .text:0x0013F7E4 size:0xE0 mapped:0x8077E878
void ChainChompSprintCountRunFrames(void) {
    s32 i;

    if (g_Minigame._1B19 != 1) {
        return;
    }
    if (g_Minigame._1AFA <= 0) {
        g_Minigame._1AFE[0] = 0;
        g_Minigame._1AFE[1] = 0;
        g_Minigame._1AFE[2] = 0;
        g_Minigame._1AFE[3] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (g_Minigame._1900[i] >= 0 && (g_Runners[g_Minigame._1900[i]].runningDirectionCode == 1 ||
                                          g_Runners[g_Minigame._1900[i]].runningDirectionCode == 3)) {
            g_Minigame._1AFE[i]++;
        }
    }
}

// .text:0x0013F6C8 size:0x11C mapped:0x8077E75C
void ChainChompSprintBallsUpdate(void) {
    if (g_Minigame.turnOverStatus == 0) {
        ChainChompSprintItemsTick();
        ChainChompSprintCollectItems();
        ChainChompSprintScatteredItemsUpdate();
    }
}

// .text:0x0013F484 size:0x244 mapped:0x8077E518
void ChainChompSprintItemsTick(void) {
    s32 i;
    s32 j;
    int id;
    int count;

    for (i = 0; i < 6; i++) {
        if (g_Minigame._1B1A[i] == 1) {
            g_Minigame._1B08[i]--;
            if (g_Minigame._1B08[i] <= 0) {
                g_Minigame._1B1A[i] = 0;
            }
        } else if (g_Minigame._1B1A[i] == 0) {
            ChainChompSprintSpawnItems(i);
        } else {
            id = i + 101;
            count = 0;
            for (j = 0; j < 15; j++) {
                if (g_Minigame.wallBall_coinsVisibleInd[j] == id) {
                    count++;
                }
            }
            if (count >= lbl_3_data_21884[g_Minigame._1B1A[i] - 2][0]) {
                for (j = 0; j < 15; j++) {
                    if (g_Minigame.wallBall_coinsVisibleInd[j] == id) {
                        g_Minigame.wallBall_coinsVisibleInd[j] = 0;
                    }
                }
                g_Minigame._1B1A[i] = 1;
                for (j = 0; j < 4; j++) {
                    if (g_Minigame._1B26[j][0] == i) {
                        g_Minigame._1B26[j][0] = -1;
                        break;
                    }
                    if (g_Minigame._1B26[j][1] == i) {
                        g_Minigame._1B26[j][1] = -1;
                        break;
                    }
                }
                g_Minigame._1B08[i] = RandomInt_Game_Range(lbl_3_data_21904[3], lbl_3_data_21904[4]);
            }
        }
    }
}

// .text:0x0013EC44 size:0x840 mapped:0x8077DCD8
void ChainChompSprintSpawnItems(int slot) {
    int occupied[4];
    int free[4];
    int chomped[4];
    int i;
    int j;
    int numFree;
    int count;
    int pick;
    int base;
    int coin;
    s8 chomp;

    for (i = 0; i < 6; i++) {
        if (g_Minigame._1B1A[i] == 3) {
            break;
        }
    }
    if (g_Minigame._1B2E < 2 && g_Minigame._17C0 > g_Minigame._18A2[g_Minigame._1B2E]) {
        g_Minigame._1B1A[slot] = 4;
        count = lbl_3_data_21884[2][0];
        g_Minigame._1B2E++;
    } else if (i < 6) {
        count = lbl_3_data_21884[0][0];
        g_Minigame._1B1A[slot] = 2;
    } else {
        if (g_Minigame._17C0 < 1800) {
            j = 0;
        } else if (g_Minigame._17C0 < 3600) {
            j = 1;
        } else {
            j = 2;
        }
        j = RandomIndexFromWeights(lbl_3_data_2187C[j], 2);
        count = lbl_3_data_21884[j][0];
        g_Minigame._1B1A[slot] = j + 2;
    }

    for (;;) {
        numFree = 0;
        if (g_Minigame._1B1A[slot] == 4) {
            for (j = 0; j < 4; j++) {
                occupied[j] = 0;
                chomped[j] = 0;
            }
            for (j = 0; j < 4; j++) {
                if (g_Minigame._18FC[j] >= 0) {
                    if (g_Runners[j].runningDirectionCode == 1) {
                        occupied[g_Runners[j].nextBase & 3]++;
                    } else if (g_Runners[j].runningDirectionCode == 3) {
                        occupied[g_Runners[j].currentBase]++;
                    } else if (g_Runners[j].percentTowardsNextBase < 0.5f) {
                        occupied[g_Runners[j].currentBase]++;
                    } else {
                        occupied[g_Runners[j].currentBase]++;
                    }
                }
            }
            if (g_Minigame._CCE[0]) {
                chomp = g_Minigame._CC8;
                occupied[chomp]++;
                chomped[chomp]++;
            }
            for (j = 0, i = 0; j < 4; j++) {
                if (occupied[j] == 0) {
                    free[i] = j;
                    i++;
                }
            }
            if (i != 0) {
                base = free[RandomInt_FrameSeeded(i)] * 10;
                break;
            }
            for (j = 0, i = 0; j < 4; j++) {
                if (chomped[j] == 0) {
                    free[i] = j;
                    i++;
                }
            }
            base = free[RandomInt_FrameSeeded(i)] * 10;
            break;
        }
        for (j = 0; j < 4; j++) {
            occupied[j] = 0;
            free[j] = -1;
            if (g_Minigame._1B26[j][1] >= 0) {
                occupied[j] = 2;
            } else if (g_Minigame._1B26[j][0] >= 0) {
                if (g_Minigame._1B1A[g_Minigame._1B26[j][0]] == 3) {
                    occupied[j] = 5;
                } else {
                    occupied[j] = 1;
                    if (g_Minigame._1B1A[slot] != 3) {
                        free[numFree] = j;
                        numFree++;
                    }
                }
            } else {
                free[numFree] = j;
                numFree++;
            }
        }
        if (g_Minigame._1B1A[slot] == 3) {
            if (numFree == 0) {
                count = lbl_3_data_21884[0][0];
                g_Minigame._1B1A[slot] = 2;
                continue;
            }
            pick = free[RandomInt_FrameSeeded(numFree)];
            base = RandomInt_FrameSeeded(6);
            base += pick * 10;
            base += 2;
            break;
        }
        pick = free[RandomInt_FrameSeeded(numFree)];
        if (occupied[pick] == 0) {
            base = RandomInt_FrameSeeded(8);
            base += pick * 10;
            base += 1;
            break;
        }
        base = pick * 10;
        pick = g_Minigame._1B20[g_Minigame._1B26[pick][0]] % 10;
        i = RandomInt_FrameSeeded(8) + 1;
        for (j = 0; j < 10; j++) {
            if (pick != j) {
                if (i == 0) {
                    base += j;
                    break;
                }
                i--;
            }
        }
        break;
    }

    if (g_Minigame._1B26[base / 10][0] < 0) {
        g_Minigame._1B26[base / 10][0] = slot;
    } else {
        g_Minigame._1B26[base / 10][1] = slot;
    }
    g_Minigame._1B20[slot] = base;
    base *= 10;
    for (i = 0, coin = 0; i < count; i++) {
        for (; coin < 15; coin++) {
            if (g_Minigame.wallBall_coinsVisibleInd[coin] == 0) {
                g_Minigame.wallBall_coinsVisibleInd[coin] = slot + 1;
                g_Minigame._1630[coin] = base / DISTANCE_SCALE;
                g_Minigame.wallBall_coinsVisibleFrameCounter[coin] = 0;
                RunnerGetPathPoint(&g_Minigame.wallBall_coinCoordinates[coin], g_Minigame._1630[coin], base % 100 / DISTANCE_SCALE);
                ChainChompSprintSpawnItemFx(coin, g_Minigame._1B1A[slot], (Vec*)&g_Minigame.wallBall_coinCoordinates[coin]);
                break;
            }
        }
        base += 5;
    }
    if (g_Minigame._1B1A[slot] == 4) {
        PlayMinigameSE_30B();
    }
}

// .text:0x0013EA30 size:0x214 mapped:0x8077DAC4
void ChainChompSprintCollectItems(void) {
    int candidates[4];
    int i;
    int kind;
    int j;
    int n;
    int player;
    f32 dist;

    for (i = 0; i < 15; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] >= 1 && g_Minigame.wallBall_coinsVisibleInd[i] <= 6) {
            kind = g_Minigame._1B1A[g_Minigame.wallBall_coinsVisibleInd[i] - 1] - 2;
            n = 0;
            for (j = 0; j < 4; j++) {
                candidates[j] = 0;
                if (g_Minigame._18FC[j] >= 0) {
                    dist = g_Minigame._1630[i] - g_Runners[j].fractionalBasesRan;
                    if (dist < 0.0f) {
                        dist += 4.0f;
                    }
                    if (dist > 2.0f) {
                        dist = 4.0f - dist;
                    }
                    if (dist <= lbl_3_data_218BC[kind + 8]) {
                        candidates[n] = j;
                        n++;
                    }
                }
            }
            if (n != 0) {
                player = candidates[RandomInt_Game(n)];
                g_Minigame.miniGameCurrentPoints[g_Minigame._18FC[player]] += lbl_3_data_21884[kind][1];
                g_Minigame.wallBall_coinsVisibleInd[i] += 100;
                ChainChompSprintCollectFx(i, player);
                if (kind == 2) {
                    PlayMinigameSE(0x2EA);
                    PlayCharVoice(g_Runners[player].charID, 0);
                } else {
                    PlayMinigameSE(0x2DD);
                }
                if (!g_d_GameSettings.exhibitionMatchInd && player == lbl_3_common_bss_37400._40) {
                    StarMissionCheckEvent(3, kind, 0);
                }
            }
        }
    }
}

// .text:0x0013E7D4 size:0x25C mapped:0x8077D868
void ChainChompSprintScatterItems(int player) {
    Vec dir;
    InMemRunnerType* runner = &g_Runners[g_Minigame._1900[player]];
    int count = g_Minigame.miniGameCurrentPoints[player] / 2;
    u32 i;
    f32 angle;
    f32 speed;
    f32 height;

    if (count == 0) {
        return;
    }
    if (count > 5) {
        count = 5;
    }
    for (i = 15; i < 35; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] != 1) {
            g_Minigame.wallBall_coinsVisibleInd[i] = 1;
            g_Minigame.wallBall_coinCoordinates[i].x = runner->position.x;
            g_Minigame.wallBall_coinCoordinates[i].y = runner->position.y;
            g_Minigame.wallBall_coinCoordinates[i].z = runner->position.z;
            memcpy(&dir, &runner->velocity, sizeof(Vec));
            dir.y = 0.0f;
            if (!PSVECMag(&dir)) {
                dir.z = 1.0f;
            }
            PSVECNormalize(&dir, &dir);
            angle = 45.0 * (2.0 * (rand() / 32767.0f - 0.5));
            angle = 0.017453292f * angle;
            dir.x = dir.x * cosf_kludge(angle) + -dir.z * sinf_kludge(angle);
            dir.z = dir.x * sinf_kludge(angle) + dir.z * cosf_kludge(angle);
            speed = RandomF32_Game_Range(lbl_3_data_2188C[2], lbl_3_data_2188C[3]);
            height = RandomF32_Game_Range(lbl_3_data_2188C[0], lbl_3_data_2188C[1]);
            g_Minigame.wallBall_coinVelocity[i].x = speed * dir.x;
            g_Minigame.wallBall_coinVelocity[i].y = height;
            g_Minigame.wallBall_coinVelocity[i].z = speed * dir.z;
            g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
            if (--count == 0) {
                return;
            }
        }
    }
}

// .text:0x0013E6D4 size:0x100 mapped:0x8077D768
void ChainChompSprintScatteredItemsUpdate(void) {
    u32 i;

    for (i = 15; i < 35; i++) {
        // The original tests the array address, so even hidden coins advance.
        if (&g_Minigame.wallBall_coinsVisibleInd[0] != NULL) {
            PSVECAdd((Vec*)&g_Minigame.wallBall_coinCoordinates[i], (Vec*)&g_Minigame.wallBall_coinVelocity[i], (Vec*)&g_Minigame.wallBall_coinCoordinates[i]);
            g_Minigame.wallBall_coinVelocity[i].y += lbl_3_data_2188C[4];
            if (g_Minigame.wallBall_coinCoordinates[i].y < 0.01) {
                g_Minigame.wallBall_coinCoordinates[i].y = 0.01f;
                g_Minigame.wallBall_coinVelocity[i].x *= lbl_3_data_2188C[5];
                g_Minigame.wallBall_coinVelocity[i].z *= lbl_3_data_2188C[5];
                g_Minigame.wallBall_coinVelocity[i].y *= -lbl_3_data_2188C[6];
            }
            if (++g_Minigame.wallBall_coinsVisibleFrameCounter[i] >= lbl_3_data_218A8) {
                g_Minigame.wallBall_coinsVisibleInd[i] = 0;
            }
        }
    }
}

// .text:0x0013E670 size:0x64 mapped:0x8077D704
void ChainChompSprintMushroomUpdate(void) {
    if (g_Minigame.turnOverStatus) {
        g_Minigame.playerIDWithPowerup[0] = -1;
        g_Minigame._CCE[0] = 0;
    } else if (g_Minigame._CCE[0]) {
        ChainChompSprintCollectMushroom((ChainChompSprintMushroom*)&g_Minigame._CB0);
    } else {
        ChainChompSprintTrySpawnMushroom((ChainChompSprintMushroom*)&g_Minigame._CB0);
    }
}

// .text:0x0013E3A4 size:0x2CC mapped:0x8077D438
void ChainChompSprintTrySpawnMushroom(ChainChompSprintMushroom* chomp) {
    int targets[2];
    int* target;
    int last;
    int i;
    int base;
    int next;
    f32 pos;
    InMemRunnerType* runner;

    if (g_Minigame.playerIDWithPowerup[0] != -1) {
        if (g_Minigame._1B19 != 2 && g_Minigame._1B19 != 3) {
            g_Minigame._1D58--;
        }
        if (g_Minigame._1D58 <= 0) {
            ModelSlotClearTevHook(g_Minigame.playerIDWithPowerup[0]);
            g_Minigame.playerIDWithPowerup[0] = -1;
        }
    } else {
        chomp->_1C--;
        if (chomp->_1C <= 0) {
            chomp->_1E = 1;
            last = 0;
            for (i = 1; i < 4; i++) {
                if (g_Minigame.miniGameCurrentPoints[last] > g_Minigame.miniGameCurrentPoints[i]) {
                    last = i;
                }
            }
            runner = &g_Runners[last];
            pos = runner->fractionalBasesRan;
            base = (int)pos * 10;
            next = base + 10;
            if (next >= 40) {
                next = 0;
            }
            if ((int)(DISTANCE_SCALE * pos) % 100 < 0.5f) {
                targets[0] = base;
                targets[1] = next;
            } else {
                targets[0] = next;
                targets[1] = base;
            }
            target = &targets[0];
            for (i = 0; i < 15; i++) {
                if (g_Minigame._1B20[i] == targets[0]) {
                    target = &targets[1];
                    break;
                }
            }
            chomp->_18 = *target / 10.0f;
            RunnerGetPathPoint(&chomp->_00, chomp->_18, 0.0f);
            memset(&chomp->_0C, 0, sizeof(Vec));
            chomp->_1C = lbl_3_data_21924[1];
        }
    }
}

// .text:0x0013E21C size:0x188 mapped:0x8077D2B0
void ChainChompSprintCollectMushroom(ChainChompSprintMushroom* chomp) {
    int candidates[4];
    int n;
    int i;
    int player;
    f32 dist;

    n = 0;
    for (i = 0; i < 4; i++) {
        candidates[i] = 0;
        if (g_Minigame._18FC[i] >= 0) {
            dist = chomp->_18 - g_Runners[i].fractionalBasesRan;
            if (dist < 0.0f) {
                dist += 4.0f;
            }
            if (dist > 2.0f) {
                dist = 4.0f - dist;
            }
            if (dist <= lbl_3_data_218BC[11]) {
                candidates[n] = i;
                n++;
            }
        }
    }
    if (n != 0) {
        player = candidates[RandomInt_Game(n)];
        g_Minigame.playerIDWithPowerup[0] = player;
        g_Minigame._1D58 = lbl_3_data_21924[2];
        chomp->_1E = 0;
        chomp->_1C = lbl_3_data_21924[0];
        PlayMinigameSE(0x2F6);
        KinokoRibbonsStart(player);
    } else {
        if (g_Minigame._1B19 != 2 && g_Minigame._1B19 != 3) {
            chomp->_1C--;
        }
        if (chomp->_1C <= 0) {
            chomp->_1E = 0;
            chomp->_1C = lbl_3_data_21924[0];
        }
    }
}

// .text:0x0013E174 size:0xA8 mapped:0x8077D208
void ChainChompSprintCameraShakeStart(u8 strength) {
    switch (strength) {
    case 0:
        lbl_3_bss_B798 = lbl_3_data_218BC[12];
        lbl_3_bss_B794 = lbl_3_data_218BC[14];
        break;
    case 1:
        lbl_3_bss_B798 = lbl_3_data_218BC[13];
        lbl_3_bss_B794 = lbl_3_data_218BC[15];
        break;
    default:
        return;
    }
    SetCameraSetupHook(CameraShakeTask);
}

// .text:0x0013DFBC size:0x1B8 mapped:0x8077D050
void CameraShakeTask(CameraView* camera) {
    Mtx inv;
    Vec offset;
    int range = 1000.0f * lbl_3_bss_B794;

    offset.x = (rand() % range - range / 2) / 1000.0;
    offset.y = (rand() % range - range / 2) / 1000.0;
    offset.z = 0.0f;
    PSMTXInverse(camera->view, inv);
    PSMTXMultVecSR(inv, &offset, &offset);
    VEC_ADD(&camera->eye, &camera->eye, &offset);
    VEC_ADD(&camera->target, &camera->target, &offset);
    if (--lbl_3_bss_B798 <= 0) {
        lbl_3_bss_B798 = 0;
        lbl_3_bss_B794 = 0.0f;
        ClearCameraSetupHook();
    }
}

// .text:0x0013DEA4 size:0x118 mapped:0x8077CF38
void ChainChompSprintInitAi(void) {
    ChainChompSprintCpu* cpus = (ChainChompSprintCpu*)&g_Minigame._1DCC;
    ChainChompSprintCpu* cpu;
    s8 i;
    u8 strength;

    memset(g_Minigame._1D7C, 0, 0x78);
    i = 0;
    do {
        cpu = &cpus[i];
        strength = g_Minigame.minigameControlStruct.aIStrength[i];
        cpu->_0 = RandomInt_Game_Range(lbl_3_data_2194C[strength][0], lbl_3_data_2194C[strength][1]);
        if (RandomInt_Game(100) < lbl_3_data_2197C[strength]) {
            if (lbl_3_data_21980[strength] < 8) {
                cpu->_6 = RandomInt_Game_Range(lbl_3_data_21980[strength], 8);
            } else {
                cpu->_6 = 8;
            }
        } else {
            cpu->_6 = 0x7F;
        }
        cpu->_5 = 2;
        cpu->_7 = RandomInt_Game_Range(lbl_3_data_21944[strength][0], lbl_3_data_21944[strength][1]);
    } while (++i < 4);
}

// .text:0x0013DDE0 size:0xC4 mapped:0x8077CE74
f32 ChainChompSprintPathGap(u8 dir, f32 from, f32 to) {
    if (from < 0.0f) {
        from += 4.0f;
    } else if (from >= 4.0f) {
        from -= 4.0f;
    }
    if (to < 0.0f) {
        to += 4.0f;
    } else if (to >= 4.0f) {
        to -= 4.0f;
    }
    if (dir == 1) {
        if (from > to) {
            return 4.0f + to - from;
        }
        return to - from;
    }
    if (from < to) {
        return 4.0f + from - to;
    }
    return from - to;
}

// .text:0x0013DC48 size:0x198 mapped:0x8077CCDC
void ChainChompSprintRunnerGaps(s8 runner, f32 target, f32* forward, f32* backward) {
    *forward = ChainChompSprintPathGap(1, g_Runners[runner].fractionalBasesRan, target);
    if (g_Runners[runner].runningDirectionCode == 3) {
        *forward += 0.15f;
    }
    *backward = ChainChompSprintPathGap(3, g_Runners[runner].fractionalBasesRan, target);
    if (g_Runners[runner].runningDirectionCode == 1) {
        *backward += 0.15f;
    }
}

// .text:0x0013DA50 size:0x1F8 mapped:0x8077CAE4
f32 ChainChompSprintShortestGap(s8 runner, f32 target, u8* dir) {
    f32 forward;
    f32 backward;

    forward = ChainChompSprintPathGap(1, g_Runners[runner].fractionalBasesRan, target);
    if (g_Runners[runner].runningDirectionCode == 3) {
        forward += 0.15f;
    }
    backward = ChainChompSprintPathGap(3, g_Runners[runner].fractionalBasesRan, target);
    if (g_Runners[runner].runningDirectionCode == 1) {
        backward += 0.15f;
    }
    if (forward < backward) {
        *dir = 1;
        return forward;
    }
    if (forward > backward) {
        *dir = 3;
        return backward;
    }
    *dir = RandomInt_Game(2) ? 1 : 3;
    return forward;
}

// Both callbacks load the scale, then the right and left distances, in that order.
static inline int compareDistance(const void* a, const void* b) {
    f32 scale = *(const volatile f32*)&lbl_3_rodata_3728;
    f32 right = *(const volatile f32*)b;

#ifdef __MWERKS__
    return scale * *(const f32*)a - scale * right;
#else
    // The Gekko rounds the right product first, then uses fmsubs. Keep the
    // left product exact until the subtraction on wasm32, which lacks fmsubs.
    return (f32)((f64)scale * *(const f32*)a - (f32)(scale * right));
#endif
}

// .text:0x0013DA20 size:0x30 mapped:0x8077CAB4
#pragma scheduling off
int AngleMarginCompare(const void* a, const void* b) {
    return compareDistance(a, b);
}
#pragma scheduling reset

// .text:0x0013D618 size:0x408 mapped:0x8077C6AC
f32 ShortestAngleMargin(s8 runner, f32 target, u8* dir) {
    f32 dists[4];
    f32 forward;
    f32 backward;
    f32 dist;
    s8 n;
    s8 i;

    dist = ChainChompSprintShortestGap(runner, target, dir);
    n = 0;
    i = 0;
    do {
        if (g_Minigame.minigameControlStruct.characterIndex[i] >= 0 && g_Minigame.minigameControlStruct.characterIndex[i] < 4 &&
            g_Minigame._1B15[i] == 0) {
            ChainChompSprintRunnerGaps(i, target, &forward, &backward);
            dists[n++] = forward < backward ? forward : backward;
        }
    } while (++i < 4);
    InsertionSort(AngleMarginCompare, dists, dists, sizeof(f32), n);
    return dist - dists[0];
}

// .text:0x0013D5E8 size:0x30 mapped:0x8077C67C
#pragma scheduling off
int ChainChompSprintCompareMargins(const void* a, const void* b) {
    return compareDistance(a, b);
}
#pragma scheduling reset

// .text:0x0013D578 size:0x70 mapped:0x8077C60C
bool ChainChompSprintPlayerIsBehind(s8 player) {
    s8 i = 0;

    do {
        if (g_Minigame.minigameControlStruct.characterIndex[i] >= 0 && g_Minigame.minigameControlStruct.characterIndex[i] < 4 &&
            g_Minigame.miniGameCurrentPoints[i] > g_Minigame.miniGameCurrentPoints[player]) {
            return TRUE;
        }
    } while (++i < 4);
    return FALSE;
}

// .text:0x0013C7BC size:0xDBC mapped:0x8077B850
void ChainChompSprintAiPickTargets(void) {
    s8 chomp = -1;
    s8 star = -1;
    s8 n = 0;
    ChainChompSprintCpu* cpus = (ChainChompSprintCpu*)&g_Minigame._1DCC;
    ChainChompSprintCpu* cpu;
    ChainChompSprintAiTarget entries[15];
    s8 targets[16];
    u8 dir;
    f32 forward;
    f32 backward;
    f32 pos;
    s8 i;
    s8 j;
    s8 k;
    s8 idx;
    s8 port;
    u8 strength;
    int lo;
    int hi;

    i = 0;
    do {
        g_Minigame.runningCpuInput[i] = 0;
    } while (++i < 4);
    i = 0;
    do {
        j = 0;
        do {
            idx = g_Minigame._1B26[i][j];
            if (idx >= 0) {
                switch (g_Minigame._1B1A[idx]) {
                case 4:
                    chomp = g_Minigame._1B20[idx];
                    break;
                case 3:
                    star = g_Minigame._1B20[idx] + 1;
                    k = 0;
                    do {
                        if (g_Minigame.wallBall_coinsVisibleInd[k] - 1 == idx) {
                            if ((int)(DISTANCE_SCALE * (g_Minigame._1630[k] + 0.001f)) == star * 10) {
                                break;
                            }
                            targets[n++] = 10.0f * (g_Minigame._1630[k] + 0.001f);
                        }
                    } while (++k < 15);
                    if (k >= 15) {
                        star = -1;
                    }
                    break;
                case 2:
                    targets[n++] = g_Minigame._1B20[idx];
                    break;
                }
            }
        } while (++j < 2);
    } while (++i < 4);

    i = 0;
    do {
        port = g_Minigame.minigameControlStruct.characterIndex[i];
        cpu = &cpus[i];
        if (port >= 0 && port < 4 && g_Minigame.minigameControlStruct.cpuControlled[i]) {
            g_Minigame.runningCpuInput[port] = 1;
            memset(&g_Minigame._1D7C[port], 0, sizeof(InputStruct));
            strength = g_Minigame.minigameControlStruct.aIStrength[i];
            if (cpu->_2 < 10 || cpu->_2 > 13) {
                if (g_Minigame._1B19 == 1 || g_Minigame._1B06 - g_Minigame._1AFA <= cpu->_0) {
                    cpu->_2 = 10;
                }
            }
            switch (cpu->_2) {
            case 0:
                if (g_Minigame._1AFA / 120 == cpu->_6 - 1 && g_Minigame._1AFA % 120 >= 48) {
                    cpu->_2 = 7;
                    break;
                }
                if (cpu->_4-- <= 0) {
                    g_Minigame._1D7C[port].buttonInput = g_Minigame._1D7C[port].newButtonInput |= INPUT_BUTTON_B;
                    cpu->_4 = RandomInt_Game_Range(lbl_3_data_2192C[strength][0], lbl_3_data_2192C[strength][1]);
                }
                if (cpu->_7-- > 0) {
                    break;
                }
                cpu->_7 = RandomInt_Game_Range(lbl_3_data_21944[strength][0], lbl_3_data_21944[strength][1]);
                cpu->_5 = 0;
                if (chomp >= 0) {
                    ChainChompSprintRunnerGaps(i, chomp / 10.0f, &forward, &backward);
                    if (forward < backward) {
                        cpu->_2 = 1;
                    } else if (forward > backward) {
                        cpu->_2 = 4;
                    } else if (g_Runners[i].runningDirectionCode == 2 || g_Runners[i].nextDirectionBeingProcessed == 2) {
                        cpu->_2 = RandomInt_Game(2) ? 1 : 4;
                    }
                    cpu->_5 = 4;
                } else if (star >= 0) {
                    if (ShortestAngleMargin(i, star / 10.0f, &dir) <= lbl_3_data_21934[strength]) {
                        if (dir == 1) {
                            cpu->_2 = 1;
                        } else {
                            cpu->_2 = 4;
                        }
                        cpu->_5 = 3;
                    }
                }
                if (cpu->_5 == 0 && n != 0) {
                    k = 0;
                    do {
                        entries[k].target = targets[k];
                        entries[k].dist = ChainChompSprintShortestGap(i, entries[k].target / 10.0f, &entries[k].dir);
                    } while (++k < n);
                    InsertionSort(ChainChompSprintCompareMargins, entries, entries, sizeof(ChainChompSprintAiTarget), n);
                    k = 0;
                    do {
                        if (ShortestAngleMargin(i, entries[k].target / 10.0f, &dir) <= lbl_3_data_21934[strength]) {
                            if (dir == 1) {
                                cpu->_2 = 1;
                            } else {
                                cpu->_2 = 4;
                            }
                            cpu->_5 = 2;
                            break;
                        }
                    } while (++k < n);
                }
                if (cpu->_5 == 0 && (g_Runners[i].runningDirectionCode == 2 || g_Runners[i].nextDirectionBeingProcessed == 2)) {
                    cpu->_2 = RandomInt_Game(2) ? 1 : 4;
                }
                break;
            case 1:
                if (g_Runners[i].runningDirectionCode == 1 || g_Runners[i].nextDirectionBeingProcessed == 1) {
                    cpu->_2 = 0;
                } else {
                    g_Minigame._1D7C[port].buttonInput = g_Minigame._1D7C[port].newButtonInput |= INPUT_BUTTON_Y;
                    cpu->_2 = 2;
                }
                break;
            case 2:
                cpu->_2 = 3;
                break;
            case 3:
                g_Minigame._1D7C[port].buttonInput = g_Minigame._1D7C[port].newButtonInput |= INPUT_BUTTON_Y;
                cpu->_2 = 0;
                break;
            case 4:
                if (g_Runners[i].runningDirectionCode == 3 || g_Runners[i].nextDirectionBeingProcessed == 3) {
                    cpu->_2 = 0;
                } else {
                    g_Minigame._1D7C[port].buttonInput = g_Minigame._1D7C[port].newButtonInput |= INPUT_BUTTON_X;
                    cpu->_2 = 5;
                }
                break;
            case 5:
                cpu->_2 = 6;
                break;
            case 6:
                g_Minigame._1D7C[port].buttonInput = g_Minigame._1D7C[port].newButtonInput |= INPUT_BUTTON_X;
                cpu->_2 = 0;
                break;
            case 7:
                if (g_Runners[i].runningDirectionCode == 1) {
                    g_Minigame._1D7C[port].buttonInput = g_Minigame._1D7C[port].newButtonInput |= INPUT_BUTTON_X;
                } else if (g_Runners[i].runningDirectionCode == 3) {
                    g_Minigame._1D7C[port].buttonInput = g_Minigame._1D7C[port].newButtonInput |= INPUT_BUTTON_Y;
                }
                cpu->_2 = 8;
                break;
            case 8:
                if (g_Runners[i].runningDirectionCode == 2 || g_Runners[i].nextDirectionBeingProcessed == 2) {
                    cpu->_2 = 9;
                } else {
                    cpu->_2 = 7;
                }
                break;
            case 9:
                if (g_Minigame._1AFA % 120 >= 96) {
                    if (RandomInt_Game(100) < lbl_3_data_2197C[strength]) {
                        lo = g_Minigame._1AFA / 120 + 2;
                        hi = g_Minigame._1B06 / 120 + 1;
                        if (lo < hi) {
                            cpu->_6 = RandomInt_Game_Range(lo, hi);
                        } else {
                            cpu->_6 = hi;
                        }
                    } else {
                        cpu->_6 = 0x7F;
                    }
                    cpu->_2 = 0;
                }
                break;
            case 10:
                if (g_Runners[i].runningDirectionCode == 2 || g_Runners[i].nextDirectionBeingProcessed == 2) {
                    cpu->_2 = 13;
                    break;
                }
                if (cpu->_5 == 4) {
                    cpu->_3 = RandomInt_Game_Range(lbl_3_data_21974[strength][0], lbl_3_data_21974[strength][1]);
                } else {
                    cpu->_3 = RandomInt_Game_Range(lbl_3_data_2196C[strength][0], lbl_3_data_2196C[strength][1]);
                }
                cpu->_2 = 11;
            case 11:
                if (cpu->_3-- <= 0) {
                    if (g_Runners[i].runningDirectionCode == 1) {
                        g_Minigame._1D7C[port].buttonInput = g_Minigame._1D7C[port].newButtonInput |= INPUT_BUTTON_X;
                    } else if (g_Runners[i].runningDirectionCode == 3) {
                        g_Minigame._1D7C[port].buttonInput = g_Minigame._1D7C[port].newButtonInput |= INPUT_BUTTON_Y;
                    }
                    cpu->_2 = 12;
                }
                break;
            case 12:
                if (g_Runners[i].runningDirectionCode == 2 || g_Runners[i].nextDirectionBeingProcessed == 2) {
                    cpu->_2 = 13;
                } else {
                    cpu->_3 = 1;
                    cpu->_2 = 11;
                }
                break;
            case 13:
                if (g_Minigame._1B19 == 0 || g_Minigame._1B19 == 4) {
                    if (ChainChompSprintPlayerIsBehind(i) || g_Minigame._17C4 <= 1200) {
                        cpu->_0 = RandomInt_Game_Range(lbl_3_data_2195C[strength][0], lbl_3_data_2195C[strength][1]);
                    } else {
                        cpu->_0 = RandomInt_Game_Range(lbl_3_data_2194C[strength][0], lbl_3_data_2194C[strength][1]);
                    }
                    if (RandomInt_Game(100) < lbl_3_data_2197C[strength]) {
                        lo = lbl_3_data_21980[strength];
                        hi = g_Minigame._1B06 / 120 + 1;
                        if (lo < hi) {
                            cpu->_6 = RandomInt_Game_Range(lo, hi);
                        } else {
                            cpu->_6 = hi;
                        }
                    } else {
                        cpu->_6 = 0x7F;
                    }
                    cpu->_2 = 0;
                }
                break;
            }
        }
    } while (++i < 4);
}

// .text:0x0013C790 size:0x2C mapped:0x8077B824
void ChainChompSprintAiClearFlags(void) {
    s8 i = 0;

    do {
        g_Minigame.runningCpuInput[i] = 0;
    } while (++i < 4);
}
