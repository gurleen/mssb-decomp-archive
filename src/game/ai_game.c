#include "game/ai_game.h"
#include "game/ai_parameters.h"
#include "game/pause_state.h"
#include "game/gameplay_tables.h"
#include "static/lineup.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/game_math.h"
#include "game/batter_ai.h"
#include "game/player_constants.h"
#include "game/pitcher_ai.h"
#include "game/play_state.h"

// .text:0x0001E328 size:0xC4 mapped:0x8065D3BC
void AiInitForMatch(void) {
    g_AiLogic._46 = g_GameLogic.AIDifficulty0Special3Weak[0] * 255 / 4;
    g_AiLogic._47 = g_GameLogic.AIDifficulty0Special3Weak[1] * 255 / 4;
    BatterAIResetBoxTargets();
    g_GamePauseState._202[0] = 0;
    g_GamePauseState._202[1] = 0;
    g_GamePauseState._21C[0] = 0;
    g_GamePauseState._21C[1] = 0;
    if (g_GameLogic._13E[g_GameLogic.homeTeamInd]) {
        g_GameLogic.runnerAIInd[0] = 1;
    }
    if (g_GameLogic._13E[g_GameLogic.homeTeamInd ^ 1]) {
        g_GameLogic.runnerAIInd[1] = 1;
    }
    g_AiLogic.aIPitchDesiredEndingLocIndex = 0xFF;
}

// .text:0x0001E178 size:0x1B0 mapped:0x8065D20C
void AiSnapshotHalfInningLineup(void) {
    s32 i;
    int t;
    s32 j;

    AiResetLastPitchMemory();
    for (i = 0; i < 10; i++) {
        g_GamePauseState._168[g_GameLogic.homeTeamBattingInd_fieldingTeam][i][0] =
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][i][0];
        g_GamePauseState._168[g_GameLogic.homeTeamBattingInd_fieldingTeam][i][1] =
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][i][1];
    }
    for (t = 0; t < 2; t++) {
        for (j = 0; j < 9; j++) {
            g_GamePauseState._20A[t][j] = lbl_80354720[t][j].present;
        }
    }
}

// .text:0x0001E154 size:0x24 mapped:0x8065D1E8
void AiResetPitcherAndBatter(void) {
    PitcherAIReset();
    BatterAIReset();
}

// .text:0x0001DEB8 size:0x29C mapped:0x8065CF4C
void AiResetForNewPlay(void) {
    s32 i;

    g_AiLogic.aIDifficultyMultiplierArray[0] = g_AiLogic._46 / 255.0f;
    g_AiLogic.aIDifficultyMultiplierArray[1] = g_AiLogic._47 / 255.0f;
    AiSetScoreSituation();
    PitcherAIPlanPitchCurve();
    BatterAIChooseSwingType();
    if (g_d_GameSettings.minigamesEnabled) {
        for (i = 0; i < 4; i++) {
            g_FieldingLogic._074[i]._4 = 0;
            g_FieldingLogic._074[i]._3 = 0;
            if (RandomInt_Game(100) < lbl_3_data_1C30[g_Fielders[g_Minigame.minigameFielderIndex[i]]._1C4]) {
                g_FieldingLogic._074[i]._4 = 1;
            }
        }
    } else {
        g_FieldingLogic._074[0]._4 = 0;
        g_FieldingLogic._074[0]._3 = 0;
        if (RandomInt_Game(100) < lbl_3_data_1C30[g_Fielders[0]._1C4]) {
            g_FieldingLogic._074[0]._4 = 1;
        }
    }
}

// .text:0x0001DD68 size:0x150 mapped:0x8065CDFC
void AiSetScoreSituation(void) {
    s32 count = 0;

    g_AiLogic._48 = 1;
    if (g_RunningLogic._02 & 0x1000) {
        count = 1;
    }
    if (g_RunningLogic._02 & 0x100) {
        count++;
    }
    if (g_Scores._AC >= 4 && g_Scores._AD != 0 && count != 0 &&
        g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] + count >
            g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0]) {
        g_AiLogic._48 = 4;
        return;
    }
    if (g_Scores._AC >= 3 && count != 0) {
        if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] <
                g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0] &&
            g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] + count >=
                g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0]) {
            g_AiLogic._48 = 3;
            return;
        }
        if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] ==
            g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0]) {
            g_AiLogic._48 = 2;
            return;
        }
    }
    if (g_Scores._04[g_GameLogic.homeTeamBattingInd_fieldingTeam][0] + 5 <
        g_Scores._04[g_GameLogic.awayTeamBattingInd_battingTeam][0]) {
        g_AiLogic._48 = 0;
    }
}

// .text:0x0001DD48 size:0x20 mapped:0x8065CDDC
void AiRecordPitch(void) {
    AiRecordPitchInfo();
}

// .text:0x0001DC30 size:0x118 mapped:0x8065CCC4
void AiCheckPitchingChange(void) {
    BOOL change;

    if (g_GameLogic._13E[g_GameLogic.teamFielding]) {
        change = FALSE;
        change |= AiTryPitchingChange();
        if (change) {
            g_GamePauseState._202[g_GameLogic.teamFielding] = 1;
        }
    }
}

// .text:0x0001DB5C size:0xD4 mapped:0x8065CBF0
BOOL AiTryPitchingChange(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        g_GamePauseState.changes[g_GameLogic.teamFielding][i].newRoster =
            g_GamePauseState.changes[g_GameLogic.teamFielding][i].roster =
                g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0];
        g_GamePauseState.changes[g_GameLogic.teamFielding][i].newPosition =
            g_GamePauseState.changes[g_GameLogic.teamFielding][i].position =
                g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1];
    }
    return AiPickReliefPitcher();
}

// .text:0x0001D86C size:0x2F0 mapped:0x8065C900
BOOL AiPickReliefPitcher(void) {
    struct {
        s32 id;
        BOOL differentClass;
    } candidates[10];
    s32 team = g_GameLogic.teamFielding;
    s32 count;
    s32 pitcher = g_GamePauseState.changes[team][0].roster;
    s32 id;
    s32 position;
    s32 i;
    s32 preferred;
    s32 pick;
    s32 playerClass;

    if (AdjustPitcherStamina(team, pitcher, 0) >= lbl_3_data_5EDC[3]) {
        return FALSE;
    }
    i = 0;
    count = 0;
    for (; i < 9; i++) {
        if (AdjustPitcherStamina(g_GameLogic.teamFielding, i, 0) >= lbl_3_data_5EDC[3]) {
            candidates[count].id = i;
            count++;
        }
    }
    if (count == 0) {
        return FALSE;
    }
    i = 0;
    playerClass = inMemRoster[team][pitcher].stats.CharacterClass;
    preferred = 0;
    for (; i < count; i++) {
        candidates[i].differentClass = FALSE;
        if (playerClass != inMemRoster[team][candidates[i].id].stats.CharacterClass) {
            candidates[i].differentClass = TRUE;
            preferred++;
        }
    }
    if (preferred != 0) {
        pick = RandomInt_FrameSeeded(preferred);
        for (i = 0; i < count; i++) {
            if (candidates[i].differentClass) {
                if (pick == 0) {
                    id = candidates[i].id;
                    goto found;
                }
                pick--;
            }
        }
    }
    pick = RandomInt_FrameSeeded(count);
    for (i = 0; i < count; i++) {
        if (pick == 0) {
            id = candidates[i].id;
            goto found;
        }
        pick--;
    }
    return FALSE;
found:
    // Slots 1 through 9 cover the entire lineup, including the replacement pitcher.
    for (i = 1; i < 10; i++) {
        if (id == g_GamePauseState.changes[team][i].roster) {
            position = g_GamePauseState.changes[team][i].position;
            g_GamePauseState.changes[team][i].newPosition = 0;
            g_GamePauseState.changes[team][0].newRoster = id;
        }
    }
    for (i = 1; i < 10; i++) {
        if (pitcher == g_GamePauseState.changes[team][i].roster) {
            g_GamePauseState.changes[team][i].newPosition = position;
        }
    }
    return TRUE;
}
