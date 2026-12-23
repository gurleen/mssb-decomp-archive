#include "game/star_missions.h"
#include "game/hud_state.h"
#include "game/roster_state.h"
#include "static/team_setup.h"
#include "static/mission_tables.h"
#include "game/scoreboard.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/rand.h"
#include "game/minigame_prop_models.h"
#include "static/model_work.h"
#include "game/play_state.h"
#include "game/game_enums.h"

// The status of the character's mission i in the current game: counts up, -1 once completed
#define MISSION_STATUS(id, i) starMissionCompletionTracker.characters[id].inGameMissionTracker[i].starMissionStatus

// .text:0x001663AC size:0x9C mapped:0x807A5440
void PracticeLauncherModelUpdate(void) {
    int i;

    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU || g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_LOAD_PRACTICE_SCREEN) {
        if (gModelSystem._3078 != 0) {
            for (i = 0; i < gModelSystem._3078; i++) {
                if (&gModelSystem._2D94[i] != NULL) {
                    gModelSystem._2D94[i]._26 = 0;
                }
            }
        }
    } else if (g_Practice.practiceLevel == 4) {
        PitchLauncherUpdate();
    }
}

// .text:0x00165D24 size:0x688 mapped:0x807A4DB8
BOOL TryStartScoutFlagChance(void) {
    GameControlsStruct* logic = &g_GameLogic;
    InMemBatterType* batter = &g_Batter;
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    InMemRunnerType* runners = g_Runners;
    InMemPitcherType* pitcher = &g_Pitcher;
    u8 mission = tracker->_441C;
    u8 level = tracker->_4415;
    s32 id = 0;
    ChallengeTrackingStruct* c;

    bss->_47 = 0;
    bss->_42 = 0;
    if (bss->_48 != 0) {
        if (bss->_48 == 2) {
            bss->_46 = 0;
            bss->_48 = 0;
            return FALSE;
        }
        switch (bss->_46) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                break;
            case 8:
                if (lbl_3_common_bss_32A94._61 >= 4 ||
                    g_Scores._04[logic->homeTeamBattingInd_fieldingTeam][g_Scores._00] != 0) {
                    bss->_46 = 0;
                    bss->_48 = 0;
                }
                break;
            case 9:
            case 10:
                if (bss->_44 != runners[3].rosterID || g_Strikes.outs == 2) {
                    bss->_46 = 0;
                    bss->_48 = 0;
                }
                break;
            case 11:
                if (bss->_44 != runners[1].rosterID) {
                    bss->_46 = 0;
                    bss->_48 = 0;
                }
                break;
        }
        return FALSE;
    }
    bss->_46 = 0;
    gMusicState._32 = 0;
    if (g_d_GameSettings.bJMatchInd == 1) {
        if (RollScoutFlagChance(12)) {
            bss->_46 = 12;
        }
    } else if (logic->teamBatting == g_d_GameSettings.humanTeamNumber) {
        if (g_RunningLogic._10 >= 2) {
            if (batter->rosterID == g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamBatting] &&
                pitcher->rosterID == g_GameLogic.Team_CaptainRosterLoc[logic->teamFielding]) {
                if (RollScoutFlagChance(3)) {
                    bss->_46 = 3;
                }
                goto done;
            }
            if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] <
                    g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0] &&
                g_Scores._A6 <= 3) {
                if (RollScoutFlagChance(4)) {
                    bss->_46 = 4;
                }
                goto done;
            }
        }
        if ((g_RunningLogic._00 & 0x1000) && g_Strikes.outs <= 1) {
            if (g_Batter.characterClass == 0 || g_Batter.characterClass == 1) {
                if (RollScoutFlagChance(9)) {
                    bss->_46 = 9;
                }
                goto done;
            }
            if (g_Batter.characterClass == 2 || g_Batter.characterClass == 3) {
                if (RollScoutFlagChance(10)) {
                    bss->_46 = 10;
                }
                goto done;
            }
        }
        if (g_RunningLogic._00 == 0x11 &&
            inMemRoster[g_GameLogic.teamBatting][runners[1].rosterID].stats.CharacterClass == 2) {
            if (RollScoutFlagChance(11)) {
                bss->_46 = 11;
            }
        } else {
            id = pitcher->scoutFlagRelated;
            if (id != -1) {
                c = &tracker->characters[id];
                if (c->scoutFlagPointer->flags.byCaptain[level][mission] != 0 &&
                    c->scoutFlagsAchieved < c->scoutFlagPointer->flags.byCaptain[level][mission] && RollScoutFlagChance(2)) {
                    bss->_46 = 2;
                }
            }
        }
    } else if ((logic->teamBatting == g_d_GameSettings.humanTeamNumber) ^ 1) {
        if (g_RunningLogic._10 >= 3 && g_Scores._04[g_Scores._AD][g_Scores._00] == 0) {
            if (RollScoutFlagChance(5)) {
                bss->_46 = 5;
            }
        } else if ((g_RunningLogic._00 & 0x10) && g_Strikes.outs <= 1) {
            if (RollScoutFlagChance(6)) {
                bss->_46 = 6;
            }
        } else if (g_Batter.rosterID == g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamBatting]) {
            if (RollScoutFlagChance(7)) {
                bss->_46 = 7;
            }
        } else if (g_Scores._C6 == 1) {
            if (RollScoutFlagChance(8)) {
                bss->_46 = 8;
            }
        } else {
            id = batter->charIDForScoutFlagMission;
            if (id != -1) {
                c = &tracker->characters[id];
                if (c->scoutFlagPointer->flags.byCaptain[level][mission] != 0 &&
                    c->scoutFlagsAchieved < c->scoutFlagPointer->flags.byCaptain[level][mission] && RollScoutFlagChance(1)) {
                    bss->_46 = 1;
                }
            }
        }
    }
done:
    switch (bss->_46) {
        case 9:
            bss->_44 = runners[3].rosterID;
            break;
        case 10:
            bss->_44 = runners[3].rosterID;
            break;
        case 11:
            bss->_44 = runners[1].rosterID;
            break;
    }
    if (bss->_46 != 0) {
        ClearScoutFlagAwardRecords();
        if (bss->_46 == 2 || bss->_46 == 1) {
            RecordSoloScoutFlagAward();
        } else {
            RecordTeamScoutFlagAwards();
        }
        tracker->_43C0 = id;
        tracker->_44F1 = 1;
        gGameScene._B3 = 1;
        g_GameLogic.IsStarChance = 0;
        gGameScene._AC = 0;
        lbl_3_common_bss_37400._4A = 0;
        return TRUE;
    }
    return FALSE;
}

// .text:0x001659A0 size:0x384 mapped:0x807A4A34
// The dead blocks stand in for code the original compiled to nothing: without them MWCC
// inlines this function at TryStartScoutFlagChance's twelve calls, which the target makes with bl.
BOOL RollScoutFlagChance(s32 type) {
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    u8 level = tracker->_4415;
    u8 kind;
    BOOL found;
    s32 r;
    s32 chance;

    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    kind = bss->_46;
    if (kind == 2 || kind == 1) {
        found = MatchupPlayerHasScoutFlags();
    } else {
        found = RosterHasScoutFlagsLeft();
    }
    if (found == FALSE) {
        return FALSE;
    } else {
        r = rand() % 100;
        if (bss->_4A == 0) {
            chance = (s8)lbl_80109420[type].chance[level];
        } else {
            chance = (s8)lbl_80109420[type].chance[level + 4];
        }
        if (r <= chance) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
}

// .text:0x0016598C size:0x14 mapped:0x807A4A20
void ClearScoutFlagAltOdds(void) {
    lbl_3_common_bss_37400._4A = 0;
}

// .text:0x00165978 size:0x14 mapped:0x807A4A0C
void ClearScoutFlagAltOddsUnused(void) {
    lbl_3_common_bss_37400._4A = 0;
}

// .text:0x001658F0 size:0x88 mapped:0x807A4984
void ClearScoutFlagAwardRecords(void) {
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    s32 i;

    for (i = 0; i < 9; i++) {
        bss->_12[i]._1 = 0;
        bss->_12[i]._0 = 0;
        bss->_12[i]._2 = 0;
        bss->_12[i]._3 = 0;
        bss->_12[i]._4 = 0;
        bss->_00[i]._0 = 0;
        bss->_00[i]._1 = 0;
    }
}

// .text:0x00164A74 size:0xE7C mapped:0x807A3B08
void StarMissionCheckPlayEnd(void) {
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    u8 mission = tracker->_441C;
    u8 level = tracker->_4415;
    PlayTrackingState* plays = &lbl_3_common_bss_32A94;
    InMemRunnerType* runners = g_Runners;
    s32 bonusIdx = 0;
    s32 result = 0;
    s32 hit;
    u8 reason;
    s32 bonus;
    s32 i;
    ChallengeTrackingStruct* c;

    bss->_47 = 1;
    bonus = lbl_80109420[bss->_46].bonus[0];
    bss->_49 = bonus;
    switch (bss->_46) {
        case 1:
            if (g_FieldingLogic._107) {
                if (g_Strikes.outs >= 3) {
                    bss->_47 = 2;
                } else if (g_Pitcher.strikeOutOrWalk == 1) {
                    bss->_48 = 0;
                } else {
                    bss->_47 = 0;
                }
            } else if ((g_Strikes.outs > g_Strikes.storedOuts && plays->_22 == 0) || g_Pitcher.strikeOutOrWalk == 1) {
                if (g_Pitcher.strikeOutOrWalk == 1 || lbl_3_common_bss_32A94._24 == 14) {
                    bonusIdx = 1;
                    bss->_47 = 2;
                } else {
                    bonusIdx = 0;
                    bss->_47 = 2;
                }
            }
            break;
        case 2:
            if (g_FieldingLogic._107) {
                if (g_Strikes.outs >= 3) {
                    bss->_48 = 0;
                } else if (g_Pitcher.strikeOutOrWalk == 1) {
                    bss->_48 = 0;
                } else {
                    bss->_47 = 0;
                }
            } else if ((g_Strikes.allForcedRunnersReachedTheirBaseInd == 1 || plays->_22 >= 1) &&
                       lbl_3_common_bss_32A94._24 == 0 && lbl_3_common_bss_32A94._20 <= 0) {
                if (plays->_23 == 1) {
                    if (plays->_26 == 1) {
                        bonusIdx = 1;
                    } else if (plays->_26 >= 2) {
                        bonusIdx = 2;
                    } else {
                        bonusIdx = 0;
                    }
                } else if (plays->_23 == 2) {
                    bonusIdx = 1;
                } else if (plays->_23 >= 3) {
                    bonusIdx = 2;
                }
                bss->_47 = 2;
            }
            break;
        case 3:
            if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] > g_Scores._A0 ||
                g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN ||
                ((g_Pitcher.strikeOutOrWalk == 2 || g_Pitcher.strikeOutOrWalk == 3) && g_RunningLogic._12 >= 4)) {
                bss->_47 = 2;
                bss->_48 = 0;
            } else if (g_Strikes.outs >= 3 ||
                       (g_Strikes.outs == 2 && g_Pitcher.strikeOutOrWalk == 1 && !g_FieldingLogic._107)) {
                bss->_48 = 0;
            } else {
                bss->_48 = 1;
                bss->_47 = 0;
            }
            break;
        case 4:
            if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] >
                    g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0] || (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN &&
                 g_Scores._A0 + g_RunningLogic._12 > g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0]) ||
                ((g_Pitcher.strikeOutOrWalk == 2 || g_Pitcher.strikeOutOrWalk == 3) && g_RunningLogic._12 >= 4 &&
                 g_Scores._A0 == g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0])) {
                bss->_47 = 2;
                bss->_48 = 0;
            } else if (g_Strikes.outs >= 3 || (g_Strikes.outs == 2 && g_Pitcher.strikeOutOrWalk == 1)) {
                bss->_48 = 0;
            } else {
                bss->_48 = 1;
                bss->_47 = 0;
            }
            break;
        case 5:
            reason = g_Ball.deadBallReason;
            if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] > g_Scores._A0 || reason == DEAD_BALL_REASON_HOME_RUN ||
                (g_RunningLogic._02 == 0x1111 && (g_Pitcher.strikeOutOrWalk == 2 || g_Pitcher.strikeOutOrWalk == 3))) {
                bss->_48 = 0;
            } else if ((g_Strikes.outs >= 2 && g_Pitcher.strikeOutOrWalk == 1 && !g_FieldingLogic._107) ||
                       g_Strikes.outs >= 3) {
                bss->_47 = 2;
                bss->_48 = 0;
            } else {
                bss->_48 = 1;
                bss->_47 = 0;
            }
            break;
        case 6:
            if (g_Strikes.outs >= g_Strikes.storedOuts + 2) {
                bss->_47 = 2;
                bss->_48 = 0;
            } else if (g_FieldingLogic._107) {
                bss->_48 = 1;
                bss->_47 = 0;
            } else {
                bss->_48 = 0;
            }
            break;
        case 7:
            if (g_Pitcher.strikeOutOrWalk == 1) {
                bss->_47 = 2;
                bss->_48 = 0;
            } else if (g_FieldingLogic._107) {
                if (g_Strikes.outs >= 3) {
                    bss->_48 = 0;
                } else {
                    bss->_48 = 1;
                    bss->_47 = 0;
                }
            }
            break;
        case 8:
            if (plays->_61 == 3 && ((g_Strikes.outs >= 2 && g_Pitcher.strikeOutOrWalk == 1 && !g_FieldingLogic._107) ||
                 g_Strikes.outs >= 3)) {
                bss->_47 = 2;
                bss->_48 = 0;
            } else {
                hit = 0;
                if (g_Ball.deadBallReason == DEAD_BALL_REASON_GROUND_RULE_DOUBLE) {
                    if (g_RunningLogic._02 & 0x1100) {
                        hit = 1;
                    }
                } else if (g_Ball.deadBallReason == DEAD_BALL_REASON_OVERTHROW) {
                    if (g_RunningLogic._02 & 0x1100) {
                        hit = 1;
                    } else {
                        if (g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD &&
                            g_Runners[1].baseReachedAtTimeOfThrow >= 2) {
                            hit = 1;
                        }
                        if (g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD &&
                            g_Runners[0].baseReachedAtTimeOfThrow >= 2) {
                            hit = 1;
                        }
                    }
                }
                if (plays->_61 == 3 && !g_FieldingLogic._107) {
                    bss->_48 = 0;
                } else if (g_Scores._A0 < g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0]) {
                    bss->_48 = 0;
                } else if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN || hit) {
                    bss->_48 = 0;
                } else {
                    bss->_48 = 1;
                    bss->_47 = 0;
                }
            }
            break;
        case 9:
            if (plays->_24 == 1) {
                bss->_47 = 2;
                bss->_48 = 0;
            } else if (g_FieldingLogic._107) {
                if (g_Strikes.outs >= 3) {
                    bss->_48 = 0;
                } else if (g_Pitcher.strikeOutOrWalk == 1) {
                    bss->_48 = 0;
                } else {
                    bss->_48 = 1;
                    bss->_47 = 0;
                }
            } else {
                bss->_48 = 0;
            }
            break;
        case 10:
            if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] > g_Scores._A0 &&
                runners[3].furthestBaseForcedToGoToOnWalk && g_Ball.maybeBuntInd) {
                result = 1;
            }
            if (result) {
                bss->_47 = 2;
                bss->_48 = 0;
            } else if (g_FieldingLogic._107) {
                if (g_Strikes.outs >= 3) {
                    bss->_48 = 0;
                } else if (g_Pitcher.strikeOutOrWalk == 1) {
                    bss->_48 = 0;
                } else if (runners[3].runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD) {
                    bss->_48 = 0;
                } else {
                    bss->_48 = 1;
                    bss->_47 = 0;
                }
            } else {
                bss->_48 = 0;
            }
            break;
        case 11:
            if (g_FieldingLogic._107 == 1 || g_FieldingLogic._107 == 2) {
                if ((runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD || runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) &&
                    runners[1].currentBase > 1) {
                    result = 1;
                }
                if (runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
                    result = 2;
                }
            }
            if (result == 2) {
                bss->_47 = 1;
                bss->_48 = 0;
            } else if (result) {
                bss->_47 = 2;
                bss->_48 = 0;
            } else if (g_FieldingLogic._107) {
                if (g_Strikes.outs >= 3) {
                    bss->_48 = 0;
                } else if (g_Pitcher.strikeOutOrWalk == 1) {
                    bss->_48 = 0;
                } else {
                    bss->_48 = 1;
                    bss->_47 = 0;
                }
            } else {
                bss->_48 = 0;
            }
            break;
        case 12:
            if (g_GameLogic.EventTriggers_EndOfGame) {
                if ((g_GameLogic.homeTeamInd ^ (g_Scores._A4 == g_d_GameSettings.humanTeamNumber)) &&
                    g_Scores._A4 != 2) {
                    bss->_47 = 2;
                } else {
                    bss->_47 = 1;
                }
                bss->_48 = 0;
            } else if (g_Scores._00 >= g_Scores._AA && g_Scores._AD) {
                if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN &&
                    g_Scores._A0 + g_RunningLogic._12 > g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0]) {
                    if (g_GameLogic.teamBatting == g_d_GameSettings.humanTeamNumber) {
                        bss->_47 = 2;
                    }
                    bss->_48 = 0;
                } else if (g_Strikes.outs >= 2 && g_Pitcher.strikeOutOrWalk == 1) {
                    if ((g_Scores._04[1][0] > g_Scores._04[0][0] &&
                         lbl_3_common_bss_37400._40 == g_GameLogic.teamBatting) ||
                        (g_Scores._04[1][0] < g_Scores._04[0][0] &&
                         lbl_3_common_bss_37400._40 == g_GameLogic.teamFielding)) {
                        bss->_47 = 2;
                    }
                    bss->_48 = 0;
                } else if (g_RunningLogic._10 == 4 &&
                           (g_Pitcher.strikeOutOrWalk == 2 || g_Pitcher.strikeOutOrWalk == 3)) {
                    if (g_Scores._04[1][0] == g_Scores._04[0][0]) {
                        if (g_GameLogic.teamBatting == g_d_GameSettings.humanTeamNumber) {
                            bss->_47 = 2;
                        }
                        bss->_48 = 0;
                    } else {
                        bss->_48 = 1;
                        bss->_47 = 0;
                    }
                } else {
                    bss->_48 = 1;
                    bss->_47 = 0;
                }
            } else {
                bss->_48 = 1;
                bss->_47 = 0;
            }
            break;
    }
    if (bss->_47 == 2) {
        if (bss->_46 == 2 || bss->_46 == 1) {
            c = &tracker->characters[tracker->_43C0];
            bonus = lbl_80109420[bss->_46].bonus[bonusIdx];
            for (i = 0; i < 9; i++) {
                if (bss->_12[i]._3 == 1) {
                    bss->_12[i]._2 = bonus;
                }
            }
            c->scoutFlagsAchieved += bonus;
            if (c->scoutFlagsAchieved > c->scoutFlagPointer->flags.byCaptain[level][mission]) {
                c->scoutFlagsAchieved = c->scoutFlagPointer->flags.byCaptain[level][mission];
            }
        } else {
            ApplyPendingScoutFlagAwards();
        }
    }
}

// .text:0x00164664 size:0x410 mapped:0x807A36F8
void GiveScoutFlagsInRosterOrder(void) {
    s32 n;
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    s32 bonus = lbl_80109420[bss->_46].bonus[0];
    u8 mission = tracker->_441C;
    u8 level = tracker->_4415;
    s16 ids[9];
    s32 i;
    BOOL found;
    ChallengeTrackingStruct* c;

    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    n = 0;
    found = RosterHasScoutFlagsLeft();
    if (bonus > 0 && found) {
        while (bonus > 0) {
            if (ids[n] != -1) {
                c = &tracker->characters[ids[n]];
                if (c->scoutFlagPointer->flags.byCaptain[level][mission] != 0 &&
                    c->scoutFlagsAchieved < c->scoutFlagPointer->flags.byCaptain[level][mission]) {
                    bonus--;
                    c->scoutFlagsAchieved++;
                }
            }
            n = (n + 1) % 9;
            if (!RosterHasScoutFlagsLeft()) {
                break;
            }
        }
    }
}

// .text:0x00164554 size:0x110 mapped:0x807A35E8
void ApplyPendingScoutFlagAwards(void) {
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    u8 mission = tracker->_441C;
    u8 level = tracker->_4415;
    s16 ids[9];
    s32 i;
    ChallengeTrackingStruct* c;

    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    for (i = 0; i < 9; i++) {
        if (ids[i] != -1 && bss->_12[i]._3 == 1) {
            c = &tracker->characters[ids[i]];
            if (c->scoutFlagPointer->flags.byCaptain[level][mission] != 0) {
                c->scoutFlagsAchieved += bss->_12[i]._2;
                if (c->scoutFlagsAchieved > c->scoutFlagPointer->flags.byCaptain[level][mission]) {
                    c->scoutFlagsAchieved = c->scoutFlagPointer->flags.byCaptain[level][mission];
                }
            }
        }
    }
}

// .text:0x0016440C size:0x148 mapped:0x807A34A0
void RecordSoloScoutFlagAward(void) {
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    u8 mission = tracker->_441C;
    u8 level = tracker->_4415;
    InMemBatterType* batter = &g_Batter;
    InMemPitcherType* pitcher = &g_Pitcher;
    s32 bonus = lbl_80109420[bss->_46].bonus[0];
    s16 ids[9];
    s32 i;
    s32 charID;
    ChallengeTrackingStruct* c;

    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    if (bss->_46 == 2) {
        charID = pitcher->charID;
    } else if (bss->_46 == 1) {
        charID = batter->charID;
    }
    for (i = 0; i < 9; i++) {
        if (charID == ids[i]) {
            c = &tracker->characters[ids[i]];
            if (c->scoutFlagPointer->flags.byCaptain[level][mission] != 0) {
                bss->_12[i]._1 = c->scoutFlagPointer->flags.byCaptain[level][mission];
                bss->_12[i]._0 = c->scoutFlagsAchieved;
                bss->_12[i]._2 = bonus;
                bonus = 0;
                bss->_12[i]._3 = 1;
                bss->_12[i]._4 = ids[i];
            }
        }
    }
}

// .text:0x00163E94 size:0x578 mapped:0x807A2F28
void RecordTeamScoutFlagAwards(void) {
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    u8 mission = tracker->_441C;
    u8 level = tracker->_4415;
    s32 bonus = lbl_80109420[bss->_46].bonus[0];
    s16 ids[9];
    s32 i;
    s32 n;
    BOOL found;
    ChallengeTrackingStruct* c;

    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    SnapshotRosterScoutFlags();
    n = rand() % 9;
    found = RosterHasScoutFlagsLeft();
    if (bonus > 0 && found) {
        while (bonus > 0) {
            if (ids[n] != -1) {
                c = &tracker->characters[ids[n]];
                if (bss->_00[n]._1 != 0 && bss->_00[n]._0 < bss->_00[n]._1) {
                    bonus--;
                    bss->_12[n]._1 = c->scoutFlagPointer->flags.byCaptain[level][mission];
                    bss->_12[n]._0 = c->scoutFlagsAchieved;
                    bss->_12[n]._2++;
                    bss->_12[n]._3 = 1;
                    bss->_12[n]._4 = ids[n];
                    bss->_00[n]._0++;
                }
            }
            n = (n + 1) % 9;
            if (!ScoutFlagSnapshotHasRoom()) {
                break;
            }
        }
    }
}

// .text:0x00163D34 size:0x160 mapped:0x807A2DC8
void SnapshotRosterScoutFlags(void) {
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    u8 mission = tracker->_441C;
    u8 level = tracker->_4415;
    s16 ids[9];
    s32 i;
    ChallengeTrackingStruct* c;

    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    for (i = 0; i < 9; i++) {
        if (ids[i] != -1) {
            c = &tracker->characters[ids[i]];
            if (c->scoutFlagPointer->flags.byCaptain[level][mission] != 0) {
                bss->_00[i]._0 = c->scoutFlagsAchieved;
                bss->_00[i]._1 = c->scoutFlagPointer->flags.byCaptain[level][mission];
            }
        }
    }
}

// .text:0x00163BD4 size:0x160 mapped:0x807A2C68
BOOL RosterHasScoutFlagsLeft(void) {
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    u8 mission = tracker->_441C;
    u8 level = tracker->_4415;
    s16 ids[9];
    s32 i;
    ChallengeTrackingStruct* c;
    BOOL ret;

    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    ret = FALSE;
    for (i = 0; i < 9; i++) {
        if (ids[i] != -1) {
            c = &tracker->characters[ids[i]];
            if (c->scoutFlagPointer->flags.byCaptain[level][mission] != 0 &&
                c->scoutFlagsAchieved < c->scoutFlagPointer->flags.byCaptain[level][mission]) {
                ret = TRUE;
            }
        }
    }
    return ret;
}

// .text:0x00163A7C size:0x158 mapped:0x807A2B10
BOOL MatchupPlayerHasScoutFlags(void) {
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    u8 mission = tracker->_441C;
    u8 level = tracker->_4415;
    InMemBatterType* batter = &g_Batter;
    InMemPitcherType* pitcher = &g_Pitcher;
    s16 ids[9];
    s32 i;
    BOOL ret;
    s32 charID;

    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    if (bss->_46 == 2) {
        charID = pitcher->charID;
    } else if (bss->_46 == 1) {
        charID = batter->charID;
    }
    for (i = 0; i < 9; i++) {
        if (charID == ids[i] && tracker->characters[ids[i]].scoutFlagPointer->flags.byCaptain[level][mission] != 0) {
            ret = TRUE;
        }
    }
    return ret;
}

// .text:0x00163948 size:0x134 mapped:0x807A29DC
BOOL ScoutFlagSnapshotHasRoom(void) {
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    s16 ids[9];
    s32 i;
    BOOL ret;

    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    ret = FALSE;
    for (i = 0; i < 9; i++) {
        if (ids[i] != -1 && bss->_00[i]._1 != 0 && bss->_00[i]._0 < bss->_00[i]._1) {
            ret = TRUE;
        }
    }
    return ret;
}

// .text:0x001637EC size:0x15C mapped:0x807A2880
void StarMissionRaiseRosterBests(void) {
    StarMissionCompletionTracker* tracker = &starMissionCompletionTracker;
    u8 mission = tracker->_441C;
    u8 level = tracker->_4415;
    s16 ids[9];
    s32 i;
    ChallengeTrackingStruct* c;

    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    for (i = 0; i < 9; i++) {
        if (ids[i] != -1) {
            c = &tracker->characters[ids[i]];
            if (c->scoutFlagPointer->flags.byCaptain[level][mission] != 0 &&
                c->scoutFlagsAchieved < c->scoutFlagPointer->flags.byCaptain[level][mission]) {
                c->scoutFlagsAchieved = c->scoutFlagPointer->flags.byCaptain[level][mission];
            }
        }
    }
}

// .text:0x00162D54 size:0xA98 mapped:0x807A1DE8
void StarMissionCheckGameEndEvents(void) {
    s32 i;
    s32 k;
    s32 side = lbl_3_common_bss_37400._40 ^ g_GameLogic.homeTeamInd;
    s32 id;
    s32 idx;
    s32 type;
    s16 flags;
    MissionGoal* m;

    if (g_d_GameSettings.bJMatchInd != 1) {
        if (lbl_3_common_bss_32A94._4C[side] == 1) {
            idx = lbl_80353A90.pitchers[lbl_3_common_bss_37400._40][0][0];
            id = gCharInfoTable[inMemRoster[lbl_3_common_bss_37400._40][idx].stats.CharID].baseId;
            m = gStarMissionDefs[gCharInfoTable[id].set];
            for (k = 0; k < 10; k++) {
                if (MISSION_STATUS(id, k) >= 0) {
                    type = m[k].type;
                    if (type == 7) {
                        if (lbl_3_common_bss_32A94._63[side] == 1) {
                            MISSION_STATUS(id, k) = -1;
                        }
                    } else if (type == 9 || type == 6) {
                        if (lbl_803535C8[lbl_3_common_bss_37400._40][idx]._18) {
                            if (type == 6) {
                                if (m[k].target == gCharInfoTable[gGameSetup.captains[1]].set) {
                                    MISSION_STATUS(id, k) = -1;
                                }
                            } else {
                                MISSION_STATUS(id, k) = -1;
                            }
                        }
                    } else if (type == 8) {
                        MISSION_STATUS(id, k) = -1;
                    }
                }
            }
        }
        for (k = 0; k < 9; k++) {
            id = gCharInfoTable[inMemRoster[lbl_3_common_bss_37400._40][k].stats.CharID].baseId;
            m = gStarMissionDefs[gCharInfoTable[id].set];
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    if (m[i].type == 25 && lbl_803537E4[lbl_3_common_bss_37400._40][k]._04 != 0 &&
                        lbl_803537E4[lbl_3_common_bss_37400._40][k]._05 * 10 /
                                lbl_803537E4[lbl_3_common_bss_37400._40][k]._04 >=
                            m[i].target) {
                        MISSION_STATUS(id, i) = -1;
                    }
                    if (m[i].type == 26 && lbl_803537E4[lbl_3_common_bss_37400._40][k]._0D == 0) {
                        MISSION_STATUS(id, i) = -1;
                    }
                }
            }
        }
        if (g_Scores._A4 == side) {
            type = gCharInfoTable[lbl_80353A90.mvpCharID].set;
            id = gCharInfoTable[lbl_80353A90.mvpCharID].baseId;
            m = gStarMissionDefs[type];
            for (k = 0; k < 10; k++) {
                if (MISSION_STATUS(id, k) >= 0 && m[k].type == 1) {
                    MISSION_STATUS(id, k) = -1;
                }
            }
            for (k = 0; k < 9; k++) {
                id = gCharInfoTable[inMemRoster[lbl_3_common_bss_37400._40][k].stats.CharID].baseId;
                m = gStarMissionDefs[gCharInfoTable[id].set];
                for (i = 0; i < 10; i++) {
                    if (MISSION_STATUS(id, i) >= 0 && m[i].type == 0 && g_d_GameSettings.StadiumID == m[i].target) {
                        MISSION_STATUS(id, i) = -1;
                    }
                }
            }
        } else {
            for (k = 0; k < 9; k++) {
                id = gCharInfoTable[inMemRoster[lbl_3_common_bss_37400._40][k].stats.CharID].baseId;
                m = gStarMissionDefs[gCharInfoTable[id].set];
                for (i = 0; i < 10; i++) {
                    if (MISSION_STATUS(id, i) == -1 && (m[i].flags & 1)) {
                        MISSION_STATUS(id, i) = 0;
                    }
                }
            }
        }
    }
    for (k = 0; k < 9; k++) {
        id = gCharInfoTable[inMemRoster[lbl_3_common_bss_37400._40][k].stats.CharID].baseId;
        m = gStarMissionDefs[gCharInfoTable[id].set];
        for (i = 0; i < 10; i++) {
            if (MISSION_STATUS(id, i) == -1) {
                flags = m[i].flags;
                if (flags & 2) {
                    if (g_d_GameSettings.challengeDifficulty < 1) {
                        MISSION_STATUS(id, i) = 0;
                    }
                } else if (flags & 4) {
                    if (g_d_GameSettings.challengeDifficulty < 2) {
                        MISSION_STATUS(id, i) = 0;
                    }
                } else if (flags & 8) {
                    if (g_d_GameSettings.challengeDifficulty < 3) {
                        MISSION_STATUS(id, i) = 0;
                    }
                }
            }
        }
    }
    for (k = 0; k < 9; k++) {
        id = gCharInfoTable[inMemRoster[lbl_3_common_bss_37400._40][k].stats.CharID].baseId;
        m = gStarMissionDefs[gCharInfoTable[id].set];
        for (i = 0; i < 10; i++) {
            if (MISSION_STATUS(id, i) == -1 &&
                (m[i].flags & 0x800) && gGameSetup.captains[1] != 9 && starMissionCompletionTracker._16C2 != 42) {
                MISSION_STATUS(id, i) = 0;
            }
        }
    }
    for (k = 0; k < 54; k++) {
        for (i = 0; i < 10; i++) {
            if (MISSION_STATUS(k, i) <= -1) {
                MISSION_STATUS(k, i) = -2;
            } else {
                MISSION_STATUS(k, i) = 0;
            }
        }
    }
}

// .text:0x0016230C size:0xA48 mapped:0x807A13A0
void StarMissionCheckAtBatEvents(s32 result, s32 streak) {
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    s32 i;
    s32 fielder;
    s32 j;
    s32 k;
    s32 id;
    s32 flags;
    s32 n;
    s32 team;
    MissionGoal* def;
    MissionGoal* m;
    BOOL done;

    if (bss->_40 == g_GameLogic.teamFielding) {
        id = gCharInfoTable[g_Pitcher.charID].baseId;
        m = gStarMissionDefs[gCharInfoTable[g_Pitcher.charID].set];
        for (i = 0; i < 10; i++) {
            if (MISSION_STATUS(id, i) >= 0) {
                def = &m[i];
                done = FALSE;
                if (def->type == 2) {
                    if (g_GameLogic.IsStarChance == 2) {
                        MISSION_STATUS(id, i)++;
                        if (MISSION_STATUS(id, i) >= def->target) {
                            MISSION_STATUS(id, i) = -1;
                        }
                    }
                } else {
                    for (j = 4; j < 13; j++) {
                        if (def->type == j) {
                            switch (j) {
                                case 4:
                                    if (result == 1 && def->target == gCharInfoTable[g_Batter.charID].set) {
                                        done = TRUE;
                                    }
                                    break;
                                case 5:
                                    if (result == 3 && def->target == gCharInfoTable[g_Batter.charID].set) {
                                        done = TRUE;
                                    }
                                    break;
                                case 10:
                                    if (result == 1) {
                                        MISSION_STATUS(id, i)++;
                                        if (MISSION_STATUS(id, i) >= def->target) {
                                            done = TRUE;
                                        }
                                    }
                                    break;
                            }
                            if (done) {
                                MISSION_STATUS(id, i) = -1;
                            }
                        }
                    }
                }
            }
        }
        for (fielder = 0; fielder < 9; fielder++) {
            id = gCharInfoTable[g_Fielders[fielder]._17A].baseId;
            m = gStarMissionDefs[gCharInfoTable[g_Fielders[fielder]._17A].set];
            for (j = 0; j < 10; j++) {
                if (MISSION_STATUS(id, j) >= 0 && m[j].type == 43 && g_Strikes.storedOuts + 2 <= g_Strikes.outs) {
                    def = &m[j];
                    for (k = 0, flags = 0; k < 5; k++) {
                        if (lbl_3_common_bss_32A94._10[k][0] >= 0) {
                            if (lbl_3_common_bss_32A94._10[k][0] == fielder) {
                                flags |= 1;
                            } else if (def->target ==
                                       gCharInfoTable[g_Fielders[lbl_3_common_bss_32A94._10[k][0]]._17A].set) {
                                flags |= 0x10;
                            }
                            if (k == 1 && lbl_3_common_bss_32A94._10[k][1] == 2) {
                                break;
                            }
                        }
                    }
                    if (flags == 0x11) {
                        MISSION_STATUS(id, j) = -1;
                    }
                }
            }
        }
    }
    if (bss->_40 == g_GameLogic.teamBatting) {
        id = gCharInfoTable[g_Batter.charID].baseId;
        m = gStarMissionDefs[gCharInfoTable[g_Batter.charID].set];
        for (i = 0; i < 10; i++) {
            if (MISSION_STATUS(id, i) >= 0) {
                def = &m[i];
                done = FALSE;
                if (def->type == 2) {
                    if (g_GameLogic.IsStarChance == 3 || g_GameLogic.stadiumStarObtained) {
                        MISSION_STATUS(id, i)++;
                        if (MISSION_STATUS(id, i) >= def->target) {
                            MISSION_STATUS(id, i) = -1;
                        }
                    }
                } else {
                    team = bss->_40;
                    for (j = 13; j <= 32; j++) {
                        if (def->type == j) {
                            switch (j) {
                                case 13:
                                    if (result == 10 && g_Scores._00 == def->target) {
                                        done = TRUE;
                                    }
                                    break;
                                case 14:
                                    if (result == 10 && streak >= def->target) {
                                        done = TRUE;
                                    }
                                    break;
                                case 15:
                                    if (result >= def->target + 6 && result <= 10) {
                                        done = TRUE;
                                    }
                                    break;
                                case 16:
                                    if (result >= 7 && result <= 10 && g_Pitcher.charID == def->target) {
                                        done = TRUE;
                                    }
                                    break;
                                case 17:
                                    if (result == 10 && def->target == gCharInfoTable[g_Pitcher.charID].set) {
                                        done = TRUE;
                                    }
                                    break;
                                case 18:
                                    if (streak != 0 && def->target == gCharInfoTable[g_Pitcher.charID].set) {
                                        done = TRUE;
                                    }
                                    break;
                                case 19:
                                    if (result >= 7 && result <= 10) {
                                        MISSION_STATUS(id, i)++;
                                        if (MISSION_STATUS(id, i) >= def->target) {
                                            done = TRUE;
                                        }
                                    }
                                    break;
                                case 20:
                                case 21:
                                    if (result == 13) {
                                        if (j == 21) {
                                            if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] >
                                                    g_Scores._A0 &&
                                                g_Runners[3].runnerOnFieldOrOutOrScored &&
                                                g_Runners[3].furthestBaseForcedToGoToOnWalk) {
                                                MISSION_STATUS(id, i)++;
                                                if (MISSION_STATUS(id, i) >= def->target) {
                                                    done = TRUE;
                                                }
                                            }
                                        } else {
                                            MISSION_STATUS(id, i)++;
                                            if (MISSION_STATUS(id, i) >= def->target) {
                                                done = TRUE;
                                            }
                                        }
                                    }
                                    break;
                                case 22:
                                    if (streak != 0) {
                                        MISSION_STATUS(id, i) += streak;
                                        if (MISSION_STATUS(id, i) >= def->target) {
                                            done = TRUE;
                                        }
                                    }
                                    break;
                                case 23:
                                    if (result == 10) {
                                        MISSION_STATUS(id, i)++;
                                        if (MISSION_STATUS(id, i) >= def->target) {
                                            done = TRUE;
                                        }
                                    }
                                    break;
                                case 30:
                                    if (result == 10) {
                                        for (k = 0; k < 9; k++) {
                                            if (def->target == gCharInfoTable[inMemRoster[team][k].stats.CharID].set &&
                                                lbl_803537E4[team][k]._09) {
                                                MISSION_STATUS(id, i) = -1;
                                                break;
                                            }
                                        }
                                    }
                                    break;
                                case 24:
                                    if (g_Ball.currentStarSwing2 && streak != 0) {
                                        MISSION_STATUS(id, i) += streak;
                                        if (MISSION_STATUS(id, i) >= def->target) {
                                            done = TRUE;
                                        }
                                    }
                                    break;
                                case 27:
                                    if (result >= 7 && result <= 10 && g_Batter.hitGeneralType == 1 &&
                                        g_Batter.chargeUp >= 1.0f && !g_Batter.nonCaptainStarSwingActivated) {
                                        MISSION_STATUS(id, i)++;
                                        if (MISSION_STATUS(id, i) >= def->target) {
                                            done = TRUE;
                                        }
                                    }
                                    break;
                                case 28:
                                    if (result == 10) {
                                        n = 0;
                                        for (k = 1; k < 4; k++) {
                                            if (g_Runners[k].runnerOnFieldOrOutOrScored &&
                                                (g_Runners[k].charID == 3 || g_Runners[k].charID == 39)) {
                                                n++;
                                            }
                                        }
                                        if (n == 2) {
                                            done = TRUE;
                                        }
                                    }
                                    break;
                                case 29:
                                    if (result >= 7 && result <= 10 && g_Batter.hitGeneralType == 3) {
                                        MISSION_STATUS(id, i)++;
                                        if (MISSION_STATUS(id, i) >= def->target) {
                                            done = TRUE;
                                        }
                                    }
                                    break;
                            }
                            if (done) {
                                MISSION_STATUS(id, i) = -1;
                            }
                        }
                    }
                }
            }
        }
        if (result == 10) {
            for (k = 0; k < 9; k++) {
                id = gCharInfoTable[inMemRoster[lbl_3_common_bss_37400._40][k].stats.CharID].baseId;
                m = gStarMissionDefs[gCharInfoTable[inMemRoster[lbl_3_common_bss_37400._40][k].stats.CharID].set];
                for (i = 0; i < 10; i++) {
                    if (MISSION_STATUS(id, i) >= 0 &&
                        m[i].type == 30 && m[i].target == gCharInfoTable[g_Batter.charID].set &&
                        lbl_803537E4[lbl_3_common_bss_37400._40][k]._09) {
                        MISSION_STATUS(id, i) = -1;
                    }
                }
            }
        }
    }
}

// .text:0x00162080 size:0x28C mapped:0x807A1114
void StarMissionCheckPitchEvents(void) {
    StarMissionPlayState* bss = &lbl_3_common_bss_37400;
    s32 i;
    s32 j;
    s32 id;
    MissionGoal* def;
    MissionGoal* m;
    BOOL done;

    if (bss->_40 == g_GameLogic.teamFielding) {
        id = gCharInfoTable[g_Pitcher.charID].baseId;
        m = gStarMissionDefs[gCharInfoTable[g_Pitcher.charID].set];
        for (i = 0; i < 10; i++) {
            if (MISSION_STATUS(id, i) >= 0) {
                def = &m[i];
                done = FALSE;
                if (def->type == 3) {
                    if (g_Pitcher.starPitchType) {
                        MISSION_STATUS(id, i) |= 1;
                        if (MISSION_STATUS(id, i) == 0x11) {
                            MISSION_STATUS(id, i) = -1;
                        }
                    }
                } else {
                    for (j = 4; j < 13; j++) {
                        if (def->type == j) {
                            switch (j) {
                            case 11:
                                if (g_Pitcher.starPitchType) {
                                    MISSION_STATUS(id, i)++;
                                    if (MISSION_STATUS(id, i) >= def->target) {
                                        done = TRUE;
                                    }
                                }
                                break;
                            case 12:
                                if (g_Pitcher.ChargePitchType == 3) {
                                    MISSION_STATUS(id, i)++;
                                    if (MISSION_STATUS(id, i) >= def->target) {
                                        done = TRUE;
                                    }
                                }
                                break;
                            }
                            if (done) {
                                MISSION_STATUS(id, i) = -1;
                            }
                        }
                    }
                }
            }
        }
    }
    if (bss->_40 == g_GameLogic.teamBatting) {
        id = gCharInfoTable[g_Batter.charID].baseId;
        m = gStarMissionDefs[gCharInfoTable[g_Batter.charID].set];
        for (i = 0; i < 10; i++) {
            if (MISSION_STATUS(id, i) >= 0) {
                if (m[i].type == 3 && g_Ball.currentStarSwing2) {
                    MISSION_STATUS(id, i) |= 0x10;
                    if (MISSION_STATUS(id, i) == 0x11) {
                        MISSION_STATUS(id, i) = -1;
                    }
                }
                if (m[i].type == 2 && (g_GameLogic.IsStarChance == 3 || g_GameLogic.stadiumStarObtained)) {
                    MISSION_STATUS(id, i)++;
                    if (MISSION_STATUS(id, i) >= m[i].target) {
                        MISSION_STATUS(id, i) = -1;
                    }
                }
            }
        }
    }
}

// .text:0x00161588 size:0xAF8 mapped:0x807A061C
void StarMissionEvent(s32 event, s32 player) {
    s32 i;
    s32 id;
    s32 set;

    id = gCharInfoTable[inMemRoster[lbl_3_common_bss_37400._40][player].stats.CharID].baseId;
    set = gCharInfoTable[inMemRoster[lbl_3_common_bss_37400._40][player].stats.CharID].set;
    switch (event) {
        case 0:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 31:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 32:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 37:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                    }
                }
            }
            break;
        case 2:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 33:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                        case 34:
                            if (g_Ball.AtBat_ContactResult == 3) {
                                MISSION_STATUS(id, i)++;
                                if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                    MISSION_STATUS(id, i) = -1;
                                }
                            }
                            break;
                        case 35:
                            break;
                        case 36:
                            if (g_Ball.currentStarSwing == 5 || g_Ball.currentStarSwing == 6) {
                                MISSION_STATUS(id, i)++;
                                if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                    MISSION_STATUS(id, i) = -1;
                                }
                            }
                            break;
                    }
                }
            }
            break;
        case 4:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 35:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                    }
                }
            }
            break;
        case 5:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 38:
                            if (g_Ball.AtBat_ContactResult == 3) {
                                MISSION_STATUS(id, i)++;
                                if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                    MISSION_STATUS(id, i) = -1;
                                }
                            }
                            break;
                    }
                }
            }
            break;
        case 6:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 39:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                    }
                }
            }
            break;
        case 7:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 40:
                            if (gStarMissionDefs[set][i].target ==
                                gCharInfoTable[g_Fielders[g_Ball.fielderBeingThrownTo]._17A].set) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                    }
                }
            }
            break;
        case 8:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 41:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                    }
                }
            }
            break;
        case 9:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 42:
                            if (g_Ball.AtBat_ContactResult == 3) {
                                MISSION_STATUS(id, i)++;
                                if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                    MISSION_STATUS(id, i) = -1;
                                }
                            }
                            break;
                    }
                }
            }
            break;
        case 10:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 44:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                    }
                }
            }
            break;
        case 11:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 45:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                    }
                }
            }
            break;
        case 12:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 46:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                MISSION_STATUS(id, i) = -1;
                            }
                            break;
                    }
                }
            }
            break;
    }
}
