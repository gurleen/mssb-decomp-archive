#include "game/rep_1330.h"
#include "game/hud_state.h"
#include "static/scene.h"
#include "game/replay_state.h"
#include "game/animation_state.h"
#include "game/rep_10E8.h"
#define REP_HEADER_DATA repHeaderData_3_1330
#include "header_rep_data.h"
#include "game/rep_720.h"
#include "game/rep_EA0.h"
#include "game/rep_1D58.h"
#include "game/rep_1E08.h"
#include "game/m_sound.h"
#include "game/rep_9B0.h"
#include "game/rep_3090.h"
#include "game/rep_D18.h"
#include "musyx/musyx.h"
#include "string.h"
#include "game/rep_12D0.h"
#include "static/static_8001FE00.h"
#include "static/static_8005268C.h"

typedef struct {
    /* 0x00 */ u8 _00[0x68];
    /* 0x68 */ s16 _68;
} Unk1330Actor;

extern struct {
    /* 0x0000 */ u8 _0000[0x2C74];
    /* 0x2C74 */ Unk1330Actor* _2C74;
} lbl_8036E548;

static inline BOOL ReplayCheckSkip(void);
void ReplaySaveModelSlots(void);
void ReplayRestoreModelSlots(void);

static SND_VOICEID lbl_3_bss_1748[6];

// .text:0x0007D780 size:0x1C mapped:0x806BC814
void ReplayClearFlags(void) {
    g_Stats.replayInd = 0;
    g_Stats._37 = 0;
    g_Stats._38 = 0;
}

// .text:0x0007D458 size:0x328 mapped:0x806BC4EC
void ReplayTick(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    g_Stats_s* stats = &g_Stats;

    if (stats->replayInd != 0) {
        if (stats->playFrameCounter == 9) {
            changeScene(1, 6);
        }
        if (stats->playFrameCounter + 1 >= stats->_28 && stats->_3A != 0) {
            stats->_3A = 2;
            stats->_39 = 0xFF;
            ReplayBeginPlayback(FALSE);
            stats->_39 = 3;
            changeScene(1, 6);
            return;
        }
        if (stats->_39 == 4) {
            if (lbl_8037169C._13 != 0) {
                stats->_39 = 0;
                ReplayRestoreState(TRUE);
            }
        } else if (stats->_39 == 5) {
            stats->playFrameCounter = stats->_28 - 7;
            stats->_39 = 0;
            changeScene(3, 6);
        } else if (ReplayCheckSkip() && settings->GameModeSelected != 4) {
            stats->_39 = 4;
            changeScene(3, 6);
        }
        ReplayRecordedFrame();
        if (stats->replayInd == 0) {
            if (stats->_3C == 2 || stats->_3C == 13) {
                SetGameStatus(0x13);
            } else if (stats->_3C == 4 || (stats->_3C == 1 && stats->_3D == 4)) {
                SetGameStatus(0x15);
            }
        }
    } else if (stats->_37 != 0) {
        ReplayRecordPads();
        fn_3_7C190();
    } else if (stats->_39 == 2) {
        ReplayBeginPlayback(FALSE);
        changeScene(1, 6);
        stats->_39 = 3;
        fn_3_15D64();
    } else if (stats->_38 == 1) {
        ReplaySnapshotPlay();
        stats->_38 = 2;
    }
    if (g_pCamera->_120[0]._09A0[5] != 0) {
        fn_3_15D7C(0);
        fn_3_15D64();
        if (stats->_3C != 12 && stats->_3C != 1) {
            ReplayCameraUpdate();
        }
    }
}

// .text:0x0007D39C size:0xBC mapped:0x806BC430
void fn_3_7D39C(void) {
    int i;

    if (g_Stats.playFrameCounter >= REPLAY_FRAMES) {
        g_Stats._28 = REPLAY_FRAMES - 1;
        return;
    }
    for (i = 0; i < TEAMS_PER_GAME; i++) {
        g_ReplayLogic[g_Stats.playFrameCounter][i].controlStickAngle = g_Controls[g_Stats._3F[i]].controlStickAngle;
        g_ReplayLogic[g_Stats.playFrameCounter][i].buttonInput = g_Controls[g_Stats._3F[i]].buttonInput & 0xEFFF;
        g_ReplayLogic[g_Stats.playFrameCounter][i].newButtonInput = g_Controls[g_Stats._3F[i]].newButtonInput & 0xEFFF;
        g_ReplayLogic[g_Stats.playFrameCounter][i].right_left = g_Controls[g_Stats._3F[i]].right_left;
        g_ReplayLogic[g_Stats.playFrameCounter][i].up_down = g_Controls[g_Stats._3F[i]].up_down;
    }
    g_Stats.playFrameCounter++;
}

// .text:0x0007D2E0 size:0xBC mapped:0x806BC374
void ReplayRecordPads(void) {
    int i;

    if (g_Stats.playFrameCounter >= REPLAY_FRAMES) {
        g_Stats._28 = REPLAY_FRAMES - 1;
        return;
    }
    for (i = 0; i < TEAMS_PER_GAME; i++) {
        g_ReplayLogic[g_Stats.playFrameCounter][i].controlStickAngle = g_Controls[g_Stats._3F[i]].controlStickAngle;
        g_ReplayLogic[g_Stats.playFrameCounter][i].buttonInput = g_Controls[g_Stats._3F[i]].buttonInput & 0xEFFF;
        g_ReplayLogic[g_Stats.playFrameCounter][i].newButtonInput = g_Controls[g_Stats._3F[i]].newButtonInput & 0xEFFF;
        g_ReplayLogic[g_Stats.playFrameCounter][i].right_left = g_Controls[g_Stats._3F[i]].right_left;
        g_ReplayLogic[g_Stats.playFrameCounter][i].up_down = g_Controls[g_Stats._3F[i]].up_down;
    }
    g_Stats.playFrameCounter++;
}

// .text:0x0007CF88 size:0x358 mapped:0x806BC01C
void ReplaySnapshotPlay(void) {
    memcpy(&g_Stats._44.gameLogic, &g_GameLogic, sizeof(g_Stats._44.gameLogic));
    memcpy(&g_Stats._44.strikes, &g_Strikes, sizeof(g_Stats._44.strikes));
    memcpy(&g_Stats._44.scores, &g_Scores, sizeof(g_Stats._44.scores));
    memcpy(&g_Stats._44.ball, &g_Ball, sizeof(g_Stats._44.ball));
    memcpy(&g_Stats._44.pitcher, &g_Pitcher, sizeof(g_Stats._44.pitcher));
    memcpy(&g_Stats._44.batter, &g_Batter, sizeof(g_Stats._44.batter));
    memcpy(&g_Stats._44.aiLogic, &g_AiLogic, sizeof(g_Stats._44.aiLogic));
    memcpy(&g_Stats._44.fieldingLogic, &g_FieldingLogic, sizeof(g_Stats._44.fieldingLogic));
    memcpy(&g_Stats._44.runningLogic, &g_RunningLogic, sizeof(g_Stats._44.runningLogic));
    memcpy(g_Stats._44.fielders, g_Fielders, sizeof(g_Stats._44.fielders));
    memcpy(g_Stats._44.runners, g_Runners, sizeof(g_Stats._44.runners));
    memcpy(g_Stats._44.playerStats, lbl_803537E4, sizeof(g_Stats._44.playerStats));
    memcpy(g_Stats._44.pitcherStats, lbl_803535C8, sizeof(g_Stats._44.pitcherStats));
    memcpy(g_Stats._44.animationFlags, lbl_3_common_bss_32234, sizeof(g_Stats._44.animationFlags));
    memcpy(&g_Stats._44.animation32230, &lbl_3_common_bss_32230, sizeof(g_Stats._44.animation32230));
    memcpy(&g_Stats._44.animation32220, &lbl_3_common_bss_32220, sizeof(g_Stats._44.animation32220));
    // Four throw slots are initialized, but the replay saves only the first.
    memcpy(&g_Stats._44.throwState, &g_UnkThrowing_31ACC[0], sizeof(g_Stats._44.throwState));
    memcpy(g_Stats._44.fielderAnimations, g_UnkAnimation_31EAC, sizeof(g_Stats._44.fielderAnimations));
    memcpy(g_Stats._44.runnerAnimations, lbl_3_common_bss_321A0, sizeof(g_Stats._44.runnerAnimations));
    g_Stats.playFrameCounter = 0;
    g_Stats._37 = 1;
    g_Stats._39 = 0;
    g_Stats._3B = 0;
    g_Stats._3C = 0;
    g_Stats._3D = 0;
    g_Stats._3E = 1;
    g_Stats._3A = 0;
    g_Stats._32 = 0;
    g_Stats._3F[0] = g_GameLogic.teams[0];
    g_Stats._3F[1] = g_GameLogic.teams[1];
    ReplayRecordPads();
    ReplaySaveModelSlots();
    if (lbl_8036E548._2C74 != NULL) {
        g_Stats._34 = lbl_8036E548._2C74->_68;
    }
    StadiumObjsSnapshot();
    fn_3_15D90();
}

// .text:0x0007CE90 size:0xF8 mapped:0x806BBF24
void ReplayRecordPlayResult(void) {
    if (g_Stats._37 != 0) {
        g_Stats._37 = 0;
        g_Stats._28 = g_Stats.playFrameCounter;
        g_Stats._2A = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0];
        g_Stats._2C = g_Scores._A0;
        g_Stats._2E = g_Scores._C2;
        g_Stats._30 = g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0];
        if (g_Ball.deadBallReason == 1) {
            g_Stats._2E = g_RunningLogic._12;
            g_Stats._2A = g_Scores._A0 + g_RunningLogic._12;
        }
        g_Stats._1C = g_Ball.Hit_VerticalAngle;
        g_Stats._1E = g_Ball.Hit_HorizontalAngle;
        g_Stats._20 = g_Ball.Hit_HorizontalPower;
        g_Stats._00[0] = g_Ball.landingSpotLocation.x;
        g_Stats._00[1] = g_Ball.landingSpotLocation.z;
        g_Stats._00[2] = g_Ball.ballPickedUpCaught.x;
        g_Stats._00[3] = g_Ball.ballPickedUpCaught.z;
        g_Stats._00[4] = g_Ball.deadballLastLoc.x;
        g_Stats._00[5] = g_Ball.deadballLastLoc.y;
        g_Stats._00[6] = g_Ball.deadballLastLoc.z;
    }
}

// .text:0x0007C9D8 size:0x4B8 mapped:0x806BBA6C
void ReplayBeginPlayback(BOOL keepCopies) {
    int i;

    if (!keepCopies) {
        ReplaySaveState();
    }
    memcpy(&g_GameLogic, &g_Stats._44.gameLogic, sizeof(g_Stats._44.gameLogic));
    memcpy(&g_Strikes, &g_Stats._44.strikes, sizeof(g_Stats._44.strikes));
    memcpy(&g_Scores, &g_Stats._44.scores, sizeof(g_Stats._44.scores));
    memcpy(&g_Ball, &g_Stats._44.ball, sizeof(g_Stats._44.ball));
    memcpy(&g_Pitcher, &g_Stats._44.pitcher, sizeof(g_Stats._44.pitcher));
    memcpy(&g_Batter, &g_Stats._44.batter, sizeof(g_Stats._44.batter));
    memcpy(&g_AiLogic, &g_Stats._44.aiLogic, sizeof(g_Stats._44.aiLogic));
    memcpy(&g_FieldingLogic, &g_Stats._44.fieldingLogic, sizeof(g_Stats._44.fieldingLogic));
    memcpy(&g_RunningLogic, &g_Stats._44.runningLogic, sizeof(g_Stats._44.runningLogic));
    memcpy(g_Fielders, g_Stats._44.fielders, sizeof(g_Stats._44.fielders));
    memcpy(g_Runners, g_Stats._44.runners, sizeof(g_Stats._44.runners));
    memcpy(lbl_803537E4, g_Stats._44.playerStats, sizeof(g_Stats._44.playerStats));
    memcpy(lbl_803535C8, g_Stats._44.pitcherStats, sizeof(g_Stats._44.pitcherStats));
    memcpy(lbl_3_common_bss_32234, g_Stats._44.animationFlags, sizeof(g_Stats._44.animationFlags));
    memcpy(&lbl_3_common_bss_32230, &g_Stats._44.animation32230, sizeof(g_Stats._44.animation32230));
    memcpy(&lbl_3_common_bss_32220, &g_Stats._44.animation32220, sizeof(g_Stats._44.animation32220));
    memcpy(&g_UnkThrowing_31ACC[0], &g_Stats._44.throwState, sizeof(g_Stats._44.throwState));
    memcpy(g_UnkAnimation_31EAC, g_Stats._44.fielderAnimations, sizeof(g_Stats._44.fielderAnimations));
    memcpy(lbl_3_common_bss_321A0, g_Stats._44.runnerAnimations, sizeof(g_Stats._44.runnerAnimations));
    g_Stats.replayInd = 1;
    g_Stats.playFrameCounter = 0;
    ReplayRecordedFrame();
    CameraEnterAtBatScene();
    CrowdVoiceStop();
    lbl_3_common_bss_32724._C8 = 0;
    ReplayRestoreModelSlots();
    StadiumObjsSave();
    for (i = 0; i < 13; i++) {
        CutsceneSetActorFlag(i, 1);
    }
    lbl_3_common_bss_34C58._34 = 0;
}

// .text:0x0007C7AC size:0x22C mapped:0x806BB840
void ReplaySaveState(void) {
    memcpy(&g_ReplayCopies.gameLogic, &g_GameLogic, sizeof(g_ReplayCopies.gameLogic));
    memcpy(&g_ReplayCopies.strikes, &g_Strikes, sizeof(g_ReplayCopies.strikes));
    memcpy(&g_ReplayCopies.scores, &g_Scores, sizeof(g_ReplayCopies.scores));
    memcpy(&g_ReplayCopies.ball, &g_Ball, sizeof(g_ReplayCopies.ball));
    memcpy(&g_ReplayCopies.pitcher, &g_Pitcher, sizeof(g_ReplayCopies.pitcher));
    memcpy(&g_ReplayCopies.batter, &g_Batter, sizeof(g_ReplayCopies.batter));
    memcpy(&g_ReplayCopies.aiLogic, &g_AiLogic, sizeof(g_ReplayCopies.aiLogic));
    memcpy(&g_ReplayCopies.fieldingLogic, &g_FieldingLogic, sizeof(g_ReplayCopies.fieldingLogic));
    memcpy(&g_ReplayCopies.runningLogic, &g_RunningLogic, sizeof(g_ReplayCopies.runningLogic));
    memcpy(g_ReplayCopies.fielders, g_Fielders, sizeof(g_ReplayCopies.fielders));
    memcpy(g_ReplayCopies.runners, g_Runners, sizeof(g_ReplayCopies.runners));
    memcpy(g_ReplayCopies.playerStats, lbl_803537E4, sizeof(g_ReplayCopies.playerStats));
    memcpy(g_ReplayCopies.pitcherStats, lbl_803535C8, sizeof(g_ReplayCopies.pitcherStats));
    memcpy(g_ReplayCopies.animationFlags, lbl_3_common_bss_32234, sizeof(g_ReplayCopies.animationFlags));
    memcpy(&g_ReplayCopies.animation32230, &lbl_3_common_bss_32230, sizeof(g_ReplayCopies.animation32230));
    memcpy(&g_ReplayCopies.animation32220, &lbl_3_common_bss_32220, sizeof(g_ReplayCopies.animation32220));
    memcpy(&g_ReplayCopies.throwState, &g_UnkThrowing_31ACC[0], sizeof(g_ReplayCopies.throwState));
    memcpy(g_ReplayCopies.fielderAnimations, g_UnkAnimation_31EAC, sizeof(g_ReplayCopies.fielderAnimations));
    memcpy(g_ReplayCopies.runnerAnimations, lbl_3_common_bss_321A0, sizeof(g_ReplayCopies.runnerAnimations));
}

// .text:0x0007C4E4 size:0x2C8 mapped:0x806BB578
// The stats pointer and the split magnitude statements compile the same as plain g_Stats
// and one expression, but keep this function above -inline auto's size limit, so
// ReplayBeginPlayback calls it instead of inlining it.
void ReplayRecordedFrame(void) {
    g_Stats_s* stats = &g_Stats;
    int i;
    f32 magnitude;

    if (stats->playFrameCounter >= stats->_28) {
        ReplayRestoreState(TRUE);
        return;
    }
    if (stats->playFrameCounter + 7 == stats->_28 && stats->_3C != 2 && stats->_3C != 13) {
        changeScene(3, 6);
    }
    for (i = 0; i < TEAMS_PER_GAME; i++) {
        g_Controls[g_Stats._3F[i]].buttonInput = g_ReplayLogic[stats->playFrameCounter][i].buttonInput;
        g_Controls[g_Stats._3F[i]].newButtonInput = g_ReplayLogic[stats->playFrameCounter][i].newButtonInput;
        g_Controls[g_Stats._3F[i]].right_left = g_ReplayLogic[stats->playFrameCounter][i].right_left;
        g_Controls[g_Stats._3F[i]].up_down = g_ReplayLogic[stats->playFrameCounter][i].up_down;
        g_Controls[g_Stats._3F[i]].controlStickAngle = g_ReplayLogic[stats->playFrameCounter][i].controlStickAngle;
        magnitude = dolsqrtf2(SQ((f32)g_Controls[g_Stats._3F[i]].right_left) +
                              SQ((f32)g_Controls[g_Stats._3F[i]].up_down));
        magnitude -= 16.0f;
        if (magnitude > 56.0f) {
            magnitude = 56.0f;
        }
        magnitude = 64.0f * magnitude;
        magnitude /= 56.0f;
        g_Controls[g_Stats._3F[i]].controlStickMagnitude = magnitude;
    }
    stats->playFrameCounter++;
}

// .text:0x0007C1FC size:0x2E8 mapped:0x806BB290
void ReplayRestoreState(BOOL arg0) {
    g_Stats_s* stats = &g_Stats;

    stats->replayInd = 0;
    stats->_39 = 0;
    memcpy(&g_GameLogic, &g_ReplayCopies.gameLogic, sizeof(g_ReplayCopies.gameLogic));
    memcpy(&g_Strikes, &g_ReplayCopies.strikes, sizeof(g_ReplayCopies.strikes));
    memcpy(&g_Scores, &g_ReplayCopies.scores, sizeof(g_ReplayCopies.scores));
    memcpy(&g_Ball, &g_ReplayCopies.ball, sizeof(g_ReplayCopies.ball));
    memcpy(&g_Pitcher, &g_ReplayCopies.pitcher, sizeof(g_ReplayCopies.pitcher));
    memcpy(&g_Batter, &g_ReplayCopies.batter, sizeof(g_ReplayCopies.batter));
    memcpy(&g_AiLogic, &g_ReplayCopies.aiLogic, sizeof(g_ReplayCopies.aiLogic));
    memcpy(&g_FieldingLogic, &g_ReplayCopies.fieldingLogic, sizeof(g_ReplayCopies.fieldingLogic));
    memcpy(&g_RunningLogic, &g_ReplayCopies.runningLogic, sizeof(g_ReplayCopies.runningLogic));
    memcpy(g_Fielders, g_ReplayCopies.fielders, sizeof(g_ReplayCopies.fielders));
    memcpy(g_Runners, g_ReplayCopies.runners, sizeof(g_ReplayCopies.runners));
    memcpy(lbl_803537E4, g_ReplayCopies.playerStats, sizeof(g_ReplayCopies.playerStats));
    memcpy(lbl_803535C8, g_ReplayCopies.pitcherStats, sizeof(g_ReplayCopies.pitcherStats));
    memcpy(lbl_3_common_bss_32234, g_ReplayCopies.animationFlags, sizeof(g_ReplayCopies.animationFlags));
    memcpy(&lbl_3_common_bss_32230, &g_ReplayCopies.animation32230, sizeof(g_ReplayCopies.animation32230));
    memcpy(&lbl_3_common_bss_32220, &g_ReplayCopies.animation32220, sizeof(g_ReplayCopies.animation32220));
    memcpy(&g_UnkThrowing_31ACC[0], &g_ReplayCopies.throwState, sizeof(g_ReplayCopies.throwState));
    memcpy(g_UnkAnimation_31EAC, g_ReplayCopies.fielderAnimations, sizeof(g_ReplayCopies.fielderAnimations));
    memcpy(lbl_3_common_bss_321A0, g_ReplayCopies.runnerAnimations, sizeof(g_ReplayCopies.runnerAnimations));
    // _3C is loaded twice, once from a fresh g_Stats address and once through stats
    if (g_Stats._3C != 2 && stats->_3C != 13) {
        CameraScriptStop();
        if (arg0) {
            CameraScriptClearFov();
            CameraEnterAtBatScene();
        }
    }
    SetNumScreenViews(1);
    lbl_3_common_bss_34C58._2A = 1;
    lbl_3_common_bss_34C58._24 = 1;
    QueueStreamStop();
    lbl_3_common_bss_34C58._33 = 2;
    SetScreenWipeFade(0);
    ResetStadiumEffects();
    SpawnStadiumEffects();
    StadiumObjsRestore();
    if (lbl_3_bss_1748[0] != 0) {
        sndFXKeyOff(lbl_3_bss_1748[0]);
    }
}

// .text:0x0007C194 size:0x68 mapped:0x806BB228
// Outside this unit's split (rep_12D0's range), but inlined into ReplayTick
static inline BOOL ReplayCheckSkip(void) {
    if (g_Stats.playFrameCounter < 90) {
        return FALSE;
    }
    if (g_Stats.playFrameCounter > g_Stats._28 - 60) {
        return FALSE;
    }
    if (FindPadPressed(1, 0x1100)) {
        return TRUE;
    }
    return FALSE;
}
