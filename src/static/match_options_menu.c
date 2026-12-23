#include "static/match_options_menu.h"
#include "static/menu_flags.h"
#include "static/pause_menu.h"
#include "static/team_setup.h"
#include "static/menu_screen.h"
#include "static/game_options.h"
#include "static/mission_tables.h"
#include "static/scene.h"
#include "static/orderchange.h"
#include "static/spani_default.h"
#include "static/sound_system.h"
#include "static/challenge_roster.h"
#include "Dolphin/os.h"
#include "string.h"
#include "musyx/musyx.h"
#include "static/UnknownHomes_Static.h"
#include "static/static_80062578.h"
#include "static/selection_state.h"
#include "Dolphin/pad.h"
#include "static/screen_fade.h"
#include "static/game_rules_menu.h"

extern u8 gSfxVolumes[16];


s32 lbl_803CBCF0;

// .text:0x8004A0FC size:0xC0
void ResetMatchOptions(void) {
    s32 i;

    lbl_803C5F04.option[0] = 0;
    lbl_803C5F04.prevOption[0] = 0;
    lbl_803C5F04.option[1] = 1;
    lbl_803C5F04.option[2] = 1;
    lbl_803C5F04.option[3] = 2;
    lbl_803C5F04.option[4] = 0;
    lbl_803C5F04.prevOption[1] = 1;
    lbl_803C5F04.prevOption[2] = 1;
    lbl_803C5F04.prevOption[3] = 2;
    lbl_803C5F04.prevOption[4] = 0;
    for (i = 0; i < 4; i++) {
        lbl_803C5F04.toggle[i][0] = 0;
        lbl_803C5F04.toggle[i][1] = 0;
        lbl_803C5F04.toggle[i][2] = 0;
        lbl_803C5F04.toggle[i][3] = 1;
        lbl_803C5F04.prevToggle[i][0] = 0;
        lbl_803C5F04.prevToggle[i][1] = 0;
        lbl_803C5F04.prevToggle[i][2] = 0;
        lbl_803C5F04.prevToggle[i][3] = 1;
    }
}

// .text:0x80049D8C size:0x370
void MatchOptionsChangeValue(u8 dir, u8 team) {
    s32 count = 0;
    s32 row;

    lbl_803C5F04.prevCursor[team] = lbl_803C5F04.cursor[team];
    row = lbl_803C5F04.cursor[team];
    if (row == 0 && lbl_803C5F04._36 == 0) {
        return;
    }
    lbl_803C5F04.dir[team] = dir;
    if (dir == 0) {
        if (lbl_803C5F04._36 == 0) {
            if (row == 2 || row == 4) {
                goto next;
            }
        prev:
            lbl_803C5F04.prevOption[row] = lbl_803C5F04.option[row];
            lbl_803C5F04.option[row]--;
            switch (row) {
            case 3:
                count = 5;
                break;
            case 1:
            case 2:
            case 4:
                count = 2;
                break;
            }
            if (lbl_803C5F04.option[row] < 0) {
                lbl_803C5F04.option[row] = count - 1;
            }
            if (lbl_803C5F04.prevOption[row] != lbl_803C5F04.option[row]) {
                RequestMovie(team, 0x30);
                sndFXRelated(2);
            }
        } else {
            lbl_803C5F04.prevToggle[team][row] = lbl_803C5F04.toggle[team][row];
            switch (row) {
            case 0:
                if (lbl_803C5F04.toggle[team][0] != 0) {
                    lbl_803C5F04.toggle[team][0] = 0;
                }
                break;
            case 1:
                if (lbl_803C5F04.toggle[team][1] != 0) {
                    lbl_803C5F04.toggle[team][1] = 0;
                }
                break;
            case 2:
                if (lbl_803C5F04.toggle[team][2] != 0) {
                    lbl_803C5F04.toggle[team][2] = 0;
                }
                break;
            case 3:
                if (lbl_803C5F04.toggle[team][3] == 0) {
                    lbl_803C5F04.toggle[team][3] = 1;
                }
                break;
            }
            if (lbl_803C5F04.prevToggle[team][row] != lbl_803C5F04.toggle[team][row]) {
                RequestMovie(team, 0x30);
                sndFXRelated(2);
            }
        }
    } else {
        if (lbl_803C5F04._36 == 0) {
            if (row == 2 || row == 4) {
                goto prev;
            }
        next:
            lbl_803C5F04.prevOption[row] = lbl_803C5F04.option[row];
            lbl_803C5F04.option[row]++;
            switch (row) {
            case 3:
                count = 5;
                break;
            case 1:
            case 2:
            case 4:
                count = 2;
                break;
            }
            if (lbl_803C5F04.option[row] == count) {
                lbl_803C5F04.option[row] = 0;
            }
            if (lbl_803C5F04.prevOption[row] != lbl_803C5F04.option[row]) {
                RequestMovie(team, 0x30);
                sndFXRelated(2);
            }
        } else {
            lbl_803C5F04.prevToggle[team][row] = lbl_803C5F04.toggle[team][row];
            switch (row) {
            case 0:
                if (lbl_803C5F04.toggle[team][0] == 0) {
                    lbl_803C5F04.toggle[team][0] = 1;
                }
                break;
            case 1:
                if (lbl_803C5F04.toggle[team][1] == 0) {
                    lbl_803C5F04.toggle[team][1] = 1;
                }
                break;
            case 2:
                if (lbl_803C5F04.toggle[team][2] == 0) {
                    lbl_803C5F04.toggle[team][2] = 1;
                }
                break;
            case 3:
                if (lbl_803C5F04.toggle[team][3] != 0) {
                    lbl_803C5F04.toggle[team][3] = 0;
                }
                break;
            }
            if (lbl_803C5F04.prevToggle[team][row] != lbl_803C5F04.toggle[team][row]) {
                RequestMovie(team, 0x30);
                sndFXRelated(2);
            }
        }
    }
}

// .text:0x80049D3C size:0x50
void MatchOptionsEmptyPlayerLoop(void) {
    s32 i;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD && lbl_803C5F04._36 != 0) {
        for (i = 0; i < (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD ? 4 : 2); i++) {
        }
    }
}

// .text:0x80049C80 size:0xBC
void MatchOptionsOpen(void) {
    if (gPadStep.active[0] != 0 || gPadStep.active[1] != 0) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && gScreenFade._12 == 0) {
        changeScene(1, 6);
    }
    lbl_803C5EA4._36 = 1;
    lbl_803C5EA4._37 = lbl_803C5EA4._38;
    lbl_803C5EA4._38 = 3;
    MatchOptionsLoad();
    memset(&lbl_803C5EE0, 0, sizeof(lbl_803C5EE0));
    MatchOptionsViewOpen();
    RequestMovie(0, 0x29);
}

// .text:0x80049878 size:0x408
static inline void LoadToggles(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings.PlayerPorts[i] < 4) {
            lbl_803C5F04.toggle[i][0] = gameInitOptions.controlOptions[g_d_GameSettings.PlayerPorts[i]].easyBatting;
            lbl_803C5F04.toggle[i][1] = gameInitOptions.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoFielding;
            lbl_803C5F04.toggle[i][2] = gameInitOptions.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoRunning;
            lbl_803C5F04.toggle[i][3] = gameInitOptions.controlOptions[g_d_GameSettings.PlayerPorts[i]].dropSpot;
        } else {
            lbl_803C5F04.toggle[i][0] = gameInitOptions.controlOptions[i].easyBatting;
            lbl_803C5F04.toggle[i][1] = gameInitOptions.controlOptions[i].autoFielding;
            lbl_803C5F04.toggle[i][2] = gameInitOptions.controlOptions[i].autoRunning;
            lbl_803C5F04.toggle[i][3] = gameInitOptions.controlOptions[i].dropSpot;
        }
    }
}

void MatchOptionsLoad(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_803C5EF8._00[i] = 0;
        lbl_803C5EF8._04[i] = 0;
    }
    lbl_803C5F04._2E = 0;
    if (gGameSetup.setupFlags[4] == 0) {
        ResetMatchOptions();
        gGameSetup.setupFlags[4] = 1;
    } else {
        LoadToggles();
        lbl_803C5F04.option[1] = g_d_GameSettings.home_AwaySetting;
        lbl_803C5F04.option[2] = gameInitOptions.starSkillsSetting;
        lbl_803C5F04.option[3] = gameInitOptions.inningSetting / 2u;
        if (gameInitOptions.runsNeededForMercy == 10) {
            lbl_803C5F04.option[4] = 1;
        } else {
            lbl_803C5F04.option[4] = 0;
        }
        gameInitOptions._6 = 0;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        LoadToggles();
        lbl_803C5F04.option[1] = 0;
        lbl_803C5F04.option[4] = 1;
        lbl_803C5F04.option[2] = 1;
        lbl_803C5F04.prevOption[1] = lbl_803C5F04.option[1] = 0;
        lbl_803C5F04.option[4] = lbl_803C5F04.prevOption[4] = 1;
        if (starMissionCompletionTracker._441D != 9) {
            s32 kind = starMissionCompletionTracker.opponentCaptain;

            if (kind == 9) {
                lbl_803C5F04.option[3] = lbl_8010B600[g_d_GameSettings.challengeDifficulty].bowser / 2u;
            } else if (kind != 9 && starMissionCompletionTracker._441D != 9) {
                lbl_803C5F04.option[3] = lbl_8010B600[g_d_GameSettings.challengeDifficulty].regular / 2u;
            }
        } else if (starMissionCompletionTracker._16C2 == 0x2A) {
            lbl_803C5F04.option[3] = lbl_8010B600[g_d_GameSettings.challengeDifficulty].bowser / 2u;
        } else {
            lbl_803C5F04.option[3] = lbl_8010B600[g_d_GameSettings.challengeDifficulty].regular / 2u;
        }
    }
    if (g_d_GameSettings._06 == 2) {
        lbl_803C5F04._36 = 1;
        for (i = 0; i < 4; i++) {
            lbl_803C5F04.prevCursor[i] = 0;
            lbl_803C5F04.cursor[i] = 0;
        }
        lbl_803C5F04._30 = 3;
    } else {
        lbl_803C5F04.prevCursor[0] = 0;
        lbl_803C5F04.cursor[0] = 0;
        lbl_803C5F04._36 = 0;
        lbl_803C5F04._30 = 1;
    }
}

// .text:0x800494CC size:0x3AC
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void MatchOptionsGamePageInput(u8 team) {
    struct {
        s8 port;
        s32 row;
        s32 count;
    } menu;
    s32 i;
    s8* portp;
    u8 found = FALSE;
    u16 pressed;

    if (gPadStep.step[0] != 0 || gPadStep.step[1] != 0) {
        return;
    }
    portp = &gGameSetup.ports[team];
    menu.port = *portp;
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings.PlayerPorts[i] == menu.port) {
#ifdef __MWERKS__
            // This discarded check keeps the team index in r7.
            BOOL defaultPort = team == gGameSetup.ports[team];
            (void)defaultPort;
#endif
            found = TRUE;
        }
    }
    *portp = menu.port;
    if (!found) {
        return;
    }
    pressed = gGameSetup.pads[team].pressed;
    if (gGameSetup.pads[team].repeat & PAD_BUTTON_UP || gGameSetup.pads[team].repeat & PAD_BUTTON_DOWN) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            return;
        }
        lbl_803C5F04.prevCursor[0] = lbl_803C5F04.cursor[0];
        menu.row = lbl_803C5F04.cursor[0];
        if (lbl_803C5F04._36 == 0) {
            menu.count = 5;
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
            menu.count = 4;
        } else {
            menu.count = 2;
        }
        if (gGameSetup.pads[team].repeat & PAD_BUTTON_UP) {
            if (--menu.row < 0) {
                if (lbl_803C5F04._36 == 0) {
                    menu.row = 4;
                } else {
                    menu.row = 3;
                }
            }
            RequestMovie(0, 0x30);
            sndFXRelated(8);
        } else if (gGameSetup.pads[team].repeat & PAD_BUTTON_DOWN) {
            if (++menu.row == menu.count) {
                menu.row = 0;
            }
            RequestMovie(0, 0x30);
            sndFXRelated(4);
        }
        lbl_803C5F04.cursor[0] = menu.row;
    } else if (gGameSetup.pads[team].repeat & PAD_BUTTON_LEFT) {
        MatchOptionsChangeValue(0, 0);
    } else if (gGameSetup.pads[team].repeat & PAD_BUTTON_RIGHT) {
        MatchOptionsChangeValue(1, 0);
    } else if (pressed & PAD_TRIGGER_R) {
        if (g_d_GameSettings._06 != 2) {
            lbl_803C5F04._36 = 1;
            lbl_803C5F04._30 = 3;
            lbl_803C5F04.prevCursor[0] = lbl_803C5F04.cursor[0];
            lbl_803C5F04.cursor[0] = 0;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                gScreenBanner._00 = 0x15;
                gScreenBanner._09 = gScreenBanner._08;
                gScreenBanner._08 = gScreenBannerTable[0x15].frame;
            } else {
                gScreenBanner._00 = 7;
                gScreenBanner._09 = gScreenBanner._08;
                gScreenBanner._08 = gScreenBannerTable[7].frame;
            }
            RequestMovie(0, 0x2B);
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        }
    } else if (pressed & PAD_BUTTON_A) {
        if (lbl_803C5F04.cursor[0] == 0) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                RequestMovie(0, 0x31);
                lbl_803C5F04._35 = 0;
            } else {
                gGameSetup._48B0 = 1;
                lbl_803C5EE0._15 = 1;
                LoopSound0Stop();
                PopSoundGroupsToBase();
                lbl_803C5F04._35 = 1;
            }
            changeScene(0xF, 6);
            lbl_803C5F04._30 = 5;
            lbl_803C5F04._34 = 1;
            sndFXRelated(0x100);
        }
    } else if (pressed & PAD_BUTTON_B) {
        if (lbl_803C5F04.cursor[0] != 0) {
            lbl_803C5F04.prevCursor[0] = lbl_803C5F04.cursor[0];
            lbl_803C5F04.cursor[0] = 0;
            RequestMovie(0, 0x30);
        } else {
            lbl_803CBCF0 = 0;
            RequestMovie(0, 0x2A);
            lbl_803C5F04._30 = 5;
            lbl_803C5F04._34 = 0;
            lbl_803C5F04._35 = 1;
        }
        sndFXRelated(0x200);
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x80049220 size:0x2AC
void MatchOptionsControlPageInput(u8 team) {
    struct {
        s32 row;
        s32 count;
    } menu;
    PadButtons pad;
    s32 i;
    s8 port;
    u8 found = FALSE;

    if (g_d_GameSettings.PlayerPorts[team] == gGameSetup.ports[team]) {
        port = team;
        found = TRUE;
    }
    if (!found) {
        return;
    }
    if (gPadStep.step[0] != 0 || gPadStep.step[1] != 0) {
        return;
    }
    for (i = 0; i < 3; i++) {
        pad.fields[i] = 0;
    }
    pad.held = gGameSetup.pads[port].held;
    pad.pressed = gGameSetup.pads[port].pressed;
    pad.repeat = gGameSetup.pads[port].repeat;
    if (pad.repeat & PAD_BUTTON_UP || pad.repeat & PAD_BUTTON_DOWN) {
        menu.row = lbl_803C5F04.prevCursor[(u8)port] = lbl_803C5F04.cursor[(u8)port];
        if (lbl_803C5F04._36 == 0) {
            menu.count = 5;
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
            menu.count = 4;
        } else {
            menu.count = 2;
        }
        if (pad.repeat & PAD_BUTTON_UP) {
            if (--menu.row < 0) {
                if (lbl_803C5F04._36 == 0) {
                    menu.row = 4;
                } else {
                    menu.row = 3;
                }
            }
            RequestMovie((u8)port, 0x30);
            sndFXRelated(8);
        } else if (pad.repeat & PAD_BUTTON_DOWN) {
            if (++menu.row == menu.count) {
                menu.row = 0;
            }
            RequestMovie((u8)port, 0x30);
            sndFXRelated(4);
        }
        lbl_803C5F04.cursor[(u8)port] = menu.row;
    } else if (pad.repeat & PAD_BUTTON_LEFT) {
        MatchOptionsChangeValue(0, port);
    } else if (pad.repeat & PAD_BUTTON_RIGHT) {
        MatchOptionsChangeValue(1, port);
    } else if ((pad.pressed & PAD_TRIGGER_L || pad.pressed & PAD_BUTTON_B) && g_d_GameSettings._06 != 2 && lbl_803C5F04._36 == 1) {
        lbl_803C5F04._36 = 0;
        lbl_803C5F04._30 = 2;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            gScreenBanner._00 = 0x14;
            gScreenBanner._09 = gScreenBanner._08;
            gScreenBanner._08 = gScreenBannerTable[0x14].frame;
        } else {
            gScreenBanner._00 = 6;
            gScreenBanner._09 = gScreenBanner._08;
            gScreenBanner._08 = gScreenBannerTable[6].frame;
        }
        RequestMovie(0, 0x2C);
        if (pad.pressed & PAD_BUTTON_B) {
            sndFXRelated(0x200);
        } else {
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        }
    }
}

// .text:0x80048EB8 size:0x368
void MatchOptionsCommit(void) {
    s32 i;

    switch (lbl_803C5F04._35) {
    case 0:
        lbl_803C5EE0._15 = 1;
        gGameSetup._48AF = 1;
        gScreenBanner._26 = 1;
        LoopSound0Stop();
        PopSoundGroupsToBase();
        lbl_803C5F04._35++;
        break;
    case 1:
        if (gPadStep.active[0] != 0 || gPadStep.active[1] != 0) {
            if (gPadStep.step[0] == 0x31 && gPadStep.step[1] != 0) {
                PadUnlock(1);
            }
            break;
        }
        for (i = 0; i < 2; i++) {
            if (g_d_GameSettings.PlayerPorts[i] < 4) {
                gameInitOptions.controlOptions[g_d_GameSettings.PlayerPorts[i]].easyBatting = lbl_803C5F04.toggle[i][0];
                gameInitOptions.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoFielding = lbl_803C5F04.toggle[i][1];
                gameInitOptions.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoRunning = lbl_803C5F04.toggle[i][2];
                gameInitOptions.controlOptions[g_d_GameSettings.PlayerPorts[i]].dropSpot = lbl_803C5F04.toggle[i][3];
            } else {
                gameInitOptions.controlOptions[i].easyBatting = lbl_803C5F04.toggle[i][0];
                gameInitOptions.controlOptions[i].autoFielding = lbl_803C5F04.toggle[i][1];
                gameInitOptions.controlOptions[i].autoRunning = lbl_803C5F04.toggle[i][2];
                gameInitOptions.controlOptions[i].dropSpot = lbl_803C5F04.toggle[i][3];
            }
        }
        g_d_GameSettings.home_AwaySetting = lbl_803C5F04.option[1];
        gameInitOptions.starSkillsSetting = lbl_803C5F04.option[2];
        gameInitOptions.inningSetting = lbl_803C5F04.option[3] * 2 + 1;
        if (lbl_803C5F04.option[4] != 0) {
            gameInitOptions.runsNeededForMercy = 10;
        } else {
            gameInitOptions.runsNeededForMercy = 0;
        }
        gameInitOptions._6 = 0;
        if (lbl_803C5F04._34 == 1) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                SpaniUnregister(0xF);
                SpaniUnregister(0x12);
                SpaniUnregister(9);
                SpaniUnregister(6);
                lbl_803C5EA4._0F = 0;
                OSReport("Goto Game ..... option end \n");
                MenuSetState(4);
            } else {
                transferStatsToInMemRoster(0);
                capApplicationFunction();
                SpaniUnregister(0xF);
                SpaniUnregister(9);
                SpaniUnregister(6);
                PopSoundGroupsToBase();
                gPauseMenu.pause._08[0] = 0;
                lbl_803C5EA4._0F = 0;
                changeScene(0xF, 6);
                lbl_803C5EA4._11 = 0;
                gGameSetup._48AF = 1;
                gScreenBanner._26 = 1;
                MenuSetState(4);
            }
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            lbl_803C5EA4._36 = 1;
            lbl_803C5EA4._37 = lbl_803C5EA4._38;
            lbl_803C5EA4._38 = 2;
            gScreenBanner._00 = 5;
            gScreenBanner._09 = gScreenBanner._08;
            gScreenBanner._08 = gScreenBannerTable[5].frame;
            MenuSetState(0xC);
        } else {
            lbl_803C5F04._32 = 0;
            lbl_803C5EE0._15 = 1;
            MenuSetState(0xB);
        }
        lbl_803C5F04._35 = 0;
        lbl_803C5F04._30 = 0;
        RemoveQueue();
        break;
    }
}
