#include "game/fielding.h"
#include "game/ai_parameters.h"
#include "game/roster_state.h"
#include "game/player_parameters.h"
#include "game/pause_state.h"
#include "static/character.h"
#include "game/gameplay_tables.h"
#include "game/play_state.h"
#include "game/pad_input.h"
#define REP_HEADER_DATA repHeaderData_3_AC8
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "game/fielder_with_ball.h"
#include "game/game_math.h"
#include "game/player_constants.h"
#include "game/field_geometry.h"
#include "game/fielding_effects.h"
#include "game/ball_physics.h"
#include "game/stadium_collision.h"
#include "game/game_camera.h"
#include "game/m_sound.h"
#include "game/ground_puff.h"
#include "game/star_missions.h"
#include "game/play_call_queue.h"
#include "game/minigame_flow.h"
#include "game/star_dash.h"
#include "string.h"
#include "game/game_enums.h"

typedef struct {
    /* 0x000 */ u8 _00[0x62];
    /* 0x062 */ s16 _62;
    /* 0x064 */ u8 _64[0x27A - 0x64];
    /* 0x27A */ u8 _27A;
} ModelActorAC8;

// One model per fielder, then the batter's and the runners'
extern struct {
    /* 0x0000 */ u8 _0000[0x2C50];
    union {
        /* 0x2C50 */ struct ObjEffectPlayer* _2C50[13];
        /* 0x2C50 */ ModelActorAC8* actors[13];
    };
} gModelSystem;

extern u16 lbl_3_data_81DC[16];
extern u8 lbl_3_data_8404[6][15][2];
extern u8 lbl_3_data_84B8[30][2];
extern u8 ContactTestPlayer(s8 fielder, VecXYZ* pos, VecXYZ* prev);
extern void ClearContactSlot(s8 fielder);
extern f32 lbl_3_data_18984[6];
extern f32 lbl_3_data_21A14[7];

// Per-action fielder handlers, indexed by the fielder's action (_1D3)
typedef struct {
    /* 0x0 */ s32 _0;
    /* 0x4 */ void (*_4)(s32 fielder);
} FielderStateEntry;

FielderStateEntry lbl_3_data_3C40[29] = {
    { 0, FielderStateIdle },   { 2, FielderStateCoverBase },   { -1, FielderStateAwaitReaction },  { 1, FielderStateChaseBall },  { 1, FielderStateChaseShortBall },
    { -1, FielderStateCutoff },  { -1, FielderStateBackUpThrow },  { 6, FielderStateStartBackup },   { 5, FielderStateStartBackup },  { 0, FielderStatePickSupportRole },
    { 7, FielderStateWithBall },   { 3, FielderStateStartCutoff },   { 8, FielderStateStopForNewRole },   { 4, FielderStateBackUpFielder },  { 9, WalkPlayerToSpot },
    { 10, FielderStatePlayerChase },  { 11, FielderStateBackUpPlay },  { 12, FielderStateLeaveFieldAfterThirdOut },  { 1, FielderStateAwaitReaction },  { 13, FielderStateHoldPosition },
    { 14, FielderStateLetLinerThrough },  { 10, FielderStateAssistedChase },  { 10, FielderStateAssistedChase },  { 10, FielderStateAssistedChase }, { 4, FielderStateBackUpOutfield },
    { 15, FielderStateInterceptThrow },  { 1, FielderStateAiWaitToChase },   { -1, FielderStateAiChase },  { -1, FielderStateAiPanelHit },
};

// .bss statics, in reverse address order: MWCC lays them out last declared first
static s16 lbl_3_bss_170[0x48];
static s16 lbl_3_bss_16C;
static s16 lbl_3_bss_CC[4][20];
static s16 lbl_3_bss_C8[2];

// Frames the fielder needs to run to (x, z); written out in FielderFramesToReach, inlined in FielderCatchBall
static inline s32 framesToReach(InMemFielderType* f, f32 x, f32 z) {
    f32 dist;
    f32 speed;
    s32 extra;

    if (x == f->_000 && z == f->_008) {
        return 1;
    }
    dist = dolsqrtf2(SQ(x - f->_000) + SQ(z - f->_008));
    extra = f->_1D1 / 2;
    if (f->_058 == 0.0f) {
        speed = 1.0f;
    } else {
        speed = f->_058;
    }
    return extra + (s32)(dist / speed);
}

// FielderUpdateBasePathZone's body on a fielder pointer, inlined in FielderUpdatePlayerControlled
static inline void setBaseZone(InMemFielderType* f) {
    f32 lo;
    f32 hi;

    f->_1DE = 0;
    if (f->_008 > 45.0f) {
        return;
    }
    if (f->_008 < -5.0f) {
        return;
    }
    if (f->_000 > 25.0f) {
        return;
    }
    if (f->_000 < -25.0f) {
        return;
    }
    if (f->_008 > g_BaseCoords[1].z) {
        lo = g_BaseCoords[2].z - 2.0f;
        hi = 4.0f + g_BaseCoords[2].z;
        if (f->_000 > 0.0f) {
            if (f->_008 > -f->_000 + lo && f->_008 < -f->_000 + hi) {
                f->_1DE = 2;
            }
        } else if (f->_008 > f->_000 + lo && f->_008 < f->_000 + hi) {
            f->_1DE = 3;
        }
    } else {
        lo = g_BaseCoords[0].z - 4.0f;
        hi = 2.0f + g_BaseCoords[0].z;
        if (f->_000 > 0.0f) {
            if (f->_008 > f->_000 + lo && f->_008 < f->_000 + hi) {
                f->_1DE = 1;
            }
        } else if (f->_008 > -f->_000 + lo && f->_008 < -f->_000 + hi) {
            f->_1DE = 4;
        }
    }
}

// .text:0x000598D0 size:0x48 mapped:0x80698964
void FieldersUpdate(void) {
    FieldersBeginFrame();
    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam]) {
        FieldersUpdateCpu();
    } else {
        FieldersUpdateHuman();
    }
}

// .text:0x0005985C size:0x74 mapped:0x806988F0
void FielderSetState(s32 fielder, s32 action) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (fielder == -1) {
        return;
    }
    f->_1D3 = action;
    if (lbl_3_data_3C40[action]._0 >= 0) {
        g_FieldingLogic._0F8[fielder] = lbl_3_data_3C40[action]._0;
    }
    f->_1D5 = 0;
    f->_1D6 = 0;
    f->_1A4 = 0;
    f->_1AC = 0;
    f->_1FF = 0;
    if (action == 0x18) {
        g_FieldingLogic._0BC = fielder;
    }
}

// .text:0x000596F8 size:0x164 mapped:0x8069878C
void FieldersApplyLineupConstants(void) {
    s32 i;
    s32 team;

    g_GameLogic.rosterLoc_skippingCap = 0;
    team = g_GameLogic.awayTeamBattingInd_battingTeam;
    for (i = 0; i < 10; i++) {
        if (g_GameLogic.battingOrderAndPositionMapping[team][i][1] <= 8) {
            setInMemFielderConstants(g_GameLogic.battingOrderAndPositionMapping[team][i][0],
                       g_GameLogic.battingOrderAndPositionMapping[team][i][1]);
        }
    }
    for (i = 0; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];
        u8 ai = g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam];

        f->_1D2 = lbl_3_data_46F8[ai][i];
        if (ai != 0) {
            s32 bonus;
            f32 range = lbl_3_data_470C[1] - lbl_3_data_470C[0];

            range *= g_AiLogic.aIDifficultyMultiplierArray[g_GameLogic.homeTeamBattingInd_fieldingTeam];
            bonus = lbl_3_data_470C[0] + (s32)range;

            if (i <= 1) {
                f->_1D2 += bonus / 2;
            } else {
                f->_1D2 += bonus;
            }
        }
    }
}

// .text:0x000595C4 size:0x134 mapped:0x80698658
void FieldersInit(void) {
    s32 i;

    FieldingResetState();
    for (i = 0; i < 9; i++) {
        g_FieldingLogic._0F8[i] = 0;
        g_Fielders[i]._1CF = 100;
        g_Fielders[i]._058 = 0.0003f * g_Fielders[i]._1CF + 0.1f;
        g_Fielders[i]._1CD = 120;
        g_Fielders[i]._1D2 = 10;
        g_Fielders[i]._1D1 = 15;
        g_Fielders[i]._05C = g_Fielders[i]._058 / g_Fielders[i]._1D1;
        g_Fielders[i]._1D3 = FIELDER_ACTION_IDLE;
        g_Fielders[i]._1D9 = 0;
        g_Fielders[i]._1F1 = 0;
        g_Fielders[i]._1E3 = 0;
        g_Fielders[i]._219 = 1;
        g_Fielders[i]._178 = -1;
    }
    g_FieldingLogic._0B0 = -1;
    g_FieldingLogic._000[0]._08 = 1.0f;
    g_FieldingLogic._000[0]._08 = 1.0f;
    g_FieldingLogic._000[0]._08 = 1.0f;
    g_FieldingLogic._0B2 = -1;
    g_FieldingLogic._0B4 = -1;
    g_FieldingLogic._0B6 = -1;
    g_FieldingLogic._0B8 = -1;
    g_FieldingLogic._0BA = -1;
    g_FieldingLogic._0BE = -1;
    g_FieldingLogic._136 = 1;
    g_FieldingLogic._137 = 0;
    g_FieldingLogic._070 = g_FieldingLogic._000;
    g_FieldingLogic._08C = (FieldingLogic08C*)g_FieldingLogic._074;
    g_FieldingLogic._000[0]._08 = 1.0f;
}

// .text:0x00059338 size:0x28C mapped:0x806983CC
void FieldersInitReaction(void) {
    s32 i;

    for (i = 1; i < 10; i++) {
        if (g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1] >= 20) {
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1] -= 20;
        } else if (g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1] >= 10) {
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1] -= 10;
        }
    }
    FieldersApplyLineupConstants();
    for (i = 0; i < 9; i++) {
        g_Fielders[i]._1F1 = 0;
        g_Fielders[i]._1E3 = 0;
        g_Fielders[i]._1FA = 0;
        g_Fielders[i]._217 = 0;
    }
}

// .text:0x000591AC size:0x18C mapped:0x80698240
void FieldersResetPositions(void) {
    f32 x;
    f32 z;
    s32 i;

    for (i = 0; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];
        if (g_GameLogic.pre_PostMiniGameInd != 0) {
            FielderGetDefaultPosition(i, &x, &z);
            f->_000 = x;
            f->_008 = z;
        }
        f->_014 = 0.0f;
        f->_018 = 0.0f;
        f->_01C = 0.0f;
        f->_030 = 0.0f;
        f->_034 = 0.0f;
        f->_0D4 = f->_000;
        f->_0D8 = f->_008;
        f->_050 = 0.0f;
        f->_1D9 = 0;
        f->_1F5 = -1;
        f->_20F = 0;
        x = -f->_000;
        z = -f->_008;
        f->_048 = atan2(z, x);
    }
    if (g_GameLogic.pre_PostMiniGameInd != 0) {
        for (i = 0; i < 9; i++) {
            InMemFielderType* f = &g_Fielders[i];
            FielderGetDefaultPosition(i, &f->_000, &f->_008);
            f->_004 = 0.0f;
        }
    }
    if (g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
        g_Fielders[2]._18C = 1;
        g_Fielders[2]._1D7 = 1;
        g_Fielders[2]._1F5 = 1;
        g_FieldingLogic._0D0[1] = 2;
        g_FieldingLogic._101[1] = 1;
    }
}

// .text:0x00058F58 size:0x254 mapped:0x80697FEC
void FielderGetDefaultPosition(s32 pos, f32* x, f32* z) {
    BOOL bunt = FALSE;
    s32 depth = g_Pitcher.pitchTotalTimeCounter <= 0 ? 1 : 2;
    s32 row;

    if (pos <= 1) {
        *x = lbl_3_data_450C[pos].x;
        *z = lbl_3_data_450C[pos].z;
        return;
    }
    if (pos <= 5) {
        if (g_Runners[1].runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE && g_Runners[1].furthestBaseForcedToGoToOnWalk != 0 &&
            g_Ball.pitchHangtimeCounter > 0 && g_Pitcher.framesUntilUnhittable < 15) {
            if (g_Batter.batterHand == 0 && pos == 3) {
                *x = g_BaseCoords[2].x;
                *z = g_BaseCoords[2].z;
                return;
            }
            if (g_Batter.batterHand != 0 && pos == 5) {
                *x = g_BaseCoords[2].x;
                *z = g_BaseCoords[2].z;
                return;
            }
        }
        row = 0;
        if (g_Pitcher.pitchTotalTimeCounter > 30 && (pos == 2 || pos == 4) && g_Batter.buntStatus >= 1 && g_Batter.buntStatus <= 3) {
            bunt = TRUE;
        }
        if ((pos == 2 && g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) || (pos == 4 && g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD)) {
            row = depth;
        }
        if (g_Runners[2].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            if (pos == 3 && g_Batter.batterHand == 0) {
                row = depth;
                g_FieldingLogic._11E = 0;
            }
            if (pos == 5 && g_Batter.batterHand == 1) {
                row = depth;
                g_FieldingLogic._11E = 1;
            }
        }
        if (bunt) {
            *x = lbl_3_data_45B4[pos - 2].x;
            *z = lbl_3_data_45B4[pos - 2].z;
            return;
        }
        {
            // The depth table starts at position 2. MWCC folds the two-stride bias into both loads.
            const size_t stride = sizeof(lbl_3_data_4554[0]);
            size_t posOffset = pos * stride;
            size_t rowOffset = row * sizeof(VecXZ);
            const VecXZ* coords = (const VecXZ*)((size_t)lbl_3_data_4554 + posOffset - 2 * stride + rowOffset);

            *x = coords->x;
            *z = coords->z;
        }
        return;
    }
    *x = lbl_3_data_45D4[pos - 6].x;
    *z = lbl_3_data_45D4[pos - 6].z;
}

// .text:0x00058E50 size:0x108 mapped:0x80697EE4
void SetupMinigameFielders(void) {
    s32 i;

    g_GameLogic.rosterLoc_skippingCap = 0;
    if (g_d_GameSettings.minigamesEnabled) {
        for (i = 0; i < 4; i++) {
            s8 roster = g_Minigame.minigameControlStruct._28[i];

            if (roster >= 0) {
                s32 idx = roster == g_Minigame.minigamePlayerSelectedOrder ? 0 : i + 2;
                InMemFielderType* f;

                setInMemFielderConstants(roster, idx);
                f = &g_Fielders[idx];
                if (idx == 0) {
                    f->_1D2 = lbl_3_data_46F8[g_Minigame.minigameControlStruct.cpuControlled[i]][0];
                } else {
                    f->_1D2 = lbl_3_data_46F8[g_Minigame.minigameControlStruct.cpuControlled[i]][7];
                }
            }
        }
    }
}

// .text:0x00058870 size:0x5E0 mapped:0x80697904
void FieldingResetState(void) {
    s32 i;

    if (!g_d_GameSettings.minigamesEnabled) {
        FieldersResetPositions();
    }
    for (i = 0; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];
        g_FieldingLogic._0F8[i] = 0;

        f->_18C = -1;
        f->_1D7 = 0;
        f->_1D8[0] = 0;
        f->_1D3 = FIELDER_ACTION_IDLE;
        f->_1DD = 0;
        f->_17E = -1;
        f->_190 = -1;
        f->_1D5 = 0;
        f->_1D6 = 0;
        f->_192 = 0xF;
        f->_194 = 0;
        f->_1DF = 0;
        f->_198 = 0;
        f->_1E0 = 0;
        f->_1DB = 0;
        f->_1DC = 0;
        f->_19C = 0;
        f->_1EA[0] = 0;
        f->_1E9 = 0;
        f->_1EC = 0;
        f->_1ED = 0;
        f->_1EE = 0;
        f->_1EF = 0;
        f->_1E1[0] = 0;
        f->_1E3 = 1;
        f->_1E4 = 0;
        f->_050 = 0.0f;
        f->_060 = 0.0f;
        f->_1A0 = 0;
        f->_1F2 = 0;
        f->_1E5[2] = 0;
        f->_1F3 = 0;
        f->_1F4 = 0;
        f->_1F5 = -1;
        f->_1F7 = -1;
        f->_1F9 = 0;
        f->_1FA = 0;
        f->_1A8 = 0;
        f->_1FC = 1;
        f->_200 = 0;
        f->_201 = 0;
        f->_202[0] = 0;
        f->_203 = 0;
        f->_205 = 0;
        f->_207 = 0;
        f->_148 = 0.0f;
        f->_208 = 0;
        f->_209 = 0;
        f->_1B6 = 0;
        f->_20B = 0;
        f->_20C = 0;
        f->_18A = 0;
        f->_20F = 0;
        f->_1FD[0] = 0;
        f->_1FD[1] = 0;
        f->_215 = 0;
        f->_216 = 0;
        f->_210 = 0;
        f->_211 = 0;
        f->_212 = 0;
        f->_250 = 0;
        f->_252 = 0;
        f->_25B = 0;
        f->_256 = 0;
        f->_258 = 0;
        f->_259 = 0;
        f->_25A = 0;
        f->_25C = 0;
        f->_25E = 0;
        f->_25F = 0;
        f->_262 = 0;
        f->_263 = 0;
        f->_260 = 0;
        f->_265 = 0;
        f->_252 = 0;
        f->_1C5 = 0;
        f->_1C6 = 0;
        if (!g_d_GameSettings.minigamesEnabled) {
            FielderUpdateBaseCover(i);
            if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
                f->_1C5 = 1;
            }
            if (g_GameLogic.autoFielding[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
                f->_1C6 = 1;
            }
        }
    }
    if (g_d_GameSettings.minigamesEnabled) {
        if (g_Minigame.minigamePlayerSelectedOrder >= 0) {
            if (g_Minigame.minigameControlStruct.cpuControlled[g_Minigame.minigamePlayerSelectedOrder] != 0) {
                g_Fielders[0]._1C5 = 1;
                g_Fielders[0]._1C6 = 1;
            }
        } else if (g_Minigame.minigameControlStruct._28[0] >= 0 &&
                   g_Minigame.minigameControlStruct.cpuControlled[g_Minigame.minigameControlStruct._28[0]] != 0) {
            g_Fielders[2]._1C5 = 1;
            g_Fielders[2]._1C6 = 1;
        }
        for (i = 1; i < 4; i++) {
            if (g_Minigame.minigameControlStruct._28[i] >= 0 &&
                g_Minigame.minigameControlStruct.cpuControlled[g_Minigame.minigameControlStruct._28[i]] != 0) {
                g_Fielders[i + 2]._1C5 = 1;
                g_Fielders[i + 2]._1C6 = 1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        g_FieldingLogic._0D0[i] = -1;
        g_FieldingLogic._101[i] = 0;
    }
    g_FieldingLogic._0D8 = -1;
    g_FieldingLogic.playerAtMoundCutoffLocation = 0;
    g_FieldingLogic._0B0 = -1;
    g_FieldingLogic._0B2 = -1;
    g_FieldingLogic._0B4 = -1;
    g_FieldingLogic._0BC = -1;
    g_FieldingLogic._0BE = -1;
    g_FieldingLogic._0C2 = -1;
    g_FieldingLogic._0C4 = -1;
    g_FieldingLogic._0C6 = -1;
    g_FieldingLogic._0CA = -1;
    g_FieldingLogic._0CC = -1;
    g_FieldingLogic._0DA = 0;
    g_FieldingLogic._0DE = -1;
    g_FieldingLogic._0DC = -1;
    g_FieldingLogic._0E2 = -1;
    g_FieldingLogic._0E8 = -1;
    g_FieldingLogic._0EA = -1;
    g_FieldingLogic._0EC = 0;
    g_FieldingLogic._0F0 = 0;
    g_FieldingLogic._0F2 = 0;
    g_FieldingLogic._107 = 0;
    g_FieldingLogic._108 = 0;
    g_FieldingLogic._10A = 0;
    g_FieldingLogic._111 = 0;
    g_FieldingLogic._10D = 0;
    g_FieldingLogic._113 = 0;
    g_FieldingLogic._114 = 0;
    g_FieldingLogic._116 = 0;
    g_FieldingLogic._117 = 1;
    g_FieldingLogic._118 = 1;
    g_FieldingLogic._11A = 0;
    g_FieldingLogic._11C = 0;
    g_FieldingLogic._11F = 0;
    g_FieldingLogic._120 = 0;
    g_FieldingLogic._115 = -1;
    g_FieldingLogic.throwSpeedType = 0;
    g_FieldingLogic._11D = 0;
    g_FieldingLogic._121 = -1;
    g_FieldingLogic._122 = 0;
    g_FieldingLogic._124 = 0;
    g_FieldingLogic._125 = -1;
    g_FieldingLogic._126 = -1;
    g_FieldingLogic._127 = 0;
    g_FieldingLogic._12A = 0;
    g_FieldingLogic._12B = 0;
    g_FieldingLogic._12C = 0;
    g_FieldingLogic._12D = 1;
    g_FieldingLogic._12E = 0;
    g_FieldingLogic._12F = 0;
    g_FieldingLogic._132 = 0;
    g_FieldingLogic._131 = 0;
    g_FieldingLogic._0F4 = -1;
    g_FieldingLogic._133 = 0;
    g_FieldingLogic._135 = 0;
    g_FieldingLogic._138 = 0;
    g_FieldingLogic._139 = 0;
    g_FieldingLogic._13A = 0;
    g_FieldingLogic._13B = 0;
    g_FieldingLogic._13F = 0;
    g_FieldingLogic._0F6 = 0;
    g_FieldingLogic._130 = 0;
    g_FieldingLogic._13E = 0;
    g_FieldingLogic._140 = 0;
    g_FieldingLogic._142 = 0;
    g_FieldingLogic._141 = 0;
    g_FieldingLogic._143 = 0;
    g_FieldingLogic._134 = -1;
    g_FieldingLogic._145 = 0;
    g_FieldingLogic._146 = 0;
    g_FieldingLogic._0C0 = 0;
    for (i = 0; i < 4; i++) {
        g_FieldingLogic._000[i]._0C = -1;
        g_FieldingLogic._000[i]._0E = -1;
        g_FieldingLogic._000[i]._10 = 0;
        g_FieldingLogic._000[i]._12 = 0;
        g_FieldingLogic._000[i]._14 = -1;
        g_FieldingLogic._000[i]._1A = 0;
    }
    g_FieldingLogic._070 = g_FieldingLogic._000;
    g_FieldingLogic._08C = (FieldingLogic08C*)g_FieldingLogic._074;
    g_AiLogic._78 = 0;
    for (i = 0; i < 20; i++) {
        lbl_3_bss_170[i] = -1;
    }
    lbl_3_bss_16C = -1;
    if (!g_d_GameSettings.minigamesEnabled) {
        s32 team = g_GameLogic.awayTeamBattingInd_battingTeam;

        if (g_GameLogic.battingOrderAndPositionMapping[team][0][0] >= 9) {
            if (g_GameLogic.battingOrderAndPositionMapping[team][0][1] >= 20) {
                g_GameLogic.battingOrderAndPositionMapping[team][0][1] -= 20;
            } else if (g_GameLogic.battingOrderAndPositionMapping[team][0][1] >= 10) {
                g_GameLogic.battingOrderAndPositionMapping[team][0][1] -= 10;
            }
        }
        g_Pitcher.unused_pitcherIsFielder = 0;
    }
}

// .text:0x00058688 size:0x1E8 mapped:0x8069771C
void FieldersBeginFrame(void) {
    s32 i;

    g_FieldingLogic._0CE = g_FieldingLogic._0CC;
    g_FieldingLogic._0E0 = g_FieldingLogic._0DE;
    if (g_Ball.looseBall_5FrameCountdown != 0) {
        g_Ball.looseBall_5FrameCountdown--;
    }
    for (i = 0; i < 9; i++) {
        g_Fielders[i]._1FC = 0;
        g_Fielders[i]._257 = g_Fielders[i]._256;
        g_Fielders[i]._256 = 0;
        g_Fielders[i]._20C = g_Fielders[i]._20B;
        g_Fielders[i]._20B = 0;
        g_Fielders[i]._216 = 0;
        g_Fielders[i]._263 = 0;
    }
    if (g_Ball.framesSinceHit == 1 || (g_Ball.framesSinceHit == 0x65 && g_FieldingLogic._107 != 0)) {
        for (i = 0; i < 9; i++) {
            g_Fielders[i]._118 = g_Fielders[i]._000;
            g_Fielders[i]._11C = g_Fielders[i]._008;
        }
    }
    for (i = 0; i < 4; i++) {
        g_FieldingLogic._074[i]._0[2] = 0;
    }
    g_FieldingLogic._144 = 0;
    g_Ball.fielderActionOccuring = 0;
    g_Pitcher.unused_pitcherIsFielder = 0;
    if (g_FieldingLogic._146 != 0) {
        g_FieldingLogic._146--;
    }
}

// .text:0x000583B8 size:0x2D0 mapped:0x8069744C
void FieldersUpdateCpu(void) {
    s32 i;

    for (i = 19; i > 0; i--) {
        lbl_3_bss_170[i] = -1;
    }
    lbl_3_bss_170[0] = -1;
    lbl_3_bss_16C = -1;
    g_FieldingLogic._148 = 0;
    g_FieldingLogic._14A = 0;
    g_FieldingLogic._14C = 0;
    if (g_Ball.framesSinceHit <= 0) {
        return;
    }
    if (g_Ball.framesSinceHit == 1) {
        CpuAssignRolesOnHit();
    } else {
        if (g_FieldingLogic._13B) {
            CpuReassignFieldersForNewBallPath();
            g_FieldingLogic._13B = 0;
        }
        SelectLeadFielders();
        FieldersStepPlayFrame();
    }
    FieldersFinalizeMovement();
}

// .text:0x00057BB4 size:0x804 mapped:0x80696C48
void MinigameAiBuildPadInput(void) {
    s32 fielder = g_FieldingLogic._0B0;
    InMemFielderType* f;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 reach;

    if (g_d_GameSettings.minigamesEnabled) {
        fielder = g_Minigame.minigameRelatedIndex;
    }
    if (fielder < 0) {
        return;
    }
    f = &g_Fielders[fielder];
    if (g_Ball.framesSinceHit < f->_1D2) {
        return;
    }
    UpdateLeadFielderChaseTarget();
    if (g_Ball.pauseBallMovementWhenInPlant) {
        dx = g_Ball.AtBat_Contact_BallPos.x - f->_000;
        dz = g_Ball.AtBat_Contact_BallPos.z - f->_008;
        dist = dolsqrtf2(dx * dx + dz * dz);
        if (dist < lbl_3_data_4930[37]) {
            SetFielderTarget(fielder, f->_000, f->_008);
        } else {
            reach = lbl_3_data_4930[36] - 1.0f;
            dx = reach * (dx / dist) + f->_000;
            dz = reach * (dz / dist) + f->_008;
            SetFielderTarget(fielder, dx, dz);
        }
        f->_020 = f->_014;
        f->_024 = f->_01C;
    } else if (f->_18A != 0) {
        FielderUpdateRouteCorrection(fielder, &dx, &dz, 1);
        SetFielderTarget(fielder, dx, dz);
        f->_020 = f->_014;
        f->_024 = f->_01C;
    }
    dx = f->_020 - f->_000;
    dz = f->_024 - f->_008;
    dist = dolsqrtf2(dx * dx + dz * dz);
    if (!(dist < 0.5f)) {
        if (f->_1B6 == 0 && lbl_3_data_49DC[25] * f->_058 < dist) {
            g_FieldingLogic._148 |= 0x200;
        }
        lbl_3_bss_170[0] = Atan2Angle(dx, dz);
    }
    lbl_3_bss_16C = lbl_3_bss_170[0];
}

// .text:0x00057A14 size:0x1A0 mapped:0x80696AA8
void SelectLeadFielders(void) {
    f32 best;
    s32 bestIdx;
    f32 second;
    s32 secondIdx;
    s32 i;

    if (g_Ball.fielderWBallIndex >= 0) {
        g_FieldingLogic._0B0 = g_Ball.fielderWBallIndex;
        return;
    }
    if (g_Ball.ballState == BALL_STATE_THROWN) {
        g_FieldingLogic._0B0 = g_Ball.fielderBeingThrownTo;
        return;
    }
    second = 999.9f;
    secondIdx = -1;
    best = 999.9f;
    bestIdx = -1;
    for (i = 1; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];

        if (f->_1D3 == FIELDER_ACTION_AWAIT_REACTION || f->_1D3 == FIELDER_ACTION_CHASE_BALL) {
            if (f->_07C < second) {
                if (f->_07C < best) {
                    second = best;
                    secondIdx = bestIdx;
                    best = f->_07C;
                    bestIdx = i;
                } else {
                    second = f->_07C;
                    secondIdx = i;
                }
            }
        }
    }
    if (bestIdx >= 0) {
        g_FieldingLogic._0B0 = bestIdx;
    } else if (g_Fielders[0]._1D3 == FIELDER_ACTION_AWAIT_REACTION || g_Fielders[0]._1D3 == FIELDER_ACTION_CHASE_BALL || g_Fielders[0]._1D3 == FIELDER_ACTION_CHASE_SHORT_BALL) {
        g_FieldingLogic._0B0 = 0;
    }
    if (secondIdx >= 0) {
        g_FieldingLogic._0B2 = secondIdx;
    }
    if (g_FieldingLogic._0B0 >= 0) {
        FielderAutoRequestCatchAction(g_FieldingLogic._0B0);
    }
}

// .text:0x000576B4 size:0x360 mapped:0x80696748
void FielderAutoRequestCatchAction(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 i;

    if (g_FieldingLogic._08C->_4 && g_Ball.ballState == BALL_STATE_HIT && g_Ball.framesSinceHit >= f->_1D2 + 3) {
        g_FieldingLogic._08C->_3 = 0;
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && g_Ball.maxYOfHit > 5.0f) {
            if (g_Ball.framesUntilBallHitsGround < lbl_3_data_4924[0][0] && g_Ball.framesUntilBallHitsGround > 20) {
                f32 dist = f->_050 * (g_Ball.framesUntilBallHitsGround - 1);

                if (!(dist - 1.0f > f->_080) &&
                    !(f->_184 > 0 && f->_068 < 1.0f &&
                      g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.y <= f->_0F4)) {
                    if (fielder <= 5) {
                        g_FieldingLogic._08C->_2 = 2;
                    } else {
                        g_FieldingLogic._08C->_2 = 2;
                        g_FieldingLogic._08C->_3 = 1;
                    }
                }
            }
        } else if (fielder >= 2 && fielder <= 5) {
            if (f->_07C < f->_0E8) {
                f32 reach = f->_070 - 1.0f;

                if (!(g_Ball.ballDistanceFromHome > reach)) {
                    for (i = 6; i <= 30; i += 2) {
                        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist > reach) {
                            break;
                        }
                    }
                    if (i <= 30 && g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > f->_0F4) {
                        g_FieldingLogic._08C->_2 = 2;
                        if (f->_203 == 0 && g_FieldingLogic._08C->_2 != 0 && f->_25A == 0) {
                            FielderInitDive(fielder);
                            g_FieldingLogic._08C->_2 = 0;
                        }
                    }
                }
            } else {
                g_FieldingLogic._08C->_2 = 2;
            }
        }
    }
}

// .text:0x00057488 size:0x22C mapped:0x8069651C
void UpdateLeadFielderChaseTarget(void) {
    s32 idx = g_FieldingLogic._0B0;
    InMemFielderType* f;
    f32 len;

    if (g_d_GameSettings.minigamesEnabled) {
        idx = g_Minigame.minigameRelatedIndex;
    }
    f = &g_Fielders[idx];
    if (g_AiLogic._78 == 0 && g_Ball.ballState != BALL_STATE_LOOSE) {
        if (g_Ball.ballState == BALL_STATE_HIT) {
            if (g_Ball.hitWallInd || g_Ball.ballStoppingCode1ReallySlow2Stopped) {
                goto reset;
            }
            if (g_FieldingLogic._0B0 >= 6 || g_d_GameSettings.minigamesEnabled) {
                len = dolsqrtf2(f->_020 * f->_020 + f->_024 * f->_024);
                if (len > 10.0f && g_Ball.ballDistanceFromHome > len) {
                    goto reset;
                }
            }
        }
        if (f->_020 > 1000.0f) {
            FielderInterceptBall(g_FieldingLogic._0B0);
            f->_020 = f->_014;
            f->_024 = f->_01C;
        }
        return;
    }
reset:
    g_AiLogic._78 = 1;
    f->_020 = g_Ball.physicsSubstruct.futureCoordsAndDist[15].pos.x;
    f->_024 = g_Ball.physicsSubstruct.futureCoordsAndDist[15].pos.z;
}

// .text:0x00057144 size:0x344 mapped:0x806961D8
void FieldersStepPlayFrame(void) {
    InMemFielderType* f;
    s32 i;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;

    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] &&
        g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow == 20) {
        SendBestFielderAfterBall(1);
    }
    if (g_FieldingLogic._123 && g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR) {
        g_FieldingLogic._123 = 0;
    }
    if (g_FieldingLogic._124) {
        g_FieldingLogic._124--;
    }
    FieldingUpdateTapDashBoost();
    for (i = 0; i < 9; i++) {
        FielderUpdatePlayerControlled(i);
        lbl_3_data_3C40[g_Fielders[i]._1D3]._4(i);
        FielderUpdateAfterAction(i);
    }
    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam]) {
        PickAiFielderAboutToGetBall();
    } else {
        f = &g_Fielders[g_FieldingLogic._0B0];
        if (g_FieldingLogic._0C4 >= 0) {
            g_Ball.fielderAboutToGetBall_hasBall = -1;
        } else if (g_FieldingLogic._0B0 >= 0 && g_Ball.looseBall_5FrameCountdown == 0) {
            if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
                if (f->_080 < 5.0f) {
                    g_Ball.fielderAboutToGetBall_hasBall = g_FieldingLogic._0B0;
                } else {
                    g_Ball.fielderAboutToGetBall_hasBall = -1;
                }
            } else {
                dx = f->_000 - g_Ball.physicsSubstruct.futureCoordsAndDist[1].pos.x;
                dz = f->_008 - g_Ball.physicsSubstruct.futureCoordsAndDist[1].pos.z;
                dx2 = dx * dx;
                dz2 = dz * dz;
                if (dolsqrtf2(dx2 + dz2) <= f->_074) {
                    if (DistToBallPath(f->_000, f->_008) < f->_0E8) {
                        g_Ball.fielderAboutToGetBall_hasBall = g_FieldingLogic._0B0;
                    } else {
                        g_Ball.fielderAboutToGetBall_hasBall = -1;
                    }
                }
            }
            if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
                g_Ball.ballIsLooseInd_unused = 0;
                g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 0;
                g_Ball.fielderBeingThrownTo = -1;
            }
        }
    }
    if (g_Ball.framesSinceHit > 5) {
        UpdateCutoffAssignment();
        UpdateBaseCoverage();
        fn_3_49F3C();
    }
    FieldersEndPlayFrame();
}

// .text:0x00055EEC size:0x1258 mapped:0x80694F80
void FielderUpdatePlayerControlled(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 frames;
    s32 i;
    f32 lo;
    f32 hi;

    f->_054 = f->_050;
    f->_040 = f->_030;
    f->_044 = f->_034;
    f->_1F0 = 0;
    f->_0D4 = f->_000;
    f->_0D8 = f->_008;
    f->_1F6 = f->_1F5;
    if (f->_1F5 >= 0) {
        f->_1F7 = f->_1F5;
    }
    g_FieldingLogic._135 = 0;
    if (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_WALLBALL || g_Minigame.wallBallRotatePitchersInd != 1) {
        f->_030 = 0.0f;
        f->_034 = 0.0f;
    }
    if (f->_1AC < 0x7FFE) {
        f->_1AC++;
    } else {
        f->_1AC = 0x7FFF;
    }
    if (f->_1A8) {
        f->_1A8--;
    }
    if (f->_1EE) {
        f->_1EE--;
    }
    if (f->_1EF) {
        f->_1EF--;
    }
    if (f->_252 == 0 && f->_262) {
        f->_262--;
    }
    if (f->_1B6) {
        f->_1B6--;
    }
    if (f->_18A) {
        if (f->_18A < 0x7FFE) {
            f->_18A++;
        } else {
            f->_18A = 0x7FFF;
        }
    }
    if (fielder == 0) {
        if (f->_200) {
            g_FieldingLogic._117 = 0;
        }
        if (((g_Ball.framesSinceHit == f->_1D2 && g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) ||
             (f->_1E5[0] >= 5 && f->_1E5[0] <= 9 && g_Ball.framesSinceHit <= 1 && g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) ||
             (g_FieldingLogic._107 && g_Ball.framesSinceHit <= 101)) &&
            (!g_Ball.lineDriveThroughPitcherInd || g_Ball.framesSinceHit >= f->_1D2) && g_FieldingLogic._117) {
            f->_000 = g_Pitcher.pitcherCoord.x;
            f->_008 = g_Pitcher.pitcherCoord.z;
            g_FieldingLogic._117 = 0;
            g_Pitcher.unused_pitcherIsFielder = 1;
        }
    }
    if (fielder == 1 && !g_d_GameSettings.minigamesEnabled && g_FieldingLogic._118 &&
        (g_Ball.framesSinceHit > g_Fielders[1]._1D2 || g_FieldingLogic._107 == 3) &&
        (g_Ball.framesSinceHit > 145 || g_FieldingLogic._107 != 3)) {
        frames = g_Ball.framesSinceHit;
        if (g_FieldingLogic._107) {
            frames -= 100;
        }
        if (frames < 120) {
            if (g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[3].fractionalBasesRan >= 3.3f) {
                g_FieldingLogic._118 = 0;
            } else if (g_Fielders[1]._1D3 != FIELDER_ACTION_COVER_BASE) {
                g_FieldingLogic._118 = 0;
            }
            if (g_FieldingLogic._0C4 == 0) {
                g_FieldingLogic._118 = 0;
            }
        } else {
            g_FieldingLogic._118 = 0;
        }
    }
    f->_070 = dolsqrtf2(f->_000 * f->_000 + f->_008 * f->_008);
    f->_0A8[0] = f->_070;
    for (i = 1; i < 4; i++) {
        f->_0A8[i] = dolsqrtf2(SQ(g_BaseCoords[i].x - f->_000) + SQ(g_BaseCoords[i].z - f->_008));
    }
    f->_0B8 = dolsqrtf2(SQ(g_BaseCoords[4].x - f->_000) + SQ(g_BaseCoords[4].z - f->_008));
    f->_1F8 = GetFieldZone(f->_000, f->_008);
    f->_078 = f->_074;
    f->_074 = dolsqrtf2(SQ(g_Ball.AtBat_Contact_BallPos.x - f->_000) + SQ(g_Ball.AtBat_Contact_BallPos.z - f->_008));
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
        f->_080 = dolsqrtf2(SQ(g_Ball.landingSpotLocation.x - f->_000) + SQ(g_Ball.landingSpotLocation.z - f->_008));
    }
    f->_180 = Atan2Angle(f->_000, f->_008);
    f->_06C = game_atan2(f->_000, f->_008);
    f->_084[fielder] = 0.0f;
    for (i = fielder + 1; i < 9; i++) {
        f->_084[i] = dolsqrtf2(SQ(g_Fielders[i]._000 - f->_000) + SQ(g_Fielders[i]._008 - f->_008));
        g_Fielders[i]._084[fielder] = f->_084[i];
    }
    f->_0BC[4] = f->_0BC[3];
    f->_0BC[3] = f->_0BC[2];
    f->_0BC[2] = f->_0BC[1];
    f->_0BC[1] = f->_0BC[0];
    f->_0BC[0] = f->_064;
    if (!g_d_GameSettings.minigamesEnabled) {
        if (g_Ball.fielderWBallIndex == fielder) {
            FielderSetUpTagAtBase(fielder);
        }
        setBaseZone(f);
    }
    if (f->_252) {
        FielderResolveCatchAction(fielder);
    } else {
        FielderCheckBallContact(fielder);
    }
    f->_068 = dolsqrtf2(SQ(f->_014 - f->_000) + SQ(f->_01C - f->_008));
    if (g_Ball.framesSinceHit < f->_1D2 || f->_1ED) {
        f->_1E1[1] = 1;
    } else {
        f->_1E1[1] = 0;
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL && f->_1C5) {
        FielderSetState(fielder, FIELDER_ACTION_HOLD_POSITION);
    }
    if (g_Ball.framesSinceHit > 60 && g_Ball.lineDriveThroughPitcherInd) {
        g_Ball.lineDriveThroughPitcherInd = 2;
    }
    f->_1E5[0] = 1;
    if (g_Strikes.outs >= 3) {
        f->_1E5[0] = 4;
        return;
    }
    if (!g_RunningLogic._10 || g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL || g_Ball.deadBallReason) {
        f->_1E5[0] = 0;
        return;
    }
    if (g_Ball.fielderWBallIndex == fielder) {
        f->_1E5[0] = 3;
        return;
    }
    if (g_FieldingLogic._0F8[fielder] == 1 || g_FieldingLogic._0F8[fielder] == 10) {
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
            f->_1E5[0] = 2;
            return;
        }
        if (g_Ball.ballVelocity > 0.3f) {
            f->_1E5[0] = 2;
        }
    } else if (g_Ball.ballState == BALL_STATE_HELD || g_Ball.ballState == BALL_STATE_THROWN) {
        if (g_Ball.ballZoneAwayFromHome <= 1) {
            if (fielder >= 6) {
                f->_1E5[0] = 0;
                return;
            }
            if (f->_18C < 0) {
                f->_1E5[0] = 0;
            }
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT ||
               (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && g_Ball.framesSinceHit < 60)) {
        f->_1E5[0] = 2;
    }
}

// .text:0x00055CC4 size:0x228 mapped:0x80694D58
void FielderUpdateAfterAction(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_1E8 == 2 && g_Ball.fielderWBallIndex != fielder) {
        f->_1E8 = 0;
    }
    if (f->_050 <= 0.0f) {
        f->_19A = -1;
        f->_1A0 = 0;
    } else {
        f->_19A = radToShortAngle(f->_064);
        if (f->_1A0 < 0x7FFE) {
            f->_1A0++;
        } else {
            f->_1A0 = 0x7FFF;
        }
    }
    if (g_FieldingLogic._0DE >= 0 && f->_1C6 == 0 && g_Runners[g_FieldingLogic._0DE].runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD) {
        g_FieldingLogic._0DE = -1;
    }
    if (g_Ball.ballState == BALL_STATE_HELD || g_Ball.ballState == BALL_STATE_THROWN) {
        if (g_FieldingLogic._0DC >= 0 && g_FieldingLogic._0CC == 9 && g_FieldingLogic._0DE >= 0) {
            f32 progress = g_Runners[g_FieldingLogic._0DE].percentTowardsNextBase;

            if (progress >= 0.3f && progress <= 0.65f) {
                g_FieldingLogic._0F4 = g_FieldingLogic._0DE;
            }
        }
        if (g_FieldingLogic._0F4 >= 0) {
            u8 from;
            u8 to;

            if (g_Runners[g_FieldingLogic._0F4].runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD || g_Runners[g_FieldingLogic._0F4].baseStandingOn >= 0) {
                g_FieldingLogic._0F4 = -1;
                return;
            }
            from = g_Runners[g_FieldingLogic._0F4].currentBase;
            to = g_Runners[g_FieldingLogic._0F4].nextBase;
            if (g_FieldingLogic._0C4 != -1 && g_FieldingLogic._0C4 != from && g_FieldingLogic._0C4 != to) {
                g_FieldingLogic._0F4 = -1;
            }
            if (g_FieldingLogic._0CC != -1 && g_FieldingLogic._0CC != 9 && g_FieldingLogic._0CC != from && g_FieldingLogic._0CC != to) {
                g_FieldingLogic._0F4 = -1;
            }
        }
    }
}

// .text:0x00055918 size:0x3AC mapped:0x806949AC
void FieldersEndPlayFrame(void) {
    s32 i;

    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam]) {
        EnsureBallIsChased();
    }
    if (g_Strikes.outs >= 3 && g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
        for (i = 0; i < 9; i++) {
            if (g_Fielders[i]._1D3 != FIELDER_ACTION_LEAVE_FIELD_AFTER_THIRD_OUT && (g_Ball.fielderWBallIndex != i || g_FieldingLogic._116 == 0) &&
                g_Fielders[i]._200 == 0) {
                FielderSetState(i, FIELDER_ACTION_LEAVE_FIELD_AFTER_THIRD_OUT);
            }
        }
    }
    if (g_Ball._1BDF >= 1 && g_Ball._1BDF <= 4) {
        for (i = 0; i < 9; i++) {
            FielderSetState(i, FIELDER_ACTION_IDLE);
        }
    } else if (g_Ball.deadBallReason != DEAD_BALL_REASON_NONE) {
        for (i = 0; i < 9; i++) {
            if (!(!(g_Ball._1BDF >= 1 && g_Ball._1BDF <= 4) && g_Fielders[i]._1D3 == FIELDER_ACTION_PLAYER_CHASE && g_Ball.deadBallReason != DEAD_BALL_REASON_NONE) &&
                g_Fielders[i]._1D3 != FIELDER_ACTION_STOP_FOR_NEW_ROLE && g_Fielders[i]._252 == 0) {
                FielderSetState(i, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
            }
        }
    }
    if (g_FieldingLogic._0C6 >= 0) {
        if (g_FieldingLogic._0C8 < 0x7FFE) {
            g_FieldingLogic._0C8++;
        } else {
            g_FieldingLogic._0C8 = 0x7FFF;
        }
        if (g_FieldingLogic._0C8 > 30) {
            g_FieldingLogic._0C6 = -1;
            g_FieldingLogic._0C8 = 0;
        }
    }
    if (g_FieldingLogic._0C4 >= 0) {
        if (g_Ball.ballState == BALL_STATE_THROWN) {
            g_FieldingLogic._0F0 = 0;
        } else if (g_FieldingLogic._0F0 < 0x7FFE) {
            g_FieldingLogic._0F0++;
        } else {
            g_FieldingLogic._0F0 = 0x7FFF;
        }
    } else {
        g_FieldingLogic._0F0 = 0;
    }
    if (g_FieldingLogic._12B) {
        if (g_Ball.fielderWBallIndex < 0) {
            g_FieldingLogic._12B = 0;
        } else if (g_Fielders[g_Ball.fielderWBallIndex]._1F5 >= 0) {
            g_FieldingLogic._12B = 0;
        } else {
            g_FieldingLogic._12B--;
        }
    }
    for (i = 0; i < 9; i++) {
        g_Fielders[i]._192 = 15;
    }
}

// .text:0x00055710 size:0x208 mapped:0x806947A4
void FielderSetUpTagAtBase(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 base = f->_1F5;
    s32 i;

    if (g_FieldingLogic._116 != 0) {
        if (g_Runners[g_FieldingLogic._11B].baseStandingOn >= 0 || g_Runners[g_FieldingLogic._11B].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
            g_FieldingLogic._116 = 0;
            g_FieldingLogic._0EC = 0;
        }
        return;
    }
    if (g_FieldingLogic._125 >= 0) {
        base = g_FieldingLogic._125;
    }
    if (base < 0) {
        return;
    }
    for (i = 3; i >= 0; i--) {
        InMemRunnerType* r = &g_Runners[i];

        if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && r->forceOutCd <= 0 && r->baseRunningTowards == base &&
            r->tagUpInd == TAG_UP_TYPE_NONE && r->baseStandingOn < 0 && r->actionCode != 0) {
            if (r->actionCode == 2) {
                f->_211 = 2;
                f->_212 = 0;
                g_FieldingLogic._116 = 2;
                g_FieldingLogic._0EC = 6;
                g_FieldingLogic._111 = 7;
                g_FieldingLogic._13F = 2;
                f->_213 = i;
                if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0) {
                    RumblePlayer(g_GameLogic.teamFielding, 2);
                }
            } else if (r->actionCode == 3) {
                f->_211 = 1;
                f->_212 = 0;
                g_FieldingLogic._116 = 1;
                g_FieldingLogic._0EC = r->actionFrames_countDown;
                g_FieldingLogic._111 = 6;
                g_FieldingLogic._13F = 1;
                f->_213 = i;
            } else if (r->actionFrames_countDown < 6) {
                g_FieldingLogic._116 = 2;
                g_FieldingLogic._0EC = 6;
            } else {
                g_FieldingLogic._116 = 1;
                g_FieldingLogic._0EC = r->actionFrames_countDown;
            }
            g_FieldingLogic._11B = i;
            return;
        }
    }
}

// .text:0x000555AC size:0x164 mapped:0x80694640
void FielderUpdateBasePathZone(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 lo;
    f32 hi;

    f->_1DE = 0;
    if (f->_008 > 45.0f) {
        return;
    }
    if (f->_008 < -5.0f) {
        return;
    }
    if (f->_000 > 25.0f) {
        return;
    }
    if (f->_000 < -25.0f) {
        return;
    }
    if (f->_008 > g_BaseCoords[1].z) {
        lo = g_BaseCoords[2].z - 2.0f;
        hi = 4.0f + g_BaseCoords[2].z;
        if (f->_000 > 0.0f) {
            if (f->_008 > -f->_000 + lo && f->_008 < -f->_000 + hi) {
                f->_1DE = 2;
            }
        } else if (f->_008 > f->_000 + lo && f->_008 < f->_000 + hi) {
            f->_1DE = 3;
        }
    } else {
        lo = g_BaseCoords[0].z - 4.0f;
        hi = 2.0f + g_BaseCoords[0].z;
        if (f->_000 > 0.0f) {
            if (f->_008 > f->_000 + lo && f->_008 < f->_000 + hi) {
                f->_1DE = 1;
            }
        } else if (f->_008 > -f->_000 + lo && f->_008 < -f->_000 + hi) {
            f->_1DE = 4;
        }
    }
}

// .text:0x00055370 size:0x23C mapped:0x80694404
void FieldersFinalizeMovement(void) {
    InMemFielderType* f;
    s32 i;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        if (!g_d_GameSettings.minigamesEnabled || g_Minigame.minigameRelatedIndex == i) {
            FielderUpdateFacing(i);
            f->_07C = DistToBallPath(f->_000, f->_008);
            if (f->_050 == 0.0f) {
                f->_038 = 0.0f;
                f->_03C = 0.0f;
            } else {
                f->_038 = f->_030 / f->_050;
                f->_03C = f->_034 / f->_050;
            }
            f->_1EA[0] = 0;
            f->_217 = 0;
        }
    }
    FieldersUpdateGround();
    if (g_d_GameSettings.minigamesEnabled) {
        FieldersPushApart();
        return;
    }
    if (g_Ball.fielderWBallIndex >= 0) {
        g_Ball.AtBat_Contact_BallPos.x = g_Fielders[g_Ball.fielderWBallIndex]._000;
        g_Ball.AtBat_Contact_BallPos.y = g_Fielders[g_Ball.fielderWBallIndex]._004;
        g_Ball.AtBat_Contact_BallPos.z = g_Fielders[g_Ball.fielderWBallIndex]._008;
        g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x = g_Ball.AtBat_Contact_BallPos.x;
        g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z = g_Ball.AtBat_Contact_BallPos.z;
        g_Ball.ballDistanceFromHome = dolsqrtf2(g_Ball.AtBat_Contact_BallPos.x * g_Ball.AtBat_Contact_BallPos.x +
                                                g_Ball.AtBat_Contact_BallPos.z * g_Ball.AtBat_Contact_BallPos.z);
    }
}

// .text:0x00054B58 size:0x818 mapped:0x80693BEC
void FielderUpdateFacing(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    InMemRunnerType* r;
    f32 toBall;
    f32 toHome;
    f32 moveDir;
    f32 dx;
    f32 dz;

    if (g_Ball.framesSinceHit < f->_1D2 && fielder != g_Ball.fielderWBallIndex && g_Minigame.GameMode_MiniGame != 5 &&
        g_Minigame.GameMode_MiniGame != 6) {
        return;
    }
    if (f->_1E3 == 2 || f->_1E3 == 3 || f->_1E3 == 4 || f->_1E3 == 7 || f->_1E3 == 8) {
        return;
    }
    if (f->_1FD[1]) {
        return;
    }
    if (f->_1FD[0] && f->_1F9 == 0) {
        if (f->_211) {
            dx = g_BaseCoords[(f->_214 + 3) & 3].x - g_BaseCoords[f->_214].x;
            dz = g_BaseCoords[(f->_214 + 3) & 3].z - g_BaseCoords[f->_214].z;
            f->_048 = atan2(dz, dx);
            return;
        }
        if (g_FieldingLogic._0E8 >= 0 && f->_1AA <= 1) {
            r = &g_Runners[g_FieldingLogic._0E8];
            f->_048 = atan2(r->position.z - f->_008, r->position.x - f->_000);
        }
        return;
    }

    toBall = atan2(g_Ball.AtBat_Contact_BallPos.z - f->_008, g_Ball.AtBat_Contact_BallPos.x - f->_000);
    if (g_Ball.warioWaluGarlicIsActive) {
        dz = g_Ball.warioStarHitCoords[2].z - f->_008;
        dx = g_Ball.warioStarHitCoords[2].x - f->_000;
        if (dolsqrtf2(dx * dx + dz * dz) < f->_080) {
            toBall = atan2(dz, dx);
        }
    }
    toHome = atan2(g_BaseCoords[4].z - f->_008, g_BaseCoords[4].x - f->_000);
    if (f->_050 >= 0.01f) {
        if (f->_030 == 0.0f && f->_034 == 0.0f) {
            moveDir = f->_048;
        } else {
            moveDir = atan2(f->_034, f->_030);
        }
    } else {
        moveDir = f->_048;
    }

    if (f->_1FA) {
        if (f->_178 == g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamFielding]) {
            f->_048 = toHome;
            return;
        }
        f->_048 = atan2(lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam].z - f->_008,
                        lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam].x - f->_000);
        return;
    }
    if (f->_210) {
        f->_048 = shortAngleToRad_Capped(f->_1C2 + 0x800);
        return;
    }
    if (f->_252 == 3 || f->_25A == 2) {
        f->_048 = f->_140;
        return;
    }
    if (f->_252 == 4 && f->_25C) {
        f->_048 = f->_140;
        return;
    }
    if (f->_25E) {
        f->_048 = f->_144;
        f->_1FC = 1;
        return;
    }
    if (f->_205 == 1 || f->_205 == 3 || f->_205 == 4) {
        f->_048 = atan2(f->_034, f->_030);
        f->_1FC = 1;
        return;
    }
    if (f->_205 == 2 || f->_205 == 5 || f->_205 == 6) {
        f->_048 = NormalizeAngleRad(3.1415927f + atan2(-f->_144, -f->_140));
        f->_1FC = 1;
        return;
    }
    if (f->_207) {
        f->_048 = NormalizeAngleRad(atan2(-f->_144, -f->_140));
        f->_1FC = 1;
        return;
    }
    if (f->_203) {
        f->_048 = moveDir;
        f->_1FC = 1;
        return;
    }
    if (f->_1ED) {
        if (f->_1F9) {
            goto faceTarget;
        }
        if (f->_255 == 1) {
            f->_048 = atan2(-f->_244, -f->_240);
            f->_1FC = 1;
            return;
        }
        if (f->_1EE == 0) {
            f->_048 = moveDir;
        }
        return;
    }
    if (g_Minigame.GameMode_MiniGame == 5 && g_Minigame._1B34[g_Minigame.minigameControlStruct._28[fielder - 2]] >= 0) {
        f->_048 = atan2(f->_114 - f->_008, f->_10C - f->_000);
        f->_1F2 = 0;
        return;
    }
    if (f->_1F9) {
    faceTarget:
        if (g_Ball.ballState == BALL_STATE_HELD) {
            if (f->_1F9 == 2) {
                f->_048 = atan2(f->_114 - f->_008, f->_10C - f->_000);
            } else if (g_Pitcher.pickOffLoc < 1 || g_Pitcher.pickOffLoc > 3) {
                f->_048 = atan2(f->_114 - f->_008, f->_10C - f->_000);
            }
        }
        f->_1F2 = 0;
        return;
    }
    if (g_Strikes.outs >= 3 && f->_050 && g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
        f->_048 = atan2(lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam].z - f->_008,
                        lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam].x - f->_000);
        return;
    }
    if (f->_256 == 1) {
        f->_048 = toBall;
        return;
    }
    if (f->_1A0 != 0 && (f->_050 >= 0.01f || f->_1A0 >= 3)) {
        f->_048 = moveDir;
        return;
    }
    if (g_Ball.fielderWBallIndex == fielder) {
        if (f->_1F8 >= 2) {
            f->_048 = toHome;
            return;
        }
        FielderFacePlayWithBall(fielder);
        return;
    }
    if (g_Minigame.GameMode_MiniGame == 5 || g_Minigame.GameMode_MiniGame == 6) {
        f->_048 = toHome;
        return;
    }
    if (g_Ball.ballState == BALL_STATE_HELD || g_Ball.ballState == BALL_STATE_THROWN) {
        if (fielder >= 6) {
            f->_048 = toHome;
            return;
        }
        f->_048 = toBall;
        return;
    }
    f->_048 = toBall;
}

// .text:0x00054900 size:0x258 mapped:0x80693994
void FielderFacePlayWithBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 runners = g_RunningLogic._04;
    f32 x;
    f32 z;

    if (f->_1F5 >= 0) {
        x = g_BaseCoords[4].x;
        z = g_BaseCoords[4].z;
    } else {
        if (g_RunningLogic._10 == 0) {
            f->_04C = f->_048;
            f->_1F2 = 1;
            return;
        }
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT) {
            runners &= 0xFFF0;
        }
        switch (runners) {
        case 0x1:
            x = g_BaseCoords[1].x;
            z = g_BaseCoords[1].z;
            break;
        case 0x10:
            x = 0.7f * g_BaseCoords[2].x + 0.3f * g_BaseCoords[1].x;
            z = 0.7f * g_BaseCoords[2].z + 0.3f * g_BaseCoords[1].z;
            break;
        case 0x100:
            x = 0.7f * g_BaseCoords[3].x + 0.3f * g_BaseCoords[2].x;
            z = 0.7f * g_BaseCoords[3].z + 0.3f * g_BaseCoords[2].z;
            break;
        case 0x11:
            x = 0.5f * (g_BaseCoords[1].x + g_BaseCoords[2].x);
            z = 0.5f * (g_BaseCoords[1].z + g_BaseCoords[2].z);
            break;
        case 0x110:
            x = 0.5f * (g_BaseCoords[2].x + g_BaseCoords[3].x);
            z = 0.5f * (g_BaseCoords[2].z + g_BaseCoords[3].z);
            break;
        case 0x111:
            x = 0.3f * g_BaseCoords[3].x + 0.7f * g_BaseCoords[2].x;
            z = 0.3f * g_BaseCoords[3].z + 0.7f * g_BaseCoords[2].z;
            break;
        case 0x101:
            x = g_BaseCoords[4].x;
            z = g_BaseCoords[4].z;
            break;
        default:
            x = g_BaseCoords[0].x;
            z = g_BaseCoords[0].z;
            break;
        }
    }
    f->_048 = atan2(z - f->_008, x - f->_000);
}

// .text:0x000544B8 size:0x448 mapped:0x8069354C
static inline SND_VOICEID playStadiumSound(s32 stadium, s32 sound) {
    SND_VOICEID voice;
    u8 vol;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        vol = lbl_3_data_84B8[sound][0];
    } else {
        vol = lbl_3_data_8404[stadium][sound][0];
    }
    voice = sndFXStartEx(lbl_3_data_81DC[stadium] + sound, vol, 63, 0);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        vol = lbl_3_data_84B8[sound][1];
    } else {
        vol = lbl_3_data_8404[stadium][sound][1];
    }
    sndFXCtrl(voice, 91, vol);
    return voice;
}

void FieldersUpdateGround(void) {
    InMemFielderType* f;
    u32 kind;
    s32 type;
    s32 i;
    VecSrcDst ray;
    CollisionStruct hit;
    VecXYZ pos;
    VecXYZ prev;
    f32 h;
    f32 v;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        if (g_d_GameSettings.minigamesEnabled && g_Minigame.minigameRelatedIndex != i) {
            continue;
        }
        if ((g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) && f->_0B8 > 6.5f &&
            g_Ball.totalFramesAtPlay > 1 && g_Ball.totalFramesAtPlay < 0x7FFF && i % 3 != g_Ball.totalFramesAtPlay % 3) {
            f->_00C = f->_010;
            type = f->_1E5[1];
        } else {
            ray.src.x = f->_000;
            ray.src.y = -1.0f;
            ray.src.z = f->_008;
            ray.dst.x = f->_000;
            ray.dst.y = 1.0f;
            ray.dst.z = f->_008;
            type = checkCollision(&ray, &hit, 0, 0);
            if (type == 0) {
                f->_00C = 0.0f;
            } else {
                f->_00C = -hit.position.y;
            }
            kind = type & 0x7F;
            if (kind == 10) {
                pos.x = f->_000;
                pos.y = f->_00C;
                pos.z = f->_008;
                prev.x = f->_0D4;
                prev.y = f->_00C;
                prev.z = f->_0D8;
                if (ContactTestPlayer(i, &pos, &prev) >= 2) {
                    if (g_d_GameSettings.StadiumID == STADIUM_ID_PEACH_GARDEN) {
                        playStadiumSound(4, 7);
                    } else if (g_d_GameSettings.StadiumID == STADIUM_ID_DK_JUNGLE) {
                        playStadiumSound(5, 12);
                    }
                }
            } else {
                ClearContactSlot(i);
            }
            if (kind == 9) {
                TrySpawnGroundPuff(i + 1);
            }
            f->_010 = f->_00C;
        }
        if (f->_203) {
            f->_00C += f->_15C;
        }
        if (f->_205) {
            f->_00C = f->_148;
        }
        if (f->_207) {
            f->_00C = f->_148;
        }
        if (f->_252 == 4) {
            f->_00C = f->_148;
            if (f->_25C) {
                f->_25E = 1;
            } else {
                f->_25E = 2;
            }
        } else if (f->_25E != 0) {
            if (f->_25E == 2) {
                f->_25E = 3;
                f->_14C = 0.0f;
                f->_25D = 0;
                h = f->_148;
                v = 0.5f * f->_164;
                do {
                    v -= lbl_3_data_4930[11];
                    h += v;
                    f->_25D++;
                } while (!(h < 0.0f));
                getComponentsFromSAng(f->_180, &f->_150, &f->_158);
                f->_150 *= -lbl_3_data_4930[13];
                f->_158 *= -lbl_3_data_4930[13];
            } else if (f->_25E == 3) {
                f->_25D--;
                f->_14C -= lbl_3_data_4930[11];
                f->_148 += f->_14C;
                if (f->_148 < 0.0f) {
                    f->_148 = 0.0f;
                    f->_25E = 4;
                    f->_25F = lbl_3_data_49DC[4];
                }
            }
            f->_00C = f->_148;
        }
        f->_1E5[1] = type;
    }
}

// .text:0x00053F48 size:0x570 mapped:0x80692FDC
void FieldersPushApart(void) {
    s32 i;
    s32 j;
    InMemFielderType* a;
    InMemFielderType* b;
    s32 pi;
    s32 pj;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 dist;
    f32 t;
    f32 mx;
    f32 mz;
    f32 nx;
    f32 nz;
    f32 len;
    struct _VecXYZ pos;

    for (i = 0; i < 8; i++) {
        a = &g_Fielders[i];
        if (a->_178 < 0) {
            continue;
        }
        for (j = i + 1; j < 9; j++) {
            b = &g_Fielders[j];
            if (b->_178 < 0) {
                continue;
            }
            dx = b->_000 - a->_000;
            dz = b->_008 - a->_008;
            dx2 = dx * dx;
            dz2 = dz * dz;
            dist = dolsqrtf2(dx2 + dz2);
            if (!(dist < lbl_3_data_476C[a->_1C9] + lbl_3_data_476C[b->_1C9])) {
                continue;
            }
            t = lbl_3_data_476C[a->_1C9] / (lbl_3_data_476C[a->_1C9] + lbl_3_data_476C[b->_1C9]);
            mx = t * (b->_000 - a->_000) + a->_000;
            mz = t * (b->_008 - a->_008) + a->_008;
            nx = mx - a->_000;
            nz = mz - a->_008;
            len = dolsqrtf2(nx * nx + nz * nz);
            if (!(len > 0.0f)) {
                continue;
            }
            nx /= len;
            nz /= len;
            if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
                pi = g_Minigame.minigameControlStruct._28[i - 2];
                pj = g_Minigame.minigameControlStruct._28[j - 2];
                if (g_Minigame.starDashStunType[pi] != 0 || g_Minigame.starDashStunType[pj] != 0) {
                    continue;
                }
                if (pi == g_Minigame._1D6D) {
                    g_Minigame.starDashStunType[pj] = 1;
                    g_Minigame._1CB8[pj].x = b->_000 - a->_000;
                    g_Minigame._1CB8[pj].z = b->_008 - a->_008;
                    StarDashStealStars(pi, pj);
                    continue;
                }
                if (pj == g_Minigame._1D6D) {
                    g_Minigame.starDashStunType[pi] = 1;
                    g_Minigame._1CB8[pi].x = a->_000 - b->_000;
                    g_Minigame._1CB8[pi].z = a->_008 - b->_008;
                    StarDashStealStars(pj, pi);
                    continue;
                }
            }
            if (a->_050 <= 0.0f) {
                b->_000 = nx * (lbl_3_data_476C[a->_1C9] + lbl_3_data_476C[b->_1C9]) + a->_000;
                b->_008 = nz * (lbl_3_data_476C[a->_1C9] + lbl_3_data_476C[b->_1C9]) + a->_008;
            } else if (b->_050 <= 0.0f) {
                a->_000 = b->_000 - nx * (lbl_3_data_476C[a->_1C9] + lbl_3_data_476C[b->_1C9]);
                a->_008 = b->_008 - nz * (lbl_3_data_476C[a->_1C9] + lbl_3_data_476C[b->_1C9]);
            } else {
                a->_000 = mx - nx * lbl_3_data_476C[a->_1C9];
                a->_008 = mz - nz * lbl_3_data_476C[a->_1C9];
                b->_000 = nx * lbl_3_data_476C[b->_1C9] + mx;
                b->_008 = nz * lbl_3_data_476C[b->_1C9] + mz;
            }
            if (FielderCheckWallCollision(i, &pos)) {
                a->_000 = a->_0D4;
                a->_008 = a->_0D8;
            }
            if (FielderCheckWallCollision(j, &pos)) {
                b->_000 = b->_0D4;
                b->_008 = b->_0D8;
            }
        }
    }
}

// .text:0x00053EE8 size:0x60 mapped:0x80692F7C
void FielderSetStandStillState(s32 fielder) {
    FielderSetState(fielder, FIELDER_ACTION_HOLD_POSITION);
}

// .text:0x0005372C size:0x7BC mapped:0x806927C0
void FielderUpdateBaseCover(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 dist;
    s32 i;

    if (f->_18C >= 0 && f->_18C <= 3) {
        dx = g_BaseCoords[f->_18C].x - f->_000;
        dz = g_BaseCoords[f->_18C].z - f->_008;
        dx2 = dx * dx;
        dz2 = dz * dz;
        dist = dolsqrtf2(dx2 + dz2);
        if (lbl_3_data_4780[f->_1C9] > dist) {
            g_FieldingLogic._101[f->_18C] = 1;
            f->_1F5 = f->_18C;
            if (fielder == 0 && f->_1D8[0] == 1) {
                f->_1D8[0] = 0;
            }
        }
        if (g_Ball.fielderWBallIndex == fielder) {
            s16 other = g_FieldingLogic._0D0[f->_18C];

            if (other != fielder && other >= 0 && g_FieldingLogic._101[f->_18C] != 0) {
                ReleaseFielderAssignment(fielder);
            }
        }
    } else if (g_Ball.fielderWBallIndex == fielder) {
        for (i = 0; i < 4; i++) {
            dx = g_BaseCoords[i].x - f->_000;
            dz = g_BaseCoords[i].z - f->_008;
            dx2 = dx * dx;
            dz2 = dz * dz;
            dist = dolsqrtf2(dx2 + dz2);
            if (lbl_3_data_4780[f->_1C9] > dist) {
                ReleaseFielderAssignment(g_FieldingLogic._0D0[i]);
                f->_18C = i;
                g_FieldingLogic._0D0[i] = fielder;
                f->_1D7 = 1;
                g_FieldingLogic._101[i] = 1;
                break;
            }
        }
    }
    if (f->_1F5 >= 0) {
        dx = g_BaseCoords[f->_1F5].x - f->_000;
        dz = g_BaseCoords[f->_1F5].z - f->_008;
        dx2 = dx * dx;
        dz2 = dz * dz;
        dist = dolsqrtf2(dx2 + dz2);
        if (g_Ball.fielderWBallIndex == fielder) {
            if (0.4f + lbl_3_data_4780[f->_1C9] < dist) {
                f->_1F5 = -1;
            }
        } else if (0.8f + lbl_3_data_4780[f->_1C9] < dist) {
            f->_1F5 = -1;
        }
    }
    if (f->_203 != 0) {
        f->_1F5 = -1;
    }
    if (f->_1F5 < 0) {
        for (i = 0; i < 4; i++) {
            if (g_FieldingLogic._0D0[i] == fielder) {
                g_FieldingLogic._101[i] = 0;
                break;
            }
        }
    }
}

// .text:0x00053130 size:0x5FC mapped:0x806921C4
s32 FielderIsMovementBlocked(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    ModelActorAC8* actor = gModelSystem.actors[9];
    s32 idx;

    if (g_d_GameSettings.minigamesEnabled) {
        idx = g_Minigame.minigameControlStruct._28[fielder - 2];
        actor = gModelSystem.actors[idx];
    }
    if (f->_1D3 == FIELDER_ACTION_STOP_FOR_NEW_ROLE && actor != NULL && actor->_62 >= 17 && actor->_62 <= 28) {
        return 2;
    }
    if (f->_20F) {
        FielderUpdateBobbleSpin(fielder);
        return 2;
    }
    if (f->_210) {
        FielderUpdateKnockback(fielder);
        return 2;
    }
    if (f->_211) {
        FielderUpdateBodyCheckHit(fielder);
        return 2;
    }
    if (f->_252 == 0 && f->_25B != 0) {
        if (f->_25A == 2 && f->_1ED != 0) {
            return 2;
        }
        f->_25B = 0;
    } else if (f->_25A == 2 && f->_1ED != 0) {
        return 2;
    }
    if (f->_252 == 0 && f->_262 != 0) {
        FielderUpdateDiveSlide(fielder);
        return 2;
    }
    if (g_Ball._1BDF) {
        return 2;
    }
    if (f->_25E >= 3) {
        if (f->_25E == 3) {
            f->_150 *= lbl_3_data_4930[14];
            f->_158 *= lbl_3_data_4930[14];
            f->_000 += f->_150;
            f->_008 += f->_158;
            f->_014 = f->_000;
            f->_01C = f->_008;
            f->_1F0 = 1;
        } else if (f->_25E == 4) {
            f->_050 = 0.0f;
            f->_25F--;
            if (f->_25F == 0) {
                f->_25E = 0;
            }
        }
        return 1;
    }
    if (f->_205) {
        FielderUpdateWallState(fielder);
        return 1;
    }
    if (f->_207) {
        FielderUpdateWallSplat(fielder);
        return 1;
    }
    if (f->_203) {
        FielderUpdateDive(fielder);
        return 1;
    }
    if (f->_1EE) {
        return 2;
    }
    if (f->_1EF) {
        return 2;
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC) {
        if (g_Minigame._1C9A_arr[idx]) {
            return 2;
        }
    } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH &&
               (g_Minigame.starDashStunType[idx] == 1 || g_Minigame.starDashStunType[idx] == 2)) {
        return 2;
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
        return 0;
    }
    return g_Ball.framesSinceHit < f->_1D2;
}

// .text:0x000530EC size:0x44 mapped:0x80692180
void FielderStopMoving(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    g_Fielders[fielder]._014 = f->_000;
    g_Fielders[fielder]._018 = f->_004;
    g_Fielders[fielder]._01C = f->_008;
    g_Fielders[fielder]._030 = 0.0f;
    g_Fielders[fielder]._034 = 0.0f;
    g_Fielders[fielder]._050 = 0.0f;
    g_Fielders[fielder]._068 = 0.0f;
}

// .text:0x00052F4C size:0x1A0 mapped:0x80691FE0
void SetFielderTarget(s32 fielder, f32 x, f32 z) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dx;
    f32 dz;

    f->_014 = x;
    f->_01C = z;
    dx = x - f->_000;
    dz = z - f->_008;
    if (dx == 0.0f && dz == 0.0f) {
        f->_050 = 0.0f;
        f->_068 = 0.0f;
    } else {
        f->_064 = atan2(dz, dx);
        f->_068 = dolsqrtf2(dx * dx + dz * dz);
    }
    f->_1D9 = 1;
}

// .text:0x000526DC size:0x870 mapped:0x80691770
void FielderMoveStep(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    struct _VecXYZ pos;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 speed;

    if (f->_1ED != 0) {
        f->_1E3 = 1;
        return;
    }
    if (f->_1FD[0] != 0) {
        f->_1E3 = 1;
        return;
    }
    if (f->_252 != 0) {
        FielderStepCatchAction(fielder);
        f->_1A2 = 0;
        return;
    }
    if (f->_068 > 0.0f) {
        s32 angle = radToShortAngle(f->_064);
        s32 facing = radToShortAngle(f->_0BC[0]);
        AngleDiff(angle, facing);
        if (!g_d_GameSettings.minigamesEnabled || f->_1C5 == 0) {
            if (f->_1C5 != 0 && (f->_1D3 == FIELDER_ACTION_AWAIT_REACTION || f->_1D3 == FIELDER_ACTION_AWAIT_REACTION_18) && (f->_1DC == 4 || f->_1DC == 5)) {
                f->_1E3 = 0;
                goto speed_by_step;
            }
            if (fielder == g_Ball.fielderWBallIndex && g_FieldingLogic._0DE >= 0 &&
                (g_FieldingLogic._111 == 2 || g_FieldingLogic._111 == 3 || g_FieldingLogic._111 == 4) &&
                g_FieldingLogic._112 == 1) {
                f->_1E3 = 0;
                dx = g_Runners[g_FieldingLogic._0DE].position.x - f->_000;
                dz = g_Runners[g_FieldingLogic._0DE].position.z - f->_008;
                speed = dolsqrtf2(dx * dx + dz * dz) - 1.2f;
                if (g_FieldingLogic._111 == 4) {
                    speed *= 0.5f;
                    if (g_FieldingLogic._0EC > 0) {
                        speed /= g_FieldingLogic._0EC;
                    }
                    f->_050 = speed;
                } else {
                    if (speed < 0.0f) {
                        speed = 0.0f;
                    }
                    if (g_FieldingLogic._0EC > 0) {
                        f->_050 = speed / g_FieldingLogic._0EC;
                    } else {
                        f->_050 = speed;
                    }
                }
                goto clamp;
            }
        }
        if (g_FieldingLogic._0F8[fielder] == 11 && f->_1D6 >= 1 && f->_1D6 <= 9) {
            if (f->_050 < 0.01f) {
                f->_1E3 = 0;
                f->_1E4 = 0;
                f->_1A2 = 0;
            } else {
                if (f->_1A2 > 45) {
                    f->_1A2 = 45;
                }
                if (f->_1A2 != 0) {
                    f->_1A2--;
                }
            }
        } else {
            f->_1E3 = 0;
            f->_1E4 = 0;
            if (f->_1A2 < 0x7FFE) {
                f->_1A2++;
            } else {
                f->_1A2 = 0x7FFF;
            }
        }
    } else {
        f->_1E3 = 1;
        if (f->_1A2 > 45) {
            f->_1A2 = 45;
        }
        if (f->_1A2 != 0) {
            f->_1A2--;
        }
    }
speed_by_step:
    switch (f->_1D6) {
    case 0:
        FielderUpdateRunSpeed(fielder);
        break;
    case 1:
    case 5:
        f->_050 -= 0.0005f;
        break;
    case 2:
    case 6:
        f->_050 -= 0.001f;
        break;
    case 3:
    case 7:
        f->_050 -= 0.002f;
        break;
    case 4:
    case 8:
        f->_050 -= 0.003f;
        break;
    case 9:
        f->_050 = 0.0f;
        break;
    case 10:
        f->_050 = 0.07f;
        break;
    case 11:
        f->_050 = 0.1f;
        break;
    case 12:
        f->_050 = 0.03f;
        break;
    case 13:
        f->_050 = 0.25f;
        break;
    }
clamp:
    if (f->_1D6 < 5 && f->_1D6 >= 1 && f->_050 < 0.03f) {
        f->_050 = 0.03f;
    }
    if (f->_050 <= 0.0f) {
        f->_050 = 0.0f;
    }
    f->_068 -= f->_050;
    dx = f->_000 - f->_014;
    dz = f->_008 - f->_01C;
    dx2 = dx * dx;
    dz2 = dz * dz;
    if (dolsqrtf2(dx2 + dz2) < f->_050) {
        f->_068 = -1.0f;
    }
    if (!(f->_050 <= 0.0f)) {
        if (f->_068 < 0.0f) {
            f->_068 = 0.0f;
            f->_030 = f->_014 - f->_000;
            f->_034 = f->_01C - f->_008;
            if (FielderCheckWallCollision(fielder, &pos) == 0) {
                if (f->_1D6 >= 1 && f->_1D6 <= 8) {
                    f->_014 = f->_000;
                    f->_01C = f->_008;
                } else {
                    f->_000 = f->_014;
                    f->_008 = f->_01C;
                }
            }
            FielderStopMoving(fielder);
        } else {
            f->_030 = f->_050 * (f32)cos(f->_064);
            f->_034 = f->_050 * (f32)sin(f->_064);
            if (FielderCheckWallCollision(fielder, &pos)) {
                FielderStopMoving(fielder);
            } else {
                f->_000 += f->_030;
                f->_008 += f->_034;
                f->_064 = atan2(f->_01C - f->_008, f->_014 - f->_000);
            }
        }
    }
    if (f->_050 == 0.0f && f->_1E4 == 0) {
        f->_1E3 = 1;
    }
    f->_1F0 = 1;
}

// .text:0x00052560 size:0x17C mapped:0x806915F4
int FielderFramesToReach(s32 fielder, f32 x, f32 z) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dist;
    f32 speed;
    s32 extra;

    if (x == f->_000 && z == f->_008) {
        return 1;
    }
    dist = dolsqrtf2(SQ(x - f->_000) + SQ(z - f->_008));
    extra = f->_1D1 / 2;
    if (f->_058 == 0.0f) {
        speed = 1.0f;
    } else {
        speed = f->_058;
    }
    return extra + (s32)(dist / speed);
}

// .text:0x000522E0 size:0x280 mapped:0x80691374
void FielderPredictReachPosition(s32 fielder, s32 frames, f32 dx, f32 dz, f32* x, f32* z, f32* dist) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 total = 0.0f;
    f32 speed = f->_050;
    f32 len;
    f32 nx;
    f32 nz;
    s16 angle;
    s32 i;

    if (dx == 0.0f && dz == 0.0f) {
        *x = f->_000;
        *z = f->_008;
        *dist = 0.0f;
        return;
    }
    len = dolsqrtf2(dx * dx + dz * dz);
    nx = dx / len;
    nz = dz / len;
    angle = Atan2Angle(nx, nz);
    if (!(f->_050 < 0.05f) && f->_19A >= 0 && AngleDiff(angle, f->_19A) > 0x2A8) {
        speed = 0.0f;
    }
    for (i = 0; i <= f->_1D1; i++) {
        speed += f->_05C;
        if (speed > f->_058) {
            total += f->_058;
            break;
        }
        total += speed;
    }
    frames -= i + 1;
    total = f->_058 * frames + total;
    *dist = total;
    *x = nx * total + f->_000;
    *z = nz * total + f->_008;
}

// .text:0x00052084 size:0x25C mapped:0x80691118
f32 FielderDistToMovementPath(s32 fielder, f32 x, f32 z) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dx;
    f32 dz;
    f32 proj;
    f32 d2;

    if (f->_050 < 0.01f) {
        f32 az;
        f32 ax;
        f32 ax2;
        f32 az2;
        ax = f->_000 - x;
        az = f->_008 - z;
        ax2 = ax * ax;
        az2 = az * az;
        return dolsqrtf2(ax2 + az2);
    }
    dz = z - f->_008;
    dx = x - f->_000;
    proj = f->_038 * dx + f->_03C * dz;
    d2 = dx * dx + dz * dz - proj * proj;
    if (d2 < 0.0f) {
        return 0.0f;
    }
    return dolsqrtf2(d2);
}

// .text:0x00051DF0 size:0x294 mapped:0x80690E84
u8 GetFieldZone(f32 x, f32 z) {
    f32 xx;
    f32 dz;
    f32 dist;

    if (x - z + 40.0f > 0.0f && -x - z + 40.0f > 0.0f) {
        return 0;
    }
    if (dolsqrtf2(SQ(z) + SQ(x)) < 38.8f) {
        return 1;
    }
    dist = dolsqrtf2(SQ(z - 18.4f) + SQ(x));
    if (dist < 28.0f) {
        return 1;
    }
    if (dist < 37.0f) {
        return 2;
    }
    if (dist < 43.0f) {
        return 3;
    }
    return 4;
}

// .text:0x00051798 size:0x658 mapped:0x8069082C
BOOL FielderCheckWallCollision(s32 fielder, struct _VecXYZ* delta) {
    InMemFielderType* f = &g_Fielders[fielder];
    VecSrcDst ray;
    CollisionStruct hit;
    u32 type;
    f32 ox;
    f32 oz;
    f32 dirX;
    f32 dirZ;
    f32 nx;
    f32 nz;
    f32 len;
    f32 reach;
    f32 dist;
    f32 ang;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;

    if (f->_050 == 0.0f) {
        return 0;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
        u32 ret = ToyFieldCheckInfieldBoundary(fielder, delta);
        if (ret != 0) {
            return ret;
        }
    }
    if (!g_d_GameSettings.minigamesEnabled && f->_0A8[0] < 70.0f && !IsFoulGround(f->_000, f->_008)) {
        return 0;
    }
    if (f->_1FB != 0) {
        return 0;
    }
    if (IsFoulGround(f->_000, f->_008) || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH ||
        g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        ray.src.x = ray.dst.x = f->_000 + f->_030;
        ray.src.z = ray.dst.z = f->_008 + f->_034;
        ray.src.y = -5.0f;
        ray.dst.y = 10.0f;
        type = checkCollision(&ray, &hit, 0, 0) & 0x7F;
        if (!(type != 2 && type != 3 && type != 7 && type != 8 && type != 5)) {
            return 1;
        }
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH && StarDashFielderBlockedByObject(fielder)) {
            memcpy(delta, f, sizeof(VecXYZ));
            return 1;
        }
    }
    dirX = f->_030 / f->_050;
    dirZ = f->_034 / f->_050;
    ray.src.x = f->_000;
    ray.src.y = -0.5f;
    ray.src.z = f->_008;
    ray.dst.y = -0.5f;
    ray.dst.x = f->_000 + dirX;
    ray.dst.z = f->_008 + dirZ;
    type = checkCollision(&ray, &hit, 0, 0) & 0x7F;
    if (type != 2 && type != 5) {
        return 0;
    }
    len = dolsqrtf2(hit.normal.x * hit.normal.x + hit.normal.z * hit.normal.z);
    nx = hit.normal.x / len;
    nz = hit.normal.z / len;
    ox = nx * lbl_3_data_476C[f->_1C9];
    oz = nz * lbl_3_data_476C[f->_1C9];
    ang = game_atan2(-ox, -oz);
    reach = lbl_3_data_476C[f->_1C9] / (f32)cos(NormalizeAngleRad(ang - game_atan2(dirX, dirZ)));
    if (f->_25A == 2) {
        reach = lbl_3_data_7F10[f->_17A];
    }
    dx = f->_000 - hit.position.x;
    dz = f->_008 - hit.position.z;
    dx2 = dx * dx;
    dz2 = dz * dz;
    dist = dolsqrtf2(dx2 + dz2);
    if (dist < reach) {
        ray.dst.x = f->_000 + f->_030;
        ray.dst.z = f->_008 + f->_034;
        ray.src.x = ray.dst.x + 3.0f * nx;
        ray.src.z = ray.dst.z + 3.0f * nz;
        ray.dst.x = ray.dst.x - 3.0f * nx;
        ray.dst.z = ray.dst.z - 3.0f * nz;
        type = checkCollision(&ray, &hit, 1, 0);
        if (type != 0) {
            delta->x = ox * lbl_3_data_476C[f->_1C9] + hit.position.x;
            delta->z = oz * lbl_3_data_476C[f->_1C9] + hit.position.z;
            return 2;
        }
        return 1;
    }
    return 0;
}

// .text:0x0005164C size:0x14C mapped:0x806906E0
s32 ToyFieldCheckInfieldBoundary(s32 fielder, struct _VecXYZ* out) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 ret = 0;
    f32 x = f->_000 + f->_030;
    f32 z = f->_008 + f->_034;
    f32 h;
    f32 t;
    f32 c;
    f32 d;
    f32 nx;

    if (x > 0.0f) {
        if (x > z) {
            ret = 2;
            h = 0.5f * (x - z);
            x = z + h;
            z = x;
        }
    } else if (-x > z) {
        ret = 2;
        h = 0.5f * (-x - z);
        z = z + h;
        x = -z;
    }
    c = g_BaseCoords[2].z;
    d = z - c;
    if (!(d > x) && !(d > (nx = -x))) {
        if (x > 0.0f) {
            t = c - z;
            ret = 2;
            h = 0.5f * (x - t);
            x = t + h;
            z = -x + c;
        } else {
            t = c - z;
            ret = 2;
            h = 0.5f * (nx - t);
            x = -t - h;
            z = x + c;
        }
    }
    if (z <= g_BaseCoords[2].x) {
        return 1;
    }
    out->x = x;
    out->z = z;
    return ret;
}

// .text:0x00051220 size:0x42C mapped:0x806902B4
void FieldingUpdateTapDashBoost(void) {
    f32 ratio;

    if (g_FieldingLogic._070->_1A != 0) {
        if (g_FieldingLogic._070->_0C < 0x7FFE) {
            g_FieldingLogic._070->_0C++;
        } else {
            g_FieldingLogic._070->_0C = 0x7FFF;
        }
        if (g_FieldingLogic._070->_0E < 0x7FFE) {
            g_FieldingLogic._070->_0E++;
        } else {
            g_FieldingLogic._070->_0E = 0x7FFF;
        }
        g_FieldingLogic._070->_12++;
        if (g_FieldingLogic._070->_1A == 4 || g_FieldingLogic._070->_1A == 3) {
            g_FieldingLogic._070->_18--;
            if (g_FieldingLogic._070->_18 == 0) {
                g_FieldingLogic._070->_1A = 0;
                g_FieldingLogic._070->_0C = -1;
                g_FieldingLogic._070->_0E = -1;
                g_FieldingLogic._070->_14 = -1;
                g_FieldingLogic._070->_08 = 1.0f;
                return;
            }
            g_FieldingLogic._070->_08 = (g_FieldingLogic._070->_08 - 1.0f) * (1.0f - 1.0f / g_FieldingLogic._070->_18);
            g_FieldingLogic._070->_08 += 1.0f;
            return;
        }
        if (g_FieldingLogic._070->_0C == 1) {
            g_FieldingLogic._070->_16++;
            g_FieldingLogic._070->_10 += lbl_3_data_4B9C[0];
            if (g_FieldingLogic._070->_10 >= lbl_3_data_4B9C[1]) {
                g_FieldingLogic._070->_10 = lbl_3_data_4B9C[1];
                g_FieldingLogic._070->_1A = 2;
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE || g_Practice.practiceType_2 == PRACTICE_TYPE_FIELDING ||
                    g_Practice.practiceLevel == 2) {
                    g_Practice._1CB = 1;
                }
            }
        } else if (g_FieldingLogic._070->_0C >= lbl_3_data_4B9C[2]) {
            InMemFielderType* f = &g_Fielders[g_FieldingLogic._070->_14];

            if (f->_19E == -1) {
                g_FieldingLogic._070->_1A = 4;
                g_FieldingLogic._070->_18 = lbl_3_data_4B9C[4];
                g_FieldingLogic._070->_00 = f->_038;
                g_FieldingLogic._070->_04 = f->_03C;
                return;
            }
            g_FieldingLogic._070->_1A = 3;
            g_FieldingLogic._070->_18 = lbl_3_data_4B9C[5];
            return;
        }
        ratio = (f32)g_FieldingLogic._070->_10 / lbl_3_data_4B9C[1];
        g_FieldingLogic._070->_08 = ratio * lbl_3_data_4B98 + 1.0f;
        return;
    }
    if (g_FieldingLogic._070->_0C >= 0) {
        if (g_FieldingLogic._070->_0E < 0) {
            g_FieldingLogic._070->_0E = 0;
            g_FieldingLogic._070->_10 = 0;
            g_FieldingLogic._070->_14 = -1;
            g_FieldingLogic._070->_16 = 0;
        }
        if (g_FieldingLogic._070->_0C < 0x7FFE) {
            g_FieldingLogic._070->_0C++;
        } else {
            g_FieldingLogic._070->_0C = 0x7FFF;
        }
        if (g_FieldingLogic._070->_0E < 0x7FFE) {
            g_FieldingLogic._070->_0E++;
        } else {
            g_FieldingLogic._070->_0E = 0x7FFF;
        }
        if (g_FieldingLogic._070->_0C >= lbl_3_data_4B9C[2]) {
            g_FieldingLogic._070->_0C = -1;
            g_FieldingLogic._070->_0E = -1;
            g_FieldingLogic._070->_14 = -1;
            return;
        }
        if (g_FieldingLogic._070->_0C == 1) {
            g_FieldingLogic._070->_16++;
        }
        if (g_FieldingLogic._070->_16 >= lbl_3_data_4B9C[3]) {
            if (g_d_GameSettings.minigamesEnabled) {
                g_FieldingLogic._070->_14 = g_Minigame.minigameRelatedIndex;
            } else {
                g_FieldingLogic._070->_14 = g_FieldingLogic._0B0;
            }
            g_FieldingLogic._070->_12 = 0;
            g_FieldingLogic._070->_1A = 1;
            g_FieldingLogic._070->_08 = 1.0f;
            g_FieldingLogic._070->_0C = -1;
            g_FieldingLogic._070->_10 = lbl_3_data_4B9C[0];
        }
    }
}

// .text:0x00050DD8 size:0x448 mapped:0x8068FE6C
s32 FielderUpdateRouteCorrection(s32 fielder, f32* outX, f32* outZ, BOOL update) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 x;
    f32 z;

    if (g_d_GameSettings.minigamesEnabled) {
        return 0;
    }
    if (fielder == 0 || fielder == 1 || fielder == 2 || fielder == 4) {
        return 0;
    }
    if (g_Ball.someCollisionInd) {
        f->_18A = 0;
        return 0;
    }
    if (!update) {
        f32 dx;
        f32 dz;
        f32 dx2;
        f32 dz2;

        f->_028 = *outX;
        f->_02C = *outZ;
        dx = f->_000 - f->_028;
        dz = f->_008 - f->_02C;
        dx2 = dx * dx;
        dz2 = dz * dz;
        if (dolsqrtf2(dx2 + dz2) < lbl_3_data_4930[31]) {
            return 0;
        }
        if (FielderPickInitialRoutePoint(fielder, &x, &z)) {
            *outX = x;
            *outZ = z;
        }
        f->_18A = 1;
        f->_188 = 30;
    } else if (f->_20E == 0) {
        if (f->_18A > lbl_3_data_48A4[2][f->_1C4]) {
            f->_20E = 1;
        } else {
            f32 dx = f->_020 - f->_000;
            f32 dz = f->_024 - f->_008;
            f32 dx2 = dx * dx;
            f32 dz2 = dz * dz;

            if (dolsqrtf2(dx2 + dz2) < lbl_3_data_4930[32]) {
                f->_20E = 1;
            }
        }
        *outX = f->_020;
        *outZ = f->_024;
    } else {
        x = f->_028 - f->_020;
        z = f->_02C - f->_024;
        f->_188--;
        if (f->_188 <= 0) {
            *outX = f->_028;
            *outZ = f->_02C;
            f->_18A = 0;
        } else {
            f32 inv = 1.0f / f->_188;

            x *= inv;
            z *= inv;
            *outX = f->_020 + x;
            *outZ = f->_024 + z;
        }
    }
    return 1;
}

// .text:0x00050C20 size:0x1B8 mapped:0x8068FCB4
void FielderPickDetourPoint(s32 fielder, f32* outX, f32* outZ) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 angle = Atan2Angle(f->_028 - f->_000, f->_02C - f->_008);
    f32 x;
    f32 z;

    if (fielder == 7) {
        if (angle > 0x200 && angle < 0x600) {
            *outX = f->_000;
            *outZ = f->_02C;
        } else {
            *outX = f->_028;
            *outZ = f->_008;
        }
        f->_18A = lbl_3_data_48F8[f->_1C4];
    } else if (fielder == 8) {
        if (angle > 0x100 && angle < 0x600) {
            x = f->_000 / f->_070;
            z = f->_008 / f->_070;
            *outX = x * (10.0f + f->_070);
            *outZ = z * (10.0f + f->_070);
        } else {
            *outX = f->_028;
            *outZ = f->_008;
        }
        f->_18A = lbl_3_data_48F8[f->_1C4];
    } else {
        if (angle > 0x200 && angle < 0x700) {
            x = f->_000 / f->_070;
            z = f->_008 / f->_070;
            *outX = x * (10.0f + f->_070);
            *outZ = z * (10.0f + f->_070);
        } else {
            *outX = f->_028;
            *outZ = f->_008;
        }
        f->_18A = lbl_3_data_48F8[f->_1C4];
    }
}

// .text:0x00050898 size:0x388 mapped:0x8068F92C
s32 FielderPickInitialRoutePoint(s32 fielder, f32* x, f32* z) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 frame = f->_186 - g_Ball.framesSinceHit + 1;
    s32 angle = Atan2Angle(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                           g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
    s32 i;

    if (AngleDiff(angle, f->_180) < lbl_3_data_49DC[27]) {
        return 0;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        goto toyField;
    }
    if (fielder <= 5) {
        if ((fielder == 3 && angle > f->_180) || (fielder == 5 && angle < f->_180)) {
            *x = f->_028;
            *z = f->_008;
            return 1;
        }
        i = frame + lbl_3_data_48A4[0][f->_1C4];
        *x = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
        *z = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
    } else if (fielder == 7) {
    toyField:
        for (i = 60; i < 240; i += 5) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z > f->_008) {
                break;
            }
        }
        if (i >= 240) {
            return 0;
        }
        *x = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
        *z = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
    } else if ((fielder == 6 && f->_180 > angle) || (fielder == 8 && f->_180 < angle)) {
        for (i = 60; i < 240; i += 5) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist > f->_070) {
                break;
            }
        }
        if (i >= 240) {
            return 0;
        }
        *x = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
        *z = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
    } else {
        i = frame + lbl_3_data_48A4[1][f->_1C4];
        *x = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
        *z = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
    }
    return 1;
}

// .text:0x0004FB34 size:0xD64 mapped:0x8068EBC8
void FielderPlanBallIntercept(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 diff;
    s32 start;
    s32 frames;
    s32 k;
    s32 off;
    s32 prevFrames = 9999;
    s32 i;
    s32 bestIdx = 0;
    s32 found = 0;
    s32 close = 0;
    s32 result = 0;
    s32 step = 5;
    s32 zone;
    s32 arrive;
    f32 x;
    f32 z;
    f32 dist;
    f32 bestY = 99.0f;
    f32 maxY = 4.5f;
    s32 margin;

    if (g_d_GameSettings.minigamesEnabled) {
        step = 3;
        margin = lbl_3_data_1C3C[0];
    } else {
        if (f->_1C4 == 0) {
            step = 2;
        }
        if (f->_1C4 == 1) {
            step = 3;
        }
        if (f->_1C4 == 3) {
            step = g_Ball.StaticRandomInt1 % 3 + 6;
        }
        if (f->_1C4 == 4) {
            step = g_Ball.StaticRandomInt1 % 4 + 8;
        }
        margin = lbl_3_data_1C3C[0];
        if (fielder >= 6) {
            maxY = f->_0F4 - 0.1f;
        }
    }
    start = f->_1D2 - g_Ball.framesSinceHit;
    if (start < 1) {
        start = 1;
    }
    i = start;
    while (i < 360) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > maxY) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 20.0f) {
                i += 10;
            } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 10.0f) {
                i += 6;
            } else {
                i += 3;
            }
            continue;
        }
        frames = start + FielderFramesToReach(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                                    g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
        if (frames < i - margin) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->_0F4) {
                result = 1;
                break;
            }
            if (found && bestY < g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y) {
                i = bestIdx;
                result = 2;
                break;
            }
            bestY = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y;
            bestIdx = i;
            found = 1;
        } else {
            if (frames < i + 30) {
                if (fielder >= 2 && fielder <= 5 &&
                    g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist > 5.0f + f->_070) {
                    if (frames < i + 10) {
                        close = 1;
                    }
                } else {
                    close = 1;
                }
            }
            if (found) {
                i = bestIdx;
                result = 2;
                break;
            }
        }
        if (frames > prevFrames && !found) {
            if (f->_1C4 <= 1 && fielder >= 6 && prevFrames + 15 > i) {
                diff = prevFrames - i;
                off = 0;
                for (k = 5; k < 75; k += 5) {
                    frames = start + FielderFramesToReach(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[i + k].pos.x,
                                                g_Ball.physicsSubstruct.futureCoordsAndDist[i + k].pos.z);
                    if (frames < i + k) {
                        off = k;
                        break;
                    }
                }
                off += 10;
                for (k = 5; k < 30; k += 5) {
                    frames = start + FielderFramesToReach(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[i + k].pos.x,
                                                g_Ball.physicsSubstruct.futureCoordsAndDist[i + k].pos.z);
                    if (diff <= frames - (i + k)) {
                        break;
                    }
                    off = k;
                    diff = frames - (i + k);
                }
                i += off;
            }
            result = 3;
            break;
        }
        prevFrames = frames;
        i += step;
    }
    if (i >= 360) {
        i = 359;
    }
    f->_186 = i;
    if (result == 2 && g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < 2.0f) {
        result = 1;
    }
    if (result == 3 && !close) {
        result = 4;
    }
    f->_1DD = result;
    f->_1DA = 0;
    if (result != 1 && result != 2) {
        f->_1DA = 1;
    }
    dist = dolsqrtf2(SQ(g_Ball.landingSpotLocation.x - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x) +
                     SQ(g_Ball.landingSpotLocation.z - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z));
    if (dist < 4.0f && result == 1) {
        f->_1DB = 0;
    } else if (dist < 5.0f && result == 1 && fielder >= 6) {
        f->_1DB = 0;
    } else {
        f->_1DB = 1;
    }
    if (fielder <= 5 && (f->_1DD == 1 || f->_1DD == 2)) {
        zone = GetFieldZone(g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
        if (f->_1DD == 2) {
            if (zone >= 2) {
                f->_1DD = 4;
            }
        } else if (zone >= 4) {
            f->_1DD = 4;
        }
    }
    if (g_Ball.howFoulTheBallWillBe && g_Ball.maxYOfHit >= 15.0f && f->_1DB) {
        f->_186 = g_Ball.framesUntilBallHitsGround - 3;
        f->_1DD = 3;
        f->_1DA = 1;
        f->_1DB = 0;
    }
    if (!g_d_GameSettings.minigamesEnabled) {
        if (!f->_1DB) {
            if (frames + 15 < f->_186) {
                g_FieldingLogic._0F2 |= 1 << fielder;
            }
        } else if (fielder <= 5 && result == 1) {
            if (AngleDiff((s16)Atan2Angle(g_Ball.physicsSubstruct.futureCoordsAndDist[f->_186].pos.x,
                                      g_Ball.physicsSubstruct.futureCoordsAndDist[f->_186].pos.z),
                           f->_180) < 128) {
                arrive = f->_186 + 20 +
                         EstimateTravelFrames(g_Ball.physicsSubstruct.futureCoordsAndDist[f->_186].pos.x,
                                    g_Ball.physicsSubstruct.futureCoordsAndDist[f->_186].pos.z,
                                    g_BaseCoords[1].x, g_BaseCoords[1].z);
                if (g_RunningLogic._0E - 20 > arrive) {
                    g_FieldingLogic._0F2 |= 1 << fielder;
                }
            }
        }
    }
}

// .text:0x0004F504 size:0x630 mapped:0x8068E598
void CatcherPlanBallIntercept(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 i;
    s32 start;
    s32 frames;
    s32 catchFrame;
    s32 prevCatch = 9999;
    s32 arrive;
    s32 bestIdx = 0;
    s32 found = 0;
    s32 close = 0;
    s32 result = 0;
    f32 y;
    f32 bestY = 99.0f;

    start = f->_1D2 - g_Ball.framesSinceHit;
    if (start < 1) {
        start = 1;
    }
    i = start;
    while (i < 360) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 4.5f) {
            i += 3;
            continue;
        }
        frames = FielderFramesToReach(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                            g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
        catchFrame = start + frames - 5;
        if (catchFrame < i) {
            y = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y;
            if (y < 2.0f) {
                result = 1;
                break;
            }
            if (found && bestY < y) {
                i = bestIdx;
                result = 2;
                break;
            }
            bestY = y;
            bestIdx = i;
            found = 1;
        } else {
            if (catchFrame < i + 30) {
                close = 1;
            }
            if (found) {
                i = bestIdx;
                result = 2;
                break;
            }
        }
        if (catchFrame > prevCatch && !found &&
            dolsqrtf2(SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x) +
                      SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z)) > 10.0f) {
            result = 3;
            break;
        }
        prevCatch = catchFrame;
        i++;
    }
    if (i >= 360) {
        i = 359;
    }
    f->_186 = i;
    if (result == 2 && g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < 2.0f) {
        result = 1;
    }
    if (result == 3 && !close) {
        result = 4;
    }
    f->_1DD = result;
    f->_1DA = 0;
    if (result != 1 && result != 2) {
        f->_1DA = 1;
    }
    if (dolsqrtf2(SQ(g_Ball.landingSpotLocation.x - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x) +
                  SQ(g_Ball.landingSpotLocation.z - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z)) < 3.0f &&
        result == 1) {
        f->_1DB = 0;
    } else {
        f->_1DB = 1;
    }
    if (f->_1DB == 0) {
        if (catchFrame + 30 < f->_186) {
            g_FieldingLogic._0F2 |= 1 << fielder;
        }
    } else if (result == 1) {
        arrive = f->_186 + 60 +
                 EstimateTravelFrames(g_Ball.physicsSubstruct.futureCoordsAndDist[f->_186].pos.x,
                            g_Ball.physicsSubstruct.futureCoordsAndDist[f->_186].pos.z,
                            g_BaseCoords[1].x, g_BaseCoords[1].z);
        if (g_RunningLogic._0E + 30 > arrive) {
            g_FieldingLogic._0F2 |= 1 << fielder;
        }
    }
}

// .text:0x0004EFC8 size:0x53C mapped:0x8068E05C
void FielderReplanBallIntercept(s32 fielder, BOOL flag) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 i;
    s32 start;
    s32 frames;
    s32 catchFrame;
    s32 arrive;
    s32 bestIdx = 0;
    s32 found = 0;
    s32 close = 0;
    s32 result = 0;
    f32 z;
    f32 x;
    f32 y;
    f32 bestY = 99.0f;

    start = f->_1D2 - g_Ball.framesSinceHit;
    if (start < 1) {
        start = 1;
    }
    i = start;
    while (i < 360) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 4.5f) {
            i += 3;
            continue;
        }
        frames = FielderFramesToReach(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                            g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
        catchFrame = start + frames - 5;
        if (catchFrame < i) {
            y = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y;
            if (y < 2.0f) {
                result = 1;
                break;
            }
            if (found && bestY < y) {
                i = bestIdx;
                result = 2;
                break;
            }
            bestY = y;
            bestIdx = i;
            found = 1;
        } else {
            if (catchFrame < i + 30) {
                close = 1;
            }
            if (found) {
                if (!flag) {
                    result = 2;
                    i = g_Ball.framesUntilBallHitsGround;
                } else {
                    i = bestIdx;
                    result = 2;
                }
                break;
            }
        }
        i++;
    }
    if (i >= 360) {
        i = 359;
    }
    f->_186 = i + g_Ball.framesSinceHit;
    if (result == 2 && g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < 2.0f) {
        result = 1;
    }
    if (result == 3 && !close) {
        result = 4;
    }
    f->_1DD = result;
    f->_1DA = 0;
    if (result != 1 && result != 2) {
        f->_1DA = 1;
    }
    if (dolsqrtf2(SQ(g_Ball.landingSpotLocation.x - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x) +
                  SQ(g_Ball.landingSpotLocation.z - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z)) < 3.0f &&
        result == 1) {
        f->_1DB = 0;
    } else {
        f->_1DB = 1;
    }
    if (f->_1DB == 0) {
        if (catchFrame + 30 < f->_186) {
            g_FieldingLogic._0F2 |= 1 << fielder;
        }
    } else if (result == 1) {
        arrive = f->_186 + 60 +
                 EstimateTravelFrames(g_Ball.physicsSubstruct.futureCoordsAndDist[f->_186].pos.x,
                            g_Ball.physicsSubstruct.futureCoordsAndDist[f->_186].pos.z,
                            g_BaseCoords[1].x, g_BaseCoords[1].z);
        if (g_RunningLogic._0E + 30 > arrive) {
            g_FieldingLogic._0F2 |= 1 << fielder;
        }
    }
}

// .text:0x0004EBC4 size:0x404 mapped:0x8068DC58
void PickAiFielderAboutToGetBall(void) {
    s32 frames;
    s32 best = -1;
    s16 bestFrames = 9999;
    s16 nextFrames = 9999;
    BOOL high = FALSE;
    s32 i;

    if (g_FieldingLogic._0C4 >= 0) {
        g_Ball.fielderAboutToGetBall_hasBall = -1;
        return;
    }
    if (g_Ball.fielderAboutToGetBall_hasBall < 0 &&
        (g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow <= 0 || g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow >= 25)) {
        frames = -1;
        if (g_Ball.ballZoneAwayFromHome <= 1 && g_Ball.maxYOfHit <= 3.0f) {
            high = TRUE;
        }
        for (i = 0; i < 9; i++) {
            if (g_FieldingLogic._0F8[i] != 1) {
                continue;
            }
            if (g_Fielders[i]._17E == -1 && g_Ball.fielderAboutToGetBall_hasBall == i) {
                g_Ball.fielderAboutToGetBall_hasBall = -1;
                continue;
            }
            if (g_Fielders[i]._1DD == 1 && i <= 5 && g_Fielders[i]._080 > 5.0f) {
                high = TRUE;
                continue;
            }
            if (i < 6 || !high) {
                frames = g_Fielders[i]._17E;
                if ((s16)g_Fielders[i]._17E >= 0) {
                    if (g_Fielders[i]._19C != 0) {
                        frames = g_Fielders[i]._17E + 60;
                    } else if (g_Fielders[i]._1ED) {
                        frames = g_Fielders[i]._17E + 60;
                    }
                    if (i == 0 && g_Fielders[i]._1DD == 1 && g_Fielders[i]._080 > g_Fielders[i]._070) {
                        frames += 30;
                    }
                    if (frames < bestFrames) {
                        best = i;
                        bestFrames = frames;
                    } else if (frames < nextFrames) {
                        nextFrames = frames;
                    }
                }
            } else {
                break;
            }
        }
        if (best >= 0) {
            if (g_Fielders[best]._1DD == 1 && bestFrames < 60) {
                if (bestFrames + 60 < nextFrames) {
                    g_Ball.fielderAboutToGetBall_hasBall = best;
                }
                if (bestFrames < 30) {
                    g_Ball.fielderAboutToGetBall_hasBall = best;
                }
                if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
                    if (g_Fielders[best]._1DB == 0) {
                        g_Ball.fielderAboutToGetBall_hasBall = best;
                    } else if (frames == best) {
                        g_Ball.fielderAboutToGetBall_hasBall = best;
                    }
                } else {
                    g_Ball.fielderAboutToGetBall_hasBall = best;
                }
            }
            if (g_Fielders[best]._1DC == 4 && bestFrames < 60) {
                g_Ball.fielderAboutToGetBall_hasBall = best;
            }
            if (g_Fielders[best]._1DC == 2 && bestFrames < 30) {
                high = FALSE;
                for (i = 0; i < 9; i++) {
                    if (g_FieldingLogic._0F8[i] == 1) {
                        if (g_Fielders[i]._1DD == 0) {
                            high = TRUE;
                            break;
                        } else if (g_Fielders[i]._1DB == 0) {
                            high = TRUE;
                            break;
                        } else if (g_Fielders[i]._1DC == 0 || g_Fielders[i]._1DC == 1) {
                            high = TRUE;
                            break;
                        }
                    }
                }
                if (!high) {
                    g_Ball.fielderAboutToGetBall_hasBall = best;
                }
            }
        }
        if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
            g_Ball.ballIsLooseInd_unused = 0;
            g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 0;
            g_Ball.fielderBeingThrownTo = -1;
        }
    }
}

// .text:0x0004E638 size:0x58C mapped:0x8068D6CC
void CheckThrowGotAway(void) {
    InMemFielderType* f = &g_Fielders[g_Ball.fielderBeingThrownTo];
    f32 traveled;
    f32 throwLen;
    f32 ballLen;
    s32 throwAngle;
    s32 diff;

    if (g_Ball.fielderBeingThrownTo < 0) {
        return;
    }
    traveled = dolsqrtf2(SQ(g_Ball.throwStartingLocation.x - g_Ball.AtBat_Contact_BallPos.x) +
                         SQ(g_Ball.throwStartingLocation.z - g_Ball.AtBat_Contact_BallPos.z));
    if (((g_Ball.framesSinceThrowStarted > 5 && f->_074 > f->_078) ||
         (g_Ball.framesUntilThrowReachesDest < 1 && f->_074 > 3.0f) ||
         (g_Ball.ballVelocity < 0.18f && g_Ball.fielderWBallIndex < 0 && g_Ball.framesSinceThrowStarted > 60) ||
         traveled > 2.0f + g_Ball.throwDistance || g_Ball.throwHasLastedEstimatedNOfFrames) &&
        f->_074 > f->_0E8 && (f->_252 == 0 || f->_24C <= 0)) {
        throwLen = dolsqrtf2(SQ(g_Ball.throwTarget.x - g_Ball.throwStartingLocation.x) +
                             SQ(g_Ball.throwTarget.z - g_Ball.throwStartingLocation.z));
        ballLen = dolsqrtf2(SQ(g_Ball.throwStartingLocation.x - g_Ball.AtBat_Contact_BallPos.x) +
                            SQ(g_Ball.throwStartingLocation.z - g_Ball.AtBat_Contact_BallPos.z));
        throwAngle = Atan2Angle(g_Ball.throwTarget.x - g_Ball.throwStartingLocation.x,
                                g_Ball.throwTarget.z - g_Ball.throwStartingLocation.z);
        diff = AngleDiff(throwAngle, (s16)Atan2Angle(g_Ball.AtBat_Contact_BallPos.x - g_Ball.throwStartingLocation.x,
                                                 g_Ball.AtBat_Contact_BallPos.z - g_Ball.throwStartingLocation.z));
        if (g_Ball.framesSinceThrowStarted > 5 && (3.0f + throwLen < ballLen || (throwLen < ballLen && diff < 0x20))) {
            g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 1;
            if (!g_GameLogic.walkOffWinInd) {
                g_FieldingLogic._128 = 1;
            }
        } else {
            g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 2;
            g_FieldingLogic._12C = 1;
        }
        g_Ball.ballIsLooseInd_unused = 1;
        g_Ball.ballState = BALL_STATE_LOOSE;
        SendNearestFieldersAfterLooseBall();
        g_FieldingLogic._0C4 = -1;
        g_Ball.fielderBeingThrownTo = -1;
        g_Ball.looseBall_5FrameCountdown = 5;
    }
}

// .text:0x0004E1BC size:0x47C mapped:0x8068D250
void SendNearestFieldersAfterLooseBall(void) {
    s32 best[2];
    f32 next = 9999.9f;
    f32 nearest = 9999.9f;
    s32 i;

    for (i = 0; i < 9; i++) {
        f32 dist = dolsqrtf2(SQ(g_Fielders[i]._000 - g_Ball.physicsSubstruct.futureCoordsAndDist[120].pos.x) +
                             SQ(g_Fielders[i]._008 - g_Ball.physicsSubstruct.futureCoordsAndDist[120].pos.z));

        if (dist < nearest) {
            next = nearest;
            nearest = dist;
            best[1] = best[0];
            best[0] = i;
        } else if (dist < next) {
            next = dist;
            best[1] = i;
        }
    }
    for (i = 0; i < 2; i++) {
        InMemFielderType* f = &g_Fielders[best[i]];

        FielderInterceptBall(best[i]);
        if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam]) {
            FielderSetState(best[i], FIELDER_ACTION_AWAIT_REACTION_18);
        } else if (i == 0) {
            FielderSetState(best[i], FIELDER_ACTION_PLAYER_CHASE);
            g_FieldingLogic._0B0 = best[i];
        } else {
            FielderSetState(best[i], FIELDER_ACTION_BACK_UP_PLAY);
        }
        if (f->_18C >= 0 && f->_18C <= 5) {
            ReleaseFielderAssignment(best[i]);
        }
        if (f->_18C >= 7 && f->_18C <= 14) {
            f->_18C = -1;
            f->_1D7 = 0;
        }
    }
}

// .text:0x0004DC14 size:0x5A8 mapped:0x8068CCA8
void FielderBobbleBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 hAngle;
    s32 target = -1;
    s32 pass = 0;
    s32 i;
    s32 travel;
    s32 vAngle;
    f32 speed;
    f32 lift;
    BOOL slow;
    s32 mode;
    s32 spread;
    s32 angle;
    VecXYZ velocity;
    f32 h;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
        h = lbl_3_data_4618.chemBobbleMults[0];
        if (g_Ball.ballZoneAwayFromHome >= 3) {
            h = lbl_3_data_4618.chemBobbleMults[1];
        }
        for (i = 0; i < 9; i++) {
            if (i != fielder && GetCharChemistry(g_GameLogic.teamFielding, f->_17A, g_Fielders[i]._17A) >= lbl_3_data_4638[2]) {
                if (f->_084[i] < h && f->_084[i] < 999.9f) {
                    target = i;
                    h = f->_084[i];
                }
            }
        }
        if (target >= 0) {
            pass = f->_259 ? 2 : 1;
            playSoundEffect(0x1AB);
        }
    }
    slow = FALSE;
    speed = g_Ball.ballVelocity;
    mode = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        mode = 1;
    }
    if (speed < lbl_3_data_48C4) {
        slow = TRUE;
    }
    if (speed > 0.5f) {
        speed = 0.5f;
    }
    if (g_Ball.hardHitIndicator) {
        lift = speed * lbl_3_data_5CDC[pass + 8];
    } else {
        lift = speed * lbl_3_data_5CDC[pass + 5];
    }
    travel = WrapAngleSigned(g_Ball.ballTravelAngle + 0x800);
    if (pass != 0) {
        angle = Atan2Angle(g_Fielders[target]._000 - f->_000, g_Fielders[target]._008 - f->_008);
        hAngle = angle + RandomInt_Game(0x200);
        hAngle -= 0x100;
        if (pass == 1) {
            vAngle = RandomInt_Game(0x100) + 0x100;
        } else {
            vAngle = RandomInt_Game(0x100) + 0x200;
        }
    } else if (f->_254 == 0) {
        vAngle = RandomInt_Game_Range(lbl_3_data_48C8[mode][0], lbl_3_data_48C8[mode][1]);
        spread = RandomInt_Game_Range(lbl_3_data_48C8[mode][2], lbl_3_data_48C8[mode][3]);
        hAngle = WrapAngleSigned(spread + travel);
    } else if (!slow) {
        vAngle = RandomInt_Game_Range(lbl_3_data_48C8[mode][4], lbl_3_data_48C8[mode][5]);
        spread = RandomInt_Game_Range(lbl_3_data_48C8[mode][6], lbl_3_data_48C8[mode][7]);
        if (f->_254 == 1) {
            spread = -spread;
        }
        hAngle = WrapAngleSigned(spread + travel);
    } else {
        vAngle = RandomInt_Game_Range(lbl_3_data_48C8[mode][8], lbl_3_data_48C8[mode][9]);
        spread = RandomInt_Game_Range(lbl_3_data_48C8[mode][10], lbl_3_data_48C8[mode][11]);
        if (f->_254 == 1) {
            spread = -spread;
        }
        hAngle = WrapAngleSigned(spread + travel);
    }
    getComponentsFromSAng(vAngle, &h, &velocity.y);
    velocity.y *= lift;
    getComponentsFromSAng(hAngle, &velocity.x, &velocity.z);
    h *= speed;
    velocity.x *= h;
    velocity.z *= h;
    g_Ball.physicsSubstruct.velocity.x = velocity.x;
    g_Ball.physicsSubstruct.velocity.y = velocity.y;
    g_Ball.physicsSubstruct.velocity.z = velocity.z;
    g_Ball.physicsSubstruct.acceleration.x = 0.0f;
    g_Ball.physicsSubstruct.acceleration.y = 0.0f;
    g_Ball.physicsSubstruct.acceleration.z = 0.0f;
    if (f->_258 == 4) {
        if (f->_20F == 0) {
            f->_1BC = radToShortAngle(f->_048);
            f->_20F = 1;
            f->_1B8 = 0;
            f->_1BA = lbl_3_data_49DC[29];
            f->_252 = 0;
            f->_203 = 0;
            f->_205 = 0;
            f->_207 = 0;
            f->_1EE = 0;
        }
    } else {
        f->_1EE = g_Ball.ballEnergy * lbl_3_data_5CDC[4];
    }
    f->_252 = 0;
    f->_256 = 0;
    g_FieldingLogic._13B = 1;
    g_Ball.ballState = BALL_STATE_LOOSE;
    g_Ball.fielderAboutToGetBall_hasBall = -1;
    g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy = 0;
    g_Ball.warioWaluGarlicIsActive = 0;
    g_Ball.ballIsRollingIndicator = 0;
    if (g_Ball.numFieldersWhoHandledBallDuringPlay < 0xFE) {
        g_Ball.numFieldersWhoHandledBallDuringPlay++;
    } else {
        g_Ball.numFieldersWhoHandledBallDuringPlay = 0xFF;
    }
    if (g_Ball.fielderWithBallIndexStored < 0) {
        g_Ball.fielderWithBallIndexStored = fielder;
    }
    if (g_Ball.numFieldersWhoHandledBallDuringPlay == 1) {
        if (IsFoulGround(g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.z)) {
            g_Ball.bobbleLocation_1fair_2foul = 2;
            if (g_Ball.ballInitialHitDoneInd == 0 && g_Ball.framesOnGroundUntilPickedUp != 0) {
                CountFoulStrike();
            }
        } else {
            g_Ball.bobbleLocation_1fair_2foul = 1;
            if (g_Ball.ballInitialHitDoneInd == 0) {
                g_Ball.ballInitialHitDoneInd = 1;
            }
        }
    }
    if (pass != 0) {
        PlayCharVoice(f->_17A, 0);
    } else if (f->_258 != 4) {
        PlayCharVoice(f->_17A, 10);
    }
    playSoundEffect(0x16F);
    g_Ball.currentStarSwing = 0;
}

// .text:0x0004DB84 size:0x90 mapped:0x8068CC18
BOOL IsFielderAheadOfBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_Ball.ballVelocityPercent.x == 0.0f && g_Ball.ballVelocityPercent.z == 0.0f) {
        return FALSE;
    }
    if (-(g_Ball.ballVelocityPercent.x * g_Ball.AtBat_Contact_BallPos.x) - g_Ball.ballVelocityPercent.z * g_Ball.AtBat_Contact_BallPos.z +
            (g_Ball.ballVelocityPercent.x * f->_000 + g_Ball.ballVelocityPercent.z * f->_008) > 0.0f) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x0004D20C size:0x978 mapped:0x8068C2A0
void FielderStateCoverBase(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 base;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 step;

    if (g_Ball.homeRunClassification != 0 && fielder <= 1) {
        return;
    }
    if (g_Ball.framesSinceHit < 15) {
        return;
    }
    if (fielder == 1 && g_FieldingLogic._118 != 0) {
        return;
    }
    if ((g_Ball.framesSinceHit < f->_1D2 - 15 && fielder != 0) ||
        (g_Ball.framesSinceHit < f->_1D2 && fielder == 0)) {
        return;
    }
    if (FielderIsMovementBlocked(fielder) == 0) {
        if (g_FieldingLogic._0C4 == f->_18C) {
            FielderBufferThrowInput();
        }
        if (f->_1D7 == 1) {
            if (f->_216) {
                dx = f->_014 - f->_000;
                dz = f->_01C - f->_008;
                dist = dolsqrtf2(dx * dx + dz * dz);
                if (dist < f->_058) {
                    step = dist;
                } else {
                    step = f->_058;
                }
                f->_030 = dx * step;
                f->_034 = dz * step;
                f->_050 = step;
                f->_000 += f->_030;
                f->_008 += f->_034;
                f->_068 = dist - step;
            } else if (f->_252) {
                FielderStepCatchAction(fielder);
                f->_1A2 = 0;
            } else {
                base = f->_18C;
                if (g_FieldingLogic._101[base] == 0) {
                    if (f->_1D8[0] == 1) {
                        SetPitcherBaseCoverTarget();
                    } else {
                        SetFielderTarget(fielder, g_BaseCoords[base].x, g_BaseCoords[base].z);
                    }
                    FielderMoveStep(fielder);
                } else if (g_FieldingLogic._101[base] == 1) {
                    if (f->_0A8[base] > lbl_3_data_4780[f->_1C9]) {
                        dx = g_BaseCoords[base].x - f->_000;
                        dz = g_BaseCoords[base].z - f->_008;
                        f->_014 = g_BaseCoords[base].x;
                        f->_01C = g_BaseCoords[f->_18C].z;
                        f->_030 = 0.03f * dx / f->_0A8[f->_18C];
                        f->_034 = 0.03f * dz / f->_0A8[f->_18C];
                        f->_050 = 0.03f;
                        f->_068 = f->_0A8[f->_18C];
                        f->_000 += f->_030;
                        f->_008 += f->_034;
                    } else {
                        dz = g_BaseCoords[base].z - f->_008;
                        dx = g_BaseCoords[base].x - f->_000;
                        if (dolsqrtf2(dx * dx + dz * dz) < 0.1f) {
                            f->_000 = g_BaseCoords[f->_18C].x;
                            f->_008 = g_BaseCoords[f->_18C].z;
                            FielderStopMoving(fielder);
                        } else {
                            f->_030 = dx / 5.0f;
                            f->_034 = dz / 5.0f;
                            f->_000 += f->_030;
                            f->_008 += f->_034;
                        }
                    }
                    f->_030 = 0.0f;
                    f->_034 = 0.0f;
                    f->_050 = 0.0f;
                }
            }
        }
        if (f->_1D7 == 1 && f->_050 != 0.0f) {
            f->_17E = f->_068 / f->_058;
        }
        FielderUpdateBaseCover(fielder);
        if (g_Ball.fielderBeingThrownTo == fielder) {
            CheckThrowGotAway();
        }
    }
}

// .text:0x0004CFB0 size:0x25C mapped:0x8068C044
void SetPitcherBaseCoverTarget(void) {
    f32 x;
    f32 z;
    f32 d;

    if (g_Fielders[0]._18C == 1) {
        d = g_BaseCoords[1].x - g_Fielders[0]._000;
        if (d > 15.0f) {
            d = 15.0f;
        }
        d /= 3.0f;
        x = g_BaseCoords[1].x;
        z = g_BaseCoords[1].z - d;
    } else if (g_Fielders[0]._18C == 3) {
        d = g_Fielders[0]._000 - g_BaseCoords[3].x;
        if (d > 15.0f) {
            d = 15.0f;
        }
        d /= 3.0f;
        x = g_BaseCoords[3].x;
        z = g_BaseCoords[3].z - d;
    } else {
        x = g_BaseCoords[g_Fielders[0]._18C].x;
        z = g_BaseCoords[g_Fielders[0]._18C].z;
    }
    SetFielderTarget(0, x, z);
}

// .text:0x0004C9C8 size:0x5E8 mapped:0x8068BA5C
void AssignBaseCoverage(void) {
    s32 i;

    if (g_FieldingLogic._0F8[1] == 0) {
        g_Fielders[1]._18C = 0;
        FielderSetState(1, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[0] = 1;
    } else if (g_Ball.hitClassification2 == 7) {
        g_Fielders[0]._18C = 0;
        FielderSetState(0, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[0] = 0;
    }
    if (g_FieldingLogic._0F8[2] == 0) {
        g_Fielders[2]._18C = 1;
        FielderSetState(2, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[1] = 2;
    } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[2]._186].pos.z < g_BaseCoords[1].z) {
        g_Fielders[3]._18C = 1;
        FielderSetState(3, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[1] = 3;
    } else {
        g_Fielders[0]._18C = 1;
        FielderSetState(0, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[1] = 0;
        g_Fielders[0]._1D8[0] = 1;
    }
    if (g_FieldingLogic._0F8[4] == 0) {
        g_Fielders[4]._18C = 3;
        FielderSetState(4, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[3] = 4;
    } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[4]._186].pos.z < g_BaseCoords[3].z) {
        g_Fielders[5]._18C = 3;
        FielderSetState(5, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[3] = 5;
    } else {
        g_Fielders[0]._18C = 3;
        FielderSetState(0, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[3] = 0;
        g_Fielders[0]._1D8[0] = 1;
    }
    if (g_Ball.Hit_HorizontalAngle < 0x400 || g_Ball.hitClassification3 == 7) {
        if (g_FieldingLogic._0F8[5] == 0) {
            g_Fielders[5]._18C = 2;
            FielderSetState(5, FIELDER_ACTION_COVER_BASE);
            g_FieldingLogic._0D0[2] = 5;
        } else if (g_FieldingLogic._0F8[3] == 0) {
            g_Fielders[3]._18C = 2;
            FielderSetState(3, FIELDER_ACTION_COVER_BASE);
            g_FieldingLogic._0D0[2] = 3;
        } else {
            g_Fielders[3]._18C = 2;
            g_Fielders[5]._18C = 2;
        }
    } else if (g_FieldingLogic._0F8[3] == 0) {
        g_Fielders[3]._18C = 2;
        FielderSetState(3, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[2] = 3;
    } else if (g_FieldingLogic._0F8[5] == 0) {
        g_Fielders[5]._18C = 2;
        FielderSetState(5, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[2] = 5;
    } else {
        g_Fielders[3]._18C = 2;
        g_Fielders[5]._18C = 2;
    }
    for (i = 0; i < 9; i++) {
        if (g_Fielders[i]._18C >= 0 && g_Fielders[i]._18C <= 3) {
            g_Fielders[i]._1D7 = 1;
        }
    }
}

// .text:0x0004BA0C size:0xFBC mapped:0x8068AAA0
void UpdateBaseCoverage(void) {
    InMemFielderType* f;
    s32 pick;
    s32 farBase = -1;
    s32 base;
    s32 action;
    s32 i;
    s16 fielder;
    s32 players[3];
    f32 distances[3];

    if (g_Strikes.outs < 3 && g_RunningLogic._10) {
        for (base = 0; base < 4; base++) {
            if (g_FieldingLogic._0D0[base] == -1) {
                break;
            }
        }
        if (g_Fielders[0]._1D8[0] == 1 && g_Fielders[0]._18C != 1 && g_Fielders[0]._18C != 3) {
            g_Fielders[0]._1D8[0] = 0;
        }
        for (i = 0; i < 4; i++) {
            if (g_FieldingLogic._101[i] == 0) {
                fielder = g_FieldingLogic._0D0[i];
                if (fielder >= 0) {
                    s32 player = fielder;

                    action = g_FieldingLogic._0F8[g_FieldingLogic._0D0[i]];
                    if (action == 7) {
                        if (i == g_FieldingLogic._0CC) {
                            if (!(g_Fielders[player]._0A8[g_FieldingLogic._0CC] < 3.0f)) {
                                ReleaseFielderAssignment(fielder);
                            }
                        } else if (g_Fielders[player]._0A8[i] > 2.5f) {
                            ReleaseFielderAssignment(fielder);
                        }
                    } else if (action == 1 || action == 10 || action == 11) {
                        if (g_Fielders[player]._0A8[i] > 2.0f) {
                            ReleaseFielderAssignment(fielder);
                        }
                    }
                    if (action == 2 && g_Fielders[g_FieldingLogic._0D0[i]]._0A8[i] > 25.0f && farBase == -1) {
                        farBase = i;
                    }
                }
            }
        }
        players[0] = players[1] = players[2] = -1;
        distances[0] = distances[1] = distances[2] = 999.9f;
        for (i = 0; i < 6; i++) {
            if (g_Fielders[i]._1ED == 0 &&
                (g_FieldingLogic._0F8[i] == 0 || g_FieldingLogic._0F8[i] == 8 || g_FieldingLogic._0F8[i] == 9 ||
                 (g_FieldingLogic._0F8[i] == 9 && g_FieldingLogic._0D8 == i))) {
                if (players[0] == -1) {
                    players[0] = i;
                } else if (players[1] == -1) {
                    players[1] = i;
                } else {
                    players[2] = i;
                }
            }
        }
        if (base < 4) {
            if (g_Ball.fielderWBallIndex >= 0) {
                f = &g_Fielders[g_Ball.fielderWBallIndex];
                if (f->_0A8[base] <= lbl_3_data_4780[f->_1C9]) {
                    f->_18C = base;
                    g_FieldingLogic._0D0[base] = g_Ball.fielderWBallIndex;
                    f->_1D7 = 1;
                    g_FieldingLogic._101[base] = 1;
                    return;
                }
            }
            if (players[0] != -1) {
                distances[0] = dolsqrtf2(SQ(g_Fielders[players[0]]._000 - g_BaseCoords[base].x) +
                                         SQ(g_Fielders[players[0]]._008 - g_BaseCoords[base].z));
                if (players[1] >= 0) {
                    distances[1] = dolsqrtf2(SQ(g_Fielders[players[1]]._000 - g_BaseCoords[base].x) +
                                             SQ(g_Fielders[players[1]]._008 - g_BaseCoords[base].z));
                }
                if (players[2] >= 0) {
                    distances[2] = dolsqrtf2(SQ(g_Fielders[players[2]]._000 - g_BaseCoords[base].x) +
                                             SQ(g_Fielders[players[2]]._008 - g_BaseCoords[base].z));
                }
                if (distances[0] < distances[1]) {
                    if (distances[0] < distances[2]) {
                        pick = players[0];
                    } else {
                        pick = players[2];
                    }
                } else if (distances[1] < distances[2]) {
                    pick = players[1];
                } else {
                    pick = players[2];
                }
                f = &g_Fielders[pick];
                f->_18C = base;
                f->_1D7 = 1;
                FielderSetState(pick, FIELDER_ACTION_COVER_BASE);
                g_FieldingLogic._0D0[base] = pick;
                if (g_FieldingLogic._0D8 == pick) {
                    g_FieldingLogic._0D8 = -1;
                    g_FieldingLogic.playerAtMoundCutoffLocation = 0;
                }
            }
        } else if (farBase >= 0) {
            pick = -1;
            for (i = 0; i < 6; i++) {
                if (g_FieldingLogic._0F8[i] == 0 || g_FieldingLogic._0F8[i] == 8 || g_FieldingLogic._0F8[i] == 9) {
                    if (g_Fielders[i]._0A8[farBase] < 20.0f) {
                        if (pick == -1) {
                            pick = i;
                        } else if (3.0f + g_Fielders[i]._0A8[farBase] < g_Fielders[pick]._0A8[farBase]) {
                            pick = i;
                        }
                    }
                }
            }
            if (pick >= 0) {
                FielderSetState(g_FieldingLogic._0D0[farBase], FIELDER_ACTION_STOP_FOR_NEW_ROLE);
                g_Fielders[g_FieldingLogic._0D0[farBase]]._1D5 = 3;
                ReleaseFielderAssignment(g_FieldingLogic._0D0[farBase]);
                f = &g_Fielders[pick];
                f->_18C = farBase;
                f->_1D7 = 1;
                FielderSetState(pick, FIELDER_ACTION_COVER_BASE);
                g_FieldingLogic._0D0[farBase] = pick;
                if (g_FieldingLogic._0D8 == pick) {
                    g_FieldingLogic._0D8 = -1;
                    g_FieldingLogic.playerAtMoundCutoffLocation = 0;
                }
            }
        } else if (g_FieldingLogic._0D8 == -1 || g_Fielders[g_FieldingLogic._0D8]._18C != 5) {
            distances[1] = distances[2] = 999.9f;
            if (g_Ball.ballState == BALL_STATE_HIT && g_Ball.ballZoneAwayFromHome <= 1) {
                return;
            }
            for (i = 0; i < 9; i++) {
                if (g_FieldingLogic._0F8[i] == 7) {
                    if (g_Fielders[i]._0B8 < 8.0f) {
                        goto done;
                    }
                    break;
                }
            }
            if (players[0] >= 0) {
                distances[0] = g_Fielders[players[0]]._0B8;
                if (players[1] >= 0) {
                    distances[1] = g_Fielders[players[1]]._0B8;
                }
                if (players[2] >= 0) {
                    // The original tests the third player but reads the second player again.
                    distances[2] = g_Fielders[players[1]]._0B8;
                }
                if (distances[0] < distances[1]) {
                    if (distances[0] < distances[2]) {
                        pick = players[0];
                    } else {
                        pick = players[2];
                    }
                } else if (distances[1] < distances[2]) {
                    pick = players[1];
                } else {
                    pick = players[2];
                }
                g_Fielders[pick]._18C = 5;
                g_Fielders[pick]._1D7 = 2;
                FielderSetState(pick, FIELDER_ACTION_WALK_TO_SPOT);
                g_FieldingLogic._0D8 = pick;
            }
        }
    }
done:
    return;
}

// .text:0x0004B8D0 size:0x13C mapped:0x8068A964
void ReleaseFielderAssignment(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s16 base = f->_18C;

    if (base < 0) {
        return;
    }
    if (base <= 3) {
        if (g_FieldingLogic._0D0[f->_18C] == fielder) {
            g_FieldingLogic._0D0[f->_18C] = -1;
            g_FieldingLogic._101[f->_18C] = 0;
        }
        f->_18C = -1;
        f->_1D7 = 0;
        if (f->_1D3 == FIELDER_ACTION_COVER_BASE) {
            FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        }
    } else if (base == 5) {
        f->_18C = -1;
        g_FieldingLogic._0D8 = -1;
        f->_1D7 = 0;
        g_FieldingLogic.playerAtMoundCutoffLocation = 0;
        if (f->_1D3 == FIELDER_ACTION_WALK_TO_SPOT) {
            FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        }
    }
}

// .text:0x0004B514 size:0x3BC mapped:0x8068A5A8
void FielderStateStartBackup(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 offset = 0.0f;

    if (FielderIsMovementBlocked(fielder) == 0) {
        if (f->_1D4 >= 2) {
            SetFielderTarget(fielder, lbl_3_data_44B4[f->_1D4].x, lbl_3_data_44B4[f->_1D4].z);
        } else {
            if (fielder == 6) {
                offset = 10.0f;
            }
            if (fielder == 8) {
                offset = -10.0f;
            }
            SetFielderTarget(fielder, f->_000 + offset, f->_008 - 20.0f);
        }
        FielderSetState(fielder, FIELDER_ACTION_BACK_UP_THROW);
    }
}

// .text:0x0004B128 size:0x3EC mapped:0x8068A1BC
void FielderStateBackUpThrow(s32 fielder) {
    f32 cx;
    f32 cz;
    f32 x;
    f32 z;
    s32 angle;

    switch (FielderIsMovementBlocked(fielder)) {
    case 2:
        return;
    case 1:
        break;
    default:
        if (g_FieldingLogic._0C4 >= 1 && g_FieldingLogic._0C4 <= 3 && g_FieldingLogic._0E6 == 1 &&
            (g_FieldingLogic._0C4 == 2 || fielder != 7)) {
            angle = Atan2Angle(g_Ball.throwDestination.x - g_Ball.AtBat_Contact_BallPos.x,
                                g_Ball.throwDestination.z - g_Ball.AtBat_Contact_BallPos.z);
            getComponentsFromSAng(angle, &cx, &cz);
            x = 20.0f * cx + g_BaseCoords[g_FieldingLogic._0C4].x;
            z = 20.0f * cz + g_BaseCoords[g_FieldingLogic._0C4].z;
            angle = Atan2Angle(x, z);
            if (angle <= 0x800 &&
                ((angle < 0x300 && fielder == 8) || (angle > 0x500 && fielder == 6) ||
                 (angle < 0x400 && (fielder == 7 || fielder == 8)) || (angle >= 0x400 && (fielder == 7 || fielder == 6)))) {
                if (z < g_BaseCoords[1].z) {
                    if (x < 0.0f) {
                        x = -35.0f;
                    } else {
                        x = 35.0f;
                    }
                    z = 30.0f;
                }
                SetFielderTarget(fielder, x, z);
            }
        }
        FielderMoveStep(fielder);
        if (g_Fielders[fielder]._068 < 5.0f) {
            FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        } else if (g_Ball.numberOfThrowsDuringPlay >= 2) {
            FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        }
        break;
    }
}

// .text:0x0004A9AC size:0x77C mapped:0x80689A40
void FielderStateBackUpFielder(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 target = g_Ball.fielderAboutToGetBall_hasBall;
    s32 kind;
    s32 i;
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;

    switch (FielderIsMovementBlocked(fielder)) {
    case 2:
        return;
    case 1:
        break;
    default:
        if (f->_1C5 == 0) {
            GetBallPathBackupSpot(fielder, &x, &z);
        } else if (target == -1) {
            x = f->_000;
            z = f->_008;
        } else if (f->_074 < 5.0f) {
            x = f->_000;
            z = f->_008;
        } else if (g_Ball.ballState == BALL_STATE_LOOSE) {
            x = 10.0f * g_Ball.ballVelocityPercent.x + g_Ball.AtBat_Contact_BallPos.x;
            z = 10.0f * g_Ball.ballVelocityPercent.z + g_Ball.AtBat_Contact_BallPos.z;
        } else if (f->_050 == 0.0f && f->_084[target] < 15.0f) {
            x = f->_000;
            z = f->_008;
        } else {
            x = 10.0f * g_Ball.ballVelocityPercent.x + g_Fielders[target]._014;
            z = 10.0f * g_Ball.ballVelocityPercent.z + g_Fielders[target]._01C;
        }
        SetFielderTarget(fielder, x, z);
        if (fielder >= 6) {
            if (target >= 6 && f->_068 < 20.0f) {
                f->_1D6 = 5;
            }
            if (f->_068 < 15.0f) {
                f->_1D6 = 7;
            } else if (f->_068 < 20.0f) {
                f->_1D6 = 6;
            }
            kind = ClassifyBallDistance(f->_070, f->_180);
            if (kind == 2) {
                f->_1D6 = 8;
            }
            if (kind == 1) {
                f->_1D6 = 5;
            }
        } else if (target <= 5 && f->_068 < 10.0f) {
            f->_1D6 = 7;
        }
        for (i = 0; i < 9; i++) {
            if (i != fielder && f->_084[i] < 3.0f) {
                f->_1D6 = 9;
                break;
            }
        }
        FielderMoveStep(fielder);
        break;
    }
    if (g_Ball.ballState != BALL_STATE_HIT && g_Ball.ballState != BALL_STATE_LOOSE) {
        FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        if (fielder <= 5) {
            f->_1D6 = 7;
        } else {
            f->_1D6 = 6;
        }
    }
    if (g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR && f->_084[target] > 5.0f + f->_074) {
        dx = g_Ball.physicsSubstruct.futureCoordsAndDist[5].pos.x - f->_000;
        dz = g_Ball.physicsSubstruct.futureCoordsAndDist[5].pos.z - f->_008;
        dx2 = dx * dx;
        dz2 = dz * dz;
        if (dolsqrtf2(dx2 + dz2) < f->_074 && f->_1C5) {
            FielderInterceptBall(fielder);
            FielderSetState(fielder, FIELDER_ACTION_AWAIT_REACTION_18);
            g_Ball.fielderAboutToGetBall_hasBall = -1;
        }
    }
}

// .text:0x0004A408 size:0x5A4 mapped:0x8068949C
void GetBallPathBackupSpot(s32 fielder, f32* x, f32* z) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 frame;
    f32 ahead;
    f32 vx;
    f32 vz;

    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
        frame = g_Ball.framesUntilBallHitsGround + 30;
        if (FielderFramesToReach(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                       g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) < g_Ball.framesUntilBallHitsGround + 30) {
            *x = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
            *z = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
        } else {
            *x = g_Ball.physicsSubstruct.futureCoordsAndDist[g_Ball.framesUntilBallHitsGround + 60].pos.x;
            *z = g_Ball.physicsSubstruct.futureCoordsAndDist[g_Ball.framesUntilBallHitsGround + 60].pos.z;
        }
        return;
    }
    if (DistToBallPath(f->_000, f->_008) < 1.0f) {
        FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        f->_1D5 = 3;
        return;
    }
    if (fielder >= 6) {
        ahead = 60.0f - dolsqrtf2(SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.x) +
                                  SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.z));
        if (ahead > 0.0f) {
            vx = g_Ball.ballVelocityPercent.x * ahead;
            vz = g_Ball.ballVelocityPercent.z * ahead;
            *x = vx + g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.x;
            *z = vz + g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.z;
            return;
        }
    }
    if (FielderFramesToReach(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.x,
                   g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.z) < 30) {
        *x = g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.x;
        *z = g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.z;
    } else {
        *x = g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.x;
        *z = g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.z;
    }
}

// .text:0x0004A124 size:0x2E4 mapped:0x806891B8
void AssignOutfieldRoles(void) {
    s32 i;

    if (g_Ball.hitClassification3 == 5) {
        if (g_FieldingLogic._0F8[2] == 1 || g_FieldingLogic._0F8[2] == 10 || g_FieldingLogic._0F8[2] == 11) {
            SetFielderAssignment(8, 0);
            SetFielderAssignment(6, 7);
            SetFielderAssignment(7, 1);
        } else if (g_FieldingLogic._0F8[4] == 1 || g_FieldingLogic._0F8[4] == 10 || g_FieldingLogic._0F8[4] == 11) {
            SetFielderAssignment(6, 0);
            SetFielderAssignment(7, 1);
            SetFielderAssignment(8, 4);
        } else {
            SetFielderAssignment(7, 0);
            if (g_Ball.Hit_HorizontalAngle < 0x400) {
                SetFielderAssignment(8, 0);
                SetFielderAssignment(6, 7);
            } else {
                SetFielderAssignment(6, 0);
                SetFielderAssignment(8, 4);
            }
        }
    } else if (g_Ball.hitClassification3 == 6) {
        SetFielderAssignment(7, 0);
        if (g_Ball.Hit_HorizontalAngle >= 0x3E0 && g_Ball.Hit_HorizontalAngle < 0x420) {
            SetFielderAssignment(8, 0);
            SetFielderAssignment(6, 0);
        } else if (g_Ball.Hit_HorizontalAngle < 0x400) {
            SetFielderAssignment(8, 0);
            SetFielderAssignment(6, 7);
        } else {
            SetFielderAssignment(6, 0);
            SetFielderAssignment(8, 6);
        }
    } else if (g_Ball.hitClassification3 == 7) {
        if (g_FieldingLogic._0F8[1] != 1 && g_FieldingLogic._0F8[1] != 10 && g_FieldingLogic._0F8[1] != 11) {
            SetFielderAssignment(8, 0);
            SetFielderAssignment(6, 1);
            SetFielderAssignment(7, 1);
        } else {
            SetFielderAssignment(6, 1);
            SetFielderAssignment(7, 1);
            SetFielderAssignment(8, 1);
        }
    } else if (g_Ball.hitClassification3 == 8) {
        if (g_FieldingLogic._0F8[1] != 1 && g_FieldingLogic._0F8[1] != 10 && g_FieldingLogic._0F8[1] != 11) {
            SetFielderAssignment(6, 0);
            SetFielderAssignment(7, 1);
            SetFielderAssignment(8, 1);
        } else {
            SetFielderAssignment(6, 1);
            SetFielderAssignment(7, 1);
            SetFielderAssignment(8, 1);
        }
    } else {
        SetFielderAssignment(6, 1);
        SetFielderAssignment(7, 1);
        SetFielderAssignment(8, 4);
        for (i = 2; i < 6; i++) {
            SetFielderAssignment(i, 0);
        }
    }
}

// .text:0x00049F40 size:0x1E4 mapped:0x80688FD4
void SetFielderAssignment(s32 fielder, s32 kind) {
    if (g_FieldingLogic._0F8[fielder] != 0) {
        return;
    }
    g_Fielders[fielder]._1D4 = kind;
    if (kind == 0) {
        if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
            FielderSetState(fielder, FIELDER_ACTION_CHASE_BALL);
        } else {
            FielderSetState(fielder, FIELDER_ACTION_BACK_UP_OUTFIELD);
        }
    } else if (kind == 1) {
        FielderSetState(fielder, FIELDER_ACTION_START_BACKUP_8);
    } else {
        FielderSetState(fielder, FIELDER_ACTION_START_BACKUP_7);
        if (kind == 2 || kind == 4) {
            g_Fielders[fielder]._190 = 1;
        }
        if (kind == 3 || kind == 5) {
            g_Fielders[fielder]._190 = 3;
        }
        if (kind == 6 || kind == 7) {
            g_Fielders[fielder]._190 = 2;
        }
    }
}

// .text:0x00049F3C size:0x4 mapped:0x80688FD0
// The 30 dead stores stand in for code the original compiled to nothing: with fewer,
// MWCC inlines this empty function into FieldersStepPlayFrame, where the target calls it.
void fn_3_49F3C(void) {
    int d;

    d = 0; d = 1; d = 2; d = 3; d = 4; d = 5;
    d = 6; d = 7; d = 8; d = 9; d = 10; d = 11;
    d = 12; d = 13; d = 14; d = 15; d = 16; d = 17;
    d = 18; d = 19; d = 20; d = 21; d = 22; d = 23;
    d = 24; d = 25; d = 26; d = 27; d = 28; d = 29;
}

// .text:0x00049EA8 size:0x94 mapped:0x80688F3C
void SendOutfielderToShallowSpot(s32 fielder) {
    if (g_FieldingLogic._0F8[fielder] == 9) {
        return;
    }
    g_Fielders[fielder]._18C = 7;
    FielderSetState(fielder, FIELDER_ACTION_WALK_TO_SPOT);
    g_Fielders[fielder]._1D6 = 0;
    g_Fielders[fielder]._190 = -1;
}

// .text:0x00049C18 size:0x290 mapped:0x80688CAC
void FielderStateBackUpOutfield(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    struct _VecXYZ pos;
    f32 x;
    f32 z;

    switch (FielderIsMovementBlocked(fielder)) {
    case 2:
        return;
    case 1:
        break;
    default:
        if (f->_1FF == 0) {
            GetOutfieldBackupSpot(fielder, &pos);
            x = pos.x;
            z = pos.z;
            SetFielderTarget(fielder, x, z);
            f->_1FF = 1;
        }
        if (f->_1FF == 1) {
            FielderMoveStep(fielder);
            CheckStopOutfieldBackup(fielder);
        }
        break;
    }
    if (g_Ball.ballState != BALL_STATE_HIT && g_Ball.ballState != BALL_STATE_LOOSE) {
        FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        if (fielder <= 5) {
            f->_1D6 = 7;
        } else {
            f->_1D6 = 6;
        }
    }
}

// .text:0x000499C4 size:0x254 mapped:0x80688A58
void GetOutfieldBackupSpot(s32 fielder, struct _VecXYZ* out) {
    InMemFielderType* holder;
    InMemFielderType* f = &g_Fielders[fielder];
    s32 idx = g_FieldingLogic._0B0;
    s32 found;
    s32 frame;
    s32 i;
    f32 len;
    f32 nx;
    f32 nz;

    out->y = 0.0f;
    if (g_FieldingLogic._0B2 >= 0) {
        idx = g_FieldingLogic._0B2;
    }
    found = 0;
    holder = &g_Fielders[idx];
    frame = holder->_186 - g_Ball.framesSinceHit;
    if (frame > 0) {
        f32 limit = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist + lbl_3_data_4930[0];
        for (i = frame + 1; i < 360; i += 3) {
            if (limit < g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist) {
                break;
            }
        }
        if (i < 360) {
            found = i;
        }
    }
    if (found == 0) {
        frame = f->_186 - g_Ball.framesSinceHit;
        if (frame <= 0) {
            frame = 90;
        } else if (frame >= 360) {
            frame = 359;
        }
        len = dolsqrtf2(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x *
                            g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x +
                        g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z *
                            g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
        nx = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x / len;
        nz = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z / len;
        len += lbl_3_data_4930[0];
        out->x = nx * len;
        out->z = nz * len;
    } else {
        out->x = g_Ball.physicsSubstruct.futureCoordsAndDist[found].pos.x;
        out->z = g_Ball.physicsSubstruct.futureCoordsAndDist[found].pos.z;
    }
}

// .text:0x000494F4 size:0x4D0 mapped:0x80688588
void CheckStopOutfieldBackup(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_Ball.pauseBallMovementWhenInPlant) {
        f32 dz;
        f32 dx;
        f32 dist;
        f32 reach;
        dx = g_Ball.AtBat_Contact_BallPos.x - f->_000;
        dz = g_Ball.AtBat_Contact_BallPos.z - f->_008;
        dist = dolsqrtf2(dx * dx + dz * dz);

        if (dist < lbl_3_data_4930[37]) {
            goto stop;
        }
        reach = lbl_3_data_4930[36] - 1.0f;
        dx = reach * (dx / dist) + f->_000;
        dz = reach * (dz / dist) + f->_008;
        SetFielderTarget(fielder, dx, dz);
    }
    if (g_Ball.hitWallInd) {
        if (f->_074 < lbl_3_data_4930[1]) {
            goto stop;
        }
    } else if (dolsqrtf2(SQ(g_Ball.AtBat_Contact_BallPos.x - g_Ball.ballWillHitBallPos.x) +
                         SQ(g_Ball.AtBat_Contact_BallPos.z - g_Ball.ballWillHitBallPos.z)) < lbl_3_data_4930[2] &&
               f->_07C < lbl_3_data_4930[3]) {
        goto stop;
    }
    if (g_Ball.hitClassification1 == 2 && f->_07C < lbl_3_data_4930[3]) {
        goto stop;
    }
    return;
stop:
    FielderStopMoving(fielder);
}

// The base a fielder should cover for the lead runner still advancing
static inline s32 getBaseToCover(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD &&
            (!(g_Runners[i].fractionalBasesRan >= 3.7f) || g_Runners[i].runningDirectionCode != 1 ||
             g_Runners[i].tagUpInd == TAG_UP_TYPE_TAGGED)) {
            if (g_Runners[i].fractionalBasesRan >= 3.0f) {
                return 0;
            }
            if (g_Runners[i].tagUpInd == TAG_UP_TYPE_TAGGED && g_Runners[i].percentTowardsNextBase >= 0.7f) {
                return g_Runners[i].startingBase_baseAchieved;
            }
            if (g_Runners[i].fractionalBasesRan >= 2.0f) {
                if (g_Runners[i].fractionalBasesRan >= 2.7f && g_Runners[i].runningDirectionCode == 1) {
                    return 0;
                }
                return 3;
            }
            if (g_Runners[i].fractionalBasesRan >= 1.7f && g_Runners[i].runningDirectionCode == 1) {
                return 3;
            }
            return 2;
        }
    }
    return 4;
}

// .text:0x00048A54 size:0xAA0 mapped:0x80687AE8
void FielderStateStartCutoff(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 dist;

    if (FielderIsMovementBlocked(fielder) == 0 && f->_252 == 0) {
        f->_18E = getBaseToCover();
        if (g_FieldingLogic._0BE < 0) {
            if (GetCutoffSpot(fielder, &x, &z)) {
                SetFielderTarget(fielder, x, z);
                g_FieldingLogic._0BE = fielder;
                FielderSetState(fielder, FIELDER_ACTION_CUTOFF);
                FielderStateCutoff(fielder);
                if (g_FieldingLogic._0D8 == fielder || f->_18C >= 0) {
                    ReleaseFielderAssignment(fielder);
                }
            }
        } else if (g_FieldingLogic._0C4 == 6) {
            FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
            g_Fielders[fielder]._1D5 = 4;
        } else if (GetCutoffSpot(fielder, &x, &z)) {
            dx = x - f->_000;
            dz = z - f->_008;
            dx2 = dx * dx;
            dz2 = dz * dz;
            dist = dolsqrtf2(dx2 + dz2);
            if (dist < g_Fielders[g_FieldingLogic._0BE]._068) {
                if (g_Ball.fielderWBallIndex != g_FieldingLogic._0BE) {
                    FielderSetState(g_FieldingLogic._0BE, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
                    g_Fielders[g_FieldingLogic._0BE]._1D5 = 4;
                }
                g_Fielders[g_FieldingLogic._0BE]._18C = -1;
                g_Fielders[g_FieldingLogic._0BE]._1D7 = 0;
                SetFielderTarget(fielder, x, z);
                g_FieldingLogic._0BE = fielder;
                FielderSetState(fielder, FIELDER_ACTION_CUTOFF);
                FielderStateCutoff(fielder);
                if (g_FieldingLogic._0D8 == fielder || f->_18C >= 0) {
                    ReleaseFielderAssignment(fielder);
                }
            } else {
                FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
                g_Fielders[fielder]._1D5 = 4;
            }
        }
    }
}

// .text:0x00048480 size:0x5D4 mapped:0x80687514
void FielderStateCutoff(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    switch (FielderIsMovementBlocked(fielder)) {
    case 2:
        return;
    case 1:
        break;
    default:
        if (g_FieldingLogic._0C4 == 6) {
            CutoffAdjustToThrow(fielder);
            FielderBufferThrowInput();
        } else if (g_Strikes.outs < 3) {
            UpdateCutoffTarget(fielder);
            FielderMoveStep(fielder);
        }
        if (f->_050 != 0.0f) {
            f->_17E = f->_068 / f->_050;
        }
        break;
    }
    if (g_Ball.ballState != BALL_STATE_HIT && g_FieldingLogic._0C4 != 6 && g_Ball.ballZoneAwayFromHome <= 1) {
        f->_18C = -1;
        f->_1D7 = 0;
        FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        g_FieldingLogic._0BE = -1;
    } else if (g_Ball.ballState == BALL_STATE_HELD && g_Fielders[g_Ball.fielderWBallIndex]._0A8[f->_18E] < 15.0f &&
               g_FieldingLogic._0C4 != 6) {
        LeaveCutoffSpot(fielder);
        g_FieldingLogic._0C0 = 90;
    } else if (g_Ball.ballState == BALL_STATE_THROWN && g_FieldingLogic._0C4 != 6) {
        LeaveCutoffSpot(fielder);
    }
    if (g_Ball.fielderBeingThrownTo == fielder) {
        CheckThrowGotAway();
    }
}

// .text:0x000483CC size:0xB4 mapped:0x80687460
void LeaveCutoffSpot(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    f->_18C = FielderChooseSharedSpot(fielder);
    f->_1D7 = 2;
    FielderSetState(fielder, FIELDER_ACTION_WALK_TO_SPOT);
    f->_1D6 = 0;
    g_FieldingLogic._0BE = -1;
}

// .text:0x000480B8 size:0x314 mapped:0x8068714C
void UpdateCutoffTarget(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 base;
    f32 x;
    f32 z;

    base = getBaseToCover();
    if (base != -1) {
        f->_18E = base;
        if (GetCutoffSpot(fielder, &x, &z)) {
            SetFielderTarget(fielder, x, z);
        }
    }
}

// .text:0x00047778 size:0x940 mapped:0x8068680C
void AssignRelayAndPitcherBackup(void) {
    if (g_Ball.hitClassification2 != 5 && g_Ball.hitClassification2 != 6 && g_Ball.hitClassification2 != 8) {
        return;
    }
    if (g_FieldingLogic._0F8[3] == 1 || g_FieldingLogic._0F8[3] == 10 || g_FieldingLogic._0F8[3] == 11) {
        if (g_Fielders[5]._18C != -1) {
            g_Fielders[3]._18C = 6;
            g_Fielders[3]._1D7 = 2;
        } else {
            g_Fielders[5]._18C = 6;
            g_Fielders[5]._1D7 = 2;
            if (g_FieldingLogic._0F8[5] == 0) {
                FielderSetState(5, FIELDER_ACTION_START_CUTOFF);
            }
        }
    } else if (g_FieldingLogic._0F8[5] == 1 || g_FieldingLogic._0F8[5] == 10 || g_FieldingLogic._0F8[5] == 11) {
        if (g_Fielders[3]._18C != -1) {
            g_Fielders[5]._18C = 6;
            g_Fielders[5]._1D7 = 2;
        } else {
            g_Fielders[3]._18C = 6;
            g_Fielders[3]._1D7 = 2;
            if (g_FieldingLogic._0F8[3] == 0) {
                FielderSetState(3, FIELDER_ACTION_START_CUTOFF);
            }
        }
    } else if (g_Ball.Hit_HorizontalAngle < 0x400) {
        if (g_Fielders[3]._18C == 1 &&
            (g_FieldingLogic._0F8[2] == 1 || g_FieldingLogic._0F8[2] == 10 || g_FieldingLogic._0F8[2] == 11)) {
            g_Fielders[2]._18C = 6;
            g_Fielders[2]._1D7 = 2;
        } else {
            g_Fielders[3]._18C = 6;
            g_Fielders[3]._1D7 = 2;
            if (g_FieldingLogic._0F8[3] == 0) {
                FielderSetState(3, FIELDER_ACTION_START_CUTOFF);
            }
        }
    } else if (g_Fielders[5]._18C == 3 &&
               (g_FieldingLogic._0F8[4] == 1 || g_FieldingLogic._0F8[4] == 10 || g_FieldingLogic._0F8[4] == 11)) {
        g_Fielders[4]._18C = 6;
        g_Fielders[4]._1D7 = 2;
    } else {
        g_Fielders[5]._18C = 6;
        g_Fielders[5]._1D7 = 2;
        if (g_FieldingLogic._0F8[5] == 0) {
            FielderSetState(5, FIELDER_ACTION_START_CUTOFF);
        }
    }
    if (g_FieldingLogic._0F8[0] == 0) {
        g_Fielders[0]._18C = 15;
        if (g_Ball.Hit_HorizontalAngle < 0x320) {
            SetFielderTarget(0, 6.0f, 16.0f);
        } else if (g_Ball.Hit_HorizontalAngle < 0x400) {
            SetFielderTarget(0, 3.0f, 21.0f);
        } else if (g_Ball.Hit_HorizontalAngle < 0x4E0) {
            SetFielderTarget(0, -3.0f, 21.0f);
        } else {
            SetFielderTarget(0, -6.0f, 16.0f);
        }
        FielderSetState(0, FIELDER_ACTION_WALK_TO_SPOT);
    }
}

// .text:0x00047628 size:0x150 mapped:0x806866BC
s32 GetLeadRunnerThrowBase(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            InMemRunnerType* r;
            f32 bases;

            if (g_Runners[i].fractionalBasesRan >= 3.7f && g_Runners[i].runningDirectionCode == 1 && g_Runners[i].tagUpInd != TAG_UP_TYPE_TAGGED) {
                continue;
            }
            r = &g_Runners[i];
            bases = r->fractionalBasesRan;
            if (bases >= 3.0f) {
                return 0;
            }
            if (r->tagUpInd == TAG_UP_TYPE_TAGGED && r->percentTowardsNextBase >= 0.7f) {
                return r->startingBase_baseAchieved;
            }
            if (bases >= 2.0f) {
                if (bases >= 2.7f && g_Runners[i].runningDirectionCode == 1) {
                    return 0;
                }
                return 3;
            }
            if (bases >= 1.7f && g_Runners[i].runningDirectionCode == 1) {
                return 3;
            }
            return 2;
        }
    }
    return 4;
}

// .text:0x00046E08 size:0x820 mapped:0x80685E9C
// Where the ball will be once fielded, for a fielder covering a base
static inline void estimateBallSpot(f32* x, f32* z) {
    InMemFielderType* lead = &g_Fielders[g_FieldingLogic._0B0];
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 len;

    if (g_Ball.fielderWBallIndex >= 0) {
        *x = g_Ball.AtBat_Contact_BallPos.x;
        *z = g_Ball.AtBat_Contact_BallPos.z;
    } else if (g_Ball.ballState == BALL_STATE_THROWN) {
        *x = g_Ball.throwStartingLocation.x;
        *z = g_Ball.deadballLastLoc.x;
    } else if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
        *x = g_Fielders[g_Ball.fielderAboutToGetBall_hasBall]._000;
        *z = g_Fielders[g_Ball.fielderAboutToGetBall_hasBall]._008;
    } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
        *x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
        *z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
    } else {
        dx = g_Ball.AtBat_Contact_BallPos.x - lead->_000;
        dz = g_Ball.AtBat_Contact_BallPos.z - lead->_008;
        dx2 = dx * dx;
        dz2 = dz * dz;
        len = dolsqrtf2(dx2 + dz2);
        if (len == 0.0f) {
            *x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            *z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
        } else if (g_Ball.ballVelocity <= 0.01f) {
            *x = g_Ball.AtBat_Contact_BallPos.x;
            *z = g_Ball.AtBat_Contact_BallPos.z;
        } else {
            len /= g_Ball.ballVelocity;
            *x = g_Ball.physicsSubstruct.velocity.x * len + g_Ball.AtBat_Contact_BallPos.x;
            *z = g_Ball.physicsSubstruct.velocity.z * len + g_Ball.AtBat_Contact_BallPos.z;
        }
    }
}

BOOL GetCutoffSpot(s32 fielder, f32* x, f32* z) {
    InMemFielderType* f = &g_Fielders[fielder];
    BOOL nearBase = FALSE;
    f32 ballX;
    f32 ballZ;
    f32 baseX;
    f32 baseZ;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 len;
    f32 ratio;
    int i;

    if (f->_1C5) {
        if (!GetCpuCutoffBallSpot(&ballX, &ballZ)) {
            return FALSE;
        }
    } else {
        estimateBallSpot(&ballX, &ballZ);
    }

    baseX = g_BaseCoords[f->_18E].x;
    baseZ = g_BaseCoords[f->_18E].z;
    switch (f->_18E) {
    case 0:
        *x = 4.0f * (ballX / 9.0f);
        *z = 4.0f * (ballZ / 9.0f);
        len = dolsqrtf2(*x * *x + *z * *z);
        if (len > 58.0f) {
            ratio = len / 58.0f;
            if (ratio > 1.0f) {
                *x /= ratio;
                *z /= ratio;
            }
        }
        break;
    case 1:
        *x = baseX + (ballX - baseX) / 2.0f;
        *z = baseZ + (ballZ - baseZ) / 2.0f;
        break;
    case 2:
        *x = baseX + (ballX - baseX) / 4.0f;
        *z = baseZ + (ballZ - baseZ) / 4.0f;
        break;
    case 3:
        if (f->_180 < 0x480) {
            *x = baseX + (ballX - baseX) / 2.0f;
            *z = baseZ + (ballZ - baseZ) / 2.0f;
        } else {
            *x = baseX + (ballX - baseX) / 3.0f;
            *z = baseZ + (ballZ - baseZ) / 3.0f;
        }
        break;
    case 4:
        *x = baseX + (ballX - baseX) / 2.5f;
        *z = baseZ + (ballZ - baseZ) / 2.5f;
        break;
    }

    for (i = 1; i < 4; i++) {
        if (*z > g_BaseCoords[i].z - 5.0f && *z < 5.0f + g_BaseCoords[i].z) {
            if (*x > g_BaseCoords[i].x - 5.0f && *x < 5.0f + g_BaseCoords[i].x) {
                nearBase = TRUE;
            }
        }
    }

    if (nearBase) {
        switch (f->_18E) {
        case 0:
            *x = ballX / 1.5f;
            *z = ballZ / 1.5f;
            break;
        case 1:
            *x = baseX + (ballX - baseX) / 1.7f;
            *z = baseZ + (ballZ - baseZ) / 1.7f;
            break;
        case 2:
            *x = baseX + (ballX - baseX) / 3.5f;
            *z = baseZ + (ballZ - baseZ) / 3.5f;
            break;
        case 3:
            *x = baseX + (ballX - baseX) / 1.7f;
            *z = baseZ + (ballZ - baseZ) / 1.7f;
            break;
        case 4:
            *x = baseX + (ballX - baseX) / 2.0f;
            *z = baseZ + (ballZ - baseZ) / 2.0f;
            break;
        }
        return TRUE;
    }

    dx = *x - f->_014;
    dz = *z - f->_01C;
    dx2 = dx * dx;
    dz2 = dz * dz;
    len = dolsqrtf2(dx2 + dz2);
    if (len < 5.0f) {
        *x = f->_014;
        *z = f->_01C;
    }
    return TRUE;
}

// .text:0x00046ABC size:0x34C mapped:0x80685B50
void CutoffAdjustToThrow(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 t;
    f32 z;
    f32 x;

    if (g_Ball.framesSinceThrowStarted == 5 && g_Ball.ballVelocity != 0.0f) {
        t = f->_074 / g_Ball.ballVelocity;
        x = g_Ball.physicsSubstruct.velocity.x * t + g_Ball.AtBat_Contact_BallPos.x;
        z = g_Ball.physicsSubstruct.velocity.z * t + g_Ball.AtBat_Contact_BallPos.z;
        dx = f->_000 - x;
        dz = f->_008 - z;
        dx2 = dx * dx;
        dz2 = dz * dz;
        if (dolsqrtf2(dx2 + dz2) > f->_0E8) {
            f->_1E9 = 1;
            SetFielderTarget(fielder, x, z);
        }
    }
    FielderMoveStep(fielder);
    if (f->_1E9 != 0 && f->_050 == 0.0f) {
        f->_1E9 = 0;
    }
    if (g_Ball.fielderBeingThrownTo == fielder) {
        CheckThrowGotAway();
    }
}

// .text:0x000468DC size:0x1E0 mapped:0x80685970
BOOL GetCpuCutoffBallSpot(f32* x, f32* z) {
    if (g_Ball.fielderWBallIndex >= 0) {
        *x = g_Ball.AtBat_Contact_BallPos.x;
        *z = g_Ball.AtBat_Contact_BallPos.z;
    } else if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
        *x = g_Fielders[g_Ball.fielderAboutToGetBall_hasBall]._014;
        *z = g_Fielders[g_Ball.fielderAboutToGetBall_hasBall]._01C;
    } else if (g_FieldingLogic._0F8[7] == 1) {
        if (g_FieldingLogic._0F8[8] == 1) {
            if (g_Fielders[7]._17E == -1 || g_Fielders[8]._17E == -1) {
                return FALSE;
            }
            if (g_Fielders[7]._17E < g_Fielders[8]._17E) {
                *x = g_Fielders[7]._014;
                *z = g_Fielders[7]._01C;
            } else {
                *x = g_Fielders[8]._014;
                *z = g_Fielders[8]._01C;
            }
        } else if (g_FieldingLogic._0F8[6] == 1) {
            if (g_Fielders[7]._17E == -1 || g_Fielders[6]._17E == -1) {
                return FALSE;
            }
            if (g_Fielders[7]._17E < g_Fielders[6]._17E) {
                *x = g_Fielders[7]._014;
                *z = g_Fielders[7]._01C;
            } else {
                *x = g_Fielders[6]._014;
                *z = g_Fielders[6]._01C;
            }
        } else {
            if (g_Fielders[7]._17E == -1) {
                return FALSE;
            }
            *x = g_Fielders[7]._014;
            *z = g_Fielders[7]._01C;
        }
    } else if (g_FieldingLogic._0F8[8] == 1) {
        if (g_Fielders[8]._17E == -1) {
            return FALSE;
        }
        *x = g_Fielders[8]._014;
        *z = g_Fielders[8]._01C;
    } else {
        if (g_Fielders[6]._17E == -1) {
            return FALSE;
        }
        *x = g_Fielders[6]._014;
        *z = g_Fielders[6]._01C;
    }
    return TRUE;
}

// .text:0x00046688 size:0x254 mapped:0x8068571C
BOOL EstimateFieldedBallSpot(f32* x, f32* z) {
    InMemFielderType* f = &g_Fielders[g_FieldingLogic._0B0];
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 dist;
    f32 t;

    if (g_Ball.fielderWBallIndex >= 0) {
        *x = g_Ball.AtBat_Contact_BallPos.x;
        *z = g_Ball.AtBat_Contact_BallPos.z;
    } else if (g_Ball.ballState == BALL_STATE_THROWN) {
        *x = g_Ball.throwStartingLocation.x;
        *z = g_Ball.deadballLastLoc.x;
    } else if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
        *x = g_Fielders[g_Ball.fielderAboutToGetBall_hasBall]._000;
        *z = g_Fielders[g_Ball.fielderAboutToGetBall_hasBall]._008;
    } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
        *x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
        *z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
    } else {
        dx = g_Ball.AtBat_Contact_BallPos.x - f->_000;
        dz = g_Ball.AtBat_Contact_BallPos.z - f->_008;
        dx2 = dx * dx;
        dz2 = dz * dz;
        dist = dolsqrtf2(dx2 + dz2);
        if (dist == 0.0f) {
            *x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            *z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
        } else if (g_Ball.ballVelocity <= 0.01f) {
            *x = g_Ball.AtBat_Contact_BallPos.x;
            *z = g_Ball.AtBat_Contact_BallPos.z;
        } else {
            t = dist / g_Ball.ballVelocity;
            *x = g_Ball.physicsSubstruct.velocity.x * t + g_Ball.AtBat_Contact_BallPos.x;
            *z = g_Ball.physicsSubstruct.velocity.z * t + g_Ball.AtBat_Contact_BallPos.z;
        }
    }
    return TRUE;
}

// .text:0x00045E98 size:0x7F0 mapped:0x80684F2C
void UpdateCutoffAssignment(void) {
    InMemFielderType* f;
    InMemFielderType* lead;
    s32 shift = FALSE;
    s32 cand[3];
    s32 count;
    s32 best;
    s32 i;
    f32 bestDist;
    f32 dist;
    f32 dx;
    f32 dz;
    f32 tx;
    f32 tz;

    if (g_FieldingLogic._0C0 != 0) {
        g_FieldingLogic._0C0--;
    }
    if (g_FieldingLogic._0C4 == 6) {
        return;
    }
    if (g_Ball.fielderWBallIndex == g_FieldingLogic._0BE) {
        g_FieldingLogic._0BE = -1;
    }
    if (g_FieldingLogic._0BE == -1) {
        if (g_FieldingLogic._0C4 >= 0) {
            return;
        }
        for (i = 0; i < 6; i++) {
            f = &g_Fielders[i];
            if (f->_18C == 6) {
                if (!(f->_1D3 == FIELDER_ACTION_AWAIT_REACTION || f->_1D3 == FIELDER_ACTION_PLAYER_CHASE || f->_1D3 == FIELDER_ACTION_BACK_UP_PLAY || f->_1D3 == FIELDER_ACTION_ASSISTED_CHASE_21 || f->_1D3 == FIELDER_ACTION_ASSISTED_CHASE_22 ||
                      f->_1D3 == FIELDER_ACTION_ASSISTED_CHASE_23 || f->_1D3 == FIELDER_ACTION_STOP_FOR_NEW_ROLE || f->_1D3 == FIELDER_ACTION_IDLE)) {
                    return;
                }
                f->_18C = -1;
            }
        }
        if (g_Ball.ballZoneAwayFromHome >= 3) {
            shift = TRUE;
        } else {
            if (g_Ball.ballZoneAwayFromHome <= 1) {
                return;
            }
            if (g_Ball.fielderWBallIndex >= 0) {
                return;
            }
            if (g_Ball.ballState == BALL_STATE_HIT && g_Ball.ballZoneAwayFromHome >= 2) {
                shift = TRUE;
            }
            for (i = 0; i < 6; i++) {
                if (g_FieldingLogic._0F8[i] == 1 || g_FieldingLogic._0F8[i] == 10) {
                    break;
                }
            }
            if (i == 6) {
                for (i = 6; i < 9; i++) {
                    if (g_FieldingLogic._0F8[i] == 1 || g_FieldingLogic._0F8[i] == 10) {
                        break;
                    }
                }
                if (i <= 8) {
                    shift = TRUE;
                }
            }
        }
        if (shift && g_FieldingLogic._0C0 == 0) {
            cand[2] = -1;
            cand[1] = -1;
            cand[0] = -1;
            count = 0;
            bestDist = 0.0f;
            for (i = 2; i < 6; i++) {
                if ((g_FieldingLogic._0F8[i] == 0 || g_FieldingLogic._0F8[i] == 8 || g_FieldingLogic._0F8[i] == 9) &&
                    g_Fielders[i]._1ED == 0) {
                    cand[count] = i;
                    count++;
                }
                if (count == 3) {
                    break;
                }
            }
            if (count > 0) {
                tx = 40.0f * g_Ball.AtBat_Contact_BallPos.x / g_Ball.ballDistanceFromHome;
                tz = 40.0f * g_Ball.AtBat_Contact_BallPos.z / g_Ball.ballDistanceFromHome;
                best = cand[0];
                for (i = 0; i < 3; i++) {
                    if (cand[i] >= 0) {
                        dx = g_Fielders[cand[i]]._000 - tx;
                        dz = g_Fielders[cand[i]]._008 - tz;
                        dx *= dx;
                        dz *= dz;
                        dist = dolsqrtf2(dx + dz);
                        if (i == 0) {
                            bestDist = dist;
                        } else if (dist < bestDist) {
                            bestDist = dist;
                            best = cand[i];
                        }
                    }
                }
                FielderSetState(best, FIELDER_ACTION_START_CUTOFF);
                g_FieldingLogic._146 = lbl_3_data_49DC[43];
            }
        }
    } else if (g_FieldingLogic._146 == 0) {
        lead = &g_Fielders[g_FieldingLogic._0BE];
        tx = lead->_014;
        tz = lead->_01C;
        for (i = 2; i < 6; i++) {
            if (g_FieldingLogic._0BE != i &&
                (g_FieldingLogic._0F8[i] == 0 || g_FieldingLogic._0F8[i] == 8 || g_FieldingLogic._0F8[i] == 9) &&
                g_Fielders[i]._1ED == 0) {
                dx = tx - g_Fielders[i]._000;
                dz = tz - g_Fielders[i]._008;
                dx *= dx;
                dz *= dz;
                if (dolsqrtf2(dx + dz) < g_Fielders[g_FieldingLogic._0BE]._068) {
                    FielderSetState(i, FIELDER_ACTION_START_CUTOFF);
                    g_FieldingLogic._146 = lbl_3_data_49DC[43];
                    return;
                }
            }
        }
    }
}

// .text:0x00045B88 size:0x310 mapped:0x80684C1C
void FielderStateInterceptThrow(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    g_FieldingLogic._13C = 0;
    if (f->_1FF == 0) {
        f->_1FF = 1;
        f->_202[0] = 1;
        g_FieldingLogic._0B0 = fielder;
        SetThrowInterceptTarget(fielder);
    }
    switch (FielderIsMovementBlocked(fielder)) {
    case 2:
        return;
    case 1:
        break;
    default:
        if (f->_202[0] != 0) {
            FielderMoveStep(fielder);
            if (g_FieldingLogic._14A & 0x100) {
                g_FieldingLogic._13C = 1;
            }
        }
        break;
    }
    if (g_Ball.ballState != BALL_STATE_THROWN) {
        g_FieldingLogic._0C2 = -1;
        f->_202[0] = 0;
        FielderSetState(fielder, FIELDER_ACTION_PICK_SUPPORT_ROLE);
    }
}

// .text:0x0004597C size:0x20C mapped:0x80684A10
void SetThrowInterceptTarget(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    VecXZ out;
    VecXZ path[2];
    VecXZ perp[2];
    f32 dx;
    f32 dz;
    f32 x;
    f32 z;

    path[0].x = g_Ball.AtBat_Contact_BallPos.x;
    path[0].z = g_Ball.AtBat_Contact_BallPos.z;
    path[1].x = g_Ball.throwTarget.x;
    path[1].z = g_Ball.throwTarget.z;
    dx = -(path[1].z - path[0].z);
    dz = path[1].x - path[0].x;
    perp[0].x = f->_000;
    perp[0].z = f->_008;
    perp[1].x = f->_000 + dx;
    perp[1].z = f->_008 + dz;
    calculateLineIntersection(&out, path, perp);
    x = out.x;
    z = out.z;
    SetFielderTarget(fielder, x, z);
}

// .text:0x00045860 size:0x11C mapped:0x806848F4
void FielderStateChaseBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_Ball.framesSinceHit >= f->_1D2 && FielderIsMovementBlocked(fielder) == 0) {
        FielderChaseBallPath(fielder);
        FielderStateAwaitReaction(fielder);
        if (f->_1C5) {
            FielderSetState(fielder, FIELDER_ACTION_AWAIT_REACTION);
        } else {
            FielderSetState(fielder, FIELDER_ACTION_BACK_UP_PLAY);
        }
    }
}

// .text:0x000455B4 size:0x2AC mapped:0x80684648
void FielderStateChaseShortBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_Ball.framesSinceHit >= f->_1D2 && FielderIsMovementBlocked(fielder) == 0) {
        FielderChaseBallPath(fielder);
        if (dolsqrtf2(f->_014 * f->_014 + f->_01C * f->_01C) > 20.0f) {
            FielderStopMoving(0);
            FielderSetState(fielder, FIELDER_ACTION_PICK_SUPPORT_ROLE);
        } else {
            FielderStateAwaitReaction(fielder);
            if (f->_1C5) {
                FielderSetState(fielder, FIELDER_ACTION_AWAIT_REACTION);
            } else {
                FielderSetState(fielder, FIELDER_ACTION_BACK_UP_PLAY);
            }
        }
    }
}

// .text:0x00045394 size:0x220 mapped:0x80684428
void FielderStateAwaitReaction(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_FieldingLogic._107 == 3 && g_Ball.framesSinceHit < 145 && fielder == 1) {
        return;
    }
    if (g_Ball.framesSinceHit <= 0) {
        return;
    }
    if (f->_1DF) {
        if (f->_194 < 0x7FFE) {
            f->_194++;
        } else {
            f->_194 = 0x7FFF;
        }
        if (f->_194 < f->_196) {
            if (g_Ball.ballState == BALL_STATE_HELD) {
                f->_194 = f->_196;
            }
            return;
        }
        f->_194 = 0;
        f->_1DF = 0;
    }
    switch (FielderIsMovementBlocked(fielder)) {
    case 2:
        return;
    case 1:
        break;
    default:
        if (f->_1ED == 0) {
            FielderPursueBall(fielder);
        }
        if (!g_d_GameSettings.minigamesEnabled) {
            FielderPickNextAction(fielder);
        }
        if (g_d_GameSettings.minigamesEnabled) {
            if (g_Ball.deadBallReason) {
                FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
            }
            return;
        }
        break;
    }
    if (g_Ball.deadBallReason) {
        FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
    } else {
        FielderUpdateBaseCover(fielder);
    }
}

// .text:0x000447C4 size:0xBD0 mapped:0x80683858
void FielderChaseBallPath(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    BOOL anyFielder = FALSE;
    s32 frame;
    f32 x;
    f32 z;
    f32 dist;
    f32 wallDist;
    f32 len;
    f32 px;
    f32 pz;

    frame = f->_186 - g_Ball.framesSinceHit + 1;
    if (frame < 0) {
        frame *= -1;
    }
    if (frame >= 360) {
        frame = 359;
    }
    x = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
    z = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
    if (g_Ball.warioWaluGarlicIsActive) {
        if (g_AiLogic._79[0]) {
            x = g_Ball.peachDaisyStarHitFielderLoc.x;
            z = g_Ball.peachDaisyStarHitFielderLoc.z;
        } else {
            x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
        }
    } else if (g_Ball.autoFielderAvoidDropSpotForPeachesStarHit) {
        x = g_Ball.peachDaisyStarHitFielderLoc.x;
        z = g_Ball.peachDaisyStarHitFielderLoc.z;
    }
    if (g_d_GameSettings.minigamesEnabled && fielder >= 2) {
        anyFielder = TRUE;
    }
    if (fielder >= 6 || anyFielder) {
        dist = dolsqrtf2(x * x + z * z);
        if (g_Ball._1BC0 && g_Ball.someCollisionInd == 0) {
            wallDist = dolsqrtf2(g_Ball.ballWillHitBallPos.x * g_Ball.ballWillHitBallPos.x +
                                 g_Ball.ballWillHitBallPos.z * g_Ball.ballWillHitBallPos.z);
            if (g_Ball.someCollisionVariable >= 2) {
                px = f->_000 - g_Ball.ballWillHitBallPos.x;
                pz = f->_008 - g_Ball.ballWillHitBallPos.z;
                len = dolsqrtf2(px * px + pz * pz);
                len = 5.0f / len;
                px = px * len + g_Ball.ballWillHitBallPos.x;
                pz = pz * len + g_Ball.ballWillHitBallPos.z;
                f->_028 = px;
                f->_02C = pz;
                FielderPickDetourPoint(fielder, &px, &pz);
                f->_1DC = 2;
                goto done;
            }
            if (dist > wallDist) {
                if (f->_1DD != 1 || (f->_1C5 && f->_1C4 >= 3)) {
                    px = 5.0f * g_Ball._19E4 + g_Ball.ballWillHitBallPos.x;
                    pz = 5.0f * g_Ball._19E8 + g_Ball.ballWillHitBallPos.z;
                    f->_028 = px;
                    f->_02C = pz;
                    FielderPickDetourPoint(fielder, &px, &pz);
                    f->_1DC = 2;
                } else {
                    f->_028 = px = g_Ball.ballWillHitBallPos.x;
                    f->_02C = pz = g_Ball.ballWillHitBallPos.z;
                    FielderPickDetourPoint(fielder, &px, &pz);
                    f->_1DC = 1;
                }
                SetFielderTarget(fielder, px, pz);
                goto done;
            }
        }
        if (f->_1DD == 3 || f->_1DD == 4) {
            if (ClassifyBallDistance(dist, g_Ball.ballAngleFromHome)) {
                px = 5.0f * g_Ball._19E4 + g_Ball.ballWillHitBallPos.x;
                pz = 5.0f * g_Ball._19E8 + g_Ball.ballWillHitBallPos.z;
                f->_028 = px;
                f->_02C = pz;
                FielderPickDetourPoint(fielder, &px, &pz);
                f->_1DC = 2;
            } else {
                f->_028 = px = g_Ball.physicsSubstruct.futureCoordsAndDist[frame + 30].pos.x;
                f->_02C = pz = g_Ball.physicsSubstruct.futureCoordsAndDist[frame + 30].pos.z;
                FielderPickDetourPoint(fielder, &px, &pz);
                f->_1DC = 3;
            }
            SetFielderTarget(fielder, px, pz);
            goto done;
        }
    }
    len = dolsqrtf2(x * x + z * z);
    if (len <= 0.1f) {
        px = x;
        pz = z;
    } else {
        px = 0.5f * (x / len) + x;
        pz = 0.5f * (z / len) + z;
    }
    if (!g_Ball.warioWaluGarlicIsActive && g_Ball.currentStarSwing != 9 && g_Ball.currentStarSwing != 10 &&
        g_Ball.someCollisionInd == 0 && g_Ball.numFieldersWhoHandledBallDuringPlay == 0) {
        FielderUpdateRouteCorrection(fielder, &px, &pz, 0);
    }
    SetFielderTarget(fielder, px, pz);
    f->_1DC = 0;
done:
    f->_020 = f->_014;
    f->_024 = f->_01C;
    FielderMoveStep(fielder);
    f->_184 = frame;
}

static inline void targetPredictedBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    SetFielderTarget(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.x,
               g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.z);
    if (f->_184 <= 1) {
        f->_1DC = 5;
    }
}

static inline void targetCurrentBall(s32 fielder) {
    SetFielderTarget(fielder, g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.z);
}

// .text:0x000433E0 size:0x13E4 mapped:0x80682474
void FielderPursueBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 x;
    f32 z;
    f32 dist;
    f32 d;
    s32 frames;

    if (g_Ball.ballBounceState == 3) {
        FielderInterceptBall(fielder);
    }
    if (g_Ball.ballVelocity < 0.05f && g_Ball.ballState != BALL_STATE_HIT && g_Ball.ballState != BALL_STATE_HELD) {
        if (g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR) {
            f->_1DC = 5;
        }
    } else if (g_Ball.ballVelocity < 0.1f && g_Ball.ballZoneAwayFromHome >= 3 && g_Ball.AtBat_ContactResult >= 1 &&
               g_Ball.AtBat_ContactResult <= 3 && f->_1DC != 4 && f->_1DC != 5) {
        FielderInterceptBall(fielder);
    } else if (g_FieldingLogic._107 == 3 && g_Ball.framesSinceHit <= 180 && fielder == 1 && f->_1DC != 4) {
        FielderInterceptBall(fielder);
    }
    if (g_Ball.pauseBallMovementWhenInPlant) {
        x = g_Ball.AtBat_Contact_BallPos.x - f->_000;
        z = g_Ball.AtBat_Contact_BallPos.z - f->_008;
        dist = dolsqrtf2(x * x + z * z);
        if (dist < lbl_3_data_4930[36]) {
            SetFielderTarget(fielder, f->_000, f->_008);
        } else {
            d = lbl_3_data_4930[36] - 1.0f;
            x = d * (x / dist) + f->_000;
            z = d * (z / dist) + f->_008;
            SetFielderTarget(fielder, x, z);
        }
    } else if (g_FieldingLogic._123) {
        if (f->_184 > 1) {
            dist = dolsqrtf2(SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.x) +
                             SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.z));
            x = 0.5f * (g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.x / dist) +
                g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.x;
            z = 0.5f * (g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.z / dist) +
                g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.z;
            if (x < 0.0f) {
                x += 10.0f;
            } else {
                x -= 10.0f;
            }
            z += 8.0f;
            SetFielderTarget(fielder, x, z);
        }
    } else {
        if (f->_1DC == 0) {
            if (f->_184 > 1) {
                if (f->_18A) {
                    FielderUpdateRouteCorrection(fielder, &x, &z, 1);
                    f->_020 = x;
                    f->_024 = z;
                } else {
                    dist = dolsqrtf2(SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.x) +
                                     SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.z));
                    x = 0.5f * (g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.x / dist) +
                        g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.x;
                    z = 0.5f * (g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.z / dist) +
                        g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.z;
                    if (g_Ball.warioWaluGarlicIsActive) {
                        if (g_AiLogic._79[0]) {
                            x = g_Ball.peachDaisyStarHitFielderLoc.x;
                            z = g_Ball.peachDaisyStarHitFielderLoc.z;
                        } else {
                            x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
                            z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
                        }
                    } else if (g_Ball.autoFielderAvoidDropSpotForPeachesStarHit) {
                        x = g_Ball.peachDaisyStarHitFielderLoc.x;
                        z = g_Ball.peachDaisyStarHitFielderLoc.z;
                    }
                }
                SetFielderTarget(fielder, x, z);
            } else {
                f->_1DC = 5;
            }
            if (fielder >= 6 && g_Ball.ballState == BALL_STATE_HIT && f->_184 < -5) {
                FielderInterceptBall(fielder);
            }
        } else if (f->_1DC == 1) {
            f->_028 = g_Ball.ballWillHitBallPos.x;
            f->_02C = g_Ball.ballWillHitBallPos.z;
            if (f->_18A) {
                FielderUpdateRouteCorrection(fielder, &x, &z, 1);
                SetFielderTarget(fielder, x, z);
                f->_020 = x;
                f->_024 = z;
            } else {
                SetFielderTarget(fielder, f->_028, f->_02C);
            }
        } else if (f->_1DC == 2) {
            PursueWallRebound(fielder);
        } else if (f->_1DC == 3) {
            CheckDeepPursuitIntercept(fielder);
        } else if (f->_1DC == 4) {
            targetPredictedBall(fielder);
        } else if (f->_1DC == 5) {
            targetCurrentBall(fielder);
        }
    }
    f->_184--;
    FielderMoveStep(fielder);
    if (f->_050 != 0.0f) {
        f->_17E = f->_068 / f->_050;
    }
    if ((f->_1DC == 1 || f->_1DC == 2 || f->_1DC == 3) && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
        frames = framesToReach(f, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                               g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
        if (g_Ball.framesUntilBallHitsGround > frames) {
            f->_1DC = 0;
            f->_184 = g_Ball.framesUntilBallHitsGround - 2;
        }
    }
}

// .text:0x00043038 size:0x3A8 mapped:0x806820CC
void FielderInterceptBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 frames = 0;
    s32 i;

    f->_1DC = 4;
    i = 5;
    while (i <= 120) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 2.5f) {
            i++;
            continue;
        }
        frames = FielderFramesToReach(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                            g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
        if (frames < i) {
            f->_184 = i;
            goto found;
        }
        i += 5;
    }
    f->_184 = 120;
found:
    SetFielderTarget(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.x,
               g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.z);
    if (f->_184 >= 120) {
        f->_17E = 120;
    } else {
        f->_17E = frames;
    }
}

// .text:0x00042CDC size:0x35C mapped:0x80681D70
void PursueWallRebound(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 x;
    f32 z;

    f->_028 = 5.0f * g_Ball._19E4 + g_Ball.ballWillHitBallPos.x;
    f->_02C = 5.0f * g_Ball._19E8 + g_Ball.ballWillHitBallPos.z;
    if (f->_18A != 0) {
        FielderUpdateRouteCorrection(fielder, &x, &z, TRUE);
        SetFielderTarget(fielder, x, z);
        f->_020 = x;
        f->_024 = z;
    } else {
        SetFielderTarget(fielder, f->_028, f->_02C);
    }
}

// .text:0x00042BD0 size:0x10C mapped:0x80681C64
void CheckDeepPursuitIntercept(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 i;

    if (fielder >= 6 && g_Ball.ballState == BALL_STATE_HIT) {
        if (f->_070 < g_Ball.ballDistanceFromHome) {
            FielderInterceptBall(fielder);
            return;
        }
        for (i = 6; i < 9; i++) {
            if (i != fielder && g_Fielders[i]._1DC == 3 && g_Fielders[i]._17E <= f->_17E && g_Fielders[i]._17E < 90) {
                FielderInterceptBall(fielder);
                return;
            }
        }
    }
}

// .text:0x00042A00 size:0x1D0 mapped:0x80681A94
void PursueInterceptPoint(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    SetFielderTarget(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.x,
               g_Ball.physicsSubstruct.futureCoordsAndDist[f->_184].pos.z);
    if (f->_184 <= 1) {
        f->_1DC = 5;
    }
}

// .text:0x00042850 size:0x1B0 mapped:0x806818E4
void PursueBallPosition(s32 fielder) {
    SetFielderTarget(fielder, g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.z);
}

// .text:0x0004207C size:0x7D4 mapped:0x80681110
void FielderPickNextAction(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 i;

    if (g_Ball.deadBallReason) {
        FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        return;
    }
    if (fielder <= 5) {
        if (g_Ball.ballState == BALL_STATE_LOOSE) {
            if (g_Ball.ballZoneAwayFromHome > 2) {
                FielderSetState(fielder, FIELDER_ACTION_START_CUTOFF);
            }
            return;
        }
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED && 1.0f + f->_070 < g_Ball.ballDistanceFromHome) {
            if (fielder == 0) {
                FielderSetState(fielder, FIELDER_ACTION_PICK_SUPPORT_ROLE);
                return;
            }
            if (fielder != 1) {
                if (g_Ball.ballZoneAwayFromHome > 1) {
                    FielderSetState(fielder, FIELDER_ACTION_START_CUTOFF);
                } else {
                    FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
                    f->_1D5 = 4;
                }
                return;
            }
        }
        if (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome > 40.0f && f->_068 < 10.0f &&
            g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
            for (i = 6; i < 9; i++) {
                if (g_Fielders[i]._1DB == 0 && g_Fielders[i]._17E > 0 && f->_17E > g_Fielders[i]._17E - 20) {
                    if (f->_1D7 == 1) {
                        FielderSetState(fielder, FIELDER_ACTION_COVER_BASE);
                        g_FieldingLogic._0D0[f->_18C] = fielder;
                        return;
                    }
                    if (f->_18C == 6) {
                        FielderSetState(fielder, FIELDER_ACTION_START_CUTOFF);
                    } else {
                        FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
                        f->_1D5 = 4;
                    }
                    return;
                }
            }
        }
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
            for (i = 0; i < 6; i++) {
                if (i != 1 && 10.0f + f->_070 < g_Ball.ballDistanceFromHome) {
                    if (f->_1D7 == 1) {
                        FielderSetState(fielder, FIELDER_ACTION_COVER_BASE);
                        g_FieldingLogic._0D0[f->_18C] = fielder;
                        return;
                    }
                    if (f->_18C == 6) {
                        FielderSetState(fielder, FIELDER_ACTION_START_CUTOFF);
                    } else {
                        FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
                        f->_1D5 = 4;
                    }
                    return;
                }
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (i != fielder && g_FieldingLogic._0F8[i] == 1 && f->_084[i] < 3.0f) {
            if (f->_17E < g_Fielders[i]._17E) {
                g_Fielders[i]._1D6 = 9;
                f->_1D6 = 0;
            } else {
                g_Fielders[i]._1D6 = 0;
                f->_1D6 = 9;
            }
        }
    }
    if (g_Ball.fielderAboutToGetBall_hasBall != -1 && fielder != g_Ball.fielderAboutToGetBall_hasBall) {
        if (f->_1D7 == 1) {
            FielderSetState(fielder, FIELDER_ACTION_COVER_BASE);
            g_FieldingLogic._0D0[f->_18C] = fielder;
            return;
        }
        if (f->_18C == 6) {
            FielderSetState(fielder, FIELDER_ACTION_START_CUTOFF);
        } else if (fielder >= 6 || f->_070 > g_Fielders[g_Ball.fielderAboutToGetBall_hasBall]._070) {
            if (f->_1C5) {
                FielderSetState(fielder, FIELDER_ACTION_BACK_UP_FIELDER);
            } else {
                FielderSetState(fielder, FIELDER_ACTION_BACK_UP_PLAY);
            }
        } else {
            FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        }
    }
}

// .text:0x00041D78 size:0x304 mapped:0x80680E0C
void EnsureBallIsChased(void) {
    BOOL found = FALSE;
    s32 i;

    if (g_Ball.deadBallReason == DEAD_BALL_REASON_NONE && g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_FOUL && g_Ball.ballState != BALL_STATE_HELD && g_FieldingLogic._13F == 0) {
        if (g_Ball.ballState != BALL_STATE_THROWN ||
            ((g_Ball.framesUntilThrowReachesDest <= 0 || g_Ball.fielderBeingThrownTo < 0) &&
             dolsqrtf2(SQ(g_Ball.throwStartingLocation.x - g_Ball.AtBat_Contact_BallPos.x) +
                       SQ(g_Ball.throwStartingLocation.z - g_Ball.AtBat_Contact_BallPos.z)) > 5.0f + g_Ball.throwDistance)) {
            for (i = 0; i < 9; i++) {
                if (g_FieldingLogic._0F8[i] == 1 || g_FieldingLogic._0F8[i] == 7) {
                    found = TRUE;
                    break;
                }
            }
            if (!found) {
                SendBestFielderAfterBall(FALSE);
                return;
            }
            found = FALSE;
            for (i = 0; i < 9; i++) {
                if (g_Fielders[i]._1D3 == FIELDER_ACTION_AWAIT_REACTION || g_Fielders[i]._1D3 == FIELDER_ACTION_CHASE_BALL || g_Fielders[i]._1D3 == FIELDER_ACTION_CHASE_SHORT_BALL || g_Fielders[i]._1D3 == FIELDER_ACTION_AWAIT_REACTION_18) {
                    found = TRUE;
                    break;
                }
            }
            if (!found) {
                SendBestFielderAfterBall(FALSE);
            }
        }
    }
}

// .text:0x0004197C size:0x3FC mapped:0x80680A10
void SendBestFielderAfterBall(BOOL nearBall) {
    f32 bestDist = 999.9f;
    s32 i;
    s32 best;

    for (i = 0; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];
        f32 dist = dolsqrtf2(SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[90].pos.x - f->_000) +
                             SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[90].pos.z - f->_008));
        f32 score = dist;

        if (nearBall == TRUE && f->_19C != 0 && f->_1E0 != 1 && f->_1E0 != 2 && dist < 3.0f) {
            FielderSetState(i, FIELDER_ACTION_AWAIT_REACTION_18);
            FielderInterceptBall(i);
            return;
        }
        if (g_FieldingLogic._0F8[i] == 4) {
            score -= 3.0f;
        }
        if (g_FieldingLogic._0F8[i] == 1) {
            if (bestDist > score - 5.0f) {
                bestDist = score;
                best = i;
            }
        } else if (bestDist > score) {
            best = i;
            bestDist = score;
        }
    }
    if (g_Fielders[best]._18C != 0) {
        ReleaseFielderAssignment(best);
    }
    FielderSetState(best, FIELDER_ACTION_AWAIT_REACTION_18);
    FielderInterceptBall(best);
}

// .text:0x000417D4 size:0x1A8 mapped:0x80680868
void StopFielderUnderHighBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dz;
    f32 dx;
    f32 dx2;
    f32 dz2;

    dx = g_Ball.physicsSubstruct.futureCoordsAndDist[10].pos.x - f->_000;
    dz = g_Ball.physicsSubstruct.futureCoordsAndDist[10].pos.z - f->_008;
    dx2 = dx * dx;
    dz2 = dz * dz;
    if (dolsqrtf2(dx2 + dz2) < 0.7f && f->_1DD == 2 && g_Ball.physicsSubstruct.futureCoordsAndDist[10].pos.y > f->_0F4) {
        f->_198 = 0;
        FielderStopMoving(fielder);
    }
}

// .text:0x000411AC size:0x628 mapped:0x80680240
void CpuAssignRolesOnHit(void) {
    s32 i;
    s64 mask = 0;

    g_FieldingLogic._123 = 0;
    if (g_Scores._AA <= g_Scores._00 && g_Scores._AD && g_Scores._04[0][0] == g_Scores._04[1][0] &&
        g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] && g_Strikes.storedOuts <= 1 &&
        (g_RunningLogic._02 & 0x1000) && IsFoulGround(g_Ball.landingSpotLocation.x, g_Ball.landingSpotLocation.z) &&
        !IsNearFoulLine(g_Ball.landingSpotLocation.x, g_Ball.landingSpotLocation.z) &&
        g_Ball.physicsSubstruct.hitLandingSpotDistFromHome > 60.0f) {
        g_FieldingLogic._123 = 1;
    }
    for (i = 0; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];

        if (i == 1) {
            f->_182 = 0x400;
        } else if (f->_000 == 0.0f) {
            f->_182 = 0x400;
        } else {
            s32 angle = 2048.0f * (f32)atan2(f->_008, f->_000) / 3.1415927f;

            if (angle < 0) {
                angle += 0x800;
            }
            f->_182 = angle;
        }
        f->_070 = dolsqrtf2(f->_000 * f->_000 + f->_008 * f->_008);
        f->_080 = dolsqrtf2(SQ(g_Ball.landingSpotLocation.x - f->_000) + SQ(g_Ball.landingSpotLocation.z - f->_008));
        if (i == 1) {
            CatcherPlanBallIntercept(1);
        } else {
            FielderPlanBallIntercept(i);
        }
        if (f->_1DD == 1) {
            mask |= 4 << (i * 3);
        } else if (f->_1DD == 2) {
            mask |= 2 << (i * 3);
        } else if (f->_1DD == 3) {
            mask |= 1 << (i * 3);
        }
    }
    if (g_Ball.lineDriveThroughPitcherInd) {
        FielderSetState(0, FIELDER_ACTION_LET_LINER_THROUGH);
        if ((g_Fielders[3]._182 + g_Fielders[5]._182) / 2 > g_Ball.Hit_HorizontalAngle) {
            FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
        } else {
            FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
        }
        AssignBaseCoverage();
        AssignRelayAndPitcherBackup();
        AssignOutfieldRoles();
        return;
    }
    if (g_Ball.hitClassification3 == 7 || g_Ball.hitClassification3 == 8) {
        CpuAssignFieldersForFoulBall();
        return;
    }
    if ((mask & 0x3FFFF) == 0) {
        if (g_Ball.maxYOfHit < 4.0f) {
            AssignChasersByLandingSpot();
        } else {
            AssignOutfieldChasers();
        }
    } else if (mask & 0x2DB6D) {
        AssignChasersByLandingSpot();
    } else if (mask & 0x12480) {
        AssignInfieldAndOutfieldChasers();
    } else if (mask & 2) {
        AssignChasersByLandingSpot();
    }
}

// .text:0x00040D88 size:0x424 mapped:0x8067FE1C
void AssignOutfieldChasers(void) {
    if (g_Fielders[8]._1DB == 0 && g_Fielders[6]._1DB == 0) {
        FielderSetState(6, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(7, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(8, FIELDER_ACTION_CHASE_BALL);
    } else if (g_Fielders[8]._1DB == 0) {
        FielderSetState(8, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(7, FIELDER_ACTION_CHASE_BALL);
    } else if (g_Fielders[6]._1DB == 0) {
        FielderSetState(6, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(7, FIELDER_ACTION_CHASE_BALL);
    } else if (g_Fielders[7]._1DB == 0) {
        FielderSetState(6, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(7, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(8, FIELDER_ACTION_CHASE_BALL);
    } else if (g_Fielders[7]._182 > g_Ball.Hit_HorizontalAngle) {
        FielderSetState(8, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(7, FIELDER_ACTION_CHASE_BALL);
    } else {
        FielderSetState(6, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(7, FIELDER_ACTION_CHASE_BALL);
    }
    AssignBaseCoverage();
    AssignRelayAndPitcherBackup();
    AssignCornerOutfieldRoles();
}

// .text:0x00040D54 size:0x34 mapped:0x8067FDE8
void AssignCornerOutfieldRoles(void) {
    SetFielderAssignment(6, 7);
    SetFielderAssignment(8, 6);
}

// .text:0x00040C04 size:0x150 mapped:0x8067FC98
void AssignInfieldAndOutfieldChasers(void) {
    s32 i;

    for (i = 2; i < 6; i++) {
        if (g_Fielders[i]._1DD == 2) {
            FielderSetState(i, FIELDER_ACTION_CHASE_BALL);
            break;
        }
    }
    if (i == 2) {
        FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
    }
    if (i == 4) {
        FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
    }
    AssignOutfieldChasers();
}

// .text:0x000402A8 size:0x95C mapped:0x8067F33C
void AssignChasersByLandingSpot(void) {
    s32 infield;
    s32 open = 0;
    s32 angle;
    s32 i;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 dist3;
    f32 dist5;

    for (i = 0; i < 9; i++) {
        if (g_Fielders[i]._1DB == 0) {
            open |= 1 << (i * 3);
        }
    }
    infield = open & 0x9249;
    if ((infield && g_Ball.landingSpotZoneAwayFromHome <= 1 && g_Ball.maxYOfHit >= 8.0f) ||
        ((g_Fielders[0]._1DB == 0 || g_Fielders[1]._1DB == 0) && g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 16.0f)) {
        angle = Atan2Angle(g_Ball.landingSpotLocation.x, g_Ball.landingSpotLocation.z);
        if (g_Fielders[1]._1DB == 0 &&
            (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 7.0f || (angle > 0xA00 && angle < 0xE00))) {
            FielderSetState(1, FIELDER_ACTION_CHASE_BALL);
        } else if ((g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 22.0f && angle > 0x300 && angle < 0x500) ||
                   (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 24.0f && angle > 0x300 && angle < 0x500 &&
                    (open & 1)) ||
                   (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 15.5f && angle > 0x200 && angle < 0x600)) {
            FielderSetState(0, FIELDER_ACTION_CHASE_BALL);
        } else if (angle < 0x2C0) {
            FielderSetState(2, FIELDER_ACTION_CHASE_BALL);
        } else if (angle < 0x400) {
            FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
        } else if (angle < 0x540) {
            FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
        } else if (angle < 0x800) {
            FielderSetState(4, FIELDER_ACTION_CHASE_BALL);
        } else {
            goto outfield;
        }
    } else {
    outfield:
        if (open & 0x01240000) {
            angle = Atan2Angle(g_Ball.landingSpotLocation.x, g_Ball.landingSpotLocation.z);
            if (g_Ball.Hit_HorizontalAngle < 0x3C0) {
                FielderSetState(8, FIELDER_ACTION_CHASE_BALL);
                FielderSetState(7, FIELDER_ACTION_CHASE_BALL);
                FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
            } else if (g_Ball.Hit_HorizontalAngle > 0x440) {
                FielderSetState(6, FIELDER_ACTION_CHASE_BALL);
                FielderSetState(7, FIELDER_ACTION_CHASE_BALL);
                FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
            } else {
                FielderSetState(6, FIELDER_ACTION_CHASE_BALL);
                FielderSetState(7, FIELDER_ACTION_CHASE_BALL);
                FielderSetState(8, FIELDER_ACTION_CHASE_BALL);
                dx = g_Fielders[3]._000 - g_Ball.landingSpotLocation.x;
                dz = g_Fielders[3]._008 - g_Ball.landingSpotLocation.z;
                dx2 = dx * dx;
                dz2 = dz * dz;
                dist3 = dolsqrtf2(dx2 + dz2);
                dx = g_Fielders[5]._000 - g_Ball.landingSpotLocation.x;
                dz = g_Fielders[5]._008 - g_Ball.landingSpotLocation.z;
                dx2 = dx * dx;
                dz2 = dz * dz;
                dist5 = dolsqrtf2(dx2 + dz2);
                if (g_Ball.landingSpotZoneAwayFromHome < 3 || !(g_Ball.maxYOfHit >= 8.0f)) {
                    if (dist3 < dist5) {
                        FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
                    } else {
                        FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
                    }
                }
            }
        } else {
            AssignInfieldChasersByAngle(infield);
        }
    }
    AssignBaseCoverage();
    AssignRelayAndPitcherBackup();
    AssignOutfieldRoles();
}

static inline s16 fielderPositionAngle(s32 index) {
    return g_Fielders[index]._182;
}

// .text:0x0003FCF0 size:0x5B8 mapped:0x8067ED84
void AssignInfieldChasersByAngle(BOOL useLanding) {
    s32 third;
    s16 a3;
    s16 a4;
    s16 a5;
    s32 angle = g_Ball.Hit_HorizontalAngle;
    s16 a2;

    if (useLanding) {
        angle = Atan2Angle(g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                           g_Ball.physicsSubstruct.hitLandingSpotDistFromHome);
    }
    a2 = fielderPositionAngle(2);
    a3 = fielderPositionAngle(3);
    a4 = fielderPositionAngle(4);
    a5 = fielderPositionAngle(5);
    if (g_Fielders[0]._1DA == 0 && g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 25.0f && g_Ball.maxYOfHit < 8.0f) {
        CpuAssignFieldersForShortGrounder();
        return;
    }
    if (angle < a2 + (a3 - a2) / 5) {
        FielderSetState(2, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
        return;
    }
    if (angle < (a2 + a3) / 2) {
        FielderSetState(2, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
        return;
    }
    third = (a5 - a3) / 3;
    if (angle < a3 + third) {
        FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
        if (angle > g_Fielders[0]._182 - 0x40) {
            FielderSetState(0, FIELDER_ACTION_CHASE_SHORT_BALL);
        }
    } else if (angle < a3 + third * 2) {
        int first;
        int second;

        FielderSetState(0, FIELDER_ACTION_CHASE_SHORT_BALL);
        first = __abs(angle - g_Fielders[3]._182);
        second = __abs(angle - g_Fielders[5]._182);
        if (first < second) {
            FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
        } else {
            FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
        }
    } else {
        third = (a4 - a5) / 3;
        if (angle < a5 + third) {
            FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
            if (angle < g_Fielders[0]._182 + 0x40) {
                FielderSetState(0, FIELDER_ACTION_CHASE_SHORT_BALL);
            }
        } else if (angle < a5 + third * 2) {
            FielderSetState(4, FIELDER_ACTION_CHASE_BALL);
            FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
        } else {
            FielderSetState(4, FIELDER_ACTION_CHASE_BALL);
            FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
        }
    }
}

static inline s32 framesAheadOfPitcher(const InMemFielderType* f) {
    s32 frame = f->_186;

    return g_Fielders[0]._186 - frame;
}

// .text:0x0003F760 size:0x590 mapped:0x8067E7F4
void CpuAssignFieldersForShortGrounder(void) {
    FielderSetState(0, FIELDER_ACTION_CHASE_BALL);
    if (g_Fielders[1]._1DA == 0) {
        if (g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[3].runningDirectionCode == 1 &&
            g_Runners[3].fractionalBasesRan >= 3.25f && g_Fielders[1]._186 > 0) {
            if (dolsqrtf2(SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1]._186].pos.x) +
                          SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1]._186].pos.z)) < 5.0f) {
                FielderSetState(1, FIELDER_ACTION_CHASE_BALL);
            }
        } else {
            FielderSetState(1, FIELDER_ACTION_CHASE_BALL);
        }
    }
    if (g_Ball.Hit_HorizontalAngle < 0x400) {
        if (g_Fielders[2]._1DA == 0) {
            if (g_Fielders[3]._186 - 15 < g_Fielders[2]._186) {
                if (framesAheadOfPitcher(&g_Fielders[3]) < 120) {
                    FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
                }
            } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[2]._186].pos.z < g_BaseCoords[1].z) {
                if (framesAheadOfPitcher(&g_Fielders[2]) < 80) {
                    FielderSetState(2, FIELDER_ACTION_CHASE_BALL);
                }
            } else if (framesAheadOfPitcher(&g_Fielders[3]) < 120) {
                FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
            }
        } else if (g_Fielders[3]._1DA == 0 && framesAheadOfPitcher(&g_Fielders[3]) < 120) {
            FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
        }
    } else if (g_Fielders[4]._1DA == 0) {
        if (g_Fielders[5]._186 - 15 < g_Fielders[4]._186) {
            if (framesAheadOfPitcher(&g_Fielders[5]) < 120) {
                FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
            }
        } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[4]._186].pos.z < g_BaseCoords[1].z) {
            if ((g_Runners[2].runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD || g_Fielders[4]._186 <= 0) &&
                framesAheadOfPitcher(&g_Fielders[4]) < 80) {
                FielderSetState(4, FIELDER_ACTION_CHASE_BALL);
            }
        } else if (framesAheadOfPitcher(&g_Fielders[5]) < 120) {
            FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
        }
    } else if (g_Fielders[5]._1DA == 0 && framesAheadOfPitcher(&g_Fielders[5]) < 120) {
        FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
    }
}

// .text:0x0003F24C size:0x514 mapped:0x8067E2E0
void CpuAssignFieldersForFoulBall(void) {
    s16 angle = g_Ball.Hit_HorizontalAngle;

    if (g_Ball.Hit_VerticalAngle >= 0x400 && g_Ball.Hit_VerticalAngle <= 0xC00) {
        angle += 0x800;
        if (angle > 0x1000) {
            angle -= 0x1000;
        }
    }
    if (angle > 0xA00 && angle < 0xE00) {
        FielderSetState(1, FIELDER_ACTION_CHASE_BALL);
    } else if (angle >= 0xE00 || angle < 0x200) {
        if (g_Ball.Hit_VerticalAngle > 0x800) {
            FielderSetState(2, FIELDER_ACTION_CHASE_BALL);
        } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 10.0f) {
            FielderSetState(1, FIELDER_ACTION_CHASE_BALL);
            FielderSetState(2, FIELDER_ACTION_CHASE_BALL);
        } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 20.0f) {
            FielderSetState(2, FIELDER_ACTION_CHASE_BALL);
            FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
        } else {
            FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
            FielderSetState(8, FIELDER_ACTION_CHASE_BALL);
        }
    } else if (g_Ball.Hit_VerticalAngle > 0x800) {
        FielderSetState(4, FIELDER_ACTION_CHASE_BALL);
    } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 10.0f) {
        FielderSetState(1, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(4, FIELDER_ACTION_CHASE_BALL);
    } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 20.0f) {
        FielderSetState(4, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
    } else {
        FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
        FielderSetState(6, FIELDER_ACTION_CHASE_BALL);
    }
    AssignBaseCoverage();
    AssignRelayAndPitcherBackup();
    AssignOutfieldRoles();
}

// .text:0x0003F124 size:0x128 mapped:0x8067E1B8
void CpuAssignFieldersForLinerUpMiddle(void) {
    FielderSetState(0, FIELDER_ACTION_LET_LINER_THROUGH);
    if ((g_Fielders[3]._182 + g_Fielders[5]._182) / 2 > g_Ball.Hit_HorizontalAngle) {
        FielderSetState(3, FIELDER_ACTION_CHASE_BALL);
    } else {
        FielderSetState(5, FIELDER_ACTION_CHASE_BALL);
    }
    AssignBaseCoverage();
    AssignRelayAndPitcherBackup();
    AssignOutfieldRoles();
}

// .text:0x0003F034 size:0xF0 mapped:0x8067E0C8
void CpuReassignFieldersForNewBallPath(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        g_FieldingLogic._0F8[i] = 0;
        FielderSetState(i, FIELDER_ACTION_IDLE);
    }
    for (i = 0; i < 4; i++) {
        g_FieldingLogic._0D0[i] = -1;
        g_FieldingLogic._101[i] = 0;
    }
    g_FieldingLogic._0BC = -1;
    g_FieldingLogic._0BE = -1;
    g_FieldingLogic._0C2 = -1;
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && g_Ball.hangtimeOfHit > 45) {
        AssignRecoveryForDeflectedFly();
    } else {
        AssignRecoveryForLooseBall();
    }
}

static inline void AssignClosestFieldersToBasesInline(void) {
    s32 i;
    s32 j;
    s32 best;
    f32 bestDist;

    for (j = 0; j < 9; j++) {
        g_Fielders[j]._18C = -1;
        g_Fielders[j]._1D7 = 0;
    }
    for (i = 0; i < 4; i++) {
        g_FieldingLogic._0D0[i] = -1;
        g_FieldingLogic._101[i] = 0;
    }
    g_FieldingLogic._0D8 = -1;
    g_FieldingLogic.playerAtMoundCutoffLocation = 0;
    for (i = 0; i < 4; i++) {
        bestDist = 9999.9f;
        for (j = 0; j < 6; j++) {
            if (g_FieldingLogic._0F8[j] == 0 && g_Fielders[j]._0A8[i] < bestDist) {
                bestDist = g_Fielders[j]._0A8[i];
                best = j;
            }
        }
        g_Fielders[best]._18C = i;
        g_Fielders[best]._1D7 = 1;
        FielderSetState(best, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[i] = best;
    }
}

// .text:0x0003EB6C size:0x4C8 mapped:0x8067DC00
void AssignRecoveryForDeflectedFly(void) {
    InMemFielderType* f;
    s32 i;
    s32 best;
    s32 bestFrames = 9999;
    s32 frames;
    s32 total;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        frames = FielderFramesToReach(i, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                            g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
        total = frames;
        if (f->_1D3 == FIELDER_ACTION_AWAIT_REACTION) {
            total = frames - 15;
        }
        if (f->_18C >= 0 && f->_18C <= 3) {
            total += 30;
        }
        if (g_Ball.someCollisionInd == 0 && 5.0f + f->_070 < g_Ball.physicsSubstruct.hitLandingSpotDistFromHome) {
            total += 30;
        }
        if (g_Ball.ballZoneAwayFromHome >= 3 && i <= 5) {
            total += 15;
        }
        if (total < bestFrames) {
            best = i;
            bestFrames = total;
        }
    }
    FielderSetState(best, FIELDER_ACTION_CHASE_BALL);
    FielderReplanBallIntercept(best, FALSE);
    g_Fielders[best]._1DC = 0;
    AssignClosestFieldersToBasesInline();
    g_FieldingLogic._0BE = -1;
}

// .text:0x0003E690 size:0x4DC mapped:0x8067D724
void AssignRecoveryForLooseBall(void) {
    InMemFielderType* f;
    s32 i;
    s32 best;
    s32 bestFrames = 9999;
    s32 frames;
    s32 total;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        frames = FielderFramesToReach(i, g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.x,
                            g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.z);
        total = frames;
        if (f->_1D3 == FIELDER_ACTION_AWAIT_REACTION) {
            total = frames - 15;
        }
        if (f->_18C >= 0 && f->_18C <= 3) {
            total += 30;
        }
        if (f->_210) {
            total += f->_1C0;
        } else if (f->_212 == 3) {
            total += 90;
        }
        if (f->_20F) {
            total += f->_1BA;
        }
        if (g_Ball.ballZoneAwayFromHome >= 3 && i <= 5) {
            total += 30;
        }
        if (total < bestFrames) {
            best = i;
            bestFrames = total;
        }
    }
    FielderSetState(best, FIELDER_ACTION_CHASE_BALL);
    FielderReplanBallIntercept(best, FALSE);
    g_Fielders[best]._1DC = 4;
    AssignClosestFieldersToBasesInline();
    g_FieldingLogic._0BE = -1;
}

// .text:0x0003E468 size:0x228 mapped:0x8067D4FC
// The callers above inline this body through AssignClosestFieldersToBasesInline, a copy of it: MWCC does not
// inline this function into callers placed before it in the file.
void AssignClosestFieldersToBases(void) {
    s32 i;
    s32 j;
    s32 best;
    f32 bestDist;

    for (j = 0; j < 9; j++) {
        g_Fielders[j]._18C = -1;
        g_Fielders[j]._1D7 = 0;
    }
    for (i = 0; i < 4; i++) {
        g_FieldingLogic._0D0[i] = -1;
        g_FieldingLogic._101[i] = 0;
    }
    g_FieldingLogic._0D8 = -1;
    g_FieldingLogic.playerAtMoundCutoffLocation = 0;
    for (i = 0; i < 4; i++) {
        bestDist = 9999.9f;
        for (j = 0; j < 6; j++) {
            if (g_FieldingLogic._0F8[j] == 0 && g_Fielders[j]._0A8[i] < bestDist) {
                bestDist = g_Fielders[j]._0A8[i];
                best = j;
            }
        }
        g_Fielders[best]._18C = i;
        g_Fielders[best]._1D7 = 1;
        FielderSetState(best, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[i] = best;
    }
}

// .text:0x0003E34C size:0x11C mapped:0x8067D3E0
void FielderStateLetLinerThrough(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_19C >= 1) {
        if (f->_1C5 != 0) {
            FielderSetState(fielder, FIELDER_ACTION_AWAIT_REACTION_18);
        } else {
            FielderSetState(fielder, FIELDER_ACTION_IDLE);
        }
    } else if (g_FieldingLogic._11C != 0) {
        FielderSetState(fielder, FIELDER_ACTION_IDLE);
    }
}

// .text:0x0003DB78 size:0x7D4 mapped:0x8067CC0C
void WalkPlayerToSpot(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 offX;
    f32 offZ;

    if (FielderIsMovementBlocked(fielder) != 0) {
        return;
    }
    if (g_Ball.homeRunClassification && fielder <= 1) {
        return;
    }
    if (f->_18C == 5) {
        if (g_FieldingLogic._0C4 == 5) {
            MoundCutoffAdjustToThrow(fielder);
            FielderBufferThrowInput();
            if (g_Ball.fielderBeingThrownTo == fielder) {
                CheckThrowGotAway();
            }
            return;
        }
        offZ = 2.0f;
        offX = 2.0f;
        if (f->_000 < 0.0f) {
            offX = -2.0f;
        }
        if (f->_008 < g_BaseCoords[4].z) {
            offZ = -2.0f;
        }
        if (g_FieldingLogic.playerAtMoundCutoffLocation && f->_050 <= 0.03f) {
            FielderStopMoving(fielder);
            return;
        }
        SetFielderTarget(fielder, g_BaseCoords[4].x + offX, g_BaseCoords[4].z + offZ);
        FielderMoveStep(fielder);
        if (f->_068 < 3.0f) {
            g_FieldingLogic.playerAtMoundCutoffLocation = 1;
            f->_068 = 0.0f;
            f->_1D6 = 8;
        } else {
            g_FieldingLogic.playerAtMoundCutoffLocation = 0;
            f->_1D6 = 11;
        }
    } else if (f->_18C == 7) {
        SetFielderTarget(fielder, lbl_3_data_44B4[fielder + 2].x, lbl_3_data_44B4[fielder + 2].z);
        FielderMoveStep(fielder);
        if (f->_068 == 0.0f) {
            FielderSetState(fielder, FIELDER_ACTION_IDLE);
        }
    } else if (f->_18C >= 8 && f->_18C <= 13) {
        SetFielderTarget(fielder, lbl_3_data_4484[f->_18C - 8].x, lbl_3_data_4484[f->_18C - 8].z);
        FielderMoveStep(fielder);
        if (f->_068 == 0.0f) {
            FielderSetState(fielder, FIELDER_ACTION_IDLE);
        }
    } else if (f->_18C == 14) {
        if (f->_1DE == 0) {
            FielderSetState(fielder, FIELDER_ACTION_IDLE);
            f->_18C = -1;
        } else {
            FielderMoveStep(fielder);
        }
    } else if (f->_18C == 15) {
        FielderMoveStep(fielder);
        if (f->_068 == 0.0f) {
            FielderSetState(fielder, FIELDER_ACTION_IDLE);
        }
    }
}

// .text:0x0003D7D4 size:0x3A4 mapped:0x8067C868
s32 FielderChooseSharedSpot(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 action;
    s32 i;

    if (f->_000 > 0.0f) {
        if (f->_0A8[2] > f->_0A8[1]) {
            action = 10;
        } else {
            action = 11;
        }
    } else if (f->_0A8[2] > f->_0A8[3]) {
        action = 13;
    } else {
        action = 12;
    }
    if (action == 10) {
        for (i = 0; i < 6; i++) {
            if (i != fielder && g_Fielders[i]._18C == 10) {
                action = 11;
            }
        }
    } else if (action == 11) {
        for (i = 0; i < 6; i++) {
            if (i != fielder && g_Fielders[i]._18C == 10) {
                action = 12;
            }
        }
    } else if (action == 12) {
        for (i = 0; i < 6; i++) {
            if (i != fielder && g_Fielders[i]._18C == 10) {
                action = 11;
            }
        }
    } else if (action == 13) {
        for (i = 0; i < 6; i++) {
            if (i != fielder && g_Fielders[i]._18C == 10) {
                action = 12;
            }
        }
    }
    return action;
}

// .text:0x0003D6AC size:0x128 mapped:0x8067C740
void FielderStateStopForNewRole(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (FielderIsMovementBlocked(fielder) == 0 && f->_1EC == 0) {
        f->_050 = 0.0f;
        f->_1E3 = 1;
        f->_1D5 = 0;
        f->_014 = f->_000;
        f->_01C = f->_008;
        if (g_Ball.ballState == BALL_STATE_HIT) {
            if (fielder == 6) {
                if (g_Ball.ballAngleFromHome < 0x400 || g_Ball.ballAngleFromHome >= 0xC00) {
                    goto skip;
                }
            } else if (fielder == 8) {
                if (g_Ball.ballAngleFromHome >= 0x400 && g_Ball.ballAngleFromHome < 0xC00) {
                    goto skip;
                }
            }
        }
        FielderSetState(fielder, FIELDER_ACTION_PICK_SUPPORT_ROLE);
    skip:
        f->_1F0 = 1;
    }
}

// .text:0x0003D304 size:0x3A8 mapped:0x8067C398
void FielderStateLeaveFieldAfterThirdOut(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;

    if (f->_20F) {
        g_FieldingLogic._111 = 0;
        return;
    }
    if (f->_210) {
        FielderUpdateKnockback(fielder);
        f->_1EE = 0;
        return;
    }
    if (FielderIsMovementBlocked(fielder) != 0) {
        return;
    }
    if (f->_211) {
        FielderUpdateBodyCheckHit(fielder);
        return;
    }
    if (f->_1EE) {
        FielderUpdateCatchPushback(fielder);
        return;
    }
    if (f->_1EF) {
        return;
    }
    if (f->_203) {
        FielderUpdateDive(fielder);
        return;
    }
    if (g_Ball.fielderWBallIndex == fielder && f->_1EC == 0) {
        g_Ball.fielderWBallIndex = -1;
    }
    x = lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam].x;
    z = lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam].z;
    if (f->_178 != g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamFielding]) {
        Rotate2D(lbl_3_data_4348[g_d_GameSettings.StadiumID][g_GameLogic.teamFielding], lbl_3_data_4300[fielder].x,
                   lbl_3_data_4300[fielder].z, &dx, &dz);
        x += dx;
        z += dz;
    }
    f->_1D6 = 13;
    SetFielderTarget(fielder, x, z);
    FielderMoveStep(fielder);
    if (f->_068 <= 0.5f) {
        FielderSetState(fielder, FIELDER_ACTION_IDLE);
        f->_1FA = 1;
    }
    if (fielder == g_Ball.fielderWBallIndex) {
        g_FieldingLogic._0C4 = -1;
    }
}

// .text:0x0003CCB0 size:0x654 mapped:0x8067BD44
void FielderStatePickSupportRole(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 base;

    if (f->_1EC == 0 && FielderIsMovementBlocked(fielder) == 0 && g_Ball.deadBallReason == DEAD_BALL_REASON_NONE) {
        if (g_FieldingLogic._0C4 == 5 && f->_18C == 5) {
            MoundCutoffAdjustToThrow(fielder);
            return;
        }
        if (fielder <= 5) {
            if (FielderTryTakeOverBaseOrCutoff(fielder)) {
                return;
            }
            if (FielderTryMoveOffBase(fielder)) {
                return;
            }
        }
        for (base = 0; base < 4; base++) {
            if (fielder == g_FieldingLogic._0D0[base]) {
                f->_18C = base;
                FielderSetState(fielder, FIELDER_ACTION_COVER_BASE);
                return;
            }
        }
        if (fielder >= 6) {
            if (FielderTryBackUpBallChaser(fielder)) {
                return;
            }
            if (f->_18C != 7) {
                SendOutfielderToShallowSpot(fielder);
                return;
            }
        } else if (f->_070 > 45.0f) {
            f->_18C = FielderChooseSharedSpot(fielder);
            f->_1D7 = 2;
            FielderSetState(fielder, FIELDER_ACTION_WALK_TO_SPOT);
            f->_1D6 = 11;
            return;
        }
        if (f->_1DE) {
            FielderClearBasepath(fielder);
            return;
        }
        f->_030 = 0.0f;
        f->_034 = 0.0f;
        f->_050 = 0.0f;
    }
}

// .text:0x0003CB8C size:0x124 mapped:0x8067BC20
BOOL FielderTryBackUpBallChaser(s32 fielder) {
    if (g_Ball.AtBat_ContactResult > 1) {
        return FALSE;
    }
    if (g_Ball.hitWallInd != 0) {
        return FALSE;
    }
    if (g_FieldingLogic._0BC >= 0) {
        return FALSE;
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
        if (g_Ball.landingSpotZoneAwayFromHome >= 1 && fielder >= 6) {
            if (g_Ball.landingSpotAngle < 0x380 && fielder == 6) {
                return FALSE;
            }
            if (g_Ball.landingSpotAngle > 0x480 && fielder == 8) {
                return FALSE;
            }
            goto take;
        }
    } else if (fielder >= 6 && fielder == g_FieldingLogic._0B8) {
        goto take;
    }
    return FALSE;
take:
    FielderSetState(fielder, FIELDER_ACTION_BACK_UP_OUTFIELD);
    g_FieldingLogic._0BC = fielder;
    return TRUE;
}

// .text:0x0003C594 size:0x5F8 mapped:0x8067B628
BOOL FielderTryTakeOverBaseOrCutoff(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 base;
    s32 other;

    for (base = 0; base < 4; base++) {
        if (g_FieldingLogic._101[base] != 0) {
            continue;
        }
        other = g_FieldingLogic._0D0[base];
        if (g_Ball.fielderWBallIndex == other) {
            continue;
        }
        if (f->_0A8[base] < 1.0f) {
            goto takeBase;
        }
        if (!(f->_0A8[base] < g_Fielders[other]._0A8[base] - 2.0f)) {
            continue;
        }
        if (fielder != 0 || !(g_Ball.ballDistanceFromHome < 18.0f) || !(g_Ball.ballVelocity < 0.15f)) {
            goto takeBase;
        }
        if (base == 1 && g_Ball.ballAngleFromHome > 0x200 && g_Ball.ballAngleFromHome < 0x400) {
            if (f->_0A8[base] < g_Fielders[other]._0A8[base] - 5.0f) {
                goto takeBase;
            }
            continue;
        }
        if (base != 3 || g_Ball.ballAngleFromHome <= 0x400 || g_Ball.ballAngleFromHome >= 0x600) {
            goto takeBase;
        }
        if (f->_0A8[base] < g_Fielders[other]._0A8[base] - 5.0f) {
            goto takeBase;
        }
    }
    if (!g_FieldingLogic.playerAtMoundCutoffLocation && (other = g_FieldingLogic._0D8) != -1 &&
        (f->_0B8 < 5.0f || f->_0B8 + 3.0f < g_Fielders[g_FieldingLogic._0D8]._0B8)) {
        goto takeCutoff;
    }
    return FALSE;

takeBase:
    if (g_Ball.fielderBeingThrownTo == other) {
        g_Ball.fielderBeingThrownTo = fielder;
    }
    if (other >= 0) {
        ReleaseFielderAssignment(other);
        FielderSetState(other, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        g_Fielders[other]._1D5 = 3;
    }
    f->_18C = base;
    f->_1D7 = 1;
    FielderSetState(fielder, FIELDER_ACTION_COVER_BASE);
    g_FieldingLogic._0D0[base] = fielder;
    return TRUE;

takeCutoff:
    if (other >= 0 && g_Ball.fielderWBallIndex != other) {
        ReleaseFielderAssignment(other);
        FielderSetState(other, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        g_Fielders[other]._1D5 = 4;
    }
    f->_18C = 5;
    f->_1D7 = 2;
    FielderSetState(fielder, FIELDER_ACTION_WALK_TO_SPOT);
    g_FieldingLogic._0D8 = fielder;
    return TRUE;
}

// .text:0x0003C484 size:0x110 mapped:0x8067B518
BOOL FielderTryMoveOffBase(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_0A8[0] < 5.0f) {
        f->_18C = 9;
    } else if (f->_0A8[1] < 5.0f) {
        f->_18C = FielderChooseSharedSpot(fielder);
    } else if (f->_0A8[2] < 5.0f) {
        f->_18C = FielderChooseSharedSpot(fielder);
    } else if (f->_0A8[3] < 5.0f) {
        f->_18C = FielderChooseSharedSpot(fielder);
    } else {
        return FALSE;
    }
    f->_1D7 = 2;
    FielderSetState(fielder, FIELDER_ACTION_WALK_TO_SPOT);
    f->_1D6 = 11;
    return TRUE;
}

// .text:0x0003C270 size:0x214 mapped:0x8067B304
BOOL FielderClearBasepath(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    f->_18C = 0xE;
    f->_1D7 = 2;
    FielderSetState(fielder, FIELDER_ACTION_WALK_TO_SPOT);
    f->_1D6 = 0xB;
    SetFielderTarget(fielder, g_BaseCoords[4].x, g_BaseCoords[4].z);
    return TRUE;
}

// .text:0x0003C220 size:0x50 mapped:0x8067B2B4
void FielderStateIdle(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (FielderIsMovementBlocked(fielder) == 0) {
        f->_050 = 0.0f;
        f->_068 = 0.0f;
    }
}

// .text:0x0003C1A8 size:0x78 mapped:0x8067B23C
void FielderStateHoldPosition(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_1EC == 0 && FielderIsMovementBlocked(fielder) == 0) {
        f->_050 = 0.0f;
        f->_1E3 = 1;
        f->_1D5 = 0;
        f->_014 = f->_000;
        f->_01C = f->_008;
    }
}

// .text:0x0003BE50 size:0x358 mapped:0x8067AEE4
void MoundCutoffAdjustToThrow(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 t;
    f32 z;
    f32 x;

    if (f->_1EC != 0) {
        return;
    }
    if (g_Ball.framesSinceThrowStarted == 5 && g_Ball.ballVelocity != 0.0f) {
        t = f->_074 / g_Ball.ballVelocity;
        x = g_Ball.physicsSubstruct.velocity.x * t + g_Ball.AtBat_Contact_BallPos.x;
        z = g_Ball.physicsSubstruct.velocity.z * t + g_Ball.AtBat_Contact_BallPos.z;
        dx = f->_000 - x;
        dz = f->_008 - z;
        dx2 = dx * dx;
        dz2 = dz * dz;
        if (dolsqrtf2(dx2 + dz2) > f->_0E8) {
            f->_1E9 = 1;
            SetFielderTarget(fielder, x, z);
        }
    }
    FielderMoveStep(fielder);
    if (f->_1E9 != 0 && f->_050 == 0.0f) {
        f->_1E9 = 0;
    }
    if (g_Ball.fielderBeingThrownTo == fielder) {
        CheckThrowGotAway();
    }
}

// .text:0x0003B9E4 size:0x46C mapped:0x8067AA78
void FieldersUpdateHuman(void) {
    InputStruct* input;
    s32 i;

    input = &g_Controls[g_GameLogic.teams[g_GameLogic.teamFielding]];
    g_FieldingLogic._0B6 = g_FieldingLogic._0B0;
    for (i = 19; i > 0; i--) {
        lbl_3_bss_170[i] = lbl_3_bss_170[i - 1];
    }
    FielderTrackStickHoldFrames();
    if (ACTIVE_TUTORIAL()) {
        input = &g_Practice.inputs[g_GameLogic.teamFielding];
    }
    lbl_3_bss_170[0] = input->controlStickAngle;
    if (lbl_3_bss_170[0] == -1) {
        for (i = 1; i < 20; i++) {
            lbl_3_bss_170[i] = -1;
        }
    }
    if (lbl_3_bss_170[1] >= 0 && lbl_3_bss_170[2] >= 0) {
        lbl_3_bss_16C = lbl_3_bss_170[0];
    } else {
        lbl_3_bss_16C = -1;
    }
    g_FieldingLogic._148 = input->buttonInput;
    g_FieldingLogic._14A = input->newButtonInput;
    g_FieldingLogic._14C = input->repeatButtonInput;
    LatchFieldingActionButtonPress();
    if (g_Ball.framesSinceHit <= 0) {
        return;
    }
    if (g_Ball.framesSinceHit == 1) {
        FieldersAssignRolesOnHit();
    } else {
        if (g_Ball.framesSinceHit > 3) {
            FieldersPickChaser();
        }
        FieldersStepPlayFrame();
    }
    FieldersFinalizeMovement();
    if (g_Ball.ballState == BALL_STATE_HELD) {
        g_FieldingLogic._0B0 = g_Ball.fielderWBallIndex;
        g_FieldingLogic._139 = 0;
    } else if (g_Ball.ballState == BALL_STATE_THROWN) {
        if (g_FieldingLogic._0C2 < 0) {
            g_FieldingLogic._0B0 = -1;
        }
    }
}

// .text:0x0003B99C size:0x48 mapped:0x8067AA30
void LatchFieldingActionButtonPress(void) {
    if (g_Minigame.GameMode_MiniGame == 5) {
        return;
    }
    if (!(g_FieldingLogic._14A & 0x100)) {
        return;
    }
    g_FieldingLogic._08C->_2 = 2;
    g_FieldingLogic._08C->_0 = lbl_3_bss_170[0];
}

// .text:0x0003B764 size:0x238 mapped:0x8067A7F8
void UpdateFielderAboutToGetBall(void) {
    InMemFielderType* f = &g_Fielders[g_FieldingLogic._0B0];
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;

    if (g_FieldingLogic._0C4 >= 0) {
        g_Ball.fielderAboutToGetBall_hasBall = -1;
    } else if (g_FieldingLogic._0B0 >= 0 && g_Ball.looseBall_5FrameCountdown == 0) {
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
            if (f->_080 < 5.0f) {
                g_Ball.fielderAboutToGetBall_hasBall = g_FieldingLogic._0B0;
            } else {
                g_Ball.fielderAboutToGetBall_hasBall = -1;
            }
        } else {
            dx = f->_000 - g_Ball.physicsSubstruct.futureCoordsAndDist[1].pos.x;
            dz = f->_008 - g_Ball.physicsSubstruct.futureCoordsAndDist[1].pos.z;
            dx2 = dx * dx;
            dz2 = dz * dz;
            if (dolsqrtf2(dx2 + dz2) <= f->_074) {
                if (DistToBallPath(f->_000, f->_008) < f->_0E8) {
                    g_Ball.fielderAboutToGetBall_hasBall = g_FieldingLogic._0B0;
                } else {
                    g_Ball.fielderAboutToGetBall_hasBall = -1;
                }
            }
        }
        if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
            g_Ball.ballIsLooseInd_unused = 0;
            g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 0;
            g_Ball.fielderBeingThrownTo = -1;
        }
    }
}

// .text:0x0003B370 size:0x3F4 mapped:0x8067A404
void FielderStatePlayerChase(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_PIRANHA_PANIC && g_Minigame.GameMode_MiniGame != MINI_GAME_ID_STAR_DASH &&
        g_Ball.framesSinceHit <= 0) {
        return;
    }
    switch (FielderIsMovementBlocked(fielder)) {
    case 2:
        return;
    case 1:
        break;
    default: {
        s32 target = lbl_3_bss_170[0];

        if (g_FieldingLogic._10E) {
            target = -1;
        }
        f->_19E = target;
        if (!g_GameLogic.autoFielding[g_GameLogic.awayTeamBattingInd_battingTeam] && target >= 0 && f->_1A0 > 10) {
            g_FieldingLogic._0CC = -1;
        }
        if (target >= 0 && g_FieldingLogic._070->_1A != 3 && g_FieldingLogic._070->_1A != 4) {
            if (g_FieldingLogic._14A & 0x200) {
                g_FieldingLogic._070->_0C = 0;
            }
            if (ACTIVE_TUTORIAL() && g_Practice.practice_fielding_enableSprinting) {
                g_FieldingLogic._070->_0C = 0;
            }
        }
        MoveControlledFielder(fielder);
        break;
    }
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        return;
    }
    if (g_Ball.ballState != BALL_STATE_HIT && g_Ball.ballState != BALL_STATE_LOOSE) {
        if (f->_18C == 6) {
            FielderSetState(fielder, FIELDER_ACTION_START_CUTOFF);
        } else {
            FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        }
        if (fielder <= 5) {
            f->_1D5 = 3;
        } else {
            f->_1D5 = 2;
        }
        g_FieldingLogic._0B0 = -1;
    }
    if (f->_18C >= 0 && f->_18C <= 3 && f->_0A8[f->_18C] > 3.0f) {
        ReleaseFielderAssignment(fielder);
    }
}

// .text:0x0003AE34 size:0x53C mapped:0x80679EC8
void FielderStateAssistedChase(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_Ball.framesSinceHit <= 0) {
        return;
    }
    if (f->_1FF == 0) {
        f->_201 = 0;
        if (g_FieldingLogic._0B6 == fielder && fielder >= 6 && fielder <= 8) {
            f->_201 = 1;
        }
        f->_1FF = 1;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BATTING) {
        return;
    }
    switch (FielderIsMovementBlocked(fielder)) {
    case 2:
        return;
    case 1:
        break;
    default:
        if (f->_1FF == 1) {
            if (g_Ball.framesSinceHit == f->_1D2) {
                FielderChaseBallPath(fielder);
            }
            if (f->_252) {
                FielderStepCatchAction(fielder);
                f->_1A2 = 0;
                f->_1FF = 2;
            } else {
                FielderPursueBall(fielder);
            }
            FielderCheckAssistTakeover(fielder);
        } else {
            s32 target;

            if (f->_1FF == 2) {
                g_FieldingLogic._139 = 0;
            }
            target = lbl_3_bss_170[0];
            if (g_FieldingLogic._10E) {
                target = -1;
            }
            f->_19E = target;
            if (!g_GameLogic.autoFielding[g_GameLogic.awayTeamBattingInd_battingTeam] && target >= 0 && f->_1A0 > 10) {
                g_FieldingLogic._0CC = -1;
            }
            if (target >= 0 && g_FieldingLogic._070->_1A != 3 && g_FieldingLogic._070->_1A != 4) {
                if (g_FieldingLogic._14A & 0x200) {
                    g_FieldingLogic._070->_0C = 0;
                }
                if (ACTIVE_TUTORIAL() && g_Practice.practice_fielding_enableSprinting) {
                    g_FieldingLogic._070->_0C = 0;
                }
            }
            MoveControlledFielder(fielder);
        }
        break;
    }
    if (g_Ball.ballState != BALL_STATE_HIT && g_Ball.ballState != BALL_STATE_LOOSE) {
        if (f->_18C == 6) {
            FielderSetState(fielder, FIELDER_ACTION_START_CUTOFF);
        } else {
            FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        }
        if (fielder <= 5) {
            f->_1D5 = 3;
        } else {
            f->_1D5 = 2;
        }
        g_FieldingLogic._0B0 = -1;
    }
    if (f->_18C >= 0 && f->_18C <= 3 && f->_0A8[f->_18C] > 3.0f) {
        ReleaseFielderAssignment(fielder);
    }
    if (g_FieldingLogic._0B0 != fielder) {
        InMemFielderType* lead = &g_Fielders[g_FieldingLogic._0B0];

        if (g_Ball.framesSinceHit >= lbl_3_data_484C[0] && g_FieldingLogic._139 == 0 &&
            ((lead->_256 == 1 && f->_084[g_FieldingLogic._0B0] < 15.0f) || (lead->_252 && lead->_25B == 0))) {
            FielderStopMoving(fielder);
        }
    }
}

// .text:0x0003ACC0 size:0x174 mapped:0x80679D54
void FielderCheckAssistTakeover(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s16 angle;
    s16 facing;

    if (g_Ball.fielderWithBallIndexStored >= 0) {
        goto stop;
    }
    if (fielder != g_FieldingLogic._0B0) {
        return;
    }
    if (g_FieldingLogic._139 != 0) {
        return;
    }
    if (g_Ball.framesSinceHit < lbl_3_data_484C[0]) {
        return;
    }
    if (g_Ball.framesSinceHit >= lbl_3_data_484C[1]) {
        goto stop;
    }
    if (lbl_3_bss_170[0] >= 0 && (g_FieldingLogic._148 & 0x200)) {
        goto stop;
    }
    if (ACTIVE_TUTORIAL() && g_Practice.practice_fielding_enableSprinting) {
        goto stop;
    }
    if (f->_201 != 0 && fielder >= 6 && fielder <= 8 && g_Ball.ballZoneAwayFromHome == 0) {
        return;
    }
    angle = lbl_3_bss_16C;
    if (angle < 0) {
        return;
    }
    facing = f->_19A;
    if (facing < 0) {
        if (g_Ball.framesSinceHit > f->_1D2 + 3) {
            goto stop;
        }
    } else if (AngleDiff(angle, facing) < lbl_3_data_484C[2]) {
        goto stop;
    }
    return;
stop:
    f->_1FF = 2;
    f->_201 = 0;
}

// .text:0x0003ABF0 size:0xD0 mapped:0x80679C84
void FielderStopForLeadCatcher(s32 fielder) {
    s32 idx = g_FieldingLogic._0B0;
    InMemFielderType* f = &g_Fielders[fielder];
    InMemFielderType* fb = &g_Fielders[idx];

    if (g_Ball.framesSinceHit < lbl_3_data_484C[0]) {
        return;
    }
    if (g_FieldingLogic._139 != 0) {
        return;
    }
    if (fb->_256 != 1 || !(f->_084[idx] < 15.0f)) {
        if (fb->_252 == 0 || fb->_25B != 0) {
            return;
        }
    }
    FielderStopMoving(fielder);
}

// .text:0x0003AAF8 size:0xF8 mapped:0x80679B8C
void FielderApplyStickInput(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 target = lbl_3_bss_170[0];

    if (g_FieldingLogic._10E != 0) {
        target = -1;
    }
    f->_19E = target;
    if (g_GameLogic.autoFielding[g_GameLogic.awayTeamBattingInd_battingTeam] == 0 && target >= 0 && f->_1A0 > 10) {
        g_FieldingLogic._0CC = -1;
    }
    if (target < 0) {
        return;
    }
    if (g_FieldingLogic._070->_1A != 3 && g_FieldingLogic._070->_1A != 4) {
        if (g_FieldingLogic._14A & 0x200) {
            g_FieldingLogic._070->_0C = 0;
        }
        if (ACTIVE_TUTORIAL() && g_Practice.practice_fielding_enableSprinting != 0) {
            g_FieldingLogic._070->_0C = 0;
        }
    }
}

// .text:0x0003A584 size:0x574 mapped:0x80679618
void MoveControlledFielder(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 ch = fielder;
    BOOL stopped = FALSE;
    struct _VecXYZ pos;
    s32 angle;
    f32 speed;
    s32 result;

    if (g_d_GameSettings.minigamesEnabled) {
        if (fielder == 0) {
            ch = g_Minigame.minigameControlStruct.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            ch = g_Minigame.minigameControlStruct._28[fielder - 2];
        }
    }
    if (f->_252 != 0) {
        FielderStepCatchAction(fielder);
        f->_1A2 = 0;
    } else {
        angle = f->_19E;
        if (!FielderStartDive(fielder)) {
            if (g_FieldingLogic._070->_1A == 4 && g_FieldingLogic._070->_14 == fielder) {
                f->_050 = g_FieldingLogic._070->_08 * f->_058;
                f->_030 = g_FieldingLogic._070->_00 * f->_050;
                f->_034 = g_FieldingLogic._070->_04 * f->_050;
            } else {
                if (angle < 0) {
                    if (g_FieldingLogic._070->_14 == fielder) {
                        f->_050 = g_FieldingLogic._070->_08 * f->_058;
                        if (f->_1A2 < 0x7FFE) {
                            f->_1A2++;
                        } else {
                            f->_1A2 = 0x7FFF;
                        }
                    } else {
                        if (f->_1B6 != 0) {
                            f->_050 = f->_054;
                        } else {
                            f->_050 = 0.0f;
                        }
                        if (!(f->_050 > 0.0f)) {
                            f->_1E3 = 1;
                            goto done;
                        }
                    }
                } else {
                    if (f->_1A2 < 0x7FFE) {
                        f->_1A2++;
                    } else {
                        f->_1A2 = 0x7FFF;
                    }
                    if (g_Ball.fielderWBallIndex == fielder && f->_1A2 <= lbl_3_data_49DC[0]) {
                        f->_050 = 0.0f;
                        f->_1E3 = 1;
                    } else {
                        f->_064 = shortAngleToRad_Capped(angle);
                        if (f->_1E3 == 4 || f->_1E3 == 1) {
                            f->_0BC[0] = f->_064;
                            f->_0BC[1] = f->_064;
                            f->_0BC[2] = f->_064;
                            f->_0BC[3] = f->_064;
                            f->_0BC[4] = f->_064;
                        }
                        FielderUpdateRunSpeed(fielder);
                        f->_1E3 = 0;
                        f->_1E4 = 0;
                    }
                    if (!(f->_050 > 0.0f)) {
                        goto done;
                    }
                }
                speed = f->_050;
                if (g_Ball.fielderWBallIndex == fielder && checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_BALL_DASH)) {
                    speed *= lbl_3_data_46F0;
                    gModelSystem.actors[ch]->_27A = 1;
                    if (f->_1A0 == 1) {
                        SpawnObjEffectTask(gModelSystem._2C50[ch], FIELDING_ABILITY_BALL_DASH);
                    }
                }
                f->_030 = speed * (f32)cos(f->_064);
                f->_034 = speed * (f32)sin(f->_064);
            }
            result = FielderCheckWallCollision(fielder, &pos);
            if (result == 1) {
                stopped = TRUE;
                f->_050 = 0.0f;
                f->_030 = 0.0f;
                f->_034 = 0.0f;
            } else if (result == 2) {
                if (pos.x > 55.0f || pos.x < -55.0f) {
                    f->_050 = 0.0f;
                } else {
                    f->_030 = 0.0f;
                    f->_034 = 0.0f;
                    f->_000 = pos.x;
                    f->_008 = pos.z;
                }
                stopped = TRUE;
            } else {
                f->_000 += f->_030;
                f->_008 += f->_034;
            }
            if (stopped) {
                g_FieldingLogic._070->_0E = 0;
                g_FieldingLogic._070->_10 = 0;
                g_FieldingLogic._070->_14 = -1;
                g_FieldingLogic._070->_16 = 0;
            }
        }
    }
done:
    f->_014 = f->_000;
    f->_01C = f->_008;
    f->_1F0 = 1;
}

// .text:0x0003A234 size:0x350 mapped:0x806792C8
void FielderUpdateRunSpeed(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 ch = fielder;
    f32 maxSpeed = f->_058;
    s32 i;

    if (g_d_GameSettings.minigamesEnabled) {
        if (fielder == 0) {
            ch = g_Minigame.minigameControlStruct.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            ch = g_Minigame.minigameControlStruct._28[fielder - 2];
        }
    }
    if (f->_1A0 == 0) {
        s32 move = radToShortAngle(f->_064);
        s32 diff = NormalizeAngle(move - radToShortAngle(f->_048));

        if (diff < 0x200) {
            f->_1F3 = 0;
        } else if (diff < 0x600) {
            f->_1F3 = 3;
        } else if (diff < 0xA00) {
            f->_1F3 = 1;
        } else if (diff < 0xE00) {
            f->_1F3 = 2;
        } else {
            f->_1F3 = 0;
        }
        if (f->_1E3 != 1) {
            if (f->_1F3 == 1) {
                f->_1F3 = 5;
            } else {
                f->_1F3 = 4;
            }
        }
    }
    if (f->_1F3 == 4 || f->_1F3 == 5) {
        f->_050 += 0.5f * f->_05C;
    } else {
        f->_050 += f->_05C;
    }
    for (i = 0; i < f->_217; i++) {
        maxSpeed *= lbl_3_data_46F4;
    }
    if (f->_050 > maxSpeed) {
        f->_050 = maxSpeed;
    }
    if (g_FieldingLogic._070->_14 == fielder) {
        f->_050 = g_FieldingLogic._070->_08 * maxSpeed;
    }
    if (g_Ball.fielderWBallIndex == fielder && checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_BALL_DASH)) {
        f->_050 *= lbl_3_data_46F0;
        gModelSystem.actors[ch]->_27A = 1;
        if (f->_1A0 == 1) {
            SpawnObjEffectTask(gModelSystem._2C50[ch], FIELDING_ABILITY_BALL_DASH);
        }
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
        if (g_Minigame._1D6D == f->_20D) {
            f->_050 *= lbl_3_data_21A14[6];
        }
        if (g_Minigame.playerIDWithPowerup[0] == f->_20D) {
            f->_050 *= *g_Minigame.starDashRelated_0_5Or1_5;
        }
    }
}

// .text:0x0003A1FC size:0x38 mapped:0x80679290
void FielderApplyCarryoverSpeed(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_1B6 != 0) {
        f->_050 = f->_054;
    } else {
        f->_050 = 0.0f;
    }
}

// .text:0x00039EB0 size:0x34C mapped:0x80678F44
void FieldersPickChaser(void) {
    BOOL ready = TRUE;
    BOOL reset;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BATTING) {
        return;
    }
    if (g_Ball.deadBallReason != DEAD_BALL_REASON_NONE) {
        return;
    }
    if (g_Ball.ballState == BALL_STATE_HELD) {
        return;
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && g_Ball.maxYOfHit > 7.0f) {
        if (g_Ball.framesSinceHit < lbl_3_data_49DC[41]) {
            return;
        }
    } else if (g_Ball.framesSinceHit < lbl_3_data_49DC[42]) {
        return;
    }
    if (g_Ball.ballState == BALL_STATE_THROWN && g_Ball.framesUntilThrowReachesDest > 0 && g_Ball.fielderBeingThrownTo >= 0) {
        if (g_Ball.framesSinceThrowStarted == 2 && g_FieldingLogic._0C4 != 6) {
            AssignCutoffFielder();
        }
        return;
    }
    if (--g_FieldingLogic._0DA > 0) {
        ready = FALSE;
    } else {
        g_FieldingLogic._0DA = 0;
    }
    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] == 0 && (g_FieldingLogic._148 & 0x40)) {
        return;
    }
    if (g_FieldingLogic._0B0 >= 0 && g_Fielders[g_FieldingLogic._0B0]._205 != 0) {
        return;
    }
    if (!ready) {
        return;
    }
    if (g_FieldingLogic._137 != 0) {
        return;
    }
    if (g_Ball.catchAnimationTotalFrames != 0) {
        return;
    }
    reset = FALSE;
    if (g_FieldingLogic._0B0 < 0 && g_Ball.ballState == BALL_STATE_LOOSE) {
        reset = TRUE;
    }
    if (g_FieldingLogic._13B != 0 || reset) {
        RestartBallChase();
        if (g_FieldingLogic._0B0 >= 0) {
            g_FieldingLogic._13B = 0;
        }
    } else if (g_FieldingLogic._0B4 >= 0) {
        ResolveChaseWithQueuedFielder();
    } else if (g_FieldingLogic._13A != 0 && (g_FieldingLogic._0B0 == 3 || g_FieldingLogic._0B0 == 5)) {
        PickMiddleInfieldChaser();
    } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
        UpdateFlyBallChaser();
    } else {
        UpdateGroundBallChaser();
    }
}

// .text:0x00039DC4 size:0xEC mapped:0x80678E58
void RestartBallChase(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        g_FieldingLogic._0F8[i] = 0;
        FielderSetState(i, FIELDER_ACTION_IDLE);
        g_Fielders[i]._020 = 10000.0f;
        g_Fielders[i]._024 = 0.0f;
    }
    g_FieldingLogic._0B0 = -1;
    g_FieldingLogic._0B2 = -1;
    g_FieldingLogic._0B4 = -1;
    g_FieldingLogic._0BE = -1;
    g_FieldingLogic._139 = 0;
    for (i = 0; i < 4; i++) {
        g_FieldingLogic._0D0[i] = -1;
        g_FieldingLogic._101[i] = 0;
    }
    PickNearestChasingFielder(120);
}

// .text:0x00039858 size:0x56C mapped:0x806788EC
void UpdateFlyBallChaser(void) {
    InMemFielderType* f = &g_Fielders[g_FieldingLogic._0B0];
    s32 pick;

    if (g_FieldingLogic._0B2 < 0) {
        if (g_FieldingLogic._139 == 0 && g_FieldingLogic._0DA == 0) {
            PickChaserByLandingSpot();
        }
        return;
    } else if (g_FieldingLogic._0B0 <= 5 && g_FieldingLogic._0B2 >= 6) {
        if (g_Ball.hitClassification1 == 2 || g_Ball.hitClassification1 == 5) {
            if (g_FieldingLogic._0B2 != PickFielderOfPair(g_FieldingLogic._0B0, g_FieldingLogic._0B2, 0,
                                                   g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                                                   g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z)) {
                return;
            }
        } else if (!(3.0f + f->_070 < g_Ball.ballDistanceFromHome)) {
            return;
        }
    } else {
        if (g_FieldingLogic._139 == 0) {
            return;
        }
        if (g_Ball.framesSinceHit < lbl_3_data_484C[3]) {
            return;
        }
        if (lbl_3_bss_170[0] < 0 || !(g_FieldingLogic._148 & 0x200)) {
            f32 limit;

            if (g_Ball.ballDistanceFromHome < (f32)lbl_3_data_484C[5]) {
                return;
            }
            limit = g_Ball.physicsSubstruct.hitLandingSpotDistFromHome - (f32)lbl_3_data_484C[7];
            if (limit > (f32)lbl_3_data_484C[6]) {
                limit = (f32)lbl_3_data_484C[6];
            }
            if (g_Ball.ballDistanceFromHome < limit) {
                return;
            }
        }
        if (g_Fielders[g_FieldingLogic._0B0]._080 < lbl_3_data_4848) {
            pick = g_FieldingLogic._0B0;
        } else if (g_Fielders[g_FieldingLogic._0B2]._080 < lbl_3_data_4848) {
            pick = g_FieldingLogic._0B2;
        } else {
            if (g_Ball.framesSinceHit < lbl_3_data_484C[4]) {
                s32 first = lbl_3_bss_170[0];
                s32 i;

                if (first > 0) {
                    for (i = 1; i < lbl_3_data_484C[8]; i++) {
                        if (lbl_3_bss_170[i] <= 0 || AngleDiff(first, lbl_3_bss_170[i]) > 0x200) {
                            break;
                        }
                    }
                    if (i < lbl_3_data_484C[8]) {
                        return;
                    }
                } else {
                    return;
                }
            }
            pick = PickFielderByStickAngle(g_FieldingLogic._0B0, g_FieldingLogic._0B2, FALSE,
                              0.5f * (g_Fielders[g_FieldingLogic._0B0]._014 + g_Fielders[g_FieldingLogic._0B2]._014),
                              0.5f * (g_Fielders[g_FieldingLogic._0B0]._01C + g_Fielders[g_FieldingLogic._0B2]._01C));
        }
        if (pick < 0) {
            return;
        }
        if (pick == g_FieldingLogic._0B2) {
            if (g_FieldingLogic._0BC < 0) {
                FielderSetState(g_FieldingLogic._0B0, FIELDER_ACTION_BACK_UP_OUTFIELD);
            } else {
                FielderSetState(g_FieldingLogic._0B0, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
            }
            FielderSetState(g_FieldingLogic._0B2, FIELDER_ACTION_ASSISTED_CHASE_21);
            g_FieldingLogic._0B0 = g_FieldingLogic._0B2;
        } else {
            if (g_FieldingLogic._0BC < 0) {
                FielderSetState(g_FieldingLogic._0B2, FIELDER_ACTION_BACK_UP_OUTFIELD);
            } else {
                FielderSetState(g_FieldingLogic._0B2, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
            }
            FielderSetState(g_FieldingLogic._0B0, FIELDER_ACTION_ASSISTED_CHASE_21);
        }
        g_FieldingLogic._0B2 = -1;
        g_FieldingLogic._139 = 0;
        return;
    }
    SetChasingFielder(g_FieldingLogic._0B2, TRUE);
    g_FieldingLogic._0B2 = -1;
}

// .text:0x000393B0 size:0x4A8 mapped:0x80678444
void UpdateGroundBallChaser(void) {
    InMemFielderType* fielders = g_Fielders;
    InMemFielderType* f = &fielders[g_FieldingLogic._0B0];
    s32 frame;

    if (g_Ball.framesSinceHit < 60) {
        if (g_FieldingLogic._0B0 == 3) {
            for (frame = 2; frame < 30; frame += 2) {
                if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist > fielders[2]._070) {
                    break;
                }
            }
            if (frame < 30 && g_Ball.ballAngleFromHome > fielders[2]._180 && g_Ball.ballAngleFromHome < f->_180 &&
                fielders[2]._070 > 1.0f + g_Ball.ballDistanceFromHome &&
                PickFielderOfPair(2, 3, 0, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                           g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) == 2) {
                SetChasingFielder(2, FALSE);
                return;
            }
        } else if (g_FieldingLogic._0B0 == 5) {
            for (frame = 2; frame < 30; frame += 2) {
                if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist > fielders[4]._070) {
                    break;
                }
            }
            if (frame < 30 && g_Ball.ballAngleFromHome < fielders[4]._180 && g_Ball.ballAngleFromHome > f->_180 &&
                fielders[4]._070 > 1.0f + g_Ball.ballDistanceFromHome &&
                PickFielderOfPair(4, 5, 0, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                           g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) == 4) {
                SetChasingFielder(4, FALSE);
                return;
            }
        }
    }
    if (g_FieldingLogic._0B2 >= 0) {
        s32 pick;
        f32 x;
        f32 z;

        if (g_FieldingLogic._0B0 > 5) {
            return;
        }
        if (g_FieldingLogic._0B2 < 6) {
            return;
        }
        pick = -1;
        x = g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.x;
        z = g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.z;
        if (g_Ball.ballVelocity < 0.2f || g_Ball.ballState == BALL_STATE_LOOSE) {
            if (g_Ball.ballVelocity < 0.1f && g_Ball.ballState == BALL_STATE_HIT && g_Ball.ballZoneAwayFromHome <= 1 &&
                f->_070 > g_Ball.ballDistanceFromHome && f->_07C < 5.0f) {
                FielderSetState(g_FieldingLogic._0B2, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
                g_FieldingLogic._0B2 = -1;
            }
            pick = PickFielderOfPair(g_FieldingLogic._0B0, g_FieldingLogic._0B2, 0, x, z);
        } else if (3.0f + f->_070 < g_Ball.ballDistanceFromHome) {
            pick = PickFielderOfPair(g_FieldingLogic._0B0, g_FieldingLogic._0B2, 0, x, z);
        }
        if (g_FieldingLogic._0B2 != pick) {
            return;
        }
    } else {
        if ((g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED || g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL || g_Ball.ballState == BALL_STATE_LOOSE) &&
            g_Ball.ballVelocity < 0.25f && g_Fielders[g_FieldingLogic._0B0]._074 > 8.0f) {
            PickNearestChasingFielder(30);
        }
        return;
    }
    SetChasingFielder(g_FieldingLogic._0B2, TRUE);
    g_FieldingLogic._0B2 = -1;
}

// .text:0x00038FF8 size:0x3B8 mapped:0x8067808C
void ResolveChaseWithQueuedFielder(void) {
    s32 frame;
    InMemFielderType* f = &g_Fielders[g_FieldingLogic._0B0];
    f32 reach = f->_070;
    s32 pick;

    for (frame = 1; frame < 61; frame += 3) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist > reach) {
            break;
        }
    }
    if (g_FieldingLogic._0B0 != 1) {
        if (frame <= 1) {
            goto take;
        }
        if (f->_07C < 2.5f) {
            if (lbl_3_bss_16C >= 0 &&
                AngleDiff(lbl_3_bss_16C, (s16)Atan2Angle(g_Ball.AtBat_Contact_BallPos.x - f->_000,
                                                          g_Ball.AtBat_Contact_BallPos.z - f->_008)) < 0x100) {
                goto keep;
            }
            if (g_FieldingLogic._0B0 >= 2 && g_FieldingLogic._0B0 <= 5 &&
                (g_Ball.hitClassification2 == 2 || g_Ball.hitClassification2 == 3)) {
                goto keep;
            }
        }
    }
    if (g_Fielders[g_FieldingLogic._0B0]._1DB == 0 || g_Fielders[g_FieldingLogic._0B2]._1DB == 0) {
        pick = PickFielderOfPair(g_FieldingLogic._0B0, g_FieldingLogic._0B2, 3,
                          g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                          g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
    } else {
        pick = PickFielderOfPair(g_FieldingLogic._0B0, g_FieldingLogic._0B2, 3,
                          g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                          g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
    }
    if (pick >= 0) {
        if (pick == g_FieldingLogic._0B2) {
            goto take;
        }
        if (pick == g_FieldingLogic._0B0) {
            goto keep;
        }
    }
    if (g_Ball.framesSinceHit > 90) {
        if (g_Ball.framesSinceBallHitGroundOrWasCaught >= 0) {
            goto keep;
        }
        if (g_Fielders[g_FieldingLogic._0B0]._080 <= g_Fielders[g_FieldingLogic._0B2]._080) {
            goto keep;
        }
        goto take;
    }
    return;
keep:
    g_FieldingLogic._139 = 0;
    if (g_FieldingLogic._0B0 == 0) {
        return;
    }
    goto next;
take:
    if (g_FieldingLogic._13A != 0 && (g_FieldingLogic._0B2 == 3 || g_FieldingLogic._0B2 == 5)) {
        PickMiddleInfieldChaser();
        if (g_FieldingLogic._13A != 0) {
            if (g_Ball.ballDistanceFromHome - 3.0f > g_Fielders[g_FieldingLogic._0B0]._070) {
                SetChasingFielder(g_FieldingLogic._0B2, TRUE);
                goto next;
            }
            return;
        }
    } else {
        SetChasingFielder(g_FieldingLogic._0B2, TRUE);
    }
next:
    g_FieldingLogic._0B2 = g_FieldingLogic._0B4;
    g_FieldingLogic._0B4 = -1;
    g_FieldingLogic._139 = 0;
}

// .text:0x00038D10 size:0x2E8 mapped:0x80677DA4
void PickMiddleInfieldChaser(void) {
    s32 chaser;
    s32 i;
    f32 x;
    f32 z;
    f32 half;

    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && (g_FieldingLogic._0B0 == 3 || g_FieldingLogic._0B0 == 5) &&
        g_Fielders[g_FieldingLogic._0B0]._080 < g_Fielders[g_FieldingLogic._0B0]._0E8) {
        chaser = g_FieldingLogic._0B0;
    } else {
        if ((g_Fielders[3]._1DB == 0 || g_Fielders[5]._1DB == 0) && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
            x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
        } else {
            half = 0.5f * (g_Fielders[3]._070 + g_Fielders[5]._070);
            for (i = 1; i < 120; i += 3) {
                if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist > half) {
                    break;
                }
            }
            x = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
            z = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
        }
        chaser = PickFielderByStickAngle(3, 5, TRUE, x, z);
        if (chaser < 0) {
            if (g_Ball.ballZoneAwayFromHome >= 2 && lbl_3_bss_16C > 0xA00 && lbl_3_bss_16C < 0xE00) {
                g_FieldingLogic._13A = 0;
            }
            return;
        }
    }
    if (chaser == 3) {
        SetChasingFielder(3, TRUE);
        FielderSetState(5, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
    } else {
        SetChasingFielder(5, TRUE);
        FielderSetState(3, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
    }
    g_FieldingLogic._13A = 0;
}

// .text:0x00038790 size:0x580 mapped:0x80677824
void SetChasingFielder(s32 fielder, BOOL relay) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 prev = g_FieldingLogic._0B0;

    if (fielder < 0) {
        return;
    }
    if (fielder == prev) {
        return;
    }
    if (g_Ball.ballState == BALL_STATE_HIT && g_Ball.ballAngleFromHome >= 984 && g_Ball.ballAngleFromHome < 1064) {
        if (prev == 3 && fielder == 5 && f->_18C == 2 && f->_084[3] < 8.0f) {
            return;
        }
        if (prev == 5 && fielder == 3 && f->_18C == 2 && f->_084[5] < 8.0f) {
            return;
        }
    }
    if (g_Ball.ballState == BALL_STATE_HIT && g_Ball.hitClassification2 <= 6 && fielder == 1 &&
        (lbl_3_bss_170[0] >= 0x800 || lbl_3_bss_170[0] == 0)) {
        return;
    }
    g_FieldingLogic._0B0 = fielder;
    if (!relay) {
        FielderSetState(g_FieldingLogic._0B0, FIELDER_ACTION_PLAYER_CHASE);
    } else {
        FielderSetState(g_FieldingLogic._0B0, FIELDER_ACTION_ASSISTED_CHASE_21);
    }
    if (f->_18C >= 0 && f->_18C <= 5) {
        ReleaseFielderAssignment(fielder);
    }
    if (g_FieldingLogic._0B0 == g_FieldingLogic._0BE) {
        g_FieldingLogic._0BE = -1;
    }
    if (prev >= 0) {
        if (prev >= 6) {
            FielderSetState(prev, FIELDER_ACTION_BACK_UP_PLAY);
        } else if (g_Ball.ballState == BALL_STATE_HIT) {
            if (g_Fielders[prev]._070 > 3.0f + f->_070) {
                FielderSetState(prev, FIELDER_ACTION_BACK_UP_PLAY);
            } else if (g_Fielders[prev]._18C == 6) {
                FielderSetState(prev, FIELDER_ACTION_START_CUTOFF);
            } else {
                FielderSetState(prev, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
                g_Fielders[prev]._1D5 = 4;
            }
        } else {
            FielderSetState(prev, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
            g_Fielders[prev]._1D5 = 4;
        }
    }
    if (g_Ball.framesSinceHit < 30) {
        g_FieldingLogic._0DA = 20;
    } else {
        g_FieldingLogic._0DA = 45;
    }
}

// .text:0x00038304 size:0x48C mapped:0x80677398
void PickChaserByLandingSpot(void) {
    BOOL deep;
    s32 pick;
    s32 i;
    s32 players[3];
    f32 distances[3];
    f32 landing;

    if (g_FieldingLogic._0B0 >= 0 && g_Fielders[g_FieldingLogic._0B0]._080 < 5.0f) {
        return;
    }
    landing = g_Ball.physicsSubstruct.hitLandingSpotDistFromHome;
    deep = FALSE;
    if (landing > 50.0f) {
        if (g_FieldingLogic._0B0 >= 6) {
            deep = TRUE;
        } else {
            f32 dist = g_Ball.ballDistanceFromHome - 5.0f;

            if (dist > g_Fielders[2]._070 && dist > g_Fielders[3]._070 && dist > g_Fielders[4]._070 &&
                dist > g_Fielders[5]._070) {
                deep = TRUE;
            }
        }
    }
    if (landing > 68.0f || deep) {
        s32 near;
        s32 far;

        if (g_Fielders[6]._080 < g_Fielders[8]._080) {
            if (g_Fielders[6]._080 < g_Fielders[7]._080) {
                near = 6;
                far = 7;
            } else {
                near = 7;
                far = 6;
            }
        } else if (g_Fielders[8]._080 < g_Fielders[7]._080) {
            near = 8;
            far = 7;
        } else {
            near = 7;
            far = 8;
        }
        if (20.0f + g_Fielders[near]._080 < g_Fielders[far]._080) {
            pick = near;
        } else {
            pick = PickFielderOfPair(near, far, 0, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                              g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
        }
    } else {
        players[0] = players[1] = players[2] = -1;
        distances[0] = distances[1] = distances[2] = 999.9f;
        for (i = 0; i < 9; i++) {
            f32 t = g_Fielders[i]._080;

            if (distances[0] > t) {
                distances[2] = distances[1];
                players[2] = players[1];
                distances[1] = distances[0];
                players[1] = players[0];
                distances[0] = t;
                players[0] = i;
            } else if (distances[1] > t) {
                distances[2] = distances[1];
                players[2] = players[1];
                distances[1] = t;
                players[1] = i;
            } else if (distances[2] > t) {
                distances[2] = t;
                players[2] = i;
            }
        }
        if (landing > 40.0f) {
            if (distances[0] <= 8.0f && players[0] == g_FieldingLogic._0B0) {
                pick = players[0];
            } else if (distances[1] - distances[0] > 20.0f) {
                pick = players[0];
            } else if (distances[2] - distances[1] > 20.0f) {
                pick = PickFielderOfPair(players[0], players[1], 0, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                                  g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
            } else {
                pick = PickFielderOfThree(players[0], players[1], players[2], g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                                  g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
            }
        } else {
            pick = PickFielderOfThree(players[0], players[1], players[2], g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                              g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
        }
    }
    SetChasingFielder(pick, FALSE);
}

// .text:0x00038234 size:0xD0 mapped:0x806772C8
void PickChaserByHitType(void) {
    if (g_Ball.hitClassification2 <= 4 || g_Ball.hitClassification2 == 7) {
        PickGroundBallChaser();
    } else if (g_Ball.maxYOfHit > 7.0f) {
        PickChaserByLandingSpot();
    } else if (g_Ball.maxYOfHit < 4.0f) {
        PickGroundBallChaser();
    } else if (g_Ball.someYCoord > 5.0f) {
        PickChaserByLandingSpot();
    } else if (g_Ball.ballDistanceFromHome < 60.0f) {
        if (lbl_3_bss_170[0] >= 0x900 && lbl_3_bss_170[0] < 0xF00) {
            PickChaserByLandingSpot();
        } else {
            PickGroundBallChaser();
        }
    } else {
        PickChaserByLandingSpot();
    }
}

// .text:0x00038000 size:0x234 mapped:0x80677094
void PickGroundBallChaser(void) {
    s16 angle = g_Ball.ballAngleFromHome;
    f32 extra;
    f32 reach;
    s32 frame = 30;
    f32 margin = 5.0f;
    s32 outfielder = 0;
    s32 pick;

    if (angle >= 0x800) {
        pick = 1;
    } else {
        if (angle < 0x300 &&
            (angle < g_Fielders[2]._180 || AngleDiff(angle, g_Fielders[3]._180) >= 0x100)) {
            outfielder = 8;
            reach = g_Fielders[2]._070;
        } else if (angle > 0x500 &&
                   (angle >= g_Fielders[4]._180 || AngleDiff(angle, g_Fielders[5]._180) >= 0x100)) {
            outfielder = 6;
            reach = g_Fielders[4]._070;
        } else if (angle < g_Fielders[3]._180) {
            if (g_Fielders[3]._070 >= g_Fielders[2]._070) {
                reach = g_Fielders[3]._070;
            } else {
                reach = g_Fielders[2]._070;
            }
        } else if (angle >= g_Fielders[5]._180) {
            if (g_Fielders[5]._070 >= g_Fielders[4]._070) {
                reach = g_Fielders[5]._070;
            } else {
                reach = g_Fielders[4]._070;
            }
        } else {
            if (g_Fielders[3]._070 >= g_Fielders[5]._070) {
                reach = g_Fielders[3]._070;
            } else {
                reach = g_Fielders[5]._070;
            }
        }
        if (g_Ball.ballVelocity > 0.3f) {
            extra = g_Ball.ballVelocity - 0.3f;
            margin -= 10.0f * extra;
            frame += (s32)(100.0f * extra);
        }
        if (reach + margin > g_Ball.ballDistanceFromHome) {
            pick = SelectInfieldChaserByStick();
        } else {
            pick = PickFielderNearPoint(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                              g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
            if (outfielder == 8 && pick == 3) {
                pick = 8;
            }
            if (outfielder == 6 && pick == 5) {
                pick = 6;
            }
        }
    }
    SetChasingFielder(pick, FALSE);
}

// .text:0x000378B4 size:0x74C mapped:0x80676948
s32 SelectInfieldChaserByStick(void) {
    s32 result = -1;
    s32 throwAngle = lbl_3_bss_170[0];
    s32 ballAngle = g_Ball.ballAngleFromHome;
    s32 turn = 0x800;
    s32 pad;

    if (lbl_3_bss_170[0] >= 0 && lbl_3_bss_170[3] >= 0) {
        turn = __abs(lbl_3_bss_170[0] - lbl_3_bss_170[3]);
        if (turn > 0x800) {
            turn = 0x1000 - turn;
        }
    }
    if (g_FieldingLogic._0B0 == 0) {
        if (ballAngle >= g_Fielders[0]._180 - 0x40 && ballAngle < g_Fielders[0]._180 + 0x40 &&
            g_Ball.ballDistanceFromHome - g_Fielders[0]._070 < 3.0f) {
            result = 0;
            goto done;
        }
        if (ballAngle < g_Fielders[0]._180) {
            if (throwAngle >= 0xF00 || (throwAngle >= 0 && throwAngle < 0x300)) {
                result = 0;
                goto done;
            }
            if (throwAngle >= 0xB00 && throwAngle < 0xF00 &&
                g_Ball.ballDistanceFromHome - g_Fielders[0]._070 < 3.0f) {
                result = 0;
                goto done;
            }
        } else {
            if (throwAngle >= 0x500 && throwAngle < 0x900) {
                result = 0;
                goto done;
            }
            if (throwAngle >= 0x900 && throwAngle < 0xD00 &&
                g_Ball.ballDistanceFromHome - g_Fielders[0]._070 < 3.0f) {
                result = 0;
                goto done;
            }
        }
    }
    if (__abs(g_Fielders[2]._180 - g_Fielders[3]._180) < 0x40 &&
        ((g_FieldingLogic._0B0 != 2 && g_FieldingLogic._0B0 != 3) || turn >= 0x400)) {
        s32 mid = (g_Fielders[2]._180 + g_Fielders[3]._180) / 2;

        if (ballAngle >= mid - 0x100 && ballAngle < mid + 0x100) {
            if (g_Fielders[2]._070 < g_Fielders[3]._070) {
                if (g_Fielders[2]._070 > g_Ball.ballDistanceFromHome) {
                    result = 2;
                    goto done;
                }
                if (3.0f + g_Fielders[3]._070 > g_Ball.ballDistanceFromHome) {
                    result = 3;
                    goto done;
                }
            } else {
                if (g_Fielders[3]._070 > g_Ball.ballDistanceFromHome) {
                    result = 2;
                    goto done;
                }
                if (3.0f + g_Fielders[2]._070 > g_Ball.ballDistanceFromHome) {
                    result = 3;
                    goto done;
                }
            }
        }
    }
    if (__abs(g_Fielders[4]._180 - g_Fielders[5]._180) < 0x40 &&
        ((g_FieldingLogic._0B0 != 4 && g_FieldingLogic._0B0 != 5) || turn >= 0x400)) {
        s32 mid = (g_Fielders[4]._180 + g_Fielders[5]._180) / 2;

        if (ballAngle >= mid - 0x100 && ballAngle < mid + 0x100) {
            if (g_Fielders[4]._070 <= g_Fielders[5]._070) {
                if (g_Fielders[4]._070 > g_Ball.ballDistanceFromHome) {
                    result = 4;
                    goto done;
                }
                if (3.0f + g_Fielders[5]._070 > g_Ball.ballDistanceFromHome) {
                    result = 5;
                    goto done;
                }
            } else {
                if (g_Fielders[5]._070 > g_Ball.ballDistanceFromHome) {
                    result = 5;
                    goto done;
                }
                if (3.0f + g_Fielders[4]._070 > g_Ball.ballDistanceFromHome) {
                    result = 4;
                    goto done;
                }
            }
        }
    }
    if (ballAngle < g_Fielders[2]._180 + 0x40) {
        if (g_FieldingLogic._0B0 == 3 && turn < 0x400) {
            goto done;
        }
        result = 2;
        goto done;
    }
    if (ballAngle >= g_Fielders[4]._180 - 0x40 && ballAngle < 0x800) {
        if (g_FieldingLogic._0B0 == 5 && turn < 0x400) {
            goto done;
        }
        result = 4;
        goto done;
    }
    pad = 0;
    if (g_FieldingLogic._0B0 == 3) {
        pad = 0x20;
    }
    if (ballAngle >= g_Fielders[3]._180 - (pad + 0x40) && ballAngle < g_Fielders[3]._180 + (pad + 0x40)) {
        if (g_FieldingLogic._0B0 == 2) {
            if (throwAngle >= 0x500 && throwAngle < 0x900) {
                result = 2;
                goto done;
            }
            result = 3;
            goto done;
        }
        if (g_FieldingLogic._0B0 == 5 && g_Fielders[3]._18C == 2 && turn < 0x400) {
            goto done;
        }
        if (g_FieldingLogic._0B0 == 5 && g_Fielders[3]._18C == 2 && 5.0f + g_Fielders[3]._070 < g_Ball.ballDistanceFromHome) {
            goto done;
        }
        result = 3;
        goto done;
    }
    pad = 0;
    if (g_FieldingLogic._0B0 == 2) {
        pad = 0x20;
    }
    if (ballAngle >= g_Fielders[5]._180 - (pad + 0x40) && ballAngle < g_Fielders[5]._180 + (pad + 0x40)) {
        if (g_FieldingLogic._0B0 == 4) {
            if ((throwAngle >= 0 && throwAngle < 0x300) || throwAngle >= 0xF00) {
                result = 4;
                goto done;
            }
            result = 5;
            goto done;
        }
        if (g_FieldingLogic._0B0 == 3 && g_Fielders[5]._18C == 2 && turn < 0x400) {
            goto done;
        }
        if (g_FieldingLogic._0B0 == 3 && g_Fielders[5]._18C == 2 && 5.0f + g_Fielders[5]._070 < g_Ball.ballDistanceFromHome) {
            goto done;
        }
        result = 5;
        goto done;
    }
    if (ballAngle >= g_Fielders[2]._180 && ballAngle < g_Fielders[3]._180) {
        if (throwAngle >= 0x300 && throwAngle < 0x700) {
            result = 2;
            goto done;
        }
        if (throwAngle >= 0x700 && throwAngle < 0x900) {
            if (5.0f + g_Fielders[2]._008 > g_Ball.AtBat_Contact_BallPos.z) {
                result = 2;
                goto done;
            }
            goto done;
        }
        if (throwAngle >= 0xD00 || (throwAngle >= 0 && throwAngle < 0x300)) {
            result = 3;
            goto done;
        }
        goto done;
    }
    if (ballAngle >= g_Fielders[5]._180 && ballAngle < g_Fielders[4]._180) {
        if (throwAngle >= 0x100 && throwAngle < 0x500) {
            result = 4;
            goto done;
        }
        if (throwAngle >= 0xF00 || (throwAngle >= 0 && throwAngle < 0x100)) {
            if (5.0f + g_Fielders[4]._008 > g_Ball.AtBat_Contact_BallPos.z) {
                result = 4;
                goto done;
            }
            goto done;
        }
        if (throwAngle >= 0x500 && throwAngle < 0xB00) {
            result = 5;
            goto done;
        }
        goto done;
    }
    if (ballAngle >= g_Fielders[3]._180 && ballAngle < g_Fielders[5]._180) {
        if (g_Ball.ballDistanceFromHome < 5.0f + g_Fielders[0]._070) {
            if (ballAngle < g_Fielders[0]._180) {
                if (throwAngle > 0xD00 || (throwAngle >= 0 && throwAngle < 0x100)) {
                    result = 0;
                    goto done;
                }
            } else if (throwAngle >= 0x700 && throwAngle < 0xB00) {
                result = 0;
                goto done;
            }
        }
        if (throwAngle >= 0x500 && throwAngle < 0xB00) {
            result = 3;
            goto done;
        }
        if (throwAngle > 0xD00 || (throwAngle >= 0 && throwAngle < 0x300)) {
            result = 5;
            goto done;
        }
    }
done:
    return result;
}

// .text:0x00037610 size:0x2A4 mapped:0x806766A4
void PickNearestChasingFielder(s32 frame) {
    s32 best = -1;
    f32 bestTime = 1000.0f;
    s32 i;

    for (i = 0; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];

        if (f->_074 < 5.0f && f->_20F == 0 && f->_074 < bestTime &&
            (f->_210 == 0 || !(0.05f * f->_1C0 + f->_074 > bestTime))) {
            bestTime = f->_074;
            best = i;
        }
    }
    if (best >= 0) {
        if (!(g_Fielders[best]._074 < 5.0f)) {
            f32 dx = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x - g_Fielders[best]._000;
            f32 dz = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z - g_Fielders[best]._008;
            f32 dx2 = dx * dx;
            f32 dz2 = dz * dz;

            if (dolsqrtf2(dx2 + dz2) > 5.0f) {
                best = -1;
            }
        }
    }
    if (best >= 0 && best != g_FieldingLogic._0B0 && g_FieldingLogic._0B0 >= 0) {
        InMemFielderType* f = &g_Fielders[g_FieldingLogic._0B0];

        if (f->_074 < 8.0f && f->_20F == 0) {
            best = -1;
        }
    }
    SetChasingFielder(best >= 0 ? best
                         : PickFielderNearPoint(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                                      g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z),
               FALSE);
}

// .text:0x00037588 size:0x88 mapped:0x8067661C
void PickChaserByBallSpeed(void) {
    if (g_Ball.ballVelocity > 0.17f) {
        SetChasingFielder(SelectInfieldChaserByStick(), FALSE);
    } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && g_Ball.hitClassification1 != 0) {
        PickNearestChasingFielder(g_Ball.framesUntilBallHitsGround);
    } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
        PickNearestChasingFielder(30);
    } else {
        PickNearestChasingFielder(30);
    }
}

// .text:0x0003740C size:0x17C mapped:0x806764A0
void SwitchChaseToOutfielder(void) {
    f32 maxReach = 0.0f;
    s32 bestDiff = 0x1000;
    s32 best = -1;
    s32 i;
    s32 diff;

    if (g_Ball.ballState == BALL_STATE_HIT && g_FieldingLogic._0B0 <= 5) {
        for (i = 0; i < 6; i++) {
            if (g_Fielders[i]._070 > maxReach) {
                maxReach = g_Fielders[i]._070;
            }
        }
        if (5.0f + maxReach < g_Ball.ballDistanceFromHome) {
            for (i = 6; i < 9; i++) {
                diff = __abs(g_Ball.ballAngleFromHome - g_Fielders[i]._180);
                if (bestDiff > diff) {
                    bestDiff = diff;
                    best = i;
                }
            }
            // Tests the loop counter, which is always 9 here, rather than best.
            if (i >= 0) {
                SetChasingFielder(best, FALSE);
            }
        }
    }
}

// .text:0x00037114 size:0x2F8 mapped:0x806761A8
s32 PickFielderByStickAngle(s32 a, s32 b, BOOL wide, f32 x, f32 z) {
    InMemFielderType* fa = &g_Fielders[a];
    InMemFielderType* fb = &g_Fielders[b];
    s32 ball = lbl_3_bss_16C;
    s32 angA;
    s32 angB;
    s32 diffA;
    s32 diffB;
    f32 dx;
    f32 dz;
    f32 dist;

    if (ball < 0) {
        return -1;
    }
    dx = x - fa->_000;
    dz = z - fa->_008;
    dist = dolsqrtf2(dx * dx + dz * dz);
    angA = Atan2Angle(dx, dz);
    dx = x - fb->_000;
    dz = z - fb->_008;
    dist = dolsqrtf2(dx * dx + dz * dz);
    angB = Atan2Angle(dx, dz);
    if (wide) {
        if (ball >= 0x580 && ball < 0xA80) {
            if (angA >= 0x580 && angA < 0xA80 && angB >= 0x580 && angB < 0xA80) {
                goto nearest;
            }
            if (angA >= 0x580 && angA < 0xA80) {
                return a;
            }
            if (angB >= 0x580 && angB < 0xA80) {
                return b;
            }
        } else if (ball <= 0x280 && ball >= 0xD80) {
            if ((angA < 0x280 || angA >= 0xD80) && (angB < 0x280 || angB >= 0xD80)) {
                goto nearest;
            }
            if (angA < 0x280 || angA >= 0xD80) {
                return a;
            }
            if (angB < 0x280 || angB >= 0xD80) {
                return b;
            }
        }
    } else if (ball >= 0x400 && ball < 0xC00) {
        if (!(angA >= 0x400 && angA < 0xC00 && angB >= 0x400 && angB < 0xC00)) {
            if (angA >= 0x400 && angA < 0xC00) {
                return a;
            }
            if (angB >= 0x400 && angB < 0xC00) {
                return b;
            }
        }
    } else if (!((angA < 0x400 || angA >= 0xC00) && (angB < 0x400 || angB >= 0xC00))) {
        if (angA < 0x400 || angA >= 0xC00) {
            return a;
        }
        if (angB < 0x400 || angB >= 0xC00) {
            return b;
        }
    }
    if (wide) {
        return -1;
    }
    diffA = AngleDiff(lbl_3_bss_16C, angA);
    diffB = AngleDiff(lbl_3_bss_16C, angB);
    if (__abs(diffA - diffB) > 0x100) {
        if (diffA > 0x400) {
            if (diffB > 0x400) {
                return -1;
            }
            return b;
        }
        if (diffB > 0x400) {
            if (diffA > 0x400) {
                return -1;
            }
            return a;
        }
    }
nearest:
    if (angA < angB) {
        return a;
    }
    return b;
}

// .text:0x00036678 size:0xA9C mapped:0x8067570C
s32 PickFielderOfPair(s32 a, s32 b, s32 mode, f32 x, f32 z) {
    s16 angA;
    s16 angB;
    s16 diff;
    f32 distA;
    f32 distB;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 gap;
    s16 offA;
    s16 offB;

    if (lbl_3_bss_16C < 0) {
        return -1;
    }
    angA = radToShortAngle(atan2(z - g_Fielders[a]._008, x - g_Fielders[a]._000));
    angB = radToShortAngle(atan2(z - g_Fielders[b]._008, x - g_Fielders[b]._000));
    diff = AngleDiff(angA, angB);
    distA = dolsqrtf2(SQ(g_Fielders[a]._000 - x) + SQ(g_Fielders[a]._008 - z));
    distB = dolsqrtf2(SQ(g_Fielders[b]._000 - x) + SQ(g_Fielders[b]._008 - z));
    if (diff <= 0x100) {
        if (distA < distB) {
            return a;
        }
        return b;
    }
    if (mode < 2) {
        if (g_FieldingLogic._0B0 == a) {
            distA -= 3.0f;
            if (distA < 0.0f) {
                distA = 0.0f;
            }
        } else if (g_FieldingLogic._0B0 == b) {
            distB -= 3.0f;
            if (distB < 0.0f) {
                distB = 0.0f;
            }
        }
        if (lbl_3_bss_170[3] >= 0) {
            s32 turn = __abs(lbl_3_bss_170[0] - lbl_3_bss_170[3]);
            if (turn > 0x800) {
                turn = 0x1000 - turn;
            }
            if (turn <= 0x400) {
                s32 holder = -1;
                f32 range;
                f32 cut;
                f32 limit;

                if (a == g_FieldingLogic._0B0) {
                    holder = a;
                }
                if (b == g_FieldingLogic._0B0) {
                    holder = b;
                }
                if (holder >= 0) {
                    f32 toPoint;
                    f32 toTarget;

                    dx = g_Fielders[holder]._000 - x;
                    dz = g_Fielders[holder]._008 - z;
                    dx2 = dx * dx;
                    dz2 = dz * dz;
                    toPoint = dolsqrtf2(dx2 + dz2);
                    dx = g_Fielders[holder]._0D4 - x;
                    dz = g_Fielders[holder]._0D8 - z;
                    dx2 = dx * dx;
                    dz2 = dz * dz;
                    toTarget = dolsqrtf2(dx2 + dz2);
                    if (toPoint > toTarget) {
                        goto compare;
                    }
                }
                cut = 7.0f;
                range = dolsqrtf2(x * x + z * z);
                if (range < 30.0f) {
                    cut = 4.0f;
                } else if (range < 38.0f) {
                    cut = 5.0f;
                } else if (range < 46.0f) {
                    cut = 6.0f;
                }
                limit = 8.0f;
                if (range < 38.0f) {
                    limit = 4.0f;
                } else if (range < 46.0f) {
                    limit = 0.2f * (range - 30.0f) + 4.0f;
                }
                if (a == g_FieldingLogic._0B0) {
                    if (distA > limit) {
                        distA -= cut;
                    } else {
                        distA = 0.0f;
                    }
                }
                if (b == g_FieldingLogic._0B0 && distA > limit) {
                    distB = distA - cut;
                }
            }
        }
    }
compare:
    if (distB < distA) {
        f32 tf = distA;
        s32 ta = angA;
        s32 ti = a;

        distA = distB;
        a = b;
        angA = angB;
        distB = tf;
        b = ti;
        angB = ta;
    }
    if (mode < 3) {
        if (distA < 2.0f) {
            return a;
        }
        gap = distB - distA;
        if (gap > 15.0f) {
            if (gap > 20.0f && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED && a >= 6) {
                return a;
            }
            if (g_Ball.ballState == BALL_STATE_HIT && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED) {
                if (a == 1 && gap > 20.0f) {
                    return a;
                }
            } else {
                return a;
            }
        }
        if (gap > 10.0f && distA < 7.0f) {
            return a;
        }
        if (distA < 5.0f && distB < 5.0f && diff <= 0x400) {
            if (mode == 0) {
                return -1;
            }
            return a;
        }
        if (diff <= 0x200 && gap > 5.0f && distA < 15.0f) {
            return a;
        }
    }
    offA = __abs(lbl_3_bss_16C - angA);
    offB = __abs(lbl_3_bss_16C - angB);
    if (offA > 0x800) {
        offA = 0x1000 - offA;
    }
    if (offB > 0x800) {
        offB = 0x1000 - offB;
    }
    if (__abs(offA - offB) <= 0x100) {
        return a;
    }
    if (offA > 0x400) {
        if (g_Ball.ballState == BALL_STATE_HIT && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED && b == 1) {
            if (offB <= 0x200) {
                return b;
            }
        } else if (offB <= 0x400) {
            return b;
        }
        if (mode == 0) {
            return -1;
        }
    }
    if (offB > 0x400) {
        if (g_Ball.ballState == BALL_STATE_HIT && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED && b == 1) {
            if (offA <= 0x200) {
                return a;
            }
        } else {
            return a;
        }
    }
    if (offA > offB) {
        return b;
    }
    return a;
}

// .text:0x000365D0 size:0xA8 mapped:0x80675664
s32 PickFielderOfThree(s32 a, s32 b, s32 c, f32 x, f32 z) {
    s32 r = PickFielderOfPair(b, c, 1, x, z);

    if (r == -1) {
        return a;
    }
    if (g_FieldingLogic._0B0 < 0) {
        r = PickFielderOfPair(a, r, 1, x, z);
    } else {
        r = PickFielderOfPair(a, r, 0, x, z);
    }
    return r;
}

// .text:0x000361D8 size:0x3F8 mapped:0x8067526C
s32 PickFielderNearPoint(f32 x, f32 z) {
    s32 players[4];
    s32 i;
    f32 distances[4];
    s32 angles[4];

    players[0] = players[1] = players[2] = players[3] = 0;
    distances[0] = distances[1] = distances[2] = distances[3] = 999.9f;
    for (i = 0; i < 9; i++) {
        f32 dx = g_Fielders[i]._000 - x;
        f32 dz = g_Fielders[i]._008 - z;
        f32 dist = dolsqrtf2(dx * dx + dz * dz);
        s32 angle = Atan2Angle(dx, dz);

        if (distances[0] > dist) {
            distances[2] = distances[1];
            players[2] = players[1];
            distances[1] = distances[0];
            angles[2] = angles[1];
            players[1] = players[0];
            angles[1] = angles[0];
            distances[0] = dist;
            players[0] = i;
            angles[0] = angle;
        } else if (distances[1] > dist) {
            distances[2] = distances[1];
            players[2] = players[1];
            distances[1] = dist;
            angles[2] = angles[1];
            players[1] = i;
            angles[1] = angle;
        } else if (distances[2] > dist) {
            distances[3] = distances[2];
            players[3] = players[2];
            distances[2] = dist;
            angles[3] = angles[2];
            players[2] = i;
            angles[2] = angle;
        } else if (distances[3] > dist) {
            distances[3] = dist;
            players[3] = i;
            angles[3] = angle;
        }
    }
    if (distances[3] - 15.0f < distances[2]) {
        if (AngleDiff(angles[1], angles[2]) < 0x180) {
            if (AngleDiff(angles[0], angles[3]) > 0x200 && AngleDiff(angles[1], angles[3]) > 0x200) {
                players[2] = players[3];
            }
        } else if (AngleDiff(angles[0], angles[2]) < 0x180) {
            if (AngleDiff(angles[0], angles[3]) > 0x200 && AngleDiff(angles[1], angles[3]) > 0x200) {
                players[2] = players[3];
            }
        } else if (AngleDiff(angles[0], angles[1]) < 0x180 && AngleDiff(angles[0], angles[3]) > 0x200 &&
                   AngleDiff(angles[2], angles[3]) > 0x200) {
            players[1] = players[2];
            players[2] = players[3];
        }
    }
    return PickFielderOfThree(players[0], players[1], players[2], x, z);
}

// .text:0x00035E1C size:0x3BC mapped:0x80674EB0
void AssignCutoffFielder(void) {
    s32 candidates[2];
    s32 mode = 0;
    s32 i;
    f32 dist;

    candidates[0] = candidates[1] = -1;
    if (g_Ball.ballZoneAwayFromHome >= 3 && g_FieldingLogic._0C4 == 0) {
        mode = 1;
    } else if (g_Ball.ballZoneAwayFromHome <= 1) {
        mode = 2;
    }
    for (i = 0; i < 6; i++) {
        if (g_FieldingLogic._0F8[i] != 2 && i != g_Ball.throwingFielder) {
            if (candidates[0] == -1) {
                candidates[0] = i;
            } else {
                candidates[1] = i;
                break;
            }
        }
    }
    if (mode != 0 && candidates[0] >= 0 && candidates[1] >= 0) {
        if (!(g_Fielders[candidates[0]]._0B8 < g_Fielders[candidates[1]]._0B8)) {
            candidates[0] = candidates[1];
        }
    } else {
        dist = dolsqrtf2(SQ(g_Ball.throwTarget.x - g_Ball.AtBat_Contact_BallPos.x) +
                         SQ(g_Ball.throwTarget.z - g_Ball.AtBat_Contact_BallPos.z));
        // The original reads both slots even if the second is -1. A native
        // port must skip empty slots before indexing the fielders array.
        for (i = 0; i < 2; i++) {
            if (dist < g_Fielders[candidates[i]]._074) {
                candidates[i] = -1;
            }
        }
        if (candidates[0] < 0) {
            candidates[0] = candidates[1];
            candidates[1] = -1;
        }
        if (candidates[0] < 0) {
            return;
        }
        if (candidates[1] >= 0 && g_Fielders[candidates[0]]._07C > g_Fielders[candidates[1]]._07C) {
            candidates[0] = candidates[1];
        }
    }
    if (candidates[0] >= 0) {
        if (mode == 2) {
            if (g_Fielders[candidates[0]]._07C > 2.0f) {
                return;
            }
        } else if (mode == 0 && g_Fielders[candidates[0]]._07C > 4.0f) {
            return;
        }
        FielderSetState(candidates[0], FIELDER_ACTION_INTERCEPT_THROW);
        g_FieldingLogic._0C2 = candidates[0];
    }
}

// .text:0x00035D28 size:0xF4 mapped:0x80674DBC
void FielderStateBackUpPlay(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_Ball.framesSinceHit <= 0) {
        return;
    }
    if (FielderIsMovementBlocked(fielder) != 0) {
        return;
    }
    FielderMoveToBackUpBall(fielder);
    FielderPickNextAction(fielder);
    if (g_Ball.ballState != BALL_STATE_HIT && g_Ball.ballState != BALL_STATE_LOOSE) {
        FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        if (fielder <= 5) {
            f->_1D5 = 3;
        } else {
            f->_1D5 = 2;
        }
    }
}

// .text:0x00034A40 size:0x12E8 mapped:0x80673AD4
void FielderMoveToBackUpBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 i;
    s32 k;
    f32 dist;
    f32 scale;
    f32 x;
    f32 z;
    s32 frames;

    if (g_Ball.fielderWBallIndex >= 0 && g_Ball.fielderWBallIndex != fielder) {
        if (f->_050 == 0.0f) {
            f->_068 = 0.0f;
            f->_014 = f->_000;
            f->_018 = f->_004;
            f->_01C = f->_008;
            f->_030 = 0.0f;
            f->_034 = 0.0f;
        }
    } else {
        f->_1D6 = 0;
        f->_1EA[1] = 0;
        f->_1A4 = 0;
        if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
            if (g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR || g_Ball.hitClassification1 != 2) {
                goto lead;
            }
            dist = dolsqrtf2(SQ(g_Ball.ballWillHitBallPos.x - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x) +
                             SQ(g_Ball.ballWillHitBallPos.z - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z));
            if (g_Ball.ballVelocity > 0.0f || dist > 20.0f) {
                if (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 3.0f) {
                    if (f->_070 < 15.0f) {
                        SetFielderTarget(fielder, f->_000, f->_008);
                    } else {
                        x = 15.0f * (f->_000 / f->_070);
                        z = 15.0f * (f->_008 / f->_070);
                        SetFielderTarget(fielder, x, z);
                    }
                } else {
                    x = 15.0f * (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x /
                                 g_Ball.physicsSubstruct.hitLandingSpotDistFromHome) +
                        g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
                    z = 15.0f * (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z /
                                 g_Ball.physicsSubstruct.hitLandingSpotDistFromHome) +
                        g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
                    SetFielderTarget(fielder, x, z);
                }
            } else {
                SetFielderTarget(fielder, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                           g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
            }
            if (f->_068 < 10.0f) {
                f->_1D6 = 8;
            }
        } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
            frames = framesToReach(f, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                                   g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
            if (g_Ball.framesUntilBallHitsGround - frames > 10) {
                SetFielderTarget(fielder, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                           g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
            } else {
                for (k = 10; k <= 60; k += 10) {
                    if (k == 60) {
                        i = g_Ball.framesUntilBallHitsGround + k;
                        SetFielderTarget(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                                   g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
                        break;
                    }
                    i = g_Ball.framesUntilBallHitsGround + k;
                    frames = framesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                                           g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
                    if (i - frames > 5) {
                        SetFielderTarget(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                                   g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
                        break;
                    }
                }
            }
            if (fielder <= 5) {
                if (f->_080 < 10.0f) {
                    f->_1D6 = 8;
                }
            } else if (g_FieldingLogic._0B0 <= 5 &&
                       g_Ball.ballDistanceFromHome < g_Fielders[g_FieldingLogic._0B0]._070) {
                if (f->_080 < 5.0f) {
                    f->_1D6 = 8;
                }
            } else if (f->_080 < 10.0f) {
                f->_1D6 = 8;
            }
        } else {
        lead:
            dist = f->_07C;
            scale = 1.0f + ((dist - 15.0f) / 100.0f + (g_Ball.ballVelocity - 0.6f));
            x = scale * (f->_074 * g_Ball.ballVelocityPercent.x) + g_Ball.AtBat_Contact_BallPos.x;
            z = scale * (f->_074 * g_Ball.ballVelocityPercent.z) + g_Ball.AtBat_Contact_BallPos.z;
            if (fielder >= 6 && f->_070 < 50.0f) {
                x = f->_000;
                z = f->_008;
            }
            SetFielderTarget(fielder, x, z);
            if (f->_074 < 20.0f && dist < 5.0f) {
                if (lbl_3_bss_170[0] >= 0) {
                    int angleDiff = __abs(lbl_3_bss_170[0] -
                                          radToShortAngle(atan2(g_Ball.AtBat_Contact_BallPos.z - f->_008,
                                                                g_Ball.AtBat_Contact_BallPos.x - f->_000)));
                    if (angleDiff > 0x80) {
                        f->_1D6 = 8;
                    }
                } else {
                    f->_1D6 = 8;
                }
            }
        }
    }
    if (f->_050 < 0.01f && f->_1D6 == 8) {
        f->_068 = 0.0f;
        f->_050 = 0.0f;
        f->_014 = f->_000;
        f->_01C = f->_008;
        f->_1A0 = 0;
        f->_1D6 = 0;
    }
    FielderMoveStep(fielder);
    if (f->_050 != 0.0f) {
        f->_17E = f->_068 / f->_050;
    }
}

// .text:0x00034450 size:0x5F0 mapped:0x806734E4
void FieldersAssignRolesOnHit(void) {
    s32 i;
    s64 mask = 0;

    for (i = 0; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];

        if (i == 1) {
            f->_182 = 0x400;
        } else if (f->_000 == 0.0f) {
            f->_182 = 0x400;
        } else {
            s32 angle = 2048.0f * (f32)atan2(f->_008, f->_000) / 3.1415927f;

            if (angle < 0) {
                angle += 0x800;
            }
            f->_182 = angle;
        }
        f->_070 = dolsqrtf2(f->_000 * f->_000 + f->_008 * f->_008);
        f->_080 = dolsqrtf2(SQ(g_Ball.landingSpotLocation.x - f->_000) + SQ(g_Ball.landingSpotLocation.z - f->_008));
        if (i == 1) {
            CatcherPlanBallIntercept(1);
        } else {
            FielderPlanBallIntercept(i);
        }
        if (f->_1DD == 1) {
            mask |= 4 << (i * 3);
        } else if (f->_1DD == 2) {
            mask |= 2 << (i * 3);
        } else if (f->_1DD == 3) {
            mask |= 1 << (i * 3);
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BATTING) {
        FielderSetState(0, FIELDER_ACTION_ASSISTED_CHASE_21);
        return;
    }
    if (g_Ball.lineDriveThroughPitcherInd) {
        AssignAllFielderRoles();
    } else if (g_Ball.hitClassification3 == 7 || g_Ball.hitClassification3 == 8) {
        AssignFieldersForFoulBall();
    } else if ((mask & 0x3FFFF) == 0 || (g_Ball.landingSpotZoneAwayFromHome == 4 && g_Ball.maxYOfHit > 8.0f)) {
        if (g_Ball.maxYOfHit < 5.0f) {
            AssignNearestFielderForHit(1);
            PickOutfielderForBall();
            FielderSetState(g_FieldingLogic._0B2, FIELDER_ACTION_ASSISTED_CHASE_22);
            AssignBaseCoverage();
            AssignRelayAndPitcherBackup();
            AssignOutfieldRoles();
        } else {
            AssignFlyBallCatchRoles();
        }
    } else if (mask & 0x2DB6D) {
        AssignNearestFielderForHit(0);
    } else if (mask & 0x12480) {
        AssignNearestFielderForHit(1);
        PickOutfielderForBall();
        FielderSetState(g_FieldingLogic._0B2, FIELDER_ACTION_ASSISTED_CHASE_22);
        AssignBaseCoverage();
        AssignRelayAndPitcherBackup();
        AssignOutfieldRoles();
    } else if (mask & 2) {
        AssignNearestFielderForHit(0);
    }
    g_FieldingLogic._0B8 = g_FieldingLogic._0B2;
    g_FieldingLogic._0BA = g_FieldingLogic._0B4;
}

// .text:0x000341E8 size:0x268 mapped:0x8067327C
void AssignFlyBallCatchRoles(void) {
    s32 primary;
    s32 secondary;
    s32 angle;

    PickCatcherAndBackup(&primary, &secondary);
    g_FieldingLogic._0B0 = primary;
    g_FieldingLogic._0B2 = secondary;
    FielderSetState(g_FieldingLogic._0B0, FIELDER_ACTION_ASSISTED_CHASE_22);
    FielderSetState(g_FieldingLogic._0B2, FIELDER_ACTION_ASSISTED_CHASE_22);
    if (g_FieldingLogic._0B2 >= 0) {
        g_FieldingLogic._139 = 1;
    } else {
        angle = Atan2Angle(g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                           g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
        if (g_FieldingLogic._0B0 == 7) {
            if (angle < 0x400) {
                FielderSetState(8, FIELDER_ACTION_BACK_UP_OUTFIELD);
            } else {
                FielderSetState(6, FIELDER_ACTION_BACK_UP_OUTFIELD);
            }
        } else {
            FielderSetState(7, FIELDER_ACTION_BACK_UP_OUTFIELD);
        }
    }
    AssignBaseCoverage();
    AssignRelayAndPitcherBackup();
    AssignCornerOutfieldBackups();
}

// .text:0x00033DD0 size:0x418 mapped:0x80672E64
void PickCatcherAndBackup(s32* primary, s32* secondary) {
    InMemFielderType* center = &g_Fielders[7];
    s32 side = 6;
    s32 angle;
    int centerDelta;
    InMemFielderType* f;
    s32 centerState;
    s32 sideState;
    BOOL close;
    f32 diff;

    *secondary = -1;
    angle = Atan2Angle(g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                       g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
    if (angle > g_Fielders[6]._182) {
        *primary = 6;
        return;
    }
    if (angle < g_Fielders[8]._182) {
        *primary = 8;
        return;
    }
    if (angle < g_Fielders[7]._182) {
        side = 8;
    }
    f = &g_Fielders[side];
    sideState = 10;
    centerState = 10;
    if (center->_1DB == 0) {
        centerState = 0;
    } else if (center->_1DD == 1) {
        centerState = 1;
    } else if (center->_1DD == 2) {
        centerState = 2;
    } else if (center->_1DD == 3) {
        centerState = 3;
    }
    if (f->_1DB == 0) {
        sideState = 0;
    } else if (f->_1DD == 1) {
        sideState = 1;
    } else if (f->_1DD == 2) {
        sideState = 2;
    } else if (f->_1DD == 3) {
        sideState = 3;
    }
    close = FALSE;
    if (g_Ball.wallAndBallIntersectionDistFromHome > 40.0f) {
        diff = center->_080 - f->_080;
        if (diff < 0.0f) {
            diff = -diff;
        }
        if (diff < 10.0f) {
            close = TRUE;
        }
    }
    if ((centerState == sideState && centerState < 10) || close) {
        if (centerState == 0) {
            if (center->_080 <= f->_080) {
                *primary = 7;
                if (f->_080 - center->_080 < 10.0f) {
                    *secondary = side;
                }
            } else {
                *primary = side;
                if (center->_080 - f->_080 < 10.0f) {
                    *secondary = 7;
                }
            }
            return;
        }
        if (centerState == 1) {
            if (center->_186 <= f->_186) {
                *primary = 7;
                if (f->_186 - center->_186 < 45) {
                    *secondary = side;
                }
            } else {
                *primary = side;
                if (center->_186 - f->_186 < 45) {
                    *secondary = 7;
                }
            }
            return;
        }
    } else if (centerState < sideState) {
        if (centerState == 0) {
            *primary = 7;
            if (sideState == 1 && f->_186 - center->_186 < 30) {
                *secondary = side;
            }
            return;
        }
        if (centerState == 1) {
            *primary = 7;
            return;
        }
        if (sideState == 10) {
            *primary = 7;
            return;
        }
    } else if (sideState < centerState) {
        if (sideState == 0) {
            *primary = side;
            if (centerState == 1 && center->_186 - f->_186 < 30) {
                *secondary = 7;
            }
            return;
        }
        if (sideState == 1) {
            *primary = side;
            return;
        }
        if (centerState == 10) {
            *primary = side;
            return;
        }
    }
    if (g_Ball.landingSpotZoneAwayFromHome >= 3) {
        diff = center->_080 - f->_080;
        if (diff < 0.0f) {
            *primary = 7;
            if (diff > -10.0f) {
                *secondary = side;
            }
        } else {
            *primary = side;
            if (diff < 10.0f) {
                *secondary = 7;
            }
        }
    } else {
        centerDelta = __abs(angle - center->_182);
        if (centerDelta < __abs(angle - f->_182) + 0x40) {
            *primary = 7;
            *secondary = side;
        } else {
            *primary = side;
            *secondary = 7;
        }
    }
}

// .text:0x00033D9C size:0x34 mapped:0x80672E30
void AssignCornerOutfieldBackups(void) {
    SetFielderAssignment(6, 7);
    SetFielderAssignment(8, 6);
}

// .text:0x000334EC size:0x8B0 mapped:0x80672580
void AssignNearestFielderForHit(s32 arg0) {
    s32 best;
    s32 i;
    s32 margin;
    s32 delta;
    s16 prev;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 bestDist;
    f32 dist;

    if (g_Ball.hitClassification2 == 1) {
        FieldersAssignRolesOnWeakHit();
    } else if (g_Ball.maxYOfHit >= 5.0f && arg0 == 0) {
        dx = g_Fielders[0]._000 - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
        dz = g_Fielders[0]._008 - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
        dx2 = dx * dx;
        dz2 = dz * dz;
        dist = dolsqrtf2(dx2 + dz2);
        bestDist = dist;
        bestDist += 3.0f;
        best = 0;
        for (i = 1; i < 6; i++) {
            dx = g_Fielders[i]._000 - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            dz = g_Fielders[i]._008 - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
            dx2 = dx * dx;
            dz2 = dz * dz;
            dist = dolsqrtf2(dx2 + dz2);
            if (i == 3 || i == 5) {
                dist -= 3.0f;
            }
            if (dist < bestDist) {
                bestDist = dist;
                best = i;
            }
        }
        g_FieldingLogic._0B0 = best;
        FielderSetState(best, FIELDER_ACTION_ASSISTED_CHASE_21);
        if ((g_FieldingLogic._0B0 == 3 || g_FieldingLogic._0B0 == 5) && g_Ball.landingSpotAngle >= 0x3B8 &&
            g_Ball.landingSpotAngle <= 0x448) {
            if (g_FieldingLogic._0B0 == 3) {
                g_FieldingLogic._0B2 = 5;
            } else {
                g_FieldingLogic._0B2 = 3;
            }
            g_FieldingLogic._13A = 1;
        }
    } else {
        margin = 0x8C - g_Ball.Hit_HorizontalPower;
        if (margin < 0) {
            margin = 0;
        }
        if (margin > 0x40) {
            margin = 0x40;
        }
        if (g_Ball.Hit_HorizontalAngle >= 0x3A8 - margin && g_Ball.Hit_HorizontalAngle < margin + 0x458 && arg0 == 0) {
            g_FieldingLogic._0B0 = 0;
            delta = g_Fielders[5]._182 - g_Fielders[3]._182;
            delta /= 2;
            if (g_Ball.Hit_HorizontalAngle < g_Fielders[3]._182 + delta) {
                g_FieldingLogic._0B2 = 3;
            } else {
                g_FieldingLogic._0B2 = 5;
            }
            if (g_Ball.landingSpotAngle >= 0x3B8 && g_Ball.landingSpotAngle <= 0x448) {
                g_FieldingLogic._13A = 1;
                if (g_FieldingLogic._0B2 == 3) {
                    FielderSetState(5, FIELDER_ACTION_ASSISTED_CHASE_22);
                } else {
                    FielderSetState(3, FIELDER_ACTION_ASSISTED_CHASE_22);
                }
            }
        } else if (g_Ball.Hit_HorizontalAngle < g_Fielders[2]._182 + (g_Fielders[3]._182 - g_Fielders[2]._182) / 7) {
            g_FieldingLogic._0B0 = 2;
        } else if (g_Ball.Hit_HorizontalAngle < g_Fielders[2]._182 + (g_Fielders[3]._182 - g_Fielders[2]._182) * 2 / 5) {
            g_FieldingLogic._0B0 = 2;
            g_FieldingLogic._0B2 = 3;
            FielderSetState(3, FIELDER_ACTION_ASSISTED_CHASE_22);
        } else if (g_Ball.Hit_HorizontalAngle < g_Fielders[3]._182 + (g_Fielders[5]._182 - g_Fielders[3]._182) / 2) {
            g_FieldingLogic._0B0 = 3;
        } else {
            delta = g_Fielders[4]._182 - g_Fielders[5]._182;
            if (g_Ball.Hit_HorizontalAngle < g_Fielders[5]._182 + delta * 3 / 5) {
                g_FieldingLogic._0B0 = 5;
            } else if (g_Ball.Hit_HorizontalAngle < g_Fielders[4]._182 - delta / 5) {
                g_FieldingLogic._0B0 = 4;
                g_FieldingLogic._0B2 = 5;
                FielderSetState(5, FIELDER_ACTION_ASSISTED_CHASE_22);
            } else {
                g_FieldingLogic._0B0 = 4;
            }
        }
    }
    FielderSetState(g_FieldingLogic._0B0, FIELDER_ACTION_ASSISTED_CHASE_21);
    if (arg0 == 0) {
        prev = g_FieldingLogic._0B2;
        if (prev < 0) {
            PickOutfielderForBall();
            FielderSetState(g_FieldingLogic._0B2, FIELDER_ACTION_ASSISTED_CHASE_22);
        } else {
            PickOutfielderForBall();
            g_FieldingLogic._0B4 = g_FieldingLogic._0B2;
            g_FieldingLogic._0B2 = prev;
            FielderSetState(prev, FIELDER_ACTION_ASSISTED_CHASE_22);
            FielderSetState(g_FieldingLogic._0B4, FIELDER_ACTION_ASSISTED_CHASE_23);
            g_FieldingLogic._139 = 1;
        }
        AssignBaseCoverage();
        AssignRelayAndPitcherBackup();
        AssignOutfieldRoles();
    }
}

// .text:0x00033458 size:0x94 mapped:0x806724EC
void AssignInfielderAndOutfielderForHit(void) {
    AssignNearestFielderForHit(1);
    PickOutfielderForBall();
    FielderSetState(g_FieldingLogic._0B2, FIELDER_ACTION_ASSISTED_CHASE_22);
    AssignBaseCoverage();
    AssignRelayAndPitcherBackup();
    AssignOutfieldRoles();
}

// .text:0x00033088 size:0x3D0 mapped:0x8067211C
void PickOutfielderForBall(void) {
    InMemFielderType* center = &g_Fielders[7];
    s32 angle = Atan2Angle(g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                           g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
    s32 side = 6;
    int centerDelta;
    InMemFielderType* f;
    f32 distCenter;
    f32 distSide;

    if (angle < g_Fielders[7]._182) {
        side = 8;
    }
    f = &g_Fielders[side];
    if (center->_1DD == 1 && f->_1DD == 1) {
        if (center->_1DB == 0 && f->_1DB == 0 && center->_186 == f->_186) {
            distCenter = dolsqrtf2(SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[center->_186].pos.x - center->_000) +
                                   SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[center->_186].pos.z - center->_008));
            distSide = dolsqrtf2(SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[f->_186].pos.x - f->_000) +
                                 SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[f->_186].pos.z - f->_008));
            if (distCenter < distSide) {
                g_FieldingLogic._0B2 = 7;
            } else {
                g_FieldingLogic._0B2 = side;
            }
        } else if (center->_186 <= f->_186) {
            g_FieldingLogic._0B2 = 7;
        } else {
            g_FieldingLogic._0B2 = side;
        }
    } else if (center->_1DD == 1) {
        g_FieldingLogic._0B2 = 7;
    } else if (f->_1DD == 1) {
        g_FieldingLogic._0B2 = side;
    } else {
        centerDelta = __abs(angle - center->_182);
        if (centerDelta < __abs(angle - f->_182) + 0x60) {
            g_FieldingLogic._0B2 = 7;
        } else {
            g_FieldingLogic._0B2 = side;
        }
    }
}

// .text:0x000329A4 size:0x6E4 mapped:0x80671A38
void AssignFieldersForFoulBall(void) {
    s16 angle;

    angle = g_Ball.Hit_HorizontalAngle;
    if (g_Ball.Hit_VerticalAngle >= 0x400 && g_Ball.Hit_VerticalAngle <= 0xC00) {
        angle += 0x800;
        if (angle > 0x1000) {
            angle -= 0x1000;
        }
    }
    if (angle >= 0xE00) {
        g_FieldingLogic._0B0 = 1;
        FielderSetState(2, FIELDER_ACTION_BACK_UP_PLAY);
    } else if (angle >= 0xA00) {
        g_FieldingLogic._0B0 = 1;
    } else if (angle >= 0x800) {
        g_FieldingLogic._0B0 = 1;
        FielderSetState(4, FIELDER_ACTION_BACK_UP_PLAY);
    } else if (angle >= 0x400) {
        if (g_Ball.Hit_VerticalAngle < 0x40) {
            g_FieldingLogic._0B0 = 4;
            FielderSetState(6, FIELDER_ACTION_BACK_UP_PLAY);
        } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 10.0f) {
            g_FieldingLogic._0B0 = 1;
            FielderSetState(4, FIELDER_ACTION_BACK_UP_PLAY);
            FielderSetState(6, FIELDER_ACTION_BACK_UP_PLAY);
        } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 20.0f) {
            g_FieldingLogic._0B0 = 4;
            FielderSetState(5, FIELDER_ACTION_BACK_UP_PLAY);
            FielderSetState(6, FIELDER_ACTION_BACK_UP_PLAY);
        } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 40.0f) {
            g_FieldingLogic._0B0 = 5;
            FielderSetState(4, FIELDER_ACTION_BACK_UP_PLAY);
            FielderSetState(6, FIELDER_ACTION_BACK_UP_PLAY);
        } else {
            g_FieldingLogic._0B0 = 6;
            FielderSetState(5, FIELDER_ACTION_BACK_UP_PLAY);
        }
    } else if (g_Ball.Hit_VerticalAngle < 0x40) {
        g_FieldingLogic._0B0 = 2;
        FielderSetState(8, FIELDER_ACTION_BACK_UP_PLAY);
    } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 10.0f) {
        g_FieldingLogic._0B0 = 1;
        FielderSetState(2, FIELDER_ACTION_BACK_UP_PLAY);
        FielderSetState(8, FIELDER_ACTION_BACK_UP_PLAY);
    } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 20.0f) {
        g_FieldingLogic._0B0 = 2;
        FielderSetState(3, FIELDER_ACTION_BACK_UP_PLAY);
        FielderSetState(8, FIELDER_ACTION_BACK_UP_PLAY);
    } else {
        if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 40.0f) {
            g_FieldingLogic._0B0 = 3;
            FielderSetState(2, FIELDER_ACTION_BACK_UP_PLAY);
            FielderSetState(8, FIELDER_ACTION_BACK_UP_PLAY);
        }
        g_FieldingLogic._0B0 = 8;
        FielderSetState(3, FIELDER_ACTION_BACK_UP_PLAY);
    }
    FielderSetState(g_FieldingLogic._0B0, FIELDER_ACTION_ASSISTED_CHASE_21);
    AssignBaseCoverage();
    AssignRelayAndPitcherBackup();
    AssignOutfieldRoles();
}

// .text:0x00032810 size:0x194 mapped:0x806718A4
void AssignAllFielderRoles(void) {
    FielderSetState(0, FIELDER_ACTION_ASSISTED_CHASE_21);
    g_FieldingLogic._0B0 = 0;
    if (g_Ball.Hit_HorizontalAngle < 0x400) {
        g_FieldingLogic._0B2 = 3;
    } else {
        g_FieldingLogic._0B2 = 5;
    }
    FielderSetState(3, FIELDER_ACTION_ASSISTED_CHASE_22);
    FielderSetState(5, FIELDER_ACTION_ASSISTED_CHASE_22);
    g_FieldingLogic._13A = 1;
    FielderSetState(7, FIELDER_ACTION_ASSISTED_CHASE_23);
    g_FieldingLogic._0B4 = 7;
    g_FieldingLogic._139 = 1;
    AssignBaseCoverage();
    AssignRelayAndPitcherBackup();
    AssignOutfieldRoles();
}

// .text:0x000327F4 size:0x1C mapped:0x80671888
BOOL IsWeakHitNearHome(void) {
    return g_Ball.hitClassification2 == 1;
}

// .text:0x000323A4 size:0x450 mapped:0x80671438
void FieldersAssignRolesOnWeakHit(void) {
    if (g_Fielders[1]._1DA == 0) {
        if (g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[3].runningDirectionCode == 1 &&
            g_Runners[3].fractionalBasesRan >= 3.25f && g_Fielders[1]._186 > 0) {
            if (VEC_LENGTH_XZ(&g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1]._186].pos) < 5.0f) {
                g_FieldingLogic._0B0 = 1;
                g_FieldingLogic._0B2 = 0;
            } else {
                g_FieldingLogic._0B0 = 0;
            }
        } else {
            g_FieldingLogic._0B0 = 1;
            g_FieldingLogic._0B2 = 0;
        }
    } else {
        g_FieldingLogic._0B0 = 0;
    }
    if (g_Ball.Hit_HorizontalAngle < 0x400) {
        if (g_Fielders[3]._186 - 15 < g_Fielders[2]._186) {
            if (g_Fielders[0]._186 - g_Fielders[3]._186 < 120) {
                g_FieldingLogic._0B2 = 3;
            } else {
                goto secondBaseman;
            }
        } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[2]._186].pos.z < g_BaseCoords[1].z) {
            if (g_Fielders[0]._186 - g_Fielders[2]._186 < 80) {
                g_FieldingLogic._0B2 = 2;
            } else {
                goto secondBaseman;
            }
        } else if (g_Fielders[0]._186 - g_Fielders[3]._186 < 120) {
            g_FieldingLogic._0B2 = 3;
        } else {
        secondBaseman:
            g_FieldingLogic._0B2 = 2;
        }
    } else if (g_Fielders[5]._186 - 15 < g_Fielders[4]._186) {
        if (g_Fielders[0]._186 - g_Fielders[5]._186 < 120) {
            g_FieldingLogic._0B2 = 5;
        } else {
            goto shortstop;
        }
    } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[4]._186].pos.z < g_BaseCoords[1].z) {
        if ((g_Runners[2].runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD || g_Fielders[4]._186 <= 0) &&
            g_Fielders[0]._186 - g_Fielders[4]._186 < 80) {
            g_FieldingLogic._0B2 = 4;
        } else {
            goto shortstop;
        }
    } else if (g_Fielders[0]._186 - g_Fielders[5]._186 < 120) {
        g_FieldingLogic._0B2 = 5;
    } else {
    shortstop:
        g_FieldingLogic._0B2 = 4;
    }
    FielderSetState(g_FieldingLogic._0B0, FIELDER_ACTION_ASSISTED_CHASE_21);
    if (g_FieldingLogic._0B2 >= 0) {
        FielderSetState(g_FieldingLogic._0B2, FIELDER_ACTION_ASSISTED_CHASE_22);
    }
}

// .text:0x00032090 size:0x314 mapped:0x80671124
void FieldersAssignRolesNoHit(void) {
    s32 i;
    s32 stat;

    for (i = 0; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];

        if (i == 1) {
            f->_182 = 0x400;
        } else if (f->_000 == 0.0f) {
            f->_182 = 0x400;
        } else {
            s32 angle = 2048.0f * (f32)atan2(f->_008, f->_000) / 3.1415927f;

            if (angle < 0) {
                angle += 0x800;
            }
            f->_182 = angle;
        }
        f->_070 = dolsqrtf2(f->_000 * f->_000 + f->_008 * f->_008);
    }
    FieldersAssignPickoffRoles();
    g_Ball.physicsSubstruct.velocity.x = 0.0f;
    g_Ball.physicsSubstruct.velocity.y = 0.0f;
    g_Ball.physicsSubstruct.velocity.z = 0.0f;
    g_Ball.physicsSubstruct.acceleration.x = 0.0f;
    g_Ball.physicsSubstruct.acceleration.y = 0.0f;
    g_Ball.physicsSubstruct.acceleration.z = 0.0f;
    g_Ball.ballState = BALL_STATE_HELD;
    g_Ball.AtBat_ContactResult = BALL_RESULT_TYPE_FIELDED;
    g_Ball.fielderAboutToGetBall_hasBall = 0;
    g_Ball.fielderBeingThrownTo = -1;
    g_Ball.ballIsLooseInd_unused = 0;
    g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 0;
    if (g_FieldingLogic._107 == 1 || g_FieldingLogic._107 == 2) {
        g_Ball.numberOfThrowsDuringPlay = 1;
    }
    if (g_Pitcher.pickOffLoc == 5) {
        g_Ball.AtBat_Contact_BallPos.x = g_Fielders[1]._000;
        g_Ball.AtBat_Contact_BallPos.y = g_Fielders[1]._004;
        g_Ball.AtBat_Contact_BallPos.z = g_Fielders[1]._008;
        g_Ball.fielderWBallIndex = 1;
        return;
    }
    g_Ball.AtBat_Contact_BallPos.x = g_Fielders[0]._000;
    g_Ball.AtBat_Contact_BallPos.y = g_Fielders[0]._004;
    g_Ball.AtBat_Contact_BallPos.z = g_Fielders[0]._008;
    g_Ball.fielderWBallIndex = 0;
    if (g_Pitcher.pickOffLoc >= 1 && g_Pitcher.pickOffLoc <= 3) {
        g_FieldingLogic._0C4 = g_Pitcher.pickOffLoc;
    }
    stat = checkFieldingStat(g_GameLogic.teamFielding, g_Fielders[0]._178, FIELDING_ABILITY_QUICK_THROW);
    g_Fielders[0]._215 = lbl_3_data_4900[stat][2];
}

// .text:0x00031C50 size:0x440 mapped:0x80670CE4
void FieldersAssignPickoffRoles(void) {
    f32 offset3;
    f32 offset5;
    s32 i;

    if (g_Pitcher.pickOffLoc == 5) {
        g_Fielders[0]._18C = 5;
        g_FieldingLogic._0D8 = 0;
        FielderSetState(0, FIELDER_ACTION_WALK_TO_SPOT);
        g_Fielders[1]._18C = 0;
        FielderSetState(1, FIELDER_ACTION_WITH_BALL);
        g_FieldingLogic._0D0[0] = 1;
    } else {
        FielderSetState(0, FIELDER_ACTION_WITH_BALL);
        g_Fielders[1]._18C = 0;
        FielderSetState(1, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[0] = 1;
    }
    g_Fielders[2]._18C = 1;
    FielderSetState(2, FIELDER_ACTION_COVER_BASE);
    g_FieldingLogic._0D0[1] = 2;
    g_Fielders[4]._18C = 3;
    FielderSetState(4, FIELDER_ACTION_COVER_BASE);
    g_FieldingLogic._0D0[3] = 4;
    offset3 = __abs(g_Fielders[3]._182 - 0x400);
    offset5 = __abs(g_Fielders[5]._182 - 0x400);
    if (offset3 < offset5) {
        g_Fielders[3]._18C = 2;
        FielderSetState(3, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[2] = 3;
        FielderSetState(5, FIELDER_ACTION_IDLE);
    } else {
        g_Fielders[5]._18C = 2;
        FielderSetState(5, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[2] = 5;
        FielderSetState(3, FIELDER_ACTION_IDLE);
    }
    for (i = 0; i < 9; i++) {
        if (g_Fielders[i]._18C >= 0 && g_Fielders[i]._18C <= 3) {
            g_Fielders[i]._1D7 = 1;
        }
    }
    SetFielderAssignment(6, 5);
    SetFielderAssignment(7, 1);
    SetFielderAssignment(8, 4);
}

// .text:0x00031A3C size:0x214 mapped:0x80670AD0
void FieldersSetupLooseBall(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];

        if (i == 1) {
            f->_182 = 0x400;
        } else if (f->_000 == 0.0f) {
            f->_182 = 0x400;
        } else {
            s32 angle = 2048.0f * (f32)atan2(f->_008, f->_000) / 3.1415927f;

            if (angle < 0) {
                angle += 0x800;
            }
            f->_182 = angle;
        }
        f->_070 = dolsqrtf2(f->_000 * f->_000 + f->_008 * f->_008);
    }
    FieldersAssignLooseBallRoles();
    g_Ball.physicsSubstruct.acceleration.x = 0.0f;
    g_Ball.physicsSubstruct.acceleration.y = 0.0f;
    g_Ball.physicsSubstruct.acceleration.z = 0.0f;
    g_Ball.ballState = BALL_STATE_LOOSE;
    g_Ball.AtBat_ContactResult = BALL_RESULT_TYPE_FIELDED;
    g_Ball.fielderAboutToGetBall_hasBall = -1;
    g_Ball.fielderBeingThrownTo = -1;
    g_Ball.ballIsLooseInd_unused = 0;
    g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 0;
}

// .text:0x00031678 size:0x3C4 mapped:0x8067070C
void FieldersAssignLooseBallRoles(void) {
    f32 offset3;
    f32 offset5;
    s32 i;

    g_Fielders[0]._18C = 0;
    FielderSetState(0, FIELDER_ACTION_COVER_BASE);
    g_FieldingLogic._0D0[0] = 0;
    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam]) {
        FielderSetState(1, FIELDER_ACTION_AWAIT_REACTION_18);
    } else {
        FielderSetState(1, FIELDER_ACTION_PLAYER_CHASE);
    }
    g_Fielders[2]._18C = 1;
    FielderSetState(2, FIELDER_ACTION_COVER_BASE);
    g_FieldingLogic._0D0[1] = 2;
    g_Fielders[4]._18C = 3;
    FielderSetState(4, FIELDER_ACTION_COVER_BASE);
    g_FieldingLogic._0D0[3] = 4;
    offset3 = __abs(g_Fielders[3]._182 - 0x400);
    offset5 = __abs(g_Fielders[5]._182 - 0x400);
    if (offset3 < offset5) {
        g_Fielders[3]._18C = 2;
        FielderSetState(3, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[2] = 3;
        FielderSetState(5, FIELDER_ACTION_IDLE);
    } else {
        g_Fielders[5]._18C = 2;
        FielderSetState(5, FIELDER_ACTION_COVER_BASE);
        g_FieldingLogic._0D0[2] = 5;
        FielderSetState(3, FIELDER_ACTION_IDLE);
    }
    for (i = 0; i < 9; i++) {
        if (g_Fielders[i]._18C >= 0 && g_Fielders[i]._18C <= 3) {
            g_Fielders[i]._1D7 = 1;
        }
    }
    SetFielderAssignment(6, 5);
    SetFielderAssignment(7, 1);
    SetFielderAssignment(8, 4);
}

// .text:0x00031594 size:0xE4 mapped:0x80670628
void FieldingUpdateInput(void) {
    InputStruct* input = &g_Controls[g_GameLogic.teams[g_GameLogic.teamFielding]];
    s32 i;

    for (i = 19; i > 0; i--) {
        lbl_3_bss_170[i] = lbl_3_bss_170[i - 1];
    }
    if (ACTIVE_TUTORIAL()) {
        input = &g_Practice.inputs[g_GameLogic.teamFielding];
    }
    g_FieldingLogic._148 = input->buttonInput;
    g_FieldingLogic._14A = input->newButtonInput;
    g_FieldingLogic._14C = input->repeatButtonInput;
    for (i = 0; i < 9; i++) {
        FielderUpdatePlayerControlled(i);
    }
    FieldersMoveToPrePitchSpots();
    FieldersUpdateHeadings();
}

// .text:0x000313B0 size:0x1E4 mapped:0x80670444
void FieldersUpdateHeadings(void) {
    InMemFielderType* f;
    s32 i;
    s32 k;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        if (g_d_GameSettings.minigamesEnabled) {
            for (k = 0; k < 4; k++) {
                if (g_Minigame.minigameFielderIndex[k] == i) {
                    break;
                }
            }
            if (k >= 4) {
                continue;
            }
        }
        if (f->_050 > 0.0f) {
            if (g_GamePauseState._1D5 == 0) {
                f->_048 = atan2(f->_034, f->_030);
            }
        } else if (g_Pitcher.pitchTotalTimeCounter <= 0 && g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && i == 2 &&
                   !g_d_GameSettings.minigamesEnabled) {
            f->_048 = -3.1415927f;
        } else {
            f->_048 = atan2(-f->_008, -f->_000);
        }
        if (f->_030 != 0.0f || f->_034 != 0.0f) {
            f->_064 = atan2(f->_034, f->_030);
            f->_19A = radToShortAngle(f->_064);
        } else {
            f->_064 = 0.0f;
            f->_19A = -1;
        }
        if (g_d_GameSettings.minigamesEnabled) {
            g_Minigame.minigameRelatedIndex = i;
            FieldersUpdateGround();
        }
    }
    if (g_d_GameSettings.minigamesEnabled) {
        FieldersPushApart();
    } else {
        FieldersUpdateGround();
    }
}

// .text:0x00030D74 size:0x63C mapped:0x8066FE08
void FieldersMoveToPrePitchSpots(void) {
    s32 i;

    if (g_GamePauseState._1D5 == 0) {
        FieldersTargetDefaultPositions();
        for (i = 2; i < 9; i++) {
            InMemFielderType* f = &g_Fielders[i];
            BOOL moving = FALSE;

            if (f->_068 > 0.2f) {
                moving = TRUE;
            } else if (f->_050 >= 0.1f && f->_068 > 0.05f) {
                moving = TRUE;
            }
            if (moving) {
                if (g_Pitcher.pitchTotalTimeCounter <= 0) {
                    f->_050 = 0.1f;
                } else if (g_Batter.buntStatus >= 1 && g_Batter.buntStatus <= 3 && (i == 2 || i == 4)) {
                    f->_050 += f->_05C;
                    if (f->_050 > f->_058) {
                        f->_050 = f->_058;
                    }
                } else if (((i == 3 && g_Batter.batterHand == 0) || (i == 5 && g_Batter.batterHand != 0)) &&
                           g_Runners[1].runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE && g_Runners[1].furthestBaseForcedToGoToOnWalk != 0) {
                    f->_050 += f->_05C;
                    if (f->_050 > f->_058) {
                        f->_050 = f->_058;
                    }
                } else if (g_Pitcher.pitchTotalTimeCounter < 60) {
                    f->_17E = 60 - g_Pitcher.pitchTotalTimeCounter;
                    f->_050 = f->_068 / f->_17E;
                } else {
                    f->_17E = 0;
                    f->_050 = 0.0f;
                }
                f->_068 -= f->_050;
                if (f->_050 <= 0.0f) {
                    f->_050 = 0.0f;
                    f->_17E = -1;
                } else if (f->_068 < 0.0f) {
                    f->_030 = f->_014 - f->_000;
                    f->_034 = f->_01C - f->_008;
                    f->_000 = f->_014;
                    f->_008 = f->_01C;
                    f->_068 = 0.0f;
                    f->_17E = 0;
                } else {
                    f->_030 = f->_050 * (f32)cos(f->_064);
                    f->_034 = f->_050 * (f32)sin(f->_064);
                    f->_000 += f->_030;
                    f->_008 += f->_034;
                    f->_17E = f->_068 / f->_050;
                }
                f->_1E3 = 0;
            } else {
                f->_030 = f->_014 - f->_000;
                f->_034 = f->_01C - f->_008;
                f->_000 = f->_014;
                f->_008 = f->_01C;
                f->_068 = 0.0f;
                f->_050 = 0.0f;
                f->_1E3 = 1;
                f->_17E = -1;
            }
        }
        g_Fielders[0]._000 = g_Pitcher.pitcher.x;
        g_Fielders[0]._008 = g_Pitcher.pitcher.z;
    }
}

// .text:0x00030A58 size:0x31C mapped:0x8066FAEC
void FieldersTargetDefaultPositions(void) {
    f32 x;
    f32 z;
    s32 i;

    for (i = 2; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];
        f32 dx;
        f32 dz;
        f32 dx2;
        f32 dz2;

        FielderGetDefaultPosition(i, &x, &z);
        dx = f->_000 - x;
        dz = f->_008 - z;
        dx2 = dx * dx;
        dz2 = dz * dz;
        if (dolsqrtf2(dx2 + dz2) < 0.1f) {
            x = f->_000;
            z = f->_008;
        }
        SetFielderTargetIfMoved(i, x, z);
    }
}

// .text:0x000308B8 size:0x1A0 mapped:0x8066F94C
void SetFielderTargetIfMoved(s32 fielder, f32 x, f32 z) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dx;
    f32 dz;

    f->_014 = x;
    f->_01C = z;
    dx = x - f->_000;
    dz = z - f->_008;
    if (dx == 0.0f && dz == 0.0f) {
        f->_050 = 0.0f;
        f->_068 = 0.0f;
        return;
    }
    f->_064 = atan2(dz, dx);
    f->_068 = dolsqrtf2(dx * dx + dz * dz);
    f->_1D9 = 1;
}

// .text:0x0003061C size:0x29C mapped:0x8066F6B0
void FieldersRunOntoField(void) {
    InMemFielderType* f;
    s32 i;
    f32 dx;
    f32 dz;
    f32 dist;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        if (f->_1F1 == 0) {
            f->_1F1 = 1;
            f->_000 = lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam ^ 1].x;
            f->_004 = 0.0f;
            f->_008 = lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam ^ 1].z;
            f->_014 = lbl_3_data_450C[i].x;
            f->_01C = lbl_3_data_450C[i].z;
            f->_1A6 = RandomInt_Game(30);
        }
        dx = f->_014 - f->_000;
        dz = f->_01C - f->_008;
        dist = dolsqrtf2(dx * dx + dz * dz);
        if (dist < 0.3f || f->_1A6 > g_GameLogic.FrameCountOfCurrentPitch) {
            f->_030 = 0.0f;
            f->_034 = 0.0f;
            f->_050 = 0.0f;
        } else {
            f->_030 = 0.25f * (dx / dist) - 0.01f;
            f->_000 += f->_030;
            f->_034 = 0.25f * (dz / dist) - 0.01f;
            f->_008 += f->_034;
            f->_050 = 0.25f;
        }
    }
    FieldersUpdateHeadings();
    g_FieldingLogic._118 = 0;
    g_Ball.framesSinceHit = 100;
}

// .text:0x00030564 size:0xB8 mapped:0x8066F5F8
BOOL FielderUpdateWallJumpLanding(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_25E == 3) {
        f->_150 *= lbl_3_data_4930[14];
        f->_158 *= lbl_3_data_4930[14];
        f->_000 += f->_150;
        f->_008 += f->_158;
        f->_014 = f->_000;
        f->_01C = f->_008;
        f->_1F0 = 1;
    } else if (f->_25E == 4) {
        f->_050 = 0.0f;
        f->_25F--;
        if (f->_25F == 0) {
            f->_25E = 0;
        }
    }
    return TRUE;
}

// .text:0x00030214 size:0x350 mapped:0x8066F2A8
BOOL FielderTryStartWallClimb(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    VecSrcDst line;
    CollisionStruct hit;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 len;

    if ((f->_038 == 0.0f && f->_03C == 0.0f) || f->_19A < 0) {
        return FALSE;
    }
    line.dst.y = -0.5f;
    line.src.y = -0.5f;
    line.src.x = f->_000;
    line.src.z = f->_008;
    line.dst.x = f->_000 + f->_038 * lbl_3_data_4930[15];
    line.dst.z = f->_008 + f->_03C * lbl_3_data_4930[15];
    if ((checkCollision(&line, &hit, 0, FALSE) & 0x7F) != 2) {
        return FALSE;
    }
    f->_205 = 1;
    dz = line.dst.z - f->_008;
    dx = line.dst.x - f->_000;
    dist = dolsqrtf2(dx * dx + dz * dz);
    f->_1B2 = (s32)(dist / lbl_3_data_4930[16]) + 1;
    f->_128 = hit.position.x + hit.normal.x * lbl_3_data_4930[27];
    f->_130 = hit.position.z + hit.normal.z * lbl_3_data_4930[27];
    f->_154 = lbl_3_data_4930[17];
    f->_148 = 0.0f;
    len = dolsqrtf2(hit.normal.x * hit.normal.x + hit.normal.z * hit.normal.z);
    f->_140 = hit.normal.x / len;
    f->_144 = hit.normal.z / len;
    f->_050 = 0.0f;
    return TRUE;
}

// .text:0x000300B8 size:0x15C mapped:0x8066F14C
void FielderUpdateWallState(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    f->_206 = 0;
    if (f->_205 == 1) {
        f32 dx = (f->_128 - f->_000) / f->_1B2;
        f32 dz = (f->_130 - f->_008) / f->_1B2;

        f->_000 += dx;
        f->_008 += dz;
        f->_154 -= lbl_3_data_4930[18];
        f->_148 += f->_154;
        if (f->_148 < 0.0f) {
            f->_148 = 0.0f;
        }
        f->_1B2--;
        if (f->_1B2 <= 0) {
            f->_205 = 2;
        }
    } else if (f->_205 == 2) {
        FielderUpdateWallClimb(fielder);
        f->_1B2 = 0;
    } else if (f->_205 >= 3) {
        FielderUpdateWallDrop(fielder);
        return;
    }
    f->_030 = f->_000 - f->_0D4;
    f->_034 = f->_008 - f->_0D8;
}

// .text:0x0002FF2C size:0x18C mapped:0x8066EFC0
void FielderUpdateWallDrop(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_1B2 < 0x7FFE) {
        f->_1B2++;
    } else {
        f->_1B2 = 0x7FFF;
    }
    if (f->_205 == 5 && f->_1B2 < lbl_3_data_49DC[6]) {
        return;
    }
    if (f->_205 == 3 || f->_205 == 5) {
        if (f->_205 == 3) {
            f->_150 = f->_140 * lbl_3_data_4930[19];
            f->_158 = f->_144 * lbl_3_data_4930[19];
            f->_154 = lbl_3_data_4930[21];
        } else {
            f->_150 = f->_140 * lbl_3_data_4930[20];
            f->_158 = f->_144 * lbl_3_data_4930[20];
            f->_154 = lbl_3_data_4930[22];
        }
        f->_205++;
    } else {
        f->_150 *= lbl_3_data_4930[23];
        f->_158 *= lbl_3_data_4930[23];
        f->_154 += lbl_3_data_4930[24];
    }
    f->_000 += f->_150;
    f->_008 += f->_158;
    f->_148 += f->_154;
    if (f->_148 <= 0.0f) {
        f->_148 = 0.0f;
        f->_205 = 0;
        f->_1FC = 1;
    }
    f->_030 = f->_000 - f->_0D4;
    f->_034 = f->_008 - f->_0D8;
}

// .text:0x0002FB9C size:0x390 mapped:0x8066EC30
void FielderUpdateWallClimb(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    VecSrcDst ray;
    CollisionStruct hit;
    f32 cx;
    f32 cz;
    BOOL moved = FALSE;
    f32 y = f->_148;
    f32 ang;
    f32 outer;
    f32 inner;
    s32 side;
    u8 dir;

    if (g_Ball.ballState == BALL_STATE_HELD || g_Ball.ballState == BALL_STATE_THROWN) {
        f->_205 = 3;
        return;
    }
    if (g_FieldingLogic._14A & 0x100) {
        f->_205 = 3;
        return;
    }
    if (g_FieldingLogic._148 & 8) {
        dir = 1;
        y += lbl_3_data_4930[25];
    } else if (g_FieldingLogic._148 & 4) {
        dir = 2;
        y -= lbl_3_data_4930[25];
    } else {
        goto turn;
    }
    if (y <= 0.0f) {
        f->_205 = 3;
        return;
    }
    ray.src.y = ray.dst.y = -(y + f->_0F4);
    ray.src.x = 5.0f * f->_140 + f->_000;
    ray.src.z = 5.0f * f->_144 + f->_008;
    ray.dst.x = f->_000 - 5.0f * f->_140;
    ray.dst.z = f->_008 - 5.0f * f->_144;
    if ((checkCollision(&ray, &hit, 0, 0) & 0x7F) == 2) {
        f->_148 = y;
        moved = TRUE;
        f->_206 = dir;
    } else {
        return;
    }
turn:
    if (g_FieldingLogic._148 & 2) {
        side = 3;
        ang = f->_06C - lbl_3_data_4930[26];
    } else if (g_FieldingLogic._148 & 1) {
        side = 4;
        ang = f->_06C + lbl_3_data_4930[26];
    } else {
        goto done;
    }
    getComponentsFromRad(ang, &cx, &cz);
    inner = f->_070 - 5.0f;
    outer = 5.0f + f->_070;
    ray.src.x = cx * inner;
    ray.src.z = cz * inner;
    ray.dst.x = cx * outer;
    ray.dst.z = cz * outer;
    ray.src.y = ray.dst.y = -(f->_148 + f->_0F8);
    if ((checkCollision(&ray, &hit, 0, 0) & 0x7F) == 2) {
        f->_000 = hit.position.x;
        f->_008 = hit.position.z;
        if (side != 0) {
            f->_206 = side;
        }
        moved = TRUE;
    } else {
        moved = FALSE;
    }
done:
    if (moved) {
        f32 len = dolsqrtf2(hit.normal.x * hit.normal.x + hit.normal.z * hit.normal.z);
        f->_140 = hit.normal.x / len;
        f->_144 = hit.normal.z / len;
    }
}

// .text:0x0002F924 size:0x278 mapped:0x8066E9B8
void FielderUpdateWallSplat(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dx;
    f32 dz;
    f32 dy;
    f32 step;

    if (f->_207 == 1) {
        dx = f->_128 - f->_000;
        dz = f->_130 - f->_008;
        dy = f->_12C - f->_148;
        if (f->_1B4 > 1) {
            step = 1.0f / f->_1B4;
        } else {
            step = 1.0f;
        }
        dx *= step;
        dz *= step;
        dy *= step;
        f->_030 = dx;
        f->_034 = dz;
        f->_000 += f->_030;
        f->_008 += f->_034;
        f->_148 += dy;
        f->_1B4--;
        if (f->_1B4 == 0) {
            f->_207 = 2;
            f->_1B4 = lbl_3_data_49DC[8];
            if (g_d_GameSettings.minigamesEnabled) {
                if (g_Minigame.minigameControlStruct.cpuControlled[f->_20D] == 0) {
                    RumblePlayer(g_Minigame.minigameControlStruct.characterIndex[f->_20D], 2);
                }
            } else if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0) {
                RumblePlayer(g_GameLogic.teamFielding, 2);
            }
            PlayCharVoice(f->_17A, 11);
        }
    } else if (f->_207 == 2) {
        f->_1B4--;
        if (f->_1B4 == 0) {
            f->_207 = 3;
            f->_1B4 = lbl_3_data_49DC[9];
        }
    } else if (f->_207 == 3) {
        f->_148 -= f->_148 / f->_1B4;
        f->_1B4--;
        if (f->_1B4 == 0) {
            f->_148 = 0.0f;
            f->_207 = 4;
            f->_1B4 = lbl_3_data_49DC[10];
        }
    } else if (f->_207 == 4) {
        f->_1B4--;
        if (f->_1B4 == 0) {
            f->_207 = 0;
        }
    }
}

// .text:0x0002F7D4 size:0x150 mapped:0x8066E868
void FielderInitDive(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 type = f->_1CC;
    s32 ch = fielder;
    s32 frames;
    f32 v;
    s32 extra;

    f->_203 = 1;
    f->_15C = 0.0f;
    if (g_d_GameSettings.minigamesEnabled) {
        if (fielder == 0) {
            ch = g_Minigame.minigameControlStruct.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            ch = g_Minigame.minigameControlStruct._28[fielder - 2];
        }
    }
    f->_164 = lbl_3_data_4884[type]._0;
    v = scaleValue(f->_038, 0.1f);
    f->_160 = v * lbl_3_data_4884[type]._8;
    v = scaleValue(f->_03C, 0.1f);
    f->_168 = v * lbl_3_data_4884[type]._8;
    extra = lbl_3_data_4884[type]._C;
    frames = f->_164 / lbl_3_data_4884[type]._4;
    f->_1B0 = frames + 1;
    f->_1AE = (frames + 1) + (frames + 1) + extra;
    f->_204 = 0;
    if (type != 0) {
        SpawnObjEffectTask(gModelSystem._2C50[ch], FIELDING_ABILITY_SUPER_JUMP);
    }
}

// .text:0x0002F574 size:0x260 mapped:0x8066E608
void FielderUpdateDive(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    struct _VecXYZ pos;
    s32 type = f->_1CC;

    f->_204++;
    f->_164 -= lbl_3_data_4884[type]._4;
    if (f->_1AE >= f->_1B0 && f->_164 < 0.0f) {
        f->_164 = 0.0f;
    }
    f->_15C += f->_164;
    f->_1AE--;
    if (f->_160 != 0.0f || f->_168 != 0.0f) {
        f->_030 = f->_160;
        f->_034 = f->_168;
        f->_050 = dolsqrtf2(f->_030 * f->_030 + f->_034 * f->_034);
        if (FielderCheckWallCollision(fielder, &pos)) {
            f->_160 = 0.0f;
            f->_168 = 0.0f;
            f->_030 = 0.0f;
            f->_034 = 0.0f;
            f->_050 = 0.0f;
        } else {
            f->_000 += f->_030;
            f->_008 += f->_034;
        }
    }
    f->_014 = f->_000;
    f->_01C = f->_008;
    f->_1F0 = 1;
    if (f->_1AE <= 0) {
        f->_203 = 0;
        f->_15C = 0.0f;
        f->_1A0 = 0;
    }
}

// .text:0x0002F484 size:0xF0 mapped:0x8066E518
void FieldersUpdateMinigameSlots(void) {
    s32 i;

    FieldersBeginFrame();
    for (i = 0; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        g_FieldingLogic._070 = &g_FieldingLogic._000[i];
        g_FieldingLogic._08C = (FieldingLogic08C*)&g_FieldingLogic._074[i];
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_Minigame._19BC != 0 && i == g_Minigame._19C6 &&
            ToyFieldMoveCatchingFielderHome(i)) {
            continue;
        }
        if (g_Minigame.minigameControlStruct.cpuControlled[i] == 0) {
            FielderUpdateMinigameHuman(i);
        } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
            FielderUpdateMinigameHuman(i);
        } else {
            FielderUpdateMinigameAi(i);
        }
    }
}

// .text:0x0002EEC4 size:0x5C0 mapped:0x8066DF58
void FielderUpdateMinigameHuman(s32 player) {
    InMemFielderType* f;
    InputStruct* input;
    s32 fielder = g_Minigame.minigameFielderIndex[player];
    s16* history;
    s32 j;

    f = &g_Fielders[fielder];
    g_Minigame._1922 = player;
    g_Minigame.minigameRelatedIndex = fielder;
    input = &g_Controls[g_Minigame.minigameControlStruct.characterIndex[g_Minigame._1922]];
    if (MinigameFielderUsesAiPad(g_Minigame.minigameControlStruct.characterIndex[g_Minigame._1922])) {
        input = &g_Minigame._1D7C[g_Minigame.minigameControlStruct.characterIndex[g_Minigame._1922]];
    }
    history = lbl_3_bss_CC[g_Minigame.minigameControlStruct.characterIndex[g_Minigame._1922]];
    for (j = 19; j > 0; j--) {
        lbl_3_bss_170[j] = history[j - 1];
    }
    lbl_3_bss_170[0] = input->controlStickAngle;
    if (lbl_3_bss_170[0] == -1) {
        for (j = 1; j < 20; j++) {
            lbl_3_bss_170[j] = -1;
        }
    }
    if (lbl_3_bss_170[1] >= 0 && lbl_3_bss_170[2] != 0) {
        lbl_3_bss_16C = lbl_3_bss_170[0];
    } else {
        lbl_3_bss_16C = -1;
    }
    for (j = 0; j < 20; j++) {
        history[j] = lbl_3_bss_170[j];
    }
    g_FieldingLogic._148 = input->buttonInput;
    g_FieldingLogic._14A = input->newButtonInput;
    g_FieldingLogic._14C = input->repeatButtonInput;
    if (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_PIRANHA_PANIC && (g_FieldingLogic._14A & 0x100)) {
        g_FieldingLogic._08C->_2 = 2;
        g_FieldingLogic._08C->_0 = lbl_3_bss_170[0];
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC ||
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
        if (f->_1D3 == FIELDER_ACTION_IDLE || f->_1D3 == FIELDER_ACTION_PICK_SUPPORT_ROLE) {
            FielderSetState(fielder, FIELDER_ACTION_PLAYER_CHASE);
        }
    } else {
        if (g_Ball.framesSinceHit <= 0) {
            return;
        }
        if (g_Ball.framesSinceHit == 1) {
            FielderSetState(fielder, FIELDER_ACTION_PLAYER_CHASE);
            goto update;
        }
    }
    FieldingUpdateTapDashBoost();
    FielderUpdatePlayerControlled(fielder);
    lbl_3_data_3C40[f->_1D3]._4(fielder);
    FielderUpdateAfterAction(fielder);
update:
    FieldersFinalizeMovement();
}

// .text:0x0002EA88 size:0x43C mapped:0x8066DB1C
void FielderUpdateMinigameAi(s32 player) {
    s32 fielder = g_Minigame.minigameFielderIndex[player];
    InMemFielderType* f = &g_Fielders[fielder];
    s32 i;

    for (i = 19; i > 0; i--) {
        lbl_3_bss_170[i] = -1;
    }
    g_FieldingLogic._148 = 0;
    g_FieldingLogic._14A = 0;
    g_FieldingLogic._14C = 0;
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC) {
        if (f->_1D3 == FIELDER_ACTION_IDLE || f->_1D3 == FIELDER_ACTION_PICK_SUPPORT_ROLE) {
            FielderSetState(fielder, FIELDER_ACTION_PLAYER_CHASE);
        }
    } else {
        if (g_Ball.framesSinceHit <= 0) {
            return;
        }
        g_Minigame.minigameRelatedIndex = fielder;
        g_Minigame._1922 = player;
        if (g_Ball.framesSinceHit == 1) {
            FielderPlanBallIntercept(fielder);
            FielderChaseBallPath(fielder);
            FielderSetState(fielder, FIELDER_ACTION_AI_WAIT_TO_CHASE);
            goto update;
        }
    }
    MinigameAiBuildPadInput();
    FielderUpdatePlayerControlled(fielder);
    lbl_3_data_3C40[g_Fielders[fielder]._1D3]._4(fielder);
    FielderUpdateAfterAction(fielder);
    if (g_Minigame.framesSincePanelHit) {
        FielderSetState(fielder, FIELDER_ACTION_AI_PANEL_HIT);
    }
update:
    FieldersFinalizeMovement();
}

// .text:0x0002EA24 size:0x64 mapped:0x8066DAB8
void FieldersUpdateControlled(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] >= 0) {
            FielderUpdatePlayerControlled(g_Minigame.minigameFielderIndex[i]);
        }
    }
    MinigameFieldersMoveFromInput();
    FieldersUpdateHeadings();
}

// .text:0x0002E87C size:0x1A8 mapped:0x8066D910
void ToyFieldResetFielders(void) {
    f32 x;
    f32 z;
    s32 i;

    FielderGetDefaultPosition(0, &x, &z);
    g_Fielders[0]._000 = x;
    g_Fielders[0]._008 = z;
    g_Fielders[0]._014 = 0.0f;
    g_Fielders[0]._018 = 0.0f;
    g_Fielders[0]._01C = 0.0f;
    g_Fielders[0]._030 = 0.0f;
    g_Fielders[0]._034 = 0.0f;
    g_Fielders[0]._038 = 0.0f;
    if (g_Minigame.miniGameNumberOfParticipants >= 4) {
        g_Fielders[3]._000 = lbl_3_data_18984[2];
        g_Fielders[3]._008 = lbl_3_data_18984[3];
    } else if (g_Minigame.miniGameNumberOfParticipants >= 3) {
        g_Fielders[3]._000 = lbl_3_data_18984[0];
        g_Fielders[3]._008 = lbl_3_data_18984[1];
    }
    if (g_Minigame.miniGameNumberOfParticipants >= 4) {
        g_Fielders[4]._000 = lbl_3_data_18984[4];
        g_Fielders[4]._008 = lbl_3_data_18984[5];
    }
    for (i = 0; i < 9; i++) {
        InMemFielderType* f = &g_Fielders[i];
        f->_014 = 0.0f;
        f->_018 = 0.0f;
        f->_01C = 0.0f;
        f->_030 = 0.0f;
        f->_034 = 0.0f;
        f->_0D4 = f->_000;
        f->_0D8 = f->_008;
        f->_050 = 0.0f;
        f->_1D9 = 0;
        f->_1F5 = -1;
        x = -f->_000;
        z = -f->_008;
        f->_048 = atan2(z, x);
    }
    g_AiLogic._B4 = 0;
    g_AiLogic._B8 = 0;
    g_AiLogic._B5 = 0;
    g_AiLogic._B9 = 0;
    g_AiLogic._B6 = 0;
    g_AiLogic._BA = 0;
    g_AiLogic._B7 = 0;
    g_AiLogic._BB = 0;
}

// .text:0x0002E41C size:0x460 mapped:0x8066D4B0
void MinigameFieldersMoveFromInput(void) {
    s32 i;
    s32 j;

    if (g_GamePauseState._1D5 != 0) {
        return;
    }
    if (g_Minigame.GameMode_MiniGame == 2) {
        if (g_Minigame.wallBallRotatePitchersInd == 0) {
            g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame.minigamePlayerSelectedOrder]]._000 = g_Pitcher.pitcher.x;
            g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame.minigamePlayerSelectedOrder]]._008 = g_Pitcher.pitcher.z;
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] > 0) {
            s16* history;
            InputStruct* input;

            g_Minigame.minigameRelatedIndex = g_Minigame.minigameFielderIndex[i];
            g_Minigame._1922 = i;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_Minigame.minigameControlStruct.cpuControlled[i] != 0) {
                MinigameCpuFielderMove();
            }
            input = &g_Controls[g_Minigame.minigameControlStruct.characterIndex[i]];
            history = lbl_3_bss_CC[g_Minigame.minigameControlStruct.characterIndex[i]];
            for (j = 19; j > 0; j--) {
                lbl_3_bss_170[j] = history[j - 1];
            }
            lbl_3_bss_170[0] = input->controlStickAngle;
            if (lbl_3_bss_170[0] == -1) {
                for (j = 1; j < 20; j++) {
                    lbl_3_bss_170[j] = -1;
                }
            }
            if (lbl_3_bss_170[1] >= 0 && lbl_3_bss_170[2] != 0) {
                lbl_3_bss_16C = lbl_3_bss_170[0];
            } else {
                lbl_3_bss_16C = -1;
            }
            for (j = 0; j < 20; j++) {
                history[j] = lbl_3_bss_170[j];
            }
            g_FieldingLogic._148 = input->buttonInput;
            g_FieldingLogic._14A = input->newButtonInput;
            g_FieldingLogic._14C = input->repeatButtonInput;
            g_FieldingLogic._070 = &g_FieldingLogic._000[i];
            g_FieldingLogic._08C = (FieldingLogic08C*)&g_FieldingLogic._074[i];
            g_FieldingLogic._08C->_2 = 0;
            FielderApplyStickInput(g_Minigame.minigameFielderIndex[i]);
            MoveControlledFielder(g_Minigame.minigameFielderIndex[i]);
        }
    }
    if (g_d_GameSettings.minigamesEnabled) {
        if (g_Minigame.minigamePlayerSelectedOrder >= 0) {
            g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame.minigamePlayerSelectedOrder]]._000 = g_Pitcher.pitcher.x;
            g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame.minigamePlayerSelectedOrder]]._008 = g_Pitcher.pitcher.z;
        }
    } else {
        g_Fielders[0]._000 = g_Pitcher.pitcher.x;
        g_Fielders[0]._008 = g_Pitcher.pitcher.z;
    }
}

// .text:0x0002DDB4 size:0x668 mapped:0x8066CE48
// The masked index ((p << 1) & 0x1FE in the target) needs the & 0xFF.
void MinigameCpuFielderMove(void) {
    s32 player = g_Minigame._1922 & 0xFF;
    InMemFielderType* f = &g_Fielders[g_Minigame.minigameRelatedIndex];
    InputStruct* input = &g_Controls[player];
    VecXZ v;
    f32 dist;

    if (g_AiLogic.mgTimer[player] < 0x7FFE) {
        g_AiLogic.mgTimer[player]++;
    } else {
        g_AiLogic.mgTimer[player] = 0x7FFF;
    }
    if (g_AiLogic.mgMode[player] == 0) {
        if (g_AiLogic.mgStep[player] == 0) {
            f32 offset;

            offset = lbl_3_data_1C44[g_Batter.characterClass];
            dist = dolsqrtf2(SQ(f->_000) + SQ(f->_008));
            v.x = f->_000 / dist;
            v.z = f->_008 / dist;
            g_AiLogic.mgTarget[player].x = v.x * offset + f->_000;
            g_AiLogic.mgTarget[player].z = v.z * offset + f->_008;
            g_AiLogic.mgTimer[player] = 0;
            g_AiLogic.mgStep[player] = 1;
        } else if (g_AiLogic.mgStep[player] == 2) {
            if (f->_1C8 == 2 || f->_1C8 == 3) {
                g_AiLogic.mgMode[player] = 1;
                g_AiLogic.mgAngle[player] = f->_180;
            } else {
                g_AiLogic.mgMode[player] = 2;
            }
            g_AiLogic.mgStep[player] = 0;
        }
    } else if (g_AiLogic.mgMode[player] == 1) {
        if (g_AiLogic.mgStep[player] == 0) {
            v.x = f->_000 * f->_000;
            v.z = f->_008 * f->_008;
            dist = dolsqrtf2(v.x + v.z);
            if (f->_000 < -15.0f) {
                g_AiLogic.mgAngle[player] = f->_180 - 0x600 + RandomInt_Game(0x400);
            } else if (f->_000 > 15.0f) {
                g_AiLogic.mgAngle[player] = f->_180 + 0x200 + RandomInt_Game(0x400);
            } else if (dist > 75.0f) {
                g_AiLogic.mgAngle[player] = RandomInt_Game(0x800) + 0x400 + f->_180;
            } else if (dist < 50.0f) {
                g_AiLogic.mgAngle[player] = RandomInt_Game(0x800) - 0x400 + f->_180;
            } else if (RandomInt_Game(2)) {
                g_AiLogic.mgAngle[player] += RandomInt_Game(0x400) - 0x200;
            } else {
                g_AiLogic.mgAngle[player] = RandomInt_Game(0x1000);
            }
            g_AiLogic.mgAngle[player] = NormalizeAngle(g_AiLogic.mgAngle[player]);
            g_AiLogic.mgDuration[player] = RandomInt_Game_Range(lbl_3_data_1C54[0], lbl_3_data_1C54[1]);
            g_AiLogic.mgTimer[player] = 0;
            g_AiLogic.mgStep[player] = 1;
        }
    }
    if (g_AiLogic.mgStep[player] == 1) {
        if (g_AiLogic.mgMode[player] == 1) {
            input->controlStickAngle = g_AiLogic.mgAngle[player];
            if (g_AiLogic.mgTimer[player] >= g_AiLogic.mgDuration[player]) {
                g_AiLogic.mgStep[player] = 0;
            }
        } else {
            f32 dz = g_AiLogic.mgTarget[player].z - f->_008;
            f32 dx = g_AiLogic.mgTarget[player].x - f->_000;

            if (dolsqrtf2(dx * dx + dz * dz) < 0.5f) {
                g_AiLogic.mgStep[player] = 2;
            } else {
                input->controlStickAngle = Atan2Angle(dx, dz);
            }
        }
    }
}

// .text:0x0002DCF4 size:0xC0 mapped:0x8066CD88
void FielderStateAiWaitToChase(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_Ball.framesSinceHit > 0 && g_Ball.framesSinceHit >= f->_1D2 && FielderIsMovementBlocked(fielder) == 0) {
        FielderChaseBallPath(fielder);
        FielderSetState(fielder, FIELDER_ACTION_AI_CHASE);
    }
}

// .text:0x0002DAC4 size:0x230 mapped:0x8066CB58
void FielderStateAiChase(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_1ED == 0) {
        FielderAiStartChase(fielder);
    }
    if (g_Minigame.framesSincePanelHit != 0) {
        FielderSetState(fielder, FIELDER_ACTION_AI_PANEL_HIT);
    }
}

// .text:0x0002D92C size:0x198 mapped:0x8066C9C0
void FielderStateAiPanelHit(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_1EC == 0) {
        FielderAiMoveToTarget(fielder);
    }
}

// .text:0x0002D768 size:0x1C4 mapped:0x8066C7FC
void FielderAiStartChase(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_208 == 0) {
        if (f->_1DB == 0) {
            f->_208 = 1;
        } else {
            f->_208 = 3;
        }
    }
    f->_1D6 = 0;
    FielderAiMoveToTarget(fielder);
}

// .text:0x0002D47C size:0x2EC mapped:0x8066C510
void FielderAiUpdateChaseTarget(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    BOOL stop = FALSE;

    if (g_Minigame.TF_ballDespawnedInd || g_Ball.fielderWBallIndex >= 0 || g_Ball.deadBallReason != DEAD_BALL_REASON_NONE) {
        stop = TRUE;
    }
    if (g_Minigame._1939 && stop) {
        f->_208 = 4;
    } else if (stop) {
        f->_014 = f->_000;
        f->_01C = f->_008;
        return;
    } else if (g_Ball.hitWallInd) {
        f->_208 = 2;
    }
    if (f->_208 == 1) {
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED) {
            f->_208 = 2;
        } else {
            f->_014 = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            f->_01C = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
        }
    }
    if (f->_208 == 2) {
        f->_014 = g_Ball.AtBat_Contact_BallPos.x;
        f->_01C = g_Ball.AtBat_Contact_BallPos.z;
    }
    if (f->_208 == 3) {
        s32 frame = FielderAiFindInterceptFrame(fielder);

        f->_014 = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
        f->_01C = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
    }
    if (f->_208 == 4) {
        s32 best = -1;
        f32 bestDist = 999.9f;
        s32 i;

        for (i = 0; i < 100; i++) {
            if (g_Minigame.wallBall_coinsVisibleInd[i]) {
                f32 dx = f->_000 - g_Minigame.wallBall_coinCoordinates[i].x;
                f32 dz = f->_008 - g_Minigame.wallBall_coinCoordinates[i].z;
                f32 dx2 = dx * dx;
                f32 dz2 = dz * dz;
                f32 dist = dolsqrtf2(dx2 + dz2);

                if (dist < bestDist) {
                    best = i;
                    bestDist = dist;
                }
            }
        }
        if (best >= 0) {
            f->_014 = g_Minigame.wallBall_coinCoordinates[best].x;
            f->_01C = g_Minigame.wallBall_coinCoordinates[best].z;
        }
    }
}

// .text:0x0002D308 size:0x174 mapped:0x8066C39C
void FielderAiUpdateHeading(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dz;
    f32 dx;
    f32 dist;

    f->_19E = -1;
    dz = f->_01C - f->_008;
    dx = f->_014 - f->_000;
    dist = dolsqrtf2(dx * dx + dz * dz);
    if (dist < 0.5f) {
        f->_068 = dist;
        f->_209 = 0;
    } else {
        f->_19E = Atan2Angle(dx, dz);
        f->_209 = 0;
    }
}

// .text:0x0002D080 size:0x288 mapped:0x8066C114
s32 FielderAiFindInterceptFrame(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 bestY = 99.0f;
    s32 prevFrames = 9999;
    s32 bestIdx = 0;
    s32 found = 0;
    s32 i = 0;
    s32 margin = lbl_3_data_1C3C[1];
    s32 frames;

    while (i < 360) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 4.5f) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 20.0f) {
                i += 10;
            } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 10.0f) {
                i += 5;
            } else {
                i += 2;
            }
            continue;
        }
        frames = FielderFramesToReach(fielder, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                            g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
        if (frames < i - margin) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->_0F4) {
                break;
            }
            if (found && bestY < g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y) {
                i = bestIdx;
                break;
            }
            bestY = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y;
            bestIdx = i;
            found = 1;
        } else if (found) {
            i = bestIdx;
            break;
        }
        if (frames > prevFrames && !found) {
            break;
        }
        prevFrames = frames;
        i += 3;
    }
    if (i >= 360) {
        i = 359;
    }
    return i;
}

// .text:0x0002CEF4 size:0x18C mapped:0x8066BF88
void FielderAiMoveToTarget(s32 fielder) {
    InMemFielderType* f;
    f32 dx;
    f32 dz;
    f32 dist;

    FielderAiUpdateChaseTarget(fielder);
    f = &g_Fielders[fielder];
    f->_19E = -1;
    dz = f->_01C - f->_008;
    dx = f->_014 - f->_000;
    dist = dolsqrtf2(dx * dx + dz * dz);
    if (dist < 0.5f) {
        f->_068 = dist;
        f->_209 = 0;
    } else {
        f->_19E = Atan2Angle(dx, dz);
        f->_209 = 0;
    }
    MoveControlledFielder(fielder);
}

// .text:0x0002CBE0 size:0x314 mapped:0x8066BC74
s32 ToyFieldMoveCatchingFielderHome(s32 player) {
    s32 fielder = g_Minigame.minigameFielderIndex[player];
    InMemFielderType* f;

    g_Minigame._1922 = player;
    g_Minigame.minigameRelatedIndex = fielder;
    f = &g_Fielders[fielder];
    FielderUpdatePlayerControlled(fielder);
    if (g_Minigame._19BC == 1 && f->_070 > 25.0f) {
        g_Minigame._19D0 = 1;
    }
    if (FielderIsMovementBlocked(fielder) != 0) {
        if (!g_Minigame._19D0) {
            return 0;
        }
    } else {
        if (!g_Minigame._19D0) {
            return 0;
        }
        f->_19E = NormalizeAngle(f->_180 + 0x800);
        f->_048 = shortAngleToRad_Capped(f->_19E);
        MoveControlledFielder(fielder);
    }
    FielderUpdateAfterAction(fielder);
    FieldersFinalizeMovement();
    return 1;
}

// .text:0x0002C698 size:0x548 mapped:0x8066B72C
void FielderCheckBallContact(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 player = fielder;

    if (g_GameLogic.secondaryGameMode == 7 || g_GameLogic.secondaryGameMode == 8) {
        return;
    }
    if (g_d_GameSettings.minigamesEnabled) {
        if (fielder == 0) {
            player = g_Minigame.minigameControlStruct.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            player = g_Minigame.minigameControlStruct._28[fielder - 2];
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_Minigame.TF_ballDespawnedInd) {
        return;
    }
    if (!((g_GameLogic.secondaryGameMode > 1 &&
           (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE || g_Practice.practiceType_2 != PRACTICE_TYPE_FIELDING) &&
           !g_GameLogic.freeFieldingPracticeInd) ||
          g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL)) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && fielder >= 1 &&
        (g_Practice.practiceType_2 == PRACTICE_TYPE_PITCHING || g_Practice.practiceType_2 == PRACTICE_TYPE_BATTING || g_Practice.practiceLevel == 4 ||
         g_Practice.practiceLevel == 5)) {
        return;
    }
    if (!(!g_Ball.catchAnimationTotalFrames && !g_Ball.deadBallReason && (g_Ball.framesSinceHit >= 20 || fielder != 1) &&
        !f->_1EE && !f->_1EF && !f->_20F && !f->_207 && (fielder != 0 || f->_1D2 + 5 <= g_Ball.framesSinceHit) &&
        !g_Ball.groundRuleDoubleInd && g_Ball.ballState != BALL_STATE_HELD && !f->_210) ||
        (g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow != 0 && (g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow < 30 || (f->_19C == 0 && g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow < 20)))) {
        return;
    }
    if (f->_1ED || f->_25A || (f->_211 && f->_212 == 3) || g_Ball.pauseBallMovementWhenInPlant ||
        (g_Ball.collisionCode & 0x7F) == 7 || (g_Ball.collisionCode & 0x7F) == 8) {
        return;
    }
    f->_258 = 0;
    if (g_Ball.ballState == BALL_STATE_THROWN) {
        if (!FielderCheckCatchThrow(fielder)) {
            FielderTryReachForThrow(fielder);
        }
        return;
    }
    if (f->_203) {
        FielderTryDiveCatch(fielder);
        return;
    }
    if (f->_205) {
        FielderCheckBallInReach(fielder);
        return;
    }
    if (!FielderTryCatchIncomingBall(fielder) && !FielderTryRunningCatch(fielder)) {
        if (g_FieldingLogic._08C->_2) {
            if (FielderTryButtonCatch(fielder)) {
                g_FieldingLogic._08C->_4 = 0;
            } else {
                return;
            }
        } else {
            FielderCheckUnderFlyBall(fielder);
            return;
        }
    }
    if (!f->_265 && !checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_MAGICAL_CATCH)) {
        FielderRollBobble(fielder);
    }
    if (f->_258 == 1) {
        if (f->_259) {
            f->_1EE = 0;
        } else {
            f->_1EE = g_Ball.ballEnergy * lbl_3_data_5CDC[3] * lbl_3_data_5D08[f->_1C9];
            if (f->_1EE < 3) {
                f->_1EE = 3;
            }
            f->_1EE += f->_24C;
        }
    } else {
        f->_1EE = 0;
    }
    if (f->_258 <= 1 && checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_MAGICAL_CATCH)) {
        SpawnObjEffectTask(gModelSystem._2C50[player], FIELDING_ABILITY_MAGICAL_CATCH);
        playSoundEffect(0x1A8);
    }
}

// .text:0x0002C2F0 size:0x3A8 mapped:0x8066B384
void FielderCheckUnderFlyBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 half;
    s32 i;
    s32 k;

    if (fielder == g_FieldingLogic._070->_14) {
        return;
    }
    if (g_Ball.warioWaluGarlicIsActive) {
        return;
    }
    if (g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR) {
        return;
    }
    half = 0.5f * f->_0F4;
    for (i = 0; i < 20; i++) {
        k = g_Ball.framesUntilBallHitsGround - i;
        if (half < g_Ball.physicsSubstruct.futureCoordsAndDist[k].pos.y) {
            i--;
            break;
        }
    }
    if (i >= 20) {
        return;
    }
    f->_248 = dolsqrtf2(SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[k].pos.x - f->_000) +
                        SQ(g_Ball.physicsSubstruct.futureCoordsAndDist[k].pos.z - f->_008));
    if (!(f->_248 < 5.0f)) {
        return;
    }
    if (f->_250 == 0 && g_Ball.framesUntilBallHitsGround < 45) {
        if (g_Ball.framesUntilBallHitsGround > 30) {
            if (f->_257) {
                if (f->_248 < 4.0f) {
                    f->_256 = 1;
                }
            } else if (f->_248 < 3.0f) {
                f->_256 = 1;
            }
        }
    } else {
        f->_256 = 1;
    }
    if (f->_248 < f->_0E8) {
        g_FieldingLogic._144 = 1;
    }
}

// .text:0x0002C238 size:0xB8 mapped:0x8066B2CC
void FielderBeginCatchAction(s32 fielder, s32 arg1, s32 arg2, u8 arg3, u8 arg4) {
    InMemFielderType* f = &g_Fielders[fielder];

    f->_24C = arg2;
    f->_24E = 0;
    f->_252 = arg1;
    f->_253 = 0;
    f->_254 = 0;
    f->_255 = arg4;
    f->_25B = arg3;
    f->_259 = 0;
    f->_25C = 0;
    f->_25D = 0;
    f->_25E = 0;
    f->_25F = 0;
    f->_264 = 0;
    f->_260 = 0;
    if (arg1 == 7) {
        f->_260 = 1;
    }
    if (arg2 < g_Ball.framesUntilBallHitsGround) {
        f->_264 = 1;
    }
    switch (arg1) {
    case 3:
        f->_259 = 2;
        break;
    case 4:
        f->_259 = 3;
        break;
    }
    g_Ball.catchAnimationTotalFrames = 0;
}

// .text:0x0002BB04 size:0x734 mapped:0x8066AB98
BOOL FielderTryCatchIncomingBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 stepX = f->_040;
    f32 stepZ = f->_044;
    s32 canDive = TRUE;
    s32 angled = FALSE;
    f32 len;
    f32 dx;
    f32 dz;
    f32 dist;
    s32 i;
    s32 pathAngle;
    s32 diff;
    VecXYZ pts[4]; // segment start and end, point, closest point

    len = dolsqrtf2(stepX * stepX + stepZ * stepZ);
    if (len) {
        stepX = 0.1f * (stepX / len);
        stepZ = 0.1f * (stepZ / len);
    }
    if (g_Ball.ballState == BALL_STATE_LOOSE || g_Ball.hitWallInd || fielder == 1) {
        canDive = FALSE;
    }
    if (g_Ball.framesOnGroundUntilPickedUp) {
        if (g_Ball.hitClassification1 == 2) {
            if (g_Ball.ballVelocity < 0.1f) {
                canDive = FALSE;
            }
        } else if (g_Ball.ballVelocity < 0.05f) {
            canDive = FALSE;
        }
    }
    if (canDive) {
        for (i = 1; i < lbl_3_data_49DC[11]; i++) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->_0F4) {
                dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - (i * stepX + f->_000);
                dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - (i * stepZ + f->_008);
                dist = dolsqrtf2(dx * dx + dz * dz);
                if (dist < f->_0E8) {
                    diff = NormalizeAngle(g_Ball.ballTravelAngle + 0x800);
                    pathAngle = Atan2Angle(dx, dz);
                    diff = AngleDiffSigned(diff, pathAngle);
                    angled = TRUE;
                    if (diff <= 0x400 && diff >= -0x400) {
                        goto found;
                    }
                }
            }
        }
    } else {
        for (i = 1; i < lbl_3_data_49DC[11]; i++) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->_0F4) {
                dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - (i * stepX + f->_000);
                dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - (i * stepZ + f->_008);
                dist = dolsqrtf2(dx * dx + dz * dz);
                if (dist < f->_0EC) {
                    goto found;
                }
            }
        }
    }
    return FALSE;

found:
    FielderBeginCatchAction(fielder, 1, i, 0, canDive);
    if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->_0FC) {
        f->_253 = 0;
    } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->_0F8) {
        f->_253 = 1;
    } else {
        f->_253 = 2;
    }
    if (canDive && angled) {
        pts[0].x = f->_000;
        pts[0].y = f->_004;
        pts[0].z = f->_008;
        pts[1].x = 0.0f;
        pts[1].y = 0.0f;
        pts[1].z = 0.0f;
        pts[2].x = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
        pts[2].z = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
        pts[2].y = 0.0f;
        if (DistPointToSegment(&pts[0], &pts[1], &pts[2], &pts[3]) > f->_0F0) {
            if (diff > 0) {
                f->_254 = 2;
            } else if (diff <= 0) {
                f->_254 = 1;
            }
        }
    }
    dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - g_Ball.AtBat_Contact_BallPos.x;
    dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - g_Ball.AtBat_Contact_BallPos.z;
    if (dx == 0.0f && dz == 0.0f) {
        f->_240 = g_Ball.AtBat_Contact_BallPos.x;
        f->_244 = g_Ball.AtBat_Contact_BallPos.z;
    } else {
        f->_240 = dx;
        f->_244 = dz;
    }
    return TRUE;
}

// .text:0x0002B694 size:0x470 mapped:0x8066A728
BOOL FielderTryRunningCatch(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 speed;
    s32 frame;

    if (f->_050 == 0.0f || f->_19A < 0) {
        return FALSE;
    }
    if (g_Ball.hitWallInd) {
        return FALSE;
    }
    if (g_Ball.numFieldersWhoHandledBallDuringPlay) {
        return FALSE;
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED) {
        if (AngleDiff(f->_180, f->_19A) > 0x500) {
            return FALSE;
        }
    } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && AngleDiff(f->_180, f->_19A) > 0x500 &&
               1.0f + f->_070 < g_Ball.physicsSubstruct.hitLandingSpotDistFromHome) {
        return FALSE;
    }
    speed = f->_058;
    if (fielder == g_FieldingLogic._070->_14) {
        speed *= g_FieldingLogic._070->_08;
    }
    for (frame = lbl_3_data_49DC[17]; frame <= lbl_3_data_49DC[16]; frame++) {
        f32 dx;
        f32 dz;
        f32 dist;
        f32 reach;

        if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y > f->_0F8) {
            continue;
        }
        dx = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x - f->_000;
        dz = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z - f->_008;
        if (AngleDiff((s16)Atan2Angle(dx, dz), f->_19A) > lbl_3_data_49DC[18]) {
            continue;
        }
        dist = dolsqrtf2(dx * dx + dz * dz);
        reach = dist - lbl_3_data_4794[f->_1C9];
        if ((s32)(reach / (speed * lbl_3_data_4930[30])) + 1 <= frame && !(reach < f->_0E8) &&
            !CollideVerticalAt(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                        g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z)) {
            FielderBeginCatchAction(fielder, 7, frame, 0, 0);
            f->_21C = dx * (reach / dist) + f->_000;
            f->_224 = dz * (reach / dist) + f->_008;
            FielderSetCatchSide(fielder);
            return TRUE;
        }
    }
    return FALSE;
}

// .text:0x0002B5C0 size:0xD4 mapped:0x8066A654
void FielderSetCatchSide(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 ballAngle;
    s32 pathAngle;
    s16 diff;

    f->_261 = 0;
    ballAngle = Atan2Angle(g_Ball.AtBat_Contact_BallPos.x - f->_000, g_Ball.AtBat_Contact_BallPos.z - f->_008);
    pathAngle = Atan2Angle(f->_21C - f->_000, f->_224 - f->_008);
    diff = AngleDiffSigned(ballAngle, pathAngle);
    if (diff < -0x500 || diff > 0x500) {
        f->_261 = 3;
    } else if (diff < -0x200) {
        f->_261 = 1;
    } else if (diff > 0x200) {
        f->_261 = 2;
    }
}

// .text:0x0002AD68 size:0x858 mapped:0x80669DFC
BOOL FielderCheckCatchThrow(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 maxY = 1.2f * f->_0F4;
    s32 frames = g_Ball.framesUntilThrowReachesDest;
    s32 i;
    s32 k;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 dist;
    s32 pathAngle;
    s32 diff;
    VecXYZ pts[4]; // segment start and end, point, closest point

    if (g_FieldingLogic._0C4 < 0) {
        return FALSE;
    }
    if (g_Ball.framesSinceThrowStarted <= 3) {
        return FALSE;
    }
    if (f->_1A8 != 0) {
        return FALSE;
    }
    if (f->_252 == 2) {
        return FALSE;
    }
    if (g_FieldingLogic._0F8[fielder] == 15) {
        if (g_FieldingLogic._13C == 0) {
            return FALSE;
        }
        if (f->_068 > f->_0E8) {
            return FALSE;
        }
        for (i = lbl_3_data_49DC[23]; i <= lbl_3_data_49DC[22]; i++) {
            if (!(g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > f->_0F4)) {
                dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - f->_000;
                dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - f->_008;
                dx2 = dx * dx;
                dz2 = dz * dz;
                dist = dolsqrtf2(dx2 + dz2);
                if (dist < f->_0E8) {
                    break;
                }
            }
        }
        if (i > lbl_3_data_49DC[22]) {
            return FALSE;
        }
        goto found;
    }
    if (fielder != g_Ball.fielderBeingThrownTo) {
        return FALSE;
    }
    if (g_FieldingLogic._0C4 <= 3) {
        if (DistToBallPath(g_BaseCoords[g_FieldingLogic._0C4].x, g_BaseCoords[g_FieldingLogic._0C4].z) < f->_0E8) {
            i = frames - 1;
            if (i <= 2) {
                return FALSE;
            }
            if (i > lbl_3_data_49DC[12]) {
                return FALSE;
            }
            if (f->_1F5 != g_FieldingLogic._0C4 && i > lbl_3_data_49DC[13]) {
                return FALSE;
            }
            for (k = 0; k < 10; k++) {
                if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > maxY) {
                    i++;
                    break;
                }
                dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - f->_000;
                dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - f->_008;
                dx2 = dx * dx;
                dz2 = dz * dz;
                dist = dolsqrtf2(dx2 + dz2);
                if (dist > lbl_3_data_4794[f->_1C9]) {
                    i++;
                    break;
                }
                i--;
            }
            goto found;
        }
        if (g_Ball.framesSinceThrowStarted <= 20) {
            return FALSE;
        }
        if (FielderCatchOrMoveToThrow(fielder, frames - 2)) {
            return TRUE;
        }
    } else if (g_FieldingLogic._0C4 == 5 || g_FieldingLogic._0C4 == 6) {
        for (i = lbl_3_data_49DC[23]; i <= lbl_3_data_49DC[22]; i++) {
            if (!(g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > f->_0F4)) {
                dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - f->_000;
                dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - f->_008;
                dx2 = dx * dx;
                dz2 = dz * dz;
                dist = dolsqrtf2(dx2 + dz2);
                if (dist < f->_0E8) {
                    break;
                }
            }
        }
        if (i > lbl_3_data_49DC[22]) {
            return FALSE;
        }
        goto found;
    }
    return FALSE;

found:
    FielderBeginCatchAction(fielder, 2, i, 0, 1);
    if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->_0FC) {
        f->_253 = 0;
    } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->_0F8) {
        f->_253 = 1;
    } else {
        f->_253 = 2;
    }
    pts[0].x = f->_000;
    pts[0].y = f->_004;
    pts[0].z = f->_008;
    pts[1].x = 0.0f;
    pts[1].y = 0.0f;
    pts[1].z = 0.0f;
    pts[2].x = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
    pts[2].z = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
    pts[2].y = 0.0f;
    if (DistPointToSegment(&pts[0], &pts[1], &pts[2], &pts[3]) > f->_0F0) {
        dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - f->_000;
        dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - f->_008;
        diff = NormalizeAngle(g_Ball.ballTravelAngle + 0x800);
        pathAngle = Atan2Angle(dx, dz);
        diff = AngleDiffSigned(diff, pathAngle);
        if (diff > 0) {
            f->_254 = 2;
        } else if (diff <= 0) {
            f->_254 = 1;
        }
    }
    f->_240 = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - g_Ball.AtBat_Contact_BallPos.x;
    f->_244 = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - g_Ball.AtBat_Contact_BallPos.z;
    return TRUE;
}

// .text:0x0002ACD8 size:0x90 mapped:0x80669D6C
BOOL FielderCatchOrMoveToThrow(s32 fielder, s32 frame) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (frame < 1) {
        return FALSE;
    }
    if (FielderTryCatchIncomingBall(fielder)) {
        return TRUE;
    }
    f->_014 = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
    f->_01C = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
    f->_216 = 1;
    return FALSE;
}

// .text:0x0002A69C size:0x63C mapped:0x80669730
BOOL FielderTryReachForThrow(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 vx;
    f32 vz;
    s16 base;
    f32 gap;
    f32 lead;
    f32 dx;
    f32 dz;
    f32 dist;

    if (g_FieldingLogic._0C4 < 0 || g_FieldingLogic._0C4 > 3) {
        return FALSE;
    }
    base = g_FieldingLogic._0C4;
    if (fielder != g_Ball.fielderBeingThrownTo) {
        return FALSE;
    }
    if (g_Ball.framesSinceThrowStarted <= 3) {
        return FALSE;
    }
    if (f->_1A8 != 0) {
        return FALSE;
    }
    if (f->_252 == 2) {
        return FALSE;
    }
    if (DistToBallPath(g_BaseCoords[base].x, g_BaseCoords[base].z) < f->_0E8) {
        if (f->_1F5 == base) {
            return FALSE;
        }
        if (g_Ball.framesUntilThrowReachesDest > lbl_3_data_49DC[19]) {
            return FALSE;
        }
        if (g_Ball.framesUntilThrowReachesDest < lbl_3_data_49DC[20]) {
            return FALSE;
        }
        gap = f->_0A8[base] - lbl_3_data_47D0[f->_1CA]._0C;
        lead = 1.2f * f->_058 * g_Ball.framesUntilThrowReachesDest;
        if (gap - lead > 3.0f) {
            return FALSE;
        }
        if (gap < lead) {
            f32 remain;

            FielderBeginCatchAction(fielder, 8, g_Ball.framesUntilThrowReachesDest, 0, 0);
            f->_234 = g_Ball.physicsSubstruct.futureCoordsAndDist[g_Ball.framesUntilThrowReachesDest].pos.x;
            f->_238 = g_Ball.physicsSubstruct.futureCoordsAndDist[g_Ball.framesUntilThrowReachesDest].pos.y;
            f->_23C = g_Ball.physicsSubstruct.futureCoordsAndDist[g_Ball.framesUntilThrowReachesDest].pos.z;
            dz = f->_23C - f->_008;
            dx = f->_234 - f->_000;
            dist = dolsqrtf2(dx * dx + dz * dz);
            remain = dist - lbl_3_data_47D0[f->_1CA]._0C;
            if (remain / g_Ball.framesUntilThrowReachesDest < 0.07f) {
                f->_21C = f->_234;
                f->_224 = f->_23C;
            } else {
                f32 scale = remain / dist;

                f->_21C = dx * scale + f->_000;
                f->_224 = dz * scale + f->_008;
            }
        } else {
            FielderBeginCatchAction(fielder, 8, g_Ball.framesUntilThrowReachesDest, 1, 0);
            vz = g_BaseCoords[base].z - f->_008;
            vx = g_BaseCoords[base].x - f->_000;
            dist = dolsqrtf2(vx * vx + vz * vz);
            vx = 1.1f * (f->_058 * (vx / dist));
            vz = 1.1f * (f->_058 * (vz / dist));
            f->_21C = vx * g_Ball.framesUntilThrowReachesDest + f->_000;
            f->_224 = vz * g_Ball.framesUntilThrowReachesDest + f->_008;
        }
        FielderSetCatchSide(fielder);
        return TRUE;
    }
    return FALSE;
}

// .text:0x0002A288 size:0x414 mapped:0x8066931C
s32 FielderTryButtonCatch(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 player = fielder;

    if (g_d_GameSettings.minigamesEnabled) {
        if (fielder == 0) {
            player = g_Minigame.minigameControlStruct.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            player = g_Minigame.minigameControlStruct._28[fielder - 2];
        }
    } else if (fielder != g_FieldingLogic._0B0) {
        return 0;
    }
    if (f->_1C5 && !g_FieldingLogic._08C->_4) {
        return 0;
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL) {
        return 0;
    }
    if (g_Ball.framesSinceHit >= f->_1D2 + 5) {
        if (f->_1C5 == 0) {
            if (f->_1CB[0] == WALL_ABILITY_JUMP) {
                if (FielderTryStartWallJumpCatch(fielder)) {
                    g_FieldingLogic._08C->_2 = 0;
                    SpawnObjEffectTask(gModelSystem._2C50[player], FIELDING_ABILITY_WALL_JUMP);
                    return 1;
                }
            } else if (f->_1CB[0] == WALL_ABILITY_SPLAT) {
                if (FielderTryStartWallSplat(fielder)) {
                    g_FieldingLogic._08C->_2 = 0;
                    return 1;
                }
            } else if (f->_1CB[0] == WALL_ABILITY_CLAMBER) {
                if (FielderTryStartWallClimb(fielder)) {
                    g_FieldingLogic._08C->_2 = 0;
                    SpawnObjEffectTask(gModelSystem._2C50[player], FIELDING_ABILITY_WALL_CLAMBER);
                    return 1;
                }
            }
        }
        if (FielderChooseCatchAction(fielder)) {
            g_FieldingLogic._08C->_2 = 0;
            return 1;
        }
    }
    return 0;
}

// .text:0x0002A164 size:0x124 mapped:0x806691F8
BOOL FielderTryDiveCatch(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_074 > lbl_3_data_47D0[f->_1CA]._08) {
        return FALSE;
    }
    if (g_Ball.AtBat_Contact_BallPos.y < f->_15C) {
        return FALSE;
    }
    if (g_Ball.AtBat_Contact_BallPos.y > f->_15C + f->_0F4) {
        return FALSE;
    }
    if (CollideVerticalAt(g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.z)) {
        return FALSE;
    }
    FielderBeginCatchAction(fielder, 6, 1, 0, 0);
    return TRUE;
}

// .text:0x00028CA8 size:0x14BC mapped:0x80667D3C
s32 FielderChooseCatchAction(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 frame = -1;
    s32 player = fielder;
    s32 dive;
    s32 stat8;
    s32 stat9;
    s32 laser;
    s32 i;
    s32 best;
    s32 n;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 scale;
    f32 outX;
    f32 outZ;
    f32 reach;
    f32 catchDist;
    VecXYZ mid;

    if (g_d_GameSettings.minigamesEnabled) {
        if (fielder == 0) {
            player = g_Minigame.minigameControlStruct.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            player = g_Minigame.minigameControlStruct._28[fielder - 2];
        }
    }
    dive = checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_SLIDING_CATCH);
    stat8 = checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_TONGUE_CATCH);
    stat9 = checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_SUCTION);
    if (g_Ball.maxYOfHit >= 5.0f && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
        if (g_Ball.framesUntilBallHitsGround > lbl_3_data_4924[dive][0]) {
            goto check_owner;
        }
        frame = g_Ball.framesUntilBallHitsGround - 1;
        if (CollideVerticalAt(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                       g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) ||
            frame < lbl_3_data_4924[dive][1]) {
            goto check_owner;
        }
        dx = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x - f->_000;
        dz = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z - f->_008;
        dist = dolsqrtf2(dx * dx + dz * dz);
        FielderPredictReachPosition(fielder, frame, dx, dz, &outX, &outZ, &reach);
        if (fielder == g_FieldingLogic._070->_14) {
            reach *= g_FieldingLogic._070->_08;
        }
        catchDist = reach * lbl_3_data_490C[dive][0] + f->_104;
        if (dist - reach <= 0.0f) {
            if (frame <= lbl_3_data_49DC[14]) {
                if (dist / frame < 0.07f) {
                    goto check_owner;
                }
                goto laser_catch;
            }
            goto check_owner;
        }
        if (dist < catchDist) {
            goto catch_at;
        }
        if (dist < reach + f->_104 + lbl_3_data_490C[dive][1] && dist - reach > 0.0f) {
            if (g_Ball.AtBat_Contact_BallPos.y < 5.0f) {
                goto check_owner;
            }
            goto dive_at;
        }
        goto check_owner;
    }
    if (AngleDiff(g_Ball.ballAngleFromHome, f->_180) <= 0x100 && !(15.0f + f->_070 < g_Ball.ballDistanceFromHome)) {
        if (g_Ball.ballVelocity > 0.25f) {
            s32 start = BallFindNearestPathFrame(&mid, lbl_3_data_4924[dive][0] + 15, 2, f->_000, f->_008);

            if (start < 0) {
                goto check_owner;
            }
            best = -1;
            if (start < 3) {
                start = 3;
            }
            for (i = start, n = 0; n < 30; n += 2) {
                if (i > lbl_3_data_4924[dive][0]) {
                    break;
                }
                if (!(g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > f->_108)) {
                    if (5.0f + f->_070 < g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist && f->_07C < 3.0f) {
                        break;
                    }
                    dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - f->_000;
                    dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - f->_008;
                    dist = dolsqrtf2(dx * dx + dz * dz);
                    FielderPredictReachPosition(fielder, i, dx, dz, &outX, &outZ, &reach);
                    if (fielder == g_FieldingLogic._070->_14) {
                        reach *= g_FieldingLogic._070->_08;
                    }
                    catchDist = reach * lbl_3_data_490C[dive][0] + f->_104;
                    if (dist - reach <= 0.0f) {
                        frame = i;
                        goto search;
                    }
                    if (dist < catchDist) {
                        frame = i;
                        goto catch_at;
                    }
                    if (dist < reach + f->_104 + lbl_3_data_490C[dive][1] && dist - reach > 0.0f && best < 0) {
                        best = i;
                    }
                }
                i += 2;
            }
            if (best >= 0) {
                frame = best;
                goto dive_at;
            }
            goto check_owner;
        }
        for (i = lbl_3_data_4924[dive][1]; i < lbl_3_data_4924[dive][0]; i += 2) {
            if (!(g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > f->_0F4)) {
                dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - f->_000;
                dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - f->_008;
                dist = dolsqrtf2(dx * dx + dz * dz);
                FielderPredictReachPosition(fielder, i, dx, dz, &outX, &outZ, &reach);
                if (fielder == g_FieldingLogic._070->_14) {
                    reach *= g_FieldingLogic._070->_08;
                }
                catchDist = reach * lbl_3_data_490C[dive][0] + f->_104;
                if (dist - reach <= 0.0f) {
                    frame = i;
                    goto search;
                }
                if (dist < catchDist) {
                    frame = i;
                    goto catch_at;
                }
            }
        }
    }
    goto check_owner;

catch_at:
    if (f->_1C5 && g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist < f->_070) {
        return 0;
    }
    if (SegmentHitsCollision((Vec*)f, (Vec*)&g_Ball.physicsSubstruct.futureCoordsAndDist[frame])) {
        goto dive_at;
    }
    if (stat9 || checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_MAGICAL_CATCH)) {
        FielderRollBobble(fielder);
        if (f->_258 == 2) {
            goto dive_at;
        }
    } else if (CollideVerticalAt(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                          g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z)) {
        goto dive_at;
    }
    FielderBeginCatchAction(fielder, 3, frame, 0, 0);
    f->_234 = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
    f->_238 = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y;
    f->_23C = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
    dz = f->_23C - f->_008;
    dx = f->_234 - f->_000;
    dist = dolsqrtf2(dx * dx + dz * dz);
    reach = dist - f->_104;
    scale = reach / dist;
    if (scale <= 0.05f) {
        scale = 0.05f;
    }
    f->_21C = dx * scale + f->_000;
    f->_224 = dz * scale + f->_008;
    f->_140 = game_atan2(dx, dz);
    if (dive) {
        SpawnObjEffectTask(gModelSystem._2C50[player], FIELDING_ABILITY_SLIDING_CATCH);
        playSoundEffect(0x1A8);
    } else if (stat8) {
        SpawnObjEffectTask(gModelSystem._2C50[player], FIELDING_ABILITY_TONGUE_CATCH);
        playSoundEffect(0x1A8);
    } else if (stat9) {
        f->_265 = 1;
        SpawnObjEffectTask(gModelSystem._2C50[player], FIELDING_ABILITY_TONGUE_CATCH);
        playSoundEffect(0x1A8);
    }
    laser = 0;
    if (checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_MAGICAL_CATCH)) {
        laser = 1;
        playSoundEffect(0x1A8);
    }
    if (frame < g_Ball.framesUntilBallHitsGround && g_Ball.framesOnGroundUntilPickedUp == 0) {
        if (stat8 || stat9 || laser) {
            mid.x = f->_21C + f->_234;
            mid.y = f->_220 + f->_238;
            mid.z = f->_224 + f->_23C;
            mid.x = 0.5f * mid.x;
            mid.y = 0.5f * mid.y;
            mid.z = 0.5f * mid.z;
            CameraRequestPunchIn(1, frame - 25, mid.x, mid.y, mid.z);
        } else {
            CameraRequestPunchIn(0, frame - 25, f->_234, f->_238, f->_23C);
        }
    }
    return 1;

check_owner:
    if (g_FieldingLogic._070->_14 != fielder) {
        return 0;
    }
dive_at:
    if (f->_1C5 && g_FieldingLogic._08C->_3) {
        return 0;
    }
    if (frame <= 0) {
        dx = f->_038;
        dz = f->_03C;
        dist = dolsqrtf2(dx * dx + dz * dz);
        if (dist <= 0.0f) {
            return 0;
        }
        FielderBeginCatchAction(fielder, 3, lbl_3_data_4924[dive][2], 1, 0);
        frame = lbl_3_data_4924[dive][2];
    } else {
        if (frame < lbl_3_data_4924[dive][2]) {
            frame = lbl_3_data_4924[dive][2];
        }
        FielderBeginCatchAction(fielder, 3, frame, 1, 0);
        dz = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z - f->_008;
        dx = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x - f->_000;
        dist = dolsqrtf2(dx * dx + dz * dz);
    }
    dx /= dist;
    dz /= dist;
    FielderPredictReachPosition(fielder, frame, dx, dz, &outX, &outZ, &reach);
    f->_21C = dx * reach + f->_000;
    f->_224 = dz * reach + f->_008;
    f->_140 = game_atan2(dx, dz);
    if (stat9) {
        f->_265 = 1;
    }
    return 1;

search:
    if (frame > lbl_3_data_49DC[14]) {
        return 0;
    }
    for (i = frame; i > lbl_3_data_49DC[15]; i -= 2) {
        if (!CollideVerticalAt(g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                        g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z) &&
            !(g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > f->_0F4)) {
            dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - f->_000;
            dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - f->_008;
            dist = dolsqrtf2(dx * dx + dz * dz);
            FielderPredictReachPosition(fielder, i, dx, dz, &outX, &outZ, &reach);
            if (fielder == g_FieldingLogic._070->_14) {
                reach *= g_FieldingLogic._070->_08;
            }
            if (!(dist / i < 0.07f)) {
                frame = i;
                goto laser_catch;
            }
        }
    }
    return 0;

laser_catch:
    FielderBeginCatchAction(fielder, 7, frame, 0, 0);
    f->_234 = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
    f->_238 = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y;
    f->_23C = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
    dx = f->_234 - f->_000;
    dz = f->_23C - f->_008;
    dist = dolsqrtf2(dx * dx + dz * dz);
    reach = dist - lbl_3_data_47D0[f->_1CA]._10;
    scale = reach / dist;
    f->_21C = dx * scale + f->_000;
    f->_224 = dz * scale + f->_008;
    FielderSetCatchSide(fielder);
    return 1;
}

// .text:0x00028224 size:0xA84 mapped:0x806672B8
s32 FielderTryStartWallJumpCatch(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 reach = f->_0F4;
    VecSrcDst line;
    CollisionStruct hit;
    s32 i;
    s32 j;
    s32 n;
    s32 frame;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 limit;
    f32 nx;
    f32 nz;
    s32 angle;

    if ((f->_038 == 0.0f && f->_03C == 0.0f) || f->_19A < 0) {
        return 0;
    }
    limit = g_Ball.wallAndBallIntersectionDistFromHome - lbl_3_data_4930[10];
    for (i = lbl_3_data_49DC[2] - 1; i < lbl_3_data_49DC[1]; i++) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist > limit) {
            break;
        }
    }
    if (i < lbl_3_data_49DC[2]) {
        return 0;
    }
    if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < lbl_3_data_4930[8] + reach) {
        return 0;
    }
    if (i < lbl_3_data_49DC[1]) {
        angle = Atan2Angle(g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - f->_000,
                           g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - f->_008);
        if (AngleDiff(angle, f->_19A) <= 0x300) {
            f->_128 = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
            f->_130 = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
            f->_12C = lbl_3_data_4930[5];
            if (!(dolsqrtf2(SQ(f->_000 - f->_128) + SQ(f->_008 - f->_130)) > lbl_3_data_4930[4])) {
                line.dst.y = -lbl_3_data_4930[5];
                line.src.x = f->_000;
                line.src.z = f->_008;
                line.src.y = -lbl_3_data_4930[5];
                dx = f->_128 - f->_000;
                dz = f->_130 - f->_008;
                dist = dolsqrtf2(dx * dx + dz * dz);
                dx /= dist;
                dz /= dist;
                line.dst.x = dx * lbl_3_data_4930[4] + f->_000;
                line.dst.z = dz * lbl_3_data_4930[4] + f->_008;
                if ((checkCollision(&line, &hit, 0, FALSE) & 0x7F) != 2) {
                    return 0;
                }
                limit = g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist - lbl_3_data_4930[12];
                j = i;
                for (n = 0; n < 10; n++) {
                    if (limit < g_Ball.physicsSubstruct.futureCoordsAndDist[j].dist) {
                        break;
                    }
                    j--;
                }
                limit = reach + lbl_3_data_4930[9];
                frame = j;
                for (n = 0; n < 5; n++) {
                    if (frame < lbl_3_data_49DC[2]) {
                        break;
                    }
                    if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y > limit && n != 0) {
                        frame++;
                        break;
                    }
                    frame--;
                }
                f->_24C = frame;
                f->_134 = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
                f->_138 = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y - 2.0f;
                f->_13C = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
                dx = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x /
                     g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist;
                dz = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z /
                     g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist;
                f->_134 += dx * lbl_3_data_4930[12];
                f->_13C += dz * lbl_3_data_4930[12];
                f->_140 = game_atan2(f->_128 - f->_000, f->_130 - f->_008);
                f->_144 = game_atan2(-f->_128, -f->_130);
                f->_148 = 0.0f;
                reach = f->_0F4;
                if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y > lbl_3_data_4930[9] + reach) {
                    f->_138 = lbl_3_data_4930[9];
                    FielderBeginCatchAction(fielder, 4, frame, 1, 0);
                } else {
                    f->_138 = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y - reach;
                    FielderBeginCatchAction(fielder, 4, frame, 0, 0);
                }
                f->_25C = lbl_3_data_49DC[3];
                CameraRequestPunchIn(2, 0, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                           g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y,
                           g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
                return 1;
            }
        }
    }
    line.src.x = f->_000;
    line.dst.y = -lbl_3_data_4930[5];
    line.src.y = -lbl_3_data_4930[5];
    line.src.z = f->_008;
    line.dst.x = f->_038 * lbl_3_data_4930[4] + f->_000;
    line.dst.z = f->_03C * lbl_3_data_4930[4] + f->_008;
    if ((checkCollision(&line, &hit, 0, FALSE) & 0x7F) != 2) {
        return 0;
    }
    f->_128 = hit.position.x;
    f->_130 = hit.position.z;
    f->_12C = lbl_3_data_4930[5];
    dist = dolsqrtf2(hit.normal.x * hit.normal.x + hit.normal.z * hit.normal.z);
    nx = hit.normal.x / dist;
    nz = hit.normal.z / dist;
    nx *= lbl_3_data_4930[6];
    nz *= lbl_3_data_4930[6];
    f->_134 = f->_128 + nx;
    f->_138 = f->_12C + lbl_3_data_4930[8];
    f->_13C = f->_130 + nz;
    f->_140 = game_atan2(f->_128 - f->_000, f->_130 - f->_008);
    f->_144 = game_atan2(nx, nz);
    f->_148 = 0.0f;
    FielderBeginCatchAction(fielder, 4, i, 1, 0);
    f->_25C = lbl_3_data_49DC[3];
    return 1;
}

// .text:0x00027FF4 size:0x230 mapped:0x80667088
BOOL FielderTryStartWallSplat(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    VecSrcDst line;
    CollisionStruct hit;
    f32 len;

    if ((f->_038 == 0.0f && f->_03C == 0.0f) || f->_19A < 0) {
        return FALSE;
    }
    line.src.x = f->_000;
    line.dst.y = -lbl_3_data_4930[29];
    line.src.y = -lbl_3_data_4930[29];
    line.src.z = f->_008;
    line.dst.x = f->_000 + f->_038 * lbl_3_data_4930[28];
    line.dst.z = f->_008 + f->_03C * lbl_3_data_4930[28];
    if ((checkCollision(&line, &hit, 0, FALSE) & 0x7F) != 2) {
        return FALSE;
    }
    f->_207 = 1;
    f->_1B4 = lbl_3_data_49DC[7];
    f->_128 = hit.position.x;
    f->_12C = lbl_3_data_4930[29];
    f->_130 = hit.position.z;
    f->_148 = 0.0f;
    len = dolsqrtf2(hit.normal.x * hit.normal.x + hit.normal.z * hit.normal.z);
    f->_140 = hit.normal.x / len;
    f->_144 = hit.normal.z / len;
    f->_050 = 0.0f;
    return TRUE;
}

// .text:0x00027D68 size:0x28C mapped:0x80666DFC
BOOL FielderCheckBallInReach(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 i;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 h = f->_148;
    f32 bottom = f->_0FC + h;
    f32 top = 1.0f + (f->_0F4 + h);

    for (i = 1; i < 11; i++) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist < f->_070 &&
            g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > bottom &&
            g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < top) {
            dist = dolsqrtf2(SQ(f->_000 - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x) +
                             SQ(f->_008 - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z));
            if (dist < f->_0E8) {
                goto found;
            }
        }
    }
    return FALSE;

found:
    if (g_Ball.physicsSubstruct.futureCoordsAndDist[i + 1].dist < f->_070) {
        i -= 2;
    } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[i + 2].dist < f->_070) {
        i -= 1;
    }
    if (i < 0) {
        i = 0;
    }
    FielderBeginCatchAction(fielder, 5, i, 0, 0);
    CameraRequestPunchIn(3, 0, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
               g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y,
               g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
    return TRUE;
}

// .text:0x00027860 size:0x508 mapped:0x806668F4
void FielderResolveCatchAction(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;

    f->_24C--;
    f->_24E++;
    if (f->_25B) {
        if (f->_24C <= 0) {
            f->_252 = 0;
        }
    } else if (g_Ball.fielderWBallIndex >= 0) {
        FielderCancelCatchAction(fielder);
    } else if (g_Ball.deadBallReason) {
        FielderCancelCatchAction(fielder);
    } else if (f->_24C > 0) {
        if (f->_264) {
            dx = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x - f->_000;
            dz = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z - f->_008;
            dx2 = dx * dx;
            dz2 = dz * dz;
            if (dolsqrtf2(dx2 + dz2) < 5.0f) {
                g_FieldingLogic._144 = 1;
            }
        }
    } else {
        g_FieldingLogic._070->_1A = 0;
        g_FieldingLogic._070->_14 = -1;
        g_FieldingLogic._070->_0C = -1;
        g_FieldingLogic._070->_0E = -1;
        if (g_Ball.currentStarSwing == 1 || g_Ball.currentStarSwing == 2) {
            f->_258 = 4;
            FielderBobbleBall(fielder);
            return;
        }
        if (f->_258 == 2 || f->_258 == 3) {
            FielderBobbleBall(fielder);
            if (g_d_GameSettings.minigamesEnabled) {
                if (g_Minigame.minigameControlStruct.cpuControlled[f->_20D] == 0) {
                    RumblePlayer(g_Minigame.minigameControlStruct.characterIndex[f->_20D], 0);
                }
            } else if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0) {
                RumblePlayer(g_GameLogic.teamFielding, 0);
            }
        } else {
            FielderCatchBall(fielder);
            if (f->_258 == 0 || f->_258 == 1) {
                if (g_d_GameSettings.minigamesEnabled) {
                    if (g_Minigame.minigameControlStruct.cpuControlled[f->_20D] == 0) {
                        RumblePlayer(g_Minigame.minigameControlStruct.characterIndex[f->_20D], 0);
                    }
                } else if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0) {
                    RumblePlayer(g_GameLogic.teamFielding, 0);
                }
            }
        }
    }
}

// .text:0x00027764 size:0xFC mapped:0x806667F8
void FielderCancelCatchAction(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD && fielder != g_FieldingLogic._0B0) {
        FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
    }
    f->_252 = 0;
    f->_050 = 0.0f;
    f->_194 = 0;
    f->_1E9 = 0;
    f->_1DF = 0;
    f->_205 = 0;
    f->_25E = 0;
    if (f->_1E8 != 0) {
        f->_1E8 = 2;
    }
    if (g_Ball.fielderWBallIndex >= 0 && g_Ball.catchAnimationTotalFrames != 0) {
        g_Ball.catchAnimationTotalFrames = 0;
        g_Ball.AtBat_Contact_BallPos.x = g_Ball.fielderActionCatchCoords.x;
        g_Ball.AtBat_Contact_BallPos.y = g_Ball.fielderActionCatchCoords.y;
        g_Ball.AtBat_Contact_BallPos.z = g_Ball.fielderActionCatchCoords.z;
    }
}

// .text:0x00027738 size:0x2C mapped:0x806667CC
void EndFielderCatchAction(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    f->_25B = 1;
    g_Ball.catchAnimationTotalFrames = 0;
}

// .text:0x00027648 size:0xF0 mapped:0x806666DC
void EndFielderCatchActions(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (g_Fielders[i]._252 != 0) {
            EndFielderCatchAction(i);
        }
    }
}

// .text:0x00026A74 size:0xBD4 mapped:0x80665B08
// Credits a fielder's catch in the stats when the fielding team is the player's
static inline void creditCatch(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    g_FieldingLogic._133 = 2;
    g_PlayCallQueue._08 = 4;
    g_FieldingLogic._134 = fielder;
    if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._40 == g_GameLogic.teamFielding &&
        g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT) {
        StarMissionEvent(2, f->_178);
    }
}

void FielderCatchBall(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    InMemRunnerType* r;
    s32 i;
    s32 frames;

    if (g_Ball.ballState == BALL_STATE_HELD) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD && fielder != g_FieldingLogic._0B0) {
            FielderSetState(fielder, FIELDER_ACTION_STOP_FOR_NEW_ROLE);
        }
        f->_252 = 0;
        f->_050 = 0.0f;
        f->_194 = 0;
        f->_1E9 = 0;
        f->_1DF = 0;
        f->_205 = 0;
        f->_25E = 0;
        if (f->_1E8) {
            f->_1E8 = 2;
        }
        if (g_Ball.fielderWBallIndex >= 0 && g_Ball.catchAnimationTotalFrames) {
            g_Ball.catchAnimationTotalFrames = 0;
            g_Ball.AtBat_Contact_BallPos.x = g_Ball.fielderActionCatchCoords.x;
            g_Ball.AtBat_Contact_BallPos.y = g_Ball.fielderActionCatchCoords.y;
            g_Ball.AtBat_Contact_BallPos.z = g_Ball.fielderActionCatchCoords.z;
        }
        return;
    }

    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR || (g_Ball.framesOnGroundUntilPickedUp == 0 &&
                                            g_Ball.numberOfThrowsDuringPlay == 0 &&
                                            g_Ball.numFieldersWhoHandledBallDuringPlay == 1)) {
        if (g_Ball.fairBallInd == -1) {
            if (IsFoulGround(g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.z)) {
                g_Ball.fairBallInd = 1;
            } else {
                g_Ball.fairBallInd = 0;
            }
        }
        g_Ball.AtBat_ContactResult = BALL_RESULT_TYPE_CAUGHT;
        if (g_FieldingLogic._108) {
            g_FieldingLogic._108 = 2;
        }
    } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED) {
        if (g_Ball.ballInitialHitDoneInd == 0 &&
            IsFoulGround(g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.z)) {
            CountFoulStrike();
        } else {
            g_Ball.AtBat_ContactResult = BALL_RESULT_TYPE_FIELDED;
            if (g_FieldingLogic._108) {
                g_FieldingLogic._108 = 2;
            }
        }
        if (g_Ball.fairBallInd == -1) {
            if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL) {
                g_Ball.fairBallInd = 1;
            } else {
                g_Ball.fairBallInd = 0;
            }
        }
        if (g_Ball.ballState == BALL_STATE_HIT && g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_FOUL && g_FieldingLogic._108 == 0 &&
            g_Ball.hangtimeOfHit + 15 > g_Ball.framesSinceHit) {
            if (g_FieldingLogic._108 == 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
                QueuePlayCall(4, 0);
            }
        }
    }

    if (f->_252 == 2) {
        g_FieldingLogic._11F = 1;
    } else {
        g_FieldingLogic._11F = 0;
    }
    if (f->_1D7 == 1) {
        FielderUpdateBaseCover(fielder);
        if (g_FieldingLogic._0D0[f->_18C] == fielder && g_FieldingLogic._101[f->_18C] == 1) {
            g_Ball.baseBallAndFielderAreOn = f->_18C;
            for (i = 0; i < 4; i++) {
                r = &g_Runners[i];
                if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
                    if (f->_18C == r->baseStandingOn && r->timeStandingOnBase < 120 &&
                        (r->tagUpInd != TAG_UP_TYPE_TAGGED || r->startingBase_baseAchieved == r->baseStandingOn)) {
                        QueuePlayCall(2, 0);
                    }
                } else if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY && f->_18C == 0 && r->timeStandingOnBase < 60) {
                    QueuePlayCall(2, 0);
                }
            }
        }
    }
    g_FieldingLogic._114 = f->_259;
    if (g_FieldingLogic._115 < 0) {
        g_FieldingLogic._115 = f->_259;
    }
    if (g_Ball.numberOfThrowsDuringPlay == 0) {
        frames = framesToReach(f, f->_118, f->_11C);
        if (g_Ball.framesSinceHit - frames < lbl_3_data_49DC[38]) {
            g_FieldingLogic._133 = 1;
        }
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT && g_Ball.numberOfThrowsDuringPlay == 0) {
        if (f->_252 == 4 || f->_252 == 5) {
            creditCatch(fielder);
        } else if (f->_203) {
            if (g_Ball.AtBat_Contact_BallPos.y > f->_0F4 + lbl_3_data_4930[38]) {
                creditCatch(fielder);
            }
        } else {
            if (g_FieldingLogic._133 == 1 && f->_259) {
                creditCatch(fielder);
            }
            if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._40 == g_GameLogic.teamFielding &&
                g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT && f->_259 == 2) {
                StarMissionEvent(3, f->_178);
            }
        }
    }
    if (g_Ball.currentStarSwing == 1 || g_Ball.currentStarSwing == 2) {
        f->_1EF = (&g_hitShorts.fireballStunFrames)[g_Batter.lightFireballStunID];
    }
    if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._40 == g_GameLogic.teamFielding &&
        g_FieldingLogic._107 == 0) {
        if (g_Ball.numFieldersWhoHandledBallDuringPlay == 0) {
            StarMissionEvent(1, f->_178);
        }
        if (g_Ball.numFieldersWhoHandledBallDuringPlay != 0 && g_Ball.numberOfThrowsDuringPlay == 0) {
            StarMissionEvent(9, f->_178);
        }
        if (f->_252 == 6) {
            StarMissionEvent(4, f->_178);
        } else if (f->_252 == 5) {
            StarMissionEvent(5, f->_178);
        }
    }
    FielderSetState(fielder, FIELDER_ACTION_WITH_BALL);
    g_FieldingLogic._0B0 = -1;
    if (g_Ball.numberOfThrowsDuringPlay < 0xFE) {
        g_Ball.numberOfThrowsDuringPlay++;
    } else {
        g_Ball.numberOfThrowsDuringPlay = 0xFF;
    }
    if (g_Ball.numFieldersWhoHandledBallDuringPlay < 0xFE) {
        g_Ball.numFieldersWhoHandledBallDuringPlay++;
    } else {
        g_Ball.numFieldersWhoHandledBallDuringPlay = 0xFF;
    }
    g_Ball.AtBat_Contact_BallPos.x = f->_000;
    g_Ball.AtBat_Contact_BallPos.y = f->_004;
    g_Ball.AtBat_Contact_BallPos.z = f->_008;
    g_Ball.physicsSubstruct.velocity.x = 0.0f;
    g_Ball.physicsSubstruct.velocity.y = 0.0f;
    g_Ball.physicsSubstruct.velocity.z = 0.0f;
    g_Ball.physicsSubstruct.acceleration.x = 0.0f;
    g_Ball.physicsSubstruct.acceleration.y = 0.0f;
    g_Ball.physicsSubstruct.acceleration.z = 0.0f;
    g_Ball.ballState = BALL_STATE_HELD;
    g_Ball.fielderWBallIndex = fielder;
    g_Ball.fielderAboutToGetBall_hasBall = fielder;
    g_Ball.fielderBeingThrownTo = -1;
    g_Ball.ballIsLooseInd_unused = 0;
    g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 0;
    g_Ball.timeSinceBallPickedUp = 0;
    g_Ball.looseBall_5FrameCountdown = 0;
    g_Ball.ballPickedUpCaught.x = f->_000;
    g_Ball.ballPickedUpCaught.z = f->_008;
    g_Ball.framesOnGroundUntilPickedUp = 0;
    g_Ball.ballInitialHitDoneInd = 1;
    g_Ball.warioWaluGarlicIsActive = 0;
    g_Ball.catchAnimationTotalFrames = 0;
    g_Ball.ballIsRollingIndicator = 0;
    if (g_Ball.ballZoneWhenCaught < 0) {
        g_Ball.ballZoneWhenCaught = g_Ball.ballZoneAwayFromHome;
    }
    if (g_Ball.fielderWithBallIndexStored == -1) {
        g_Ball.fielderWithBallIndexStored = fielder;
    }
    if (g_Ball.fielderWithBallIndexStored2 == -1) {
        g_Ball.fielderWithBallIndexStored2 = fielder;
    }
    f->_252 = 0;
    f->_050 = 0.0f;
    f->_194 = 0;
    f->_1E9 = 0;
    f->_1DF = 0;
    f->_215 = 0;
    f->_265 = 0;
    if (f->_1E8) {
        f->_1E8 = 2;
    }
    g_FieldingLogic._0C4 = -1;
    g_FieldingLogic._0CC = -1;
    g_FieldingLogic._0DE = -1;
    g_FieldingLogic._0DC = g_Ball.baseBallAndFielderAreOn;
    g_FieldingLogic._0E2 = -1;
    g_FieldingLogic._0B0 = -1;
    g_FieldingLogic._0B2 = -1;
    g_FieldingLogic._0B4 = -1;
    g_FieldingLogic._12C = 0;
    g_FieldingLogic._140 = 0;
    g_FieldingLogic._142 = 0;
    g_FieldingLogic._109 = 0;
    g_Batter.invisibleBallForPeachStarHit = 0;
    g_Minigame._19C6 = f->_20D;
    if (g_FieldingLogic._143 == 1) {
        g_FieldingLogic._143 = 2;
    }
    if (g_Ball.currentStarSwing) {
        g_Ball.currentStarSwing = 0;
    }
    if (gCharInfoTable[f->_17A].set == 0x19) {
        SpawnCatchEffect();
    }
    PlaySfxPanned(0x16C, g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.y, g_Ball.AtBat_Contact_BallPos.z);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        playStadiumSound(g_d_GameSettings.StadiumID, 22);
    }
}

// .text:0x00026664 size:0x410 mapped:0x806656F8
void FielderRollBobble(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 ch = fielder;
    s32 toy;
    s32 chance;

    f->_258 = 0;
    if (g_d_GameSettings.minigamesEnabled) {
        if (fielder == 0) {
            ch = g_Minigame.minigameControlStruct.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            ch = g_Minigame.minigameControlStruct._28[fielder - 2];
        }
    }
    if (ACTIVE_TUTORIAL() || g_Ball.numFieldersWhoHandledBallDuringPlay != 0 || g_Ball.hitWallInd != 0 ||
        g_Ball.framesOnGroundUntilPickedUp >= 5) {
        return;
    }
    if (checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_SUPER_CATCH)) {
        SpawnObjEffectTask(gModelSystem._2C50[ch], FIELDING_ABILITY_SUPER_CATCH);
        playSoundEffect(0x1A8);
        return;
    }
    toy = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        toy = 1;
    }
    if (g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy) {
        if (f->_259) {
            chance = lbl_3_data_4714[toy][f->_1C8][5];
        } else if (f->_260) {
            chance = lbl_3_data_4714[toy][f->_1C8][4];
        } else if (f->_254 == 0) {
            chance = lbl_3_data_4714[toy][f->_1C8][3];
        } else {
            chance = lbl_3_data_4714[toy][f->_1C8][4];
        }
        if (fielder == 0) {
            chance *= 2;
        }
        chance *= 10;
        if (!g_d_GameSettings.exhibitionMatchInd && g_d_GameSettings.humanTeamNumber == g_GameLogic.teamFielding &&
            (g_d_GameSettings.challengeCaptainStarBought[3] || g_d_GameSettings._4F)) {
            chance *= lbl_3_data_5FC4[6];
        }
        if (RandomInt_Game(1000) < chance) {
            f->_258 = 3;
        } else {
            f->_258 = 1;
        }
    } else {
        if (f->_259) {
            chance = lbl_3_data_4714[toy][f->_1C8][2];
        } else if (f->_260) {
            chance = lbl_3_data_4714[toy][f->_1C8][1];
        } else if (f->_254 == 0) {
            chance = lbl_3_data_4714[toy][f->_1C8][0];
        } else {
            chance = lbl_3_data_4714[toy][f->_1C8][1];
        }
        chance *= 10;
        if (!g_d_GameSettings.exhibitionMatchInd && g_d_GameSettings.humanTeamNumber == g_GameLogic.teamFielding &&
            (g_d_GameSettings.challengeCaptainStarBought[3] || g_d_GameSettings._4F)) {
            chance *= lbl_3_data_5FC4[6];
        }
        if (RandomInt_Game(1000) < chance) {
            f->_258 = 2;
        } else {
            f->_258 = 0;
        }
    }
    g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy = 0;
}

// .text:0x000261E8 size:0x47C mapped:0x8066527C
void FielderStepCatchAction(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    struct _VecXYZ pos;
    s32 result;
    s16 frames = f->_24C;
    f32 n;
    f32 dy;

    if (f->_252 == 4) {
        if (f->_25C != 0) {
            n = f->_25C;
            f->_228 = (f->_128 - f->_000) / n;
            f->_230 = (f->_130 - f->_008) / n;
            dy = f->_12C;
            dy -= f->_148;
            dy /= n;
            f->_148 += dy;
            f->_25C--;
            if (f->_25C == 0) {
                PlayCharVoice(f->_17A, 0);
            }
        } else {
            n = frames;
            f->_228 = (f->_134 - f->_000) / n;
            f->_230 = (f->_13C - f->_008) / n;
            dy = f->_138;
            dy -= f->_148;
            dy /= n;
            f->_164 = dy;
            f->_148 += dy;
        }
    } else if (f->_24E <= 1) {
        f->_228 = 0.0f;
        f->_22C = 0.0f;
        f->_230 = 0.0f;
        if (f->_252 == 3 || f->_252 == 7 || f->_252 == 8) {
            if (checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_MAGICAL_CATCH) && f->_252 == 3 && f->_25B == 0) {
                f->_228 = 0.0f;
                f->_230 = 0.0f;
            } else {
                pos.x = f->_21C - f->_000;
                pos.z = f->_224 - f->_008;
                f->_228 = pos.x / f->_24C;
                f->_230 = pos.z / f->_24C;
                if (f->_252 == 7 || f->_252 == 8) {
                    f->_262 = lbl_3_data_49DC[21];
                }
            }
        }
    }
    if (checkFieldingStat(g_GameLogic.teamFielding, f->_178, FIELDING_ABILITY_MAGICAL_CATCH) || f->_265) {
        if (f->_25B == 0) {
            FielderPullBallIntoCatch(fielder);
        }
    } else {
        f->_000 += f->_228;
        f->_004 += f->_22C;
        f->_008 += f->_230;
        f->_030 = f->_228;
        f->_034 = f->_230;
        f->_050 = dolsqrtf2(f->_030 * f->_030 + f->_034 * f->_034);
    }
    result = FielderCheckWallCollision(fielder, &pos);
    if (result == 1) {
        f->_25B = 1;
        g_Ball.catchAnimationTotalFrames = 0;
    }
    if (result != 0) {
        f->_000 = f->_0D4;
        f->_008 = f->_0D8;
        f->_050 = 0.0f;
        f->_030 = 0.0f;
        f->_034 = 0.0f;
    }
    if (f->_050 > 0.0f) {
        f->_038 = f->_030 / f->_050;
        f->_03C = f->_034 / f->_050;
    } else {
        f->_03C = 0.0f;
        f->_038 = 0.0f;
    }
}

// .text:0x00025C40 size:0x5A8 mapped:0x80664CD4
void FielderPullBallIntoCatch(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    s32 ch = fielder;
    VecXYZ pos;
    VecXYZ delta;
    f32 dx;
    f32 dz;
    f32 scale;
    f32 ox;
    f32 oz;
    f32 t;

    if (g_d_GameSettings.minigamesEnabled) {
        if (fielder == 0) {
            ch = g_Minigame.minigameControlStruct.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            ch = g_Minigame.minigameControlStruct._28[fielder - 2];
        }
    }
    if (g_Ball.catchAnimationTotalFrames == 0) {
        if (f->_252 == 3) {
            if (f->_24C > lbl_3_data_49DC[26]) {
                return;
            }
            dx = f->_21C - f->_000;
            dz = f->_224 - f->_008;
            scale = 0.01f * lbl_3_data_79B4.sizes[f->_17A][4] / dolsqrtf2(dx * dx + dz * dz);
            ox = dx * scale;
            oz = dz * scale;
            g_Ball.diveCatchLocationOffset.x = f->_000 + ox;
            g_Ball.diveCatchLocationOffset.z = f->_008 + oz;
            g_Ball.diveCatchLocationOffset.y = 0.01f * lbl_3_data_79B4.sizes[f->_17A][7];
        } else {
            if (f->_24C > lbl_3_data_49DC[24]) {
                return;
            }
            dz = f->_224 - f->_008;
            dx = f->_21C - f->_000;
            scale = 0.01f * lbl_3_data_79B4.sizes[f->_17A][0] / dolsqrtf2(dx * dx + dz * dz);
            ox = dx * scale;
            oz = dz * scale;
            g_Ball.diveCatchLocationOffset.x = f->_000 + ox;
            g_Ball.diveCatchLocationOffset.z = f->_008 + oz;
            g_Ball.diveCatchLocationOffset.y = 0.01f * lbl_3_data_79B4.sizes[f->_17A][2];
        }
        g_Ball.fielderActionCatchCoords.x = g_Ball.AtBat_Contact_BallPos.x;
        g_Ball.fielderActionCatchCoords.y = g_Ball.AtBat_Contact_BallPos.y;
        g_Ball.fielderActionCatchCoords.z = g_Ball.AtBat_Contact_BallPos.z;
        g_Ball.catchAnimationTotalFrames = f->_24C;
        if (f->_265 == 0 && f->_252 == 3) {
            f->_24C = lbl_3_data_49DC[37];
            g_Ball.catchAnimationTotalFrames = lbl_3_data_49DC[37];
        }
        g_Batter.invisibleBallForPeachStarHit = 0;
    } else {
        if (f->_265) {
            getAnimRelatedCoordinates(ch, 66, &pos);
            pos.y = -pos.y;
        } else if (f->_252 == 3) {
            pos.x = g_Ball.diveCatchLocationOffset.x;
            pos.y = g_Ball.diveCatchLocationOffset.y;
            pos.z = g_Ball.diveCatchLocationOffset.z;
        } else if (f->_1C7 == 0) {
            getAnimRelatedCoordinates(ch, 79, &pos);
        } else {
            getAnimRelatedCoordinates(ch, 78, &pos);
        }
        t = (f32)f->_24C / g_Ball.catchAnimationTotalFrames;
        delta.x = g_Ball.AtBat_Contact_BallPos.x - pos.x;
        delta.y = g_Ball.AtBat_Contact_BallPos.y - pos.y;
        delta.z = g_Ball.AtBat_Contact_BallPos.z - pos.z;
        delta.x *= t;
        delta.y *= t;
        delta.z *= t;
        g_Ball.fielderActionCatchCoords.x = pos.x + delta.x;
        g_Ball.fielderActionCatchCoords.y = pos.y + delta.y;
        g_Ball.fielderActionCatchCoords.z = pos.z + delta.z;
        if (f->_24C == 1) {
            g_Ball.catchAnimationTotalFrames = 0;
        }
        g_Ball.fielderActionOccuring = 1;
    }
}

// .text:0x00025A68 size:0x1D8 mapped:0x80664AFC
void FielderUpdateDiveSlide(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    struct _VecXYZ pos;

    f->_228 *= 0.95f;
    f->_230 *= 0.95f;
    f->_030 = f->_228;
    f->_034 = f->_230;
    f->_050 = dolsqrtf2(f->_030 * f->_030 + f->_034 * f->_034);
    if (FielderCheckWallCollision(fielder, &pos)) {
        f->_000 = f->_0D4;
        f->_008 = f->_0D8;
        f->_050 = 0.0f;
        f->_030 = 0.0f;
        f->_034 = 0.0f;
    } else {
        f->_000 += f->_030;
        f->_008 += f->_034;
    }
    f->_014 = f->_000;
    f->_01C = f->_008;
    f->_1F0 = 1;
}

// .text:0x000258D8 size:0x190 mapped:0x8066496C
BOOL FielderStartDive(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (g_FieldingLogic._08C->_2 == 0) {
        return FALSE;
    }
    if (f->_25A != 0) {
        return FALSE;
    }
    FielderInitDive(fielder);
    g_FieldingLogic._08C->_2 = 0;
    return TRUE;
}

// .text:0x00025844 size:0x94 mapped:0x806648D8
void FielderStartBobbleSpin(int fielder, int arg1) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_20F == 0) {
        f->_1BC = radToShortAngle(f->_048);
        f->_20F = 1;
        f->_1B8 = 0;
        f->_1BA = lbl_3_data_49DC[arg1 + 29];
        f->_252 = 0;
        f->_203 = 0;
        f->_205 = 0;
        f->_207 = 0;
        f->_1EE = 0;
    }
}

// .text:0x00025648 size:0x1FC mapped:0x806646DC
void FielderUpdateBobbleSpin(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    struct _VecXYZ pos;
    s32 result;

    f->_1BA--;
    if (f->_1BA <= 0) {
        f->_20F = 0;
        f->_050 = 0.0f;
        f->_030 = 0.0f;
        f->_034 = 0.0f;
        return;
    }
    f->_1B8++;
    f->_1BC = NormalizeAngle(f->_1BC + lbl_3_data_49DC[32]);
    f->_050 = lbl_3_data_4930[33];
    getComponentsFromSAng(f->_1BC, &f->_038, &f->_03C);
    f->_030 = f->_038 * f->_050;
    f->_034 = f->_03C * f->_050;
    result = FielderCheckWallCollision(fielder, &pos);
    if (result != 0) {
        if (result == 2 && !(pos.x > 55.0f) && !(pos.x < -55.0f)) {
            f->_030 = pos.x - f->_000;
            f->_034 = pos.z - f->_008;
            f->_000 = pos.x;
            f->_008 = pos.z;
        } else {
            f->_050 = 0.0f;
            f->_030 = 0.0f;
            f->_034 = 0.0f;
        }
    } else {
        f->_000 += f->_030;
        f->_008 += f->_034;
    }
    f->_014 = f->_000;
    f->_01C = f->_008;
    if (g_d_GameSettings.minigamesEnabled) {
        if (g_Minigame.minigameControlStruct.cpuControlled[f->_20D] == 0) {
            RumblePlayer(g_Minigame.minigameControlStruct.characterIndex[f->_20D], 0);
        }
    } else if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0) {
        RumblePlayer(g_GameLogic.teamFielding, 0);
    }
}

// .text:0x000253A4 size:0x2A4 mapped:0x80664438
BOOL FielderStartKnockback(s32 fielder, s16 angle) {
    InMemFielderType* f = &g_Fielders[fielder];

    if (f->_207 != 0 || f->_205 != 0 || f->_25E != 0) {
        return FALSE;
    }
    f->_1C2 = angle;
    f->_210 = 1;
    f->_1BE = 0;
    f->_1C0 = lbl_3_data_49DC[33];
    f->_174 = lbl_3_data_4930[34];
    if (f->_252 == 4 || f->_252 == 5) {
        f->_174 = 0.0f;
    }
    if (f->_207 != 0) {
        f->_174 = 0.0f;
    }
    if (g_d_GameSettings.minigamesEnabled) {
        if (g_Minigame.minigameControlStruct.cpuControlled[f->_20D] == 0) {
            RumblePlayer(g_Minigame.minigameControlStruct.characterIndex[f->_20D], 2);
        }
    } else if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0) {
        RumblePlayer(g_GameLogic.teamFielding, 2);
    }
    PlayCharVoice(f->_17A, 10);
    if (g_Ball.fielderWBallIndex == fielder) {
        FielderDropBall(fielder, 1);
        g_FieldingLogic._13B = 1;
        g_FieldingLogic._111 = 0;
    }
    if (f->_252 != 0) {
        FielderCancelCatchAction(fielder);
    }
    f->_262 = 0;
    f->_203 = 0;
    f->_20F = 0;
    f->_1EE = 0;
    g_Ball.catchAnimationTotalFrames = 0;
    return TRUE;
}

// .text:0x000251E4 size:0x1C0 mapped:0x80664278
void FielderUpdateKnockback(s32 fielder) {
    InMemFielderType* f = &g_Fielders[fielder];
    struct _VecXYZ pos;
    s32 result;

    if (f->_1BE < 0x7FFE) {
        f->_1BE++;
    } else {
        f->_1BE = 0x7FFF;
    }
    f->_1C0--;
    if (f->_210 == 1) {
        if (f->_1C0 <= 0) {
            f->_210 = 2;
            f->_1BE = 0;
            f->_1C0 = lbl_3_data_49DC[34];
            return;
        }
        f->_174 *= lbl_3_data_4930[35];
        f->_050 = f->_174;
        getComponentsFromSAng(f->_1C2, &f->_038, &f->_03C);
        f->_030 = f->_038 * f->_050;
        f->_034 = f->_03C * f->_050;
        result = FielderCheckWallCollision(fielder, &pos);
        if (result != 0) {
            if (result == 2 && !(pos.x > 55.0f) && !(pos.x < -55.0f)) {
                f->_030 = pos.x - f->_000;
                f->_034 = pos.z - f->_008;
                f->_000 = pos.x;
                f->_008 = pos.z;
            } else {
                f->_050 = 0.0f;
                f->_030 = 0.0f;
                f->_034 = 0.0f;
            }
        } else {
            f->_000 += f->_030;
            f->_008 += f->_034;
        }
        f->_014 = f->_000;
        f->_01C = f->_008;
    } else if (f->_1C0 <= 0) {
        f->_210 = 0;
    }
}
