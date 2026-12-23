#include "menus/rep_0318.h"
#include "menus/map_data.h"
#include "menus/lineup_backup.h"
#include "menus/lineup_state.h"
#include "static/menu_flags.h"
#include "static/menu_transition.h"
#include "static/pause_menu.h"
#include "static/team_setup.h"
#include "static/roster_copy.h"
#include "static/menu_screen.h"
#include "static/game_options.h"
#include "static/mission_state.h"
#include "menus/selection.h"
#include "static/save_flags.h"
#include "static/lineup.h"
#include "static/scene.h"
#include "static/static_800ACF14.h"
#include "menus/scene.h"
#include "menus/rep_0200.h"
#include "menus/cursors.h"
#include "menus/rep_0278.h"
#include "menus/rep_0568.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "static/character.h"
#include "musyx/musyx.h"
#include "string.h"
#include "menus/rep_0C50.h"
#include "static/static_80062578.h"
#include "static/sound_bank.h"
#include "static/selection_state.h"
#include "static/voice_state.h"

extern void CharSelectSetCellOwner(s32 port, s32 charID, s32 arg2);
extern u8 MarkCharVariantGroup(u8 team, u8 charID, s32 arg2);
extern s16 GetCharVariant(s16 id, s32 arg1);
extern void RateTeamChemistry(u8 team);
extern void CharSelectSetCursors(s32 arg0, s32 c0, s32 c1, s32 c2, s32 c3, s32 arg5);
extern void* fn_800B0A5C_insertQueue(void (*callback)(void), s32 arg1);
extern void MessageWindowCreate(void);
extern s32 MessageWindowPollYesNo(u16 buttons);
extern void MessageWindowRequestClose(void);
extern void changeScene(u8, s16);
extern void TeamComputeNameIndex(s32 team);
extern void unsure_FillRosterPositions(u8 team);
extern void characterSelectScreen(s32 team);
extern void TeamFillCpuRoster(s32 team);
extern void PickRandomCaptains(void);
extern void PickRandomStadium(void);
extern void GamePickHomeAway(void);
extern void TeamLocateCaptains(void);
extern s32 CharSelectGridClose(s32 arg0);
extern void PopSoundGroupsToBase(void);
extern void SpaniUnregister(s32 id);
extern void fn_80021AC0(s32 team, s32 slot);
extern void fn_80066EAC(s32 team);
extern s32 CharSelectMoveCursor(s32 team, u16 held, u16 trg, u16 rep, s32 arg4);
extern void changeSceneQuick(int, s8);
extern void sndFXRelated(s32 arg0);
extern s32 randRange_FUN_80042bf0(s32 min, s32 max);
extern s32 TextLoadMenuTableStep(void);
extern void GameSetPlayerPorts(void);
extern void CharSelectGridOpen(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5);

extern u8 lbl_80109038[9];
extern u8 lbl_80108DB8[0x24];
extern u8 lbl_80108EC4[12];
extern u8 lbl_800EFBA4[0x10];
extern s16 lbl_80108EDC[28][5];
extern u8 lbl_800FDE84[];
extern u8 lbl_803CB8D0[8];
extern struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
}* lbl_803CC1B8;
typedef struct AramEntry0318 {
    /* 0x0 */ u32 _0[4];
} AramEntry0318; // size: 0x10

extern int SpaniLoad(AramEntry0318* entry, int count);

static char lbl_2_data_720[2][0x20] = { "BAT FIRST", "BAT LAST" };
static char lbl_2_data_760[2][0x20] = { "FL", "PC" };
static char lbl_2_data_7A0[4][4] = { "RR", "RL", "LR", "LL" };
static char lbl_2_data_7B0[2][0x20] = { "OFF", "ON" };
static char lbl_2_data_7F0[5][0x20] = {
    "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET",
};
static char lbl_2_data_890[8][0x20] = {
    "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>",
};
static u32 lbl_2_data_990[8] = { 0xFF0F, 0x880F, 0x0FFF, 0x088F, 0xF0FF, 0x808F, 0xF00F, 0x800F };
static s16 lbl_2_data_9B0[12] = { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 };
static u8 lbl_2_data_9C8[2][13] = {
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7 },
};
static char lbl_2_data_9E4[8][0x20] = {
    "BATTING", "DEFENCE", "RUN", "FALL", "BATTING_2", "DEFENCE_2", "RUN_2", "FALL_2",
};
static char lbl_2_data_AE4[5][0x20] = {
    "ONE   INNING", "THREE INNING", "FIVE  INNING", "SEVEN INNING", "NINE  INNING",
};
static char lbl_2_data_B84[2][0x20] = { "OFF", "ON" };
static char lbl_2_data_BC4[2][0x20] = { "MANUAL", "AUTO" };
static char lbl_2_data_C04[2][0x20] = { "NO", "YES" };
static char lbl_2_data_C44[2][0x20] = { "NORMAL", "EASY" };
static char lbl_2_data_C84[2][8] = { "FIRST", "LAST" };
static char lbl_2_data_C94[4][0x20] = {
    "EASY      MODE", "NORMAL    MODE", "HARD      MODE", "VERY HARD MODE",
};
static AramEntry0318 lbl_2_data_D14[1] = {
    { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 },
};
static AramEntry0318 lbl_2_data_D24[2] = {
    { 0x0000040B, 0x400ADFFC, 0x18AEE800, 0x0004BAB0 },
    { 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8 },
};
static AramEntry0318 lbl_2_data_D44[13] = {
    { 0x0000040B, 0x4010E5A0, 0x0E97A800, 0x0009BCAC },
    { 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4 },
    { 0x0000040B, 0x40016980, 0x0EA24000, 0x0000C944 },
    { 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700 },
    { 0x0000040B, 0x40016980, 0x0EA3F800, 0x0000D64C },
    { 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900 },
    { 0x0000040B, 0x40016980, 0x0EA5A000, 0x0000CFFC },
    { 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720 },
    { 0x0000040B, 0x40016980, 0x0EA74800, 0x0000D6CC },
    { 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C },
    { 0x0000040B, 0x40016980, 0x0EA8F800, 0x0000D0BC },
    { 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544 },
    { 0x0000040B, 0x40016980, 0x0EAA8800, 0x0000C4F8 },
};
static u8 lbl_2_data_E14[40] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};
static char* lbl_2_data_E3C[10] = { "P", "C", "1B", "2B", "3B", "SS", "LF", "CF", "RF", "  ?  " };
s16 lbl_2_data_E64[2][9] = {
    { 33, 11, 14, 10, 9, 19, 37, 40, 16 },
    { 3, 6, 20, 2, 13, 12, 7, 28, 41 },
};
s16 lbl_2_data_E88[2][9] = {
    { 0, 1, 4, 5, 6, 13, 12, 21, 24 },
    { 10, 11, 2, 3, 17, 40, 20, 16, 14 },
};

static u8 lbl_2_bss_408[0x350];
static s16 lbl_2_bss_3E4[2][9];
static s8 lbl_2_bss_3E0[4];
static u8 lbl_2_bss_3A8[56] ATTRIBUTE_ALIGN(8);
static u8 lbl_2_bss_3A0;

// .text:0x000110B0 size:0x244
void TeamRosterSelectStep(void) {
    switch (lbl_803CBBCC->substep) {
    case 0:
        if (g_d_GameSettings.GameModeSelected == 5 || lbl_803CBBCC->previousStep != 9) {
            lbl_803CBBCC->substep = 5;
        } else {
            lbl_803297E0.pause._69 = 0;
            lbl_803CBBCC->substep = 1;
        }
        break;
    case 1:
        TeamRosterEnter();
        break;
    case 2:
        if ((g_d_GameSettings.GameModeSelected == 5 ? lbl_8037169C._12 : 1) != 0) {
            TeamRosterSelectUpdate();
        }
        break;
    case 3:
        if (lbl_2_bss_F468._36 < 0 && lbl_803C66B0.step[0] == 0 && lbl_803C66B0.step[1] == 0) {
            TeamRosterReadyMenuOpen();
            lbl_2_bss_F468._33 = 0;
            lbl_803CBBCC->substep = 4;
        } else {
            lbl_2_bss_F468._36--;
        }
        break;
    case 4:
        fn_2_6484();
        break;
    case 5:
        TeamRosterLoadStep();
        break;
    case 6:
        TeamRosterQuitPrompt();
        break;
    case 7:
        if (lbl_2_bss_F468._36 < 0) {
            TeamRosterRequestExit();
        } else {
            lbl_2_bss_F468._36--;
        }
        break;
    case 8:
        TeamRosterSelectExit();
        break;
    }
}

// .text:0x000104FC size:0xBB4
void TeamRosterPadInput(u16 port) {
    u16 pad[3];
    s8 count = 0;
    s32 team = lbl_803C66B0.teamForPort[port];
    s8 slot;
    s32 i;
    s32 cursor;
    s32 g;
    s32 j;
    s8 id;

    if (lbl_803C66B0.step[team] != 0) {
        pad[0] = pad[1] = pad[2] = 0;
    } else if (g_d_GameSettings._10 == 1 && lbl_2_bss_100B8._2E[team] != 0) {
        pad[0] = lbl_8034E9A0.pads[port].held & 0x200;
        pad[1] = lbl_8034E9A0.pads[port].pressed & 0x200;
        pad[2] = lbl_8034E9A0.pads[port].repeat & 0x200;
    } else if (lbl_2_bss_F468._52[team] != 0) {
        pad[0] = pad[1] = pad[2] = 0;
    } else {
        pad[0] = lbl_8034E9A0.pads[port].held;
        pad[1] = lbl_8034E9A0.pads[port].pressed;
        pad[2] = lbl_8034E9A0.pads[port].repeat;
    }
    if (pad[1] & 0x1000) {
        return;
    }
    if (pad[1] & 0x40) {
        if (TeamSelectClosePopup(team)) {
            return;
        }
        if (lbl_2_bss_F468._41[team] != 0) {
            if (g_d_GameSettings.GameModeSelected == 5) {
                return;
            }
            if (lbl_8034E9A0._4757[lbl_2_bss_F410._20[team]] != 0) {
                return;
            }
            lbl_2_bss_F410._20[team] =
                CharSelectMoveCursor(lbl_8034E9A0._46FC[lbl_8034E9A0.ports[team]] == 0 ? lbl_8034E9A0.ports[team]
                                                                                : lbl_8034E9A0.ports[0] == 0,
                            pad[0], pad[1], pad[2], 0);
            return;
        }
        if (g_d_GameSettings.GameModeSelected == 5) {
            return;
        }
        cursor = lbl_2_bss_F468._00[team];
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[team][i] == cursor) {
                slot = i;
                break;
            }
        }
        id = lbl_803C6724.character[team][slot];
        if (id == -1 || id == 54) {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            return;
        }
        if (lbl_2_bss_F468._00[team] != 9 && lbl_2_bss_F468._00[team] != 10) {
            lbl_2_bss_F468._50[team] = 0;
            for (g = 0; g < 9; g++) {
                for (j = 0; j < 5; j++) {
                    if (id == lbl_80108EDC[g][j]) {
                        lbl_2_bss_F468._50[team] = 1;
                        goto found;
                    }
                }
            }
        found:
            if (lbl_2_bss_F468._50[team] == 0) {
                return;
            }
            TeamPickCycleCharVariant(g, j, team, slot);
            TeamRosterClaimSlotChar(slot, team);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        }
    } else if (pad[1] & 0x800) {
        if (TeamSelectClosePopup(team)) {
            return;
        }
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.character[team][i] != -1 && lbl_803C6724.character[team][i] != 54) {
                count++;
            }
        }
        if (count == 1) {
            return;
        }
        if (g_d_GameSettings.GameModeSelected == 5) {
            return;
        }
        for (i = 1; i < 9; i++) {
            if (lbl_803C6724.character[team][i] != -1 && lbl_803C6724.character[team][i] != 54) {
                lbl_8034E9A0._4757[lbl_803C6724.character[team][i]] = 0;
                CharSelectSetCellOwner(lbl_8034E9A0.ports[team], lbl_803C6724.character[team][i], 0);
                MarkCharVariantGroup(team, lbl_803C6724.character[team][i], 0);
                lbl_803C6724.character[team][i] = -1;
                lbl_803C6724._4A[team][i] = 0;
                lbl_803C6724.chemistry[team][i] = 0;
            }
        }
        lbl_2_bss_F468._37[team] = 0;
        lbl_2_bss_F468._41[team] = 0;
        lbl_2_bss_F468._50[team] = 0;
        lbl_2_bss_F468._08[team] = lbl_2_bss_F468._00[team];
        lbl_2_bss_F468._00[team] = 10;
        lbl_2_bss_F468._3D[team] = 0;
        lbl_2_bss_F468._52[team] = 1;
    } else if (pad[1] & 0x10) {
        if (TeamSelectClosePopup(team)) {
            return;
        }
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[team][i] == lbl_2_bss_F468._00[team]) {
                slot = i;
                break;
            }
        }
        if (lbl_2_bss_F468._00[team] != 10 && lbl_2_bss_F468._00[team] != 9 && lbl_803C6724.character[team][slot] != -1 &&
            lbl_803C6724.character[team][slot] != 54 && lbl_2_bss_F468._41[team] == 0) {
            lbl_2_bss_F468._45[team] = 1;
            lbl_2_bss_F468._4B[team] = 1;
            lbl_2_bss_F468._47[team] = 0;
            sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
        } else if (lbl_2_bss_F468._41[team] != 0 && lbl_8034E9A0._4757[lbl_2_bss_F410._20[team]] == 0 &&
                   lbl_2_bss_F410._20[team] != -1) {
            lbl_2_bss_F468._45[team] = 1;
            lbl_2_bss_F468._4B[team] = 1;
            lbl_2_bss_F468._47[team] = 0;
            sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
        }
    } else if (pad[1] & 0x20) {
        if (TeamSelectClosePopup(team)) {
            return;
        }
        if (lbl_2_bss_F468._59[team] != 0) {
            return;
        }
        lbl_2_bss_F468._59[team] = 1;
        lbl_2_bss_F468._61[team] = -1;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        if (lbl_2_bss_F468._41[team] != 0) {
            lbl_2_bss_F468._41[team] = 0;
            RequestMovie(team, 13);
        } else if (lbl_2_bss_F468._00[team] == 10) {
            lbl_2_bss_F468._63[team] = 1;
            lbl_2_bss_F468._08[team] = lbl_2_bss_F468._00[team];
            lbl_2_bss_F468._00[team] = 1;
            RequestMovie(team, 14);
        } else {
            RequestMovie(team, 26);
        }
    } else {
        TeamRosterGridInput(team, pad[0], pad[1], pad[2]);
    }
}

// .text:0x000102C8 size:0x234
void TeamRosterAutoFill(u8 port) {
    s32 i;
    s32 empty = 0;

    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.character[port][i] == -1 || lbl_803C6724.character[port][i] == 54) {
            empty++;
        }
    }
    if (lbl_2_bss_F468._41[port ^ 1] != 0 && lbl_8034E9A0._4757[lbl_2_bss_F410._20[port ^ 1]] == 0) {
        lbl_8034E9A0._4757[lbl_2_bss_F410._20[port ^ 1]] = 1;
        lbl_2_bss_F468._3B[port] = 1;
    }
    if (empty != 0) {
        do {
            lbl_803CBD24._2 = randRange_FUN_80042bf0(0, 2);
        } while (lbl_803CBD24._3 == lbl_803CBD24._2);
        TeamRankCharsByChemistry(port);
        switch (lbl_803CBD24._2) {
        case 0:
            TeamAutoFillByChemistry(port);
            break;
        case 1:
            TeamAutoFillRandom(port);
            break;
        case 2:
            TeamAutoFillBalanced(port);
            break;
        }
        TeamComputeNameIndex(port);
        unsure_FillRosterPositions(port);
        RequestMovie(port, 0x16);
        lbl_2_bss_F468._37[port] = 1;
        lbl_803CBD24._3 = lbl_803CBD24._2;
    } else {
        lbl_2_bss_F468._00[port] = 9;
        RequestMovie(port, 0x11);
    }
    if (lbl_2_bss_F468._3B[port] != 0) {
        lbl_2_bss_F468._3B[port] = 0;
        lbl_8034E9A0._4757[lbl_2_bss_F410._20[port ^ 1]] = 0;
    }
}

// .text:0x0000FCB4 size:0x614
void TeamAutoFillByChemistry(u8 port) {
    s8 pool[54];
    s32 i;
    s32 j;
    s32 g;
    s32 m;
    s32 k;
    s8 r;
    s8 id;
    s8 tmp;
    s8 range;
    s16 member;
    s32 empty = 0;
    s32 cap = lbl_8034E9A0.captains[port];

    memset(pool, -1, sizeof(pool));
    for (i = 0; i < 54; i++) {
        for (g = 0; g < 9; g++) {
            for (j = 1; j < 5; j++) {
                if (lbl_8034E9A0._478D[port][i] == lbl_80108EDC[g][j]) {
                    lbl_8034E9A0._4757[lbl_8034E9A0._478D[port][i]] = 1;
                }
            }
        }
        if (lbl_8034E9A0._4757[lbl_8034E9A0._478D[port][i]] == 0) {
            pool[i] = lbl_8034E9A0._478D[port][i];
        }
    }
    for (i = 0; i < 54; i++) {
        for (j = i; j < 54; j++) {
            if (pool[i] == -1 && pool[j] != -1) {
                tmp = pool[i];
                pool[i] = pool[j];
                pool[j] = tmp;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.character[port][i] == -1 || lbl_803C6724.character[port][i] == 54) {
            empty++;
        }
    }
    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.character[port][i] == -1 || lbl_803C6724.character[port][i] == 54) {
            range = 20 - (9 - empty);
            do {
                do {
                    r = MenuRandRange(0, range);
                    id = pool[r];
                } while (id == -1);
            } while (lbl_8034E9A0._4757[id] == 1);
            pool[r] = -1;
            lbl_8034E9A0._4757[id] = 1;
            if (g_d_GameSettings._10 == 0 && port != 0) {
                if (lbl_8034E9A0.ports[0] == 0) {
                    CharSelectSetCellOwner(1, id, 1);
                } else {
                    CharSelectSetCellOwner(1, id, 1);
                }
            } else {
                CharSelectSetCellOwner(lbl_8034E9A0.ports[port], id, 1);
            }
            MarkCharVariantGroup(port, id, 1);
            for (g = 0; g < 9; g++) {
                for (j = 0; j < 5; j++) {
                    if (id == lbl_80108EDC[g][j]) {
                        id = lbl_80108EDC[g][0];
                        for (k = 0; k < 5; k++) {
                            member = lbl_80108EDC[g][k];
                            if (member != -1) {
                                for (m = 0; m < 54; m++) {
                                    if (pool[m] == member) {
                                        pool[m] = -1;
                                    }
                                }
                            }
                        }
                        goto found;
                    }
                }
            }
        found:
            lbl_803C6724.character[port][i] = id;
            empty--;
            lbl_803C6724.chemistry[port][i] = lbl_8034E9A0.chars[id / 9][id % 9].stats.chemistryById[cap];
        }
    }
    for (g = 0; g < 9; g++) {
        for (j = 0; j < 5; j++) {
            lbl_8034E9A0._4757[lbl_80108EDC[g][j]] = 0;
        }
    }
    for (i = 0; i < 9; i++) {
        MarkCharVariantGroup(port ^ 1, lbl_803C6724.character[port ^ 1][i], 1);
        MarkCharVariantGroup(port, lbl_803C6724.character[port][i], 1);
    }
    if (g_d_GameSettings.characterSetUnlocked[5] == 0) {
        lbl_8034E9A0._4757[53] = 1;
        lbl_8034E9A0._4757[52] = 1;
        lbl_8034E9A0._4757[27] = 1;
    }
}

// .text:0x0000FAA0 size:0x214
void TeamAutoFillRandom(u8 port) {
    s32 i;
    s32 g;
    s32 j;
    s16 id;
    s32 cap = lbl_8034E9A0.captains[port];

    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.character[port][i] == -1 || lbl_803C6724.character[port][i] == 54) {
            do {
                id = randRange_FUN_80042bf0(0, 0x35);
            } while (lbl_8034E9A0._4757[id] != 0);
            MarkCharVariantGroup(port, id, 1);
            for (g = 0; g < 9; g++) {
                for (j = 0; j < 5; j++) {
                    if (id == lbl_80108EDC[g][j]) {
                        lbl_8034E9A0._4757[lbl_80108EDC[g][1]] = 1;
                        lbl_8034E9A0._4757[lbl_80108EDC[g][2]] = 1;
                        lbl_8034E9A0._4757[lbl_80108EDC[g][3]] = 1;
                        lbl_8034E9A0._4757[lbl_80108EDC[g][4]] = 1;
                        id = lbl_80108EDC[g][0];
                        goto found;
                    }
                }
            }
        found:
            if (g_d_GameSettings._10 == 0 && port != 0) {
                if (lbl_8034E9A0.ports[0] == 0) {
                    CharSelectSetCellOwner(1, id, 1);
                } else {
                    CharSelectSetCellOwner(1, id, 1);
                }
            } else {
                CharSelectSetCellOwner(lbl_8034E9A0.ports[port], id, 1);
            }
            lbl_803C6724.character[port][i] = id;
            lbl_8034E9A0._4757[id] = 1;
            lbl_803C6724.chemistry[port][i] = lbl_8034E9A0.chars[id / 9][id % 9].stats.chemistryById[cap];
        }
    }
}

// .text:0x0000F200 size:0x8A0
void TeamAutoFillBalanced(u8 port) {
    s8 pool[8];
    s8 classes[9];
    s32 i;
    s32 k;
    s32 g;
    s32 j;
    s16 id;
    s32 cur;
    s8 n;
    u8 c1 = 0;
    u8 c2 = 0;
    u8 c3 = 0;
    u8 c0 = 0;
    u8 f1 = 0;
    u8 f2 = 0;
    u8 f3 = 0;
    u8 f0 = 0;
    s32 cap = lbl_8034E9A0.captains[port];

    memset(classes, -1, sizeof(classes));
    for (i = 0; i < 9; i++) {
        cur = lbl_803C6724.character[port][i];
        if (cur != -1 && cur != 54) {
            classes[i] = lbl_8034E9A0.chars[cur / 9][cur % 9].stats.CharacterClass;
            switch (classes[i]) {
            case 0:
                c0++;
                if (c0 >= 2) {
                    f0 = 1;
                }
                break;
            case 1:
                c1++;
                if (c1 >= 2) {
                    f1 = 1;
                }
                break;
            case 2:
                c2++;
                if (c2 >= 2) {
                    f2 = 1;
                }
                break;
            case 3:
                c3++;
                if (c3 >= 2) {
                    f3 = 1;
                }
                break;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.character[port][i] == -1 || lbl_803C6724.character[port][i] == 54) {
            memset(pool, -1, sizeof(pool));
            n = -1;
            if (!f0) {
                for (k = 0; k < 32; k++) {
                    id = lbl_80108DB8[k];
                    if (lbl_8034E9A0.chars[id / 9][id % 9].stats.CharacterClass == 0 && lbl_8034E9A0._4757[id] == 0) {
                        n++;
                        pool[n] = id;
                    }
                }
                if (pool[0] == -1) {
                    goto random;
                }
                id = pool[randRange_FUN_80042bf0(0, n)];
                c0++;
                if (c0 >= 2) {
                    f0 = 1;
                }
                goto found;
            }else if (!f1) {
                for (j = 0; j < 32; j++) {
                    id = lbl_80108DB8[j];
                    if (lbl_8034E9A0.chars[id / 9][id % 9].stats.CharacterClass == 1 && lbl_8034E9A0._4757[id] == 0) {
                        n++;
                        pool[n] = id;
                    }
                }
                if (pool[0] == -1) {
                    goto random;
                }
                id = pool[randRange_FUN_80042bf0(0, n)];
                c1++;
                if (c1 >= 2) {
                    f1 = 1;
                }
                goto found;
            }else if (!f2) {
                for (j = 0; j < 32; j++) {
                    id = lbl_80108DB8[j];
                    if (lbl_8034E9A0.chars[id / 9][id % 9].stats.CharacterClass == 2 && lbl_8034E9A0._4757[id] == 0) {
                        n++;
                        pool[n] = id;
                    }
                }
                if (pool[0] == -1) {
                    goto random;
                }
                id = pool[randRange_FUN_80042bf0(0, n)];
                c2++;
                if (c2 >= 2) {
                    f2 = 1;
                }
                goto found;
            }else if (!f3) {
                for (j = 0; j < 32; j++) {
                    id = lbl_80108DB8[j];
                    if (lbl_8034E9A0.chars[id / 9][id % 9].stats.CharacterClass == 3 && lbl_8034E9A0._4757[id] == 0) {
                        n++;
                        pool[n] = id;
                    }
                }
                if (pool[0] == -1) {
                    goto random;
                }
                id = pool[randRange_FUN_80042bf0(0, n)];
                c3++;
                if (c3 >= 2) {
                    f3 = 1;
                }
                goto found;
            }
        random:
            do {
                id = randRange_FUN_80042bf0(0, 0x35);
            } while (lbl_8034E9A0._4757[id] != 0);
        found:
            MarkCharVariantGroup(port, id, 1);
            for (g = 0; g < 9; g++) {
                for (j = 0; j < 5; j++) {
                    if (id == lbl_80108EDC[g][j]) {
                        lbl_8034E9A0._4757[lbl_80108EDC[g][1]] = 1;
                        lbl_8034E9A0._4757[lbl_80108EDC[g][2]] = 1;
                        lbl_8034E9A0._4757[lbl_80108EDC[g][3]] = 1;
                        lbl_8034E9A0._4757[lbl_80108EDC[g][4]] = 1;
                        id = lbl_80108EDC[g][0];
                        goto done;
                    }
                }
            }
        done:
            if (g_d_GameSettings._10 == 0 && port != 0) {
                if (lbl_8034E9A0.ports[0] == 0) {
                    CharSelectSetCellOwner(1, id, 1);
                } else {
                    CharSelectSetCellOwner(1, id, 1);
                }
            } else {
                CharSelectSetCellOwner(lbl_8034E9A0.ports[port], id, 1);
            }
            lbl_803C6724.character[port][i] = id;
            lbl_8034E9A0._4757[id] = 1;
            lbl_803C6724.chemistry[port][i] = lbl_8034E9A0.chars[id / 9][id % 9].stats.chemistryById[cap];
        }
    }
}

// .text:0x0000ED94 size:0x46C
s32 TeamRosterGridInput(u8 port, u16 held, u16 trg, u16 rep) {
    s8 team;
    int pad;

    if (lbl_2_bss_F468._41[port] == 0) {
        if ((held & 8) || (held & 4) || (held & 1) || (held & 2)) {
            if (lbl_2_bss_F468._45[port] != 0) {
                if (lbl_2_bss_F468._47[port] == 0 && (held & 2)) {
                    lbl_2_bss_F468._47[port] = 1;
                    lbl_2_bss_F468._49[port] = 0;
                    sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
                } else if (lbl_2_bss_F468._47[port] == 1 && (held & 1)) {
                    lbl_2_bss_F468._47[port] = 0;
                    lbl_2_bss_F468._49[port] = 0;
                    sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
                }
                rep = 0;
                trg = 0;
                held = 0;
            }
            if (lbl_2_bss_F468._59[port] != 0) {
                rep = 0;
                trg = 0;
                held = 0;
            }
            TeamRosterSlotCursorInput(port, held, trg, rep);
            return 1;
        }
    } else if (lbl_2_bss_F468._59[port] != 0) {
        lbl_2_bss_F468._41[port] = 0;
        RequestMovie(port, 0xD);
        return 1;
    } else if (lbl_2_bss_F468._00[port] != 9) {
        pad = port;
        lbl_2_bss_F468._20[port] = lbl_2_bss_F410._20[pad];
        if (lbl_2_bss_F468._45[port] != 0) {
            if (lbl_2_bss_F468._47[port] == 0 && (held & 2)) {
                lbl_2_bss_F468._47[port] = 1;
                lbl_2_bss_F468._49[port] = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            } else if (lbl_2_bss_F468._47[port] == 1 && (held & 1)) {
                lbl_2_bss_F468._47[port] = 0;
                lbl_2_bss_F468._49[port] = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
            if (g_d_GameSettings._10 == 0 && port != 0) {
                team = lbl_8034E9A0.ports[0] == 0;
                lbl_803C6028._74[team] = 1;
                lbl_2_bss_F410._20[pad] = CharSelectMoveCursor(team, 0, 0, 0, 0);
            } else {
                lbl_2_bss_F410._20[pad] = CharSelectMoveCursor(lbl_8034E9A0._46FC[lbl_8034E9A0.ports[port]] == 0 ? lbl_8034E9A0.ports[port] : lbl_8034E9A0.ports[0] == 0, 0, 0, 0, 0);
            }
        } else {
            if (g_d_GameSettings._10 == 0 && port != 0) {
                team = lbl_8034E9A0.ports[0] == 0;
                lbl_803C6028._74[team] = 1;
                lbl_2_bss_F410._20[pad] = CharSelectMoveCursor(team, held, trg, rep, 0);
            } else {
                lbl_2_bss_F410._20[pad] = CharSelectMoveCursor(lbl_8034E9A0._46FC[lbl_8034E9A0.ports[port]] == 0 ? lbl_8034E9A0.ports[port] : lbl_8034E9A0.ports[0] == 0, held, trg, rep, 0);
            }
        }
    }
    if (trg & 0x100) {
        if (TeamSelectClosePopup(port)) {
            return 1;
        }
        TeamRosterGridConfirm(port);
        return 1;
    }
    if (trg & 0x200) {
        if (TeamSelectClosePopup(port)) {
            return 1;
        }
        BattingOrderButtonB(port);
        return 1;
    }
    return 0;
}

// .text:0x0000EC54 size:0x140
void TeamRosterCloseOrderScreens(s32 port) {
    s32 t;
    s32 i;

    if (g_d_GameSettings.GameModeSelected == 5) {
        return;
    }
    if (g_d_GameSettings._10 == 1) {
        lbl_2_bss_100B8._2E[1] = 0;
        lbl_2_bss_100B8._2E[0] = 0;
    } else {
        lbl_2_bss_100B8._2E[port] = 0;
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            lbl_803C6724.chemistry[t][i] = 0;
        }
        if (lbl_2_bss_F468._45[t] != 0) {
            lbl_2_bss_F468._45[t] = 0;
        }
    }
    fn_2_EC34();
    lbl_2_bss_F468._2E = 1;
    lbl_2_bss_100B4[0] = 1;
    lbl_803CBBCC->substep = 8;
}

// .text:0x0000EC34 size:0x20
void fn_2_EC34(void) {
    if (lbl_2_bss_F468._56 == 0) {
        lbl_2_bss_F468._56 = 1;
    }
}

// .text:0x0000EAE0 size:0x154
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void fn_2_EAE0(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    s32 i;

    for (i = 0; i < (settings->_10 == 1) + 1; i++) {
        if (lbl_803C5EA4._08[i] != 0) {
            if (lbl_8034E9A0._4757[lbl_800FDE84[lbl_2_bss_F410._20[i]]] != 0) {
                do {
                    do {
                        lbl_2_bss_F410._20[i]++;
                        if (lbl_2_bss_F410._20[i] == 54) {
                            lbl_2_bss_F410._20[i] = 0;
                        }
                    } while (lbl_8034E9A0._4757[lbl_800FDE84[lbl_2_bss_F410._20[i]]] != 0);
                } while (lbl_2_bss_F410._20[0] == lbl_2_bss_F410._20[1]);
            }
            // The original loops unconditionally after the first active slot.
            while (1) {
                MenuStepIndexByFlags(&lbl_2_bss_F410.words[i + 8],
                          lbl_8034E9A0._46FC[lbl_8034E9A0.ports[i]] == 0 ? lbl_8034E9A0.ports[i] : lbl_8034E9A0.ports[0] == 0,
                          54);
#ifdef __MWERKS__
                // The unused lock check preserves the original register saves.
                {
                    BOOL locked = lbl_8034E9A0._4757[lbl_800FDE84[lbl_2_bss_F410._20[i]]] != 0;
                    (void)locked;
                }
#endif
            }
        }
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x0000DFAC size:0xB34
void TeamRosterGridConfirm(s32 port) {
    s32 cap;
    s32 i;
    s32 g;
    s32 j;
    s32 c;
    s32 id;
    s8 cursor;
    char slot = 0;
    s8 group = -1;
    s8 used = 0;
    s8 freeCount = 0;
    s32 locked;

    cursor = lbl_2_bss_F468._00[port];
    cap = TeamRosterGetCaptain(port);
    if (lbl_803C66B0.step[0] == 11) {
        return;
    }
    for (i = 0; i < 9; i++) {
        if (cursor == lbl_803C6724.position[port][i]) {
            slot = i;
            break;
        }
    }
    if (lbl_2_bss_F468._41[port] == 0) {
        if (lbl_2_bss_F468._00[port] == 9) {
            TeamRosterConfirmPicks(port);
            MenuPlayButtonSE(0x100);
        } else if (lbl_2_bss_F468._00[port] == 10) {
            locked = 0;
            if (g_d_GameSettings.GameModeSelected == 5 && lbl_2_bss_F468._3F[0] != 0) {
                locked = 1;
            }
            if (locked) {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                return;
            }
            TeamRosterClearPicks(port);
            MenuPlayButtonSE(0x100);
        } else if (lbl_803C6724.character[port][slot] == lbl_8034E9A0.captains[port]) {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        } else {
            locked = 0;
            if (g_d_GameSettings.GameModeSelected == 5 && lbl_2_bss_F468._3F[0] != 0) {
                locked = 1;
            }
            if (locked) {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                return;
            }
            lbl_2_bss_F468._41[port] = 1;
            RequestMovie(port, 13);
            MenuPlayButtonSE(0x100);
        }
        return;
    }
    if (lbl_8034E9A0._4757[lbl_2_bss_F410._20[port]] != 0 || lbl_2_bss_F410._20[port] == -1) {
        sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        return;
    }
    locked = 0;
    if (g_d_GameSettings.GameModeSelected == 5 && lbl_2_bss_F468._3F[0] != 0) {
        locked = 1;
    }
    if (locked) {
        return;
    }
    if (g_d_GameSettings._10 == 1 && lbl_2_bss_F410._20[port] != -1 &&
        lbl_2_bss_F410._20[port] == lbl_2_bss_F410._20[port ^ 1] && lbl_2_bss_F468._41[port ^ 1] != 0) {
        sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        return;
    }
    if (g_d_GameSettings.GameModeSelected != 5) {
        if (lbl_803C6724.character[port][slot] != -1 && lbl_803C6724.character[port][slot] != 54) {
            CharSelectSetCellOwner(port, lbl_803C6724.character[port][slot], 0);
            lbl_8034E9A0._4757[lbl_803C6724.character[port][slot]] = 0;
            MarkCharVariantGroup(port, lbl_803C6724.character[port][slot], 0);
        }
    } else {
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.character[port][i] != -1 && lbl_803C6724.character[port][i] != 54 && lbl_803C6724.character[port][i] != cap) {
                used++;
            }
        }
        for (c = 0; c < 54; c++) {
            if (lbl_8034E9A0._4757[c] == 0) {
                freeCount++;
            }
        }
        if (freeCount <= 8 - used && lbl_803C6724.character[port][slot] != -1 && lbl_803C6724.character[port][slot] != 54) {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            return;
        }
        if (lbl_803C6724.character[port][slot] != -1 && lbl_803C6724.character[port][slot] != 54) {
            if (MarkCharVariantGroup(port, lbl_803C6724.character[port][slot], 2)) {
                for (g = 0; g < 9; g++) {
                    for (j = 0; j < 5; j++) {
                        if (lbl_803C6724.character[port][slot] == lbl_80108EDC[g][j]) {
                            group = g;
                            goto found;
                        }
                    }
                }
            found:
                if (group != -1) {
                    for (i = 0; i < 9; i++) {
                        for (j = 0; j < 5; j++) {
                            if (lbl_803C6724.character[port][i] == lbl_80108EDC[group][j] && i != slot && lbl_80108EDC[group][j] != -1) {
                                goto done;
                            }
                        }
                    }
                    CharSelectSetCellOwner(port, GetCharVariant(lbl_803C6724.character[port][slot], 0), 0);
                    lbl_8034E9A0._4757[GetCharVariant(lbl_803C6724.character[port][slot], 0)] = 0;
                }
            } else {
                CharSelectSetCellOwner(port, lbl_803C6724.character[port][slot], 0);
                lbl_8034E9A0._4757[lbl_803C6724.character[port][slot]] = 0;
            }
        }
    }
done:
    id = lbl_2_bss_F410._20[port];
    lbl_803C6724.character[port][slot] = id;
    lbl_803C6724._4A[port][slot] = 1;
    PlayCharSelectVoice(lbl_803C6724.character[port][slot]);
    TeamComputeNameIndex(port);
    TeamRosterClaimSlotChar(slot, port);
    lbl_803C5EA4._0C[port] = slot;
    lbl_803C5EA4._0A[port] = 1;
    lbl_803C6724.chemistry[port][slot] = lbl_8034E9A0.chars[id / 9][id % 9].stats.chemistryById[cap];
    RequestMovie(port, 15);
    if (lbl_2_bss_F468._37[port] != 0) {
        lbl_2_bss_F468._41[port] = 0;
    }
}

static inline s32 isRosterLocked(void) {
    s32 locked = 0;

    if (g_d_GameSettings.GameModeSelected == 5 && lbl_2_bss_F468._3F[0] != 0) {
        locked = 1;
    }
    return locked != 0;
}

// .text:0x0000CE44 size:0x1168
void BattingOrderButtonB(s32 port) {
    s32 used = 0;
    s8 freeCount = 0;
    s32 cap;
    s32 savedCap;
    s32 i;
    s32 c;
    s32 t;
    s32 cursor;
    s32 k;
    s32 slot;

    if (isRosterLocked() & 1) {
        sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        return;
    }
    if (lbl_2_bss_F468._41[port] != 0) {
        lbl_2_bss_F468._41[port] = 0;
        RequestMovie(port, 13);
        goto end;
    }
    cap = savedCap = lbl_8034E9A0.captains[port];
    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.character[port][i] != -1 && lbl_803C6724.character[port][i] != 54 && lbl_803C6724.character[port][i] != cap) {
            used++;
        }
    }
    if (g_d_GameSettings.GameModeSelected == 5) {
        for (c = 0; c < 54; c++) {
            if (lbl_8034E9A0._4757[c] == 0) {
                freeCount++;
            }
        }
        if (freeCount <= 8 - used) {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            return;
        }
    }
    lbl_2_bss_F468._08[port] = lbl_2_bss_F468._00[port];
    if (used == 0) {
        lbl_2_bss_F468._37[port] = 0;
        if (lbl_2_bss_F468._00[port] == 9) {
            lbl_2_bss_F468._00[port] = 0;
            switch (port) {
            case 0:
                if (lbl_803C6724.character[0][0] == lbl_8034E9A0.captains[0]) {
                    lbl_2_bss_F468._00[0] = 1;
                }
                break;
            case 1:
                if (lbl_803C6724.character[1][0] == lbl_8034E9A0.captains[1]) {
                    lbl_2_bss_F468._00[1] = 1;
                }
                break;
            }
        }
    }
    if (g_d_GameSettings._10 == 0) {
        if (lbl_2_bss_F468._00[port] != 9 && lbl_2_bss_F468._00[port] != 10 && used != 0) {
            TeamRosterRemoveChar(port, cap);
        } else if (lbl_2_bss_F468._00[port] == 9) {
            lbl_2_bss_F468._08[port] = lbl_2_bss_F468._00[port];
            lbl_2_bss_F468._00[port]--;
            if (cap == lbl_803C6724.character[port][8]) {
                lbl_2_bss_F468._00[port]--;
            }
            RequestMovie(port, 21);
        } else if (lbl_2_bss_F468._00[port] == 10) {
            if (used == 0 && lbl_803C5EA4._0E != 0) {
                lbl_2_bss_100B8._2E[1] = 0;
                lbl_2_bss_100B8._2E[0] = 0;
                lbl_803C5EA4._0E = 0;
                lbl_803C66B0.teamForPort[1] = 0;
                lbl_803C66B0.teamForPort[0] = 0;
                lbl_2_bss_F468._00[1] = 9;
                lbl_2_bss_F468._00[0] = 9;
                RequestMovie(0, 18);
            } else if (used == 0 && lbl_803C5EA4._0E == 0) {
                for (t = 0; t < 2; t++) {
                    if (lbl_803C66B0.active[t] != 0) {
                        return;
                    }
                }
                for (t = 0; t < 2; t++) {
                    s32 j;

                    for (j = 0; j < 9; j++) {
                        lbl_803C6724.chemistry[t][j] = 0;
                    }
                }
                TeamRosterCloseOrderScreens(port);
            } else {
                lbl_2_bss_F468._08[port] = lbl_2_bss_F468._00[port];
                lbl_2_bss_F468._00[port] = 8;
                if (cap == lbl_803C6724.character[port][8]) {
                    lbl_2_bss_F468._00[port]--;
                }
                RequestMovie(port, 21);
            }
        } else if (lbl_2_bss_F468._37[0] != 0 && used == 0) {
            lbl_2_bss_100B8._2E[1] = 0;
            lbl_2_bss_100B8._2E[0] = 0;
            lbl_803C5EA4._0E = 0;
            lbl_803C66B0.teamForPort[1] = 0;
            lbl_803C66B0.teamForPort[0] = 0;
            lbl_2_bss_F468._00[1] = 9;
            lbl_2_bss_F468._00[0] = 9;
            RequestMovie(0, 18);
        } else if (used == 0) {
            for (t = 0; t < 2; t++) {
                if (lbl_803C66B0.active[t] != 0) {
                    return;
                }
            }
            for (t = 0; t < 2; t++) {
                for (i = 0; i < 9; i++) {
                    lbl_803C6724.chemistry[t][i] = 0;
                }
            }
            TeamRosterCloseOrderScreens(port);
        }
    } else if (g_d_GameSettings._10 == 1) {
        if (lbl_2_bss_F468._00[port] != 9 && lbl_2_bss_F468._00[port] != 10) {
            if (used == 0) {
                for (t = 0; t < 2; t++) {
                    if (lbl_803C66B0.active[t] != 0) {
                        return;
                    }
                }
                lbl_2_bss_F468._45[1] = 0;
                lbl_2_bss_F468._45[0] = 0;
                lbl_2_bss_F468._00[1] = 0;
                lbl_2_bss_F468._00[0] = 0;
                lbl_2_bss_F468._5F[1] = 0;
                lbl_2_bss_F468._5F[0] = 0;
                TeamRosterCloseOrderScreens(port);
                return;
            }
            cursor = lbl_2_bss_F468._00[port];
            for (i = 0; i < 9; i++) {
                if (lbl_803C6724.position[port][i] == cursor) {
                    slot = i;
                }
            }
            lbl_2_bss_F468._00[port] = cursor;
            if (lbl_803C6724.character[port][slot] == cap) {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                return;
            }
            lbl_2_bss_F468._08[port] = lbl_2_bss_F468._00[port];
            lbl_2_bss_F468._00[port]--;
            if (lbl_2_bss_F468._00[port] < 0) {
                lbl_2_bss_F468._00[port] = 8;
            }
            if (lbl_803C6724.character[port][lbl_2_bss_F468._00[port]] == cap) {
                lbl_2_bss_F468._00[port]--;
                if (lbl_2_bss_F468._00[port] < 0) {
                    lbl_2_bss_F468._00[port] = 8;
                }
            }
            cursor = lbl_2_bss_F468._08[port];
            for (i = 0; i < 9; i++) {
                if (lbl_803C6724.position[port][i] == cursor) {
                    slot = i;
                }
            }
            if (lbl_803C6724.character[port][slot] != -1) {
                TeamRosterClaimSlotChar(slot, port);
                CharSelectSetCellOwner(port, lbl_803C6724.character[port][slot], 0);
                MarkCharVariantGroup(port, lbl_803C6724.character[port][slot], 0);
                (lbl_8034E9A0.availabilityWithSentinels + 1)[lbl_803C6724.character[port][slot]] = 0;
                lbl_803C6724.chemistry[port][slot] = 0;
                lbl_803C6724.character[port][slot] = -1;
                lbl_2_bss_F468._3D[0] = 0;
                lbl_803C6724._4A[port][slot] = 0;
                lbl_2_bss_F468._37[port] = 0;
            }
            RequestMovie(port, 16);
        } else if (lbl_2_bss_F468._00[port] == 9 || lbl_2_bss_F468._00[port] == 10) {
            u8* portFlags = lbl_2_bss_100B8._2E;

            if (portFlags[port] != 0) {
                portFlags[port] = 0;
                RequestMovie(port, 18);
                MenuPlayButtonSE(0x200);
                return;
            } else if (used != 0) {
                lbl_2_bss_F468._08[port] = lbl_2_bss_F468._00[port];
                lbl_2_bss_F468._00[port] = 8;
                if (savedCap == lbl_803C6724.character[port][8]) {
                    lbl_2_bss_F468._00[port]--;
                }
                RequestMovie(port, 21);
                MenuPlayButtonSE(0x200);
                return;
            } else {
                for (t = 0; t < 2; t++) {
                    if (lbl_803C66B0.active[t] != 0) {
                        return;
                    }
                }
                for (t = 0; t < 2; t++) {
                    for (i = 0; i < 9; i++) {
                        lbl_803C6724.chemistry[t][i] = 0;
                    }
                }
                lbl_2_bss_F468._45[1] = 0;
                lbl_2_bss_F468._45[0] = 0;
                lbl_2_bss_F468._00[1] = 0;
                lbl_2_bss_F468._00[0] = 0;
                lbl_2_bss_F468._5F[1] = 0;
                lbl_2_bss_F468._5F[0] = 0;
                for (t = 0; t < 2; t++) {
                    for (k = 1; k < 9; k++) {
                        lbl_8034E9A0.availabilityWithSentinels[lbl_803C6724.character[t][k] + 1] = 0;
                        CharSelectSetCellOwner(lbl_8034E9A0.ports[t], lbl_803C6724.character[t][k], 0);
                        MarkCharVariantGroup(t, lbl_803C6724.character[t][k], 0);
                        lbl_803C6724.character[t][k] = -1;
                        lbl_803C6724._4A[t][k] = 0;
                        lbl_803C6724.chemistry[t][k] = 0;
                    }
                    lbl_2_bss_F468._37[t] = 0;
                    if (lbl_2_bss_F468._00[t] == 9) {
                        lbl_2_bss_F468._00[t] = 0;
                        switch (t) {
                        case 0:
                            if (lbl_803C6724.character[0][0] == lbl_8034E9A0.captains[0]) {
                                lbl_2_bss_F468._00[0] = 1;
                            }
                            break;
                        case 1:
                            if (lbl_803C6724.character[1][0] == lbl_8034E9A0.captains[1]) {
                                lbl_2_bss_F468._00[1] = 11;
                            }
                            break;
                        }
                    }
                    lbl_2_bss_F468._3D[t] = 0;
                }
                TeamRosterCloseOrderScreens(port);
            }
        }
    }
end:
    MenuPlayButtonSE(0x200);
}

// .text:0x0000CCE0 size:0x164
void TeamRosterCheckPicksComplete(u8 port) {
    s32 i;

    if (lbl_2_bss_F468._37[port] == 0) {
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.character[port][i] == -1 || lbl_803C6724.character[port][i] == 54) {
                break;
            }
        }
        if (i == 9) {
            lbl_2_bss_F468._37[port] = 1;
            lbl_2_bss_F468._08[port] = lbl_2_bss_F468._00[port];
            lbl_2_bss_F468._00[port] = 9;
            lbl_2_bss_F468._41[port] = 0;
            RequestMovie(port, 20);
            CharSelectSetCursors(1, -1, -1, -1, -1, 0);
        } else {
            lbl_2_bss_F468._08[port] = lbl_2_bss_F468._00[port];
            lbl_2_bss_F468._00[port] = lbl_803C6724.position[port][i];
            RequestMovie(port, 14);
        }
    }
}

// .text:0x0000CCBC size:0x24
void TeamRosterReinit(void) {
    TeamRosterSelectInit();
    TeamRosterInitPicks();
}

// .text:0x0000CA60 size:0x25C
void TeamRosterFillSlotFromPick(u8 idx, u8 team) {
    s8 id = lbl_803C6724.character[team][idx];

    if (id != -1 && id != 54) {
        inMemRoster[team][idx].stats.CharID = id;
        lbl_80354720[team][idx].battingSlot = idx;
        lbl_80354720[team][idx].rosterIndex = idx;
    } else {
        fn_2_A1A0(idx, team);
    }
    TeamRosterClaimSlotChar(idx, team);
}

// The two discarded tests preserve the lineup store order and the register
// used to scan the two rosters. Neither test changes the selection.
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
static inline void setRosterEntry(u8 idx, u8 team, s32 id) {
#ifdef __MWERKS__
    BOOL secondTeam = team > 0;
    (void)secondTeam;
#endif
    inMemRoster[team][idx].stats.CharID = id;
    lbl_80353B98[team][idx].battingSlot = lbl_80354720[team][idx].battingSlot = idx;
    lbl_80353B98[team][idx].rosterIndex = lbl_80354720[team][idx].rosterIndex = idx;
    lbl_80353B98[team][idx].position = lbl_80354720[team][idx].position = idx;
}

// .text:0x0000C7DC size:0x284
void TeamRosterFillSlotRandom(u8 idx, u8 team) {
    s32 i;
    s32 existing;
    s32 id;

retry:
    if (idx == 0) {
        setRosterEntry(idx, team, lbl_8034E9A0.captains[team]);
    } else {
        do {
            id = MenuRandRange(0, 0x35);
        } while (lbl_8034E9A0._4757[lbl_800FDE84[id]] != 0);
        for (i = 0; i < idx; i++) {
            existing = inMemRoster[0][i].stats.CharID;
            if (existing == id) {
                goto retry;
            }
#ifdef __MWERKS__
            {
                BOOL mapped = lbl_800FDE84[id] != 0xFF;
                (void)mapped;
            }
#endif
            if (inMemRoster[1][i].stats.CharID == id) {
                goto retry;
            }
        }
        setRosterEntry(idx, team, id);
        TeamRosterClaimSlotChar(idx, team);
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x0000C698 size:0x144
void TeamRosterClaimSlotChar(u8 idx, u8 team) {
    s32 id;

    if (g_d_GameSettings.GameModeSelected != 5) {
        id = lbl_803C6724.character[team][idx];
        (lbl_8034E9A0.availabilityWithSentinels + 1)[id] = 1;
        if (g_d_GameSettings._10 == 0 && team != 0) {
            if (lbl_8034E9A0.ports[0] == 0) {
                CharSelectSetCellOwner(1, id, 1);
            } else {
                CharSelectSetCellOwner(0, id, 1);
            }
        } else {
            CharSelectSetCellOwner(lbl_8034E9A0.ports[team], id, 1);
        }
        MarkCharVariantGroup(team, id, 1);
    } else {
        id = lbl_803C6724.character[0][idx];
        CharSelectSetCellOwner(0, id, 1);
        (lbl_8034E9A0.availabilityWithSentinels + 1)[id] = 1;
        MarkCharVariantGroup(team, id, 1);
    }
}

// .text:0x0000C484 size:0x214
void TeamRosterReleaseChar(u8 team, s16 charID) {
    s32 c;

    for (c = 0; c < 54; c++) {
        if (c == charID) {
            lbl_8034E9A0._4757[c] = 0;
            if (g_d_GameSettings.GameModeSelected == 5) {
                if (TeamRosterFindTakenVariantGroup(c) == -1) {
                    CharSelectSetCellOwner(team, c, 0);
                }
            } else {
                CharSelectSetCellOwner(team, c, 0);
                MarkCharVariantGroup(team, c, 0);
            }
            return;
        }
    }
}

// .text:0x0000C324 size:0x160
s8 TeamRosterFindTakenVariantGroup(s32 charID) {
    s32 i;
    s32 j;
    s32 group = -1;
    s16 id;

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            if (charID == lbl_80108EDC[i][j]) {
                group = i;
                goto found;
            }
        }
    }
found:
    if (group == -1) {
        return group;
    }
    for (i = 0; i < 9; i++) {
        id = inMemRoster[0][i].stats.CharID;
        for (j = 0; j < 5; j++) {
            if (id == lbl_80108EDC[group][j] && id != charID) {
                return group;
            }
        }
    }
    return -1;
}

// .text:0x0000BF90 size:0x394
void TeamRosterLoadChallengeTeam(void) {
    s32 i;
    s32 j;
    s32 grp = -1;

    memset(lbl_8034E9A0._4757, 0, sizeof(lbl_8034E9A0._4757));
    for (j = 0; j < 12; j++) {
        if (lbl_80108EC4[j] == starMissionCompletionTracker.signedOpponentCaptain) {
            lbl_8034E9A0._470B[1] = j;
            grp = lbl_8034E9A0._470B[1];
        }
    }
    lbl_2_bss_F468._10[1] = 0;
    lbl_2_bss_F468._10[0] = 0;
    for (i = 0; i < 9; i++) {
        lbl_803C6724.character[1][i] = lbl_8034E9A0.lineups[grp][lbl_2_bss_F468._10[1]][i];
    }
    for (i = 0; i < 9; i++) {
        TeamRosterFillSlotFromPick(i, 1);
    }
}

// .text:0x0000B920 size:0x670
void TeamRosterPickHomeLineup(void) {
    s32 i;
    s32 r;
    s32 t;
    s8 mode;
    s32 grp[2];

    grp[0] = grp[1] = 0;
    memset(lbl_8034E9A0._4757, 0, sizeof(lbl_8034E9A0._4757));
    if (g_d_GameSettings.GameModeSelected != 5) {
        for (i = 0; i < 12; i++) {
            if (lbl_80108EC4[i] == lbl_8034E9A0.captains[0]) {
                grp[0] = lbl_8034E9A0._470B[0] = i;
            } else if (lbl_80108EC4[i] == lbl_8034E9A0.captains[1]) {
                grp[1] = lbl_8034E9A0._470B[1] = i;
            }
        }
    } else {
        for (i = 0; i < 12; i++) {
            if (lbl_80108EC4[i] == starMissionCompletionTracker._441D) {
                lbl_8034E9A0._470B[0] = i;
            } else if (lbl_80108EC4[i] == starMissionCompletionTracker.signedOpponentCaptain) {
                lbl_8034E9A0._470B[1] = i;
            }
        }
    }
    TeamRosterFindUsableLineups();
    if (lbl_2_bss_3E0[0] != -1) {
        do {
            r = MenuRandRange(1, 2);
        } while (lbl_2_bss_3E0[r] == 0);
        mode = r;
    } else {
        mode = -1;
    }
    if (mode != -1) {
        switch (mode) {
        case 0:
            lbl_2_bss_F468._10[0] = 1;
            break;
        case 1:
            lbl_2_bss_F468._10[0] = 2;
            break;
        }
    } else {
        lbl_2_bss_F468._10[0] = 3;
    }
    lbl_2_bss_F468._10[1] = 3;
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            lbl_803C6724.character[t][i] = lbl_8034E9A0.lineups[grp[t]][lbl_2_bss_F468._10[t]][i];
        }
    }
    TeamRankCharsByChemistry(0);
    lbl_8034E9A0._4757[lbl_8034E9A0.captains[1]] = 1;
    for (i = 0; i < 9; i++) {
        TeamRosterFillSlotFromPick(i, 0);
    }
    lbl_80354720[1][0].position = 0;
    lbl_80353B98[1][0].position = 0;
    lbl_803C6724.character[1][0] = lbl_8034E9A0.captains[1];
    lbl_803C6724._4A[1][0] = 1;
    for (i = 1; i < 9; i++) {
        lbl_80354720[1][i].position = i;
        lbl_80353B98[1][i].position = i;
        lbl_803C6724.character[1][i] = 54;
        lbl_803C6724._4A[1][i] = 0;
    }
}

// .text:0x0000B66C size:0x2B4
void TeamRosterPickAwayLineup(void) {
    s32 i;
    s32 r;
    s8 mode;

    TeamRosterUpdateLineupChoices();
    if (lbl_2_bss_3E0[0] != -1) {
        do {
            r = MenuRandRange(1, 2);
        } while (lbl_2_bss_3E0[r] == 0);
        mode = r;
    } else {
        mode = -1;
    }
    if (mode != -1) {
        switch (mode) {
        case 0:
            lbl_2_bss_F468._10[1] = 1;
            break;
        case 1:
            lbl_2_bss_F468._10[1] = 2;
            break;
        }
    } else {
        lbl_2_bss_F468._10[1] = 3;
    }
    TeamRankCharsByChemistry(1);
    for (i = 0; i < 9; i++) {
        TeamRosterFillSlotFromPick(i, 1);
    }
}

// .text:0x0000B508 size:0x164
void TeamRosterClearAwayPicks(void) {
    s32 c;
    s32 i;

    for (c = 0; c < 54; c++) {
        for (i = 1; i < 9; i++) {
            if (lbl_803C6724.character[1][i] == c) {
                lbl_8034E9A0._4757[c] = 0;
                CharSelectSetCellOwner(lbl_8034E9A0.ports[1], c, 0);
                MarkCharVariantGroup(1, c, 0);
            }
        }
    }
    for (i = 1; i < 9; i++) {
        lbl_80354720[1][i].position = i;
        lbl_80353B98[1][i].position = i;
        lbl_803C6724.character[1][i] = 54;
        lbl_803C6724._4A[1][i] = 0;
    }
}

// .text:0x0000B324 size:0x1E4
void TeamRosterInitDefaultRosters(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        lbl_80354720[1][i].rosterIndex = i;
        lbl_80354720[0][i].rosterIndex = i;
        lbl_80353B98[1][i].rosterIndex = i;
        lbl_80353B98[0][i].rosterIndex = i;
        lbl_80354720[1][i].battingSlot = i;
        lbl_80354720[0][i].battingSlot = i;
        lbl_80353B98[1][i].battingSlot = i;
        lbl_80353B98[0][i].battingSlot = i;
        lbl_80354720[1][i].position = i;
        lbl_80354720[0][i].position = i;
        lbl_80353B98[1][i].position = i;
        lbl_80353B98[0][i].position = i;
        lbl_80354720[1][i].present = 1;
        lbl_80354720[0][i].present = 1;
        inMemRoster[0][i].stats.CharID = lbl_8034E9A0.captains[0] + i;
        inMemRoster[1][i].stats.CharID = lbl_8034E9A0.captains[1] + i;
    }
    for (; i < 9; i++) {
        lbl_80354720[1][i].rosterIndex = i;
        lbl_80354720[0][i].rosterIndex = i;
        lbl_80353B98[1][i].rosterIndex = i;
        lbl_80353B98[0][i].rosterIndex = i;
        lbl_80354720[1][i].battingSlot = -1;
        lbl_80354720[0][i].battingSlot = -1;
        lbl_80353B98[1][i].battingSlot = -1;
        lbl_80353B98[0][i].battingSlot = -1;
        lbl_80354720[1][i].position = -1;
        lbl_80354720[0][i].position = -1;
        lbl_80353B98[1][i].position = -1;
        lbl_80353B98[0][i].position = -1;
        lbl_80354720[1][i].present = -1;
        lbl_80354720[0][i].present = -1;
        inMemRoster[0][i].stats.CharID = 0;
        inMemRoster[1][i].stats.CharID = 0;
    }
}

// .text:0x0000AEE8 size:0x43C
void TeamRankCharsByChemistryBoth(void) {
    u8 order[2][54];
    u8 value[54];
    s32 t;
    s32 i;
    s32 j;
    s32 cap;
    u8 max;
    u8 tmpOrder;
    u8 tmpValue;
    s32 row;
    s32 col;

    for (t = 0; t < 2; t++) {
        for (i = 0; i < 54; i++) {
            order[t][i] = i;
        }
    }
    for (t = 0; t < 2; t++) {
        cap = lbl_8034E9A0.captains[t];
        row = cap / 9;
        col = cap % 9;
        for (i = 0; i < 54; i++) {
            value[i] = lbl_8034E9A0.chars[row][col].stats.chemistryById[i];
        }
        for (i = 0; i < 54; i++) {
            max = value[i];
            for (j = i + 1; j < 54; j++) {
                if (max < value[j]) {
                    tmpValue = value[i];
                    max = value[j];
                    tmpOrder = order[t][i];
                    value[i] = value[j];
                    order[t][i] = order[t][j];
                    value[j] = tmpValue;
                    order[t][j] = tmpOrder;
                }
            }
        }
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 54; i++) {
            lbl_8034E9A0._478D[t][i] = order[t][i];
        }
    }
}

// .text:0x0000ABC0 size:0x328
void TeamRankCharsByChemistry(u8 port) {
    u8 order[54];
    u8 value[54];
    s32 i;
    s32 j;
    u8 max;
    u8 tmpOrder;
    u8 tmpValue;
    s32 cap = lbl_8034E9A0.captains[port];
    s32 col = cap % 9;
    s32 row = cap / 9;

    for (i = 0; i < 54; i++) {
        value[i] = lbl_8034E9A0.chars[row][col].stats.chemistryById[i];
        order[i] = i;
    }
    for (i = 0; i < 54; i++) {
        max = value[i];
        for (j = i + 1; j < 54; j++) {
            if (max < value[j]) {
                tmpValue = value[i];
                max = value[j];
                tmpOrder = order[i];
                value[i] = value[j];
                order[i] = order[j];
                value[j] = tmpValue;
                order[j] = tmpOrder;
            }
        }
    }
    for (i = 0; i < 54; i++) {
        lbl_8034E9A0._478D[port][i] = order[i];
    }
}

// .text:0x0000A6E0 size:0x4E0
void TeamRosterUpdateLineupChoices(void) {
    s32 k;
    u8 count = 0;

    if (g_d_GameSettings.GameModeSelected == 5) {
        return;
    }
    if (lbl_2_bss_100B8._2E[0] != 0 && g_d_GameSettings._10 == 0) {
        lbl_2_bss_3E0[1] = TeamPicksOverlap() == 0;
        lbl_2_bss_3E0[2] = TeamPicksOverlap() == 0;
        if (lbl_2_bss_3E0[1] == 0 && lbl_2_bss_3E0[2] == 0) {
            lbl_2_bss_3E0[0] = -1;
        }
        return;
    }
    for (k = 1; k < 3; k++) {
        if (TeamPicksOverlapIgnoringEmpty() == 0) {
            lbl_2_bss_3E0[k - 1] = 1;
        } else {
            lbl_2_bss_3E0[k - 1] = 0;
        }
        if (TeamPicksOverlapIgnoringEmpty() == 0) {
            lbl_2_bss_3E0[k + 1] = 1;
        } else {
            lbl_2_bss_3E0[k + 1] = 0;
        }
    }
    for (k = 0; k < 4; k++) {
        if (lbl_2_bss_3E0[k] == 0) {
            count++;
        }
    }
    if (count == 4) {
        lbl_2_bss_3E0[0] = -1;
    }
}

// .text:0x0000A62C size:0xB4
s32 TeamPicksOverlapIgnoringEmpty(void) {
    s32 i;
    s32 j;
    s32 id;

    for (i = 0; i < 9; i++) {
        id = lbl_803C6724.character[0][i];
        for (j = 0; j < 9; j++) {
            if (id == lbl_803C6724.character[1][j] && id != 0xFF) {
                return 1;
            }
        }
    }
    return 0;
}

// .text:0x0000A50C size:0x120
s32 TeamPicksOverlap(void) {
    s32 i;
    s32 j;
    int id;

    for (i = 0; i < 9; i++) {
        id = lbl_803C6724.character[0][i];
        for (j = 0; j < 9; j++) {
            if (id == lbl_803C6724.character[1][j]) {
                return 1;
            }
        }
    }
    return 0;
}

// .text:0x0000A288 size:0x284
void TeamRosterFindUsableLineups(void) {
    s32 i;
    s32 k;
    s32 j;
    s32 grp;
    s32 other;
    u8 count = 0;
    s32 v;

    for (i = 0; i < 12; i++) {
        if (lbl_80108EC4[i] == lbl_8034E9A0.captains[0]) {
            grp = lbl_8034E9A0._470B[0] = i;
        } else if (lbl_80108EC4[i] == lbl_8034E9A0.captains[1]) {
            lbl_8034E9A0._470B[1] = i;
        }
    }
    other = lbl_8034E9A0.captains[1];
    for (k = 1; k < 3; k++) {
        for (j = 1; j < 9; j++) {
            v = lbl_8034E9A0.lineups[grp][k][j];
            if (v == other && v != 0xFF) {
                lbl_2_bss_3E0[k - 1] = -1;
            }
        }
        if (lbl_2_bss_3E0[k - 1] != -1) {
            lbl_2_bss_3E0[k - 1] = 1;
        } else {
            lbl_2_bss_3E0[k - 1] = 0;
        }
    }
    for (k = 1; k < 3; k++) {
        if (lbl_2_bss_3E0[k] == 0) {
            count++;
        }
    }
    if (count == 2) {
        lbl_2_bss_3E0[0] = -1;
    }
}

// .text:0x0000A1A0 size:0xE8
void fn_2_A1A0(u8 idx, u8 team) {
    s32 i;
    s32 t;
    s32 slot;
    s8 id = 0;

retry:
    if (lbl_8034E9A0._4757[id] != 0) {
        goto retry;
    }
    for (i = 0; i < idx; i++) {
        for (t = 0; t < 2; t++) {
            if (g_d_GameSettings._10 == 0 && lbl_2_bss_100B8._2E[0] != 0) {
                slot = lbl_803C6724.character[t][i];
            } else {
                slot = lbl_803C6724.character[team][i];
            }
            if (slot == id) {
                goto retry;
            }
        }
    }
    lbl_803C6724.character[team][idx] = id;
}

// .text:0x0000A040 size:0x160
void TeamPickCycleCharVariant(s32 group, s32 slot, u8 team, u8 idx) {
    s32 i;
    s32 j;

    if (lbl_80108EDC[group][slot] != -1 && slot < 4) {
        slot++;
        if (slot == 5 || lbl_80108EDC[group][slot] == -1) {
            slot = 0;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 9; j++) {
                if (lbl_803C6724.character[i][j] == lbl_80108EDC[group][slot]) {
                    return;
                }
            }
        }
        lbl_803C6724.character[team][idx] = lbl_80108EDC[group][slot];
    } else {
        lbl_803C6724.character[team][idx] = lbl_80108EDC[group][0];
    }
}

// .text:0x00009F70 size:0xD0
s32 TeamRosterChooseLineupSide(s8 port) {
    s32 ret;
    s32 i;
    s32 j;
    s8 team = lbl_2_bss_F468._2F[port];
    s8 other = lbl_2_bss_F468._2F[port ^ 1];

    switch (lbl_2_bss_F468._10[team]) {
    case 1:
        ret = 2;
        break;
    case 2:
        ret = 1;
        break;
    case 3:
        ret = 1;
        break;
    }
retry:
    for (i = 0; i < 9; i++) {
        u8 id = inMemRoster[other][i].stats.CharID;
        for (j = 0; j < 9; j++) {
            if (id == 0) {
                if (ret == 1 || ret == 2) {
                    return 3;
                }
                ret = 2;
                goto retry;
            }
        }
    }
    return ret;
}

// .text:0x00009ACC size:0x4A4
void TeamRosterCopySavedPlayers(u16 team) {
    s32 i;
    s32 t;
    CharacterStats* dst;
    CharacterStats* src;

    if (g_d_GameSettings._10 == 1) {
        for (i = 0; i < 9; i++) {
            if (lbl_2_bss_100B8._30[team] != 0) {
                src = &lbl_2_bss_E8CC[team][i];
                dst = &inMemRoster[team][i];
                copyRosterEntry(dst, src);
                inMemRoster[team][i].stats.CharID = lbl_8034E9A0.captains[team];
                lbl_80354720[team][i].rosterIndex = lbl_2_bss_DCE8._000[team][i].rosterIndex;
                lbl_80354720[team][i].battingSlot = lbl_2_bss_DCE8._000[team][i].battingSlot;
                lbl_80354720[team][i].position = lbl_2_bss_DCE8._000[team][i].position;
                lbl_80354720[team][i].present = lbl_2_bss_DCE8._000[team][i].present;
            }
        }
    } else {
        for (t = 0; t < 2; t++) {
            for (i = 0; i < 9; i++) {
                if (lbl_2_bss_100B8._30[t] != 0) {
                    src = &lbl_2_bss_E8CC[t][i];
                    dst = &inMemRoster[t][i];
                    copyRosterEntry(dst, src);
                    inMemRoster[t][i].stats.CharID = lbl_8034E9A0.captains[t];
                    lbl_80354720[t][i].rosterIndex = lbl_2_bss_DCE8._000[t][i].rosterIndex;
                    lbl_80354720[t][i].battingSlot = lbl_2_bss_DCE8._000[t][i].battingSlot;
                    lbl_80354720[t][i].position = lbl_2_bss_DCE8._000[t][i].position;
                    lbl_80354720[t][i].present = lbl_2_bss_DCE8._000[t][i].present;
                }
            }
        }
    }
}

// .text:0x000095D8 size:0x4F4
void TeamRosterDebugDrawGrid(void) {
    GameInitVariables* settings;
    s32 j;
    s32 cap;
    u32 color[2];
    s8 chars[54];
    s32 cursor;
    s8 slots[2][9];
    s32 t;
    s32 i;

    if (lbl_803CBBCC->substep < 4) {
        settings = &g_d_GameSettings;
        for (t = 0; t < 2; t++) {
            if (t == 0) {
                cursor = lbl_2_bss_F468._00[t];
            } else {
                cursor = lbl_2_bss_F468._00[t] - 10;
            }
            if (t == 0) {
                color[t] = 0xFF0F;
            } else {
                color[t] = 0xF00F;
            }
            for (i = 0; i < 9; i++) {
                for (j = 0; j < 9; j++) {
                    if (i == lbl_80354720[t][j].battingSlot) {
                        break;
                    }
                }
                if (g_d_GameSettings.GameModeSelected != 5) {
                    cap = lbl_8034E9A0.captains[t];
                } else if (t == 0) {
                    cap = lbl_8034E9A0.captains[t];
                } else {
                    cap = starMissionCompletionTracker.signedOpponentCaptain;
                }
                if (lbl_803C6724.character[t][i] == cap) {
                    color[t] = 0x88FF;
                } else if (i == cursor) {
                    color[t] = 0xFF0F;
                } else {
                    color[t] = 0xFFFF;
                }
            }
        }
        cursor = 5;
        for (t = 0; t < 2; t++) {
            for (j = 0; j < 9; j++) {
                slots[t][j] = -1;
            }
        }
        for (i = 0; i < 54; i++) {
            chars[i] = -1;
        }
        for (i = 0; i < 54; i++) {
            if (i == lbl_2_bss_F410._20[0]) {
                color[0] = 0xFFF;
            } else if (i == lbl_2_bss_F410._20[1]) {
                color[1] = 0xF0FF;
            } else {
                color[0] = 0xFFFF;
                color[1] = 0xFFFF;
            }
            for (t = 0; t < 2; t++) {
                for (j = 0; j < 9; j++) {
                    if (i == lbl_803C6724.character[t][j] && t == 0 && color[0] != 0xFFF) {
                        chars[i] = i;
                        color[0] = 0x88F;
                        slots[t][j] = i;
                    } else if (i == lbl_803C6724.character[t][j] && t != 0 && color[0] != 0xFFF) {
                        chars[i] = i;
                        color[0] = 0x808F;
                        slots[t][j] = i;
                    }
                }
            }
            if (lbl_8034E9A0._4757[i] != 0 && chars[i] == -1) {
                color[0] = 0x888F;
            }
            if (settings->_10 != 1 || i != lbl_2_bss_F410._20[1]) {
                cursor++;
            }
            if (cursor == 26) {
                cursor = 6;
            }
        }
    }
    if ((lbl_803CBBCC->substep >= 2 && lbl_803CBBCC->substep < 4) || lbl_803CBBCC->substep == 9 ||
        lbl_803CBBCC->substep == 19 || lbl_803CBBCC->substep == 4) {
        return;
    }
}

// .text:0x00008CF8 size:0x8E0
void TeamRosterSaveOrRestorePlayers(u16 team) {
    CharacterStats* dst;
    CharacterStats* src;
    s32 t;
    s32 i;

    if (lbl_2_bss_100B8._30[team] != 0) {
        if (g_d_GameSettings._10 != 1) {
            for (t = 0; t < 2; t++) {
                for (i = 0; i < 9; i++) {
                    src = &inMemRoster[t][i];
                    dst = &lbl_2_bss_E8CC[t][i];
                    copyRosterEntry(dst, src);
                    lbl_2_bss_DCE8._000[t][i].rosterIndex = lbl_80354720[t][i].rosterIndex;
                    lbl_2_bss_DCE8._000[t][i].battingSlot = lbl_80354720[t][i].battingSlot;
                    lbl_2_bss_DCE8._000[t][i].position = lbl_80354720[t][i].position;
                    lbl_2_bss_DCE8._000[t][i].present = lbl_80354720[t][i].present;
                    lbl_2_bss_3E4[t][i] = inMemRoster[t][i].stats.CharID;
                }
            }
        } else {
            for (i = 0; i < 9; i++) {
                src = &inMemRoster[team][i];
                dst = &lbl_2_bss_E8CC[team][i];
                copyRosterEntry(dst, src);
                lbl_2_bss_DCE8._000[team][i].rosterIndex = lbl_80354720[team][i].rosterIndex;
                lbl_2_bss_DCE8._000[team][i].battingSlot = lbl_80354720[team][i].battingSlot;
                lbl_2_bss_DCE8._000[team][i].position = lbl_80354720[team][i].position;
                lbl_2_bss_DCE8._000[team][i].present = lbl_80354720[team][i].present;
                lbl_2_bss_3E4[team][i] = inMemRoster[team][i].stats.CharID;
            }
        }
        TeamRosterCopySavedPlayers(team);
    } else if (g_d_GameSettings._10 != 1) {
        for (t = 0; t < 2; t++) {
            for (i = 0; i < 9; i++) {
                src = &lbl_2_bss_E8CC[t][i];
                dst = &inMemRoster[t][i];
                copyRosterEntry(dst, src);
                lbl_80354720[t][i].rosterIndex = lbl_2_bss_DCE8._000[t][i].rosterIndex;
                lbl_80354720[t][i].battingSlot = lbl_2_bss_DCE8._000[t][i].battingSlot;
                lbl_80354720[t][i].position = lbl_2_bss_DCE8._000[t][i].position;
                lbl_80354720[t][i].present = lbl_2_bss_DCE8._000[t][i].present;
                inMemRoster[t][i].stats.CharID = lbl_2_bss_3E4[t][i];
            }
        }
    } else {
        for (i = 0; i < 9; i++) {
            src = &lbl_2_bss_E8CC[team][i];
            dst = &inMemRoster[team][i];
            copyRosterEntry(dst, src);
            lbl_80354720[team][i].rosterIndex = lbl_2_bss_DCE8._000[team][i].rosterIndex;
            lbl_80354720[team][i].battingSlot = lbl_2_bss_DCE8._000[team][i].battingSlot;
            lbl_80354720[team][i].position = lbl_2_bss_DCE8._000[team][i].position;
            lbl_80354720[team][i].present = lbl_2_bss_DCE8._000[team][i].present;
            inMemRoster[team][i].stats.CharID = lbl_2_bss_3E4[team][i];
        }
    }
}

// .text:0x00008940 size:0x3B8
void TeamPicksToRosters(void) {
    CharacterStats* dst;
    CharacterStats* src;
    s32 t;
    s32 i;
    s8 id;
    u16 value;

    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            id = lbl_803C6724.character[t][i];
            src = &lbl_8034E9A0.chars[id / 9][id % 9];
            dst = &inMemRoster[t][i];
            copyRosterEntry(dst, src);
            lbl_80354720[t][i].position = lbl_803C6724.position[t][i];
            if (t == 0 && g_d_GameSettings.GameModeSelected == 5) {
                value = lbl_2_bss_3A8[starMissionCompletionTracker.slots[i].charId];
                dst->stats.FieldingArm = value / 2;
                dst->stats.BattingStance = value % 2;
            }
        }
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            lbl_803C5EA4.lineup[t][i] = lbl_803C6724.character[t][i];
        }
    }
    fn_80066EAC(0);
    fn_80066EAC(1);
}

// .text:0x0000893C size:0x4
void fn_2_893C(void) {}

// .text:0x000087A8 size:0x194
void TeamRosterOptionCursorInput(void) {
    s32 prev = lbl_2_bss_F410._4C;

    if (lbl_803C66B0.active[0] != 0 || lbl_803C66B0.active[1] != 0) {
        return;
    }
    {
        if (lbl_803C77B8[lbl_8034E9A0.ports[0]].repeat & 8) {
            lbl_2_bss_F410._4C--;
            if (lbl_2_bss_F410._4C < 0) {
                lbl_2_bss_F410._4C = 3;
            }
            if (prev != lbl_2_bss_F410._4C) {
                RequestMovie(0, 0x20);
            }
            MenuPlayButtonSE(8);
        } else if (lbl_803C77B8[lbl_8034E9A0.ports[0]].repeat & 4) {
            lbl_2_bss_F410._4C++;
            if (lbl_2_bss_F410._4C == 4) {
                lbl_2_bss_F410._4C = 0;
            }
            if (prev != lbl_2_bss_F410._4C) {
                RequestMovie(0, 0x20);
            }
            MenuPlayButtonSE(4);
        } else if (lbl_803C77B8[lbl_8034E9A0.ports[0]].pressed & 0x200) {
            lbl_2_bss_F468._33 = 2;
            lbl_2_bss_F468._34 = 0;
            lbl_2_bss_F468._35 = 1;
            lbl_803C5EA4._0E = 1;
            RequestMovie(1, 0x1F);
            MenuPlayButtonSE(0x200);
        } else if (lbl_803C77B8[lbl_8034E9A0.ports[0]].pressed & 0x100) {
            gameInitOptions._3 = lbl_803CB8D0[prev];
            RequestMovie(0, 0x21);
            lbl_2_bss_F468._33 = 2;
            lbl_2_bss_F468._34 = 0;
            lbl_2_bss_F468._35 = 0;
            MenuPlayButtonSE(0x100);
        }
    }
}

// .text:0x00008794 size:0x14
s32 fn_2_8794(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        arg1 += 10;
    }
    return arg1;
}

// .text:0x00008780 size:0x14
s32 fn_2_8780(s32 arg0) {
    s32 ret = 9;
    if (arg0 != 0) {
        ret = 19;
    }
    return ret;
}

// .text:0x000086EC size:0x94
void TeamRosterEnter(void) {
    if (g_d_GameSettings.GameModeSelected == 5 && lbl_8037169C._12 == 0) {
        changeSceneQuick(10, lbl_2_data_3CE0[starMissionCompletionTracker._441E]);
    }
    TeamRosterSelectInit();
    TeamRosterInitPicks();
    lbl_2_bss_F468._56 = 0;
    lbl_803CBBCC->substep = 2;
}

// .text:0x00007DDC size:0x910
void TeamRosterSelectInit(void) {
    u8 ports[4];
    s32 k;
    s32 j;
    s32 g;
    s32 i;
    s32 c;
    s16 id;

    if (g_d_GameSettings.GameModeSelected != 5) {
        memset(lbl_8034E9A0._4757, 0, sizeof(lbl_8034E9A0._4757));
    }
    lbl_8034E9A0._48AD = 0;
    lbl_803C66B0.mode = 2;
    memset(ports, 0xFF, sizeof(ports));
    if (lbl_803CBBCC->previousStep == 9) {
        lbl_803C66B0.teamForPort[0] = 0;
        lbl_803C66B0.teamForPort[1] = 1;
    } else {
        if (g_d_GameSettings._10 == 0 && g_d_GameSettings.GameModeSelected != 5) {
            lbl_803C66B0.teamForPort[0] = 1;
        } else {
            lbl_803C66B0.teamForPort[0] = 0;
        }
        lbl_803C66B0.teamForPort[1] = 1;
    }
    memset(ports, 0, sizeof(ports));
    if (g_d_GameSettings._10 == 0) {
        ports[lbl_8034E9A0.ports[0]] = 1;
        if (lbl_8034E9A0.ports[0] == 0) {
            ports[1] = 2;
        } else {
            ports[0] = 2;
        }
    } else {
        ports[lbl_8034E9A0.ports[1]] = 1;
        ports[lbl_8034E9A0.ports[0]] = 1;
    }
    if (g_d_GameSettings.GameModeSelected != 5) {
        CharSelectGridOpen(ports[0], ports[1], ports[2], ports[3], 0, 1);
    } else {
        CharSelectGridOpen(ports[0], ports[1], ports[2], ports[3], 0, 0);
    }
    TeamRosterShowBanner();
    lbl_8034E9A0._472A = 0xFF;
    if (lbl_803CBBCC->previousStep != 11 && g_d_GameSettings.GameModeSelected != 5) {
        lbl_2_bss_F468._00[0] = 10;
        lbl_2_bss_F468._00[1] = 10;
    } else {
        lbl_2_bss_F468._00[0] = 9;
        lbl_2_bss_F468._00[1] = 9;
    }
    if (g_d_GameSettings.GameModeSelected == 5) {
        for (c = 0; c < 54; c++) {
            if (starMissionCompletionTracker.characters[c].recruitmentStatus == 1) {
                lbl_8034E9A0._4757[c] = 0;
                CharSelectSetCellOwner(0, c, 0);
            } else {
                lbl_8034E9A0._4757[c] = 1;
                id = GetCharVariant(c, 0);
                if (id != -1 && starMissionCompletionTracker.characters[id].recruitmentStatus == 1) {
                    CharSelectSetCellOwner(0, c, 0);
                } else {
                    CharSelectSetCellOwner(0, c, 1);
                }
            }
        }
        for (k = 0; k < 9; k++) {
            lbl_8034E9A0._4757[lbl_803C6724.character[0][k]] = 1;
            CharSelectSetCellOwner(0, lbl_803C6724.character[0][k], 1);
            if (MarkCharVariantGroup(0, lbl_803C6724.character[0][k], 2)) {
                for (i = 0; i < 9; i++) {
                    for (g = 0; g < 5; g++) {
                        if (lbl_803C6724.character[0][k] == lbl_80108EDC[i][g]) {
                            for (c = 0; c < 5; c++) {
                                if (lbl_80108EDC[i][c] == -1) {
                                    goto next;
                                }
                                lbl_8034E9A0._4757[lbl_80108EDC[i][c]] = 1;
                            }
                        }
                    }
                }
            }
        next:;
        }
        lbl_2_bss_F468._37[0] = 1;
    } else {
        TeamRosterApplyDisabledCharGroups();
        for (g = 0; g < 2; g++) {
            for (j = 0; j < 9; j++) {
                if (lbl_803C6724.character[g][j] != -1) {
                    lbl_8034E9A0._4757[lbl_803C6724.character[g][j]] = 1;
                    if (g_d_GameSettings._10 == 0 && g != 0) {
                        if (lbl_8034E9A0.ports[0] == 0) {
                            CharSelectSetCellOwner(1, lbl_803C6724.character[g][j], 1);
                        } else {
                            CharSelectSetCellOwner(0, lbl_803C6724.character[g][j], 1);
                        }
                    } else {
                        CharSelectSetCellOwner(lbl_8034E9A0.ports[g], lbl_803C6724.character[g][j], 1);
                    }
                    MarkCharVariantGroup(g, lbl_803C6724.character[g][j], 1);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings._10 == 0 && i != 0) {
            lbl_803C6028._74[lbl_8034E9A0.ports[i]] = 1;
        } else {
            lbl_803C6028._74[lbl_8034E9A0.ports[i]] = 0;
        }
        if (i != 0) {
            lbl_2_bss_F410._20[i] = 9;
        } else {
            lbl_2_bss_F410._20[i] = 0;
        }
        if (lbl_8034E9A0._4757[lbl_2_bss_F410._20[i]] != 0) {
            for (k = 0; k < 32; k++) {
                if (lbl_8034E9A0._4757[lbl_800FDE84[k]] == 0 && lbl_800FDE84[k] != 0xFF) {
                    lbl_2_bss_F410._20[i] = lbl_800FDE84[k];
                    break;
                }
            }
        }
        switch (lbl_8034E9A0.ports[i]) {
        case 0:
            CharSelectSetCursors(1, lbl_2_bss_F410._20[i], -1, -1, -1, 0);
            break;
        case 1:
            CharSelectSetCursors(1, -1, lbl_2_bss_F410._20[i], -1, -1, 0);
            break;
        case 2:
            CharSelectSetCursors(1, -1, -1, lbl_2_bss_F410._20[i], -1, 0);
            break;
        case 3:
            CharSelectSetCursors(1, -1, -1, -1, lbl_2_bss_F410._20[i], 0);
            break;
        }
    }
    if (lbl_803CBBCC->previousStep == 9) {
        RequestMovie(0, 10);
        RequestMovie(1, 10);
    } else if (lbl_803CBBCC->previousStep != 11 && g_d_GameSettings.GameModeSelected == 5) {
        RequestMovie(0, 10);
        RequestMovie(1, 10);
    } else {
        RequestMovie(0, 9);
        RequestMovie(1, 9);
    }
    lbl_803C66B0.mode = 2;
}

// .text:0x00007D44 size:0x98
void TeamRosterResetState(void) {
    if (lbl_803CBBCC->previousStep == 9) {
        memset(&lbl_2_bss_100B8, 0, sizeof(lbl_2_bss_100B8));
    }
    lbl_8034E9A0._4755 = 1;
    lbl_2_bss_100B8._2D = 4;
    MenuModelSetEnabled(0, 0);
    MenuModelSetEnabled(1, 0);
    MenuModelSetEnabled(2, 0);
    MenuModelSetEnabled(3, 0);
}

// .text:0x00007504 size:0x840
void TeamRosterInitPicks(void) {
    s32 free = 0;
    s32 i;
    s32 id;
    s32 t;
    s32 j;
    u8 keep = 0;
    u8 unique;
    s32 cap;

    lbl_803CBD24._2 = 0;
    lbl_803CBD24._3 = 0xFF;
    lbl_2_bss_F468._61[1] = -1;
    lbl_2_bss_F468._61[0] = -1;
    lbl_2_bss_F468._65[1] = 0;
    lbl_2_bss_F468._65[0] = 0;
    if (lbl_803CBBCC->previousStep != 9) {
        if (g_d_GameSettings._10 == 0 && g_d_GameSettings.GameModeSelected != 5) {
            lbl_2_bss_100B8._2E[0] = 1;
            lbl_2_bss_100B8._2E[1] = 1;
        } else {
            lbl_2_bss_100B8._2E[1] = 0;
            lbl_2_bss_100B8._2E[0] = 0;
        }
        if (g_d_GameSettings.GameModeSelected == 5) {
            for (t = 0; t < 2; t++) {
                if (t == 0) {
                    cap = starMissionCompletionTracker._441D;
                    unique = 1;
                    for (i = 1; i < 9; i++) {
                        if (starMissionCompletionTracker.slots[0].position == starMissionCompletionTracker.slots[i].position) {
                            unique = 0;
                        }
                    }
                    keep = unique;
                } else {
                    cap = starMissionCompletionTracker.signedOpponentCaptain;
                }
                for (j = 0; j < 9; j++) {
                    id = lbl_803C6724.character[t][j];
                    if (t == 0 && lbl_803297E0.pause._69 == 0) {
                        lbl_803C6724.position[t][j] = starMissionCompletionTracker.slots[j].position;
                    } else if (t == 0 && keep) {
                        lbl_803C6724.position[t][j] = starMissionCompletionTracker.slots[j].position;
                    } else {
                        lbl_803C6724.position[t][j] = j;
                    }
                    lbl_803C6724.chemistry[t][j] = lbl_8034E9A0.chars[id / 9][id % 9].stats.chemistryById[cap];
                }
            }
            for (i = 0; i < 54; i++) {
                lbl_2_bss_3A8[i] =
                    lbl_8034E9A0.chars[i / 9][i % 9].stats.BattingStance +
                    lbl_8034E9A0.chars[i / 9][i % 9].stats.FieldingArm * 2;
            }
            if (lbl_803CBBCC->previousStep != 11 && lbl_803297E0.pause._69 == 0) {
                for (i = 0; i < 9; i++) {
                    lbl_2_bss_3A8[starMissionCompletionTracker.slots[i].charId] = starMissionCompletionTracker.slots[i]._4;
                }
            }
        }
    } else {
        for (t = 0; t < 2; t++) {
            for (i = 0; i < 9; i++) {
                lbl_803C6724.position[t][i] = i;
                lbl_803C6724._4A[t][i] = 0;
                lbl_803C6724.chemistry[t][i] = 0;
                if (i != 0) {
                    lbl_803C6724.character[t][i] = -1;
                }
            }
        }
    }
    if (g_d_GameSettings.GameModeSelected == 5) {
        for (t = 0; t < 2; t++) {
            TeamComputeNameIndex(t);
        }
    }
    lbl_8034E9A0.setupFlags[2] = 1;
    if (g_d_GameSettings.GameModeSelected == 5) {
        for (i = 0; i < 54; i++) {
            if (lbl_8034E9A0._4757[i] == 0) {
                free++;
            }
        }
        if (free == 0) {
            lbl_2_bss_F468._3F[0] = 1;
            lbl_2_bss_F468._37[0] = 1;
            lbl_2_bss_F468._00[0] = 9;
        } else {
            lbl_2_bss_F468._3F[0] = 0;
        }
    }
}

// .text:0x00006D3C size:0x7C8
void TeamRosterLoadStep(void) {
    if (g_d_GameSettings.GameModeSelected == 5 && lbl_803C5EA4._11 == 0) {
        if (lbl_2_bss_F468._28[4] == 0) {
            if (lbl_2_bss_F468._2D == 0) {
                QueueSoundFileLoad(37, fn_8006285C);
                lbl_2_bss_F468._2D = 1;
                return;
            }
            if (lbl_2_bss_F468._2D == 1) {
                if (lbl_803CC1B8->_10 == 0) {
                    return;
                }
                lbl_803CC1B8->_10 = 0;
                initializeUnknown();
                fn_800B0A5C_insertQueue(LoopSound0Task, 0x1000);
                lbl_2_bss_F468._2D = 0;
            }
        }
        lbl_2_bss_F468._28[4] = 1;
        if (lbl_2_bss_F468._28[0] == 0 && TextLoadMenuTableStep() != 0) {
            return;
        }
        lbl_2_bss_F468._28[0] = 1;
        if (lbl_2_bss_F468._28[1] == 0 && SpaniLoad(lbl_2_data_D14, 6) == 0) {
            return;
        }
        lbl_2_bss_F468._28[1] = 1;
        if (lbl_2_bss_F468._28[2] == 0 && SpaniLoad(lbl_2_data_D24, 9) == 0) {
            return;
        }
        lbl_2_bss_F468._28[2] = 1;
        if (lbl_2_bss_F468._28[3] == 0 && SpaniLoad(lbl_2_data_D44, 15) == 0) {
            return;
        }
        lbl_2_bss_F468._28[3] = 1;
    }
    if (g_d_GameSettings.GameModeSelected == 5 && starMissionCompletionTracker._4445 != 0) {
        starMissionCompletionTracker._4445 = 0;
        lbl_803297E0.pause._69 = 1;
        if (lbl_80361B20[228] != 0) {
            lbl_803297E0.pause._38 = 0;
        } else {
            lbl_803297E0.pause._38 = 1;
        }
        TeamRosterLoadChallengeTeam();
        unsure_FillRosterPositions(1);
    } else if (g_d_GameSettings.GameModeSelected == 5 && starMissionCompletionTracker._4445 == 0) {
        if (starMissionCompletionTracker._441D == 9 && starMissionCompletionTracker._44EF != 0) {
            TeamRosterCpuRandomPicks();
        } else {
            TeamRosterLoadMissionOpponentPicks();
        }
        TeamRosterLoadMissionPlayerPicks();
        lbl_803297E0.pause._69 = 0;
    }
    if (g_d_GameSettings.GameModeSelected == 5) {
        GameSetPlayerPorts();
    }
    PreGamePanelsShow();
    lbl_803CBBCC->substep = 1;
}

// .text:0x00006AF4 size:0x248
void TeamRosterLoadMissionOpponentPicks(void) {
    s32 i;
    u8 grp;
    u8 id;

    for (i = 0; i < 12; i++) {
        if (starMissionCompletionTracker.signedOpponentCaptain == lbl_80108EC4[i]) {
            grp = i;
            break;
        }
    }
    for (i = 0; i < 9; i++) {
        id = lbl_8034E9A0.lineups[grp][0][i];
        lbl_803C6724.character[1][i] = lbl_8034E9A0.chars[(u8)(id / 9)][(u8)(id % 9)].stats.CharID;
        lbl_80354720[1][i].rosterIndex = i;
        lbl_80354720[1][i].position = i;
        lbl_80354720[1][i].battingSlot = i;
        lbl_803C6724._4A[1][i] = 1;
    }
    lbl_8034E9A0.captains[0] = starMissionCompletionTracker._441D;
    lbl_8034E9A0.captains[1] = starMissionCompletionTracker.signedOpponentCaptain;
    for (i = 0; i < 9; i++) {
        if (starMissionCompletionTracker.characters[lbl_803C6724.character[1][i]].recruitmentStatus == 1) {
            lbl_803C6724.character[1][i] = 54;
        }
    }
}

// .text:0x00006884 size:0x270
void TeamRosterLoadMissionPlayerPicks(void) {
    s32 i;
    s32 j;
    u8 id;
    s8 group;

    for (i = 0; i < 9; i++) {
        id = starMissionCompletionTracker.slots[i].charId;
        lbl_803C6724.character[0][i] = id;
        lbl_80354720[0][i].battingSlot = starMissionCompletionTracker.slots[i].battingSlot;
        lbl_80354720[0][i].rosterIndex = i;
        lbl_803C6724._4A[0][i] = 1;
        lbl_80354720[0][i].position = i;
        lbl_8034E9A0._4757[id] = 1;
        group = TeamRosterFindTakenVariantGroup(id);
        if (group != -1) {
            for (j = 0; j < 5; j++) {
                if (lbl_80108EDC[group][j] != -1) {
                    lbl_8034E9A0._4757[lbl_80108EDC[group][j]] = 1;
                }
            }
        }
    }
}

// .text:0x00006784 size:0x100
void TeamRosterCpuRandomPicks(void) {
    s32 i;
    s32 j;
    u8 found;
    u8 id;
    s16 r;

    for (i = 0; i < 9; i++) {
        if (i == 0) {
            lbl_8034E9A0.captains[1] = 0;
            lbl_803C6724.character[1][0] = 0;
            lbl_803C6724._4A[1][0] = 1;
            lbl_8034E9A0._4757[lbl_803C6724.character[1][0]] = 1;
        } else {
            do {
                found = 0;
                r = randRange_FUN_80042bf0(0, 9);
                id = lbl_80109038[r];
                for (j = 0; j < i; j++) {
                    if (lbl_803C6724.character[1][j] == id) {
                        found = 1;
                    }
                }
            } while (found);
            lbl_803C6724.character[1][i] = id;
            lbl_803C6724._4A[1][i] = 1;
            lbl_8034E9A0._4757[id] = 1;
        }
        lbl_80354720[1][i].rosterIndex = i;
        lbl_80354720[1][i].position = i;
        lbl_80354720[1][i].battingSlot = i;
    }
}

// .text:0x00006608 size:0x17C
void TeamRosterSelectUpdate(void) {
    s32 i;

    if (lbl_2_bss_F468._59[0] != 0) {
        BattingOrderPadInput(0);
    } else if (lbl_2_bss_F468._59[1] != 0 && lbl_2_bss_100B8._2E[0] != 0 && g_d_GameSettings._10 == 0) {
        BattingOrderPadInput(0);
    } else {
        TeamRosterPadInput(0);
    }
    if (g_d_GameSettings._10 == 1) {
        if (lbl_2_bss_F468._59[1] != 0) {
            BattingOrderPadInput(1);
        } else {
            TeamRosterPadInput(1);
        }
    }
    if (lbl_2_bss_F468._56 != 0) {
        lbl_803C5EA4._08[1] = 0;
        lbl_803C5EA4._08[0] = 0;
        lbl_2_bss_100B8._30[1] = 0;
        lbl_2_bss_100B8._30[0] = 0;
        if (g_d_GameSettings._10 == 0) {
            lbl_2_bss_F468._00[0] = 9;
            lbl_803C66B0.teamForPort[0] = 0;
        }
        for (i = 0; i < 2; i++) {
            if (lbl_2_bss_F468._59[i] != 0) {
                RequestMovie(i, 0x1B);
                lbl_2_bss_F468._59[i] = 0;
            } else {
                RequestMovie(i, 0xB);
            }
        }
    }
}

// .text:0x00006484 size:0x184
void fn_2_6484(void) {
    switch (lbl_2_bss_F468._33) {
    case 0:
        if (lbl_803C66B0.step[0] != 0 && lbl_803C66B0.step[1] != 0) {
            break;
        }
        if (lbl_2_bss_F468._34 == 0) {
            RequestMovie(0, 0x1E);
            lbl_2_bss_F468._34 = 1;
        }
        lbl_2_bss_F468._33 = 1;
        break;
    case 1:
        if (lbl_803C66B0.step[0] != 0 && lbl_803C66B0.step[1] != 0) {
            break;
        }
        TeamRosterOptionCursorInput();
        break;
    case 2:
        if (lbl_803C66B0.step[0] != 0 && lbl_803C66B0.step[1] != 0) {
            break;
        }
        lbl_8034E9A0._472A = 1;
        if (lbl_2_bss_F468._35 == 0) {
            lbl_2_bss_F468._2E = 0;
            lbl_2_bss_100B4[0] = 1;
            lbl_803CBBCC->substep = 8;
            RequestMovie(0, 0x13);
            RequestMovie(1, 0x13);
        } else {
            RequestMovie(1, 0x12);
            lbl_803CBBCC->substep = 2;
        }
        lbl_2_bss_F468._35 = 0;
        lbl_2_bss_F468._33 = 0;
        break;
    }
}

// .text:0x000061A0 size:0x2E4
void TeamRosterSelectExit(void) {
    s32 i;
    s32 t;
    s32 j;

    if (NoMovieRequested() == 0) {
        return;
    }
    if (lbl_2_bss_F468._2E == 0) {
        if (CharSelectGridClose(0) == 0) {
            lbl_803C66B0.active[1] = 1;
            lbl_803C66B0.active[0] = 1;
            return;
        }
    } else {
        if (CharSelectGridClose(2) == 0) {
            lbl_803C66B0.active[1] = 1;
            lbl_803C66B0.active[0] = 1;
            return;
        }
    }
    if (lbl_2_bss_F468._36 > 0) {
        lbl_2_bss_F468._36--;
        return;
    }
    lbl_803C66B0.active[1] = 0;
    lbl_803C66B0.active[0] = 0;
    if (lbl_2_bss_F468._2E == 0) {
        if (lbl_803297E0.pause._27 != 0) {
            MenuResetModelSystem();
            lbl_8034E9A0._48AD = 1;
            lbl_803C66B0.mode = 0;
            memset(lbl_803C66B0.rows[0].port, 0, sizeof(lbl_803C66B0.rows[0].port));
            lbl_8034E9A0._4755 = 3;
            LoopSound0Stop();
            PopSoundGroupsToBase();
            SpaniUnregister(15);
            SpaniUnregister(18);
            SpaniUnregister(9);
            SpaniUnregister(6);
            lbl_8034E9A0._48AF = 1;
            lbl_8034E9A0._48B1 = 1;
            lbl_8034E978._26 = 1;
            lbl_803297E0.pause._27 = 0;
            MenuSetState_menus(4);
        } else {
            for (i = 0; i < 5; i++) {
                lbl_2_bss_F468._28[i] = 0;
            }
            TeamPicksToRosters();
            TeamRankCharsByChemistryBoth();
            lbl_803C66B0.mode = 0;
            memset(lbl_803C66B0.rows[0].port, 0, sizeof(lbl_803C66B0.rows[0].port));
            lbl_8034E9A0._48B1 = 1;
            MenuSetState_menus(11);
            for (i = 1; i < 9; i++) {
                fn_80021AC0(0, i);
                fn_80021AC0(1, i);
            }
        }
    } else {
        if (lbl_8034E978._24 != 0) {
            return;
        }
        lbl_2_bss_F468._41[1] = 0;
        lbl_2_bss_F468._41[0] = 0;
        lbl_2_bss_F468._37[1] = 0;
        lbl_2_bss_F468._37[0] = 0;
        for (t = 0; t < 2; t++) {
            for (j = 0; j < 9; j++) {
                lbl_803C6724._4A[t][j] = 0;
            }
        }
        MenuSetState_menus(9);
        lbl_803CBBCC->previousSubstep = 0;
    }
    HeapSetLow(lbl_8034E9A0._46E8);
    lbl_8034E9A0._4755 = 3;
    lbl_8034E9A0._472A = 0;
    lbl_8034E9A0._48AD = 1;
}

// .text:0x00006138 size:0x68
void TeamRosterRequestExit(void) {
    RequestMovie(0, 0x13);
    RequestMovie(1, 0x13);
    lbl_2_bss_F468._4F = 0;
    lbl_2_bss_F468._2E = 0;
    lbl_2_bss_100B4[0] = 1;
    lbl_803CBBCC->substep = 8;
}

// .text:0x000060D4 size:0x64
s32 TeamRosterGetCaptain(u8 port) {
    if (g_d_GameSettings.GameModeSelected != 5) {
        return lbl_8034E9A0.captains[port];
    }
    if (port != 0) {
        return lbl_8034E9A0.captains[port];
    }
    return lbl_8034E9A0.captains[port];
}

// .text:0x00006098 size:0x3C
void TeamRosterJumpToDone(u8 port) {
    lbl_2_bss_F468._00[port] = 9;
    RequestMovie(port, 0x17);
}

// .text:0x00005F80 size:0x118
void TeamRostersToPicks(void) {
    s32 t;
    s32 i;
    s32 j;

    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            for (j = 0; j < 9; j++) {
                if (lbl_80354720[t][i].position == lbl_80354720[t][j].position) {
                    lbl_803C6724.character[t][i] = inMemRoster[t][j].stats.CharID;
                }
            }
            lbl_803C6724.position[t][i] = i;
        }
    }
}

// .text:0x000057F0 size:0x790
void TeamRosterSlotCursorInput(u8 port, u16 held, u16 trg, u16 rep) {
    lbl_2_bss_F468._08[port] = lbl_2_bss_F468._00[port];
    if ((rep & 8) || (trg & 8)) {
        if (lbl_2_bss_F468._00[port] == 9) {
            lbl_2_bss_F468._00[port] = 2;
            RequestMovie(port, 14);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (lbl_2_bss_F468._00[port] == 10) {
            if (lbl_2_bss_F468._37[port] != 0) {
                lbl_2_bss_F468._00[port] = 9;
                RequestMovie(port, 24);
            } else {
                lbl_2_bss_F468._00[port] = 2;
                RequestMovie(port, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            switch (lbl_2_bss_F468._00[port]) {
            case 0:
                lbl_2_bss_F468._00[port] = 5;
                break;
            case 1:
                lbl_2_bss_F468._00[port] = 0;
                break;
            case 2:
                lbl_2_bss_F468._00[port] = 8;
                break;
            case 3:
                lbl_2_bss_F468._00[port] = 7;
                break;
            case 4:
                lbl_2_bss_F468._00[port] = 6;
                break;
            case 5:
                lbl_2_bss_F468._00[port] = 7;
                break;
            case 6:
                lbl_2_bss_F468._00[port] = 4;
                break;
            case 8:
                if (g_d_GameSettings.GameModeSelected != 5) {
                    lbl_2_bss_F468._00[port] = 10;
                } else if (lbl_2_bss_F468._37[port] != 0) {
                    lbl_2_bss_F468._00[port] = 9;
                } else {
                    lbl_2_bss_F468._00[port] = 2;
                }
                break;
            case 7:
                lbl_2_bss_F468._00[port] = 1;
                break;
            }
            if (lbl_2_bss_F468._08[port] != lbl_2_bss_F468._00[port]) {
                RequestMovie(port, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if ((rep & 4) || (trg & 4)) {
        if (lbl_2_bss_F468._00[port] == 9) {
            if (g_d_GameSettings.GameModeSelected != 5) {
                lbl_2_bss_F468._00[port] = 10;
                RequestMovie(port, 24);
            } else {
                lbl_2_bss_F468._00[port] = 8;
                RequestMovie(port, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (lbl_2_bss_F468._00[port] == 10) {
            lbl_2_bss_F468._00[port] = 8;
            RequestMovie(port, 14);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            switch (lbl_2_bss_F468._00[port]) {
            case 0:
                lbl_2_bss_F468._00[port] = 1;
                break;
            case 2:
                if (g_d_GameSettings.GameModeSelected != 5) {
                    if (lbl_2_bss_F468._37[port] != 0) {
                        lbl_2_bss_F468._00[port] = 9;
                    } else {
                        lbl_2_bss_F468._00[port] = 10;
                    }
                } else if (lbl_2_bss_F468._37[port] != 0) {
                    lbl_2_bss_F468._00[port] = 9;
                } else {
                    lbl_2_bss_F468._00[port] = 8;
                }
                break;
            case 4:
                lbl_2_bss_F468._00[port] = 6;
                break;
            case 3:
                lbl_2_bss_F468._00[port] = 0;
                break;
            case 5:
                lbl_2_bss_F468._00[port] = 0;
                break;
            case 7:
                lbl_2_bss_F468._00[port] = 5;
                break;
            case 6:
                lbl_2_bss_F468._00[port] = 4;
                break;
            case 8:
                lbl_2_bss_F468._00[port] = 2;
                break;
            case 1:
                lbl_2_bss_F468._00[port] = 7;
                break;
            }
            if (lbl_2_bss_F468._08[port] != lbl_2_bss_F468._00[port]) {
                RequestMovie(port, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if ((rep & 1) || (trg & 1)) {
        if (lbl_2_bss_F468._00[port] == 9) {
            lbl_2_bss_F468._00[port] = 0;
            RequestMovie(port, 14);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (lbl_2_bss_F468._00[port] == 10) {
            lbl_2_bss_F468._00[port] = 1;
            RequestMovie(port, 14);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            switch (lbl_2_bss_F468._00[port]) {
            case 0:
                lbl_2_bss_F468._00[port] = 4;
                break;
            case 1:
                if (g_d_GameSettings.GameModeSelected != 5) {
                    lbl_2_bss_F468._00[port] = 10;
                } else if (lbl_2_bss_F468._37[port] == 0) {
                    return;
                } else {
                    lbl_2_bss_F468._00[port] = 9;
                }
                break;
            case 2:
                lbl_2_bss_F468._00[port] = 3;
                break;
            case 3:
                lbl_2_bss_F468._00[port] = 5;
                break;
            case 7:
                lbl_2_bss_F468._00[port] = 6;
                break;
            case 8:
                lbl_2_bss_F468._00[port] = 7;
                break;
            case 4:
                lbl_2_bss_F468._00[port] = 2;
                break;
            case 10:
                lbl_2_bss_F468._00[port] = 1;
                break;
            case 5:
                lbl_2_bss_F468._00[port] = 4;
                break;
            case 6:
                lbl_2_bss_F468._00[port] = 8;
                break;
            }
            if (lbl_2_bss_F468._08[port] != lbl_2_bss_F468._00[port]) {
                RequestMovie(port, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if ((rep & 2) || (trg & 2)) {
        if (lbl_2_bss_F468._00[port] == 9) {
            lbl_2_bss_F468._00[port] = 0;
            RequestMovie(port, 14);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (lbl_2_bss_F468._00[port] == 10) {
            if (lbl_2_bss_F468._37[port] != 0) {
                lbl_2_bss_F468._00[port] = 9;
                RequestMovie(port, 24);
            } else {
                lbl_2_bss_F468._00[port] = 1;
                RequestMovie(port, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            switch (lbl_2_bss_F468._00[port]) {
            case 0:
                if (lbl_2_bss_F468._37[port] != 0) {
                    lbl_2_bss_F468._00[port] = 9;
                    RequestMovie(port, 24);
                } else {
                    lbl_2_bss_F468._00[port] = 2;
                    RequestMovie(port, 14);
                }
                break;
            case 1:
                if (g_d_GameSettings.GameModeSelected != 5) {
                    lbl_2_bss_F468._00[port] = 10;
                } else if (lbl_2_bss_F468._37[port] == 0) {
                    return;
                } else {
                    lbl_2_bss_F468._00[port] = 9;
                }
                break;
            case 4:
                lbl_2_bss_F468._00[port] = 5;
                break;
            case 5:
                lbl_2_bss_F468._00[port] = 3;
                break;
            case 6:
                lbl_2_bss_F468._00[port] = 7;
                break;
            case 7:
                lbl_2_bss_F468._00[port] = 8;
                break;
            case 2:
                lbl_2_bss_F468._00[port] = 4;
                break;
            case 8:
                lbl_2_bss_F468._00[port] = 6;
                break;
            case 3:
                lbl_2_bss_F468._00[port] = 2;
                break;
            }
            if (lbl_2_bss_F468._08[port] != lbl_2_bss_F468._00[port]) {
                RequestMovie(port, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    }
}

// .text:0x000057E8 size:0x8
s32 fn_2_57E8(s32 arg0, s32 arg1) {
    return (s8)arg1;
}

// .text:0x00005444 size:0x3A4
void TeamRosterConfirmPicks(u8 port) {
    s32 i;

    lbl_2_bss_F468._3D[port] = 0;
    if (g_d_GameSettings.GameModeSelected == 5) {
        for (i = 0; i < 9; i++) {
            starMissionCompletionTracker.slots[i].charId =
                inMemRoster[0][i].stats.CharID = lbl_803C6724.character[0][i];
            starMissionCompletionTracker.slots[i].battingSlot = i;
            starMissionCompletionTracker.slots[i].position = lbl_80354720[0][i].position = lbl_803C6724.position[0][i];
        }
        RequestMovie(0, 0x13);
        RequestMovie(1, 0x13);
        lbl_2_bss_F468._2E = 0;
        lbl_2_bss_100B4[0] = 1;
        lbl_803CBBCC->substep = 8;
    } else if (g_d_GameSettings._10 == 0 && lbl_2_bss_100B8._2E[0] != 0) {
        RequestMovie(1, 0x11);
        lbl_8034E9A0._472A = 0xFF;
        lbl_2_bss_F468._36 = 30;
        lbl_803CBBCC->substep = 3;
    } else if (g_d_GameSettings._10 == 0) {
        fn_2_52CC();
        RequestMovie(0, 0x11);
    } else if (g_d_GameSettings._10 == 1) {
        lbl_2_bss_100B8._2E[port] = 1;
        RequestMovie(port, 0x11);
        if (lbl_2_bss_100B8._2E[0] != 0 && lbl_2_bss_100B8._2E[1] != 0) {
            lbl_2_bss_F468._4F = 1;
            lbl_2_bss_F468._36 = 30;
            lbl_803CBBCC->substep = 7;
        }
    }
}

// .text:0x000052CC size:0x178
void fn_2_52CC(void) {
    s32 i;

    lbl_2_bss_100B8._2E[0] = 1;
    lbl_803C66B0.teamForPort[0] = 1;
    lbl_2_bss_F468._00[lbl_803C66B0.teamForPort[0]] = 10;
    lbl_803C5EA4._0E = 1;
    if (lbl_8034E9A0._4757[lbl_2_bss_F410._20[1]] != 0) {
        for (i = 0; i < 32; i++) {
            if (lbl_8034E9A0._4757[lbl_800FDE84[i]] == 0) {
                lbl_2_bss_F410._20[1] = lbl_800FDE84[i];
                break;
            }
        }
    }
    switch (lbl_8034E9A0.ports[1]) {
    case 0:
        CharSelectSetCursors(1, lbl_2_bss_F410._20[1], -1, -1, -1, 0);
        break;
    case 1:
        CharSelectSetCursors(1, -1, lbl_2_bss_F410._20[1], -1, -1, 0);
        break;
    case 2:
        CharSelectSetCursors(1, -1, -1, lbl_2_bss_F410._20[1], -1, 0);
        break;
    case 3:
        CharSelectSetCursors(1, -1, -1, -1, lbl_2_bss_F410._20[1], 0);
        break;
    }
}

// .text:0x00005184 size:0x148
void TeamRosterClearPicks(u8 port) {
    s32 i;

    lbl_2_bss_F468._3D[port] = 0;
    if (g_d_GameSettings.GameModeSelected == 5) {
        return;
    }
    if (lbl_2_bss_F468._37[port] == 0) {
        TeamRosterAutoFill(port);
        lbl_2_bss_F468._00[port] = 9;
        return;
    }
    for (i = 0; i < 9; i++) {
        if (lbl_8034E9A0.captains[port] != lbl_803C6724.character[port][i]) {
            lbl_8034E9A0._4757[lbl_803C6724.character[port][i]] = 0;
            CharSelectSetCellOwner(lbl_8034E9A0.ports[port], lbl_803C6724.character[port][i], 0);
            MarkCharVariantGroup(port, lbl_803C6724.character[port][i], 0);
            lbl_803C6724.character[port][i] = -1;
            lbl_803C6724._4A[port][i] = 0;
            lbl_803C6724.chemistry[port][i] = 0;
        }
    }
    lbl_2_bss_F468._37[port] = 0;
    lbl_2_bss_F468._43[port] = 1;
    RequestMovie(port, 25);
}

// .text:0x00004970 size:0x814
void TeamRosterRemoveChar(u8 port, s32 id) {
    s32 i;
    s32 g;
    s32 j;
    s32 k;
    s32 slot;
    s32 cursor;
    s8 cur;
    u8 inUse = 0;
    s8 group = 0;

    cursor = lbl_2_bss_F468._00[port];
    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.position[port][i] == cursor) {
            slot = i;
        }
    }
    cur = lbl_803C6724.character[port][slot];
    if (cur == id) {
        lbl_2_bss_F468._00[port]--;
        if (lbl_2_bss_F468._00[port] < 0) {
            lbl_2_bss_F468._00[port] = 8;
        }
    } else {
        if (lbl_2_bss_F468._37[port] == 0 && lbl_2_bss_F468._3D[port] == 0) {
            lbl_2_bss_F468._08[port] = cursor;
            lbl_2_bss_F468._00[port]--;
            if (lbl_2_bss_F468._00[port] < 0) {
                lbl_2_bss_F468._00[port] = 8;
            }
            if (cur != -1 && cur != 54) {
            TeamRosterClaimSlotChar(slot, port);
            if (g_d_GameSettings.GameModeSelected != 5) {
                CharSelectSetCellOwner(port, lbl_803C6724.character[port][slot], 0);
                MarkCharVariantGroup(port, lbl_803C6724.character[port][slot], 0);
                lbl_8034E9A0._4757[lbl_803C6724.character[port][slot]] = 0;
            } else if (MarkCharVariantGroup(port, lbl_803C6724.character[port][slot], 2)) {
                for (g = 0; g < 9; g++) {
                    for (j = 0; j < 5; j++) {
                        if (lbl_803C6724.character[port][slot] == lbl_80108EDC[g][j]) {
                            group = g;
                            goto found;
                        }
                    }
                }
            found:
                for (k = 0; k < 9; k++) {
                    for (j = 0; j < 5; j++) {
                        if (lbl_803C6724.character[port][k] == lbl_80108EDC[group][j] && lbl_80108EDC[group][j] != -1 &&
                            lbl_803C6724.character[port][k] != lbl_803C6724.character[port][slot]) {
                            inUse = 1;
                        }
                    }
                }
                if (!inUse) {
                    CharSelectSetCellOwner(port, GetCharVariant(lbl_803C6724.character[port][slot], 0), 0);
                    lbl_8034E9A0._4757[GetCharVariant(lbl_803C6724.character[port][slot], 0)] = 0;
                }
            } else {
                CharSelectSetCellOwner(port, lbl_803C6724.character[port][slot], 0);
                lbl_8034E9A0._4757[lbl_803C6724.character[port][slot]] = 0;
            }
                lbl_803C6724.chemistry[port][slot] = 0;
                lbl_803C6724.character[port][slot] = -1;
                lbl_803C6724._4A[port][slot] = 0;
            }
        } else {
        TeamRosterClaimSlotChar(slot, port);
        if (g_d_GameSettings.GameModeSelected != 5) {
            CharSelectSetCellOwner(port, lbl_803C6724.character[port][slot], 0);
            MarkCharVariantGroup(port, lbl_803C6724.character[port][slot], 0);
            lbl_8034E9A0._4757[lbl_803C6724.character[port][slot]] = 0;
        } else if (MarkCharVariantGroup(port, lbl_803C6724.character[port][slot], 2)) {
            for (g = 0; g < 9; g++) {
                for (j = 0; j < 5; j++) {
                    if (lbl_803C6724.character[port][slot] == lbl_80108EDC[g][j]) {
                        group = g;
                        goto found2;
                    }
                }
            }
        found2:
            for (k = 0; k < 9; k++) {
                for (j = 0; j < 5; j++) {
                    if (lbl_803C6724.character[port][k] == lbl_80108EDC[group][j] && lbl_80108EDC[group][j] != -1 &&
                        lbl_803C6724.character[port][k] != lbl_803C6724.character[port][slot]) {
                        inUse = 1;
                    }
                }
            }
            if (!inUse) {
                CharSelectSetCellOwner(port, GetCharVariant(lbl_803C6724.character[port][slot], 0), 0);
                lbl_8034E9A0._4757[GetCharVariant(lbl_803C6724.character[port][slot], 0)] = 0;
            }
        } else {
            CharSelectSetCellOwner(port, lbl_803C6724.character[port][slot], 0);
            lbl_8034E9A0._4757[lbl_803C6724.character[port][slot]] = 0;
        }
            lbl_803C6724.chemistry[port][slot] = 0;
            lbl_2_bss_F468._3D[port] = 0;
            lbl_803C6724.character[port][slot] = -1;
            lbl_803C6724._4A[port][slot] = 0;
        }
        lbl_2_bss_F468._37[port] = 0;
    }
    RequestMovie(port, 16);
}

// .text:0x00003624 size:0x134C
void BattingOrderPadInput(u8 port) {
    u16 pad[3];
    s32 team = lbl_803C66B0.teamForPort[port];
    s32 curSlot;
    s32 cur;
    s32 prevSlot;
    s32 prev;
    s8 id;
    s32 i;
    s32 j;
    s8 slot;
    s8 cursor;

    memset(pad, 0, sizeof(pad));
    if (lbl_803C66B0.step[team] != 0) {
        return;
    }
    pad[0] = lbl_8034E9A0.pads[port].held;
    pad[1] = lbl_8034E9A0.pads[port].pressed;
    pad[2] = lbl_8034E9A0.pads[port].repeat;
    if (pad[2] & 8) {
        if (lbl_2_bss_F468._45[team] != 0) {
            return;
        }
        if (lbl_2_bss_F468._00[team] == 9) {
            lbl_2_bss_F468._00[team] = 2;
            RequestMovie(team, 14);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (lbl_2_bss_F468._00[team] == 10) {
            if (lbl_2_bss_F468._37[team] != 0) {
                lbl_2_bss_F468._00[team] = 9;
                RequestMovie(team, 24);
            } else {
                lbl_2_bss_F468._00[team] = 2;
                RequestMovie(team, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            lbl_2_bss_F468._08[team] = lbl_2_bss_F468._00[team];
            switch (lbl_2_bss_F468._00[team]) {
            case 0:
                lbl_2_bss_F468._00[team] = 5;
                break;
            case 1:
                lbl_2_bss_F468._00[team] = 0;
                break;
            case 2:
                lbl_2_bss_F468._00[team] = 8;
                break;
            case 3:
                lbl_2_bss_F468._00[team] = 7;
                break;
            case 4:
                lbl_2_bss_F468._00[team] = 6;
                break;
            case 5:
                lbl_2_bss_F468._00[team] = 7;
                break;
            case 6:
                lbl_2_bss_F468._00[team] = 4;
                break;
            case 8:
                if (lbl_2_bss_F468._37[team] != 0 && lbl_2_bss_F468._5F[team] == 0) {
                    lbl_2_bss_F468._00[team] = 9;
                } else {
                    lbl_2_bss_F468._00[team] = 2;
                }
                break;
            case 7:
                lbl_2_bss_F468._00[team] = 1;
                break;
            }
            if (lbl_2_bss_F468._08[team] != lbl_2_bss_F468._00[team]) {
                RequestMovie(team, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad[2] & 4) {
        if (lbl_2_bss_F468._45[team] != 0) {
            return;
        }
        if (lbl_2_bss_F468._00[team] == 9) {
            lbl_2_bss_F468._00[team] = 8;
            RequestMovie(team, 14);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            lbl_2_bss_F468._08[team] = lbl_2_bss_F468._00[team];
            switch (lbl_2_bss_F468._00[team]) {
            case 0:
                lbl_2_bss_F468._00[team] = 1;
                break;
            case 2:
                if (lbl_2_bss_F468._37[team] != 0 && lbl_2_bss_F468._5F[team] == 0) {
                    lbl_2_bss_F468._00[team] = 9;
                } else {
                    lbl_2_bss_F468._00[team] = 8;
                }
                break;
            case 4:
                lbl_2_bss_F468._00[team] = 6;
                break;
            case 3:
                lbl_2_bss_F468._00[team] = 0;
                break;
            case 5:
                lbl_2_bss_F468._00[team] = 0;
                break;
            case 7:
                lbl_2_bss_F468._00[team] = 5;
                break;
            case 6:
                lbl_2_bss_F468._00[team] = 4;
                break;
            case 8:
                lbl_2_bss_F468._00[team] = 2;
                break;
            case 1:
                lbl_2_bss_F468._00[team] = 7;
                break;
            }
            if (lbl_2_bss_F468._08[team] != lbl_2_bss_F468._00[team]) {
                RequestMovie(team, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad[2] & 1) {
        if (lbl_2_bss_F468._45[team] != 0) {
            if (lbl_2_bss_F468._47[team] == 1) {
                lbl_2_bss_F468._47[team] = 0;
                lbl_2_bss_F468._49[team] = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        } else if (lbl_2_bss_F468._00[team] == 9) {
            lbl_2_bss_F468._00[team] = 0;
            RequestMovie(team, 14);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            lbl_2_bss_F468._08[team] = lbl_2_bss_F468._00[team];
            switch (lbl_2_bss_F468._00[team]) {
            case 0:
                lbl_2_bss_F468._00[team] = 4;
                break;
            case 1:
                if (lbl_2_bss_F468._37[team] == 0) {
                    return;
                } else if (lbl_2_bss_F468._5F[team] != 0) {
                    return;
                } else {
                    lbl_2_bss_F468._00[team] = 9;
                }
                break;
            case 2:
                lbl_2_bss_F468._00[team] = 3;
                break;
            case 3:
                lbl_2_bss_F468._00[team] = 5;
                break;
            case 7:
                lbl_2_bss_F468._00[team] = 6;
                break;
            case 8:
                lbl_2_bss_F468._00[team] = 7;
                break;
            case 4:
                lbl_2_bss_F468._00[team] = 2;
                break;
            case 10:
                lbl_2_bss_F468._00[team] = 1;
                break;
            case 5:
                lbl_2_bss_F468._00[team] = 4;
                break;
            case 6:
                lbl_2_bss_F468._00[team] = 8;
                break;
            }
            if (lbl_2_bss_F468._08[team] != lbl_2_bss_F468._00[team]) {
                RequestMovie(team, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad[2] & 2) {
        if (lbl_2_bss_F468._45[team] != 0) {
            if (lbl_2_bss_F468._47[team] == 0) {
                lbl_2_bss_F468._47[team] = 1;
                lbl_2_bss_F468._49[team] = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        } else if (lbl_2_bss_F468._00[team] == 9) {
            lbl_2_bss_F468._00[team] = 0;
            RequestMovie(team, 14);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            lbl_2_bss_F468._08[team] = lbl_2_bss_F468._00[team];
            switch (lbl_2_bss_F468._00[team]) {
            case 0:
                if (lbl_2_bss_F468._37[team] != 0 && lbl_2_bss_F468._5F[team] == 0) {
                    lbl_2_bss_F468._00[team] = 9;
                    RequestMovie(team, 24);
                } else {
                    lbl_2_bss_F468._00[team] = 2;
                    RequestMovie(team, 14);
                }
                break;
            case 1:
                if (lbl_2_bss_F468._37[team] == 0) {
                    return;
                } else if (lbl_2_bss_F468._5F[team] != 0) {
                    return;
                } else {
                    lbl_2_bss_F468._00[team] = 9;
                }
                break;
            case 4:
                lbl_2_bss_F468._00[team] = 5;
                break;
            case 5:
                lbl_2_bss_F468._00[team] = 3;
                break;
            case 6:
                lbl_2_bss_F468._00[team] = 7;
                break;
            case 7:
                lbl_2_bss_F468._00[team] = 8;
                break;
            case 2:
                lbl_2_bss_F468._00[team] = 4;
                break;
            case 8:
                lbl_2_bss_F468._00[team] = 6;
                break;
            case 3:
                lbl_2_bss_F468._00[team] = 2;
                break;
            }
            if (lbl_2_bss_F468._08[team] != lbl_2_bss_F468._00[team]) {
                RequestMovie(team, 14);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad[1] & 0x100) {
        if (TeamSelectClosePopup(team)) {
            return;
        }
        if (lbl_2_bss_F468._00[team] == 9) {
            lbl_2_bss_F468._59[team] = 0;
            lbl_2_bss_F468._61[team] = -1;
            lbl_2_bss_F468._65[team] = 1;
            if (g_d_GameSettings.GameModeSelected == 5) {
                for (i = 0; i < 9; i++) {
                    starMissionCompletionTracker.slots[i].charId =
                        inMemRoster[0][i].stats.CharID = lbl_803C6724.character[0][i];
                    starMissionCompletionTracker.slots[i].battingSlot = i;
                    starMissionCompletionTracker.slots[i].position = lbl_80354720[0][i].position = lbl_803C6724.position[0][i];
                }
                lbl_2_bss_F468._2E = 0;
                lbl_2_bss_100B4[0] = 1;
                lbl_803CBBCC->substep = 8;
            } else if (g_d_GameSettings._10 == 0) {
                if (team != 0) {
                    lbl_2_bss_F468._36 = 30;
                    lbl_803CBBCC->substep = 3;
                } else {
                    fn_2_52CC();
                }
            } else {
                lbl_2_bss_100B8._2E[team] = 1;
                if (lbl_2_bss_100B8._2E[0] != 0 && lbl_2_bss_100B8._2E[1] != 0) {
                    lbl_2_bss_F468._4F = 1;
                    lbl_2_bss_F468._36 = 30;
                    lbl_803CBBCC->substep = 7;
                }
            }
            RequestMovie(team, 27);
        } else if (lbl_2_bss_F468._5F[team] == 0) {
            lbl_2_bss_F468._61[team] = lbl_2_bss_F468._00[team];
            RequestMovie(team, 28);
        } else {
            for (i = 0; i < 9; i++) {
                if (lbl_803C6724.position[team][i] == lbl_2_bss_F468._61[team]) {
                    prevSlot = i;
                    prev = lbl_2_bss_F468._61[team];
                }
                if (lbl_803C6724.position[team][i] == lbl_2_bss_F468._00[team]) {
                    curSlot = i;
                    cur = lbl_2_bss_F468._00[team];
                }
            }
            lbl_803C6724.position[team][prevSlot] = cur;
            lbl_803C6724.position[team][curSlot] = prev;
            RequestMovie(team, 28);
        }
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
    } else if (pad[1] & 0x200) {
        if (TeamSelectClosePopup(team)) {
            return;
        }
        if (lbl_2_bss_F468._5F[team] != 0) {
            RequestMovie(team, 29);
        }
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
    } else if (pad[1] & 0x20) {
        if (TeamSelectClosePopup(team)) {
            return;
        }
        if (lbl_2_bss_F468._5F[team] != 0) {
            lbl_2_bss_F468._5F[team] = 0;
        }
        RequestMovie(team, 27);
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        lbl_2_bss_F468._59[team] = 0;
    } else if (pad[1] & 0x40) {
        if (TeamSelectClosePopup(team)) {
            return;
        }
        if (g_d_GameSettings.GameModeSelected == 5) {
            return;
        }
        cursor = lbl_2_bss_F468._00[team];
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[team][i] == cursor) {
                slot = i;
                break;
            }
        }
        id = lbl_803C6724.character[team][slot];
        if (id == -1 || id == 54) {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            return;
        }
        if (lbl_2_bss_F468._00[team] != 9) {
            lbl_2_bss_F468._50[team] = 0;
            for (i = 0; i < 9; i++) {
                for (j = 0; j < 5; j++) {
                    if (id == lbl_80108EDC[i][j]) {
                        lbl_2_bss_F468._50[team] = 1;
                        goto found;
                    }
                }
            }
        found:
            if (lbl_2_bss_F468._50[team] == 0) {
                return;
            }
            TeamPickCycleCharVariant(i, j, team, slot);
            TeamRosterClaimSlotChar(slot, team);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        }
    } else if (pad[1] & 0x10) {
        if (TeamSelectClosePopup(team)) {
            return;
        }
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[team][i] == lbl_2_bss_F468._00[team]) {
                slot = i;
                break;
            }
        }
        if (lbl_2_bss_F468._00[team] != 9 && lbl_803C6724.character[team][slot] != -1 &&
            lbl_803C6724.character[team][slot] != 54 && lbl_2_bss_F468._41[team] == 0) {
            lbl_2_bss_F468._45[team] = 1;
            lbl_2_bss_F468._4B[team] = 1;
            lbl_2_bss_F468._47[team] = 0;
            sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
        }
    }
}

// .text:0x000035D0 size:0x54
u8 TeamSelectClosePopup(u8 port) {
    if (lbl_2_bss_F468._45[port] != 0) {
        lbl_2_bss_F468._45[port] = 0;
        sndFXRelated(0x200);
        return 1;
    }
    return 0;
}

// .text:0x0000348C size:0x144
void TeamRosterApplyDisabledCharGroups(void) {
    s32 i;
    s32 j;
    s32 locked;

    for (i = 0; i < 6; i++) {
        locked = g_d_GameSettings.characterSetUnlocked[i] == 0;
        for (j = 0; j < 54; j++) {
            if (lbl_803CB748[i] == lbl_800E8558[j].set) {
                lbl_8034E9A0._4757[j] = locked;
            }
        }
    }
}

// .text:0x000033BC size:0xD0
s32 fn_2_33BC(void) {
    s32 ret = 1;
    s32 i;

    for (i = 1; i < 9; i++) {
        if (starMissionCompletionTracker.slots[0].position == starMissionCompletionTracker.slots[i].position) {
            ret = 0;
        }
    }
    return ret;
}

// .text:0x0000323C size:0x180
// The dead stores in case 4 stand in for code the original compiled to nothing;
// without them MWCC inlines this function into TeamRosterSelectStep, where the target calls it.
void TeamRosterQuitPrompt(void) {
    s32 result;

    switch (lbl_2_bss_3A0) {
    case 0:
        fn_800B0A5C_insertQueue(MessageWindowCreate, 0x3000);
        lbl_2_bss_3A0++;
        break;
    case 1:
        result = MessageWindowPollYesNo(lbl_8034E9A0.pads[lbl_803CBD24._4].pressed);
        switch (result) {
        case 0:
            break;
        case 1:
            MessageWindowRequestClose();
            break;
        case 3:
            GameRostersFinalize(10, 1, 1);
            lbl_803CBD24._4 = 0;
            RequestMovie(0, 0x13);
            RequestMovie(1, 0x13);
            changeScene(15, 6);
            lbl_2_bss_3A0 = 0;
            lbl_2_bss_F468._2E = 0;
            lbl_2_bss_100B4[0] = 1;
            lbl_803CBBCC->substep = 8;
            break;
        case 2:
            MessageWindowRequestClose();
            break;
        case 4:
            lbl_2_bss_3A0 = 0;
            lbl_803CBD24._4 = 0;
            lbl_803297E0.pause._27 = 0;
            lbl_803CBBCC->substep = 2;
            { int d; d = 1; }
            { int d; d = 1; }
            { int d; d = 1; }
            break;
        }
        break;
    }
}

// .text:0x00003204 size:0x38
void TeamRosterFinalizeRosters(void) {
    GameRostersFinalize(lbl_803297E0.pause._27, 1, 1);
}

// .text:0x00002FC0 size:0x244
// The dead stores after TeamRosterApplyDisabledCharGroups() stand in for code the original compiled to nothing;
// without them MWCC inlines this function into TeamRosterFinalizeRosters and TeamRosterQuitPrompt, where the target calls it.
void GameRostersFinalize(u8 arg0, s32 arg1, s32 arg2) {
    switch (arg0) {
    case 9:
        PickRandomCaptains();
        if (arg2 == 0) {
            break;
        }
    case 10:
        memset(lbl_8034E9A0._4757, 0, sizeof(lbl_8034E9A0._4757));
        lbl_8034E9A0._4757[lbl_8034E9A0.captains[0]] = 1;
        lbl_8034E9A0._4757[lbl_8034E9A0.captains[1]] = 1;
        TeamRosterApplyDisabledCharGroups();
        { int d; d = 1; }
        { int d; d = 1; }
        { int d; d = 1; }
        { int d; d = 1; }
        { int d; d = 1; }
        TeamFillCpuRoster(0);
        TeamFillCpuRoster(1);
        TeamPicksToRosters();
        TeamComputeNameIndex(0);
        TeamComputeNameIndex(1);
        unsure_FillRosterPositions(0);
        unsure_FillRosterPositions(1);
        characterSelectScreen(0);
        characterSelectScreen(1);
        TeamLocateCaptains();
        if (arg2 == 0) {
            break;
        }
    case 12:
        PickRandomStadium();
        if (arg1 != 0) {
            GamePickHomeAway();
        }
        break;
    case 11:
        break;
    }
}

// .text:0x00002D1C size:0x2A4
void TeamRosterSetDefaultPicks(void) {
    s32 t;
    s32 i;

    lbl_8034E9A0.captains[0] = 10;
    lbl_8034E9A0.captains[1] = 2;
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            lbl_803C6724.character[t][i] = lbl_2_data_E64[t][i];
            lbl_803C6724.chemistry[t][i] =
                lbl_8034E9A0.chars[lbl_2_data_E64[t][i] / 9][lbl_2_data_E64[t][i] % 9].stats.chemistryById[
                    lbl_8034E9A0.captains[t]];
        }
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            lbl_80354720[t][i].position = i;
            lbl_80354720[t][i].battingSlot = i;
            lbl_80354720[t][i].rosterIndex = i;
        }
    }
}

// .text:0x00002BB8 size:0x164
void TeamRosterFillDefaultPicks(void) {
    s32 t;
    s32 i;
    s16 id;
    s32 cap;

    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            cap = lbl_8034E9A0.captains[t];
            if (cap == 0) {
                id = lbl_2_data_E88[0][i];
                lbl_803C6724.character[t][i] = id;
                lbl_803C6724.chemistry[t][i] = lbl_8034E9A0.chars[id / 9][id % 9].stats.chemistryById[cap];
            } else {
                id = lbl_2_data_E88[1][i];
                lbl_803C6724.character[t][i] = id;
                lbl_803C6724.chemistry[t][i] = lbl_8034E9A0.chars[id / 9][id % 9].stats.chemistryById[cap];
            }
            lbl_80354720[t][i].position = i;
            lbl_80354720[t][i].battingSlot = i;
            lbl_80354720[t][i].rosterIndex = i;
        }
        RateTeamChemistry(t);
    }
}
