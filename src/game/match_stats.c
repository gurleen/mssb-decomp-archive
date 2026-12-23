#include "game/match_stats.h"
#include "game/pitching_state.h"
#include "game/roster_state.h"
#include "game/gameplay_tables.h"
#include "static/lineup.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/pad_input.h"
#include "game/player_constants.h"
#include "static/UnknownHomes_Static.h"
#include "game/fielder_with_ball.h"
#include "game/star_missions.h"
#include "game/game_math.h"
#include "game/hud_at_bat.h"
#include "static/save_state.h"
#include "game/game_enums.h"

extern InMemRunningLogic g_RunningLogic;

extern InMemFielderType g_Fielders[9];

extern struct {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s16 _04[2][19];
    /* 0x50 */ s16 _50[2][19];
    /* 0x9C */ s16 _9C;
    /* 0x9E */ s16 _9E;
    /* 0xA0 */ s16 _A0;
    /* 0xA2 */ u8 _A2[0xA4 - 0xA2];
    /* 0xA4 */ s16 _A4;
    /* 0xA6 */ s16 _A6;
    /* 0xA8 */ u8 _A8[2];
    /* 0xAA */ u8 _AA;
    /* 0xAB */ u8 _AB;
    /* 0xAC */ u8 _AC;
    /* 0xAD */ u8 _AD;
    /* 0xAE */ s8 _AE;
    /* 0xAF */ s8 _AF[2];
    /* 0xB1 */ s8 _B1[2];
    /* 0xB3 */ s8 _B3[2];
    /* 0xB5 */ s8 _B5[2];
    /* 0xB7 */ s8 _B7[2];
    /* 0xB9 */ u8 _B9[2];
    /* 0xBB */ u8 _BB[2];
    /* 0xBD */ u8 _BD[2];
    /* 0xBF */ u8 _BF[0xC2 - 0xBF];
    /* 0xC2 */ u8 _C2;
} g_Scores;

static inline int GetLineupPosition(int slot) {
    return g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][slot][1];
}

static inline int GetLineupPlayer(int slot) {
    return g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][slot][0];
}

// .text:0x0007C194 size:0x68 mapped:0x806BB228
BOOL ReplayCheckSkip(void) {
    if (g_Stats.playFrameCounter < 90) {
        return FALSE;
    }
    if (g_Stats.playFrameCounter > g_Stats._28 - 60) {
        return FALSE;
    }
    return FindPadPressed(1, 0x1100) != 0;
}

// .text:0x0007C190 size:0x4 mapped:0x806BB224
void fn_3_7C190(void) {
}

// .text:0x0007BC20 size:0x570 mapped:0x806BACB4
void ReplayDecideKind(void) {
    int endOfGame;
    s32 type = 0;
    int sub = 0;
    int runners;
    int diff;
    InMemRunnerType* batter;
    inMemCamera* cam;
    InMemBallType* ball = &g_Ball;
    inMemStrikes* strikes = &g_Strikes;

    if (g_GameLogic.freeFieldingPracticeInd != 0) {
        return;
    }
    if (ball->deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
        type = 2;
        if (lbl_3_common_bss_32A94._8A != 0) {
            type = 9;
        }
        if (g_Ball.homeRunClassification == 1) {
            type = 13;
        }
    } else if (g_Scores._C2 != 0) {
        if (lbl_3_common_bss_32A94._2 >= 6 && lbl_3_common_bss_32A94._2 <= 10) {
            type = 3;
            if (type == 3) {
                batter = &g_Runners[0];
                if (strikes->outs != 3 && batter->runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY &&
                    batter->runnerOnFieldOrOutOrScored != RUNNER_STATUS_SCORED_DURING_PLAY) {
                    type = 4;
                }
            }
            if (ball->fielderWithBallIndexStored2 != 6 && ball->fielderWithBallIndexStored2 != 7 &&
                ball->fielderWithBallIndexStored2 != 8) {
                sub = type;
                type = 1;
            }
            if (g_pCamera->_AC6 == 3) {
                sub = type;
                type = 1;
            }
        }
        if (lbl_3_common_bss_32A94._2 == 17) {
            if (g_Scores._A6 <= 1) {
                type = 5;
            } else if (g_Scores._A6 <= 1 && g_Scores._AC >= 3) {
                type = 5;
            }
            if (lbl_3_common_bss_32A94._8A != 0) {
                type = 11;
            }
        }
        diff = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] -
               g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0];
        if (diff > 4 || diff < -4) {
            type = 0;
        }
    } else {
        endOfGame = g_GameLogic.EventTriggers_EndOfGame;
        cam = g_pCamera;
        if (cam->_A50 >= 2) {
            if (endOfGame != 0) {
                if (cam->_A98 > 0 &&
                    (lbl_3_common_bss_32A94._2 == 18 || lbl_3_common_bss_32A94._2 == 19 || lbl_3_common_bss_32A94._2 == 26)) {
                    type = 7;
                } else if (cam->_A98 > 0 && lbl_3_common_bss_32A94._2 >= 20 && lbl_3_common_bss_32A94._2 <= 27) {
                    type = 8;
                }
            } else {
                runners = 0;
                if (g_Runners[1].rosterID != -1) {
                    runners++;
                }
                if (g_Runners[2].rosterID != -1) {
                    runners++;
                }
                if (g_Runners[3].rosterID != -1) {
                    runners++;
                }
                if (g_Scores._A6 <= 4 && runners == 3) {
                    if (cam->_A98 > 0 &&
                        (lbl_3_common_bss_32A94._2 == 18 || lbl_3_common_bss_32A94._2 == 19 || lbl_3_common_bss_32A94._2 == 26)) {
                        type = 7;
                    } else if (cam->_A98 > 0 && lbl_3_common_bss_32A94._2 >= 20 && lbl_3_common_bss_32A94._2 <= 27) {
                        type = 8;
                    }
                }
                runners = 0;
                if (g_Runners[2].rosterID != -1) {
                    runners++;
                }
                if (g_Runners[3].rosterID != -1) {
                    runners++;
                }
                if (g_Scores._A6 <= runners && runners > 0) {
                    if (cam->_A98 > 0 &&
                        (lbl_3_common_bss_32A94._2 == 18 || lbl_3_common_bss_32A94._2 == 19 || lbl_3_common_bss_32A94._2 == 26)) {
                        type = 7;
                    } else if (cam->_A98 > 0 && lbl_3_common_bss_32A94._2 >= 20 && lbl_3_common_bss_32A94._2 <= 27) {
                        type = 8;
                    }
                }
            }
        }
        if (lbl_3_common_bss_32A94._2 >= 36 && lbl_3_common_bss_32A94._2 <= 38 && cam->_A50 == 2) {
            if (g_GameLogic.EventTriggers_EndOfGame != 0) {
                type = 6;
            } else {
                runners = 0;
                if (g_Runners[1].rosterID != -1) {
                    runners++;
                }
                if (g_Runners[2].rosterID != -1) {
                    runners++;
                }
                if (g_Runners[3].rosterID != -1) {
                    runners++;
                }
                if (g_Scores._A6 <= 4 && runners == 3) {
                    type = 6;
                }
                runners = 0;
                if (g_Runners[2].rosterID != -1) {
                    runners++;
                }
                if (g_Runners[3].rosterID != -1) {
                    runners++;
                }
                if (g_Scores._A6 <= runners && runners > 0) {
                    type = 6;
                }
            }
        }
    }
    if (type == 0) {
        return;
    }
    switch (type) {
    case 2:
    case 9:
        g_Stats._3C = 2;
        break;
    case 13:
        g_Stats._3C = 13;
        break;
    case 3:
    case 10:
        g_Stats._3C = 3;
        break;
    case 4:
        g_Stats._3C = 4;
        break;
    case 5:
        g_Stats._3C = 5;
        break;
    case 6:
        g_Stats._3C = 6;
        break;
    case 7:
        g_Stats._3C = 7;
        break;
    case 8:
        g_Stats._3C = 1;
        g_Stats._3D = 0;
        break;
    case 11:
        g_Stats._3C = 11;
        break;
    default:
        g_Stats._3C = 1;
        g_Stats._3D = sub;
        break;
    }
    g_Stats._39 = 1;
}

// .text:0x0007BC0C size:0x14 mapped:0x806BACA0
void ReplayRequest(void) {
    g_Stats._39 = 1;
}

// .text:0x0007BBF8 size:0x14 mapped:0x806BAC8C
void ReplayRequestDuplicate(void) {
    g_Stats._39 = 1;
}

// .text:0x0007BBC0 size:0x38 mapped:0x806BAC54
PitcherGameStats* StatsCurrentPitcherEntry(void) {
    return &lbl_803535C8[g_GameLogic.teamFielding]
                        [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]];
}

// .text:0x0007BB74 size:0x4C mapped:0x806BAC08
PlayerGameStats* StatsCurrentBatterEntry(void) {
    return &lbl_803537E4[g_GameLogic.teamBatting]
                        [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam]
                                                                   [g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam]][0]];
}

// .text:0x0007B308 size:0x86C mapped:0x806BA39C
void StatsResetMatch(void) {
    int t;
    int i;
    LineupRecord* slot;
    int found;

    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            lbl_803537E4[t][i]._02 = 0;
            lbl_803537E4[t][i]._03 = 0;
            lbl_803537E4[t][i]._04 = 0;
            lbl_803537E4[t][i]._05 = 0;
            lbl_803537E4[t][i]._06 = 0;
            lbl_803537E4[t][i]._07 = 0;
            lbl_803537E4[t][i]._08 = 0;
            lbl_803537E4[t][i]._09 = 0;
            lbl_803537E4[t][i]._0A = 0;
            lbl_803537E4[t][i]._0B = 0;
            lbl_803537E4[t][i]._0C = 0;
            lbl_803537E4[t][i]._0D = 0;
            lbl_803537E4[t][i]._0E = 0;
            lbl_803537E4[t][i]._0F = 0;
            lbl_803537E4[t][i]._10 = 0;
            lbl_803537E4[t][i]._11 = 0;
            lbl_803537E4[t][i]._12 = 0;
            lbl_803537E4[t][i]._13 = 0;
            lbl_803537E4[t][i]._14 = 0;
            lbl_803537E4[t][i]._15 = 0;
            lbl_803537E4[t][i]._16 = 0;
            lbl_803537E4[t][i]._17 = 0;
            lbl_803537E4[t][i]._18 = 0;
            lbl_803537E4[t][i]._19 = 0;
            lbl_803537E4[t][i].positions[0] = 0;
            lbl_803537E4[t][i].positions[1] = 0;
            lbl_803537E4[t][i].positions[2] = 0;
            lbl_803537E4[t][i].positions[3] = 0;
            lbl_803537E4[t][i].positions[4] = 0;
            lbl_803537E4[t][i].positions[5] = 0;
            lbl_803537E4[t][i].positions[6] = 0;
            lbl_803537E4[t][i].positions[7] = 0;
            lbl_803537E4[t][i]._22 = 0;
            lbl_803537E4[t][i]._23 = 0;
            lbl_803537E4[t][i]._24 = 0;
            lbl_803535C8[t][i]._00 = 0;
            lbl_803535C8[t][i]._02 = 0;
            lbl_803535C8[t][i]._04 = 0;
            lbl_803535C8[t][i]._06 = 0;
            lbl_803535C8[t][i]._08 = 0;
            lbl_803535C8[t][i]._0A = 0;
            lbl_803535C8[t][i]._0C = 0;
            lbl_803535C8[t][i]._0E = 0;
            lbl_803535C8[t][i]._10 = lbl_3_data_5EDC[0];
            lbl_803535C8[t][i]._12 = 0;
            lbl_803535C8[t][i]._13 = 0;
            lbl_803535C8[t][i]._14 = 0;
            lbl_803535C8[t][i]._15 = 0;
            lbl_803535C8[t][i]._16 = 0;
            lbl_803535C8[t][i]._17 = 0;
            lbl_803535C8[t][i]._18 = 0;
            lbl_803535C8[t][i]._19 = 0;
            lbl_803535C8[t][i]._1A = 0;
            lbl_803535C8[t][i]._1B = 0;
            lbl_803535C8[t][i]._1C = 0;
            lbl_803535C8[t][i]._1D = 0;
            lbl_3_common_bss_32A38[t][i]._0 = 0;
            lbl_3_common_bss_32A38[t][i]._1 = 0;
        }
    }
    for (t = 0; t < 2; t++) {
        lbl_3_common_bss_32A94._44[t] = 1;
        lbl_3_common_bss_32A94._48[t] = 1;
        lbl_3_common_bss_32A94._4C[t] = 1;
        lbl_3_common_bss_32A94._63[t] = 1;
        lbl_3_common_bss_32A94._65[t] = 0;
        lbl_3_common_bss_32A94._50[t][1] = 0;
        lbl_3_common_bss_32A94._67[t] = 0;
        lbl_3_common_bss_32A94._58[t][0] = -1;
        for (i = 1; i <= 9L; i++) {
            lbl_3_common_bss_32A94._69[t][i] = 0;
        }
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 19L; i++) {
            lbl_80353A90.runs[t][i] = 0xFFFF;
            lbl_80353A90._54[t][i] = 0;
        }
        lbl_80353A90._F0[t] = 0;
        lbl_80353A90.mvpRosterID[t] = -1;
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 10L; i++) {
            lbl_80353A90.pitchers[t][i][0] = -1;
            lbl_80353A90.pitchers[t][i][1] = 0;
        }
        for (i = 0; i < 5; i++) {
            lbl_80353A90.catchers[t][i] = -1;
        }
    }
    for (i = 0; i < 30L; i++) {
        lbl_80353A90._A0[i] = -1;
    }
    lbl_80353A90.winningPitcher = -1;
    lbl_80353A90._F4 = -1;
    lbl_80353A90._F5 = -1;
    lbl_80353A90._F6 = 0;
    lbl_80353A90._F7 = 0;
    lbl_80353A90._F8[0] = -1;
    lbl_80353A90._F8[1] = -1;
    lbl_80353A90._FA = -1;
    lbl_80353A90._FB = -1;
    lbl_80353A90._FC = -1;
    lbl_80353A90._FD = -1;
    lbl_80353A90._FE = -1;
    lbl_80353A90._FF = -1;
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 100; i++) {
            lbl_803532A8[t][i]._0 = 0;
            lbl_803532A8[t][i]._0b = 0;
            lbl_803532A8[t][i]._2 = -1;
            lbl_803532A8[t][i]._3 = 0;
            lbl_803532A8[t][i]._1 = 0;
            lbl_803532A8[t][i]._1b = 0;
        }
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            lbl_80353260[t][i]._2 = 0;
            lbl_80353260[t][i].inning = 0;
            lbl_80353260[t][i].position = 10;
            lbl_80353260[t][i]._3b = 0;
            lbl_80353260[t][i].team = 9;
            lbl_80353260[t][i].order = 0;
        }
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            if (lbl_80354720[0][i].present == 1) {
                lbl_803537E4[0][i]._02 = 1;
            }
        }
    }
    lbl_803535C8[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_Scores._AD ^ 1][0][0]]._12 = 1;
    lbl_803535C8[g_GameLogic.teamBatting][g_GameLogic.battingOrderAndPositionMapping[g_Scores._AD][0][0]]._12 = 1;
    lbl_3_common_bss_32A94._50[0][0] = g_GameLogic.battingOrderAndPositionMapping[0][0][0];
    lbl_3_common_bss_32A94._50[1][0] = g_GameLogic.battingOrderAndPositionMapping[1][0][0];
    for (t = 0; t < 2; t++) {
        found = 0;
        for (i = 0; i < 9; i++) {
            slot = &lbl_80353260[t ^ g_GameLogic.homeTeamInd][g_GameLogic.battingOrderAndPositionMapping[t][i + 1][0]];
            slot->_2 = 1;
            slot->inning = 1;
            slot->position = g_GameLogic.battingOrderAndPositionMapping[t][i + 1][1];
            slot->_3b = 1;
            slot->team = t;
            slot->order = i + 1;
            if (g_GameLogic.battingOrderAndPositionMapping[t][i + 1][1] == 9) {
                found = 1;
            }
        }
        if (found) {
            slot = &lbl_80353260[t ^ g_GameLogic.homeTeamInd][g_GameLogic.battingOrderAndPositionMapping[t][0][0]];
            slot->_2 = 1;
            slot->inning = 1;
            slot->position = 0;
            slot->_3b = 1;
            slot->team = 9;
            slot->order = 10;
        }
    }
    lbl_3_common_bss_32A94._62 = 0;
    lbl_3_common_bss_32A94._61 = 0;
}

// .text:0x0007B130 size:0x1D8 mapped:0x806BA1C4
void StatsBeginHalfInning(void) {
    s32 i;
    int team;

    for (team = 0; team < 2; team++) {
        for (i = 0; i < 9; i++) {
            if (lbl_80354720[team][i].present == 1) {
                lbl_80353260[team][i].inning = g_Scores._00;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        lbl_3_common_bss_32A94._36[i] = 0;
    }
    lbl_3_common_bss_32A94._32 = -1;
    lbl_3_common_bss_32A94._34 = 0;
    lbl_3_common_bss_32A94._3C = 0;
    lbl_3_common_bss_32A94._60 = 1;
    lbl_3_common_bss_32A94._62 = lbl_3_common_bss_32A94._61;
    lbl_3_common_bss_32A94._61 = 0;
    lbl_3_common_bss_32A94._3E = 0;
    lbl_3_common_bss_32A94._3F = 0;
    lbl_3_common_bss_32A94._40 = 0;
    lbl_3_common_bss_32A94._41 = 0;
    lbl_3_common_bss_32A94._42 = 0;
    for (i = 0; i < 9; i++) {
        lbl_3_common_bss_32A38[g_GameLogic.teamFielding][i]._2 = -1;
        lbl_3_common_bss_32A38[g_GameLogic.teamFielding][i]._3 = -1;
        lbl_3_common_bss_32A38[g_GameLogic.teamFielding][i]._4 = -1;
    }
    lbl_3_common_bss_32A38[g_GameLogic.teamFielding]
                          [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]]._2 = 0;
}

// .text:0x0007AFE4 size:0x14C mapped:0x806BA078
void StatsBeginAtBat(void) {
    int i;
    int team = g_Scores._AD;
    int batter = g_GameLogic.currentBatterPerTeam[team];

    lbl_3_common_bss_32A94._22 = -1;
    lbl_3_common_bss_32A94._23 = 0;
    lbl_3_common_bss_32A94._24 = 0;
    lbl_3_common_bss_32A94._20 = -1;
    lbl_3_common_bss_32A94._25 = 0;
    lbl_3_common_bss_32A94._26 = 0;
    if (lbl_3_common_bss_32A94._61 < 0xFE) {
        lbl_3_common_bss_32A94._61++;
    } else {
        lbl_3_common_bss_32A94._61 = 0xFF;
    }
    if (batter == 1) {
        if (lbl_3_common_bss_32A94._61 > 1 || g_Scores._00 != 1) {
            lbl_3_common_bss_32A94._44[team]++;
        }
        StatsSnapshotBaseRunners();
    }
    for (i = 0; i < 7; i++) {
        lbl_3_common_bss_32A94._2B[i] = 0;
    }
}

// .text:0x0007AF68 size:0x7C mapped:0x806BA000
void StatsSnapshotBaseRunners(void) {
    int i;

    lbl_3_common_bss_32A94._22 = -1;
    lbl_3_common_bss_32A94._27 = 0;
    for (i = 1; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE) {
            lbl_3_common_bss_32A94._28[i - 1] = 1;
        } else {
            lbl_3_common_bss_32A94._28[i - 1] = 0;
        }
    }
}

// .text:0x0007AEEC size:0x7C mapped:0x806B9F80
void StatsSnapshotBaseRunnersDuplicate(void) {
    int i;

    lbl_3_common_bss_32A94._22 = -1;
    lbl_3_common_bss_32A94._27 = 0;
    for (i = 1; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE) {
            lbl_3_common_bss_32A94._28[i - 1] = 1;
        } else {
            lbl_3_common_bss_32A94._28[i - 1] = 0;
        }
    }
}

// .text:0x0007AEE8 size:0x4 mapped:0x806B9F7C
void fn_3_7AEE8(void) {
}

// .text:0x0007AEA8 size:0x40 mapped:0x806B9F3C
int StatsGetPlateAppearanceIndex(void) {
    return g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam] +
           (lbl_3_common_bss_32A94._44[g_GameLogic.homeTeamBattingInd_fieldingTeam] - 1) * 9 - 1;
}

// .text:0x0007AD68 size:0x140 mapped:0x806B9DFC
void StatsRecordPitcherPositions(void) {
    int i;
    int pitcher = GetLineupPlayer(0);

    if (lbl_3_common_bss_32A38[g_GameLogic.teamFielding][pitcher]._2 < 0) {
        lbl_3_common_bss_32A38[g_GameLogic.teamFielding][pitcher]._2 = 0;
    } else {
        lbl_3_common_bss_32A38[g_GameLogic.teamFielding][pitcher]._4 = 0;
    }
    for (i = 1; i < 10; i++) {
        int pos = GetLineupPosition(i);
        int id = GetLineupPlayer(i);
        if (pos > 0 && lbl_3_common_bss_32A38[g_GameLogic.teamFielding][id]._2 == 0 &&
            pos != lbl_3_common_bss_32A38[g_GameLogic.teamFielding][id]._3) {
            lbl_3_common_bss_32A38[g_GameLogic.teamFielding][id]._3 = pos;
        }
    }
}

// .text:0x0007AB78 size:0x1F0 mapped:0x806B9C0C
void StatsRecordBattery(int countAppearance) {
    int i;
    int pitcher;
    int catcher;

    if (countAppearance != 0) {
        if (g_Scores._BB[g_GameLogic.awayTeamBattingInd_battingTeam] < 0xFE) {
            g_Scores._BB[g_GameLogic.awayTeamBattingInd_battingTeam]++;
        } else {
            g_Scores._BB[g_GameLogic.awayTeamBattingInd_battingTeam] = 0xFF;
        }
    }
    pitcher = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0];
    for (i = 1; i < 10; i++) {
        if (g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1] == 1) {
            catcher = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0];
            break;
        }
    }
    if (lbl_80353A90.pitchers[g_GameLogic.teamFielding][0][0] == -1) {
        lbl_80353A90.pitchers[g_GameLogic.teamFielding][0][0] = pitcher;
        lbl_80353A90.pitchers[g_GameLogic.teamFielding][0][1] = 1;
        lbl_80353A90.catchers[g_GameLogic.teamFielding][0] = catcher;
        return;
    }
    for (i = 1; i < 10; i++) {
        if (lbl_80353A90.pitchers[g_GameLogic.teamFielding][i][0] == -1) {
            if (lbl_80353A90.pitchers[g_GameLogic.teamFielding][i - 1][0] != pitcher) {
                lbl_80353A90.pitchers[g_GameLogic.teamFielding][i][0] = pitcher;
                lbl_80353A90.pitchers[g_GameLogic.teamFielding][i][1] = g_Scores._00;
                if (lbl_3_common_bss_32A94._4C[g_GameLogic.awayTeamBattingInd_battingTeam] < 0x7FFE) {
                    lbl_3_common_bss_32A94._4C[g_GameLogic.awayTeamBattingInd_battingTeam]++;
                } else {
                    lbl_3_common_bss_32A94._4C[g_GameLogic.awayTeamBattingInd_battingTeam] = 0x7FFF;
                }
            }
            break;
        }
    }
    if (countAppearance == 0) {
        for (i = 1; i < 5; i++) {
            if (lbl_80353A90.catchers[g_GameLogic.teamFielding][i] == -1) {
                if (lbl_80353A90.catchers[g_GameLogic.teamFielding][i - 1] != catcher) {
                    lbl_80353A90.catchers[g_GameLogic.teamFielding][i] = catcher;
                }
                return;
            }
        }
    }
}

// .text:0x0007AB34 size:0x44 mapped:0x806B9BC8
void StatsCountPitch(void) {
    StatsCurrentPitcherEntry()->_0E++;
}

// .text:0x0007A154 size:0x9E0 mapped:0x806B91E8
void StatsAdjustPitcherStamina(int arg0) {
    s32 i;
    s32 runs;
    int left;
    int flag = 0;
    int lead;
    int code;
    int scored[4];
    PitcherGameStats* pitcherStats = StatsCurrentPitcherEntry();

    if (g_Stats.replayInd != 0) {
        return;
    }
    for (i = 0; i < 9; i++) {
        lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[i]._178]._02 = 1;
    }
    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE && g_Runners[i].rosterID >= 0) {
            lbl_803537E4[g_GameLogic.teamBatting][g_Runners[i].rosterID]._02 = 1;
        }
    }
    lbl_803535C8[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]]._12 = 1;
    StatsRecordBattery(0);
    if (pitcherStats->_1B < g_Pitcher.pitchSpeed) {
        pitcherStats->_1B = g_Pitcher.pitchSpeed;
    }
    if (g_FieldingLogic._107 == 0) {
        if (g_Pitcher.starPitchType != 0 || g_Pitcher.nonCaptainStarPitchTriggeredType != 0) {
            AdjustPitcherStamina(g_GameLogic.teamFielding, g_Pitcher.rosterID, lbl_3_data_5EDC[1]);
            if (lbl_803535C8[g_GameLogic.teamFielding]
                            [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]]
                                ._1D < 0xFE) {
                lbl_803535C8[g_GameLogic.teamFielding]
                            [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]]
                                ._1D++;
            } else {
                lbl_803535C8[g_GameLogic.teamFielding]
                            [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]]
                                ._1D = 0xFF;
            }
        }
        if ((g_Pitcher.strikeOutOrWalk == 2 || g_Pitcher.strikeOutOrWalk == 3) && g_RunningLogic._12 >= 4) {
            AdjustPitcherStamina(g_GameLogic.teamFielding, g_Pitcher.rosterID, lbl_3_data_5EDC[2]);
        } else if (g_Scores._C2 != 0) {
            AdjustPitcherStamina(g_GameLogic.teamFielding, g_Pitcher.rosterID, lbl_3_data_5EDC[2] * g_Scores._C2);
        }
    }
    for (i = 1; i < 10; i++) {
        if (lbl_80353260[g_GameLogic.teamFielding]
                        [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]]
                            .position == 10) {
            lbl_80353260[g_GameLogic.teamFielding]
                        [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]]
                            .position = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1];
        }
    }
    lead = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] -
           g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0];
    runs = lead - (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][g_Scores._00] - g_Scores._9E);
    if (lead >= 0 && runs <= 0) {
        flag = 1;
    }
    if (arg0 == 0) {
        if ((g_Pitcher.strikeOutOrWalk == 2 || g_Pitcher.strikeOutOrWalk == 3) && g_RunningLogic._12 >= 4 &&
            g_Runners[3].pitcherWhoLetRunnerOnBase >= 0) {
            if (lbl_803535C8[g_GameLogic.teamFielding][g_Runners[3].pitcherWhoLetRunnerOnBase]._02 < 0xFFFE) {
                lbl_803535C8[g_GameLogic.teamFielding][g_Runners[3].pitcherWhoLetRunnerOnBase]._02++;
            } else {
                lbl_803535C8[g_GameLogic.teamFielding][g_Runners[3].pitcherWhoLetRunnerOnBase]._02 = 0xFFFF;
            }
            if (g_Runners[3].runnerDidntReachOnError != 0) {
                if (lbl_803535C8[g_GameLogic.teamFielding][g_Runners[3].pitcherWhoLetRunnerOnBase]._04 < 0xFFFE) {
                    lbl_803535C8[g_GameLogic.teamFielding][g_Runners[3].pitcherWhoLetRunnerOnBase]._04++;
                } else {
                    lbl_803535C8[g_GameLogic.teamFielding][g_Runners[3].pitcherWhoLetRunnerOnBase]._04 = 0xFFFF;
                }
            }
            if (flag) {
                runs++;
                if (runs >= 0) {
                    lbl_3_common_bss_32A38[g_GameLogic.teamFielding][g_Runners[3].pitcherWhoLetRunnerOnBase]._1 = 0;
                }
            }
        }
    } else {
        left = g_Scores._9C;
        for (i = 0; i < 4; i++) {
            scored[i] = 0;
            if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY || g_Runners[i].scoredOnGRD != 0) {
                if (left <= 0) {
                    scored[i] = 1;
                } else {
                    left--;
                }
            }
        }
        if (g_Strikes.storedOuts == 2) {
            code = 0;
            if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT) {
                code = 1;
            } else {
                for (i = 0; i < 4; i++) {
                    if (g_Runners[i].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
                        code = 1;
                    }
                }
            }
            if (code) {
                for (i = 0; i < 4; i++) {
                    scored[i] = 0;
                }
            }
        }
        if (g_Strikes.storedOuts == 1) {
            code = 2;
            for (i = 0; i < 4; i++) {
                if (g_Runners[i].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
                    code--;
                }
            }
            if (code <= 0) {
                for (i = 0; i < 4; i++) {
                    scored[i] = 0;
                }
            }
        }
        for (i = 3; i >= 0; i--) {
            if (scored[i] && g_Runners[i].pitcherWhoLetRunnerOnBase >= 0) {
                if (lbl_803535C8[g_GameLogic.teamFielding][g_Runners[i].pitcherWhoLetRunnerOnBase]._02 < 0xFFFE) {
                    lbl_803535C8[g_GameLogic.teamFielding][g_Runners[i].pitcherWhoLetRunnerOnBase]._02++;
                } else {
                    lbl_803535C8[g_GameLogic.teamFielding][g_Runners[i].pitcherWhoLetRunnerOnBase]._02 = 0xFFFF;
                }
                if (g_Runners[i].runnerDidntReachOnError != 0) {
                    if (g_FieldingLogic._113 == 9) {
                        if (i == 3 && g_FieldingLogic._132 == 1 && g_Ball.landingSpotZoneAwayFromHome == 4) {
                            if (lbl_803535C8[g_GameLogic.teamFielding][g_Runners[i].pitcherWhoLetRunnerOnBase]._04 < 0xFFFE) {
                                lbl_803535C8[g_GameLogic.teamFielding][g_Runners[i].pitcherWhoLetRunnerOnBase]._04++;
                            } else {
                                lbl_803535C8[g_GameLogic.teamFielding][g_Runners[i].pitcherWhoLetRunnerOnBase]._04 = 0xFFFF;
                            }
                        }
                    } else if (lbl_803535C8[g_GameLogic.teamFielding][g_Runners[i].pitcherWhoLetRunnerOnBase]._04 < 0xFFFE) {
                        lbl_803535C8[g_GameLogic.teamFielding][g_Runners[i].pitcherWhoLetRunnerOnBase]._04++;
                    } else {
                        lbl_803535C8[g_GameLogic.teamFielding][g_Runners[i].pitcherWhoLetRunnerOnBase]._04 = 0xFFFF;
                    }
                }
                if (flag) {
                    runs++;
                    if (runs >= 0) {
                        lbl_3_common_bss_32A38[g_GameLogic.teamFielding][g_Runners[i].pitcherWhoLetRunnerOnBase]._1 = 0;
                    }
                }
            }
        }
    }
    if (lbl_3_common_bss_32A94._50[g_GameLogic.awayTeamBattingInd_battingTeam][0] !=
        g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]) {
        lbl_3_common_bss_32A94._50[g_GameLogic.awayTeamBattingInd_battingTeam][0] =
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0];
        lbl_3_common_bss_32A94._50[g_GameLogic.awayTeamBattingInd_battingTeam][1] = 0;
        lbl_3_common_bss_32A94._34 = 0;
    }
    code = g_Strikes.balls + g_Strikes.strikes * 16;
    for (i = 0; i < 7; i++) {
        if (lbl_3_common_bss_32A94._2B[i] == 0) {
            if (i <= 0 || lbl_3_common_bss_32A94._2B[i - 1] != code) {
                lbl_3_common_bss_32A94._2B[i] = code;
            }
            break;
        }
    }
    if (lbl_3_common_bss_32A94._34 < 0x7FFE) {
        lbl_3_common_bss_32A94._34++;
    } else {
        lbl_3_common_bss_32A94._34 = 0x7FFF;
    }
    RecordScoringMilestones();
    if (!g_d_GameSettings.exhibitionMatchInd) {
        StarMissionCheckPitchEvents();
    }
}

// .text:0x00079EF4 size:0x260 mapped:0x806B8F88
void StatsUpdatePitcherDecisions(void) {
    int lead;
    int i;
    int n;

    lead = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] -
           g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0];
    if (lead > 0 && lead <= g_Scores._9C) {
        g_Scores._AE = g_Scores._00;
    }
    if (lead >= 0) {
        g_Scores._B5[g_GameLogic.homeTeamBattingInd_fieldingTeam] = -1;
    }
    if (lead <= g_Scores._9C && lead > 0) {
        if (g_Scores._9C == 1) {
            for (i = 0; i < 4; i++) {
                if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                    g_Scores._B5[g_GameLogic.awayTeamBattingInd_battingTeam] = g_Runners[i].pitcherWhoLetRunnerOnBase;
                    break;
                }
            }
        } else {
            n = g_Scores._9C;
            for (i = 3; i >= 0; i--) {
                if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                    if (lead == n) {
                        g_Scores._B5[g_GameLogic.awayTeamBattingInd_battingTeam] =
                            g_Runners[i].pitcherWhoLetRunnerOnBase;
                        break;
                    }
                    n--;
                }
            }
        }
    }
    if (lead >= 0) {
        g_Scores._B3[g_GameLogic.awayTeamBattingInd_battingTeam] = -1;
        if (g_Scores._B9[g_GameLogic.awayTeamBattingInd_battingTeam] == 1) {
            if (g_Scores._BB[g_GameLogic.homeTeamBattingInd_fieldingTeam] == 1) {
                g_Scores._B9[g_GameLogic.awayTeamBattingInd_battingTeam] = 0;
            } else {
                g_Scores._B9[g_GameLogic.awayTeamBattingInd_battingTeam] = 2;
            }
        }
    }
    if (lead <= g_Scores._9C && lead > 0) {
        g_Scores._B3[g_GameLogic.homeTeamBattingInd_fieldingTeam] = g_Scores._B1[g_GameLogic.homeTeamBattingInd_fieldingTeam];
        g_Scores._BD[g_GameLogic.homeTeamBattingInd_fieldingTeam] = g_Scores._BB[g_GameLogic.homeTeamBattingInd_fieldingTeam];
        if (g_Scores._B9[g_GameLogic.homeTeamBattingInd_fieldingTeam] == 0) {
            if (g_Scores._BB[g_GameLogic.homeTeamBattingInd_fieldingTeam] == 1) {
                g_Scores._B9[g_GameLogic.homeTeamBattingInd_fieldingTeam] = 1;
            } else {
                g_Scores._B9[g_GameLogic.homeTeamBattingInd_fieldingTeam] = 2;
            }
        } else if (g_Scores._B9[g_GameLogic.homeTeamBattingInd_fieldingTeam] == 1 &&
                   g_Scores._BB[g_GameLogic.homeTeamBattingInd_fieldingTeam] > 1) {
            g_Scores._B9[g_GameLogic.homeTeamBattingInd_fieldingTeam] = 2;
        }
    }
    if (lead >= 0) {
        lbl_3_common_bss_32A38[g_GameLogic.teamFielding]
                              [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]]._1 = 0;
    }
}

// .text:0x00079DD4 size:0x120 mapped:0x806B8E68
void StatsCheckSaveSituation(void) {
    int lead;
    int runners;
    int pitcher;
    int i;

    lead = g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0] -
           g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0];
    g_Scores._B7[g_GameLogic.awayTeamBattingInd_battingTeam] = -1;
    if (lead <= 0) {
        return;
    }
    if (g_Scores._00 + 2 < g_Scores._AA || (g_Scores._00 + 2 == g_Scores._AA && g_Strikes.outs == 0)) {
        goto save;
    }
    if (lead <= 3 && (g_Scores._00 < g_Scores._AA || (g_Scores._00 >= g_Scores._AA && g_Strikes.outs == 0))) {
        goto save;
    }
    runners = 0;
    for (i = 1; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            runners++;
        }
    }
    if (lead > runners + 2) {
        return;
    }
save:
    pitcher = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0];
    g_Scores._B7[g_GameLogic.awayTeamBattingInd_battingTeam] = pitcher;
    lbl_3_common_bss_32A38[g_GameLogic.teamFielding][pitcher]._1 = 1;
}

// .text:0x00079ACC size:0x308 mapped:0x806B8B60
void StatsUpdateLivePlay(void) {
    if (lbl_3_common_bss_32A94._22 == -1) {
        StatsJudgeBatterHit();
    } else if (lbl_3_common_bss_32A94._22 >= 1) {
        StatsUpdateHitBases();
    }
    if (lbl_3_common_bss_32A94._22 == 1 && lbl_3_common_bss_32A94._20 == 0 &&
        g_Strikes.allForcedRunnersReachedTheirBaseInd == 0 &&
        (g_FieldingLogic._113 == 0 || g_Ball.lineDriveThroughPitcherInd != 0 || g_FieldingLogic._121 >= 0)) {
        g_Strikes.allForcedRunnersReachedTheirBaseInd = 1;
    }
    if (g_Ball.maybeBuntInd != 0) {
        StatsJudgeSacrificeBunt();
    } else {
        StatsJudgeSacrificeFly();
    }
    StatsTrackDoublePlay();
    StatsResolveFieldersChoice();
    StatsJudgeErrors();
    if ((g_Batter.captainStarSwingActivated != 0 || g_Batter.nonCaptainStarSwingActivated != 0 ||
         g_Batter.moonShotInd != 0) &&
        g_Ball.framesSinceHit == 1) {
        if (lbl_803537E4[g_GameLogic.teamBatting][g_Batter.rosterID]._24 < 0xFE) {
            lbl_803537E4[g_GameLogic.teamBatting][g_Batter.rosterID]._24++;
        } else {
            lbl_803537E4[g_GameLogic.teamBatting][g_Batter.rosterID]._24 = 0xFF;
        }
    }
}

// .text:0x00079A00 size:0xCC mapped:0x806B8A94
void StatsTrackDoublePlay(void) {
    s16 forceOut;

    if (lbl_3_common_bss_32A94._25 == -1) {
        return;
    }
    if (lbl_3_common_bss_32A94._25 == 0 && g_Strikes.runnerIndexForEachOutThisPitch[0] >= 0) {
        if (g_Runners[g_Strikes.runnerIndexForEachOutThisPitch[0]].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
            lbl_3_common_bss_32A94._25 = 1;
        } else {
            lbl_3_common_bss_32A94._25 = -1;
        }
    }
    if (lbl_3_common_bss_32A94._25 == 1 && g_Strikes.runnerIndexForEachOutThisPitch[1] >= 0) {
        forceOut = g_Runners[g_Strikes.runnerIndexForEachOutThisPitch[1]].forceOutCd;
        if (forceOut == 2) {
            lbl_3_common_bss_32A94._25 = 2;
        } else if (forceOut == -1) {
            lbl_3_common_bss_32A94._25 = 3;
        } else {
            lbl_3_common_bss_32A94._25 = -1;
        }
    }
}

// .text:0x0007976C size:0x294 mapped:0x806B8800
void StatsJudgeBatterHit(void) {
    int i;
    int force = 0;
    int result = -1;

    if (g_FieldingLogic._107 != 0) {
        lbl_3_common_bss_32A94._22 = 0;
        return;
    }
    if (g_Ball.ballInitialHitDoneInd != 0 && g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR && g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_FOUL) {
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT || g_FieldingLogic._108 == 2) {
            result = 0;
        } else if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN || g_Ball.deadBallReason == DEAD_BALL_REASON_GROUND_RULE_DOUBLE) {
            result = 1;
        } else {
            for (i = 0; i < 4; i++) {
                if (g_Runners[i].forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
                    force = 1;
                }
                if (g_Runners[i].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
                    force = 2;
                }
            }
            if (force == 2) {
                result = 0;
            } else if (force == 0) {
                if (lbl_3_common_bss_32A94._27 == 2 && g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
                    result = 1;
                }
                if (g_Ball.fielderWithBallIndexStored2 >= 0 && g_Ball.fielderWithBallIndexStored2 <= 5 &&
                    g_Ball.ballZoneWhenCaught <= 1 && result == 1) {
                    for (i = 1; i < 4; i++) {
                        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
                            result = 0;
                            goto end;
                        }
                    }
                    for (i = 1; i < 4; i++) {
                        if (g_Runners[i].runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE && g_Runners[i].baseStandingOn < 0 &&
                            g_Runners[i].runnerOnFieldOrOutOrScored != RUNNER_STATUS_SCORED_DURING_PLAY &&
                            g_Runners[i].currentBase <= g_Runners[i].startingBase_baseAchieved) {
                            break;
                        }
                    }
                    if (i < 4) {
                        result = -1;
                    }
                }
            }
        }
    }
end:
    lbl_3_common_bss_32A94._22 = result;
}

// .text:0x000795A8 size:0x1C4 mapped:0x806B863C
void StatsUpdateHitBases(void) {
    int base;

    if (lbl_3_common_bss_32A94._23 > 0) {
        return;
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
        lbl_3_common_bss_32A94._23 = lbl_3_common_bss_32A94._22 = 4;
        return;
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_GROUND_RULE_DOUBLE) {
        lbl_3_common_bss_32A94._23 = lbl_3_common_bss_32A94._22 = 2;
        return;
    }
    if (g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
        lbl_3_common_bss_32A94._23 = lbl_3_common_bss_32A94._22 = 4;
        return;
    }
    if (g_Ball.ballZoneAwayFromHome <= 1 && g_Ball.ballState != BALL_STATE_HIT) {
        if (g_Runners[0].currentBase == 0) {
            base = 1;
        } else if (g_Runners[0].percentTowardsNextBase < 0.3f) {
            if (g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY && g_Runners[0].percentTowardsNextBase == 0.0f) {
                base = g_Runners[0].currentBase - 1;
            } else {
                base = g_Runners[0].currentBase;
            }
        } else {
            base = g_Runners[0].nextBase;
        }
        lbl_3_common_bss_32A94._23 = -base;
    }
    if (g_Runners[0].currentBase == -lbl_3_common_bss_32A94._23 && lbl_3_common_bss_32A94._23 != 0) {
        lbl_3_common_bss_32A94._23 *= -1;
        if ((s8)g_Runners[0].baseOfFailedBodyCheck == lbl_3_common_bss_32A94._23) {
            lbl_3_common_bss_32A94._23--;
        }
        lbl_3_common_bss_32A94._22 = lbl_3_common_bss_32A94._23;
        return;
    }
    if (g_Runners[0].currentBase - 1 == -lbl_3_common_bss_32A94._23 && lbl_3_common_bss_32A94._23 != 0) {
        if ((s8)g_Runners[0].baseOfFailedBodyCheck == (1 - lbl_3_common_bss_32A94._23) % 4) {
            lbl_3_common_bss_32A94._22 = lbl_3_common_bss_32A94._23 *= -1;
            return;
        }
    }
    if (g_Runners[0].currentBase != 0) {
        lbl_3_common_bss_32A94._22 = g_Runners[0].currentBase;
    }
}

// .text:0x00079414 size:0x194 mapped:0x806B84A8
void StatsJudgeSacrificeBunt(void) {
    int count;
    int forced;
    int i;
    InMemRunnerType* runner;

    if (g_Ball.maybebuntOn2Strikes != 0) {
        lbl_3_common_bss_32A94._24 = 14;
        return;
    }
    if (g_Strikes.storedOuts < 2 && g_RunningLogic._12 > 1) {
        if (lbl_3_common_bss_32A94._24 == 0 &&
            (g_Ball.ballState == BALL_STATE_HELD || g_Ball.ballState == BALL_STATE_THROWN || g_FieldingLogic._0CC >= 0 || g_FieldingLogic._0E8 >= 0)) {
            lbl_3_common_bss_32A94._24 = 12;
        }
        if (lbl_3_common_bss_32A94._24 == 12 || lbl_3_common_bss_32A94._24 == 15) {
            count = 0;
            forced = 0;
            for (i = 1; i < 4; i++) {
                if (g_Runners[i].forceOutCd != FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) {
                    forced++;
                }
            }
            for (i = 1; i < 4; i++) {
                runner = &g_Runners[i];
                if (runner->currentBase > runner->startingBase_baseAchieved || runner->runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                    if (runner->currentBase == 4 && runner->startingBase_baseAchieved == 3 &&
                        runner->runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
                        lbl_3_common_bss_32A94._24 = 13;
                        break;
                    }
                    if (runner->forceOutCd == FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) {
                        count++;
                    }
                } else if (runner->runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
                    lbl_3_common_bss_32A94._24 = 13;
                    break;
                }
            }
            if (count != 0 && forced == 0) {
                lbl_3_common_bss_32A94._24 = 11;
            }
        }
    }
}

// .text:0x00079338 size:0xDC mapped:0x806B83CC
void StatsJudgeSacrificeFly(void) {
    int i;

    if (g_Strikes.storedOuts != 2 && g_Strikes.outs < 3) {
        if (lbl_3_common_bss_32A94._24 == 0) {
            if ((g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT || g_FieldingLogic._113 == 1) && g_Ball.landingSpotZoneAwayFromHome >= 2) {
                lbl_3_common_bss_32A94._24 = 2;
            }
        } else if (lbl_3_common_bss_32A94._24 == 2 && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT) {
            for (i = 1; i < 4; i++) {
                if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                    lbl_3_common_bss_32A94._24 = 1;
                }
            }
        }
    }
}

// .text:0x00079040 size:0x2F8 mapped:0x806B80D4
void StatsCheckThrowForFieldersChoice(void) {
    s32 out0;
    s32 out1;
    int frames;

    if (lbl_3_common_bss_32A94._20 != -1) {
        return;
    }
    if (g_Ball.fielderWBallIndex > 5) {
        lbl_3_common_bss_32A94._20 = 0;
        return;
    }
    if (g_Runners[0].runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD || g_Runners[0].currentBase != 0) {
        lbl_3_common_bss_32A94._20 = 0;
        return;
    }
    if (g_FieldingLogic._0C4 == 1) {
        lbl_3_common_bss_32A94._20 = 0;
        return;
    }
    frames = AiEstimateThrowOut(0, 1, &out0, &out1) + 10;
    if (g_Fielders[g_Ball.fielderWBallIndex]._1E0 != 0) {
        frames += 20;
    }
    if (frames >= 0) {
        lbl_3_common_bss_32A94._20 = 0;
        return;
    }
    lbl_3_common_bss_32A94._20 = 5;
    if (g_FieldingLogic._0C4 == 0) {
        if (g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            lbl_3_common_bss_32A94._20 = 3;
        }
        if (g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY && g_Runners[3].timeStandingOnBase < 60) {
            lbl_3_common_bss_32A94._20 = 3;
        }
        if (g_Runners[2].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[2].currentBase == 3 &&
            lbl_3_common_bss_32A94._20 == 3) {
            lbl_3_common_bss_32A94._20 = 23;
        }
    } else if (g_FieldingLogic._0C4 == 3) {
        if (g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[1].currentBase == 2) {
            if (g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[2].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
                lbl_3_common_bss_32A94._20 = 123;
            } else if (g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
                lbl_3_common_bss_32A94._20 = 13;
            } else if (g_Runners[2].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
                lbl_3_common_bss_32A94._20 = 12;
            } else {
                lbl_3_common_bss_32A94._20 = 1;
            }
        } else if (g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[2].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            lbl_3_common_bss_32A94._20 = 23;
        } else if (g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            lbl_3_common_bss_32A94._20 = 3;
        } else if (g_Runners[2].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            lbl_3_common_bss_32A94._20 = 2;
        }
    } else if (g_FieldingLogic._0C4 == 2) {
        if (g_Runners[2].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            lbl_3_common_bss_32A94._20 = 12;
        } else if (g_Runners[2].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            lbl_3_common_bss_32A94._20 = 2;
        } else if (g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            lbl_3_common_bss_32A94._20 = 1;
        }
    }
    if (lbl_3_common_bss_32A94._20 == 5) {
        g_FieldingLogic._0EA = g_Ball.fielderWBallIndex;
    }
}

// .text:0x00078AC4 size:0x57C mapped:0x806B7B58
void StatsResolveFieldersChoice(void) {
    s32 state = lbl_3_common_bss_32A94._20;
    BOOL batterSafe = FALSE;
    int i;
    u8 status;

    if (lbl_3_common_bss_32A94._27 == 0 && g_Ball.ballState == BALL_STATE_HELD) {
        lbl_3_common_bss_32A94._27 = 2;
        if ((g_Runners[0].forceOutCd != FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE || g_Runners[0].runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD) &&
            g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_CAUGHT && g_Ball.ballZoneAwayFromHome < 2 &&
            EstimateTravelFrames(g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.z, g_BaseCoords[1].x,
                       g_BaseCoords[1].z) + 75 < g_Runners[0].framesToNextBase) {
            lbl_3_common_bss_32A94._27 = 1;
        }
    } else if (lbl_3_common_bss_32A94._27 == 0 && g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR && g_Ball.ballState != BALL_STATE_HELD &&
               g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[0].currentBase >= 1) {
        lbl_3_common_bss_32A94._27 = 2;
    }
    if (lbl_3_common_bss_32A94._27 == 1) {
        for (i = 1; i < 4; i++) {
            if (g_Runners[i].baseStandingOn >= 0 || g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                lbl_3_common_bss_32A94._28[i - 1] = 2;
            }
        }
        for (i = 0; i < 3; i++) {
            if (lbl_3_common_bss_32A94._28[i] == 1) {
                break;
            }
        }
        if (i >= 3) {
            lbl_3_common_bss_32A94._27 = 2;
        }
    }
    if (g_Runners[0].forceOutCd == FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE && g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
        batterSafe = TRUE;
    }
    if (state == 5) {
        if (batterSafe) {
            g_FieldingLogic._113 = 9;
            lbl_3_common_bss_32A94._20 = 0;
            g_Runners[0].runnerDidntReachOnError = 0;
            g_FieldingLogic._132 = 3;
        }
        for (i = 0; i < 4; i++) {
            if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY && g_Runners[i].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
                lbl_3_common_bss_32A94._20 = 0;
                break;
            }
        }
        return;
    }

    if (g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY && g_Runners[0].currentBase == 0) {
        lbl_3_common_bss_32A94._20 = 0;
        return;
    }
    if (state == -1 || state == 0 || state == 4) {
        if (state == -1 && g_Runners[0].currentBase >= 1 &&
            (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED || g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FIELDED)) {
            lbl_3_common_bss_32A94._20 = 0;
        }
        if (lbl_3_common_bss_32A94._20 == 4 && g_Strikes.allForcedRunnersReachedTheirBaseInd == 0 &&
            g_Runners[0].forceOutCd == FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) {
            g_Strikes.allForcedRunnersReachedTheirBaseInd = 3;
        }
    } else if (state >= 100) {
        if (g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY || g_Runners[2].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY ||
            g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
            lbl_3_common_bss_32A94._20 = 0;
            return;
        }
        if (g_Runners[1].baseStandingOn >= 0 && g_Runners[1].runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY) {
            lbl_3_common_bss_32A94._20 = 23;
            return;
        }
        if (g_Runners[2].baseStandingOn >= 0 && g_Runners[2].runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY) {
            lbl_3_common_bss_32A94._20 = 13;
            return;
        }
        if (g_Runners[3].baseStandingOn >= 0 && g_Runners[3].runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY) {
            lbl_3_common_bss_32A94._20 = 12;
        }
    } else if (state >= 10) {
        if (g_Runners[state / 10].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY ||
            g_Runners[state % 10].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
            lbl_3_common_bss_32A94._20 = 0;
            return;
        }
        if (g_Runners[state / 10].baseStandingOn >= 0 && g_Runners[state / 10].runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY) {
            lbl_3_common_bss_32A94._20 = state % 10;
            return;
        }
        if (g_Runners[state % 10].baseStandingOn >= 0 && g_Runners[state % 10].runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY) {
            lbl_3_common_bss_32A94._20 = state / 10;
        }
    } else {
        status = g_Runners[state].runnerOnFieldOrOutOrScored;
        if (status == 2) {
            lbl_3_common_bss_32A94._20 = 0;
        }
        if (((g_Runners[state].baseStandingOn >= 0 && status == 1) || status == 3) && batterSafe) {
            lbl_3_common_bss_32A94._20 = 4;
        }
    }
}

// .text:0x00078730 size:0x394 mapped:0x806B77C4
void StatsJudgeErrors(void) {
    int i;
    int idx;

    if (g_FieldingLogic._107 != 0) {
        if (g_FieldingLogic._127 != 0) {
            return;
        }
        if (g_FieldingLogic._126 < 0 && g_Ball.framesSinceHit > 160) {
            g_FieldingLogic._127 = -1;
            return;
        }
        if (g_FieldingLogic._107 == 1 && g_FieldingLogic._126 >= 0) {
            if (g_FieldingLogic._126 <= 3) {
                if (g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt == 1) {
                    g_FieldingLogic._126 += 4;
                }
            } else if (g_FieldingLogic._126 <= 7) {
                idx = g_FieldingLogic._126 - 4;
                if (g_Runners[idx].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                    g_FieldingLogic._127 = 1;
                    return;
                }
                if (g_Runners[idx].baseStandingOn >= idx + 1) {
                    g_FieldingLogic._127 = 1;
                    return;
                }
            }
        }
        if (g_FieldingLogic._107 == 2 && g_FieldingLogic._126 >= 0) {
            if (g_FieldingLogic._126 <= 3) {
                if (g_FieldingLogic._126 == 3) {
                    g_FieldingLogic._127 = -1;
                    return;
                }
                if (g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt == 1) {
                    g_FieldingLogic._126 += 4;
                }
            } else if (g_FieldingLogic._126 <= 7) {
                idx = g_FieldingLogic._126 - 4;
                if (g_Runners[idx].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                    g_FieldingLogic._127 = 2;
                    return;
                }
                if (g_Runners[idx].baseStandingOn >= idx + 2) {
                    g_FieldingLogic._127 = 2;
                    return;
                }
            }
        }
        return;
    } else {
        if (g_FieldingLogic._113 == 9 && g_Runners[0].currentBase >= 1) {
            g_Strikes.allForcedRunnersReachedTheirBaseInd = 2;
            return;
        }
        if ((g_FieldingLogic._113 == 1 || g_FieldingLogic._113 == 2) && g_Ball.lineDriveThroughPitcherInd == 0 &&
            g_FieldingLogic._121 < 0 && g_FieldingLogic._129 == 0 && g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR &&
            g_Ball.deadBallReason == DEAD_BALL_REASON_NONE) {
            if ((g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD && g_Runners[0].fractionalBasesRan >= 1.0f) ||
                g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                if (g_FieldingLogic._113 == 1) {
                    g_FieldingLogic._132 = 1;
                } else {
                    g_FieldingLogic._132 = 2;
                }
                g_FieldingLogic._113 = 9;
                g_Runners[0].runnerDidntReachOnError = 0;
            }
            if (g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY &&
                (g_Runners[0].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE || g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT)) {
                g_FieldingLogic._113 = 0;
            }
        }
        if (g_FieldingLogic._113 >= 3 && g_FieldingLogic._113 <= 7) {
            if ((g_Runners[g_FieldingLogic._113 - 3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD &&
                 g_Runners[g_FieldingLogic._113 - 3].baseStandingOn >= 0 &&
                 g_Runners[g_FieldingLogic._113 - 3].forceOutCd <= 0) ||
                g_Runners[g_FieldingLogic._113 - 3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                g_FieldingLogic._113 = 9;
                g_Runners[0].runnerDidntReachOnError = 0;
                g_FieldingLogic._132 = 3;
            }
            if (g_Runners[g_FieldingLogic._113 - 3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
                g_FieldingLogic._113 = 0;
            }
        }
        if (g_FieldingLogic._113 == 9 && g_Strikes.storedOuts == 2) {
            for (i = 0; i < 4; i++) {
                g_Runners[i].runnerDidntReachOnError = 0;
            }
        }
    }
}

// .text:0x00078574 size:0x1BC mapped:0x806B7608
void StatsMarkThrowForError(s32 fielder) {
    BOOL beatRunner = FALSE;
    int frames;
    int base;

    if (g_FieldingLogic._126 == -1) {
        if (g_FieldingLogic._107 == 1) {
            if (g_Runners[g_FieldingLogic._0C4].runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD) {
                g_FieldingLogic._127 = -1;
                return;
            }
            g_FieldingLogic._126 = g_FieldingLogic._0C4;
        }
        if (g_FieldingLogic._107 == 2) {
            base = (g_FieldingLogic._0C4 + 3) & 3;
            if (g_Runners[base].runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD) {
                g_FieldingLogic._127 = -1;
                return;
            }
            g_FieldingLogic._126 = base;
        }
    }
    if (g_FieldingLogic._107 != 0 || g_Ball.numberOfThrowsDuringPlay > 1 || g_FieldingLogic._0C4 < 0 ||
        g_FieldingLogic._0C4 > 3) {
        return;
    }
    if (g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_CAUGHT && lbl_3_common_bss_32A94._22 < 1 && g_Ball.ballZoneAwayFromHome < 2 &&
        g_Strikes.outs <= g_Strikes.storedOuts) {
        base = (g_FieldingLogic._0C4 + 3) & 3;
        if (g_Runners[base].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            frames = g_Ball.framesUntilThrowReachesDest + 15;
            if (g_Runners[base].forceOutCd == FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) {
                if (g_FieldingLogic._0C4 != g_Runners[base].baseRunningTowards) {
                    return;
                }
                if (g_FieldingLogic._0C4 == g_Runners[base].currentBase) {
                    return;
                }
                frames += 30;
            }
            if (frames < g_Runners[base].framesToNextBase) {
                beatRunner = TRUE;
            }
            if (beatRunner) {
                g_FieldingLogic._0EA = fielder;
                g_FieldingLogic._113 = base + 3;
            }
        }
    }
}

// .text:0x00077914 size:0xC60 mapped:0x806B69A8
void StatsFinishAtBat(void) {
    s32 pitcher = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0];
    s16 result = 0;
    s16 fielder = -1;
    s32 streak = 0;
    PitcherGameStats* pitcherStats = &lbl_803535C8[g_GameLogic.teamFielding][pitcher];
    int i;
    int j;

    if (g_Stats.replayInd != 0) {
        return;
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL && g_Ball.maybebuntOn2Strikes == 0) {
        return;
    }
    if (g_FieldingLogic._107 != 0 && g_FieldingLogic._107 != 4) {
        StatsRecordStealsAndRuns();
        lbl_80353A90.runs[g_GameLogic.teamBatting][g_Scores._00] =
            g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][g_Scores._00];
        lbl_80353A90.runs[g_GameLogic.teamBatting][0] = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0];
        lbl_80353A90._54[g_GameLogic.teamBatting][g_Scores._00] =
            g_Scores._50[g_GameLogic.homeTeamBattingInd_fieldingTeam][g_Scores._00];
        lbl_80353A90._54[g_GameLogic.teamBatting][0] = g_Scores._50[g_GameLogic.homeTeamBattingInd_fieldingTeam][0];
        lbl_80353A90._F0[g_GameLogic.teamBatting] = g_Scores._A8[g_GameLogic.homeTeamBattingInd_fieldingTeam];
        lbl_80353A90._F0[g_GameLogic.teamFielding] = g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam];
        if (g_FieldingLogic._107 == 2) {
            if (g_FieldingLogic._126 != 0) {
                if (lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[1]._178]._16 < 0xFE) {
                    lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[1]._178]._16++;
                } else {
                    lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[1]._178]._16 = 0xFF;
                }
            }
            if (g_FieldingLogic._127 == 2) {
                if (g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam] < 0xFE) {
                    g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam]++;
                } else {
                    g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam] = 0xFF;
                }
                if (lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[1]._178]._15 < 0xFE) {
                    lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[1]._178]._15++;
                } else {
                    lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[1]._178]._15 = 0xFF;
                }
            }
        }
        if (g_FieldingLogic._107 == 1) {
            if (g_FieldingLogic._126 != 0) {
                if (lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[0]._178]._16 < 0xFE) {
                    lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[0]._178]._16++;
                } else {
                    lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[0]._178]._16 = 0xFF;
                }
            }
            if (g_FieldingLogic._127 == 2) {
                if (g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam] < 0xFE) {
                    g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam]++;
                } else {
                    g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam] = 0xFF;
                }
                if (lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[0]._178]._15 < 0xFE) {
                    lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[0]._178]._15++;
                } else {
                    lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[0]._178]._15 = 0xFF;
                }
            }
        }
        if (g_Pitcher.strikeOutOrWalk != 1 && g_Pitcher.strikeOutOrWalk != 2) {
            if (g_Strikes.outs > g_Strikes.storedOuts) {
                if (pitcherStats->_1A < 0xFF - g_Strikes.outs - g_Strikes.storedOuts) {
                    pitcherStats->_1A += g_Strikes.outs - g_Strikes.storedOuts;
                } else {
                    pitcherStats->_1A = 0xFF;
                }
                if (g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0] >
                    g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0]) {
                    lbl_3_common_bss_32A38[g_GameLogic.awayTeamBattingInd_battingTeam][pitcher]._0 +=
                        g_Strikes.outs - g_Strikes.storedOuts;
                }
            }
            lbl_3_common_bss_32A94._26 = 0;
            goto positions;
        }
    }
    if (g_Pitcher.strikeOutOrWalk == 1 || lbl_3_common_bss_32A94._24 == 14) {
        result = 1;
        if (lbl_3_common_bss_32A94._65[g_GameLogic.awayTeamBattingInd_battingTeam] < 0xFE) {
            lbl_3_common_bss_32A94._65[g_GameLogic.awayTeamBattingInd_battingTeam]++;
        } else {
            lbl_3_common_bss_32A94._65[g_GameLogic.awayTeamBattingInd_battingTeam] = 0xFF;
        }
    } else {
        lbl_3_common_bss_32A94._65[g_GameLogic.awayTeamBattingInd_battingTeam] = 0;
        if (g_Pitcher.strikeOutOrWalk == 2) {
            result = 2;
            if (lbl_3_common_bss_32A94._40 < 0xFE) {
                lbl_3_common_bss_32A94._40++;
            } else {
                lbl_3_common_bss_32A94._40 = 0xFF;
            }
            if (lbl_3_common_bss_32A94._42 < 0xFE) {
                lbl_3_common_bss_32A94._42++;
            } else {
                lbl_3_common_bss_32A94._42 = 0xFF;
            }
        } else {
            lbl_3_common_bss_32A94._40 = 0;
            if (g_Pitcher.strikeOutOrWalk == 3) {
                result = 3;
                if (lbl_3_common_bss_32A94._41 < 0xFE) {
                    lbl_3_common_bss_32A94._41++;
                } else {
                    lbl_3_common_bss_32A94._41 = 0xFF;
                }
                if (lbl_3_common_bss_32A94._42 < 0xFE) {
                    lbl_3_common_bss_32A94._42++;
                } else {
                    lbl_3_common_bss_32A94._42 = 0xFF;
                }
            } else {
                lbl_3_common_bss_32A94._41 = 0;
                lbl_3_common_bss_32A94._42 = 0;
                if (g_Ball.fielderWithBallIndexStored2 == -1) {
                    if (g_Ball.fielderWithBallIndexStored >= 0) {
                        g_Ball.fielderWithBallIndexStored2 = g_Ball.fielderWithBallIndexStored;
                    } else if (g_Ball.ballZoneAwayFromHome >= 2) {
                        if (g_Ball.ballAngleFromHome < 0x340) {
                            g_Ball.fielderWithBallIndexStored2 = g_Ball.fielderWithBallIndexStored = 8;
                        } else if (g_Ball.ballAngleFromHome < 0x4C0) {
                            g_Ball.fielderWithBallIndexStored2 = g_Ball.fielderWithBallIndexStored = 7;
                        } else {
                            g_Ball.fielderWithBallIndexStored2 = g_Ball.fielderWithBallIndexStored = 6;
                        }
                    } else {
                        if (g_Ball.AtBat_Contact_BallPos.z < 8.0f) {
                            g_Ball.fielderWithBallIndexStored2 = g_Ball.fielderWithBallIndexStored = 1;
                        }
                        if (g_Ball.ballAngleFromHome < 0x300) {
                            g_Ball.fielderWithBallIndexStored2 = g_Ball.fielderWithBallIndexStored = 2;
                        } else if (g_Ball.ballAngleFromHome < 0x400) {
                            g_Ball.fielderWithBallIndexStored2 = g_Ball.fielderWithBallIndexStored = 3;
                        } else if (g_Ball.ballAngleFromHome < 0x500) {
                            g_Ball.fielderWithBallIndexStored2 = g_Ball.fielderWithBallIndexStored = 5;
                        } else {
                            g_Ball.fielderWithBallIndexStored2 = g_Ball.fielderWithBallIndexStored = 4;
                        }
                    }
                }
                if (lbl_3_common_bss_32A94._24 == 1) {
                    result = 14;
                } else if (lbl_3_common_bss_32A94._24 == 11) {
                    result = 13;
                } else if (g_FieldingLogic._113 == 9) {
                    fielder = g_FieldingLogic._0EA;
                    result = 11;
                } else if (lbl_3_common_bss_32A94._20 == 5 && g_Runners[0].forceOutCd != FORCE_OUT_TYPE_OUT_ON_FORCE) {
                    fielder = g_FieldingLogic._0EA;
                    result = 11;
                } else if (lbl_3_common_bss_32A94._20 > 0) {
                    result = 12;
                } else if (lbl_3_common_bss_32A94._22 >= 1) {
                    result = lbl_3_common_bss_32A94._22 + 6;
                    if (lbl_3_common_bss_32A94._22 <= 3) {
                        fielder = g_Ball.fielderWithBallIndexStored2;
                    }
                    g_Scores._50[g_GameLogic.homeTeamBattingInd_fieldingTeam][g_Scores._00]++;
                    g_Scores._50[g_GameLogic.homeTeamBattingInd_fieldingTeam][0]++;
                    if (lbl_3_common_bss_32A94._22 >= 4 && g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
                        if (lbl_3_common_bss_32A94._3E < 0xFE) {
                            lbl_3_common_bss_32A94._3E++;
                        } else {
                            lbl_3_common_bss_32A94._3E = 0xFF;
                        }
                    } else {
                        lbl_3_common_bss_32A94._3E = 0;
                    }
                } else if (lbl_3_common_bss_32A94._25 >= 2) {
                    result = 15;
                } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT || g_FieldingLogic._108 == 2) {
                    if (g_Ball.fairBallInd == 1) {
                        result = 16;
                    } else if (g_Ball.Hit_VerticalAngle > 160) {
                        result = 6;
                    } else {
                        result = 5;
                    }
                    fielder = g_Ball.fielderWithBallIndexStored2;
                } else {
                    result = 4;
                    fielder = g_Ball.fielderWithBallIndexStored2;
                }
            }
        }
    }
    if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_NONE) {
        return;
    }
    if (lbl_3_common_bss_32A94._22 >= 1) {
        if (lbl_3_common_bss_32A94._3F < 0xFE) {
            lbl_3_common_bss_32A94._3F++;
        } else {
            lbl_3_common_bss_32A94._3F = 0xFF;
        }
    } else {
        lbl_3_common_bss_32A94._3E = lbl_3_common_bss_32A94._3F = 0;
    }
    if (result != 15 && g_FieldingLogic._107 != 4) {
        streak = lbl_3_common_bss_32A94._26;
    }
    lbl_3_common_bss_32A94._32 = g_Batter.rosterID;
    lbl_3_common_bss_32A94._3B = g_Ball.fielderWithBallIndexStored2;
    lbl_3_common_bss_32A94._3C = streak;
    lbl_3_common_bss_32A94._3D = g_Strikes.storedOuts;
    for (i = 4; i > 0; i--) {
        lbl_3_common_bss_32A94._36[i] = lbl_3_common_bss_32A94._36[i - 1];
    }
    lbl_3_common_bss_32A94._36[0] = result;
    if (result == 1 || result == 4 || result == 5 || result == 6 || result == 15 || result == 16) {
        lbl_3_common_bss_32A94._67[g_GameLogic.homeTeamBattingInd_fieldingTeam]++;
    } else {
        lbl_3_common_bss_32A94._67[g_GameLogic.homeTeamBattingInd_fieldingTeam] = 0;
    }
    if (lbl_3_common_bss_32A94._50[g_GameLogic.awayTeamBattingInd_battingTeam][1] < 0x7FFE) {
        lbl_3_common_bss_32A94._50[g_GameLogic.awayTeamBattingInd_battingTeam][1]++;
    } else {
        lbl_3_common_bss_32A94._50[g_GameLogic.awayTeamBattingInd_battingTeam][1] = 0x7FFF;
    }
    StatsRecordAtBatResult(g_Batter.rosterID, result, fielder, streak);
    g_Stats._32 = result;
    if (g_RunningLogic._15 != 0) {
        lbl_3_common_bss_32A94._69[g_GameLogic.homeTeamBattingInd_fieldingTeam]
                                   [g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam]] = 1;
    } else {
        lbl_3_common_bss_32A94._69[g_GameLogic.homeTeamBattingInd_fieldingTeam]
                                   [g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam]] = 0;
    }
positions:
    for (i = 0; i <= 9; i++) {
        for (j = 0; j < 8; j++) {
            if (lbl_803537E4[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]].positions[j] != 0) {
                break;
            }
        }
        if (j >= 8) {
            if (i == 0) {
                lbl_803537E4[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]].positions[0] = 1;
            } else {
                switch (g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1]) {
                case 0:
                    lbl_803537E4[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]].positions[0] = 1;
                    break;
                case 1:
                    lbl_803537E4[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]].positions[1] = 1;
                    break;
                case 2:
                    lbl_803537E4[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]].positions[2] = 1;
                    break;
                case 3:
                    lbl_803537E4[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]].positions[3] = 1;
                    break;
                case 4:
                    lbl_803537E4[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]].positions[4] = 1;
                    break;
                case 5:
                    lbl_803537E4[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]].positions[5] = 1;
                    break;
                case 6:
                case 7:
                case 8:
                    lbl_803537E4[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]].positions[6] = 1;
                    break;
                case 9:
                    lbl_803537E4[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0]].positions[7] = 1;
                    break;
                }
            }
        }
    }
    if (g_FieldingLogic._134 >= 0) {
        if (lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_FieldingLogic._134]._178]._23 < 0xFE) {
            lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_FieldingLogic._134]._178]._23++;
        } else {
            lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_FieldingLogic._134]._178]._23 = 0xFF;
        }
    }
    if (!g_d_GameSettings.exhibitionMatchInd) {
        StarMissionCheckAtBatEvents(result, streak);
    }
}

// .text:0x00076D08 size:0xC0C mapped:0x806B5D9C
void StatsRecordAtBatResult(s32 rosterID, s32 result, s16 fielder, s32 streak) {
    int runs;
    int atBat = 0;
    int runnerIndex;
    int pitcher = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0];
    PlayerGameStats* playerStats = &lbl_803537E4[g_GameLogic.teamBatting][rosterID];
    PitcherGameStats* pitcherStats = &lbl_803535C8[g_GameLogic.teamFielding][pitcher];
    int idx;
    int i;
    s16 angle;

    if (playerStats->_03 < 0xFE) {
        playerStats->_03++;
    } else {
        playerStats->_03 = 0xFF;
    }
    if ((idx = StatsGetPlateAppearanceIndex()) >= 100) {
        for (i = 0; i < 99; i++) {
            lbl_803532A8[g_GameLogic.teamBatting][i]._0 = lbl_803532A8[g_GameLogic.teamBatting][i + 1]._0;
            lbl_803532A8[g_GameLogic.teamBatting][i]._0b = lbl_803532A8[g_GameLogic.teamBatting][i + 1]._0b;
            lbl_803532A8[g_GameLogic.teamBatting][i]._2 = lbl_803532A8[g_GameLogic.teamBatting][i + 1]._2;
            lbl_803532A8[g_GameLogic.teamBatting][i]._3 = lbl_803532A8[g_GameLogic.teamBatting][i + 1]._3;
            lbl_803532A8[g_GameLogic.teamBatting][i]._1 = lbl_803532A8[g_GameLogic.teamBatting][i + 1]._1;
            lbl_803532A8[g_GameLogic.teamBatting][i]._1b = lbl_803532A8[g_GameLogic.teamBatting][i + 1]._1b;
            lbl_3_common_bss_32888[g_GameLogic.teamBatting][i] = lbl_3_common_bss_32888[g_GameLogic.teamBatting][i + 1];
        }
        idx = 99;
    }
    lbl_803532A8[g_GameLogic.teamBatting][idx]._0 = g_Scores._00;
    lbl_803532A8[g_GameLogic.teamBatting][idx]._0b = g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam];
    lbl_803532A8[g_GameLogic.teamBatting][idx]._2 = rosterID;
    lbl_803532A8[g_GameLogic.teamBatting][idx]._3 = result;
    lbl_803532A8[g_GameLogic.teamBatting][idx]._1 = fielder;
    lbl_803532A8[g_GameLogic.teamBatting][idx]._1b = streak;
    lbl_3_common_bss_32888[g_GameLogic.teamBatting][idx] = lbl_3_common_bss_32A94._0;
    if (result == 10) {
        angle = Atan2Angle(g_Ball.landingSpotLocation.x, g_Ball.landingSpotLocation.z);
        if (angle < 0x380) {
            lbl_803532A8[g_GameLogic.teamBatting][idx]._1 = 8;
        } else if (angle < 0x480) {
            lbl_803532A8[g_GameLogic.teamBatting][idx]._1 = 7;
        } else {
            lbl_803532A8[g_GameLogic.teamBatting][idx]._1 = 6;
        }
    }
    switch (result) {
    case 1:
        if (playerStats->_0D < 0xFE) {
            playerStats->_0D++;
        } else {
            playerStats->_0D = 0xFF;
        }
        atBat = 1;
        break;
    case 2:
        if (playerStats->_0E < 0xFE) {
            playerStats->_0E++;
        } else {
            playerStats->_0E = 0xFF;
        }
        break;
    case 3:
        if (playerStats->_0F < 0xFE) {
            playerStats->_0F++;
        } else {
            playerStats->_0F = 0xFF;
        }
        break;
    case 7:
        if (playerStats->_06 < 0xFE) {
            playerStats->_06++;
        } else {
            playerStats->_06 = 0xFF;
        }
        if (playerStats->_05 < 0xFE) {
            playerStats->_05++;
        } else {
            playerStats->_05 = 0xFF;
        }
        atBat = 1;
        break;
    case 8:
        if (playerStats->_07 < 0xFE) {
            playerStats->_07++;
        } else {
            playerStats->_07 = 0xFF;
        }
        if (playerStats->_05 < 0xFE) {
            playerStats->_05++;
        } else {
            playerStats->_05 = 0xFF;
        }
        atBat = 1;
        break;
    case 9:
        if (playerStats->_08 < 0xFE) {
            playerStats->_08++;
        } else {
            playerStats->_08 = 0xFF;
        }
        if (playerStats->_05 < 0xFE) {
            playerStats->_05++;
        } else {
            playerStats->_05 = 0xFF;
        }
        atBat = 1;
        break;
    case 10:
        if (playerStats->_09 < 0xFE) {
            playerStats->_09++;
        } else {
            playerStats->_09 = 0xFF;
        }
        if (playerStats->_05 < 0xFE) {
            playerStats->_05++;
        } else {
            playerStats->_05 = 0xFF;
        }
        atBat = 1;
        StatsRecordHomeRunHitter();
        break;
    case 13:
        if (playerStats->_0A < 0xFE) {
            playerStats->_0A++;
        } else {
            playerStats->_0A = 0xFF;
        }
        break;
    case 14:
        if (playerStats->_0B < 0xFE) {
            playerStats->_0B++;
        } else {
            playerStats->_0B = 0xFF;
        }
        break;
    case 15:
        if (playerStats->_0C < 0xFE) {
            playerStats->_0C++;
        } else {
            playerStats->_0C = 0xFF;
        }
        atBat = 1;
        break;
    default:
        atBat = 1;
        break;
    }
    if (playerStats->_04 < 0xFF - atBat) {
        playerStats->_04 += atBat;
    } else {
        playerStats->_04 = 0xFF;
    }
    if (playerStats->_10 < 0xFF - streak) {
        playerStats->_10 += streak;
    } else {
        playerStats->_10 = 0xFF;
    }
    if (g_RunningLogic._15 != 0) {
        if (playerStats->_13 < 0xFF - atBat) {
            playerStats->_13 += atBat;
        } else {
            playerStats->_13 = 0xFF;
        }
        if (result >= 7 && result <= 10) {
            if (playerStats->_14 < 0xFE) {
                playerStats->_14++;
            } else {
                playerStats->_14 = 0xFF;
            }
        }
        if (result == 10) {
            if (playerStats->_18 < 0xFE) {
                playerStats->_18++;
            } else {
                playerStats->_18 = 0xFF;
            }
        }
        if (streak != 0) {
            if (playerStats->_17 < 0xFF - streak) {
                playerStats->_17 += streak;
            } else {
                playerStats->_17 = 0xFF;
            }
        }
    }
    runs = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] - g_Scores._A0;
    for (runnerIndex = 3; runnerIndex >= 0; runnerIndex--) {
        if (runs <= 0) {
            break;
        }
        if (g_Runners[runnerIndex].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
            if (lbl_803537E4[g_GameLogic.teamBatting][g_Runners[runnerIndex].rosterID]._11 < 0xFE) {
                lbl_803537E4[g_GameLogic.teamBatting][g_Runners[runnerIndex].rosterID]._11++;
            } else {
                lbl_803537E4[g_GameLogic.teamBatting][g_Runners[runnerIndex].rosterID]._11 = 0xFF;
            }
            runs--;
            if (g_d_GameSettings.exhibitionMatchInd == 0 && g_GameLogic.teamBatting == lbl_3_common_bss_37400._40) {
                StarMissionEvent(11, g_Runners[runnerIndex].rosterID);
            }
        }
    }
    g_Scores._B1[g_GameLogic.awayTeamBattingInd_battingTeam] = pitcher;
    if (pitcherStats->_00 < 0xFFFE) {
        pitcherStats->_00++;
    } else {
        pitcherStats->_00 = 0xFFFF;
    }
    if (pitcherStats->_1A < 0xFF - g_Strikes.outs - g_Strikes.storedOuts) {
        pitcherStats->_1A += g_Strikes.outs - g_Strikes.storedOuts;
    } else {
        pitcherStats->_1A = 0xFF;
    }
    if (g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0] > g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0]) {
        lbl_3_common_bss_32A38[g_GameLogic.awayTeamBattingInd_battingTeam][pitcher]._0 += g_Strikes.outs - g_Strikes.storedOuts;
    }
    if (result >= 7 && result <= 10) {
        if (pitcherStats->_0A < 0xFFFE) {
            pitcherStats->_0A++;
        } else {
            pitcherStats->_0A = 0xFFFF;
        }
    }
    if (result == 10) {
        if (pitcherStats->_0C < 0xFFFE) {
            pitcherStats->_0C++;
        } else {
            pitcherStats->_0C = 0xFFFF;
        }
    }
    if (result == 1) {
        if (pitcherStats->_1C < 0xFE) {
            pitcherStats->_1C++;
        } else {
            pitcherStats->_1C = 0xFF;
        }
    }
    if (result == 2) {
        if (g_Strikes._1E >= 0) {
            if (lbl_803535C8[g_GameLogic.teamFielding][g_Strikes._1E]._06 < 0xFFFE) {
                lbl_803535C8[g_GameLogic.teamFielding][g_Strikes._1E]._06++;
            } else {
                lbl_803535C8[g_GameLogic.teamFielding][g_Strikes._1E]._06 = 0xFFFF;
            }
        } else {
            if (pitcherStats->_06 < 0xFFFE) {
                pitcherStats->_06++;
            } else {
                pitcherStats->_06 = 0xFFFF;
            }
        }
    }
    if (result == 3) {
        if (pitcherStats->_08 < 0xFFFE) {
            pitcherStats->_08++;
        } else {
            pitcherStats->_08 = 0xFFFF;
        }
    }
    if (lbl_3_common_bss_32A94._63[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
        if (lbl_3_common_bss_32A94._4C[g_GameLogic.awayTeamBattingInd_battingTeam] > 1) {
            lbl_3_common_bss_32A94._63[g_GameLogic.awayTeamBattingInd_battingTeam] = 0;
        } else {
            if (lbl_3_common_bss_32A94._63[g_GameLogic.awayTeamBattingInd_battingTeam] == 1 &&
                (result == 2 || result == 3 || result == 11 || result == 12)) {
                lbl_3_common_bss_32A94._63[g_GameLogic.awayTeamBattingInd_battingTeam] = 2;
            }
            if (lbl_3_common_bss_32A94._63[g_GameLogic.awayTeamBattingInd_battingTeam] != 0 &&
                (result == 7 || result == 8 || result == 9 || result == 10 ||
                 g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] > 0 ||
                 lbl_80353A90.pitchers[g_GameLogic.teamFielding][1][0] >= 0)) {
                lbl_3_common_bss_32A94._63[g_GameLogic.awayTeamBattingInd_battingTeam] = 0;
            }
        }
    }
    if (g_FieldingLogic._113 == 9) {
        if (g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam] < 0xFE) {
            g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam]++;
        } else {
            g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam] = 0xFF;
        }
        if (lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_FieldingLogic._0EA]._178]._15 < 0xFE) {
            lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_FieldingLogic._0EA]._178]._15++;
        } else {
            lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_FieldingLogic._0EA]._178]._15 = 0xFF;
        }
    }
    if (g_Ball.fielderWithBallIndexStored >= 0 && g_Ball.fielderWithBallIndexStored <= 8) {
        if (lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_Ball.fielderWithBallIndexStored]._178]._16 < 0xFE) {
            lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_Ball.fielderWithBallIndexStored]._178]._16++;
        } else {
            lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_Ball.fielderWithBallIndexStored]._178]._16 = 0xFF;
        }
    }
    if (g_FieldingLogic._133 == 2 && g_Ball.fielderWithBallIndexStored2 >= 0) {
        if (lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_Ball.fielderWithBallIndexStored2]._178]._16 < 0xFE) {
            lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_Ball.fielderWithBallIndexStored2]._178]._16++;
        } else {
            lbl_803537E4[g_GameLogic.teamFielding][g_Fielders[g_Ball.fielderWithBallIndexStored2]._178]._16 = 0xFF;
        }
    }
    lbl_80353A90.runs[g_GameLogic.teamBatting][g_Scores._00] =
        g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][g_Scores._00];
    lbl_80353A90._54[g_GameLogic.teamBatting][g_Scores._00] =
        g_Scores._50[g_GameLogic.homeTeamBattingInd_fieldingTeam][g_Scores._00];
    lbl_80353A90.runs[g_GameLogic.teamBatting][0] = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0];
    lbl_80353A90._54[g_GameLogic.teamBatting][0] = g_Scores._50[g_GameLogic.homeTeamBattingInd_fieldingTeam][0];
    lbl_80353A90._F0[g_GameLogic.teamBatting] = g_Scores._A8[g_GameLogic.homeTeamBattingInd_fieldingTeam];
    lbl_80353A90._F0[g_GameLogic.teamFielding] = g_Scores._A8[g_GameLogic.awayTeamBattingInd_battingTeam];
}

// .text:0x00076C78 size:0x90 mapped:0x806B5D0C
void StatsRecordHomeRunHitter(void) {
    int i;

    for (i = 0; i < 50; i++) {
        if (lbl_80353A90._A0[i] == -1) {
            if (g_GameLogic.teamBatting == 0) {
                lbl_80353A90._A0[i] = g_Batter.rosterID;
            } else {
                lbl_80353A90._A0[i] = (s8)g_Batter.rosterID + 9;
            }
            return;
        }
    }
}

// .text:0x00076A9C size:0x1DC mapped:0x806B5B30
void StatsRecordStealsAndRuns(void) {
    int i;
    int runs;
    InMemRunnerType* runner;

    for (i = 1; i < 4; i++) {
        runner = &g_Runners[i];
        if ((runner->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD || runner->runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) &&
            i != runner->currentBase &&
            (g_FieldingLogic._107 != 3 || runner->furthestBaseForcedToGoToOnWalk != 0) && runner->forceOutCd <= 0) {
            if (lbl_803537E4[g_GameLogic.teamBatting][runner->rosterID]._12 < 0xFE) {
                lbl_803537E4[g_GameLogic.teamBatting][runner->rosterID]._12++;
            } else {
                lbl_803537E4[g_GameLogic.teamBatting][runner->rosterID]._12 = 0xFF;
            }
            if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._40 == g_GameLogic.teamBatting) {
                StarMissionEvent(10, runner->rosterID);
            }
        }
    }
    runs = g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] - g_Scores._A0;
    for (i = 3; i >= 0; i--) {
        if (runs <= 0) {
            break;
        }
        runner = &g_Runners[i];
        if (runner->runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
            if (lbl_803537E4[g_GameLogic.teamBatting][runner->rosterID]._11 < 0xFE) {
                lbl_803537E4[g_GameLogic.teamBatting][runner->rosterID]._11++;
            } else {
                lbl_803537E4[g_GameLogic.teamBatting][runner->rosterID]._11 = 0xFF;
            }
            runs--;
            if (g_d_GameSettings.exhibitionMatchInd == 0 && g_GameLogic.teamBatting == lbl_3_common_bss_37400._40) {
                StarMissionEvent(11, runner->rosterID);
            }
        }
    }
}

// .text:0x00076558 size:0x544 mapped:0x806B55EC
void StatsRecordGameEnd(void) {
    int i;
    int team;
    s32 j;

    if (g_Scores._A4 == 0) {
        lbl_80353A90.winner = g_GameLogic.homeTeamInd;
    }
    if (g_Scores._A4 == 1) {
        lbl_80353A90.winner = g_GameLogic.homeTeamInd ^ 1;
    }
    if (g_Scores._A4 == 2) {
        lbl_80353A90.winner = 2;
    }
    if (g_Scores._A4 == 0 || g_Scores._A4 == 1) {
        StatsPickWinningPitcher();
        if (lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._13 < 0xFE) {
            lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._13++;
        } else {
            lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._13 = 0xFF;
        }
        if (g_Scores._BB[g_Scores._A4] == 1) {
            if (lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._17 < 0xFE) {
                lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._17++;
            } else {
                lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._17 = 0xFF;
            }
            if (lbl_80353A90.runs[lbl_80353A90.winner ^ 1][0] == 0) {
                if (lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._18 < 0xFE) {
                    lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._18++;
                } else {
                    lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._18 = 0xFF;
                }
                if (lbl_3_common_bss_32A94._63[g_Scores._A4] == 1) {
                    lbl_80353A90._F7 = 1;
                }
                if (lbl_3_common_bss_32A94._63[g_Scores._A4] == 2) {
                    lbl_80353A90._F7 = 2;
                }
            }
        }
        if (lbl_80353A90.winningPitcher != g_Scores._AF[g_Scores._A4]) {
            if (lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._16 < 0xFE) {
                lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._16++;
            } else {
                lbl_803535C8[lbl_80353A90.winner][lbl_80353A90.winningPitcher]._16 = 0xFF;
            }
        }
        lbl_80353A90._F4 = g_Scores._B5[g_Scores._A4 ^ 1];
        if (lbl_803535C8[lbl_80353A90.winner ^ 1][lbl_80353A90._F4]._14 < 0xFE) {
            lbl_803535C8[lbl_80353A90.winner ^ 1][lbl_80353A90._F4]._14++;
        } else {
            lbl_803535C8[lbl_80353A90.winner ^ 1][lbl_80353A90._F4]._14 = 0xFF;
        }
        if (g_Scores._BB[g_Scores._A4 ^ 1] == 1) {
            if (lbl_803535C8[lbl_80353A90.winner ^ 1][lbl_80353A90._F4]._17 < 0xFE) {
                lbl_803535C8[lbl_80353A90.winner ^ 1][lbl_80353A90._F4]._17++;
            } else {
                lbl_803535C8[lbl_80353A90.winner ^ 1][lbl_80353A90._F4]._17 = 0xFF;
            }
        }
        if (g_Scores._B7[g_Scores._A4] != lbl_80353A90.winningPitcher && g_Scores._B7[g_Scores._A4] >= 0) {
            lbl_80353A90._F5 = g_Scores._B7[g_Scores._A4];
            if (lbl_803535C8[lbl_80353A90.winner][lbl_80353A90._F5]._15 < 0xFE) {
                lbl_803535C8[lbl_80353A90.winner][lbl_80353A90._F5]._15++;
            } else {
                lbl_803535C8[lbl_80353A90.winner][lbl_80353A90._F5]._15 = 0xFF;
            }
        }
        for (team = 0; team < 2; team++) {
            for (i = 0; i < 9; i++) {
                if (team == g_Scores._A4) {
                    if (i == lbl_80353A90.winningPitcher) {
                        lbl_3_common_bss_32A38[lbl_80353A90.winner][i]._1 = 0;
                    }
                    if (i == lbl_80353A90._F5) {
                        lbl_3_common_bss_32A38[lbl_80353A90.winner][i]._1 = 0;
                    }
                }
                if (team == (g_Scores._A4 ^ 1) && i == lbl_80353A90._F4) {
                    lbl_3_common_bss_32A38[lbl_80353A90.winner ^ 1][i]._1 = 0;
                }
            }
        }
    }
    for (j = 0; j < 9; j++) {
        lbl_803535C8[0][j]._19 += lbl_3_common_bss_32A38[0][j]._1;
        lbl_803535C8[1][j]._19 += lbl_3_common_bss_32A38[1][j]._1;
    }
    lbl_80353A90._F6 = g_Scores._00;
    StatsPickMvp();
    if (!g_d_GameSettings.exhibitionMatchInd) {
        StarMissionCheckGameEndEvents();
    }
}

// .text:0x00076174 size:0x3E4 mapped:0x806B5208
void StatsPickWinningPitcher(void) {
    struct {
        s8 starter;
        PitcherGameStats* closerStats;
    } pitchers;
    PitcherGameStats* other;
    int best;
    int bestOuts;
    PitcherGameStats* cur;
    int w;
    int team;
    s8* pStarter;
    int j;
    int i;
    int closer;

    w = g_Scores._A4;
    team = w ^ g_GameLogic.homeTeamInd;
    if (g_Scores._BB[w] == 1) {
        lbl_80353A90.winningPitcher = g_Scores._AF[w];
        return;
    }
    if (g_Scores._04[1][g_Scores._00] > 0 && w == 1) {
        lbl_80353A90.winningPitcher = g_Scores._B1[w];
        return;
    }
    if (g_Scores._00 < 5) {
        lbl_80353A90.winningPitcher = g_Scores._B1[w];
        return;
    }
    closer = g_Scores._B3[w];
    pitchers.closerStats = &lbl_803535C8[team][closer];
    if (g_Scores._B9[w] == 1) {
        if (g_Scores._00 == 5) {
            if (pitchers.closerStats->_1A >= 12) {
                lbl_80353A90.winningPitcher = g_Scores._AF[w];
                return;
            }
        } else if (pitchers.closerStats->_1A >= 15) {
            lbl_80353A90.winningPitcher = g_Scores._AF[w];
            return;
        }
        bestOuts = 0;
        best = -1;
        for (i = 0; i < 9; i++) {
            cur = &lbl_803535C8[team][i];
            if (cur->_00 != 0 && closer != i) {
                if (best == -1) {
                    bestOuts = cur->_1A;
                    best = i;
                } else if (cur->_1A - bestOuts >= 3) {
                    bestOuts = cur->_1A;
                    best = i;
                } else if (cur->_1A - bestOuts > -3) {
                    other = &lbl_803535C8[team][best];
                    if (cur->_04 < other->_04) {
                        best = i;
                    } else if (cur->_04 == other->_04) {
                        if (cur->_00 - cur->_1A < other->_00 - other->_1A) {
                            best = i;
                        } else if (cur->_00 - cur->_1A == other->_00 - other->_1A) {
                            if (cur->_1A > bestOuts) {
                                best = i;
                            } else if (bestOuts == cur->_1A && cur->_0E < other->_0E) {
                                best = i;
                            }
                        }
                    }
                    if (cur->_1A > bestOuts) {
                        bestOuts = cur->_1A;
                    }
                }
            }
        }
        lbl_80353A90.winningPitcher = lbl_803537E4[team][best]._00;
        return;
    }
    bestOuts = 0;
    best = -1;
    if (g_Scores._BB[w] == 2) {
        lbl_80353A90.winningPitcher = g_Scores._B3[w];
        return;
    }
    if (closer == -1 || closer == g_Scores._AF[w]) {
        pStarter = &g_Scores._AF[w];
        pitchers.starter = *pStarter;
        for (j = 0; j < 9; j++) {
            if (pitchers.starter != j && closer != j) {
                if (best == -1) {
                    if (lbl_3_common_bss_32A38[w][j]._0 != 0 && bestOuts == 0) {
                        best = j;
                        bestOuts = lbl_3_common_bss_32A38[w][j]._0;
                    }
                } else if (lbl_3_common_bss_32A38[w][j]._0 > bestOuts) {
                    best = j;
                    bestOuts = lbl_3_common_bss_32A38[w][j]._0;
                } else if (bestOuts == lbl_3_common_bss_32A38[w][j]._0) {
                    if (lbl_803535C8[team][j]._04 < lbl_803535C8[team][best]._04) {
                        best = j;
                    } else if (lbl_803535C8[team][j]._04 == lbl_803535C8[team][best]._04) {
                        if (lbl_803535C8[team][j]._00 < lbl_803535C8[team][best]._00) {
                            best = j;
                        } else if (lbl_803535C8[team][j]._00 == lbl_803535C8[team][best]._00 &&
                                   lbl_803535C8[team][j]._0E < lbl_803535C8[team][best]._0E) {
                            best = j;
                        }
                    }
                }
            }
        }
        *pStarter = pitchers.starter;
    }
    if (best == -1) {
        lbl_80353A90.winningPitcher = g_Scores._B3[w];
    } else {
        lbl_80353A90.winningPitcher = lbl_803537E4[team][best]._00;
    }
    if (lbl_80353A90.winningPitcher == -1) {
        lbl_80353A90.winningPitcher = g_Scores._B1[w];
    }
}

// .text:0x000759BC size:0x7B8 mapped:0x806B4A50
void StatsPickMvp(void) {
    int winner = -1;
    int team = -1;
    int mvpTeam;
    int side;
    int i;
    int t;
    int bestScore;
    int best;
    s32 score[9];

    lbl_80353A90.mvpCharID = -1;
    if (g_Scores._A4 == 0 || g_Scores._A4 == 1) {
        winner = g_Scores._A4;
        team = g_Scores._A4 ^ g_GameLogic.homeTeamInd;
    }
    lbl_80353A90._104 = 0;
    if (g_Scores._A4 == 0) {
        lbl_80353A90.mvpCharID = inMemRoster[team][g_GameLogic.Team_CaptainRosterLoc[team]].stats.CharID;
    } else if (g_Scores._A4 == 1) {
        lbl_80353A90.mvpCharID = inMemRoster[team][g_GameLogic.Team_CaptainRosterLoc[team]].stats.CharID;
    } else {
        lbl_80353A90.mvpCharID = inMemRoster[team][g_GameLogic.Team_CaptainRosterLoc[RandomInt_FrameSeeded(2)]].stats.CharID;
    }
    if (winner != 2 && ((g_d_GameSettings._10 != 0 && g_d_GameSettings._10 != 3) ||
                        ((g_GameLogic._13E[0] != 0 || team == 0) && (g_GameLogic._13E[1] != 0 || team != 0)))) {
        if (lbl_80353A90._FB >= 0) {
            lbl_3_common_bss_32A94._58[winner][0] = lbl_80353A90._FB;
            mvpTeam = team;
            lbl_80353A90.mvpRosterID[mvpTeam] = lbl_3_common_bss_32A94._58[winner][0];
            goto found;
        }
        if (lbl_80353A90._F7 == 1 && g_Scores._AA >= 5) {
            lbl_3_common_bss_32A94._58[winner][0] = lbl_80353A90.pitchers[team][0][0];
            mvpTeam = team;
            lbl_80353A90.mvpRosterID[mvpTeam] = lbl_3_common_bss_32A94._58[winner][0];
            goto found;
        }
        if (lbl_80353A90._F7 == 2 && g_Scores._AA >= 5) {
            lbl_3_common_bss_32A94._58[winner][0] = lbl_80353A90.pitchers[team][0][0];
            mvpTeam = team;
            lbl_80353A90.mvpRosterID[mvpTeam] = lbl_3_common_bss_32A94._58[winner][0];
            goto found;
        }
        if (lbl_80353A90._FA >= 0) {
            lbl_3_common_bss_32A94._58[winner][0] = lbl_80353A90._FA;
            mvpTeam = team;
            lbl_80353A90.mvpRosterID[mvpTeam] = lbl_3_common_bss_32A94._58[winner][0];
            goto found;
        }
        if (winner >= 0 && lbl_80353A90._FE == team && lbl_80353A90._FD == lbl_80353A90._FF) {
            lbl_3_common_bss_32A94._58[winner][0] = lbl_80353A90._FF;
            mvpTeam = team;
            lbl_80353A90.mvpRosterID[mvpTeam] = lbl_3_common_bss_32A94._58[winner][0];
            goto found;
        }
        for (t = 0; t < 2; t++) {
            i = 0;
            bestScore = 0;
            best = -1;
            for (; i < 9; i++) {
                side = t ^ g_GameLogic.homeTeamInd;
                score[i] = 0;
                if (winner == t) {
                    if (i == lbl_80353A90.winningPitcher) {
                        score[i] = lbl_3_data_60F8[0];
                    }
                    if (i == lbl_80353A90._FF) {
                        if (lbl_80353A90._100 != 0) {
                            score[i] = lbl_3_data_60F8[1];
                        } else {
                            score[i] = lbl_3_data_60F8[4];
                        }
                    }
                }
                score[i] += lbl_3_data_60F8[2] * lbl_803537E4[side][i]._09;
                score[i] += lbl_3_data_60F8[3] * lbl_803537E4[side][i]._22;
                score[i] += lbl_3_data_60F8[5] * lbl_803537E4[side][i]._23;
                score[i] += lbl_3_data_60F8[6] * lbl_803535C8[side][i]._1C;
                score[i] += lbl_3_data_60F8[7] * lbl_803537E4[side][i]._10;
                score[i] += lbl_3_data_60F8[8] *
                            (lbl_803537E4[side][i]._05 + lbl_803537E4[side][i]._0E + lbl_803537E4[side][i]._0F);
                score[i] += lbl_3_data_60F8[9] * lbl_803537E4[side][i]._12;
                if (score[i] > bestScore) {
                    bestScore = score[i];
                    best = i;
                }
            }
            lbl_3_common_bss_32A94._58[t][0] = best;
            lbl_3_common_bss_32A94._58[t][1] = bestScore;
        }
    }
    if (g_GameLogic._13E[0] != g_GameLogic._13E[1]) {
        mvpTeam = g_GameLogic._13E[0] != 0;
        if (team == mvpTeam) {
            lbl_80353A90.mvpRosterID[mvpTeam] = lbl_3_common_bss_32A94._58[winner][0];
            lbl_80353A90._104 = 1;
        } else if (team >= 0) {
            lbl_80353A90.mvpRosterID[mvpTeam] = g_GameLogic.Team_CaptainRosterLoc[mvpTeam];
            lbl_80353A90._104 = 2;
        } else {
            lbl_80353A90.mvpRosterID[mvpTeam] = g_GameLogic.Team_CaptainRosterLoc[mvpTeam];
            lbl_80353A90._104 = 3;
        }
        goto done;
    }
    if (team >= 0) {
        mvpTeam = team;
        lbl_80353A90.mvpRosterID[mvpTeam] = lbl_3_common_bss_32A94._58[winner][0];
        goto found;
    }
    lbl_80353A90.mvpRosterID[0] = g_GameLogic.Team_CaptainRosterLoc[0];
    mvpTeam = 0;
    lbl_80353A90._104 = 3;
    goto done;

found:
    lbl_80353A90._104 = 1;
done:
    lbl_80353A90.mvpCharID = inMemRoster[mvpTeam][lbl_80353A90.mvpRosterID[mvpTeam]].stats.CharID;
    if ((g_d_GameSettings._10 == 0 || g_d_GameSettings._10 == 3) &&
        ((g_d_GameSettings._10 == 0 && mvpTeam == 0) || (g_d_GameSettings._10 == 3 && mvpTeam == 1)) &&
        g_Scores._AA >= 5 && lbl_80353A90._104 == 1) {
        if (g_d_GameSettings.exhibitionMatchInd != 0) {
            lbl_80354768._CF18[gCharInfoTable[lbl_80353A90.mvpCharID].baseId] = 1;
        }
        g_GameLogic._13D = 1;
    }
}
