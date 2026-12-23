#include "menus/cursors.h"
#include "menus/lineup_state.h"
#include "static/menu_flags.h"
#include "static/message_box.h"
#include "static/menu_transition.h"
#include "static/pause_menu.h"
#include "static/team_setup.h"
#include "static/roster_copy.h"
#include "static/menu_screen.h"
#include "static/mission_state.h"
#include "static/lineup.h"
#include "static/heap.h"
#include "menus/captain_select.h"
#include "menus/scene.h"
#include "menus/selection.h"
#include "menus/yd_step.h"
#include "menus/captain_select_input.h"
#include "menus/team_select_models.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/os.h"
#include "string.h"
#include "menus/pregame_panels.h"
#include "static/screen_fade.h"
#include "static/mb_subfunc.h"
#include "static/static_80062578.h"
#include "static/sound_bank.h"
#include "static/selection_state.h"
#include "static/spani_default.h"
#include "static/model_work.h"
#include "static/task.h"

extern struct {
    /* 0x00 */ u8 _00[0xF4];
    /* 0xF4 */ u8 _F4;
} lbl_80361B20;

extern u8 lbl_800FE930[2][6];
extern u8 lbl_800FE5D4[12];
extern u8 lbl_80108EC4[];

typedef struct AramEntry0438 {
    /* 0x0 */ u32 _0[4];
} AramEntry0438; // size: 0x10

// The debug-menu tables; nothing in the unit reads them.
char lbl_2_data_15C8[2][0x20] = { "BAT FIRST", "BAT LAST" };
char lbl_2_data_1608[2][0x20] = { "FL", "PC" };
char lbl_2_data_1648[4][4] = { "RR", "RL", "LR", "LL" };
char lbl_2_data_1658[2][0x20] = { "OFF", "ON" };
char lbl_2_data_1698[5][0x20] = {
    "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET",
};
char lbl_2_data_1738[8][0x20] = {
    "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>",
};
u32 lbl_2_data_1838[8] = { 0xFF0F, 0x880F, 0x0FFF, 0x088F, 0xF0FF, 0x808F, 0xF00F, 0x800F };
s16 lbl_2_data_1858[12] = { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 };
u8 lbl_2_data_1870[2][13] = {
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7 },
};
u8 lbl_2_data_188C[40] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};
AramEntry0438 lbl_2_data_18B4[1] = {
    { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 },
};
AramEntry0438 lbl_2_data_18C4[2] = {
    { 0x0000040B, 0x400ADFFC, 0x18AEE800, 0x0004BAB0 },
    { 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8 },
};
AramEntry0438 lbl_2_data_18E4[13] = {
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

// Nothing in the unit reads lbl_2_bss_AE4.
u8 lbl_2_bss_AE4[0x73C];
u16 lbl_2_bss_AE0;

extern void CaptainSelectResetGridState(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void CaptainSelectResetPortraitState(s32 arg0, s32 arg1, s32 arg2);
extern void CaptainSelectSetPortraitCursor(s32 arg0, s32 arg1);
extern void CaptainSelectSetCellOwner(s32 arg0, s32 arg1, s32 arg2);
extern void PopSoundGroupsToBase(void);
extern void fn_80021AC0(s32 arg0, s32 arg1);
extern void fn_80021AC4(void);
extern s32 CaptainSelectPortraitClose(s32 arg0);
extern s32 CaptainSelectGridClose(s32 arg0);
extern void MessageWindowRequestClose(void);
extern void MessageWindowCreate(void);
extern s32 MessageWindowPollYesNo(u16 buttons);

// .text:0x00012F88 size:0xC1C
void CaptainSelectStep(void) {
    s32 i;
    s32 j;
    s32 ok;

    switch (gMenuState->substep) {
    case 0:
        if (gMenuState->previousStep == 12 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && gPadStep.active[0] != 0) {
            break;
        }
        CaptainSelectInit();
        gMenuState->substep++;
    case 1:
        gMenuState->substep = 2;
        CaptainSelectSetup();
        CaptainSelectShowPanel();
        if (gMenuState->previousStep == 5 || (gMenuState->previousStep == 12 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE)) {
            CaptainSelectResetPicks();
        }
        changeScene(1, 6);
        break;
    case 2:
        CaptainSelectPollPads();
        CaptainSelectGuestPadInput();
        CaptainSelectCheckDone();
        break;
    case 4:
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            if (!lbl_2_bss_100B8._40[0] || !lbl_2_bss_100B8._40[1] || gPadStep.active[0] != 0 || gPadStep.active[1] != 0) {
                break;
            }
            RequestMovie(0, 7);
            RequestMovie(1, 7);
        } else {
            if (!lbl_2_bss_100B8._40[0]) {
                break;
            }
            lbl_2_bss_100B4[0] = 1;
            lbl_803CBCD8._5 = 1;
            gGameSetup._48B1 = 1;
            changeScene(3, 6);
        }
        gMenuState->substep = 5;
        break;
    case 5:
        if (lbl_2_bss_100B4[1] != 0) {
            break;
        }
        if (gPauseMenu.pause._27) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                ok = CaptainSelectPortraitClose(0);
            } else {
                ok = CaptainSelectGridClose(0);
            }
            if (ok == 0) {
                break;
            }
        } else {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                ok = CaptainSelectPortraitClose(1);
            } else {
                ok = CaptainSelectGridClose(2);
            }
            if (ok == 0) {
                break;
            }
        }
        gMenuState->substep = 6;
    case 6:
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE && NoMovieRequested() == 0) {
            break;
        }
        if (gPadStep.active[0] != 0 || gPadStep.active[1] != 0) {
            break;
        }
        if (gPauseMenu.pause._27) {
            MenuResetModelSystem();
            gGameSetup._48AD = 1;
            gPadStep.mode = 0;
            memset(gPadStep.rows[0].port, 0, sizeof(gPadStep.rows[0].port));
            gGameSetup._4755 = 3;
            LoopSound0Stop();
            PopSoundGroupsToBase();
            SpaniUnregister(15);
            SpaniUnregister(18);
            SpaniUnregister(9);
            SpaniUnregister(6);
            gGameSetup._48AF = 1;
            gGameSetup._48B1 = 1;
            gScreenBanner._26 = 1;
            gPauseMenu.pause._27 = 0;
            MenuSetState_menus(4);
            break;
        }
        gGameSetup._48AD = 1;
        gPadStep.mode = 0;
        memset(gPadStep.rows[0].port, 0, sizeof(gPadStep.rows[0].port));
        gGameSetup._4755 = 3;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            gGameSetup._472A = 0;
            HeapSetLow(gGameSetup._46E8);
            MenuResetModelSystem();
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 9; j++) {
                    if (j == 0) {
                        gTeamPicks.character[i][j] = gGameSetup.captains[i];
                    } else {
                        gTeamPicks.character[i][j] = -1;
                    }
                }
            }
            fn_80021AC0(0, 0);
            fn_80021AC0(1, 0);
            GameSetPlayerPorts();
            MenuSetState_menus(10);
            break;
        }
        gGameSetup._48AF = 1;
        GameSetPlayerPorts();
        if (gModelSystem.actorData[0]._252 != gGameSetup.captains[0]) {
            lbl_2_bss_100B8._14[0] = 1;
        }
        CaptainSelectCopyPicksToRoster();
        changeScene(4, 6);
        gScreenBanner._26 = 1;
        gGameSetup._48B2 = 1;
        gGameSetup._48AF = 1;
        HeapSetLow(gGameSetup._46E8);
        MenuResetModelSystem();
        LoopSound0Stop();
        SpaniFree(15);
        SpaniFree(18);
        SpaniFree(9);
        SpaniFree(6);
        HeapSetBounds(gGameSetup._46F0, gGameSetup._46F4);
        PopSoundGroupsToBase();
        HeapFreeLow(gSoundSystem.groups[0x25]);
        lbl_800E877C._30 = 0;
        lbl_800E877C._32 = 0;
        MenuSetState_menus(16);
        break;
    case 8:
        if (lbl_2_bss_100B4[1] != 0) {
            break;
        }
        lbl_2_bss_100B8._40[0] = 1;
        lbl_2_bss_100B8._40[1] = 1;
        if (gPadStep.active[0] != 0 || gPadStep.active[1] != 0) {
            break;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            ok = CaptainSelectPortraitClose(0);
        } else {
            ok = CaptainSelectGridClose(0);
        }
        if (ok == 0) {
            break;
        }
        gMenuState->substep = 9;
    case 9:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            if (gSaveState._47) {
                gScreenBanner._26 = 1;
            }
            lbl_803CBCD8._5 = 1;
            gGameSetup._48B1 = 1;
            HeapSetLow(gGameSetup._46E8);
            MenuSetState_menus(12);
            break;
        }
        gScreenBanner._26 = 1;
        fn_80021AC4();
        CaptainSelectResetPadStep();
        MenuSetState_menus(5);
        break;
    case 10:
        InsertQueue(MessageWindowCreate, 0x3000);
        gMenuState->substep = 11;
        break;
    case 11:
        switch (MessageWindowPollYesNo(gGameSetup.pads[gGameSetup.ports[lbl_803CBD24._4]].pressed)) {
        case 0:
            break;
        case 1:
            MessageWindowRequestClose();
            break;
        case 3:
            GameSetPlayerPorts();
            lbl_2_bss_100B8._40[0] = 1;
            lbl_2_bss_100B8._40[1] = 1;
            RequestMovie(0, 7);
            RequestMovie(1, 7);
            lbl_2_bss_100B4[0] = 1;
            lbl_803CBD24._4 = 0;
            lbl_2_bss_100B8._40[1] = 1;
            lbl_2_bss_100B8._40[0] = 1;
            changeScene(15, 6);
            gMenuState->substep = 5;
            break;
        case 2:
            MessageWindowRequestClose();
            break;
        case 4:
            lbl_803CBD24._4 = 0;
            gMenuState->substep = 2;
            gPauseMenu.pause._27 = 0;
            break;
        }
        break;
    }
}

// .text:0x00012CD8 size:0x2B0
void CaptainSelectSetup(void) {
    if (gMenuState->previousStep == 5) {
        lbl_2_bss_F410._10[0] = 0;
        lbl_2_bss_F410._10[1] = 1;
    }
    gGameSetup._48AD = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        g_d_GameSettings._10 = 0;
        lbl_2_bss_100B8._2D = 1;
    } else {
        lbl_2_bss_100B8._2D = 2;
    }
    gPadStep.mode = 1;
    gGameSetup._4755 = 0;
    CaptainSelectSaveHeapBounds();
    TeamSelectModelsStartLoadTask();
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        TeamSelectFindCaptain();
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        CaptainSelectResetPortraitState(gGameSetup.ports[0], 0, lbl_80361B20._F4);
        CaptainSelectSetPortraitCursor(0, lbl_2_bss_F410._10[0]);
    }
    gGameSetup.setupFlags[1] = 1;
}

// .text:0x00012C34 size:0xA4
void CaptainSelectAdvanceIdleTimer(void) {
    u8 count;
    s32 i;
    s32 index;

    if (lbl_2_bss_100B8._4A) {
        return;
    }
    if (lbl_2_bss_100B8._20 == 1 || lbl_803C5EA4._05 == 0) {
        if (lbl_2_bss_AE0 == 60000) {
            lbl_2_bss_AE0 = 0;
        }
        lbl_2_bss_AE0++;
    }
    count = 12;
    index = 4;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        count = 6;
    }
    for (i = 0; i < count; i++) {
        index++;
        if (index == 21) {
            index = 5;
        }
    }
}

// .text:0x00012B60 size:0xD4
void CaptainSelectPollPads(void) {
    s32 prev[2];
    s32 i;

    prev[0] = lbl_2_bss_F410._10[0];
    prev[1] = lbl_2_bss_F410._10[1];
    CaptainSelectPadInput(0);
    if (g_d_GameSettings._10 == 1) {
        CaptainSelectPadInput(1);
    }
    for (i = 0; i < 2; i++) {
        while (CaptainSelectHoldToConfirm(lbl_2_bss_F410._10[i], prev[i], i, 1) == 0 && lbl_2_bss_100B8._10[i] != 0) {
            prev[i] = lbl_2_bss_F410._10[i];
        }
    }
}

// .text:0x00012A70 size:0xF0
void CaptainSelectCheckDone(void) {
    if (lbl_2_bss_100B8._10[2]) {
        lbl_2_bss_100B8._10[2] = 0;
        PlayCharSelectVoice(gGameSetup.captains[0]);
    }
    if (lbl_2_bss_100B8._10[3]) {
        lbl_2_bss_100B8._10[3] = 0;
        PlayCharSelectVoice(gGameSetup.captains[1]);
    }
    if (lbl_2_bss_100B8._10[0] && lbl_2_bss_100B8._10[1]) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            lbl_2_bss_100B4[0] = 1;
        }
        gMenuState->substep = 4;
        if (g_d_GameSettings._10 == 0) {
            lbl_2_bss_100B8._10[1] = 0;
            lbl_2_bss_100B8._10[3] = 0;
        }
    }
}

// .text:0x000129D0 size:0xA0
void CaptainSelectClearPickState(void) {
    memset(lbl_2_bss_100B8._14, 0, lbl_2_bss_100B8._2D);
    memset(lbl_2_bss_100B8._1C, 0, lbl_2_bss_100B8._2D);
    memset(lbl_2_bss_100B8._23, -1, 2);
    lbl_2_bss_100B8._18 = 0;
    lbl_2_bss_100B8._19 = 0;
    lbl_2_bss_100B8._1A = 0;
    lbl_2_bss_100B8._1B = 0;
    lbl_2_bss_100B8._20 = 0;
    lbl_2_bss_100B8._21 = -1;
    lbl_2_bss_100B8._22 = -1;
    lbl_2_bss_100B8._0C = -1;
    lbl_2_bss_100B8._2D = 0;
}

// .text:0x000129AC size:0x24
void CaptainSelectSaveHeapBounds(void) {
    gGameSetup._46E8 = gHeap.lo;
    gGameSetup._46EC = gHeap.hi;
}

// .text:0x00012988 size:0x24
void ModeSelectSaveHeapBounds(void) {
    gGameSetup._46F0 = gHeap.lo;
    gGameSetup._46F4 = gHeap.hi;
}

// .text:0x000123CC size:0x5BC
void CaptainSelectInit(void) {
    s32 i;
    s32 j;
    s32 prev;

    memset(gGameSetup._4757, 0, sizeof(gGameSetup._4757));
    gGameSetup.stars[1] = 0;
    gGameSetup.stars[0] = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        lbl_803C5EA4._36 = 1;
        lbl_803C5EA4._37 = lbl_803C5EA4._38;
        lbl_803C5EA4._38 = 5;
    }
    if (gMenuState->previousStep == 5 || (gMenuState->previousStep == 12 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE)) {
        CaptainSelectClearPickState();
        gGameSetup._472A = 0xFF;
        gGameSetup.captains[1] = -1;
        gGameSetup.captains[0] = -1;
        CaptainSelectResetPicks();
        switch (lbl_2_bss_100B8._20) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            gGameSetup._4729 = 0;
            g_d_GameSettings._10 = 0;
            lbl_803C5EA4._05 = 0;
            break;
        }
        memset(&lbl_2_bss_100B8, 0, sizeof(lbl_2_bss_100B8));
        gTeamPicks._00[1] = 0;
        gTeamPicks._00[0] = 0;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            RequestMovie(0, 1);
            RequestMovie(1, 1);
        } else {
            PreGamePanelsShow();
            InsertQueue(CaptainSelectPanelCreate, 0x3000);
            RequestMovie(0, 1);
            lbl_803CBBC4.step = 1;
        }
        gPadStep.teamForPort[0] = 0;
        gPadStep.teamForPort[1] = 1;
        lbl_2_bss_F410._10[0] = 0;
        lbl_2_bss_F410._10[1] = 1;
        TeamSelectModelSetShowOnLoad(0, 1);
        TeamSelectModelSetShowOnLoad(1, 0);
        CaptainSelectAssignPorts();
    } else {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE && g_d_GameSettings._10 != 0) {
            lbl_2_bss_100B8._10[0] = 0;
            lbl_2_bss_100B8._10[2] = 0;
            lbl_2_bss_100B8._10[1] = 0;
            lbl_2_bss_100B8._10[3] = 0;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 12; j++) {
                if (gGameSetup.captains[i] == lbl_800FE5D4[j]) {
                    lbl_2_bss_F410._10[i] = j;
                    break;
                }
            }
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                prev = -1;
                while (CaptainSelectHoldToConfirm(lbl_2_bss_F410._10[i], prev, i, 1) == 0) {
                    prev = lbl_2_bss_F410._10[i];
                }
            }
        }
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            CaptainSelectAssignPorts();
        }
        if (g_d_GameSettings._10 == 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            lbl_2_bss_100B8._10[0] = 1;
            lbl_2_bss_100B8._10[2] = 1;
            gPadStep.teamForPort[0] = 1;
            CaptainSelectSetCellOwner(gGameSetup.ports[0], gGameSetup.captains[0], 1);
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            lbl_2_bss_100B8._10[0] = 0;
            lbl_2_bss_100B8._10[2] = 0;
            gPadStep.teamForPort[0] = 0;
        }
        RequestMovie(0, 8);
        RequestMovie(1, 8);
    }
    lbl_2_bss_100B4[0] = 0;
    gGameSetup._472A = 0xFF;
}

// .text:0x00012238 size:0x194
void TeamSelectFindCaptain(void) {
    s32 i;
    s32 captain;
    s32 id;

    id = lbl_800FE930[lbl_80361B20._F4][lbl_2_bss_F410._10[0]];
    for (i = 0; i < 6; i++) {
        if (lbl_80108EC4[i] == id) {
            captain = i;
            break;
        }
    }
    if (i == 6) {
        OSPanic("teamselect.c", 1113, " Captain Not Found ");
    }
    for (i = 0; i < 9; i++) {
        gTeamPicks.character[0][i] = gGameSetup.lineups[captain][0][i];
        starMissionCompletionTracker.slots[i].position = i;
        gTeamPicks.position[0][i] = i;
    }
    TeamComputeNameIndex(0);
}

// .text:0x0001216C size:0xCC
void CaptainSelectAssignPorts(void) {
    s8 ports[4];

    memset(ports, 2, 4);
    if (g_d_GameSettings._10 == 0) {
        ports[gGameSetup.ports[0]] = 1;
        if (gGameSetup.ports[0] == 0) {
            ports[1] = 2;
        } else {
            ports[0] = 2;
        }
    } else {
        ports[gGameSetup.ports[1]] = 1;
        ports[gGameSetup.ports[0]] = 1;
    }
    CaptainSelectResetGridState(ports[0], ports[1], ports[2], ports[3], 1);
}

// .text:0x000120D0 size:0x9C
void CaptainSelectResetPadStep(void) {
    gGameSetup._48AD = 1;
    gGameSetup._4755 = 3;
    gPadStep.mode = 0;
    gPadStep.teamForPort[1] = 0;
    gPadStep.teamForPort[0] = 0;
    gGameSetup._472A = 0xFF;
    gGameSetup._48AF = 1;
    gGameSetup._48B1 = 1;
    memset(gPadStep.rows[0].port, 0, sizeof(gPadStep.rows[0].port));
    gScreenBanner._26 = 1;
    HeapSetLow(gGameSetup._46E8);
    g_d_GameSettings._10 = 0;
}

// .text:0x00011EA8 size:0x228
void CaptainSelectCopyPicksToRoster(void) {
    s32 i;
    s8 id;

    for (i = 0; i < 9; i++) {
        id = gTeamPicks.character[0][i];
        copyRosterEntry(&inMemRoster[0][i], &gGameSetup.chars[id / 9][id % 9]);
        lbl_80354720[0][i].position = i;
        lbl_80354720[0][i].battingSlot = i;
        lbl_80354720[0][i].rosterIndex = i;
    }
}
