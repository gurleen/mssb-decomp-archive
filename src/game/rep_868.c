#include "game/rep_868.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/rep_1838.h"
#include "game/rep_8C8.h"
#include "game/rep_1188.h"
#include "game/rep_940.h"

typedef struct {
    /* 0x000 */ u8 _000[0x1C4];
    /* 0x1C4 */ u8 _1C4;
    /* 0x1C5 */ u8 _1C5[0x268 - 0x1C5];
} Unk868Fielder; // size: 0x268

extern struct {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s16 _04[2][19];
    /* 0x50 */ u8 _50[0xAC - 0x50];
    /* 0xAC */ u8 _AC;
    /* 0xAD */ u8 _AD;
} g_Scores;

extern struct {
    /* 0x00 */ s16 _00;
    /* 0x02 */ s16 _02;
} g_RunningLogic;

extern Unk868Fielder g_Fielders[9];

typedef struct {
    /* 0x0 */ s16 roster;
    /* 0x2 */ s16 newRoster;
    /* 0x4 */ s16 position;
    /* 0x6 */ s16 newPosition;
} PositionChange;

extern struct {
    /* 0x000 */ u8 _000[0x14];
    /* 0x014 */ PositionChange changes[2][10];
    /* 0x0B4 */ u8 _0B4[0x168 - 0xB4];
    /* 0x168 */ s16 _168[2][10][2];
    /* 0x1B8 */ u8 _1B8[0x202 - 0x1B8];
    /* 0x202 */ u8 _202[2];
    /* 0x204 */ u8 _204[0x20A - 0x204];
    /* 0x20A */ u8 _20A[2][9];
    /* 0x21C */ u8 _21C[2];
} lbl_3_common_bss_34C90;

extern s8 lbl_80354720[2][9][4];

// .data outside this unit's split
extern u8 lbl_3_data_1C30[8];
extern s16 lbl_3_data_5EDC[22];

// .text:0x0001E328 size:0xC4 mapped:0x8065D3BC
void fn_3_1E328(void) {
    g_AiLogic._46 = g_GameLogic.AIDifficulty0Special3Weak[0] * 255 / 4;
    g_AiLogic._47 = g_GameLogic.AIDifficulty0Special3Weak[1] * 255 / 4;
    fn_3_20AE0();
    lbl_3_common_bss_34C90._202[0] = 0;
    lbl_3_common_bss_34C90._202[1] = 0;
    lbl_3_common_bss_34C90._21C[0] = 0;
    lbl_3_common_bss_34C90._21C[1] = 0;
    if (g_GameLogic._13E[g_GameLogic.homeTeamInd]) {
        g_GameLogic.runnerAIInd[0] = 1;
    }
    if (g_GameLogic._13E[g_GameLogic.homeTeamInd ^ 1]) {
        g_GameLogic.runnerAIInd[1] = 1;
    }
    g_AiLogic.aIPitchDesiredEndingLocIndex = 0xFF;
}

// .text:0x0001E178 size:0x1B0 mapped:0x8065D20C
void fn_3_1E178(void) {
    s32 i;
    int t;
    s32 j;

    fn_3_20AB0();
    for (i = 0; i < 10; i++) {
        lbl_3_common_bss_34C90._168[g_GameLogic.homeTeamBattingInd_fieldingTeam][i][0] =
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][i][0];
        lbl_3_common_bss_34C90._168[g_GameLogic.homeTeamBattingInd_fieldingTeam][i][1] =
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][i][1];
    }
    for (t = 0; t < 2; t++) {
        for (j = 0; j < 9; j++) {
            lbl_3_common_bss_34C90._20A[t][j] = lbl_80354720[t][j][3];
        }
    }
}

// .text:0x0001E154 size:0x24 mapped:0x8065D1E8
void fn_3_1E154(void) {
    fn_3_219A0();
    fn_3_20A60();
}

// .text:0x0001DEB8 size:0x29C mapped:0x8065CF4C
void fn_3_1DEB8(void) {
    s32 i;

    g_AiLogic.aIDifficultyMultiplierArray[0] = g_AiLogic._46 / 255.0f;
    g_AiLogic.aIDifficultyMultiplierArray[1] = g_AiLogic._47 / 255.0f;
    fn_3_1DD68();
    fn_3_21768();
    fn_3_20224();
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
void fn_3_1DD68(void) {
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
void fn_3_1DD48(void) {
    fn_3_1FF48();
}

// .text:0x0001DC30 size:0x118 mapped:0x8065CCC4
void fn_3_1DC30(void) {
    BOOL change;

    if (g_GameLogic._13E[g_GameLogic.teamFielding]) {
        change = FALSE;
        change |= fn_3_1DB5C();
        if (change) {
            lbl_3_common_bss_34C90._202[g_GameLogic.teamFielding] = 1;
        }
    }
}

// .text:0x0001DB5C size:0xD4 mapped:0x8065CBF0
BOOL fn_3_1DB5C(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        lbl_3_common_bss_34C90.changes[g_GameLogic.teamFielding][i].newRoster =
            lbl_3_common_bss_34C90.changes[g_GameLogic.teamFielding][i].roster =
                g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][0];
        lbl_3_common_bss_34C90.changes[g_GameLogic.teamFielding][i].newPosition =
            lbl_3_common_bss_34C90.changes[g_GameLogic.teamFielding][i].position =
                g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][i][1];
    }
    return fn_3_1D86C();
}

// .text:0x0001D86C size:0x2F0 mapped:0x8065C900
BOOL fn_3_1D86C(void) {
    struct {
        s32 id;
        BOOL differentClass;
    } candidates[10];
    s32 team = g_GameLogic.teamFielding;
    s32 count;
    s32 pitcher = lbl_3_common_bss_34C90.changes[team][0].roster;
    s32 id;
    s32 position;
    s32 i;
    s32 preferred;
    s32 pick;
    s32 playerClass;

    if (fn_3_6D564(team, pitcher, 0) >= lbl_3_data_5EDC[3]) {
        return FALSE;
    }
    i = 0;
    count = 0;
    for (; i < 9; i++) {
        if (fn_3_6D564(g_GameLogic.teamFielding, i, 0) >= lbl_3_data_5EDC[3]) {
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
        pick = random_fn_3_9EE24(preferred);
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
    pick = random_fn_3_9EE24(count);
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
        if (id == lbl_3_common_bss_34C90.changes[team][i].roster) {
            position = lbl_3_common_bss_34C90.changes[team][i].position;
            lbl_3_common_bss_34C90.changes[team][i].newPosition = 0;
            lbl_3_common_bss_34C90.changes[team][0].newRoster = id;
        }
    }
    for (i = 1; i < 10; i++) {
        if (pitcher == lbl_3_common_bss_34C90.changes[team][i].roster) {
            lbl_3_common_bss_34C90.changes[team][i].newPosition = position;
        }
    }
    return TRUE;
}
