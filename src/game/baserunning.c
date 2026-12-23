#include "game/baserunning.h"
#include "game/ai_parameters.h"
#include "game/roster_state.h"
#include "game/pause_state.h"
#include "game/gameplay_tables.h"
#include "game/UnknownHomes_Game.h"
#include "game/pad_input.h"
#define REP_HEADER_DATA repHeaderData_3_13B8
#include "header_rep_data.h"
#include "game/spline.h"
#include "game/player_constants.h"
#include "game/game_math.h"
#include "game/star_missions.h"
#include "game/fielding_effects.h"
#include "game/game_camera.h"
#include "game/m_sound.h"
#include "game/stadium_collision.h"
#include "game/fielder_with_ball.h"
#include "game/minigame_flow.h"
#include "game/fielding.h"
#include "game/play_call_queue.h"
#include "game/game_flow.h"
#include "game/play_state.h"
#include "game/game_enums.h"
#include "static/model_work.h"
#include "static/UnknownHomes_Static.h"

extern f32 lbl_3_data_218BC[18];
extern s16 lbl_3_data_21904[12];
extern f32 lbl_3_data_2191C[2];

// .text:0x0008A958 size:0x73C mapped:0x806C99EC
void RunnersUpdate(void) {
    int i;

    FielderCatchUpdate();
    RunnersUpdateMovementRestrictions();
    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
        RunnersUpdateDuringPitch();
    } else if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
        RunnersUpdateDuringPlay();
    }
    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];

        if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE) {
            RunnerUpdateStep(i);
            r->distanceFromBall = VEC_DISTANCE_XZ(&g_Ball.AtBat_Contact_BallPos, &r->position);
        }
    }
    RunnersUpdateAfterMovement();
}

// .text:0x0008A7B4 size:0x1A4 mapped:0x806C9848
void RunnersUpdateDuringPitch(void) {
    if (g_GameLogic.battingAIInd[g_GameLogic.homeTeamBattingInd_fieldingTeam] != 0) {
        RunnerAIUpdateSteals();
    } else {
        RunnersReadStealInput();
    }
    RunnersUpdateSteals();
}

// .text:0x0008A618 size:0x19C mapped:0x806C96AC
void RunnersUpdateDuringPlay(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && g_GameLogic.FrameCountOfCurrentPitch < g_RunningLogic._14 &&
        g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_BASERUNNING && g_FieldingLogic._107 == 0) {
        return;
    }
    if (g_FieldingLogic._10E != 0) {
        return;
    }
    if (g_GameLogic.battingAIInd[g_GameLogic.homeTeamBattingInd_fieldingTeam] == 0) {
        RunnersReadBaserunningInput();
    } else {
        RunnerAIUpdateDuringPlay();
    }
    RunnersEndSteals();
}

// .text:0x0008A5A4 size:0x74 mapped:0x806C9638
void RunnersInitConstants(void) {
    int i;

    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        r->rosterID = -1;
        r->_121 = 10;
        r->delayBeforeStartingToRun = 30;
        r->leadoffDistancePercent = 0.1f;
        r->someCollisionCheck = 0;
    }
}

// .text:0x0008A4E4 size:0xC0 mapped:0x806C9578
void RunnersPlaceOnBases(void) {
    int i;

    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        r->position.x = lbl_3_data_4A34[i].x;
        r->position.z = lbl_3_data_4A34[i].z;
        r->velocity.x = 0.0f;
        r->velocity.y = 0.0f;
        r->velocity.z = 0.0f;
        r->startingBase_baseAchieved = i;
        r->currentBase = i;
        r->nextBase = (i + 1) & 3;
        r->baseStandingOn = i;
        r->baseRunningTowards = 0xFF;
        r->leadOffStatus = 0;
    }
}

// .text:0x0008A4C8 size:0x1C mapped:0x806C955C
void RunnerPlaceBatterAtPlate(void) {
    g_Runners[0].position.x = g_Batter.batterPos.x;
    g_Runners[0].position.z = g_Batter.batterPos.z;
}

// .text:0x0008A350 size:0x178 mapped:0x806C93E4
void ResetRunnersToBases(void) {
    int i;

    for (i = 1; i < 4; i++) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || g_d_GameSettings.bJMatchInd != 1 ||
            g_Runners[i].rosterID < 0) {
            g_Runners[i].rosterID = -1;
            g_Runners[i].battingHand = 0;
            g_Runners[i].runnerDidntReachOnError = 0;
            g_Runners[i].pitcherWhoLetRunnerOnBase = -1;
        }
    }
    g_RunningLogic._15 = 0;
    RunnersPlaceOnBases();
}

// .text:0x0008A1D8 size:0x178 mapped:0x806C926C
void RunnersInit(void) {
    int i;

    RunnersPlaceOnBases();
    if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_BATTING) {
        for (i = 1; i < 4; i++) {
            InMemRunnerType* r = &g_Runners[i];
            if (r->rosterID >= 0) {
                setInMemRunnerConstants(r->rosterID, i);
            } else {
                r->runnerOnFieldOrOutOrScored = RUNNER_STATUS_NONE;
            }
        }
    }
    setInMemRunnerConstants(g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam]
                                                         [g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam]][0],
               0);
}

// .text:0x000899BC size:0x81C mapped:0x806C8A50
// dest[i + 1] for the runner on third writes past dest, as the target's 0x30-byte frame shows
void RunnersSettleOnBases(void) {
    int dest[4];
    int i;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Strikes.outs >= 3) {
        for (i = 0; i < 4; i++) {
            g_Runners[i].runnerOnFieldOrOutOrScored = RUNNER_STATUS_NONE;
            g_Runners[i].rosterID = -1;
        }
    }
    for (i = 0; i < 4; i++) {
        dest[i] = -1;
        g_RunningLogic._06[i] = -1;
    }
    if (g_Pitcher.strikeOutOrWalk == 2 && g_FieldingLogic._107 != 0) {
        for (i = 3; i >= 1; i--) {
            if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD ||
                g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_WALK_WHILE_STEALING) {
                if (g_Runners[i].currentBase == i && g_Runners[i].forcedToAdvanceInd != 0) {
                    dest[i + 1] = i;
                } else {
                    dest[g_Runners[i].currentBase] = i;
                }
            }
        }
        dest[1] = 0;
        for (i = 3; i >= 0; i--) {
            RunnerCarryOverToSlot(dest[i], i);
        }
        return;
    }
    if (g_Ball.maybebuntOn2Strikes != 0) {
        dest[3] = 3;
        RunnerCarryOverToSlot(3, 3);
        dest[2] = 2;
        RunnerCarryOverToSlot(2, 2);
        dest[1] = 1;
        RunnerCarryOverToSlot(1, 1);
        return;
    }
    if (g_Pitcher.strikeOutOrWalk == 3) {
        if (g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_NONE) {
            dest[3] = 3;
            RunnerCarryOverToSlot(3, 3);
            dest[2] = 2;
            RunnerCarryOverToSlot(2, 2);
        } else if (g_Runners[2].runnerOnFieldOrOutOrScored == RUNNER_STATUS_NONE) {
            dest[2] = 1;
            RunnerCarryOverToSlot(1, 2);
            dest[3] = 3;
            RunnerCarryOverToSlot(3, 3);
        } else {
            dest[3] = 2;
            RunnerCarryOverToSlot(2, 3);
            dest[2] = 1;
            RunnerCarryOverToSlot(1, 2);
        }
        dest[1] = 0;
        RunnerCarryOverToSlot(0, 1);
        return;
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_GROUND_RULE_DOUBLE) {
        dest[3] = 1;
        RunnerCarryOverToSlot(1, 3);
        dest[2] = 0;
        RunnerCarryOverToSlot(0, 2);
        dest[1] = -1;
        RunnerCarryOverToSlot(-1, 1);
        return;
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_OVERTHROW) {
        if (g_Runners[1].baseReachedAtTimeOfThrow >= 0 &&
            g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD &&
            g_Runners[1].baseReachedAtTimeOfThrow == 1) {
            dest[3] = 1;
        }
        if (g_Runners[0].baseReachedAtTimeOfThrow >= 0 &&
            g_Runners[0].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            int base = g_Runners[0].baseReachedAtTimeOfThrow + 2;
            if (base < 4) {
                if (dest[3] >= 0 && base == 3) {
                    base--;
                }
                dest[base] = 0;
            }
        }
        for (i = 3; i >= 1; i--) {
            RunnerCarryOverToSlot(dest[i], i);
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD ||
            g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_WALK_WHILE_STEALING) {
            dest[g_Runners[i].currentBase] = i;
        }
    }
    for (i = 3; i >= 1; i--) {
        RunnerCarryOverToSlot(dest[i], i);
    }
}

// .text:0x00089914 size:0xA8 mapped:0x806C89A8
void RunnerCarryOverToSlot(int from, int to) {
    InMemRunnerType* src = &g_Runners[from];
    InMemRunnerType* dst = &g_Runners[to];

    if (from >= 0 && from <= 3) {
        if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING && from == 0) {
            dst->rosterID = g_Practice.rosterID;
        } else {
            dst->rosterID = src->rosterID;
            dst->battingHand = src->battingHand;
            dst->runnerDidntReachOnError = src->runnerDidntReachOnError;
            dst->pitcherWhoLetRunnerOnBase = src->pitcherWhoLetRunnerOnBase;
        }
        g_RunningLogic._06[from] = to;
    } else {
        dst->rosterID = -1;
        dst->runnerDidntReachOnError = 0;
        dst->pitcherWhoLetRunnerOnBase = -1;
    }
}

// .text:0x000898BC size:0x58 mapped:0x806C8950
void RunnerAssignRosterPlayer(int runner, int rosterID) {
    InMemRunnerType* r = &g_Runners[runner];

    r->rosterID = rosterID;
    r->battingHand = inMemRoster[g_GameLogic.teamBatting][rosterID].stats.FieldingArm;
    if (r->battingHand == 2) {
        r->battingHand = 0;
    }
}

// .text:0x00089864 size:0x58 mapped:0x806C88F8
void RunnerAdvanceBases(int runner, int bases) {
    InMemRunnerType* r = &g_Runners[runner];

    r->currentBase += bases;
    r->nextBase = (r->currentBase + 1) & 3;
    if (r->currentBase >= 4) {
        r->runnerOnFieldOrOutOrScored = RUNNER_STATUS_SCORED_DURING_PLAY;
        g_Scores._9C++;
    }
}

// .text:0x0008913C size:0x728 mapped:0x806C81D0
void RunnersResetState(void) {
    int i;
    InMemRunnerType* r;

    g_RunningLogic._02 = 0;
    g_RunningLogic._00 = 0;
    g_RunningLogic._10 = 0;
    g_RunningLogic._14 = 20;
    g_RunningLogic._1F = -1;
    g_Runners[0].position.x = g_Batter.batterPos.x;
    g_Runners[0].position.z = g_Batter.batterPos.z;
    for (i = 0; i < 4; i++) {
        r = &g_Runners[i];
        if (r->rosterID >= 0) {
            r->runnerOnFieldOrOutOrScored = RUNNER_STATUS_ON_FIELD;
            g_RunningLogic._02 |= 1 << (i * 4);
            g_RunningLogic._00 |= 1 << (i * 4);
            g_RunningLogic._10++;
        } else {
            r->runnerOnFieldOrOutOrScored = RUNNER_STATUS_NONE;
        }
        r->baseStandingOn = -1;
        r->currentBase = i;
        r->nextBase = (i + 1) & 3;
        r->tagUpInd = TAG_UP_TYPE_NONE;
        r->restrictedMovementCodes = 0;
        r->relatedToRunnerPos = 0;
        r->outType = 0;
        r->forceOutCd = FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE;
        r->isEligibleToScore = 1;
        r->furthestBaseForcedToGoToOnWalk = 0;
        r->framesSinceStealStarted = 0;
        r->batterStayInBattersBoxReason = 0;
        r->baseOfFailedBodyCheck = -1;
        r->timeStandingOnBase = 0;
        r->framesSinceOut = 0;
        r->baseNumberEarned_NotIncludingFieldersChoice = -1;
        r->stealingStatus = 0;
        r->framesSinceStealInput = 0;
        r->unused_someBaseNum = -1;
        r->unused_const_1 = 1;
        r->stamina = lbl_3_data_4C54[9];
        r->staminaMult = 1.0f;
        r->accelerationStaminaEffect = 1.0f;
        r->accelerationStaminaEffectWhileChangingDirection = 1.0f;
        if (i == 0) {
            r->runningAngle = PI;
        }
        if (i >= 1) {
            r->runningAngle = lbl_3_data_4B58[i].x;
        }
        r->distanceFromBall = VEC_DISTANCE_XZ(&g_Ball.AtBat_Contact_BallPos, &r->position);
        r->groundVelocity[0] = 0.0f;
        r->groundVelocity[1] = 0.0f;
        r->groundVelocity[2] = 0.0f;
        r->groundVelocity[3] = 0.0f;
        r->acceleration = 0.0f;
        r->percentRanPerFrame_slideAdj = 0.0f;
        r->slidingAdjustment_backwards = 0.03f;
        r->slidingAdjustment_forwards = 0.03f;
        r->roundingStrengthPercent = 0.0f;
        r->mashVeloAdjustment = 0.0f;
        r->mashPercent = 0.0f;
        r->actionFrames_countUp = 0;
        r->actionFrames_countDown = 0;
        r->_110 = 0;
        r->framesSinceLastDirectionChange = 0;
        r->slideHomeFrames_CountDown = 0;
        r->runningDirectionDesired = 0;
        r->nextDirectionBeingProcessed = 0;
        r->runningDirectionCode = 0;
        r->offsetFromNormalRunningPathInd = 0;
        r->actionCode = 0;
        r->actionStage = 0;
        r->forceOutType_unsed = 0;
        r->baseRoundingState = 0;
        r->overrun1st_doneChecking = 0;
        r->overRun1BStage = 0;
        r->overrunning1BIndicator = 0;
        r->overrunBaseStage = 0;
        r->offsetPositionForRoundingInd = 0;
        r->roundingInitiaializedInd = 0;
        r->runningToDugoutInd = 0;
        r->runningToDugoutStage = 0;
        r->turnaroundCode = 0;
        r->turningAroundInd = 0;
        r->framesSinceLastMash = 0;
        r->someCountdown_unused = 0;
        r->_151 = 0;
        r->scoredOnGRD = 0;
        if (r->rosterID >= 0) {
            r->runningDirectionCode = 2;
        }
        r->runnerDirectionCode_stored = r->runningDirectionCode;
        if (r->leadOffStatus == 0) {
            if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BASERUNNING) {
                r->leadOffStatus = 0;
            } else {
                r->leadOffStatus = 1;
            }
            r->leadoffDurationFrames = 0;
            r->leadOffTotalFrameCountDown = 45;
            RunnerSetBase(i, i);
        }
    }
    g_AiLogic._44 = lbl_3_data_1C58[g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam]][1];
    g_AiLogic._77 = 0;
    g_RunningLogic._12 = g_RunningLogic._10;
    g_RunningLogic._15 = 0;
    if (g_RunningLogic._02 & 0x1000) {
        g_RunningLogic._15 = 1;
    }
    if (g_RunningLogic._02 & 0x100) {
        g_RunningLogic._15++;
    }
    for (i = 1; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_NONE) {
            g_Runners[i].forcedToAdvanceInd = 0;
        } else if (g_Runners[i - 1].forcedToAdvanceInd != 0) {
            g_Runners[i].forcedToAdvanceInd = 1;
        } else {
            g_Runners[i].forcedToAdvanceInd = 0;
        }
    }
    g_Runners[0].forcedToAdvanceInd = 1;
    g_Runners[0].unused_AIRelated = 1;
    g_Runners[0].battingHand = g_Batter.batterHand;
    g_Runners[0].runnerDidntReachOnError = 1;
    g_Runners[0].pitcherWhoLetRunnerOnBase =
        g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0];
    g_Runners[0].batterStayInBattersBoxReason = 1;
    g_Runners[0].position.x = g_Batter.batterPos.x;
    g_Runners[0].position.y = 0.0f;
    g_Runners[0].position.z = g_Batter.batterPos.z;
    g_Runners[0].positionStored.x = g_Runners[0].position.x;
    g_Runners[0].positionStored.y = g_Runners[0].position.y;
    g_Runners[0].positionStored.z = g_Runners[0].position.z;
    for (i = 1; i < 4; i++) {
        g_Runners[i].positionStored.x = g_Runners[i].position.x;
        g_Runners[i].positionStored.y = g_Runners[i].position.y;
        g_Runners[i].positionStored.z = g_Runners[i].position.z;
    }
    if (g_Batter.batterHand == 0) {
        g_RunningLogic._0E = (int)(28.0f / g_Runners[0].maximumBaseVelocity) + 35;
    } else {
        g_RunningLogic._0E = (int)(26.5f / g_Runners[0].maximumBaseVelocity) + 35;
    }
    g_RunningLogic._0E += 20;
    g_Batter.runnersOnBase = 0;
    g_Batter.chemLinksOnBase = 0;
    for (i = 1; i < 4; i++) {
        r = &g_Runners[i];
        if (r->rosterID >= 0 && GetCharChemistry(g_GameLogic.teamBatting, g_Batter.charID, r->charID) >= lbl_3_data_4638[3]) {
            g_Batter.chemLinksOnBase++;
            g_Batter.runnersOnBase |= 1 << (i - 1);
        }
    }
}

// .text:0x0008911C size:0x20 mapped:0x806C81B0
void RunnersClearLeadOff(void) {
    g_Runners[0].leadOffStatus = 0;
    g_Runners[1].leadOffStatus = 0;
    g_Runners[2].leadOffStatus = 0;
    g_Runners[3].leadOffStatus = 0;
}

// .text:0x00089028 size:0xF4 mapped:0x806C80BC
void RunnersStartOnWalkOrStrikeout(void) {
    int i;

    g_Runners[0].leadOffStatus = 0;
    g_Runners[1].leadOffStatus = 0;
    g_Runners[2].leadOffStatus = 0;
    g_Runners[3].leadOffStatus = 0;
    for (i = 1; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        r->unused_AIRelated = 0;
        r->tagUpInd = TAG_UP_TYPE_NONE;
        if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            RunnerCommandDirection(i, RUN_DIRECTION_COMMAND_ADVANCE);
        }
    }
    if (g_Strikes.balls >= 4) {
        g_Runners[0].runnerOnFieldOrOutOrScored = RUNNER_STATUS_WALK_WHILE_STEALING;
    } else if (g_FieldingLogic._107 == 4) {
        g_Runners[0].runnerOnFieldOrOutOrScored = RUNNER_STATUS_ON_FIELD;
        RunnerCommandDirection(0, RUN_DIRECTION_COMMAND_ADVANCE);
    } else {
        g_Runners[0].runnerOnFieldOrOutOrScored = RUNNER_STATUS_SCORED_DEAD_BALL;
    }
}

// .text:0x00088F98 size:0x90 mapped:0x806C802C
void RunnersStartOnHit(void) {
    int i;

    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        if (i == 0) {
            RunnerCommandDirection(i, RUN_DIRECTION_COMMAND_ADVANCE);
        }
        if (i == 0) {
            r->unused_AIRelated = 1;
        } else {
            r->unused_AIRelated = 0;
            if (g_Strikes.storedOuts < 2) {
                r->tagUpInd = TAG_UP_TYPE_IN_AIR;
            } else {
                r->tagUpInd = TAG_UP_TYPE_NONE;
            }
        }
    }
}

// .text:0x00088D88 size:0x210 mapped:0x806C7E1C
void RunnerCallOut(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    int i;

    if (g_Strikes.outs < 3 && g_GameLogic.EventTriggers_EndOfGame == 0 &&
        r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
        if (g_GameLogic.freeFieldingPracticeInd == 0) {
            g_Strikes.outs++;
        } else if ((g_Practice.practiceType_2 == 2 && g_Practice.practiceLevel == 1) || g_Practice.practiceLevel == 7 ||
                   g_Practice.practiceLevel == 6) {
            g_Strikes.outs++;
        }
        if (g_Ball.maybeBuntInd != 0 && g_Strikes.strikes >= 3) {
            QueuePlayCall(22, 0);
        } else if (r->fractionalBasesRan >= 3.8f && g_Ball.baseBallAndFielderAreOn == 0) {
            QueuePlayCall(1, 1);
        } else {
            QueuePlayCall(1, 0);
        }
        for (i = 0; i < 3; i++) {
            if (g_Strikes.runnerIndexForEachOutThisPitch[i] == -1) {
                g_Strikes.runnerIndexForEachOutThisPitch[i] = runner;
                break;
            }
        }
        if (g_Strikes.outs == 3) {
            if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
                g_Strikes.forcedOutToEndInningInd = 1;
            } else {
                GameUpdateScoreAfterPlay(1);
            }
            GameCheckEndOfGame(0);
            if (g_GameLogic.EventTriggers_EndOfGame != 0) {
                QueuePlayCall(13, 0);
            } else {
                QueuePlayCall(5, 0);
            }
        }
        r->runnerOnFieldOrOutOrScored = RUNNER_STATUS_OUT_DURING_PLAY;
    }
}

// .text:0x00088C24 size:0x164 mapped:0x806C7CB8
void RunnersUpdateAfterMovement(void) {
    RunnersUpdateBatterHoldAndVelocity();
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        RunnersUpdateHeadings();
    } else {
        RunnersCheckOuts();
        RunnersUpdateForceStates();
        RunnersUpdateScoringEligibility();
        RunnersUpdateFacing();
    }
    RunnersUpdateBaseFlags();
}

// .text:0x00088B18 size:0x10C mapped:0x806C7BAC
void RunnersUpdateForceStates(void) {
    int i;
    int state = 0;

    if (g_FieldingLogic._107 != 0 && g_FieldingLogic._107 != 4) {
        state = 1;
    }
    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        if (r->forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
            state = 2;
            continue;
        }
        r->forceOutCd = FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE;
        if (g_Ball.AtBat_ContactResult < BALL_RESULT_TYPE_IN_AIR || g_FieldingLogic._108 != 0) {
            continue;
        }
        if (state != 0) {
            if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_NONE) {
                state = 1;
            }
            if (state == 2 && r->startingBase_baseAchieved == r->currentBase) {
                r->forceOutCd = -1;
            }
        } else if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            if (r->baseStandingOn >= 0 && r->baseStandingOn == ((r->startingBase_baseAchieved + 1) & 3)) {
                continue;
            }
            if (r->startingBase_baseAchieved == r->currentBase) {
                r->forceOutCd = FORCE_OUT_TYPE_FORCED_TO_ADVANCE;
            }
        } else {
            state = 1;
        }
    }
}

// .text:0x000889FC size:0x11C mapped:0x806C7A90
void RunnersUpdateScoringEligibility(void) {
    int i;

    for (i = 0; i < 4; i++) {
        int result = g_Ball.AtBat_ContactResult;

        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            if ((result == BALL_RESULT_TYPE_CAUGHT || g_FieldingLogic._108 == 2) &&
                g_Ball.landingSpotZoneAwayFromHome <= 1) {
                g_Runners[i].isEligibleToScore = 0;
            } else if (g_Ball.ballZoneAwayFromHome <= 1 && g_Ball.ballState != 0 && (u16)result > 1) {
                if (g_Runners[i].currentBase != 0 && g_Runners[i].currentBase < 3) {
                    g_Runners[i].isEligibleToScore = 0;
                }
            }
        }
    }
}

// Credits the throwing fielder with the out
static inline void creditThrowOut(void) {
    if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._40 == g_GameLogic.teamFielding &&
        g_Ball.throwingFielder >= 0 && g_FieldingLogic._141 != 0) {
        StarMissionEvent(8, g_Fielders[g_Ball.throwingFielder]._178);
    }
}

// .text:0x00088408 size:0x5F4 mapped:0x806C749C
void RunnersCheckOuts(void) {
    InMemRunnerType* r;
    int i;

    if (g_Strikes.outs < 3) {
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED ||
            g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL ||
            g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FIELDED) {
            g_Runners[0].tagUpInd = TAG_UP_TYPE_NONE;
            g_Runners[1].tagUpInd = TAG_UP_TYPE_NONE;
            g_Runners[2].tagUpInd = TAG_UP_TYPE_NONE;
            g_Runners[3].tagUpInd = TAG_UP_TYPE_NONE;
        }
        if (g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_FOUL) {
            if (g_FieldingLogic._0E8 >= 0 && g_FieldingLogic._0E8 <= 3) {
                r = &g_Runners[g_FieldingLogic._0E8];
            }
            if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT || g_FieldingLogic._108 == 2) {
                RunnerCallOut(0);
                g_Runners[0].outType = 1;
                if (g_Ball.fielderWhoGotLastOut < 0) {
                    g_Ball.fielderWhoGotLastOut = g_Ball.fielderWBallIndex;
                }
            }
            if (g_FieldingLogic._116 != 0 && g_FieldingLogic._111 == 1 && r->tagUpInd != TAG_UP_TYPE_TAGGED) {
                if (r->baseOfFailedBodyCheck >= 0) {
                    RunnerCallOut(g_FieldingLogic._0E8);
                    r->outType = 3;
                    g_FieldingLogic._0E8 = -1;
                    g_FieldingLogic._111 = 0;
                    if (g_Ball.fielderWhoGotLastOut < 0) {
                        g_Ball.fielderWhoGotLastOut = g_Ball.fielderWithBallIndexStored2;
                        if (g_Ball.fielderWithBallIndexStored2 >= 6 && r->baseOfFailedBodyCheck == 0 &&
                            g_Ball.numberOfThrowsDuringPlay == 2 && g_Ball.timeSinceBallPickedUp < lbl_3_data_49DC[39]) {
                            g_PlayCallQueue._08 = 4;
                            g_FieldingLogic._134 = g_Ball.fielderWithBallIndexStored2;
                            if (g_d_GameSettings.exhibitionMatchInd == 0 &&
                                lbl_3_common_bss_37400._40 == g_GameLogic.teamFielding) {
                                StarMissionEvent(2, g_Fielders[g_Ball.fielderWithBallIndexStored2]._178);
                            }
                        }
                    }
                    creditThrowOut();
                }
            } else if (g_FieldingLogic._111 >= 2 && g_FieldingLogic._111 <= 5 && g_FieldingLogic._112 == 2) {
                if (r->tagUpInd == TAG_UP_TYPE_TAGGED) {
                    RunnerCallOut(g_FieldingLogic._0E8);
                    r->outType = 4;
                    g_FieldingLogic._0E8 = -1;
                    creditThrowOut();
                } else if ((r->baseStandingOn < 0 || r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) &&
                           (r->actionStage == 0 || r->actionFrames_countDown >= 15)) {
                    RunnerCallOut(g_FieldingLogic._0E8);
                    if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
                        r->forceOutCd = FORCE_OUT_TYPE_OUT_ON_FORCE;
                    }
                    r->outType = 3;
                    g_FieldingLogic._0E8 = -1;
                    if (g_Ball.fielderWhoGotLastOut < 0) {
                        g_Ball.fielderWhoGotLastOut = g_Ball.fielderWithBallIndexStored2;
                    }
                    creditThrowOut();
                }
                g_FieldingLogic._111 = 0;
                g_FieldingLogic._112 = 0;
                g_FieldingLogic._0CC = -1;
            }
            if (g_Ball.baseBallAndFielderAreOn >= 1 &&
                g_Runners[g_Ball.baseBallAndFielderAreOn].tagUpInd == TAG_UP_TYPE_TAGGED) {
                RunnerCallOut(g_Ball.baseBallAndFielderAreOn);
                g_Runners[g_Ball.baseBallAndFielderAreOn].outType = 4;
                creditThrowOut();
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
            if (g_Runners[i].framesSinceOut < 0x7FFE) {
                g_Runners[i].framesSinceOut++;
            } else {
                g_Runners[i].framesSinceOut = 0x7FFF;
            }
        }
    }
}

// .text:0x00088228 size:0x1E0 mapped:0x806C72BC
void RunnersCheckForceOut(void) {
    if (g_Ball.baseBallAndFielderAreOn >= 0 && g_Ball.AtBat_ContactResult >= BALL_RESULT_TYPE_IN_AIR &&
        g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_CAUGHT &&
        g_Fielders[g_Ball.fielderWBallIndex]._1E7 == 0) {
        int runner = (g_Ball.baseBallAndFielderAreOn + 3) & 3;
        if (g_Runners[runner].forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
            RunnerCallOut(runner);
            g_Runners[runner].forceOutCd = FORCE_OUT_TYPE_OUT_ON_FORCE;
            g_Runners[runner].outType = 2;
            if (g_Ball.fielderWhoGotLastOut < 0) {
                if (g_Ball.throwingFielder < 0) {
                    g_Ball.fielderWhoGotLastOut = g_Ball.fielderWBallIndex;
                } else {
                    g_Ball.fielderWhoGotLastOut = g_Ball.throwingFielder;
                    if (g_FieldingLogic._141 != 0 && g_d_GameSettings.exhibitionMatchInd == 0 &&
                        lbl_3_common_bss_37400._40 == g_GameLogic.teamFielding) {
                        StarMissionEvent(8, g_Fielders[g_Ball.throwingFielder]._178);
                    }
                    if (g_FieldingLogic._115 > 0 && g_FieldingLogic._133 != 0) {
                        g_PlayCallQueue._08 = 4;
                        g_FieldingLogic._134 = g_Ball.fielderWithBallIndexStored2;
                        if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._40 == g_GameLogic.teamFielding) {
                            StarMissionEvent(2, g_Fielders[g_Ball.fielderWithBallIndexStored2]._178);
                        }
                    }
                }
            }
        }
    }
}

// .text:0x00087E80 size:0x3A8 mapped:0x806C6F14
void RunnersUpdateFacing(void) {
    int i;
    f32 angle;
    f32 heading;

    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE) {
            angle = r->runningAngle;
            heading = atan2(-r->velocity.x, -r->velocity.y);
            if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
                goto standard;
            }
            if (i == 0 && (r->batterStayInBattersBoxReason == 1 ||
                           (g_Pitcher.strikeOutOrWalk == 1 && g_FieldingLogic._107 != 4))) {
                angle = PI;
            } else if (i == 0 && g_Batter.hitTrajectory != 0 && r->batterStayInBattersBoxReason != 0) {
                if (r->groundVelocity[0] >= 0.01f) {
                    angle = heading;
                } else {
                    angle = PI;
                }
            } else if (i == 0 && (g_FieldingLogic._107 == 1 || g_FieldingLogic._107 == 2) && g_Strikes.outs < 3) {
                angle = PI;
            } else if (r->actionCode != 0) {
                if (r->actionStage == 2 && r->actionFrames_countDown <= 1) {
                    angle = lbl_3_data_4B58[r->baseStandingOn].x;
                }
            } else if (r->overRun1BStage >= 2) {
                angle = atan2(-r->velocity.x, -r->velocity.z);
            } else if (r->baseRoundingState == 2 && r->baseStandingOn >= 0) {
                angle = atan2(-r->velocity.x, -r->velocity.z);
            } else if (r->leadOffStatus == 1) {
                angle = atan2(-r->velocity.x, -r->velocity.z);
            } else if (r->runningToDugoutInd != 0) {
                if (r->runningToDugoutInd == 2 && r->slideHomeFrames_CountDown != 0) {
                    angle = r->runningAngle;
                } else if (0.0f == r->velocity.x) {
                    angle = r->runningAngle;
                } else {
                    angle = atan2(-r->velocity.x, -r->velocity.z);
                }
            } else {
            standard:
                if (r->runningDirectionCode != 0 && r->runningDirectionCode != 2) {
                    if (r->leadOffStatus == 2) {
                        angle = lbl_3_data_4B58[r->currentBase].x;
                    } else if (0.0f == r->velocity.x && 0.0f == r->velocity.z) {
                        angle = atan2(-r->velocityStored.x, -r->velocityStored.z);
                        if (r->turningAroundInd == 1 && r->runningDirectionCode == 1 && r->acceleration > 0.0f) {
                            angle = NormalizeAngleRad(PI + angle);
                        }
                    } else {
                        angle = atan2(-r->velocity.x, -r->velocity.z);
                    }
                } else {
                    angle = lbl_3_data_4B58[r->currentBase].x;
                }
            }
            r->runningAngle = angle;
            if (g_Ball.ballZoneAwayFromHome != 0) {
                angle = atan2(-(g_Ball.AtBat_Contact_BallPos.x - r->position.x), -(g_Ball.AtBat_Contact_BallPos.z - r->position.z));
            }
            r->angleToBall = angle;
        }
    }
}

// .text:0x00087CC8 size:0x1B8 mapped:0x806C6D5C
void RunnersUpdateHeadings(void) {
    int i;
    f32 angle;

    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        // continue and the two-step NormalizeAngleRad call keep this over -inline auto's limit, so RunnersUpdateAfterMovement calls it
        if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_NONE) {
            continue;
        }
        {
            angle = atan2(-r->velocity.x, -r->velocity.y);
            if (g_Minigame._1B15[g_Minigame._18FC[i]] == 1) {
                angle = NormalizeAngleRad(PI + atan2(-r->velocity.x, -r->velocity.z));
            } else if (r->runningDirectionCode != 0 && r->runningDirectionCode != 2) {
                if (0.0f == r->velocity.x && 0.0f == r->velocity.z) {
                    angle = atan2(-r->velocityStored.x, -r->velocityStored.z);
                    if (r->turningAroundInd == 1 && r->runningDirectionCode == 1 && r->acceleration > 0.0f) {
                        angle = PI + angle;
                        angle = NormalizeAngleRad(angle);
                    }
                } else {
                    angle = atan2(-r->velocity.x, -r->velocity.z);
                }
            } else if (0.0f == r->percentTowardsNextBase) {
                angle = lbl_3_data_4B58[r->currentBase].z;
            } else {
                angle = lbl_3_data_4B58[r->currentBase].x;
            }
            r->runningAngle = angle;
            r->angleToBall = angle;
        }
    }
}

// .text:0x00087AE8 size:0x1E0 mapped:0x806C6B7C
void RunnersUpdateBatterHoldAndVelocity(void) {
    InMemRunnerType* batter = &g_Runners[0];
    int i;

    batter->batterStayInBattersBoxReason = 0;
    if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        if (g_Minigame.GameMode_MiniGame == 3) {
            batter->batterStayInBattersBoxReason = 1;
        } else if (g_Ball.framesSinceHit < 0) {
            batter->batterStayInBattersBoxReason = 1;
        } else if (g_FieldingLogic._107 == 1 || g_FieldingLogic._107 == 2 || g_FieldingLogic._107 == 3) {
            if (g_Strikes.outs < 3) {
                batter->batterStayInBattersBoxReason = 1;
            }
        } else if (batter->outType == 0 || batter->runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY) {
            if (g_Ball.framesSinceHit < batter->delayBeforeStartingToRun) {
                batter->batterStayInBattersBoxReason = 2;
            } else if (g_Batter.hitTrajectory == 4 && g_Ball.framesSinceHit < 90) {
                batter->batterStayInBattersBoxReason = 2;
            } else if (g_Batter.hitTrajectory == 3 || g_Batter.hitTrajectory == 6) {
                batter->batterStayInBattersBoxReason = 3;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        g_Runners[i].velocity.x = g_Runners[i].position.x - g_Runners[i].positionStored.x;
        g_Runners[i].velocity.y = g_Runners[i].position.y - g_Runners[i].positionStored.y;
        g_Runners[i].velocity.z = g_Runners[i].position.z - g_Runners[i].positionStored.z;
    }
}

// .text:0x0008781C size:0x2CC mapped:0x806C68B0
void RunnersUpdateBaseFlags(void) {
    int i;
    InMemRunnerType* r;
    VecSrcDst ray;
    CollisionStruct hit;

    g_RunningLogic._00 = 0;
    g_RunningLogic._04 = 0;
    g_RunningLogic._10 = 0;
    for (i = 0; i < 4; i++) {
        r = &g_Runners[i];
        if (r->percentTowardsNextBase > 0.2f) {
            r->relatedToRunnerPos = 0;
        }
        if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            g_RunningLogic._00 |= 1 << (i * 4);
            g_RunningLogic._10++;
            if (r->currentBase <= 3) {
                g_RunningLogic._04 |= 1 << (r->currentBase * 4);
            }
        }
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL &&
            r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            r->runnerOnFieldOrOutOrScored = RUNNER_STATUS_SCORED_DEAD_BALL;
        }
        if (r->baseStandingOn >= 0) {
            if (r->timeStandingOnBase < 0x7FFE) {
                r->timeStandingOnBase++;
            } else {
                r->timeStandingOnBase = 0x7FFF;
            }
        } else {
            r->timeStandingOnBase = 0;
        }
        r->nextBase = (r->currentBase + 1) & 3;
        if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE) {
            ray.src.x = r->position.x;
            ray.src.y = -1.0f;
            ray.src.z = r->position.z;
            ray.dst.x = r->position.x;
            ray.dst.y = 1.0f;
            ray.dst.z = r->position.z;
            r->someCollisionCheck = checkCollision(&ray, &hit, 0, 0);
        }
    }
    if (g_Runners[0].baseNumberEarned_NotIncludingFieldersChoice == -1) {
        u32 ballState;
        u32 ballZone;
        u32 caughtZone;
        u32 fielding;
        s16 base;
        int j;

        ballState = g_Ball.ballState;
        ballZone = g_Ball.ballZoneAwayFromHome;
        // Treat the no-zone sentinel (-1) as outside the two nearest zones.
        caughtZone = (u8)g_Ball.ballZoneWhenCaught;
        fielding = g_FieldingLogic._10E;
        for (j = 0; j < 4; j++) {
            r = &g_Runners[j];
            if ((ballState == 1 && ballZone <= 2) || caughtZone <= 1 || fielding != 0) {
                if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
                    r->baseNumberEarned_NotIncludingFieldersChoice = r->currentBase;
                } else if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE) {
                    base = r->baseStandingOn;
                    if (base >= 0) {
                        r->baseNumberEarned_NotIncludingFieldersChoice = base;
                    }
                }
            } else if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY) {
                r->baseNumberEarned_NotIncludingFieldersChoice = 0;
            }
        }
    }
}

// .text:0x00087424 size:0x3F8 mapped:0x806C64B8
void FielderCatchUpdate(void) {
    RunnersStorePreviousFrame();
    if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT &&
        g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_BASERUNNING) {
        RunnersCheckForceOut();
        RunnersUpdateStamina();
        RunnersUpdateTagType();
    }
}

// .text:0x000872CC size:0x158 mapped:0x806C6360
void RunnersStorePreviousFrame(void) {
    int i;

    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE) {
            r->baseStandingOn_Stored = r->baseStandingOn;
            r->positionStored.x = r->position.x;
            r->positionStored.y = r->position.y;
            r->positionStored.z = r->position.z;
            r->velocityStored.x = r->velocity.x;
            r->velocityStored.y = r->velocity.y;
            r->velocityStored.z = r->velocity.z;
            r->fractionalBasesRan_stored = r->fractionalBasesRan;
            r->percentTowardsNextBase_stored = r->percentTowardsNextBase;
            r->runningDirectionDesired = 0;
            r->newButtonThisFrame_forMashPurposes = 0;
            if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT && g_Strikes.storedOuts < 2 &&
                r->tagUpInd == TAG_UP_TYPE_IN_AIR) {
                r->tagUpInd = TAG_UP_TYPE_TAGGED;
                if (r->baseStandingOn == r->startingBase_baseAchieved) {
                    r->tagUpInd = TAG_UP_TYPE_NONE;
                }
            }
            if (r->someCountdown_unused != 0) {
                r->someCountdown_unused--;
                if (r->someCountdown_unused == 0) {
                    r->_151 = 0;
                }
            }
            if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
                r->leadOffStatus = 0;
            }
        }
    }
    if (g_Ball.framesSinceHit == 1 && g_Ball.maxYOfHit >= 5.0f && g_Ball.landingSpotZoneAwayFromHome >= 2) {
        g_RunningLogic._14 = 10;
    }
}

// .text:0x000871BC size:0x110 mapped:0x806C6250
void RunnersUpdateStamina(void) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            int drain = 0;
            f32 tired;

            if (g_Runners[i].groundVelocity[0] >= 0.1f) {
                drain = lbl_3_data_4C54[10];
            }
            if (g_Runners[i].turnaroundCode != 0) {
                drain += lbl_3_data_4C54[11];
            }
            if (drain != 0) {
                g_Runners[i].stamina -= drain;
                if (g_Runners[i].stamina < 0) {
                    g_Runners[i].stamina = 0;
                }
            }
            tired = 1.0f - (f32)g_Runners[i].stamina / (f32)lbl_3_data_4C54[9];
            g_Runners[i].staminaMult = 1.0f - lbl_3_data_4C44[1] * tired;
            g_Runners[i].accelerationStaminaEffect = 1.0f - lbl_3_data_4C44[2] * tired;
            g_Runners[i].accelerationStaminaEffectWhileChangingDirection = 1.0f - lbl_3_data_4C44[3] * tired;
        }
    }
}

// .text:0x000870AC size:0x110 mapped:0x806C6140
void RunnersUpdateTagType(void) {
    InMemRunnerType* r;

    g_Runners[0].tagType = 0;
    g_Runners[1].tagType = 0;
    g_Runners[2].tagType = 0;
    g_Runners[3].tagType = 0;
    if ((g_FieldingLogic._111 == 2 || g_FieldingLogic._111 == 4) && g_FieldingLogic._0E8 >= 0) {
        r = &g_Runners[g_FieldingLogic._0E8];
        if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
            r->tagType = 1;
        }
        if (g_FieldingLogic._0EC < 5 && r->actionCode != 0) {
            r->tagType = 2;
        }
        if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._40 == g_GameLogic.teamFielding) {
            StarMissionEvent(6, g_Fielders[g_Ball.fielderWBallIndex]._178);
        }
    }
}

// .text:0x00086EF8 size:0x1B4 mapped:0x806C5F8C
void RunnersUpdateSteals(void) {
    int i;

    for (i = 1; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE && r->stealingStatus != 0) {
            if (r->framesSinceStealInput < 0xFE) {
                r->framesSinceStealInput++;
            } else {
                r->framesSinceStealInput = 0xFF;
            }
            if (g_Pitcher.pitchTotalTimeCounter > 0 && r->stealingStatus == 1) {
                if (g_Pitcher.pitchTotalTimeCounter == lbl_3_data_4B90[2]) {
                    int lo = lbl_3_data_4B90[2];
                    int hi = lbl_3_data_4B90[2];
                    lo -= lbl_3_data_4B90[1];
                    hi -= lbl_3_data_4B90[0];
                    if (r->framesSinceStealInput >= lo && r->framesSinceStealInput <= hi) {
                        r->stealingStatus = 3;
                        r->leadOffStatus = 0;
                        RunnerSetDesiredDirection(i, 1);
                    }
                } else if (g_Pitcher.pitchTotalTimeCounter >= lbl_3_data_4B90[3]) {
                    r->stealingStatus = 2;
                    r->leadOffStatus = 0;
                    RunnerSetDesiredDirection(i, 1);
                }
            }
            if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
                if (r->runningDirectionCode == 1 && r->furthestBaseForcedToGoToOnWalk == 0) {
                    int j;
                    int forced = 1;

                    for (j = 1; j < i; j++) {
                        if (g_Runners[j].runnerOnFieldOrOutOrScored == RUNNER_STATUS_NONE) {
                            forced = 0;
                        }
                    }
                    if (forced) {
                        r->furthestBaseForcedToGoToOnWalk = i + 1;
                    } else {
                        r->furthestBaseForcedToGoToOnWalk = 1;
                    }
                }
                if (r->furthestBaseForcedToGoToOnWalk != 0) {
                    if (r->framesSinceStealStarted < 0x7FFE) {
                        r->framesSinceStealStarted++;
                    } else {
                        r->framesSinceStealStarted = 0x7FFF;
                    }
                }
            }
        }
    }
}

// .text:0x00086DFC size:0xFC mapped:0x806C5E90
void RunnersEndSteals(void) {
    int i;

    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE) {
            if (g_FieldingLogic._107 == 1 && r->stealingStatus != 0) {
                RunnerSetDesiredDirection(i, 1);
            }
            r->stealingStatus = 0;
        }
    }
}

// .text:0x0008679C size:0x660 mapped:0x806C5830
void RunnersUpdateMovementRestrictions(void) {
    f32 prevFrac = -1.0f;
    int prev = -1;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        g_Runners[i].restrictedMovementCodes_stored = g_Runners[i].restrictedMovementCodes;
        g_Runners[i].restrictedMovementCodes = 0;
    }
    if (g_Strikes.outs >= 3) {
        return;
    }

    for (i = 3; i >= 0; i--) {
        InMemRunnerType* r = &g_Runners[i];

        if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD) {
            continue;
        }
        if (i == 1 && g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_CAUGHT && g_FieldingLogic._108 == 0 &&
            g_FieldingLogic._107 == 0 &&
            r->fractionalBasesRan <= 1.2f && g_Ball.framesSinceHit >= 1) {
            if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && g_Ball.framesUntilBallHitsGround < 120 &&
                VEC_DISTANCE_XZ(&g_BaseCoords[1], &g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot) < 10.0f) {
            } else if (g_Batter.hitTrajectory != 3 &&
                       g_Runners[0].runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY) {
                r->restrictedMovementCodes |= 2;
                if (r->runningDirectionCode == 3 && r->tagUpInd != TAG_UP_TYPE_NONE) {
                    r->restrictedMovementCodes |= 8;
                }
            }
        } else if (i == 0 && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR &&
                   g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD &&
                   g_Runners[1].fractionalBasesRan < 2.0f && g_Runners[1].runningDirectionCode == 3) {
            r->restrictedMovementCodes |= 1;
        } else if (prevFrac < 0.0f) {
            if (r->fractionalBasesRan >= 3.75f &&
                g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_BASERUNNING && g_Strikes.storedOuts < 2) {
                if (r->tagUpInd != TAG_UP_TYPE_NONE) {
                    r->restrictedMovementCodes |= 4;
                } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR ||
                           g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL) {
                    r->restrictedMovementCodes |= 4;
                }
            }
        } else {
            f32 gap = prevFrac - r->fractionalBasesRan;
            InMemRunnerType* ahead = &g_Runners[prev];

            if (r->runningDirectionCode == 3) {
                gap -= 0.15f;
            } else if (r->runningDirectionCode == 2) {
                gap -= 0.1f;
            }
            if (g_Runners[prev].runningDirectionCode == 3) {
                gap -= 0.05f;
            }
            if (r->currentBase != g_Runners[prev].currentBase && g_Runners[prev].baseStandingOn < 0) {
                gap -= 0.15f;
            }
            if (gap < 0.3f) {
                r->restrictedMovementCodes |= 1;
                g_Runners[prev].restrictedMovementCodes |= 2;
                if (ahead->runningDirectionCode == 3 && ahead->tagUpInd != TAG_UP_TYPE_NONE &&
                    (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR ||
                     g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT)) {
                    ahead->restrictedMovementCodes |= 8;
                }
                if (ahead->percentTowardsNextBase < 0.5f && ahead->baseStandingOn == -1 &&
                    r->percentTowardsNextBase > 0.5f && r->baseStandingOn == -1) {
                    if (ahead->distToCurrentBase <= r->distToNextBase) {
                        if (ahead->runningDirectionCode == 3 && r->baseStandingOn == -1) {
                            ahead->restrictedMovementCodes &= 0xFD;
                        } else if (r->runningDirectionCode == 1 && ahead->baseStandingOn == -1) {
                            ahead->restrictedMovementCodes &= 0xFE;
                        } else if (r->baseStandingOn == -1) {
                            ahead->restrictedMovementCodes &= 0xFD;
                        } else if (ahead->baseStandingOn == -1) {
                            r->restrictedMovementCodes &= 0xFE;
                        }
                    } else if (ahead->tagUpInd != TAG_UP_TYPE_NONE && r->baseStandingOn == -1) {
                        ahead->restrictedMovementCodes &= 0xFD;
                    } else if (r->runningDirectionCode == 1 && ahead->baseStandingOn == -1) {
                        r->restrictedMovementCodes &= 0xFE;
                    } else if (ahead->runningDirectionCode == 3 && r->baseStandingOn == -1) {
                        ahead->restrictedMovementCodes &= 0xFD;
                    } else if (ahead->baseStandingOn == -1) {
                        r->restrictedMovementCodes &= 0xFE;
                    } else if (r->baseStandingOn == -1) {
                        ahead->restrictedMovementCodes &= 0xFD;
                    }
                }
            }
        }
        prevFrac = r->fractionalBasesRan;
        prev = i;
    }

    for (i = 0; i <= 1; i++) {
        InMemRunnerType* r = &g_Runners[i];
        s16 next = r->currentBase + 1;
        s16 count = 0;

        if (next <= 3 && !(r->percentTowardsNextBase < 0.75f)) {
            for (j = i + 1; j < 4; j++) {
                if (g_Runners[j].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD &&
                    next == g_Runners[j].currentBase) {
                    count++;
                }
            }
            if (count >= 2) {
                r->restrictedMovementCodes |= 1;
            }
        }
    }
}

// .text:0x00086118 size:0x684 mapped:0x806C51AC
int RunnerAIRateHitDifficulty(void) {
    int best = 9999;
    int bestFrame = 0;
    int closest = -1;
    int frame;
    int i;
    int diff;
    f32 dist;

    if (g_Ball.landingSpotZoneAwayFromHome <= 1 && g_Ball.maxYOfHit < 3.5f && g_Ball.framesSinceHit <= 45 &&
        g_Ball.Hit_HorizontalPower > 80) {
        for (i = 2; i < 6; i++) {
            if (g_Fielders[i]._07C < 2.0f && g_Ball.physicsSubstruct.hitLandingSpotDistFromHome > g_Fielders[i]._070) {
                return 2;
            }
        }
        return 7;
    }

    if ((g_Ball.physicsSubstruct.velocity.y < 0.0f && g_Ball.AtBat_Contact_BallPos.y < 2.0f) || g_Ball.maxYOfHit < 2.0f) {
        dist = VEC_DISTANCE_XZ(&g_Ball.AtBat_Contact_BallPos, &g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot);
        frame = 1;
    } else {
        for (frame = g_Ball.framesUntilBallHitsGround; frame > 0; frame -= 5) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y >= 2.0f) {
                frame++;
                for (i = 0; i < 5; i++) {
                    if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y < 2.0f) {
                        break;
                    }
                }
                break;
            }
        }
        if (frame < 1) {
            frame = 1;
        }
        dist = VEC_DISTANCE_XZ(&g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos,
                               &g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot);
    }

    i = 1;
    if (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 25.0f && g_Ball.hangtimeOfHit > 30 && g_Ball.maxYOfHit > 3.0f) {
        i = 0;
    }
    if (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 18.0f && g_Ball.hangtimeOfHit > 30 && g_Ball.maxYOfHit > 4.0f) {
        i = 0;
    }

    if (g_Ball.maxYOfHit <= 3.0f) {
        int found = -1;

        for (; i < 6; i++) {
            u8 state = g_FieldingLogic._0F8[i];
            if (state == 1 || state == 10 || state == 11) {
                if (g_Fielders[i]._07C < 3.0f && 3.0f +
                    g_Ball.physicsSubstruct.hitLandingSpotDistFromHome > g_Fielders[i]._070) {
                    if (g_Fielders[i]._07C < 1.5f * g_Fielders[i]._0E8) {
                        return 1;
                    }
                    if (g_Fielders[i]._070 > 1.5f * g_Fielders[i]._07C + g_Ball.ballDistanceFromHome) {
                        return 1;
                    }
                }
                if (g_Fielders[i]._07C < 5.0f && 2.0f + g_Ball.ballDistanceFromHome < g_Fielders[i]._070 &&
                    5.0f + g_Ball.physicsSubstruct.hitLandingSpotDistFromHome > g_Fielders[i]._070) {
                    found = i;
                }
            }
        }
        if (found >= 0) {
            return 3;
        }
        return 5;
    }

    for (; i < 9; i++) {
        u8 state = g_FieldingLogic._0F8[i];
        if (state == 1 || state == 10 || state == 11) {
            if (g_Fielders[i]._07C < 3.0f && g_Ball.physicsSubstruct.hitLandingSpotDistFromHome > g_Fielders[i]._070) {
                int t = FielderFramesToReach(i, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                                   g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) - 10;
                if (best > t) {
                    best = t;
                    bestFrame = frame;
                    if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist > 1.0f + g_Fielders[i]._070) {
                        best = t + 15;
                    }
                }
                closest = i;
            } else {
                int toLanding = FielderFramesToReach(i, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                                           g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z) - 10;
                int toFrame = FielderFramesToReach(i, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                                         g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) - 10;
                if (toLanding < toFrame) {
                    if (best > toLanding) {
                        bestFrame = g_Ball.framesUntilBallHitsGround;
                        best = toLanding + 3;
                    }
                } else if (best > toFrame) {
                    best = toFrame;
                    bestFrame = frame;
                }
            }
        }
    }

    diff = best - bestFrame;
    if (g_GameLogic.battingAIInd[g_GameLogic.homeTeamBattingInd_fieldingTeam] != 0) {
        diff += lbl_3_data_1C80[g_GameLogic.runnerAIInd[g_GameLogic.homeTeamBattingInd_fieldingTeam]];
    }
    if (best <= 0) {
        return 0;
    }
    if (g_Ball.someCollisionVariable != 0 && diff < 5) {
        return 3;
    }
    if (diff < -60) {
        return 0;
    }
    if (diff < -30) {
        return 1;
    }
    if (diff < -5) {
        return 2;
    }
    if (diff < 8) {
        if (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 40.0f) {
            if (diff <= 5) {
                return 3;
            }
        } else {
            return 3;
        }
    }
    if (closest >= 0 && g_Ball.AtBat_Contact_BallPos.y < g_Fielders[closest]._100) {
        return 3;
    }
    if (diff < 20) {
        return 4;
    }
    if (diff < 40) {
        return 5;
    }
    return (diff < 90) ? 6 : 7;
}

// .text:0x0008604C size:0xCC mapped:0x806C50E0
int RunnerAIGetEarliestPickupFrames(int* fielderOut) {
    s32 i;
    int best = 9999;

    for (i = 0; i < 9; i++) {
        u8 state = g_FieldingLogic._0F8[i];
        if (state == 1 || state == 10 || state == 11) {
            int frame;
            int t;

            for (frame = 1; frame < 120; frame += 5) {
                t = FielderFramesToReach(i, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                               g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
                if (t < frame + 15) {
                    break;
                }
            }
            if (frame >= 120) {
                if (best >= 120) {
                    best = 120;
                }
            } else if (best > t) {
                best = t;
                *fielderOut = i;
            }
        }
    }
    return best;
}

// .text:0x00085EF4 size:0x158 mapped:0x806C4F88
void RunnerCommandDirection(int runner, int direction) {
    InMemRunnerType* r = &g_Runners[runner];

    if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD) {
        return;
    }
    if (r->tagUpInd == TAG_UP_TYPE_TAGGED && direction != RUN_DIRECTION_COMMAND_RETREAT) {
        return;
    }
    if (r->actionCode != 0 && r->actionStage != 0) {
        if (r->actionInForwardDirectionInd == 1) {
            r->baseRunningTowards = r->nextBase;
        } else {
            r->baseRunningTowards = r->currentBase;
        }
        return;
    }
    if (direction == RUN_DIRECTION_COMMAND_ADVANCE) {
        r->baseRunningTowards = r->nextBase;
    }
    if (direction == RUN_DIRECTION_COMMAND_RETREAT) {
        if (r->currentBase == 0) {
            return;
        }
        if (r->runningDirectionCode == 1 && r->baseStandingOn >= 0 && r->tagUpInd == TAG_UP_TYPE_NONE) {
            if (r->baseRoundingState != 1) {
                r->runningDirectionCode = 2;
            }
            return;
        }
        if (r->baseStandingOn >= 0) {
            if (r->baseStandingOn == 1) {
                return;
            }
            if (runner == 0) {
                return;
            }
            if (r->tagUpInd == TAG_UP_TYPE_NONE) {
                return;
            }
            r->baseRunningTowards = (r->baseStandingOn + 3) & 3;
        } else {
            r->baseRunningTowards = r->currentBase;
        }
    }
    if (direction == RUN_DIRECTION_COMMAND_STOP && runner == 0 && r->currentBase == 0) {
        return;
    }
    if (direction == RUN_DIRECTION_COMMAND_STOP) {
        r->runningDirectionDesired = 2;
    } else if (direction == RUN_DIRECTION_COMMAND_ADVANCE) {
        r->runningDirectionDesired = 1;
    } else {
        r->runningDirectionDesired = 3;
    }
}

// .text:0x00085CB0 size:0x244 mapped:0x806C4D44
void RunnerAIUpdateSteals(void) {
    int i;

    if (g_Ball.pitchHangtimeCounter <= 30 && g_Pitcher.pitcherActionState == 2) {
        if (g_Strikes.outs == 2 && g_Strikes.GameControls_StrikeBallBitVector == 0x23) {
            for (i = 1; i <= 3; i++) {
                if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_NONE) {
                    break;
                }
                if (g_Pitcher.pitchTotalTimeCounter >= g_AiLogic.batterAIStealingStartFrame) {
                    RunnerAICommandDirection(i, RUN_DIRECTION_COMMAND_ADVANCE);
                }
            }
        } else if (g_AiLogic.batterAIStealIndicator != 0) {
            for (i = 1; i <= 2; i++) {
                if (g_Pitcher.pitchTotalTimeCounter >= g_AiLogic.batterAIStealingStartFrame) {
                    if (g_Runners[i].stealingStatus == 0) {
                        if (g_AiLogic.batterAIStealingStartFrame < lbl_3_data_4B90[2]) {
                            g_Runners[i].stealingStatus = 3;
                        } else {
                            g_Runners[i].stealingStatus = 2;
                        }
                        g_Runners[i].leadOffStatus = 0;
                    }
                    RunnerAICommandDirection(i, RUN_DIRECTION_COMMAND_ADVANCE);
                }
            }
        } else if (g_AiLogic._74 == 2 && g_Pitcher.pitchTotalTimeCounter >= g_AiLogic.batterAIStealingStartFrame) {
            RunnerAICommandDirection(3, RUN_DIRECTION_COMMAND_ADVANCE);
        }
    }
}

// .text:0x00085C44 size:0x6C mapped:0x806C4CD8
void RunnerAICommandDirection(int runner, s32 direction) {
    InMemRunnerType* r = &g_Runners[runner];

    if (r->baseRoundingState != 1 || r->overRun1BStage < 2 || direction == RUN_DIRECTION_COMMAND_ADVANCE) {
        if (direction == RUN_DIRECTION_COMMAND_RETREAT && r->startingBase_baseAchieved == r->baseStandingOn) {
            direction = RUN_DIRECTION_COMMAND_STOP;
        }
        RunnerCommandDirection(runner, direction);
    }
}

// .text:0x00085A70 size:0x1D4 mapped:0x806C4B04
int RunnerAIReactToBallCarrier(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    int next;
    int current;
    int toNext;
    int toCurrent;
    int framesNext;
    int framesPrev;
    int base;

    if (g_FieldingLogic._0CC == 9 && g_FieldingLogic._0DE != runner) {
        return RUN_DIRECTION_COMMAND_NONE;
    }
    if (r->baseStandingOn >= 0) {
        return RUN_DIRECTION_COMMAND_NONE;
    }
    next = r->nextBase;
    current = r->currentBase;
    if (next == g_FieldingLogic._0DC && (g_FieldingLogic._0CC == current || g_FieldingLogic._0CC == 9)) {
        return RUN_DIRECTION_COMMAND_RETREAT;
    }
    if (current == g_FieldingLogic._0DC && (g_FieldingLogic._0CC == next || g_FieldingLogic._0CC == 9)) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    toNext = FielderFramesToReach(g_Ball.fielderWBallIndex, g_BaseCoords[next].x, g_BaseCoords[next].z);
    toCurrent = FielderFramesToReach(g_Ball.fielderWBallIndex, g_BaseCoords[current].x, g_BaseCoords[current].z);
    framesNext = r->framesToNextBase;
    framesPrev = r->framesToPreviousBase;
    if (g_FieldingLogic._0CC == 9) {
        if (r->runningDirectionCode == 1 || r->runningDirectionCode == 2) {
            if (framesNext < toNext) {
                return RUN_DIRECTION_COMMAND_ADVANCE;
            }
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
        if (framesPrev < toCurrent) {
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if (r->distanceFromBall > 20.0f) {
        return RUN_DIRECTION_COMMAND_NONE;
    }
    base = r->currentBase;
    if (r->runningDirectionCode == 1 || r->runningDirectionCode == 2) {
        base = r->nextBase;
    }
    if (base != g_FieldingLogic._0CC) {
        return RUN_DIRECTION_COMMAND_NONE;
    }
    if (r->runningDirectionCode == 1) {
        if (framesNext <= toNext) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        return RUN_DIRECTION_COMMAND_RETREAT;
    }
    if (framesPrev <= toCurrent) {
        return RUN_DIRECTION_COMMAND_RETREAT;
    }
    return RUN_DIRECTION_COMMAND_ADVANCE;
}

// .text:0x00085840 size:0x230 mapped:0x806C48D4
int RunnerAICheckRunnersAhead(int runner, int count, int* decisions) {
    InMemRunnerType* r = &g_Runners[runner];
    int next = r->nextBase;
    int i;

    if (next == 0) {
        return 0;
    }
    for (i = runner + 1; i < 4; i++) {
        InMemRunnerType* other = &g_Runners[i];
        if (other->runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD) {
            continue;
        }
        if (other->currentBase == r->currentBase) {
            if (other->baseRoundingState == 2 && other->overrunBaseStage == 3) {
                return 1;
            }
            if (other->runningDirectionCode == 3) {
                return 1;
            }
            if (other->runningDirectionCode == 2 && other->fractionalBasesRan - r->fractionalBasesRan < 0.7f) {
                return 2;
            }
            if (g_Ball.ballState != 0) {
                return 1;
            }
            if (runner == 0 && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && r->fractionalBasesRan > 1.0f &&
                count <= 3 &&
                other->fractionalBasesRan < r->fractionalBasesRan) {
                return 2;
            }
        }
        if (other->currentBase == r->nextBase) {
            if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
                if (g_Ball.hitClassification2 <= 4 && other->percentTowardsNextBase < 0.5f) {
                    if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE && count > 3) {
                        return 0;
                    }
                    if (other->runningDirectionCode == 3 || other->runningDirectionCode == 2) {
                        return 1;
                    }
                }
            } else if (other->percentTowardsNextBase < 0.5f && decisions[i] <= RUN_DIRECTION_COMMAND_STOP) {
                if (other->runningDirectionCode == 2 || other->runningDirectionCode == 3 ||
                    (other->runningDirectionCode == 1 && other->nextDirectionBeingProcessed == 3)) {
                    return 1;
                }
                if (other->baseRoundingState == 2 && other->overrunBaseStage >= 2) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// .text:0x00085744 size:0xFC mapped:0x806C47D8
void RunnerAIUpdatePositionFlag(int runner) {
    InMemRunnerType* r = &g_Runners[runner];

    if (r->fractionalBasesRan > 0.2) {
        return;
    }
    if (r->distanceFromBall < 20.0f && g_Ball.ballState == 3) {
        r->relatedToRunnerPos = 0;
    }
    if (g_FieldingLogic._0C4 == 5 || g_FieldingLogic._0C4 == 6 || g_FieldingLogic._0C4 == r->currentBase) {
        if (r->percentTowardsNextBase >= 0.125f && r->runningDirectionCode == 1 && g_Ball.ballZoneAwayFromHome <= 3) {
            r->relatedToRunnerPos = 0;
        }
    }
    if (r->baseStandingOn >= 0 && r->baseRoundingState == 2) {
        r->relatedToRunnerPos = 1;
        if (0.0f == r->groundVelocity[0]) {
            r->relatedToRunnerPos = 0;
        }
    }
}

// Frames until the ball lands plus the frames from the landing spot to the base
static inline int landingFramesToBase(int base) {
    return g_Ball.framesUntilBallHitsGround +
           EstimateTravelFrames(g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z,
                      g_BaseCoords[base].x, g_BaseCoords[base].z);
}

// .text:0x00085074 size:0x6D0 mapped:0x806C4108
int RunnerAIDecideOnFlyBall(int runner, int risk) {
    InMemRunnerType* r = &g_Runners[runner];
    int next = r->nextBase;
    int current = r->currentBase;
    int frames;
    int margin;

    if (g_Ball.pauseBallMovementWhenInPlant == 0 && g_Ball.hitClassification1 == 0) {
        if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        return RUN_DIRECTION_COMMAND_RETREAT;
    }
    if (g_Strikes.outs == 2) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if (g_Ball.landingSpotZoneAwayFromHome <= 1) {
        if (g_Ball.maxYOfHit >= 5.0f) {
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
        if (g_Ball.maxYOfHit < 2.0f && r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        if (risk <= 2) {
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
        if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        return landingFramesToBase(next) + 30 > r->framesToNextBase ? 1 : -1;
    }
    if (risk >= 6) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if (risk >= 5 && g_Ball.someCollisionVariable >= 2 && g_Ball.landingSpotZoneAwayFromHome < 3) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if (runner == 3) {
        if (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome > 63.0f) {
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
        if (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome > 55.0f && risk <= 5) {
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
    }
    if (runner == 2 && risk <= 1) {
        if (VEC_DISTANCE_XZ(&g_BaseCoords[3], &g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot) > 70.0f &&
            g_Ball.ballAngleFromHome < 0x48C) {
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
    }
    if (g_Ball.framesUntilBallHitsGround < 60 && runner != 0) {
        if ((risk <= 2 || (risk == 3 && g_Ball.landingSpotZoneAwayFromHome <= 2)) &&
            r->framesToPreviousBase > landingFramesToBase(current)) {
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
        if (risk >= 4) {
            if (runner == 3 && risk == 4 && g_Ball.landingSpotZoneAwayFromHome >= 4) {
                return RUN_DIRECTION_COMMAND_RETREAT;
            }
            if (risk >= 5) {
                if (r->forceOutCd != FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) {
                    return RUN_DIRECTION_COMMAND_ADVANCE;
                }
                if (g_Ball.maxYOfHit < 2.5f && g_Ball.ballVelocity > 0.5f) {
                    if (g_Fielders[3]._07C < g_Fielders[5]._07C) {
                        if (g_Ball.ballDistanceFromHome - 2.0f > g_Fielders[3]._070 && g_Fielders[3]._07C > 3.0f) {
                            return RUN_DIRECTION_COMMAND_ADVANCE;
                        }
                        if (g_Fielders[3]._07C > 4.0f && g_Ball.ballDistanceFromHome +
                            g_Fielders[3]._07C > g_Fielders[3]._070) {
                            return RUN_DIRECTION_COMMAND_ADVANCE;
                        }
                    } else {
                        if (g_Ball.ballDistanceFromHome - 2.0f > g_Fielders[5]._070) {
                            return RUN_DIRECTION_COMMAND_ADVANCE;
                        }
                        if (g_Fielders[5]._07C > 4.0f && g_Ball.ballDistanceFromHome +
                            g_Fielders[5]._07C > g_Fielders[5]._070) {
                            return RUN_DIRECTION_COMMAND_ADVANCE;
                        }
                    }
                }
                if (landingFramesToBase(next) + 30 > r->framesToNextBase) {
                    return RUN_DIRECTION_COMMAND_ADVANCE;
                }
            }
        }
    }
    if (runner != 0) {
        frames = EstimateTravelFrames(g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z,
                            g_BaseCoords[current].x, g_BaseCoords[current].z);
        if (g_Ball.framesUntilBallHitsGround < 45) {
            margin = r->framesToPreviousBase + 30;
        } else {
            margin = r->framesToPreviousBase + 15;
        }
        if (margin > frames) {
            return RUN_DIRECTION_COMMAND_STOP;
        }
        if (r->runningDirectionCode == 2 && margin + 5 > frames) {
            return RUN_DIRECTION_COMMAND_STOP;
        }
        if (0.8f + r->startingBase_baseAchieved <= r->fractionalBasesRan) {
            if (risk >= 5 && g_Ball.ballDistanceFromHome > 3.0f + g_Fielders[6]._070 &&
                g_Ball.ballDistanceFromHome > 3.0f + g_Fielders[7]._070 &&
                g_Ball.ballDistanceFromHome > 3.0f + g_Fielders[8]._070) {
                return RUN_DIRECTION_COMMAND_ADVANCE;
            }
            return RUN_DIRECTION_COMMAND_STOP;
        }
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    margin = landingFramesToBase(next) + 30;
    frames = r->framesToNextBase;
    if (r->overRun1BStage != 0) {
        return RUN_DIRECTION_COMMAND_NONE;
    }
    if (margin > frames) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    return RUN_DIRECTION_COMMAND_NONE;
}

// .text:0x00084AD0 size:0x5A4 mapped:0x806C3B64
// Written out in RunnerAIDecideOnLooseBall, the base's &g_BaseCoords[i].z is kept for its later call; inline, it is not
static inline int ballFramesToBase(int frame, int base) {
    return EstimateTravelFrames(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                      g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z, g_BaseCoords[base].x,
                      g_BaseCoords[base].z);
}

int RunnerAIDecideOnLooseBall(int runner, int frame) {
    InMemRunnerType* r = &g_Runners[runner];
    int frames;
    f32 best;
    int closest;
    int i;

    if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if (runner == 3 && g_RunningLogic._02 == 0x1011) {
        r->unused_someBaseNum = 0;
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if ((g_FieldingLogic._107 == 3 || g_FieldingLogic._107 == 4) && r->currentBase == r->startingBase_baseAchieved) {
        r->unused_someBaseNum = r->nextBase;
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    frames = ballFramesToBase(frame, r->nextBase) + frame;
    frames += 20;
    if (g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.awayTeamBattingInd_battingTeam] >= 3) {
        frames -= 30;
    } else {
        frames += lbl_3_data_1C88[g_GameLogic.runnerAIInd[g_GameLogic.homeTeamBattingInd_fieldingTeam]];
    }
    if (runner == 2 && g_Ball.framesSinceHit < 100 && g_Runners[3].runnerOnFieldOrOutOrScored == RUNNER_STATUS_NONE) {
        if (g_Ball.Hit_HorizontalAngle > 0x2A8 && g_Ball.Hit_HorizontalAngle < 0x30C) {
            if (frames + 45 > r->framesToNextBase) {
                r->unused_someBaseNum = 3;
                return RUN_DIRECTION_COMMAND_ADVANCE;
            }
            if (g_Ball.framesSinceHit < 60 && g_Ball.ballZoneAwayFromHome <= 1) {
                return RUN_DIRECTION_COMMAND_STOP;
            }
        }
        if (g_Ball.Hit_HorizontalAngle > 0x3A0 && g_Ball.Hit_HorizontalAngle < 0x460 && g_Ball.framesSinceHit < 60 &&
            g_Ball.ballZoneAwayFromHome <= 1) {
            return RUN_DIRECTION_COMMAND_STOP;
        }
        if (g_Ball.maybeBuntInd != 0 && g_Ball.framesSinceHit < 60) {
            r->unused_someBaseNum = 3;
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
    }
    if (g_Ball.ballZoneAwayFromHome >= 3) {
        if (r->fractionalBasesRan >= 3.25f && r->runningDirectionCode == 1) {
            r->unused_someBaseNum = 0;
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        if (r->currentBase == r->startingBase_baseAchieved && frames > r->framesToNextBase - 30) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        if (frames > r->framesToNextBase) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        return RUN_DIRECTION_COMMAND_NONE;
    }
    best = 999.9f;
    closest = -1;
    if (g_Ball.someCollisionInd != 0) {
        for (i = 2; i <= 5; i++) {
            if (g_Ball.ballDistanceFromHome > 3.0f + g_Fielders[i]._070) {
                continue;
            }
            if (g_Fielders[i]._07C < best) {
                best = g_Fielders[i]._07C;
                closest = i;
            }
        }
        if (best < 3.0f && g_Fielders[closest]._070 > g_Ball.ballDistanceFromHome &&
            (r->runningDirectionCode == 3 || r->runningDirectionCode == 2)) {
            if (EstimateTravelFrames(g_Fielders[closest]._000, g_Fielders[closest]._000, g_BaseCoords[r->currentBase].x,
                           g_BaseCoords[r->currentBase].z) < r->framesToPreviousBase - 20) {
                return RUN_DIRECTION_COMMAND_RETREAT;
            }
        }
    }
    if (g_Ball.ballZoneAwayFromHome <= 1 && g_Ball.ballVelocity > 0.5f && g_Ball.ballDistanceFromHome > 30.0f) {
        if (closest >= 0) {
            if (g_Fielders[closest]._070 - g_Ball.ballDistanceFromHome < best) {
                return RUN_DIRECTION_COMMAND_ADVANCE;
            }
        } else {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
    }
    if (g_Ball.ballZoneAwayFromHome >= 2 || closest == -1) {
        if (r->fractionalBasesRan >= 3.325f && r->runningDirectionCode == 1) {
            r->unused_someBaseNum = 0;
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        if (r->currentBase == r->startingBase_baseAchieved && frames > r->framesToNextBase - 30) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        if (g_Ball.someCollisionInd != 0) {
            if (frames > r->framesToNextBase + 30) {
                return RUN_DIRECTION_COMMAND_ADVANCE;
            }
            if (r->percentTowardsNextBase > 0.5f) {
                return RUN_DIRECTION_COMMAND_ADVANCE;
            }
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
        if (g_Ball.ballState == 3) {
            if (frames > r->framesToNextBase + 20) {
                return RUN_DIRECTION_COMMAND_ADVANCE;
            }
            if (r->percentTowardsNextBase > 0.5f) {
                return RUN_DIRECTION_COMMAND_ADVANCE;
            }
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
    }
    return RUN_DIRECTION_COMMAND_STOP;
}

// .text:0x000846C8 size:0x408 mapped:0x806C375C
int RunnerAIDecideWithBallHeld(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    int next = r->nextBase;
    int current = r->currentBase;
    int toNext;
    int toCurrent;
    int result;

    if (g_Ball.ballZoneAwayFromHome <= 2 && r->baseStandingOn >= 0) {
        return RUN_DIRECTION_COMMAND_STOP;
    }
    if (g_Ball.ballZoneAwayFromHome >= 3 && r->percentTowardsNextBase >= 3.2f && r->runningDirectionCode == 1 &&
        r->baseRoundingState == 2) {
        r->unused_someBaseNum = 0;
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if (r->runningDirectionCode == 1 && r->percentTowardsNextBase > 0.8f && r->baseStandingOn < 0) {
        return RUN_DIRECTION_COMMAND_NONE;
    }
    if (r->runningDirectionCode == 3 && r->percentTowardsNextBase < 0.2f && g_Ball.ballZoneAwayFromHome <= 2) {
        return RUN_DIRECTION_COMMAND_NONE;
    }
    if (g_FieldingLogic._0D0[next] == g_Ball.fielderWBallIndex) {
        return RUN_DIRECTION_COMMAND_RETREAT;
    }
    if (g_FieldingLogic._0D0[current] == g_Ball.fielderWBallIndex) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if (g_FieldingLogic._0CC != -1 && g_Ball.ballZoneAwayFromHome <= 2) {
        result = RunnerAIReactToBallCarrier(runner);
        if (result != RUN_DIRECTION_COMMAND_NONE) {
            return result;
        }
    }
    toNext = EstimateThrowFrames(g_BaseCoords[next].x, g_BaseCoords[next].z);
    toCurrent = EstimateThrowFrames(g_BaseCoords[current].x, g_BaseCoords[current].z);
    if (g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.awayTeamBattingInd_battingTeam] >= 3) {
        toNext -= 30;
    } else {
        toNext += lbl_3_data_1C88[g_GameLogic.runnerAIInd[g_GameLogic.homeTeamBattingInd_fieldingTeam]];
    }
    if (g_FieldingLogic._0C4 >= 0) {
        int delay = 30 - g_FieldingLogic._0F0;
        if (delay > 0) {
            toNext += delay;
            toCurrent += delay;
        }
    } else {
        toNext += 30;
        toCurrent += 30;
    }
    if (r->runningDirectionCode == 1 && r->percentTowardsNextBase > 0.5f) {
        toNext += 40;
        if (r->currentBase == 3) {
            toNext += 20;
        }
    } else if (r->runningDirectionCode == 1 && (r->baseRoundingState != 1 || r->overrunBaseStage != 2)) {
        if (r->percentTowardsNextBase >= 0.15f) {
            toNext += 20;
        }
    }
    if (toNext > r->framesToNextBase) {
        if (runner == 3 && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT && g_Ball.timeSinceBallPickedUp <= 1 &&
            g_Ball.numberOfThrowsDuringPlay == 1) {
            r->unused_someBaseNum = 0;
        }
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if (g_Ball.ballZoneAwayFromHome >= 3 && runner >= 1 && r->currentBase == r->startingBase_baseAchieved &&
        g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_CAUGHT && toNext > r->framesToNextBase - 20) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if (r->currentBase == 3 && g_Ball.ballZoneAwayFromHome >= 3 &&
        g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_CAUGHT) {
        if (toNext > r->framesToNextBase - 20) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        if (toNext > r->framesToNextBase - 30 && g_Strikes.outs >= 2) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
    }
    if (toCurrent > r->framesToPreviousBase) {
        if (r->baseRoundingState == 2 && r->overrunBaseStage == 2 && toCurrent - 20 > r->framesToPreviousBase) {
            return RUN_DIRECTION_COMMAND_NONE;
        }
        return RUN_DIRECTION_COMMAND_RETREAT;
    }
    if (toNext - r->framesToNextBase > toCurrent - r->framesToPreviousBase) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    return RUN_DIRECTION_COMMAND_RETREAT;
}

// .text:0x000842E4 size:0x3E4 mapped:0x806C3378
int RunnerAIDecideDuringThrow(int runner) {
    int next;
    InMemRunnerType* r = &g_Runners[runner];
    int current;
    int throwFrames;
    int frames;

    if (g_Ball.throwTimeEstimatesCompleteInd == 0) {
        return RUN_DIRECTION_COMMAND_NONE;
    }
    next = r->nextBase;
    current = r->currentBase;
    throwFrames = g_Ball.framesUntilThrowReachesDest;
    if (g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.awayTeamBattingInd_battingTeam] >= 3) {
        throwFrames -= 30;
    } else {
        throwFrames += lbl_3_data_1C88[g_GameLogic.runnerAIInd[g_GameLogic.homeTeamBattingInd_fieldingTeam]];
    }
    if (r->runningDirectionCode == 1 && r->percentTowardsNextBase > 0.8f) {
        r->baseRunningTowards = next;
        return RUN_DIRECTION_COMMAND_NONE;
    }
    if (r->runningDirectionCode == 3 && r->percentTowardsNextBase < 0.2f && g_Ball.ballZoneAwayFromHome <= 3) {
        r->baseRunningTowards = current;
        return RUN_DIRECTION_COMMAND_NONE;
    }
    if (r->baseStandingOn == g_FieldingLogic._0C4) {
        return -(g_FieldingLogic._0C4 == current);
    }
    if (r->runningDirectionCode == 1 && g_FieldingLogic._0C4 == r->nextBase) {
        if (r->percentTowardsNextBase >= 0.4f) {
            throwFrames += 30;
            if (r->currentBase == 3) {
                throwFrames += 20;
            }
        }
        if (r->framesToNextBase < throwFrames) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        if (g_FieldingLogic._119 != 0 &&
            g_Ball.StaticRandomInt1 % (g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.teamBatting] + 5) != 0) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        return RUN_DIRECTION_COMMAND_RETREAT;
    }
    if (r->runningDirectionCode == 3 && g_FieldingLogic._0C4 == r->currentBase) {
        if (r->percentTowardsNextBase <= 0.4f) {
            throwFrames += 15;
        }
        if (r->framesToPreviousBase < throwFrames) {
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
        if (g_FieldingLogic._119 != 0 &&
            g_Ball.StaticRandomInt1 % (g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.teamBatting] + 5) != 0) {
            return RUN_DIRECTION_COMMAND_RETREAT;
        }
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    if (g_FieldingLogic._0C4 == 6) {
        frames = throwFrames + EstimateTravelFrames(g_Fielders[g_FieldingLogic._0BE]._014v.x,
                                                    g_Fielders[g_FieldingLogic._0BE]._014v.z,
                                          g_BaseCoords[next].x, g_BaseCoords[next].z);
        frames += 30;
        if (next == 0) {
            frames += 15;
            if (g_Strikes.outs >= 2) {
                frames += 10;
            }
        }
        if (r->percentTowardsNextBase >= 0.5f) {
            frames += 15;
        } else if (r->percentTowardsNextBase >= 0.15f) {
            frames += 5;
        }
        if (r->framesToNextBase < frames) {
            if (r->fractionalBasesRan >= 3.15f && g_Ball.ballZoneAwayFromHome >= 3) {
                r->unused_someBaseNum = 0;
            }
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
        if (r->baseRoundingState == 2 && r->overrunBaseStage == 2) {
            s32 previousFrames;

            frames = throwFrames + EstimateTravelFrames(g_Fielders[g_FieldingLogic._0BE]._014v.x,
                                                        g_Fielders[g_FieldingLogic._0BE]._014v.z,
                                              g_BaseCoords[current].x, g_BaseCoords[current].z);
            previousFrames = r->framesToPreviousBase;
            frames += 20;
            return (frames < previousFrames) - 2;
        }
        return RUN_DIRECTION_COMMAND_RETREAT;
    }
    return RUN_DIRECTION_COMMAND_NONE;
}

// .text:0x000841C0 size:0x124 mapped:0x806C3254
int RunnerAIDecideOnStoppedBall(int runner, int frame) {
    InMemRunnerType* r = &g_Runners[runner];
    int frames;

    if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    frames = frame + EstimateTravelFrames(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                        g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z, g_BaseCoords[r->nextBase].x,
                        g_BaseCoords[r->nextBase].z);
    frames += 45;
    if (g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.awayTeamBattingInd_battingTeam] >= 3) {
        frames -= 30;
    } else {
        frames += lbl_3_data_1C88[g_GameLogic.runnerAIInd[g_GameLogic.homeTeamBattingInd_fieldingTeam]];
    }
    if (g_Ball.ballZoneAwayFromHome <= 1) {
        if (frames - 20 > r->framesToNextBase) {
            return RUN_DIRECTION_COMMAND_ADVANCE;
        }
    } else if (frames > r->framesToNextBase) {
        return RUN_DIRECTION_COMMAND_ADVANCE;
    }
    return RUN_DIRECTION_COMMAND_RETREAT;
}

// .text:0x00083714 size:0xAAC mapped:0x806C27A8
void RunnerAIUpdateDuringPlay(void) {
    int j;
    int i;
    int fielder;
    int decisions[4];
    int decision = 3;
    s16 contact;
    int frame = 0;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && g_GameLogic.FrameCountOfCurrentPitch < g_RunningLogic._14) {
        return;
    }
    if (g_FieldingLogic._10E != 0) {
        return;
    }

    if (g_Ball.framesSinceHit >= 0 && g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
        decision = RunnerAIRateHitDifficulty();
    } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED || g_Ball.ballState == 3) {
        frame = RunnerAIGetEarliestPickupFrames(&fielder);
    }

    contact = g_Ball.AtBat_ContactResult;
    if (g_Ball.framesSinceHit < 0) {
        contact = -2;
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && g_Ball.hitClassification1 == 0) {
        contact = BALL_RESULT_TYPE_LANDED;
    }

    for (i = 3; i >= 0; i--) {
        InMemRunnerType* r = &g_Runners[i];

        decisions[i] = RUN_DIRECTION_COMMAND_NONE;
        if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD || r->unused_const_1 == 0 || g_Strikes.outs >= 3 ||
            g_FieldingLogic._10E != 0) {
            continue;
        }
        if (i == 0 && g_Ball.framesSinceHit < r->delayBeforeStartingToRun) {
            decisions[i] = RUN_DIRECTION_COMMAND_STOP;
        } else if (i == 0 && g_Ball.framesSinceHit == r->delayBeforeStartingToRun) {
            decisions[i] = RUN_DIRECTION_COMMAND_ADVANCE;
        } else if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
            decisions[i] = RUN_DIRECTION_COMMAND_ADVANCE;
        } else if (i == 0 && g_Ball.framesSinceHit == -1) {
            decisions[i] = RUN_DIRECTION_COMMAND_STOP;
        } else if (i == 0 && r->currentBase == 0) {
        } else if ((g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR ||
                   g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED) && g_FieldingLogic._108 != 0) {
            decisions[i] = RUN_DIRECTION_COMMAND_RETREAT;
        } else if (g_Ball.howFoulTheBallWillBe >= 2 &&
                   (g_Ball.numFieldersWhoHandledBallDuringPlay == 0 || g_Ball.bobbleLocation_1fair_2foul != 1)) {
            decisions[i] = RUN_DIRECTION_COMMAND_RETREAT;
        } else if (g_Strikes.storedOuts == 2 && g_FieldingLogic._107 == 0 &&
                   r->currentBase == r->startingBase_baseAchieved) {
            decisions[i] = RUN_DIRECTION_COMMAND_ADVANCE;
        } else {
            int found;
            int ret;

            if (contact == BALL_RESULT_TYPE_CAUGHT) {
                if (r->tagUpInd == TAG_UP_TYPE_TAGGED) {
                    decisions[i] = RUN_DIRECTION_COMMAND_RETREAT;
                    r->relatedToRunnerPos = 0;
                    r->unused_someBaseNum = -1;
                    continue;
                }
                for (j = 3; j > i; j--) {
                    if (g_Runners[j].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD &&
                        g_Runners[j].tagUpInd == TAG_UP_TYPE_TAGGED) {
                        decisions[i] = RUN_DIRECTION_COMMAND_RETREAT;
                        r->unused_someBaseNum = -1;
                    }
                }
            }
            if (contact == BALL_RESULT_TYPE_CAUGHT && r->tagUpInd == TAG_UP_TYPE_TAGGED) {
                decisions[i] = RUN_DIRECTION_COMMAND_RETREAT;
                continue;
            }
            if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE && contact >= BALL_RESULT_TYPE_LANDED &&
                contact <= BALL_RESULT_TYPE_FIELDED) {
                decisions[i] = RUN_DIRECTION_COMMAND_ADVANCE;
                continue;
            }
            if (r->unused_someBaseNum >= 0) {
                if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT && r->tagUpInd != TAG_UP_TYPE_NONE) {
                    r->unused_someBaseNum = -1;
                } else if (r->unused_someBaseNum == r->currentBase) {
                    r->unused_someBaseNum = -1;
                } else if (r->actionCode != 0) {
                    r->unused_someBaseNum = -1;
                } else {
                    decisions[i] = RUN_DIRECTION_COMMAND_ADVANCE;
                    continue;
                }
            }
            found = 0;
            for (j = 0; j < i; j++) {
                if (g_Runners[j].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD &&
                    r->currentBase == g_Runners[j].currentBase &&
                    (j != 0 || (g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR &&
                     g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_CAUGHT))) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                decisions[i] = RUN_DIRECTION_COMMAND_ADVANCE;
                continue;
            }
            if (!(r->fractionalBasesRan > 0.2)) {
                if (r->distanceFromBall < 20.0f && g_Ball.ballState == 3) {
                    r->relatedToRunnerPos = 0;
                }
                if (g_FieldingLogic._0C4 == 5 || g_FieldingLogic._0C4 == 6 || g_FieldingLogic._0C4 == r->currentBase) {
                    if (r->percentTowardsNextBase >= 0.125f && r->runningDirectionCode == 1 &&
                        g_Ball.ballZoneAwayFromHome <= 3) {
                        r->relatedToRunnerPos = 0;
                    }
                }
                if (r->baseStandingOn >= 0 && r->baseRoundingState == 2) {
                    r->relatedToRunnerPos = 1;
                    if (0.0f == r->groundVelocity[0]) {
                        r->relatedToRunnerPos = 0;
                    }
                }
            }
            ret = RunnerAICheckRunnersAhead(i, decision, decisions);
            if (ret == 1) {
                if (g_Ball.framesSinceHit < 60 || g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
                    decisions[i] = RUN_DIRECTION_COMMAND_STOP;
                } else {
                    decisions[i] = RUN_DIRECTION_COMMAND_RETREAT;
                }
            } else if (ret == 2) {
                decisions[i] = RUN_DIRECTION_COMMAND_STOP;
            } else if (g_Ball.framesSinceHit != -1 && g_Ball.framesSinceHit >= 10) {
                if (contact == BALL_RESULT_TYPE_IN_AIR) {
                    if (g_Ball.pauseBallMovementWhenInPlant != 0) {
                        decisions[i] = RunnerAIDecideOnFlyBall(i, 5);
                    } else if (g_Ball.maxYOfHit <= 1.2f) {
                        decisions[i] = RunnerAIDecideOnLooseBall(i, frame);
                    } else {
                        decisions[i] = RunnerAIDecideOnFlyBall(i, decision);
                    }
                } else if (g_Ball.ballStoppingCode1ReallySlow2Stopped != 0 &&
                           (g_Ball.ballState == 3 || (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED &&
                            g_Ball.framesSinceHit > 400))) {
                    decisions[i] = RunnerAIDecideOnStoppedBall(i, frame);
                } else if (g_Ball.numberOfThrowsDuringPlay >= 1 && g_Ball.ballState == 3 &&
                           (g_Ball.ballVelocity < 0.1f || g_FieldingLogic._12C != 0)) {
                    decisions[i] = RunnerAIDecideOnStoppedBall(i, frame);
                } else if (contact == BALL_RESULT_TYPE_LANDED || g_Ball.ballState == 3) {
                    decisions[i] = RunnerAIDecideOnLooseBall(i, frame);
                } else if (g_Ball.ballState == 1) {
                    decisions[i] = RunnerAIDecideWithBallHeld(i);
                } else {
                    decisions[i] = RunnerAIDecideDuringThrow(i);
                }
            }
        }
    }

    for (i = 3; i >= 0; i--) {
        if (decisions[i] != RUN_DIRECTION_COMMAND_NONE) {
            RunnerAICommandDirection(i, decisions[i]);
        }
    }
    if (g_GameLogic.battingAIInd[g_GameLogic.homeTeamBattingInd_fieldingTeam] != 0) {
        RunnersUpdateMashInput();
    }
}

// .text:0x000835B0 size:0x164 mapped:0x806C2644
void RunnersUpdateMashInput(void) {
    if (g_GameLogic._13E[g_GameLogic.homeTeamBattingInd_fieldingTeam] == 0) {
        InputStruct* input = &g_Controls[g_GameLogic.teams[g_GameLogic.teamBatting]];
        if (input->newButtonInput & 0xF00) {
            g_Runners[0].newButtonThisFrame_forMashPurposes = 1;
            g_Runners[1].newButtonThisFrame_forMashPurposes = 1;
            g_Runners[2].newButtonThisFrame_forMashPurposes = 1;
            g_Runners[3].newButtonThisFrame_forMashPurposes = 1;
        }
    } else if (g_AiLogic._44 > 0 &&
               g_Ball.framesSinceHit >=
                   lbl_3_data_1C58[g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam]][0]) {
        if (g_AiLogic._77 != 0) {
            g_AiLogic._77--;
        } else {
            if (RandomInt_Game(100) <
                lbl_3_data_1C58[g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam]][3]) {
                g_Runners[0].newButtonThisFrame_forMashPurposes = 1;
                g_Runners[1].newButtonThisFrame_forMashPurposes = 1;
                g_Runners[2].newButtonThisFrame_forMashPurposes = 1;
                g_Runners[3].newButtonThisFrame_forMashPurposes = 1;
                g_AiLogic._44--;
            }
            g_AiLogic._77 =
                lbl_3_data_1C58[g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam]][2];
        }
    }
}

// .text:0x000833EC size:0x1C4 mapped:0x806C2480
void RunnerUpdateStep(int runner) {
    InMemRunnerType* r;

    RunnerUpdateBaselineProgress(runner);
    r = &g_Runners[runner];
    RunnerApplyRunCommand(runner);
    if (r->runningToDugoutInd != 0) {
        r->baseRoundingState = 0;
        r->actionCode = 0;
    } else {
        RunnerCheckRoundBase(runner);
        RunnerCheckBodyCheck(runner);
        if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
            if (runner == 0 && r->nextBase == 1) {
                BatterRunnerCheckOverrunFirst();
            } else if (r->baseRoundingState == 1) {
                r->baseRoundingState = 0;
            }
            RunnerCheckRunToDugout(runner);
        }
    }
    RunnerUpdateSpeed(runner);
    RunnerCheckReachedBase(runner);
    RunnerUpdatePathPosition(runner);
    RunnerUpdateBaselineProgress(runner);
}

// .text:0x0008307C size:0x370 mapped:0x806C2110
void RunnerUpdateBaselineProgress(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    int base;
    int ahead;
    int next;
    f32 distCurrent;
    f32 distNext;

    if ((r->runningToDugoutInd != 1 || r->runningToDugoutStage == 0) && g_Pitcher.pitcherActionState != 6) {
        base = r->fractionalBasesRan;
        r->currentBaseCoordinates.y = 0.0f;
        ahead = base + 1;
        r->nextBaseCoordinates.y = 0.0f;
        next = ahead % 4;
        if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
            r->currentBaseCoordinates.x = lbl_3_data_4A34[base].x;
            r->currentBaseCoordinates.z = lbl_3_data_4A34[base].z;
        } else if (ahead == 1) {
            r->currentBaseCoordinates.x = g_Batter.batterPos.x;
            r->currentBaseCoordinates.z = g_Batter.batterPos.z;
        } else {
            r->currentBaseCoordinates.x = lbl_3_data_4A34[base].x;
            r->currentBaseCoordinates.z = lbl_3_data_4A34[base].z;
        }
        r->nextBaseCoordinates.x = lbl_3_data_4A34[next].x;
        r->nextBaseCoordinates.z = lbl_3_data_4A34[next].z;
        distCurrent = VEC_DISTANCE_XZ(&r->currentBaseCoordinates, &r->position);
        distNext = VEC_DISTANCE_XZ(&r->nextBaseCoordinates, &r->position);
        r->calculatedLengthOfCurrentBaseline = distCurrent + distNext;
        r->fractionOfCalculatedBaselineRan = distCurrent / (distCurrent + distNext);
        r->distToCurrentBase = distCurrent;
        r->distToNextBase = distNext;
        r->currentBase = base;
        r->nextBase = next;
        RunnerCalcFramesToBases(runner, &r->framesToPreviousBase, &r->framesToNextBase);
    }
}

// .text:0x00082F80 size:0xFC mapped:0x806C2014
void RunnerCalcFramesToBases(int runner, s16* framesBack, s16* framesForward) {
    InMemRunnerType* r = &g_Runners[runner];
    int frames;
    f32 dist;
    f32 v;

    frames = 0;
    dist = r->percentTowardsNextBase_slideAdj;
    if (dist > 0.0f) {
        if (r->percentRanPerFrame_slideAdj < r->velocityPercent_stamAdj) {
            v = r->percentRanPerFrame_slideAdj;
            for (;;) {
                v += r->accelerationPercent_stamAdj;
                frames++;
                if (v > r->velocityPercent_stamAdj) {
                    dist -= r->velocityPercent_stamAdj;
                    break;
                }
                dist -= v;
                if (dist < 0.0f) {
                    break;
                }
            }
        }
        frames += (int)(dist / r->velocityPercent_stamAdj) + 1;
    }
    *framesForward = frames;

    frames = 0;
    dist = r->percentFromCurrentBase_slideAdj;
    if (dist > 0.0f) {
        if (r->percentRanPerFrame_slideAdj > -r->velocityPercent_stamAdj) {
            v = r->percentRanPerFrame_slideAdj;
            for (;;) {
                v -= r->accelerationPercent_stamAdj;
                frames++;
                if (v < -r->velocityPercent_stamAdj) {
                    dist -= r->velocityPercent_stamAdj;
                    break;
                }
                dist -= v;
                if (dist < 0.0f) {
                    break;
                }
            }
        }
        frames += (int)(dist / r->velocityPercent_stamAdj) + 1;
    }
    *framesBack = frames;
}

// .text:0x00082670 size:0x910 mapped:0x806C1704
void RunnerUpdateSpeed(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    int turnaround = r->turnaroundCode;
    f32 topSpeed;
    f32 boost;
    f32 baseFraction;
    int capped;

    if (g_GamePauseState._1D5 != 0) {
        return;
    }
    r->groundVelocity[3] = r->groundVelocity[2];
    r->groundVelocity[2] = r->groundVelocity[1];
    r->groundVelocity[1] = r->groundVelocity[0];
    if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        if (runner == 0 && r->delayBeforeStartingToRun > g_Ball.framesSinceHit) {
            return;
        }
        if (r->batterStayInBattersBoxReason == 3) {
            r->acceleration = 0.0f;
            return;
        }
    }
    if (r->actionCode != 0) {
        RunnerUpdateBaseAction(runner);
        goto advance;
    }
    if (r->overRun1BStage != 0 && RunnerUpdateOverrunFirst(runner) != 0) {
        return;
    }
    if (r->overrunBaseStage != 0 && RunnerUpdateOverrunBase(runner) != 0) {
        return;
    }
    if (r->leadOffStatus == 1) {
        RunnerUpdateLeadoff(runner);
        goto slide;
    }
    if (r->slideHomeFrames_CountDown != 0) {
        return;
    }
    if (r->fractionalBasesRan >= 4.0f) {
        return;
    }
    r->acceleration = 0.0f;
    r->turnaroundCode = 0;
    if (r->framesSinceLastDirectionChange < 0x7FFE) {
        r->framesSinceLastDirectionChange++;
    } else {
        r->framesSinceLastDirectionChange = 0x7FFF;
    }
    if (r->nextDirectionBeingProcessed == 1) {
        if (r->runningDirectionCode == 3) {
            r->acceleration = r->baseAccelerationWhileChaingingDirection * r->accelerationStaminaEffectWhileChangingDirection;
        } else {
            r->acceleration = r->baseAcceleration * r->accelerationStaminaEffect;
        }
    } else if (r->nextDirectionBeingProcessed == 2) {
        if (r->runningDirectionCode == 1) {
            r->acceleration = -(r->baseAccelerationWhileChaingingDirection * r->accelerationStaminaEffectWhileChangingDirection);
        } else if (r->runningDirectionCode == 3) {
            r->acceleration = r->baseAccelerationWhileChaingingDirection * r->accelerationStaminaEffectWhileChangingDirection;
        } else if (r->runningDirectionCode == 2) {
            r->groundVelocity[0] = 0.0f;
        }
    } else if (r->nextDirectionBeingProcessed == 3) {
        if (r->runningDirectionCode == 1) {
            r->acceleration = -(r->baseAccelerationWhileChaingingDirection * r->accelerationStaminaEffectWhileChangingDirection);
        } else {
            r->acceleration = -(r->baseAcceleration * r->accelerationStaminaEffect);
        }
    } else if (r->runningDirectionCode == 1) {
        r->acceleration = r->baseAcceleration * r->accelerationStaminaEffect;
    } else if (r->runningDirectionCode == 3) {
        r->acceleration = -(r->baseAcceleration * r->accelerationStaminaEffect);
    } else if (r->runningDirectionCode == 2) {
        r->groundVelocity[0] = 0.0f;
    }
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        boost = lbl_3_data_218BC[16] * g_Minigame.miniGameCurrentPoints[r->miniGamePlayerNum] + 1.0f;
        if (boost > lbl_3_data_218BC[17]) {
            boost = lbl_3_data_218BC[17];
        }
        if (g_Minigame.playerIDWithPowerup[0] == runner) {
            boost *= lbl_3_data_2191C[1];
        }
        topSpeed = boost * (r->maximumBaseVelocity * r->staminaMult);
    } else if (r->stealingStatus != 0) {
        topSpeed = lbl_3_data_4B88[1] * (r->maximumBaseVelocity * r->staminaMult);
    } else {
        topSpeed = lbl_3_data_4B88[0] * (r->maximumBaseVelocity * r->staminaMult);
    }
    capped = 0;
    r->groundVelocity[0] += r->acceleration;
    if (r->groundVelocity[0] > topSpeed) {
        r->groundVelocity[0] = topSpeed;
        capped = 1;
    }
    if (r->groundVelocity[0] < -topSpeed) {
        r->groundVelocity[0] = -topSpeed;
        capped = -1;
    }
    if (capped != 0) {
        if (r->newButtonThisFrame_forMashPurposes != 0) {
            r->framesSinceLastMash = r->FramesUntilNotSprinting;
            r->mashPercent += r->percentAddedPerMash;
            if (r->mashPercent > 1.0f) {
                r->mashPercent = 1.0f;
            }
        } else if (r->framesSinceLastMash != 0) {
            r->framesSinceLastMash--;
        } else {
            r->mashPercent -= r->stamina_MashPercentTakenAwayPerFrame;
            if (r->mashPercent < 0.0f) {
                r->mashPercent = 0.0f;
            }
        }
        r->mashVeloAdjustment = r->mashPercent * r->maxMashVeloAdjustment;
        if (capped == 1 && r->acceleration > 0.0f) {
            r->groundVelocity[0] += r->mashVeloAdjustment;
        } else if (r->acceleration < 0.0f) {
            r->groundVelocity[0] -= r->mashVeloAdjustment;
        }
    } else {
        r->mashPercent = 0.0f;
        r->framesSinceLastMash = 0;
    }
    if (r->nextDirectionBeingProcessed == 1) {
        if (r->groundVelocity[0] >= 0.0f) {
            if (r->runningDirectionCode != 1) {
                r->runnerDirectionCode_stored = r->runningDirectionCode;
            }
            r->runningDirectionCode = 1;
            r->nextDirectionBeingProcessed = 0;
            r->framesSinceLastDirectionChange = 0;
            if (turnaround == 2 || r->groundVelocity[1] < 0.0f || r->groundVelocity[2] < 0.0f || r->groundVelocity[3] < 0.0f) {
                r->turningAroundInd = 1;
                playSoundEffect(0x174);
            } else {
                r->turningAroundInd = 0;
            }
            r->leadOffStatus = 0;
        } else {
            r->turnaroundCode = 2;
        }
    } else if (r->nextDirectionBeingProcessed == 2) {
        if ((r->runningDirectionCode == 1 && r->groundVelocity[0] < 0.0f) ||
            (r->runningDirectionCode == 3 && r->groundVelocity[0] > 0.0f) || r->groundVelocity[0] == 0.0f) {
            if (r->runningDirectionCode != 2) {
                r->runningDirectionCode = 2;
                r->framesSinceLastDirectionChange = 0;
            }
            r->nextDirectionBeingProcessed = 0;
            r->groundVelocity[0] = 0.0f;
            r->turningAroundInd = 0;
        } else {
            r->turnaroundCode = 1;
        }
    } else if (r->nextDirectionBeingProcessed == 3) {
        if (r->groundVelocity[0] <= 0.0f) {
            if (r->runningDirectionCode != 3) {
                r->runnerDirectionCode_stored = r->runningDirectionCode;
            }
            r->runningDirectionCode = 3;
            r->nextDirectionBeingProcessed = 0;
            r->framesSinceLastDirectionChange = 0;
            if (turnaround == 2 || r->groundVelocity[1] > 0.0f || r->groundVelocity[2] > 0.0f || r->groundVelocity[3] > 0.0f) {
                r->turningAroundInd = 1;
                playSoundEffect(0x174);
            } else {
                r->turningAroundInd = 0;
            }
        } else {
            r->turnaroundCode = 2;
        }
    }
    if (r->runningDirectionCode == 1) {
        r->baseRunningTowards = r->nextBase;
    } else if (r->runningDirectionCode == 3) {
        if (r->baseStandingOn >= 0 && r->startingBase_baseAchieved == r->baseStandingOn &&
            r->tagUpInd == TAG_UP_TYPE_TAGGED) {
            r->baseRunningTowards = (r->currentBase + 3) & 3;
        } else {
            r->baseRunningTowards = r->currentBase;
        }
    }
    baseFraction = 1.0f / r->calculatedLengthOfCurrentBaseline;
    r->percentRanPerFrame_slideAdj = r->groundVelocity[0] * baseFraction;
    r->velocityPercent_stamAdj = baseFraction * (r->maximumBaseVelocity * r->staminaMult);
    r->accelerationPercent_stamAdj = baseFraction * (r->baseAcceleration * r->accelerationStaminaEffect);
advance:
    if (r->percentRanPerFrame_slideAdj != 0.0f) {
        f32 scaled = 10000.0f * (r->fractionalBasesRan + r->percentRanPerFrame_slideAdj);
        baseFraction = (int)scaled / 10000.0f;
        r->fractionalBasesRan = baseFraction;
        r->percentTowardsNextBase = ((int)scaled % 10000) / 10000.0f;
    }
slide:
    r->percentFromCurrentBase_slideAdj = r->percentTowardsNextBase - r->slidingAdjustment_backwards;
    r->percentTowardsNextBase_slideAdj = (1.0f - r->percentTowardsNextBase) - r->slidingAdjustment_forwards;
    if (r->overRun1BStage != 0) {
        RunnerUpdateOverrunFirst(runner);
    }
}

// .text:0x000823B4 size:0x2BC mapped:0x806C1448
void RunnerUpdateBaseAction(int runner) {
    InMemRunnerType* r = &g_Runners[runner];

    r->actionFrames_countUp++;
    r->actionFrames_countDown--;
    if (r->actionStage == 1) {
        if (r->actionInForwardDirectionInd != 0) {
            f32 dist = (1.0f - r->slidingAdjustment_forwards) - r->percentTowardsNextBase;
            if (r->actionFrames_countDown <= 0) {
                r->percentRanPerFrame_slideAdj = 0.03f + dist;
            } else {
                r->percentRanPerFrame_slideAdj = dist / (r->actionFrames_countDown + 1);
            }
        } else {
            f32 dist = r->percentTowardsNextBase - r->slidingAdjustment_backwards;
            if (r->actionFrames_countDown <= 0) {
                r->percentRanPerFrame_slideAdj = -dist - 0.03f;
            } else {
                r->percentRanPerFrame_slideAdj = -dist / (r->actionFrames_countDown + 1);
            }
        }
        if (r->actionFrames_countDown <= 0) {
            r->actionFrames_countUp = 0;
            r->actionFrames_countDown = lbl_3_data_7760[r->charID][3];
            r->actionStage = 2;
            r->percentRanPerFrame_slideAdj = 0.0f;
            r->fractionalBasesRan = r->baseRunningTowards;
            r->percentTowardsNextBase = 0.0f;
            if (r->baseRunningTowards == 0) {
                r->fractionalBasesRan = 4.0f;
            }
            if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
                r->actionStage = 3;
            }
        }
    } else if (r->actionStage == 2) {
        r->groundVelocity[0] = 0.0f;
        r->percentRanPerFrame_slideAdj = 0.0f;
        if (r->actionFrames_countDown <= 0) {
            r->actionCode = 0;
            r->actionStage = 0;
            if (r->baseStandingOn >= 0) {
                RunnerStopOnBase(runner);
                RunnerSetBase(runner, r->baseStandingOn);
                r->framesSinceLastDirectionChange = 1;
            }
        }
    }
}

// .text:0x00081EAC size:0x508 mapped:0x806C0F40
int RunnerUpdateOverrunFirst(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    f32 distFirst;
    f32 distSecond;
    f32 pct;

    if (r->fractionalBasesRan < 1.0f) {
        return 0;
    }
    if (r->nextDirectionBeingProcessed == 1) {
        r->overRun1BStage = 0;
        r->runningDirectionCode = 2;
        r->overrunning1BIndicator = 1;
        distFirst = VEC_DISTANCE_XZ(&lbl_3_data_4A34[1], &r->position);
        distSecond = VEC_DISTANCE_XZ(&lbl_3_data_4A34[2], &r->position);
        pct = (int)(10000.0f * (distFirst / (distFirst + distSecond))) / 10000.0f;
        r->percentTowardsNextBase = pct;
        r->fractionalBasesRan = 1.0f + pct;
        r->fractionalBasesRan_stored = r->fractionalBasesRan;
        r->percentTowardsNextBase_stored = r->percentTowardsNextBase;
        r->groundVelocity[0] = 0.0f;
        r->percentRanPerFrame_slideAdj = 0.0f;
        r->percentFromCurrentBase_slideAdj = r->percentTowardsNextBase - r->slidingAdjustment_backwards;
        r->percentTowardsNextBase_slideAdj = (1.0f - r->percentTowardsNextBase) - r->slidingAdjustment_forwards;
        return 1;
    }
    if (r->overRun1BStage == 1) {
        r->overRun1BStage = 2;
        r->overrunBaseFrames_countUp = 0;
        r->overrunBaseFrames_countDown = lbl_3_data_4B40[0];
        r->runningDirectionCode = 4;
        r->overrun1B_someDistConst_proportionPerFrame =
            1.0f / ((r->overrunBaseFrames_countDown + 1) * (r->overrunBaseFrames_countDown / 2));
        r->overrun1B_somePositionControl = 0.0f;
    }
    if (r->overRun1BStage == 2) {
        r->overrunBaseFrames_countUp++;
        r->overrunBaseFrames_countDown--;
        if (r->overrunBaseFrames_countDown == 0) {
            r->overRun1BStage = 3;
            r->overrunBaseFrames_countUp = 0;
            r->overrunBaseFrames_countDown = lbl_3_data_4B40[1];
        } else {
            r->overrun1B_somePositionControl +=
                r->overrun1B_someDistConst_proportionPerFrame * r->overrunBaseFrames_countDown;
        }
    }
    if (r->overRun1BStage == 3) {
        r->overrunBaseFrames_countUp++;
        r->overrunBaseFrames_countDown--;
        if (r->overrunBaseFrames_countDown == 0) {
            r->runningDirectionCode = 2;
            r->overRun1BStage = 0;
            RunnerSetBase(runner, 1);
            return 1;
        }
    }
    return 1;
}

// .text:0x00081BC8 size:0x2E4 mapped:0x806C0C5C
int RunnerUpdateOverrunBase(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    f32 sum;

    if (r->runningDirectionDesired == 1) {
        r->nextDirectionBeingProcessed = 1;
        r->overrunBaseStage = 0;
        return 0;
    }
    if (r->overrunBaseStage == 1) {
        r->overrunBaseStage = 2;
        r->overrunBaseFrames_countUp = 0;
        r->overrunBaseFrames_countDown = lbl_3_data_4B48[0];
        r->runningDirectionCode = 5;
        sum = (r->overrunBaseFrames_countDown + 1) * (r->overrunBaseFrames_countDown / 2);
        sum = lbl_3_data_4B44 / sum;
        r->overrun1B_someDistConst_proportionPerFrame = sum;
    }
    if (r->overrunBaseStage == 2) {
        r->overrunBaseFrames_countUp++;
        r->overrunBaseFrames_countDown--;
        if (r->overrunBaseFrames_countDown < 0) {
            r->overrunBaseStage = 3;
            r->overrunBaseFrames_countUp = 0;
            r->overrunBaseFrames_countDown = lbl_3_data_4B48[1];
            r->overrun1B_someDistConst_proportionPerFrame =
                (r->slidingAdjustment_backwards - r->percentTowardsNextBase) / r->overrunBaseFrames_countDown;
        } else {
            r->percentRanPerFrame_slideAdj = r->overrun1B_someDistConst_proportionPerFrame * r->overrunBaseFrames_countDown;
        }
    }
    if (r->overrunBaseStage == 3) {
        r->overrunBaseFrames_countUp++;
        r->overrunBaseFrames_countDown--;
        if (r->overrunBaseFrames_countDown < 0) {
            r->overrunBaseStage = 0;
            RunnerStopOnBase(runner);
            RunnerSetBase(runner, r->currentBase);
        } else {
            r->percentRanPerFrame_slideAdj = r->overrun1B_someDistConst_proportionPerFrame;
            r->offsetFromNormalRunningPathInd = 0;
        }
    }
    r->fractionalBasesRan += r->percentRanPerFrame_slideAdj;
    r->percentTowardsNextBase += r->percentRanPerFrame_slideAdj;
    r->percentFromCurrentBase_slideAdj = r->percentTowardsNextBase - r->slidingAdjustment_backwards;
    r->percentTowardsNextBase_slideAdj = (1.0f - r->percentTowardsNextBase) - r->slidingAdjustment_forwards;
    return 1;
}

// .text:0x00081AEC size:0xDC mapped:0x806C0B80
void RunnerUpdateLeadoff(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    f32 step;

    if (r->leadoffDurationFrames < 0x7FFE) {
        r->leadoffDurationFrames++;
    } else {
        r->leadoffDurationFrames = 0x7FFF;
    }
    if (r->leadOffTotalFrameCountDown <= 0) {
        r->leadOffStatus = 2;
        r->percentRanPerFrame_slideAdj = 0.0f;
        return;
    }
    step = r->leadoffDistancePercent + r->slidingAdjustment_backwards;
    step -= r->percentTowardsNextBase;
    step /= r->leadOffTotalFrameCountDown;
    r->percentRanPerFrame_slideAdj = step;
    r->percentTowardsNextBase += step;
    r->fractionalBasesRan = r->startingBase_baseAchieved + r->percentTowardsNextBase;
    r->leadOffTotalFrameCountDown--;
}

// .text:0x00081AB8 size:0x34 mapped:0x806C0B4C
void RunnerStopOnBase(int runner) {
    InMemRunnerType* r = &g_Runners[runner];

    r->runningDirectionCode = 2;
    r->nextDirectionBeingProcessed = 2;
    r->groundVelocity[0] = 0.0f;
    r->percentRanPerFrame_slideAdj = 0.0f;
    r->roundingStrengthPercent = 0.0f;
}

// .text:0x00081190 size:0x928 mapped:0x806C0224
void RunnerCheckReachedBase(int runner) {
    int reverse = 0;
    int arrived = -1;
    InMemRunnerType* r = &g_Runners[runner];
    s16 prevBase = r->baseStandingOn;

    if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD &&
        r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY &&
        r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_SCORED_DEAD_BALL) {
        return;
    }
    if (r->groundVelocity[0] > 0.0f) {
        int base = r->fractionalBasesRan;
        if (base > (int)r->fractionalBasesRan_stored) {
            if (r->baseRoundingState == 2) {
                r->fractionalBasesRan = base;
                r->percentTowardsNextBase = 0.0f;
                if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
                    if (r->fractionalBasesRan >= 4.0f) {
                        r->fractionalBasesRan -= 4.0f;
                    }
                } else if (r->runningDirectionDesired != 1) {
                    r->runningDirectionCode = 2;
                    r->nextDirectionBeingProcessed = 2;
                    r->overrunBaseStage = 1;
                }
            } else if (r->baseRoundingState == 1) {
                r->fractionalBasesRan = base;
                r->percentTowardsNextBase = 0.0f;
            } else if (r->actionCode != 0) {
                r->fractionalBasesRan = base;
                r->percentTowardsNextBase = 0.0f;
                if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD) {
                    RunnerUpdateBaselineProgress(runner);
                }
            } else {
                arrived = base & 3;
            }
        }
    } else if (r->groundVelocity[0] < 0.0f) {
        if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
            reverse = 1;
        }
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT && r->tagUpInd == TAG_UP_TYPE_TAGGED &&
            r->currentBase > r->startingBase_baseAchieved) {
            reverse = 1;
        }
        if (reverse != 0) {
            if (r->fractionalBasesRan < 0.0f) {
                r->fractionalBasesRan += 4.0f;
                r->percentTowardsNextBase += 1.0f;
            }
        } else if (r->percentTowardsNextBase <= r->slidingAdjustment_backwards) {
            if (r->actionCode != 0) {
                r->fractionalBasesRan = (int)r->fractionalBasesRan + r->slidingAdjustment_backwards;
                r->percentTowardsNextBase = r->slidingAdjustment_backwards;
            } else {
                arrived = r->currentBase;
            }
        }
    }
    if (arrived >= 0) {
        RunnerStopOnBase(runner);
        RunnerSetBase(runner, arrived);
    }
    if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD ||
        (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DEAD_BALL &&
        g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL)) {
        r->baseStandingOn = -1;
        if (r->fractionalBasesRan > 0.5f || g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
            if (r->fractionalBasesRan >= 4.0f) {
                r->baseStandingOn = 0;
            } else if (r->percentTowardsNextBase <= r->slidingAdjustment_backwards) {
                r->baseStandingOn = r->fractionalBasesRan;
            } else if (r->percentTowardsNextBase >= 1.0f - r->slidingAdjustment_forwards) {
                r->baseStandingOn = ((int)r->fractionalBasesRan + 1) & 3;
            }
        }
        if (r->baseStandingOn >= 0) {
            if (r->groundVelocity[0] == 0.0f && r->percentTowardsNextBase > 0.5f) {
                RunnerSetBase(runner, r->baseStandingOn);
            }
            if (r->baseStandingOn == g_Ball.baseBallAndFielderAreOn && prevBase == -1) {
                g_FieldingLogic._125 = -1;
                if (g_FieldingLogic._116 == 1) {
                    if (g_Pitcher.strikeOutOrWalk != 2 ||
                        (!(r->furthestBaseForcedToGoToOnWalk > r->currentBase) &&
                         (r->forcedToAdvanceInd == 0 || r->currentBase != r->startingBase_baseAchieved))) {
                        r->baseOfFailedBodyCheck = r->baseStandingOn;
                        r->baseStandingOn = -1;
                        g_FieldingLogic._111 = 1;
                        g_FieldingLogic._0E8 = runner;
                    }
                } else if (g_Strikes.outs < 3 &&
                           (r->tagUpInd != TAG_UP_TYPE_TAGGED ||
                            g_Ball.baseBallAndFielderAreOn == r->startingBase_baseAchieved)) {
                    QueuePlayCall(2, 0);
                }
            } else if (prevBase == -1 && g_Ball.framesSinceHit > 100 && g_Ball.fielderWBallIndex >= 0 &&
                       g_Ball.ballDistanceFromBase[r->baseStandingOn] < 2.5f) {
                if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
                    QueuePlayCall(2, 0);
                } else if (r->tagUpInd == TAG_UP_TYPE_TAGGED) {
                    QueuePlayCall(2, 0);
                } else if (r->baseOfFailedBodyCheck < 0 && r->tagType != 2 &&
                           r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY &&
                           (g_FieldingLogic._111 == 2 || g_FieldingLogic._111 == 4)) {
                    QueuePlayCall(2, 0);
                }
            }
            RunnerUpdateBaselineProgress(runner);
            if (r->baseStandingOn == r->startingBase_baseAchieved && r->tagUpInd == TAG_UP_TYPE_TAGGED) {
                r->tagUpInd = TAG_UP_TYPE_NONE;
            }
            if (r->runningDirectionCode == 1) {
                if (r->percentTowardsNextBase < 0.5f) {
                    r->roundingInitiaializedInd = 0;
                    r->offsetPositionForRoundingInd = 0;
                }
            } else if (r->runningDirectionCode == 3) {
                if (r->percentTowardsNextBase > 0.5f) {
                    r->roundingInitiaializedInd = 0;
                    r->offsetPositionForRoundingInd = 0;
                }
            } else {
                r->roundingInitiaializedInd = 0;
                r->offsetPositionForRoundingInd = 0;
            }
            r->overrunning1BIndicator = 0;
        }
        if (r->baseStandingOn == 0) {
            if (g_Strikes.outs < 3 && g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES &&
                (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED ||
                 g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FIELDED ||
                 (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT && r->tagUpInd == TAG_UP_TYPE_NONE) ||
                 (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && g_Strikes.storedOuts == 2) ||
                  g_Practice.practiceType_2 == 3)) {
                r->runningDirectionCode = 0;
                r->runnerOnFieldOrOutOrScored = RUNNER_STATUS_SCORED_DURING_PLAY;
                if (g_GameLogic.EventTriggers_EndOfGame != 0) {
                    r->runnerOnFieldOrOutOrScored = RUNNER_STATUS_SCORED_DEAD_BALL;
                } else if (g_Ball.deadBallReason != DEAD_BALL_REASON_NONE) {
                    r->runnerOnFieldOrOutOrScored = RUNNER_STATUS_SCORED_DEAD_BALL;
                } else {
                    g_Scores._9C++;
                }
                if (r->actionCode != 0) {
                    r->runningToDugoutInd = 2;
                } else {
                    r->runningToDugoutInd = 3;
                }
                r->runningToDugoutStage = 0;
            }
            if (r->actionCode != 0 && r->slideHomeFrames_CountDown == 0 &&
                g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
                r->slideHomeFrames_CountDown = lbl_3_data_4C54[0];
            }
        } else if (r->fractionalBasesRan >= 4.0f && g_GameLogic.EventTriggers_EndOfGame != 0 && r->actionCode != 0) {
            r->runningToDugoutInd = 2;
        }
    }
}

// .text:0x000810C4 size:0xCC mapped:0x806C0158
void RunnerSetBase(int runner, int base) {
    InMemRunnerType* r = &g_Runners[runner];
    int next = (base + 1) & 3;

    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        r->runningAngle = lbl_3_data_4B58[base].z;
        r->percentTowardsNextBase = 0.0f;
    } else {
        r->percentTowardsNextBase = r->slidingAdjustment_backwards;
    }
    r->fractionalBasesRan = r->percentTowardsNextBase + base;
    r->baseStandingOn = base;
    r->currentBaseCoordinates.x = lbl_3_data_4A34[base].x;
    r->currentBaseCoordinates.z = lbl_3_data_4A34[base].z;
    r->nextBaseCoordinates.x = lbl_3_data_4A34[next].x;
    r->nextBaseCoordinates.z = lbl_3_data_4A34[next].z;
}

// .text:0x00080028 size:0x109C mapped:0x806BF0BC
void RunnerUpdatePathPosition(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    VecXYZ p;
    f32 bx;
    f32 bz;
    f32 by;
    VecXYZ out;
    VecXYZ d;
    f32 a;
    f32 b;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 t;

    if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        if (g_Ball.framesSinceHit <= 0 && runner == 0) {
            r->position.x = g_Batter.batterPos.x;
            r->position.y = 0.0f;
            r->position.z = g_Batter.batterPos.z;
            r->fractionalBasesRan = 0.0f;
            r->percentTowardsNextBase = 0.0f;
            r->fractionalBasesRan_stored = 0.0f;
            r->percentTowardsNextBase_stored = 0.0f;
            r->groundVelocity[0] = 0.0f;
            r->runningDirectionCode = 0;
            r->nextDirectionBeingProcessed = 0;
        } else if (r->overRun1BStage >= 2) {
            if (r->overRun1BStage == 2) {
                // The target writes this point into out's stack slot, which keeps the step stores below
                running_roundBasePosition(r->overrun1B_somePositionControl, (VecXZ*)&out, lbl_3_data_4B28, 3);
                r->position.x = ((VecXZ*)&out)->x;
                r->position.z = ((VecXZ*)&out)->z;
            } else if (r->overRun1BStage == 3) {
                GetPointBetweenBases(&p, 1, 2, r->slidingAdjustment_backwards);
                d.x = p.x - r->position.x;
                d.y = p.y - r->position.y;
                d.z = p.z - r->position.z;
                out.x = d.x / r->overrunBaseFrames_countDown;
                out.y = d.y / r->overrunBaseFrames_countDown;
                out.z = d.z / r->overrunBaseFrames_countDown;
                r->position.x += out.x;
                r->position.y += out.y;
                r->position.z += out.z;
            }
        } else if (r->slideHomeFrames_CountDown != 0) {
            r->slideHomeFrames_CountDown--;
        } else if (r->actionCode != 0 && r->actionStage == 2) {
            if (r->timeStandingOnBase >= 6) {
                if (r->baseOfFailedBodyCheck >= 0) {
                    GetPointBetweenBases(&p, r->baseOfFailedBodyCheck, (r->baseOfFailedBodyCheck + 1) & 3,
                               r->slidingAdjustment_backwards);
                } else {
                    GetPointBetweenBases(&p, r->baseStandingOn, (r->baseStandingOn + 1) & 3, r->slidingAdjustment_backwards);
                }
                d.x = p.x - r->position.x;
                d.y = p.y - r->position.y;
                d.z = p.z - r->position.z;
                out.x = d.x / r->actionFrames_countDown;
                out.y = d.y / r->actionFrames_countDown;
                out.z = d.z / r->actionFrames_countDown;
                r->position.x += out.x;
                r->position.y += out.y;
                r->position.z += out.z;
            }
        } else if (r->runningToDugoutInd == 1) {
                if (r->runningToDugoutStage == 0) {
                    r->nextBaseCoordinates.x =
                        lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.homeTeamBattingInd_fieldingTeam].x;
                    r->nextBaseCoordinates.z =
                        lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.homeTeamBattingInd_fieldingTeam].z;
                    dx = r->nextBaseCoordinates.x - r->position.x;
                    dz = r->nextBaseCoordinates.z - r->position.z;
                    dist = dolsqrtf2(dx * dx + dz * dz);
                    r->velocity.x = scaleValue(dx / dist, lbl_3_data_4B50);
                    r->velocity.z = scaleValue(dz / dist, lbl_3_data_4B50);
                    r->velocity.y = 0.0f;
                    r->runningToDugoutFrameCounter = 0;
                    r->framesToReachDugout = (s16)(dist / lbl_3_data_4B50) + 1;
                    r->runningToDugoutStage = 2;
                }
                if (r->runningToDugoutStage == 2) {
                    r->runningToDugoutFrameCounter++;
                    r->framesToReachDugout--;
                    r->position.x += r->velocity.x;
                    r->position.y += r->velocity.y;
                    r->position.z += r->velocity.z;
                    if (r->framesToReachDugout < 0) {
                        r->velocity.x = 0.0f;
                        r->velocity.y = 0.0f;
                        r->velocity.z = 0.0f;
                        r->runningToDugoutStage = 3;
                    }
                }
        } else if (r->runningToDugoutInd == 3) {
                if (r->runningToDugoutStage == 0) {
                    r->nextBaseCoordinates.x =
                        lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.homeTeamBattingInd_fieldingTeam].x;
                    r->nextBaseCoordinates.z =
                        lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.homeTeamBattingInd_fieldingTeam].z;
                    dx = r->nextBaseCoordinates.x - r->position.x;
                    dz = r->nextBaseCoordinates.z - r->position.z;
                    dist = dolsqrtf2(dx * dx + dz * dz);
                    dist = dolsqrtf2(r->velocity.x * r->velocity.x + r->velocity.z * r->velocity.z);
                    if (dist <= 0.0f) {
                        r->velocity.x = 1.0f;
                        r->velocity.z = -1.0f;
                    } else {
                        r->velocity.x /= dist;
                        r->velocity.z /= dist;
                    }
                    r->velocity.y = 0.0f;
                    r->velocity.x *= r->maximumBaseVelocity;
                    r->velocity.z *= r->maximumBaseVelocity;
                    r->runningToDugoutFrameCounter = 0;
                    r->framesToReachDugout = lbl_3_data_4B54;
                    r->runningToDugoutStage = 1;
                }
                if (r->runningToDugoutStage == 1) {
                    r->framesToReachDugout--;
                    r->position.x += r->velocity.x;
                    r->position.y += r->velocity.y;
                    r->position.z += r->velocity.z;
                    if (r->framesToReachDugout <= 0) {
                        r->nextBaseCoordinates.x =
                            lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.homeTeamBattingInd_fieldingTeam].x;
                        r->nextBaseCoordinates.z =
                            lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.homeTeamBattingInd_fieldingTeam].z;
                        dx = r->nextBaseCoordinates.x - r->position.x;
                        dz = r->nextBaseCoordinates.z - r->position.z;
                        dist = dolsqrtf2(dx * dx + dz * dz);
                        r->velocity.x = scaleValue(dx / dist, lbl_3_data_4B50);
                        r->velocity.z = scaleValue(dz / dist, lbl_3_data_4B50);
                        r->velocity.y = 0.0f;
                        r->runningToDugoutFrameCounter = 0;
                        r->framesToReachDugout = (s16)(dist / lbl_3_data_4B50) + 1;
                        r->runningToDugoutStage = 2;
                    }
                }
                if (r->runningToDugoutStage == 2) {
                    r->runningToDugoutFrameCounter++;
                    r->framesToReachDugout--;
                    r->position.x += r->velocity.x;
                    r->position.y += r->velocity.y;
                    r->position.z += r->velocity.z;
                    if (r->framesToReachDugout < 0) {
                        r->velocity.x = 0.0f;
                        r->velocity.y = 0.0f;
                        r->velocity.z = 0.0f;
                        r->runningToDugoutStage = 3;
                    }
                }
        } else if (r->runningToDugoutInd != 0) {
                if (r->runningToDugoutStage == 0) {
                    r->nextBaseCoordinates.x =
                        lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.homeTeamBattingInd_fieldingTeam].x;
                    r->nextBaseCoordinates.z =
                        lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.homeTeamBattingInd_fieldingTeam].z;
                    dx = r->nextBaseCoordinates.x - r->position.x;
                    dz = r->nextBaseCoordinates.z - r->position.z;
                    dist = dolsqrtf2(dx * dx + dz * dz);
                    r->velocity.x = scaleValue(dx / dist, lbl_3_data_4B50);
                    r->velocity.z = scaleValue(dz / dist, lbl_3_data_4B50);
                    r->velocity.y = 0.0f;
                    r->runningToDugoutFrameCounter = 0;
                    r->framesToReachDugout = (s16)(dist / lbl_3_data_4B50) + 1;
                    r->runningToDugoutStage = 2;
                }
                if (r->runningToDugoutStage == 2) {
                    r->runningToDugoutFrameCounter++;
                    r->framesToReachDugout--;
                    r->position.x += r->velocity.x;
                    r->position.y += r->velocity.y;
                    r->position.z += r->velocity.z;
                    if (r->framesToReachDugout < 0) {
                        r->velocity.x = 0.0f;
                        r->velocity.y = 0.0f;
                        r->velocity.z = 0.0f;
                        r->runningToDugoutStage = 3;
                    }
                }
        } else {
            goto normal;
        }
    } else {
    normal:
        p.x = r->nextBaseCoordinates.x - r->currentBaseCoordinates.x;
        p.y = r->nextBaseCoordinates.y - r->currentBaseCoordinates.y;
        p.z = r->nextBaseCoordinates.z - r->currentBaseCoordinates.z;
        p.x *= r->percentTowardsNextBase;
        p.y *= r->percentTowardsNextBase;
        p.z *= r->percentTowardsNextBase;
        bx = r->currentBaseCoordinates.x + p.x;
        by = r->currentBaseCoordinates.y + p.y;
        bz = r->currentBaseCoordinates.z + p.z;
        RunnerGetPathPoint(&out, r->fractionalBasesRan, r->percentTowardsNextBase);
        if (r->overrunning1BIndicator != 0 && r->fractionalBasesRan < 2.0f) {
            if (r->runningDirectionCode == 1) {
                a = 1.0f - r->percentTowardsNextBase_stored;
                b = 1.0f - r->percentTowardsNextBase;
                d.x = r->nextBaseCoordinates.x - r->positionStored.x;
                d.y = r->nextBaseCoordinates.y - r->positionStored.y;
                d.z = r->nextBaseCoordinates.z - r->positionStored.z;
            } else {
                a = -r->percentTowardsNextBase_stored;
                b = -r->percentTowardsNextBase;
                d.x = r->currentBaseCoordinates.x - r->positionStored.x;
                d.y = r->currentBaseCoordinates.y - r->positionStored.y;
                d.z = r->currentBaseCoordinates.z - r->positionStored.z;
            }
            if (a == 0.0f) {
                out.x = bx;
                out.y = by;
                out.z = bz;
            } else {
                t = 1.0f - b / a;
                d.x *= t;
                d.y *= t;
                d.z *= t;
                out.x = r->positionStored.x + d.x;
                out.y = r->positionStored.y + d.y;
                out.z = r->positionStored.z + d.z;
            }
            r->position.x = out.x;
            r->position.y = out.y;
            r->position.z = out.z;
        } else if (r->offsetFromNormalRunningPathInd != 0 && r->roundingInitiaializedInd == 0) {
            if (r->runningDirectionCode != 2 && r->nextDirectionBeingProcessed == 0 && r->turningAroundInd != 1) {
                r->roundingStrengthPercent += lbl_3_data_4B24;
            }
            if (r->roundingStrengthPercent < 0.0f) {
                r->roundingStrengthPercent = 0.0f;
            }
            if (r->roundingStrengthPercent > 1.0f) {
                r->roundingStrengthPercent = 1.0f;
            }
            d.x = out.x - bx;
            d.y = out.y - by;
            d.z = out.z - bz;
            d.x *= r->roundingStrengthPercent;
            d.y *= r->roundingStrengthPercent;
            d.z *= r->roundingStrengthPercent;
            r->position.x = bx + d.x;
            r->position.y = by + d.y;
            r->position.z = bz + d.z;
            r->offsetPositionForRoundingInd = 1;
            r->_110 = 0;
        } else {
            r->roundingStrengthPercent = 0.0f;
            if (r->offsetPositionForRoundingInd == 0) {
                r->position.x = bx;
                r->position.y = by;
                r->position.z = bz;
            } else {
                if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
                    r->roundingInitiaializedInd = 1;
                }
                if (r->runningDirectionCode == 1) {
                    a = 1.0f - r->percentTowardsNextBase_stored;
                    b = 1.0f - r->percentTowardsNextBase;
                    if (b > a) {
                        a += 1.0f;
                    }
                    d.x = r->nextBaseCoordinates.x - r->positionStored.x;
                    d.y = r->nextBaseCoordinates.y - r->positionStored.y;
                    d.z = r->nextBaseCoordinates.z - r->positionStored.z;
                } else {
                    a = -r->percentTowardsNextBase_stored;
                    b = -r->percentTowardsNextBase;
                    d.x = r->currentBaseCoordinates.x - r->positionStored.x;
                    d.y = r->currentBaseCoordinates.y - r->positionStored.y;
                    d.z = r->currentBaseCoordinates.z - r->positionStored.z;
                }
                if (a == 0.0f) {
                    out.x = bx;
                    out.y = by;
                    out.z = bz;
                } else {
                    t = 1.0f - b / a;
                    d.x *= t;
                    d.y *= t;
                    d.z *= t;
                    out.x = r->positionStored.x + d.x;
                    out.y = r->positionStored.y + d.y;
                    out.z = r->positionStored.z + d.z;
                }
                r->position.x = out.x;
                r->position.y = out.y;
                r->position.z = out.z;
            }
        }
    }
    r->position.y = 0.0f;
}

// .text:0x0007FFD0 size:0x58 mapped:0x806BF064
void GetPointBetweenBases(VecXYZ* out, int from, int to, f32 t) {
    VecXZ d;
    d.x = (lbl_3_data_4A34[to].x - lbl_3_data_4A34[from].x);
    d.z = (lbl_3_data_4A34[to].z - lbl_3_data_4A34[from].z);
    d.x *= t;
    d.z *= t;
    out->x = d.x + lbl_3_data_4A34[from].x;
    out->z = d.z + lbl_3_data_4A34[from].z;
    out->y = 0.0f;
}

// .text:0x0007FED4 size:0xFC mapped:0x806BEF68
void RunnerGetPathPoint(VecXYZ* out, f32 pos, f32 t) {
    VecXZ p;
    int start;
    int count;

    if (pos < 1.0f) {
        start = 0;
        count = 4;
    } else if (pos < 2.0f) {
        start = 3;
        count = 4;
    } else if (pos < 3.0f) {
        start = 6;
        count = 4;
    } else if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        start = 9;
        count = 4;
    } else {
        start = 9;
        count = 3;
    }
    running_roundBasePosition(t, &p,
                              &lbl_3_data_4A54[g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT][start], count);
    out->x = p.x;
    out->z = p.z;
    out->y = 0.0f;
}

// .text:0x0007FEA8 size:0x2C mapped:0x806BEF3C
void RunnerSetDesiredDirection(int runner, int direction) {
    InMemRunnerType* r = &g_Runners[runner];

    if (r->rosterID >= 0 && direction != RUN_DIRECTION_COMMAND_STOP) {
        r->runningDirectionDesired = direction;
    }
}

// .text:0x0007FD90 size:0x118 mapped:0x806BEE24
void RunnerApplyRunCommand(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    int forced;

    if ((r->runningToDugoutInd == 0 || r->runningToDugoutStage == 0) && r->actionCode == 0) {
        if (r->framesSinceLastDirectionChange >= lbl_3_data_4C54[3] ||
            (r->runningDirectionCode != 1 && r->runningDirectionCode != 3)) {
            if (r->runningDirectionDesired != 0) {
                if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
                    if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
                        r->nextDirectionBeingProcessed = r->runningDirectionDesired;
                    }
                } else {
                    if ((runner != 0 || r->nextBase != 1) && r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
                        r->nextDirectionBeingProcessed = r->runningDirectionDesired;
                    }
                    if (r->nextDirectionBeingProcessed == 3 && r->tagUpInd != 3 && r->baseStandingOn >= 0) {
                        r->nextDirectionBeingProcessed = 0;
                    }
                }
            }
        }
        forced = RunnerForcedRunCommand(runner);
        if (forced != 0) {
            r->nextDirectionBeingProcessed = forced;
        }
    }
}

// .text:0x0007FA78 size:0x318 mapped:0x806BEB0C
int RunnerForcedRunCommand(int runner) {
    InMemRunnerType* r = &g_Runners[runner];

    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        if (g_Minigame.turnOverStatus != 0) {
            return 2;
        }
        if (g_Minigame._1B19 == 2 || g_Minigame._1B19 == 3) {
            return 2;
        }
        return 0;
    }
    if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_BASERUNNING) {
        if (g_Ball.framesSinceHit <= 0) {
            return 0;
        }
        if (g_FieldingLogic._107 == 1) {
            if (runner != 0 && r->runningDirectionCode == 2 && r->runningDirectionDesired == 0 &&
                g_Ball.framesSincePickOff == lbl_3_data_4C54[4]) {
                return 3;
            }
        } else if (g_FieldingLogic._107 == 2) {
            if (runner != 0 && r->runningDirectionCode == 2 && r->runningDirectionDesired == 0 &&
                g_Ball.framesSincePickOff == lbl_3_data_4C54[4]) {
                return 3;
            }
        }
        if (runner == 0) {
            if (r->fractionalBasesRan < 1.0f && r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE &&
                g_FieldingLogic._108 == 0 && g_FieldingLogic._107 == 0) {
                return 1;
            }
        } else if (r->leadOffStatus == 1) {
            return 1;
        }
        if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
            return 1;
        }
        if (g_Ball.framesSinceHit == 5) {
            return 1;
        }
    }
    if (r->restrictedMovementCodes & 4) {
        if (r->runningDirectionCode == 1) {
            return 2;
        }
        if (r->nextDirectionBeingProcessed == 1 && r->runningDirectionCode == 2) {
            return 2;
        }
    } else if (r->restrictedMovementCodes & 1) {
        if ((r->baseRoundingState != 1 || r->overRun1BStage == 0) && r->runningDirectionCode == 1) {
            return 2;
        }
        if (r->nextDirectionBeingProcessed == 1) {
            return 2;
        }
    } else if (r->restrictedMovementCodes & 2) {
        if (r->runningDirectionCode == 3) {
            return 2;
        }
        if (r->nextDirectionBeingProcessed == 3) {
            return 2;
        }
    } else if (r->restrictedMovementCodes_stored & 4) {
        if (!(r->restrictedMovementCodes & 1) && g_Ball.framesSinceHit > 0 &&
            (r->runningDirectionCode == 2 || r->nextDirectionBeingProcessed == 2) && r->tagUpInd == TAG_UP_TYPE_NONE) {
            return 1;
        }
    } else if ((r->restrictedMovementCodes_stored & 8) && !(r->restrictedMovementCodes & 2) &&
               (r->runningDirectionCode == 2 || r->nextDirectionBeingProcessed == 2)) {
        return 3;
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT && r->tagUpInd == TAG_UP_TYPE_TAGGED) {
        return 3;
    }
    return 0;
}

// .text:0x0007F9C4 size:0xB4 mapped:0x806BEA58
void RunnerUpdateRunningDecisions(int runner) {
    InMemRunnerType* r = &g_Runners[runner];

    if (r->runningToDugoutInd != 0) {
        r->baseRoundingState = 0;
        r->actionCode = 0;
        return;
    }
    RunnerCheckRoundBase(runner);
    RunnerCheckBodyCheck(runner);
    if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        if (runner == 0 && r->nextBase == 1) {
            BatterRunnerCheckOverrunFirst();
        } else if (r->baseRoundingState == 1) {
            r->baseRoundingState = 0;
        }
        RunnerCheckRunToDugout(runner);
    }
}

static inline InMemFielderType* fielderAt(u8 base) {
    return &g_Fielders[g_FieldingLogic._0D0[base]];
}

// .text:0x0007F494 size:0x530 mapped:0x806BE528
int RunnerCheckBodyCheck(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    int bodyCheck = 0;
    int frames;
    f32 t;

    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        return 0;
    }
    if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD &&
        r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_OUT_DURING_PLAY) {
        return 0;
    }
    if (r->baseStandingOn >= 0) {
        return 0;
    }
    if (!(r->runningDirectionCode == 1 && r->percentRanPerFrame_slideAdj > 0.0f) &&
        !(r->runningDirectionCode == 3 && r->percentRanPerFrame_slideAdj < 0.0f)) {
        return 0;
    }
    if (r->actionCode != 0) {
        return 1;
    }
    if (r->baseRoundingState == 2) {
        return 0;
    }
    if (r->nextBase == 1) {
        return 0;
    }
    if (r->runningDirectionCode == 3) {
        if (r->tagUpInd == TAG_UP_TYPE_TAGGED && r->currentBase != r->startingBase_baseAchieved) {
            return 0;
        }
        if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE &&
            g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR) {
            return 0;
        }
    }
    if (r->runningDirectionCode == 1) {
        t = r->percentTowardsNextBase_slideAdj / r->percentRanPerFrame_slideAdj;
    } else {
        t = r->percentFromCurrentBase_slideAdj / -r->percentRanPerFrame_slideAdj;
    }
    frames = (int)t + 1;
    if (g_Ball.ballState == 2) {
        if (g_FieldingLogic._0C4 == r->baseRunningTowards) {
            int margin = g_Ball.framesUntilThrowReachesDest + 6 - frames;
            if (margin >= lbl_3_data_4C54[1] && margin <= lbl_3_data_4C54[2]) {
                bodyCheck = 1;
            }
        }
    } else if (g_Ball.ballState == 1) {
        int margin = 6 - g_Ball.timeSinceBallPickedUp - frames;
        if (margin >= lbl_3_data_4C54[1] && margin <= lbl_3_data_4C54[2]) {
            bodyCheck = 1;
        }
    }
    if (frames < lbl_3_data_7760[r->charID][0] || frames > lbl_3_data_7760[r->charID][1]) {
        return 0;
    }
    r->actionCode = 1;
    r->actionFrames_countUp = 0;
    r->actionFrames_countDown = frames;
    r->actionStage = 1;
    if (r->runningDirectionCode == 1) {
        r->actionInForwardDirectionInd = 1;
        if (bodyCheck != 0 && r->forceOutCd == FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE &&
            r->mashPercent >= lbl_3_data_4C44[0] &&
            checkFieldingStat(g_GameLogic.teamBatting, r->rosterID, 12)) {
            u8 base = r->baseRunningTowards;
            if (g_FieldingLogic._101[base] != 0 &&
                ((g_Ball.fielderWBallIndex >= 0 && g_Ball.fielderWBallIndex == g_FieldingLogic._0D0[base] &&
                  g_Ball.timeSinceBallPickedUp <= 9) ||
                 (g_FieldingLogic._0C4 == base && g_Ball.framesUntilThrowReachesDest < 15))) {
                s16 fielder;
                u8 chance;

                fielder = g_FieldingLogic._0D0[base];
                chance = bodyCheckProbabiliities[r->weight][fielderAt(base)->_1C9];
                g_Fielders[fielder]._211 = 1;
                g_Fielders[fielder]._214 = r->baseRunningTowards;
                if (RandomInt_Game(100) < chance) {
                    r->actionCode = 2;
                    if (g_d_GameSettings.exhibitionMatchInd == 0 && lbl_3_common_bss_37400._40 == g_GameLogic.teamBatting) {
                        StarMissionEvent(12, r->rosterID);
                    }
                } else {
                    r->actionCode = 3;
                    if (g_GameLogic._13E[g_GameLogic.teamBatting] == 0) {
                        RumblePlayer(g_GameLogic.teamBatting, 2);
                    }
                }
                SpawnObjEffectTask((struct ObjEffectPlayer*)gModelSystem.actors[9 + runner],
                                   FIELDING_ABILITY_BODY_CHECK);
                PlayCharVoice(r->charID, 10);
                playSoundEffect(0x19C);
                CameraRequestPunchIn(4, 0, g_BaseCoords[r->baseRunningTowards].x, 0.0f, g_BaseCoords[r->baseRunningTowards].z);
            }
        }
    } else {
        r->actionInForwardDirectionInd = 0;
    }
    if (r->forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE && r->baseRunningTowards != r->startingBase_baseAchieved) {
        r->forceOutType_unsed = 1;
    }
    if (r->tagUpInd == TAG_UP_TYPE_TAGGED && r->baseRunningTowards == r->startingBase_baseAchieved) {
        r->forceOutType_unsed = 2;
    }
    if (g_Pitcher.strikeOutOrWalk == 2 &&
        (r->furthestBaseForcedToGoToOnWalk > r->currentBase ||
         (r->forcedToAdvanceInd != 0 && r->currentBase == r->startingBase_baseAchieved))) {
        r->forceOutType_unsed = 3;
    }
    return 1;
}

// .text:0x0007F2D8 size:0x1BC mapped:0x806BE36C
int BatterRunnerCheckOverrunFirst(void) {
    InMemRunnerType* r = &g_Runners[0];

    if (r->actionCode == 0 && r->overrun1st_doneChecking == 0) {
        if (r->overRun1BStage != 0) {
            return 1;
        }
        if (g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_CAUGHT) {
            if (r->fractionalBasesRan < 0.5f ||
                (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR &&
                 g_Runners[1].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD &&
                 (g_Runners[1].baseStandingOn == 1 ||
                  (g_Ball.landingSpotZoneAwayFromHome <= 2 && g_Runners[1].fractionalBasesRan < 1.5f))) ||
                (!(g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR && g_Ball.maxYOfHit > 15.0f) &&
                 (g_Ball.ballZoneAwayFromHome <= 1 || (g_Ball.ballZoneAwayFromHome <= 2 && g_Ball.ballVelocity < 0.2f) ||
                  (g_Ball.fielderWBallIndex >= 0 && g_Ball.ballDistanceFromBase[1] < 25.0f) ||
                  (g_Ball.fielderWBallIndex == 8 && r->fractionalBasesRan <= 0.75f) ||
                  (g_FieldingLogic._0C4 == 1 && g_Ball.ballState == 2 &&
                   r->framesToNextBase + 30 > g_Ball.framesUntilThrowReachesDest)))) {
                goto round;
            }
            r->overrun1st_doneChecking = 1;
        }
    }
    if (r->baseRoundingState == 1) {
        r->baseRoundingState = 0;
    }
    return 0;

round:
    r->baseRoundingState = 1;
    if (r->fractionalBasesRan > 0.8f) {
        r->overRun1BStage = 1;
    }
    return 1;
}

// .text:0x0007ECFC size:0x5DC mapped:0x806BDD90
int RunnerCheckRoundBase(int runner) {
    InMemRunnerType* r = &g_Runners[runner];
    f32 throwDist = 100.0f;
    int cutBack = 0;

    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        r->baseRoundingState = 2;
        r->offsetFromNormalRunningPathInd = 1;
        return 1;
    }
    if (r->baseRoundingState == 2) {
        r->baseRoundingState = 0;
    }
    r->offsetFromNormalRunningPathInd = 0;
    if (g_Ball.framesSinceHit <= 0 && g_Practice.practiceType_2 != 3) {
        return 0;
    }
    if (r->actionCode != 0) {
        return 0;
    }
    if (r->baseRoundingState == 1) {
        return 0;
    }
    if (r->runningDirectionCode == 3) {
        cutBack = 1;
    } else {
        if (g_FieldingLogic._0C4 >= 0) {
            throwDist = VEC_DISTANCE_XZ(&g_BaseCoords[r->baseRunningTowards], &g_Ball.throwTarget) +
                        VEC_DISTANCE_XZ(&g_Ball.AtBat_Contact_BallPos, &g_Ball.throwTarget);
        }
        if (r->distanceFromBall < 15.0f) {
            cutBack = 1;
        } else if (throwDist < 20.0f) {
            cutBack = 1;
        } else if (g_Pitcher.strikeOutOrWalk >= 2) {
            cutBack = 1;
        } else if (g_Ball.ballZoneAwayFromHome <= 1 &&
                   (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED ||
                    g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FIELDED) &&
                   r->percentTowardsNextBase < 0.7f) {
            cutBack = 1;
        } else if (g_FieldingLogic._107 == 2) {
            cutBack = 1;
        }
        if (g_Practice.practiceType_2 == 3) {
            cutBack = 0;
        }
        if (cutBack != 0 && g_Ball.ballState == 0 && g_Ball.ballZoneAwayFromHome >= 1 && g_Ball.ballVelocity > 0.35f &&
            r->percentTowardsNextBase >= 0.65f && r->percentTowardsNextBase <= 0.8f &&
            g_Ball.ballDistanceFromHome > 2.0f + g_Fielders[2]._070 &&
            g_Ball.ballDistanceFromHome > 2.0f + g_Fielders[4]._070) {
            if (g_Ball.ballDistanceFromHome > 2.0f + g_Fielders[3]._070 &&
                g_Ball.ballDistanceFromHome > 2.0f + g_Fielders[5]._070) {
                cutBack = 0;
            } else if (g_Fielders[3]._07C > g_Fielders[3]._070 - g_Ball.ballDistanceFromHome &&
                       g_Fielders[5]._07C > g_Fielders[5]._070 - g_Ball.ballDistanceFromHome) {
                cutBack = 0;
            }
        }
    }
    if (g_Ball.ballState == 1 && g_Ball.ballDistanceFromBase[r->baseRunningTowards] < 25.0f &&
        r->percentTowardsNextBase > 0.5f) {
        cutBack = 1;
    }
    if ((r->runningDirectionCode == 1 || r->runningDirectionCode == 2) && 0.0f == r->roundingStrengthPercent &&
        (r->percentTowardsNextBase < 0.5f || r->fractionalBasesRan >= 3.0f)) {
        cutBack = 1;
    }
    if (r->overrunBaseStage != 3 && cutBack != 0) {
        r->offsetFromNormalRunningPathInd = 0;
        return 0;
    }
    r->baseRoundingState = 2;
    r->offsetFromNormalRunningPathInd = 1;
    if (r->baseStandingOn >= 0) {
        r->roundingStrengthPercent = 1.0f;
    }
    return 1;
}

// .text:0x0007EBD4 size:0x128 mapped:0x806BDC68
void RunnerCheckRunToDugout(int runner) {
    InMemRunnerType* r = &g_Runners[runner];

    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
        return;
    }
    if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_OUT_DURING_PLAY) {
        if (r->runningToDugoutInd != 0) {
            return;
        }
        if (r->actionCode != 0) {
            if (r->actionStage == 3) {
                r->actionCode = 0;
                r->actionStage = 0;
            } else {
                return;
            }
        }
        if (r->forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
            if (r->overRun1BStage != 0) {
                if (r->overRun1BStage == 3) {
                    r->baseRoundingState = 0;
                    r->overRun1BStage = 0;
                } else {
                    return;
                }
            } else if (r->percentTowardsNextBase < 0.8f || r->runningDirectionCode == 2) {
            } else {
                return;
            }
        }
        r->runningToDugoutInd = 1;
        r->runningToDugoutStage = 0;
        r->overRun1BStage = 0;
    } else if (g_Strikes.outs >= 3) {
        if (r->actionCode != 0) {
            if (r->actionStage == 3) {
                r->actionCode = 0;
                r->actionStage = 0;
            } else {
                return;
            }
        }
        r->runningToDugoutInd = 1;
        r->runningToDugoutStage = 0;
    }
}

// .text:0x0007EA68 size:0x16C mapped:0x806BDAFC
void RunnersReadStealInput(void) {
    InputStruct* input = &g_Controls[g_GameLogic.teams[g_GameLogic.teamBatting]];

    if (g_Pitcher.pitcherActionState != 1 && g_Pitcher.pitcherActionState != 2 && g_Pitcher.pitcherActionState != 3) {
        return;
    }
    if (ACTIVE_TUTORIAL()) {
        input = &g_Practice.inputs[g_GameLogic.teamBatting];
    }
    if (!(input->newButtonInput & 0x800)) {
        return;
    }
    if (input->controlStickAngle < 0) {
        int i;
        for (i = 1; i < 4; i++) {
            if (g_Runners[i].runnerOnFieldOrOutOrScored != RUNNER_STATUS_NONE && g_Runners[i].stealingStatus == 0) {
                g_Runners[i].stealingStatus = 1;
            }
        }
    } else {
        if (input->controlStickAngle >= 0x1C0 && input->controlStickAngle <= 0x640) {
            g_Runners[1].stealingStatus = 1;
        }
        if (input->controlStickAngle >= 0x5C0 && input->controlStickAngle <= 0xA40) {
            g_Runners[2].stealingStatus = 1;
        }
        if (input->controlStickAngle >= 0x9C0 && input->controlStickAngle <= 0xE40) {
            g_Runners[3].stealingStatus = 1;
        }
    }
}

// .text:0x0007E2BC size:0x7AC mapped:0x806BD350
void RunnersReadBaserunningInput(void) {
    InputStruct* input = &g_Controls[g_GameLogic.teams[g_GameLogic.teamBatting]];
    int i;
    s32 count;
    int base; // With the stick centered, this flags a request to reverse all runners.
    u16 buttons;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.loadingGuidedPractice != 0) {
        return;
    }
    if (ACTIVE_TUTORIAL()) {
        input = &g_Practice.inputs[g_GameLogic.teamBatting];
    }
    buttons = input->buttonInput;
    if (g_Ball.framesSinceHit < 30) {
        buttons = input->newButtonInput;
    }
    if (input->controlStickAngle < 0) {
        base = 0;
        for (i = 0; i < 4; i++) {
            InMemRunnerType* r = &g_Runners[i];
            if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
                if (r->runningDirectionCode == 3) {
                    if (r->nextDirectionBeingProcessed != 2 && r->nextDirectionBeingProcessed != 1 &&
                        (input->newButtonInput & 0x800)) {
                        base = 1;
                        break;
                    }
                } else if (r->runningDirectionCode == 1 && r->currentBase != 0 && r->nextDirectionBeingProcessed != 2 &&
                           r->nextDirectionBeingProcessed != 3 && (input->newButtonInput & 0x400)) {
                    base = 1;
                    break;
                }
            }
        }
        if (base != 0) {
            for (i = 0; i < 4; i++) {
                if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD) {
                    RunnerSetDesiredDirection(i, 2);
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                InMemRunnerType* r = &g_Runners[i];
                if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD) {
                    continue;
                }
                if (r->runningDirectionCode == 3) {
                    if (r->nextDirectionBeingProcessed == 2 || r->nextDirectionBeingProcessed == 1) {
                        if (buttons & 0x400) {
                            RunnerSetDesiredDirection(i, 3);
                        } else if (input->newButtonInput & 0x800) {
                            RunnerSetDesiredDirection(i, 1);
                        }
                    }
                } else if (r->runningDirectionCode == 1) {
                    if (r->nextDirectionBeingProcessed == 2 || r->nextDirectionBeingProcessed == 3) {
                        if (input->newButtonInput & 0x400) {
                            RunnerSetDesiredDirection(i, 3);
                        } else if (buttons & 0x800) {
                            RunnerSetDesiredDirection(i, 1);
                        }
                    }
                } else if (r->runningDirectionCode == 5 && (buttons & 0x800)) {
                    RunnerSetDesiredDirection(i, 1);
                } else if (input->newButtonInput & 0x800) {
                    RunnerSetDesiredDirection(i, 1);
                } else if (input->newButtonInput & 0x400) {
                    RunnerSetDesiredDirection(i, 3);
                }
            }
        }
        if (input->newButtonInput & 0xF00) {
            g_Runners[0].newButtonThisFrame_forMashPurposes = 1;
            g_Runners[1].newButtonThisFrame_forMashPurposes = 1;
            g_Runners[2].newButtonThisFrame_forMashPurposes = 1;
            g_Runners[3].newButtonThisFrame_forMashPurposes = 1;
        }
        if (ACTIVE_TUTORIAL() && g_Practice.practice_runner_countInputForMashing != 0) {
            g_Runners[0].newButtonThisFrame_forMashPurposes = 1;
            g_Runners[1].newButtonThisFrame_forMashPurposes = 1;
            g_Runners[2].newButtonThisFrame_forMashPurposes = 1;
            g_Runners[3].newButtonThisFrame_forMashPurposes = 1;
        }
    } else if (buttons & 0x800) {
        base = -1;
        if (input->controlStickAngle >= 0xA00 && input->controlStickAngle < 0xE00) {
            base = 0;
        } else if (input->controlStickAngle >= 0x600) {
            base = 3;
        } else if (input->controlStickAngle >= 0x200) {
            base = 2;
        }
        if (base < 0) {
            return;
        }
        for (i = 3, count = 0; i >= 0; i--) {
            InMemRunnerType* r = &g_Runners[i];
            if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD || r->nextBase != base) {
                continue;
            }
            if (count != 0) {
                if (r->_151 <= 0) {
                    r->_151 = 1;
                } else {
                    r->_151++;
                }
                r->someCountdown_unused = lbl_3_data_4C54[5];
                if (r->_151 <= lbl_3_data_4C54[6]) {
                    return;
                }
            }
            if (r->runningDirectionCode == 1) {
                if (r->nextDirectionBeingProcessed == 2 || r->nextDirectionBeingProcessed == 3) {
                    RunnerSetDesiredDirection(i, 1);
                    return;
                }
                if (count != 0) {
                    return;
                }
                count++;
            } else if (r->runningDirectionCode == 3) {
                if (r->nextDirectionBeingProcessed == 2 || r->nextDirectionBeingProcessed == 1) {
                    RunnerSetDesiredDirection(i, 1);
                    return;
                }
                if (input->newButtonInput & 0x800) {
                    RunnerSetDesiredDirection(i, 2);
                }
                return;
            } else if (r->runningDirectionCode == 5 && (buttons & 0x800)) {
                RunnerSetDesiredDirection(i, 1);
                return;
            } else {
                if (input->newButtonInput & 0x800) {
                    RunnerSetDesiredDirection(i, 1);
                }
                return;
            }
        }
    } else if (buttons & 0x400) {
        base = -1;
        if (input->controlStickAngle < 0xA00 || input->controlStickAngle >= 0xE00) {
            if (input->controlStickAngle >= 0x600) {
                base = 3;
            } else if (input->controlStickAngle >= 0x200) {
                base = 2;
            } else {
                base = 1;
            }
        }
        if (base < 0) {
            return;
        }
        for (i = 0, count = 0; i < 4; i++) {
            InMemRunnerType* r = &g_Runners[i];
            if (r->runnerOnFieldOrOutOrScored != RUNNER_STATUS_ON_FIELD || r->currentBase != base) {
                continue;
            }
            if (r->runningDirectionCode == 1) {
                if (r->nextDirectionBeingProcessed == 2 || r->nextDirectionBeingProcessed == 3) {
                    RunnerSetDesiredDirection(i, 3);
                    return;
                }
                if (input->newButtonInput & 0x400) {
                    RunnerSetDesiredDirection(i, 2);
                }
                return;
            } else if (r->runningDirectionCode == 3) {
                if (r->nextDirectionBeingProcessed == 2 || r->nextDirectionBeingProcessed == 1) {
                    RunnerSetDesiredDirection(i, 3);
                    return;
                }
            } else if (input->newButtonInput & 0x400) {
                RunnerSetDesiredDirection(i, 3);
                return;
            }
            // The retreat path checks this limit without incrementing count.
            if (count >= 2) {
                return;
            }
        }
    }
}

// .text:0x0007DD6C size:0x550 mapped:0x806BCE00
void RunnersUpdateMinigame(void) {
    int i;

    FielderCatchUpdate();
    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        u8 state;

        if (r->runnerOnFieldOrOutOrScored == RUNNER_STATUS_NONE) {
            continue;
        }
        g_Minigame.runnerNum = i;
        if (r->runningDirectionCode == 0) {
            r->runningDirectionCode = 2;
        }
        r->turningAroundInd = 0;
        state = g_Minigame._1B15[g_Minigame._18FC[i]];
        if (state == 4) {
        } else if (state == 1 || state == 2) {
            MinigameRunnerUpdateKnockback(i);
        } else if (state == 3) {
            MinigameRunnerReturnToPath(i);
        } else {
            if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && g_Minigame.turnOverStatus == 0) {
                RunnerMinigameReadInput(i);
            }
            RunnerUpdateStep(i);
        }
    }
    RunnersUpdateAfterMovement();
}

// .text:0x0007DD24 size:0x48 mapped:0x806BCDB8
void RunnerMinigameReadInputIfLive(int player) {
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && g_Minigame.turnOverStatus == 0) {
        RunnerMinigameReadInput(player);
    }
}

// .text:0x0007DB30 size:0x1F4 mapped:0x806BCBC4
void RunnerMinigameReadInput(int player) {
    InputStruct* input = &g_Controls[g_Minigame._18FC[player]];
    InMemRunnerType* r = &g_Runners[player];

    if (MinigameRunnerUsesAiPad(g_Minigame._18FC[player])) {
        input = &g_Minigame._1D7C[g_Minigame._18FC[player]];
    }
    if (r->runningDirectionCode == 3) {
        if (r->nextDirectionBeingProcessed == 2 || r->nextDirectionBeingProcessed == 1) {
            if (input->newButtonInput & 0x400) {
                RunnerSetDesiredDirection(player, 3);
            } else if (input->newButtonInput & 0x800) {
                RunnerSetDesiredDirection(player, 1);
            }
        } else if (input->newButtonInput & 0x800) {
            RunnerSetDesiredDirection(player, 2);
        }
    } else if (r->runningDirectionCode == 1) {
        if (r->nextDirectionBeingProcessed == 2 || r->nextDirectionBeingProcessed == 3) {
            if (input->newButtonInput & 0x400) {
                RunnerSetDesiredDirection(player, 3);
            } else if (input->newButtonInput & 0x800) {
                RunnerSetDesiredDirection(player, 1);
            }
        } else if (input->newButtonInput & 0x400) {
            RunnerSetDesiredDirection(player, 2);
        }
    } else {
        if (input->buttonInput & 0x800) {
            RunnerSetDesiredDirection(player, 1);
        } else if (input->buttonInput & 0x400) {
            RunnerSetDesiredDirection(player, 3);
        }
    }
    if (input->newButtonInput & 0xF00) {
        r->newButtonThisFrame_forMashPurposes = 1;
    }
}

// .text:0x0007D9DC size:0x154 mapped:0x806BCA70
void MinigameRunnerStartKnockback(int player) {
    InMemRunnerType* r = &g_Runners[player];
    f32 len = dolsqrtf2(SQ(g_Minigame._1AEC) + SQ(g_Minigame._1AF4));

    r->velocity.x = lbl_3_data_218BC[7] * (g_Minigame._1AEC / len);
    r->velocity.z = lbl_3_data_218BC[7] * (g_Minigame._1AF4 / len);
    r->runningToDugoutFrameCounter = 0;
}

// .text:0x0007D920 size:0xBC mapped:0x806BC9B4
void MinigameRunnerUpdateKnockback(int player) {
    InMemRunnerType* r = &g_Runners[player];

    if (g_Minigame._1B15[g_Minigame._18FC[player]] == 2) {
        if (g_Minigame._1B19 == 0) {
            g_Minigame._1B15[g_Minigame._18FC[player]] = 3;
            r->runningToDugoutFrameCounter = 0;
        }
        return;
    }
    if (r->runningToDugoutFrameCounter < lbl_3_data_21904[1]) {
        r->position.x += r->velocity.x;
        r->position.z += r->velocity.z;
    } else {
        g_Minigame._1B15[g_Minigame._18FC[player]] = 2;
    }
    if (r->runningToDugoutFrameCounter < 0x7FFE) {
        r->runningToDugoutFrameCounter++;
    } else {
        r->runningToDugoutFrameCounter = 0x7FFF;
    }
}

// .text:0x0007D79C size:0x184 mapped:0x806BC830
void MinigameRunnerReturnToPath(int player) {
    InMemRunnerType* r = &g_Runners[player];

    if (r->runningToDugoutFrameCounter <= 0) {
        RunnerGetPathPoint(&r->position, r->fractionalBasesRan, r->percentTowardsNextBase);
        r->velocity.x = 0.0f;
        r->velocity.z = 0.0f;
    }
    if (r->runningToDugoutFrameCounter < 0x7FFE) {
        r->runningToDugoutFrameCounter++;
    } else {
        r->runningToDugoutFrameCounter = 0x7FFF;
    }
    if (r->runningToDugoutFrameCounter >= lbl_3_data_21904[2]) {
        g_Minigame._1B15[g_Minigame._18FC[player]] = 0;
    }
}
