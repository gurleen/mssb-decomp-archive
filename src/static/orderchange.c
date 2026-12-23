#include "static/spani_enums.h"
#include "static/orderchange.h"
#include "static/menu_flags.h"
#include "static/menu_transition.h"
#include "static/team_setup.h"
#include "static/roster_copy.h"
#include "static/pause_menu.h"
#include "static/menu_screen.h"
#include "static/character.h"
#include "static/mission_tables.h"
#include "static/save_flags.h"
#include "static/lineup.h"
#include "menus/random.h"
#include "menus/scene.h"
#include "menus/selection.h"
#include "static/UnknownHomes_Static.h"
#include "musyx/musyx.h"
#include "Dolphin/os.h"
#include "string.h"
#include "static/challenge_roster.h"
#include "static/spani_default.h"
#include "static/spani_work.h"
#include "static/static_80062578.h"
#include "static/mb_subfunc.h"
#include "static/order_change_screen.h"
#include "static/char_select.h"
#include "static/screen_fade.h"

typedef struct DebugMenuItem {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 min;
    /* 0x0C */ s32 max;
    /* 0x10 */ s32 step[3];
    /* 0x1C */ void* value;
    /* 0x20 */ u32 mask;
    /* 0x24 */ s32 _24;
    /* 0x28 */ s32 (*callback)(struct DebugMenu* menu, u16 buttons);
} DebugMenuItem; // size: 0x2C

typedef struct DebugMenu {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 rows;
    /* 0x0C */ s32 top;
    /* 0x10 */ s32 cursor;
    /* 0x14 */ s32 wrap;
    /* 0x18 */ DebugMenuItem* items;
} DebugMenu;

extern u8 gSfxVolumes[16];

u8 lbl_802E4B14[2][9];
u8 lbl_802E4B00[2][9];

extern void RemoveQueue(void);
extern BOOL PopSoundGroupsToBase(void);

u8 lbl_803CBCE0;
MenuSelectionState lbl_803CBCD8;
LineupEntry lbl_803CBCD0[2];
u8 lbl_803CBCCC[4];
u8 lbl_803CBCC9;
u8 lbl_803CBCC8;

extern void* InsertQueue(void (*callback)(void), s32 priority);

// .text:0x80048BEC size:0x28
void DebugValueMenuDraw(DebugMenu* menu) {
    s32 n = menu->rows;
    s32 i;

    if (menu->count < n) {
        n = menu->count;
    }
    for (i = n; i > 0; i--) {
    }
}

// .text:0x80048820 size:0x3CC
s32 DebugValueMenuInput(DebugMenu* menu, u16 held, u16 pressed, u16 repeat, u8 trigger) {
    s32 step = 0;
    s32 speed;
    s32 rows;
    DebugMenuItem* item;

    if (trigger >= 0x91) {
        speed = 2;
    } else if (trigger >= 0x50) {
        speed = 1;
    } else {
        speed = 0;
    }
    rows = menu->count < menu->rows ? menu->count : menu->rows;
    if (repeat & 8) {
        menu->cursor--;
        if (menu->wrap != 0) {
            if (menu->cursor < 0) {
                menu->cursor += menu->count;
                menu->top = menu->count - rows;
            }
            if (menu->cursor < menu->top) {
                menu->top = menu->cursor;
            }
        } else {
            if (menu->cursor < 0) {
                menu->cursor = 0;
            }
            if (menu->cursor < menu->top) {
                menu->top = menu->cursor;
            }
        }
    } else if (repeat & 4) {
        menu->cursor++;
        if (menu->wrap != 0) {
            if (menu->cursor >= menu->count) {
                menu->cursor -= menu->count;
                menu->top = 0;
            }
            while (menu->cursor - menu->top >= rows) {
                menu->top++;
            }
        } else {
            if (menu->cursor >= menu->count) {
                menu->cursor = menu->count - 1;
            }
            while (menu->cursor - menu->top >= rows) {
                menu->top++;
            }
        }
    } else if (repeat & 1) {
        item = &menu->items[menu->cursor];
        step = -item->step[speed];
        if (item->value != NULL) {
            switch (item->type) {
            case 2:
                step += *(s8*)item->value;
                if (step < item->min) {
                    step = item->min;
                }
                *(s8*)item->value = step;
                break;
            case 3:
            case 4:
            case 5:
                step += *(u8*)item->value;
                if (step < item->min) {
                    step = item->min;
                }
                *(u8*)item->value = step;
                break;
            case 6:
            case 7:
            case 8:
                break;
            default:
                step += *(s32*)item->value;
                if (step < item->min) {
                    step = item->min;
                }
                *(s32*)item->value = step;
                break;
            }
        }
    } else if (repeat & 2) {
        item = &menu->items[menu->cursor];
        step = item->step[speed];
        if (item->value != NULL) {
            switch (item->type) {
            case 2:
                step += *(s8*)item->value;
                if (step > item->max) {
                    step = item->max;
                }
                *(s8*)item->value = step;
                break;
            case 3:
            case 4:
            case 5:
                step += *(u8*)item->value;
                if (step > item->max) {
                    step = item->max;
                }
                *(u8*)item->value = step;
                break;
            case 6:
            case 7:
            case 8:
                break;
            default:
                step += *(s32*)item->value;
                if (step > item->max) {
                    step = item->max;
                }
                *(s32*)item->value = step;
                break;
            }
        }
    }
    item = &menu->items[menu->cursor];
    if (item->callback != NULL) {
        if (item->value != NULL) {
            if (repeat & item->mask) {
                return item->callback(menu, repeat);
            }
        } else {
            switch (item->type) {
            case 6:
                if (held & item->mask) {
                    return item->callback(menu, held);
                }
                break;
            case 7:
                if (pressed & item->mask) {
                    return item->callback(menu, pressed);
                }
                break;
            case 8:
                if (repeat & item->mask) {
                    return item->callback(menu, repeat);
                }
                break;
            }
        }
    }
    return 0;
}

// .text:0x80048764 size:0xBC
void OrderChangeMenuStep(void) {
    switch (gMenuState->substep) {
    case 0:
        if (gPadStep.active[0] == 0 && gPadStep.active[1] == 0) {
            OpenPauseMenuSelection(0x1000, -1, 0);
            gMenuState->substep++;
        }
        break;
    case 1:
        break;
    }
}

// .text:0x800486E0 size:0x84
void OpenPauseMenuSelection(s32 priority, s8 team, u8 player) {
    InsertQueue(pauseMenuSelection, priority);
    gPauseMenu.pause.state = 0;
    gPauseMenu.pause.team = team;
    gPauseMenu.pause._0A = 0;
    if (g_d_GameSettings._06 != 2) {
        gPauseMenu.pause.player = 0;
    } else {
        gPauseMenu.pause.player = player;
    }
}

// .text:0x80047FE4 size:0x6FC
void pauseMenuSelection(void) {
    PadButtons pad;
    s32 i;
    u8 kind;

    switch (gPauseMenu.pause.state) {
    case 0:
        PauseMenuSelectionInit();
        break;
    case 1:
        gPauseMenu.pause.slot[0] = gPauseMenu.pause.slot[1] = 0;
        gPauseMenu.pause._12[0] = gPauseMenu.pause._12[1] = 0;
        gPauseMenu.pause.state++;
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            OrderChangeInput(i);
        }
        break;
    case 3:
        starMenuCursor();
        break;
    case 4:
        memset(&pad, 0, sizeof(pad));
        if (gPadStep.step[0] == 0) {
            pad.held = gPauseMenu.pads[gGameSetup.ports[0]].held;
            pad.pressed = gPauseMenu.pads[gGameSetup.ports[0]].pressed;
            pad.repeat = gPauseMenu.pads[gGameSetup.ports[0]].repeat;
            if (pad.pressed & 0x200) {
                gPauseMenu.pause._45 = 3;
                sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
                gPauseMenu.pause.state = 10;
            }
        }
        break;
    case 5:
        challengeStarMenu();
        break;
    case 6:
        switch (lbl_803CBCC9) {
        case 0:
            InsertQueue(MessageWindowCreate, 0x3000);
            lbl_803CBCC9++;
            break;
        case 1:
            switch (MessageWindowPollYesNo(gGameSetup.pads[gGameSetup.ports[lbl_803CBD24._4]].pressed)) {
            case 0:
                break;
            case 1:
                MessageWindowRequestClose();
                break;
            case 3:
                characterSelectScreen(0);
                characterSelectScreen(1);
                PickRandomStadium();
                gScreenBanner._26 = 1;
                changeScene(0xF, 6);
                lbl_803CBD24._4 = 0;
                lbl_803CBCC9 = 0;
                gPauseMenu.pause.state = 10;
                break;
            case 2:
                MessageWindowRequestClose();
                break;
            case 4:
                lbl_803CBD24._4 = 0;
                lbl_803CBCC9 = 0;
                gPauseMenu.pause._27 = 0;
                gPauseMenu.pause.state = 2;
                break;
            }
            break;
        }
        break;
    case 10:
        if (gPauseMenu.pause._27 != 0) {
            gGameSetup._48AD = 1;
            gPadStep.mode = 0;
            memset(gPadStep.rows[0].port, 0, sizeof(gPadStep.rows[0].port));
            gPauseMenu.pause._16[0] = gPauseMenu.pause._16[1] = gPauseMenu.pause._18[0] = gPauseMenu.pause._18[1] = 0;
            LoopSound0Stop();
            PopSoundGroupsToBase();
            SpaniUnregister(0xF);
            SpaniUnregister(0x12);
            SpaniUnregister(9);
            SpaniUnregister(6);
            gGameSetup._48AF = 1;
            gGameSetup._48B1 = 1;
            gPauseMenu.pause._27 = 0;
            MenuSetState(4);
        } else {
            if (gScreenBanner._24 != 0) {
                break;
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                kind = gPauseMenu.pause.playerMode[gPauseMenu.pause.player];
                if (kind != 2 && kind != 3) {
                    for (i = 0; i < 9; i++) {
                        starMissionCompletionTracker.slots[i].charId = inMemRoster[0][i].stats.CharID;
                        starMissionCompletionTracker.slots[i].battingSlot = lbl_80354720[0][i].battingSlot;
                        starMissionCompletionTracker.slots[i].position = lbl_80354720[0][i].position;
                        starMissionCompletionTracker.slots[i]._4 =
                            inMemRoster[0][i].stats.BattingStance +
                            inMemRoster[0][i].stats.FieldingArm * 2;
                    }
                    gPauseMenu.pause._69 = 0;
                }
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_d_GameSettings._06 == 2 && gPauseMenu.pause.playerMode[gPauseMenu.pause.player] == 2 &&
                gPauseMenu.pause._45 != 0) {
                break;
            }
            gPauseMenu.pause._08[0] = 0;
            gPauseMenu.pause._04[0] = gPauseMenu.pause._04[1] = 0;
            gPauseMenu.pause._16[0] = gPauseMenu.pause._16[1] = gPauseMenu.pause._18[0] = gPauseMenu.pause._18[1] = 0;
            TeamLocateCaptains();
            if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                MenuSetState(0xD);
            } else if (g_d_GameSettings._06 == 2) {
                if (gPauseMenu.pause.playerMode[gPauseMenu.pause.player] == 2 ||
                    gPauseMenu.pause.playerMode[gPauseMenu.pause.player] == 3 ||
                    (gPadStep.active[0] == 0 && gPadStep.active[1] == 0)) {
                    gPauseMenu.pause._0A = 1;
                    gPauseMenu.pause._08[0] = 0;
                } else {
                    break;
                }
            } else {
                MenuSetState(0xC);
            }
        }
        kind = gPauseMenu.pause.playerMode[gPauseMenu.pause.player];
        if (kind != 2 && kind != 3) {
            gPauseMenu.pause._0C[1] = 1;
        }
        gPauseMenu.pause.state = 0;
        RemoveQueue();
        break;
    case 12:
        if (gPadStep.active[0] == 0 && gPadStep.active[1] == 0) {
            memset(gGameSetup._489B, 0, sizeof(gGameSetup._489B));
            gPauseMenu.pause._16[0] = gPauseMenu.pause._16[1] = 0;
            gPauseMenu.pause._0C[1] = 1;
            gPauseMenu.pause.state = 13;
        }
        break;
    case 13:
        gPauseMenu.pause.state = 0;
        gPauseMenu.pause._29[0] = gPauseMenu.pause._29[1] = 0;
        gPauseMenu.pause._16[0] = gPauseMenu.pause._16[1] = gPauseMenu.pause._18[0] = gPauseMenu.pause._18[1] = 0;
        lbl_803C5EA4._36 = 1;
        lbl_803C5EA4._37 = lbl_803C5EA4._38;
        lbl_803C5EA4._38 = 0;
        MenuSetState(10);
        RemoveQueue();
        break;
    case 14:
        if (gPadStep.active[0] == 0 && gPadStep.active[1] == 0) {
            gPauseMenu.pause.state = 10;
        }
        break;
    }
}

// .text:0x80047CE0 size:0x304
void PauseMenuSelectionInit(void) {
    s32 i;
    u8 kind;

    gGameSetup._4720[0] = 0;
    gGameSetup._4720[1] = 0;
    for (i = 0; i < 2; i++) {
        gPauseMenu.pause._1A[i] = g_d_GameSettings._06 == 2 ? TRUE : FALSE;
    }
    gPauseMenu.pause._06[0] = gPauseMenu.pause._06[1] = 0xFF;
    gPauseMenu.pause._04[0] = gPauseMenu.pause._04[1] = 0;
    gPauseMenu.pause._08[1] = gPauseMenu.pause._08[0] = 0;
    gPauseMenu.pause._0B = 0;
    gPauseMenu.pause.slot[0] = gPauseMenu.pause.slot[1] = gPauseMenu.pause.prevSlot[0] = gPauseMenu.pause.prevSlot[1] = 0;
    gPauseMenu.pause._12[0] = gPauseMenu.pause._12[1] = gPauseMenu.pause._14[0] = gPauseMenu.pause._14[1] = 0;
    gPauseMenu.pause._1A[0] = gPauseMenu.pause._1A[1] = gPauseMenu.pause._1C[0] = gPauseMenu.pause._1C[1] = 0;
    gPauseMenu.pause._16[0] = gPauseMenu.pause._16[1] = 0;
    gPauseMenu.pause._1E[0] = gPauseMenu.pause._1E[1] = 0;
    gPauseMenu.pause._20[0] = gPauseMenu.pause._20[1] = 0;
    gGameSetup.setupFlags[5] = 1;
    gPadStep.teamForPort[0] = 0;
    gPadStep.teamForPort[1] = 1;
    if (g_d_GameSettings._06 != 2) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE && gMenuState->previousStep == 10) {
            characterSelectScreen(0);
            characterSelectScreen(1);
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && starMissionCompletionTracker._4445 == 0) {
            FillEmptyRosterSlots();
            unsure_FillRosterPositions(1);
            characterSelectScreen(1);
        }
        gPauseMenu.pause.playerMode[1] = 0;
        gPauseMenu.pause.playerMode[gPauseMenu.pause.player] = 0;
        lbl_803C5EA4._36 = 1;
        lbl_803C5EA4._37 = lbl_803C5EA4._38;
        lbl_803C5EA4._38 = 1;
    } else if (gPauseMenu.pause.playerMode[gPauseMenu.pause.player] == 0) {
        gPauseMenu.pause._1A[0] = gPauseMenu.pause._1A[1] = 1;
    } else {
        gPauseMenu.pause._1A[0] = gPauseMenu.pause._1A[1] = 0;
    }
    SetMenuNumber();
    if (g_d_GameSettings._06 != 2 && gMenuState->previousStep != 10 && g_d_GameSettings._10 == 0 &&
        g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        gPauseMenu.pause._0B = 1;
        gPauseMenu.pause._16[0] = 1;
        RequestMovie(0, 0x39);
        RequestMovie(1, 0x39);
        gPauseMenu.pause.state = 1;
        return;
    }
    kind = gPauseMenu.pause.playerMode[gPauseMenu.pause.player];
    if (kind != 2 && kind != 3) {
        RequestMovie(0, 0x38);
        if (g_d_GameSettings._06 != 2) {
            RequestMovie(1, 0x38);
        } else if (g_d_GameSettings._06 == 2) {
            RequestMovie(1, 0x38);
        }
        gPauseMenu.pause.state = 1;
    } else if (kind == 2) {
        gPauseMenu.pause._45 = 1;
        gPauseMenu.pause.state = 4;
    } else {
        gPauseMenu.pause._5A = 1;
        gPauseMenu.pause.state = 5;
    }
}

// .text:0x800471F4 size:0xAEC
u8 OrderChangeSwapBatter(u8 mode, u8 player) {
    s32 i;
    u8 tmp;

    if (mode == 0) {
        for (i = 0; i < 9; i++) {
            if (i == gPauseMenu.pause.slot[player] - 1) {
                lbl_803CBCCC[player] = i;
                copyRosterEntry(&lbl_803C5144[player], &inMemRoster[player][lbl_803CBCCC[player]]);
                lbl_803CBCD0[player].position = lbl_80354720[player][lbl_803CBCCC[player]].position;
                memcpy(lbl_802E4B14[player], gGameSetup._47F9[player][lbl_803CBCCC[player]], 9);
                memcpy(lbl_802E4B00[player], gGameSetup._489B[player], 9);
            }
        }
    } else {
        for (i = 0; i < 9; i++) {
            if (i == gPauseMenu.pause.slot[player] - 1) {
                if (gPauseMenu.pause._1A[player] == 0) {
                    copyRosterEntry(&inMemRoster[player][lbl_803CBCCC[player]], &inMemRoster[player][i]);
                    lbl_80354720[player][lbl_803CBCCC[player]].position = lbl_80354720[player][i].position;
                    memcpy(gGameSetup._47F9[player][lbl_803CBCCC[player]], gGameSetup._47F9[player][i], 9);
                    copyRosterEntry(&inMemRoster[player][i], &lbl_803C5144[player]);
                    lbl_80354720[player][i].position = lbl_803CBCD0[player].position;
                    tmp = lbl_802E4B14[player][i];
                    lbl_802E4B14[player][i] = lbl_802E4B14[player][lbl_803CBCCC[player]];
                    lbl_802E4B14[player][lbl_803CBCCC[player]] = tmp;
                    memcpy(gGameSetup._47F9[player][i], lbl_802E4B14[player], 9);
                    tmp = lbl_802E4B00[player][i];
                    lbl_802E4B00[player][i] = lbl_802E4B00[player][lbl_803CBCCC[player]];
                    lbl_802E4B00[player][lbl_803CBCCC[player]] = tmp;
                    memcpy(gGameSetup._489B[player], lbl_802E4B00[player], 9);
                    gPauseMenu.swap[player][0] = lbl_803CBCCC[player];
                    gPauseMenu.swap[player][1] = i;
                } else {
                    gPauseMenu.swap[player][0] = lbl_803CBCCC[player];
                    lbl_80354720[player][lbl_803CBCCC[player]].position = lbl_80354720[player][i].position;
                    gPauseMenu.swap[player][1] = i;
                    lbl_80354720[player][i].position = lbl_803CBCD0[player].position;
                }
            }
        }
    }
    return lbl_803CBCCC[player];
}

// .text:0x8004617C size:0x1078
void OrderChangeInput(s32 team) {
    PadButtons pad;
    s32 i;
    s32 player;
    u8 locked;
    s8 slot;

    if (gPadStep.active[0] != 0 || gPadStep.active[1] != 0) {
        return;
    }
    if (g_d_GameSettings._06 != 2) {
        if (g_d_GameSettings._10 == 1) {
            if (team > 1) {
                return;
            }
            player = team;
        } else if (g_d_GameSettings._10 == 0) {
            if (team != 0) {
                return;
            }
            if (gPauseMenu.pause._0B == 0) {
                player = 0;
            } else {
                player = 1;
            }
        }
    } else {
        player = team;
    }
    memset(&pad, 0, sizeof(pad));
    pad.held = gPauseMenu.pause.team == -1 ? gGameSetup.pads[team].held : gPauseMenu.pads[team].held;
    pad.pressed = gPauseMenu.pause.team == -1 ? gGameSetup.pads[team].pressed : gPauseMenu.pads[team].pressed;
    pad.repeat = gPauseMenu.pause.team == -1 ? gGameSetup.pads[team].repeat : gPauseMenu.pads[team].repeat;
    locked = gPauseMenu.pause._16[player];
    if (locked != 0) {
        pad.held &= 0x200;
        pad.pressed &= 0x200;
        pad.repeat &= 0x200;
    }
    if (pad.pressed & 0x10) {
        if (gPauseMenu.pause._29[player] != 0) {
            gPauseMenu.pause._29[player] = 0;
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
        } else if (gPauseMenu.pause.slot[player] != 0) {
            gPauseMenu.pause._29[player] = 1;
            gPauseMenu.pause._2D[player] = 1;
            gPauseMenu.pause._2F[player] = 0;
            sndFXStartEx(0x1BF, gSfxVolumes[8], 0x3F, 0);
        }
    } else if (pad.repeat & 8) {
        if (gPauseMenu.pause._29[player] == 0 && (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || gPauseMenu.pause._38 == 0) && locked == 0) {
            OrderChangeCursorVertical(0, player);
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        }
    } else if (pad.repeat & 4) {
        if (gPauseMenu.pause._29[player] == 0 && (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || gPauseMenu.pause._38 == 0) && locked == 0) {
            OrderChangeCursorVertical(1, player);
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        }
    } else if (pad.repeat & 1) {
        if (gPauseMenu.pause._29[player] != 0) {
            if (gPauseMenu.pause._2F[player] == 1) {
                gPauseMenu.pause._2F[player] = 0;
                gPauseMenu.pause._2B[player] = 0;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        } else if ((g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || gPauseMenu.pause._38 == 0) && locked == 0) {
            OrderChangeCursorPosition(0, player);
        }
    } else if (pad.repeat & 2) {
        if (gPauseMenu.pause._29[player] != 0) {
            if (gPauseMenu.pause._2F[player] == 0) {
                gPauseMenu.pause._2F[player] = 1;
                gPauseMenu.pause._2B[player] = 0;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        } else if ((g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || gPauseMenu.pause._38 == 0) && locked == 0) {
            OrderChangeCursorPosition(1, player);
        }
    } else if (pad.pressed & 0x20) {
        if (gPauseMenu.pause._29[player] != 0) {
            gPauseMenu.pause._29[player] = 0;
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
            return;
        }
        if (gPauseMenu.pause.playerMode[player] != 1 && (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || gPauseMenu.pause._38 == 0) && g_d_GameSettings._06 != 2 &&
            gPauseMenu.pause._1A[player] != 1) {
            gPauseMenu.pause._1C[(u8)player] = gPauseMenu.pause._1A[(u8)player];
            if (g_d_GameSettings._06 != 2) {
                gPauseMenu.pause._12[(u8)player]++;
                if ((s8)gPauseMenu.pause._12[(u8)player] > 1) {
                    gPauseMenu.pause._12[(u8)player] = 1;
                }
                if (gPauseMenu.pause._1A[(u8)player] != 1) {
                    gPauseMenu.pause._1A[(u8)player] = 1;
                }
                RequestMovie((u8)player, 0x3C);
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                return;
            }
            sndFXStartEx(0x1BA, gSfxVolumes[3], 0x3F, 0);
        }
    } else if (pad.pressed & 0x40) {
        if (gPauseMenu.pause._29[player] != 0) {
            gPauseMenu.pause._29[player] = 0;
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
            return;
        }
        if (gPauseMenu.pause.playerMode[player] != 1 && (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || gPauseMenu.pause._38 == 0) && g_d_GameSettings._06 != 2 &&
            gPauseMenu.pause._1A[player] != 0) {
            gPauseMenu.pause._1C[(u8)player] = gPauseMenu.pause._1A[(u8)player];
            if (g_d_GameSettings._06 != 2) {
                gPauseMenu.pause._12[(u8)player]--;
                if ((s8)gPauseMenu.pause._12[(u8)player] < 0) {
                    gPauseMenu.pause._12[(u8)player] = 0;
                }
                if (gPauseMenu.pause._1A[(u8)player] != 0) {
                    gPauseMenu.pause._1A[(u8)player] = 0;
                }
                RequestMovie((u8)player, 0x3C);
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                return;
            }
            sndFXStartEx(0x1BA, gSfxVolumes[3], 0x3F, 0);
        }
    } else if (pad.pressed & 0x400) {
        if (gPauseMenu.pause._29[player] != 0) {
            gPauseMenu.pause._29[player] = 0;
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
            return;
        }
        if (gPauseMenu.pause.slot[player] != 0 && gPauseMenu.pause.playerMode[player] != 1 && (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || gPauseMenu.pause._38 == 0) &&
            g_d_GameSettings._06 != 2 && locked == 0) {
            gPauseMenu.pause._20[player] = 1;
        }
    } else if (pad.pressed & 0x800) {
        if (gPauseMenu.pause._29[player] != 0) {
            gPauseMenu.pause._29[player] = 0;
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
            return;
        }
        slot = gPauseMenu.pause.slot[player];
        if (slot != 0 && g_d_GameSettings._06 != 2) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                if (gPauseMenu.pause._39[0] == 0) {
                    gPauseMenu.pause.charId = inMemRoster[0][gPauseMenu.pause.slot[0] - 1].stats.CharID;
                    gPauseMenu.pause._39[0] = 1;
                    gPauseMenu.pause._39[1] = 1;
                    gPauseMenu.pause.prevStarCursor = 0;
                    gPauseMenu.pause.starCursor = 0;
                    gPauseMenu.pause._3C = 1;
                    gPauseMenu.pause.state = 3;
                    sndFXStartEx(0x1BF, gSfxVolumes[8], 0x3F, 0);
                }
            } else if (lbl_80361B20[inMemRoster[player][slot - 1].stats.CharID] != 0 &&
                   gPauseMenu.pause._66[player] == 0) {
                gPauseMenu.pause._66[player] = 1;
                sndFXStartEx(0x1BF, gSfxVolumes[8], 0x3F, 0);
            }
        }
    } else if (pad.pressed & 0x100) {
        if (gPauseMenu.pause._29[player] != 0) {
            gPauseMenu.pause._29[player] = 0;
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
            return;
        }
        if (locked != 0 || gPadStep.active[0] != 0 || gPadStep.active[1] != 0) {
            return;
        }
        if (g_d_GameSettings._06 == 2 && gPauseMenu.pause.slot[player] != 0 && gPauseMenu.pause.playerMode[player] == 1) {
            sndFXStartEx(0x1BA, gSfxVolumes[3], 0x3F, 0);
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && gPauseMenu.pause._38 != 0 && lbl_80361B20[0xE4] == 0) {
            gPauseMenu.pause._38 = 0;
            gPauseMenu.pause._33 = 1;
            RequestMovie(0, 0x46);
            sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
            return;
        }
        slot = gPauseMenu.pause.slot[player];
        if (slot == 0) {
            if (gPauseMenu.pause._16[0] != 0 && gPauseMenu.pause._16[1] != 0) {
                gPauseMenu.pause.state = 14;
            }
            if (gPauseMenu.pause.slot[player] != 0) {
                sndFXStartEx(0x1BA, gSfxVolumes[3], 0x3F, 0);
                return;
            }
            if (g_d_GameSettings._06 == 2) {
                RequestMovie(player, 0x43);
                gPauseMenu.pause.state = 14;
            } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                RequestMovie(0, 0x43);
                gPauseMenu.pause.state = 14;
            } else if (g_d_GameSettings._10 == 0 && gPauseMenu.pause._16[0] == 0) {
                if (g_d_GameSettings._06 == 2) {
                    gPauseMenu.pause.state = 10;
                    RequestMovie(player, 0x33);
                } else {
                    gPauseMenu.pause._08[0] = 1;
                    gPauseMenu.pause._04[player] = 0;
                    gPauseMenu.pause._0B = 1;
                    gPauseMenu.pause._16[0] = 1;
                    RequestMovie(player, 0x3F);
                }
                gPauseMenu.pause._16[0] = 1;
            } else if (g_d_GameSettings._10 == 0 && gPauseMenu.pause._16[1] == 0) {
                gPauseMenu.pause._16[1] = 1;
                if (gPauseMenu.pause._16[0] != 0 && gPauseMenu.pause._16[1] != 0) {
                    RequestMovie(0, 0x43);
                    RequestMovie(1, 0x43);
                    gPauseMenu.pause.state = 14;
                }
            } else if (g_d_GameSettings._10 == 1) {
                gPauseMenu.pause._16[player] = 1;
                if (gPauseMenu.pause._16[0] != 0 && gPauseMenu.pause._16[1] != 0) {
                    if (gPauseMenu.pause._18[player ^ 1] != 0) {
                        gPauseMenu.pause._16[player] = 0;
                        return;
                    }
                    RequestMovie(0, 0x43);
                    RequestMovie(1, 0x43);
                    gPauseMenu.pause.state = 14;
                } else {
                    gPauseMenu.pause._18[player] = 1;
                    RequestMovie(player, 0x41);
                }
            }
        } else if (gPauseMenu.pause._04[player] == 0) {
            gPauseMenu.pause.prevSlot[player] = slot;
            gPauseMenu.pause._06[player] = OrderChangeSwapBatter(gPauseMenu.pause._04[player], player);
            gPauseMenu.pause._04[player] = 1;
            RequestMovie(player, 0x3B);
            lbl_803CBCC8 = 1;
        } else {
            gPauseMenu.pause.prevSlot[player] = slot;
            gPauseMenu.pause._06[player] = OrderChangeSwapBatter(gPauseMenu.pause._04[player], player);
            gPauseMenu.pause._04[player] = 0;
            RequestMovie(player, 0x3B);
            gPauseMenu.pause._1E[player] = 1;
        }
        sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
    } else if (pad.pressed & 0x200) {
        if (gPauseMenu.pause._29[player] != 0) {
            gPauseMenu.pause._29[player] = 0;
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && gPauseMenu.pause._38 != 0) {
            gPauseMenu.pause._38 = 0;
            gPauseMenu.pause._33 = 1;
            RequestMovie(0, 0x46);
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
            return;
        }
        if (gPauseMenu.pause._04[player] != 0) {
            gPauseMenu.pause._16[player] = 0;
            gPauseMenu.pause._04[player] = 0;
            if (gPauseMenu.pause.slot[player] != gPauseMenu.pause.prevSlot[player]) {
                RequestMovie(player, 0x44);
            } else {
                gPauseMenu.pause._06[player] = 0xFF;
            }
        } else if (gPauseMenu.pause.slot[player] == 0) {
            if (gPauseMenu.pause._04[player] != 0) {
                gPauseMenu.pause._04[player] = 0;
                RequestMovie(player, 0x3B);
            } else if (gPauseMenu.pause.slot[player] != 0) {
                gPauseMenu.pause._14[player] = gPauseMenu.pause._12[player];
                gPauseMenu.pause.slot[player] = 0;
                RequestMovie(player, 0x3C);
            } else if (g_d_GameSettings._10 == 0 && gPauseMenu.pause._0B != 0) {
                gPauseMenu.pause._16[0] = 0;
                gPauseMenu.pause._12[gPauseMenu.pause._0B] = 0;
                gPauseMenu.pause.slot[gPauseMenu.pause._0B] = 0;
                gPauseMenu.pause._0B = 0;
                gPauseMenu.pause._08[0] = 0;
                gPauseMenu.pause._12[gPauseMenu.pause._0B] = 0;
                gPauseMenu.pause.slot[gPauseMenu.pause._0B] = 0;
                RequestMovie(player, 0x40);
            } else if (locked != 0) {
                RequestMovie(player, 0x42);
                gPauseMenu.pause._16[player] = 0;
                gPauseMenu.pause._18[player] = 0;
            } else {
                for (i = 0; i < 2; i++) {
                    gPauseMenu.pause._12[i] = 0;
                    gPauseMenu.pause.slot[i] = 0;
                }
                gPauseMenu.pause._0B = 0;
                if (g_d_GameSettings._06 != 2) {
                    RequestMovie(0, 0x3A);
                    RequestMovie(1, 0x3A);
                    gPauseMenu.pause.state = 12;
                } else {
                    RequestMovie(player, 0x43);
                    gPauseMenu.pause.state = 14;
                }
            }
        } else if (gPauseMenu.pause.slot[player] != 0) {
            gPauseMenu.pause.prevSlot[player] = gPauseMenu.pause.slot[player];
            gPauseMenu.pause.slot[player] = 0;
            RequestMovie(player, 0x3E);
        } else if (gPauseMenu.pause._08[0] != 0) {
            gPauseMenu.pause._08[0] = 0;
            gPauseMenu.pause.slot[player] = 0;
            gPauseMenu.pause._16[player] = 0;
        } else if (g_d_GameSettings._06 == 2) {
            gPauseMenu.pause.state = 10;
            RequestMovie(0, 0x33);
        } else {
            gPauseMenu.pause._16[player] = 0;
            gPauseMenu.pause.state = 12;
            RequestMovie(player, 0x33);
        }
        sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
    }
}

static inline s8 FindEmptySlot(u8 team) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (lbl_80354720[team][i].position == 0) {
            return i + 1;
        }
    }
    OSPanic("orderchange.c", 3433, "//OZ 戻り値がありません\b");
    return 0;
}

// .text:0x80044C98 size:0x14E4
void OrderChangeCursorVertical(u8 dir, u8 player) {
    gPauseMenu.pause.prevSlot[player] = gPauseMenu.pause.slot[player];
    if (dir == 0) {
        if (gPauseMenu.pause._1A[player] == 0) {
            gPauseMenu.pause.slot[player]--;
            if (gPauseMenu.pause._04[player] != 0 && gPauseMenu.pause.slot[player] < 1) {
                gPauseMenu.pause.slot[player] = 9;
                RequestMovie(player, 0x3B);
                return;
            }
            if (gPauseMenu.pause.prevSlot[player] == 0) {
                gPauseMenu.pause.slot[player] = 9;
                RequestMovie(player, 0x3D);
                return;
            }
            if (gPauseMenu.pause.slot[player] == 0) {
                RequestMovie(player, 0x3E);
                return;
            }
            RequestMovie(player, 0x3B);
            return;
        }
        if (gPauseMenu.pause.prevSlot[player] == 0) {
            gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 1);
            RequestMovie(player, 0x3D);
            return;
        }
        switch (lbl_80354720[player][gPauseMenu.pause.slot[player] - 1].position) {
            case 0:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 5);
                break;
            case 1:
                gPauseMenu.pause.slot[player] = FindEmptySlot(player);
                break;
            case 2:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 8);
                break;
            case 3:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 7);
                break;
            case 4:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 6);
                break;
            case 5:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 7);
                break;
            case 6:
                if (gPauseMenu.pause._04[player] != 0) {
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                    RequestMovie(player, 0x3B);
                } else {
                    gPauseMenu.pause.slot[player] = 0;
                    RequestMovie(player, 0x3E);
                }
                break;
            case 8:
                if (gPauseMenu.pause._04[player] != 0) {
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                    RequestMovie(player, 0x3B);
                } else {
                    gPauseMenu.pause.slot[player] = 0;
                    RequestMovie(player, 0x3E);
                }
                break;
            case 7:
                if (gPauseMenu.pause._04[player] != 0) {
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 1);
                    RequestMovie(player, 0x3B);
                } else {
                    gPauseMenu.pause.slot[player] = 0;
                    RequestMovie(player, 0x3E);
                }
                break;
        }
        if (gPauseMenu.pause.slot[player] != 0 && gPauseMenu.pause.prevSlot[player] != gPauseMenu.pause.slot[player]) {
            RequestMovie(player, 0x3B);
        }
    } else {
        if (gPauseMenu.pause._1A[player] == 0) {
            gPauseMenu.pause.slot[player]++;
            if (gPauseMenu.pause._04[player] != 0 && gPauseMenu.pause.slot[player] == 10) {
                gPauseMenu.pause.slot[player] = 1;
                RequestMovie(player, 0x3B);
                return;
            }
            if (gPauseMenu.pause.slot[player] == 10) {
                gPauseMenu.pause.slot[player] = 0;
                RequestMovie(player, 0x3E);
                return;
            }
            if (gPauseMenu.pause.prevSlot[player] == 0) {
                RequestMovie(player, 0x3D);
                return;
            }
            RequestMovie(player, 0x3B);
            return;
        }
        if (gPauseMenu.pause.prevSlot[player] == 0) {
            gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 7);
            RequestMovie(player, 0x3D);
            return;
        }
        switch (lbl_80354720[player][gPauseMenu.pause.slot[player] - 1].position) {
            case 0:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 1);
                break;
            case 2:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 1);
                break;
            case 4:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 1);
                break;
            case 3:
                gPauseMenu.pause.slot[player] = FindEmptySlot(player);
                break;
            case 5:
                gPauseMenu.pause.slot[player] = FindEmptySlot(player);
                break;
            case 7:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 5);
                break;
            case 6:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                break;
            case 8:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                break;
            case 1:
                if (gPauseMenu.pause._04[player] != 0) {
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 7);
                    RequestMovie(player, 0x3B);
                } else {
                    gPauseMenu.pause.slot[player] = 0;
                    RequestMovie(player, 0x3E);
                }
                break;
        }
        if (gPauseMenu.pause.slot[player] != 0 && gPauseMenu.pause.prevSlot[player] != gPauseMenu.pause.slot[player]) {
            RequestMovie(player, 0x3B);
        }
    }
}

// .text:0x80043880 size:0x1418
void OrderChangeCursorPosition(u8 dir, u8 player) {
    if (gPauseMenu.pause.slot[player] != 0 && (g_d_GameSettings._06 != 2 || gPauseMenu.pause._1A[player] == 1) &&
        (gPauseMenu.pause._1A[player] == 1 || g_d_GameSettings._06 == 2)) {
        gPauseMenu.pause._14[player] = gPauseMenu.pause._12[player];
        if (dir == 0) {
            if (gPauseMenu.pause.slot[player] != 0 && gPauseMenu.pause._1A[player] == 1) {
                gPauseMenu.pause.prevSlot[player] = gPauseMenu.pause.slot[player];
                switch (lbl_80354720[player][gPauseMenu.pause.slot[player] - 1].position) {
                case 0:
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                    break;
                case 1:
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                    break;
                case 2:
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 3);
                    break;
                case 3:
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 5);
                    break;
                case 7:
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 6);
                    break;
                case 8:
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 7);
                    break;
                case 4:
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                    break;
                case 5:
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                    break;
                case 6:
                    gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 8);
                    break;
                }
                if (gPauseMenu.pause.prevSlot[player] != gPauseMenu.pause.slot[player]) {
                    RequestMovie(player, 0x3B);
                }
            }
        } else if (gPauseMenu.pause.slot[player] == 0) {
            if (g_d_GameSettings._06 != 2) {
                gPauseMenu.pause._12[player]++;
                if (gPauseMenu.pause._1A[player] > 1) {
                    gPauseMenu.pause._1A[player] = 1;
                }
                switch (gPauseMenu.pause._1A[player]) {
                case 0:
                    gPauseMenu.pause._1A[player] = 0;
                    break;
                case 1:
                    gPauseMenu.pause._1A[player] = 1;
                    break;
                }
                RequestMovie(player, 0x3C);
            } else {
                sndFXStartEx(0x1BA, gSfxVolumes[3], 0x3F, 0);
                return;
            }
        } else if (gPauseMenu.pause.slot[player] != 0 && gPauseMenu.pause._1A[player] == 1) {
            gPauseMenu.pause.prevSlot[player] = gPauseMenu.pause.slot[player];
            switch (lbl_80354720[player][gPauseMenu.pause.slot[player] - 1].position) {
            case 0:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                break;
            case 1:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                break;
            case 4:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 5);
                break;
            case 5:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 3);
                break;
            case 6:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 7);
                break;
            case 7:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 8);
                break;
            case 8:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 6);
                break;
            case 2:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                break;
            case 3:
                gPauseMenu.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                break;
            }
            if (gPauseMenu.pause.prevSlot[player] != gPauseMenu.pause.slot[player]) {
                RequestMovie(player, 0x3B);
            }
        }
        if (dir == 0) {
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        } else {
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        }
    }
}

// .text:0x8004338C size:0x4F4
void starMenuCursor(void) {
    PadButtons pad;
    u8 count;
    u8 single = FALSE;
    s8 kind;

    memset(&pad, 0, sizeof(pad));
    pad.held = g_d_GameSettings._06 == 2 ? gPauseMenu.pads[gGameSetup.ports[0]].held : gGameSetup.pads[0].held;
    pad.pressed =
        g_d_GameSettings._06 == 2 ? gPauseMenu.pads[gGameSetup.ports[0]].pressed : gGameSetup.pads[0].pressed;
    pad.repeat =
        g_d_GameSettings._06 == 2 ? gPauseMenu.pads[gGameSetup.ports[0]].repeat : gGameSetup.pads[0].repeat;
    kind = starMissionCompletionTracker.characters[gPauseMenu.pause.baseCharId].variantClassification;
    count = lbl_8010B42C[kind];
    if (kind == 3) {
        single = TRUE;
    }
    if (pad.repeat & 8) {
        if (!single) {
            gPauseMenu.pause.prevStarCursor = gPauseMenu.pause.starCursor;
            gPauseMenu.pause.starCursor -= count / 2;
            if (gPauseMenu.pause.starCursor < 0) {
                gPauseMenu.pause.starCursor += count;
            }
            if (gPauseMenu.pause.prevStarCursor != gPauseMenu.pause.starCursor) {
                gPauseMenu.pause._3C = 2;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        }
    } else if (pad.repeat & 4) {
        if (!single) {
            gPauseMenu.pause.prevStarCursor = gPauseMenu.pause.starCursor;
            gPauseMenu.pause.starCursor += count / 2;
            if (gPauseMenu.pause.starCursor >= count) {
                gPauseMenu.pause.starCursor = gPauseMenu.pause.starCursor - count;
            }
            if (gPauseMenu.pause.prevStarCursor != gPauseMenu.pause.starCursor) {
                gPauseMenu.pause._3C = 2;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        }
    } else if (pad.repeat & 1) {
        if (!single) {
            gPauseMenu.pause.prevStarCursor = gPauseMenu.pause.starCursor;
            gPauseMenu.pause.starCursor--;
            if (gPauseMenu.pause.starCursor < 0 && gPauseMenu.pause.starCursor < count / 2) {
                gPauseMenu.pause.starCursor = count / 2 - 1;
            } else if (gPauseMenu.pause.starCursor < count / 2 && gPauseMenu.pause.starCursor >= count / 2 - 1) {
                gPauseMenu.pause.starCursor = count - 1;
            }
        } else {
            gPauseMenu.pause.prevStarCursor = gPauseMenu.pause.starCursor;
            gPauseMenu.pause.starCursor--;
            if (gPauseMenu.pause.starCursor < 0) {
                gPauseMenu.pause.starCursor = count - 1;
            }
        }
        if (gPauseMenu.pause.prevStarCursor != gPauseMenu.pause.starCursor) {
            gPauseMenu.pause._3C = 2;
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        }
    } else if (pad.repeat & 2) {
        if (!single) {
            gPauseMenu.pause.prevStarCursor = gPauseMenu.pause.starCursor;
            gPauseMenu.pause.starCursor++;
            if (gPauseMenu.pause.starCursor > count / 2 - 1 && gPauseMenu.pause.starCursor <= count / 2) {
                gPauseMenu.pause.starCursor = 0;
            } else if (gPauseMenu.pause.starCursor > count - 1 && gPauseMenu.pause.starCursor >= count / 2) {
                gPauseMenu.pause.starCursor = count / 2;
            }
        } else {
            gPauseMenu.pause.prevStarCursor = gPauseMenu.pause.starCursor;
            gPauseMenu.pause.starCursor++;
            if (gPauseMenu.pause.starCursor == count) {
                gPauseMenu.pause.starCursor = 0;
            }
        }
        if (gPauseMenu.pause.prevStarCursor != gPauseMenu.pause.starCursor) {
            gPauseMenu.pause._3C = 2;
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        }
    } else if (pad.pressed & 0x100 || pad.pressed & 0x200) {
        gPauseMenu.pause._3C = 3;
        if (pad.pressed & 0x100) {
            sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
        } else {
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
        }
        gPauseMenu.pause.state = 2;
    }
}

// .text:0x80042DE8 size:0x5A4
void challengeStarMenu(void) {
    PadButtons pad;
    u8 single = FALSE;
    s32 kind;

    memset(&pad, 0, sizeof(pad));
    if (gPauseMenu.pause._5A != 0) {
        return;
    }
    pad.held = gPauseMenu.pads[gGameSetup.ports[0]].held;
    pad.pressed = gPauseMenu.pads[gGameSetup.ports[0]].pressed;
    pad.repeat = gPauseMenu.pads[gGameSetup.ports[0]].repeat;
    kind = (u8)starMissionCompletionTracker.characters[gPauseMenu.pause.baseCharId].variantClassification;
    if (kind == 3) {
        single = TRUE;
    }
    if (pad.repeat & 8) {
        if (gPauseMenu.pause.inStars != 0) {
            if (!single) {
                gPauseMenu.pause.prevStar = gPauseMenu.pause.star;
                gPauseMenu.pause.star -= gPauseMenu.pause.starCount / 2;
                if (gPauseMenu.pause.star < 0) {
                    gPauseMenu.pause.star += gPauseMenu.pause.starCount;
                }
                if (gPauseMenu.pause.prevStar != gPauseMenu.pause.star) {
                    gPauseMenu.pause._5A = 4;
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
            }
        } else {
            gPauseMenu.pause.prevRow = gPauseMenu.pause.row;
            gPauseMenu.pause.row--;
            if (gPauseMenu.pause.row < 0) {
                gPauseMenu.pause.row = 8;
            }
            if (gPauseMenu.pause.prevRow != gPauseMenu.pause.row) {
                gPauseMenu.pause._5A = 3;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        }
    } else if (pad.repeat & 4) {
        if (gPauseMenu.pause.inStars != 0) {
            if (!single) {
                gPauseMenu.pause.prevStar = gPauseMenu.pause.star;
                gPauseMenu.pause.star += gPauseMenu.pause.starCount / 2;
                if (gPauseMenu.pause.star >= gPauseMenu.pause.starCount) {
                    gPauseMenu.pause.star = gPauseMenu.pause.star - gPauseMenu.pause.starCount;
                }
                if (gPauseMenu.pause.prevStar != gPauseMenu.pause.star) {
                    gPauseMenu.pause._5A = 4;
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
            }
        } else {
            gPauseMenu.pause.prevRow = gPauseMenu.pause.row;
            gPauseMenu.pause.row++;
            if (gPauseMenu.pause.row == 9) {
                gPauseMenu.pause.row = 0;
            }
            if (gPauseMenu.pause.prevRow != gPauseMenu.pause.row) {
                gPauseMenu.pause._5A = 3;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        }
    } else if (pad.repeat & 1) {
        if (gPauseMenu.pause.inStars != 0) {
            if (!single) {
                gPauseMenu.pause.prevStar = gPauseMenu.pause.star;
                gPauseMenu.pause.star--;
                if (gPauseMenu.pause.star < 0 && gPauseMenu.pause.star < gPauseMenu.pause.starCount / 2) {
                    gPauseMenu.pause.star = gPauseMenu.pause.starCount / 2 - 1;
                } else if (gPauseMenu.pause.star < gPauseMenu.pause.starCount / 2 && gPauseMenu.pause.star >= gPauseMenu.pause.starCount / 2 - 1) {
                    gPauseMenu.pause.star = gPauseMenu.pause.starCount - 1;
                }
            } else {
                gPauseMenu.pause.prevStar = gPauseMenu.pause.star;
                gPauseMenu.pause.star--;
                if (gPauseMenu.pause.star < 0) {
                    gPauseMenu.pause.star = gPauseMenu.pause.starCount - 1;
                }
            }
            if (gPauseMenu.pause.prevStar != gPauseMenu.pause.star) {
                gPauseMenu.pause._5A = 4;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        }
    } else if (pad.repeat & 2) {
        if (gPauseMenu.pause.inStars != 0) {
            if (!single) {
                gPauseMenu.pause.prevStar = gPauseMenu.pause.star;
                gPauseMenu.pause.star++;
                if (gPauseMenu.pause.star > gPauseMenu.pause.starCount / 2 - 1 && gPauseMenu.pause.star <= gPauseMenu.pause.starCount / 2) {
                    gPauseMenu.pause.star = 0;
                } else if (gPauseMenu.pause.star > gPauseMenu.pause.starCount - 1 && gPauseMenu.pause.star >= gPauseMenu.pause.starCount / 2) {
                    gPauseMenu.pause.star = gPauseMenu.pause.starCount / 2;
                }
            } else {
                gPauseMenu.pause.prevStar = gPauseMenu.pause.star;
                gPauseMenu.pause.star++;
                if (gPauseMenu.pause.star == gPauseMenu.pause.starCount) {
                    gPauseMenu.pause.star = 0;
                }
            }
            if (gPauseMenu.pause.prevStar != gPauseMenu.pause.star) {
                gPauseMenu.pause._5A = 4;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        }
    } else if (pad.pressed & 0x100) {
        if (gPauseMenu.pause.inStars == 0) {
            gPauseMenu.pause.inStars ^= 1;
            gPauseMenu.pause._5A = 5;
            sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
        }
    } else if (pad.pressed & 0x200) {
        if (gPauseMenu.pause.inStars == 0) {
            gPauseMenu.pause._5A = 2;
            gPauseMenu.pause.prevStar = 0;
            gPauseMenu.pause.star = 0;
            gPauseMenu.pause.prevRow = 0;
            gPauseMenu.pause.row = 0;
            gPauseMenu.pause.state = 10;
        } else {
            gPauseMenu.pause.inStars ^= 1;
            gPauseMenu.pause.prevStar = 0;
            gPauseMenu.pause.star = 0;
            gPauseMenu.pause._5A = 6;
        }
        sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
    }
}

// .text:0x80042DA8 size:0x40
s32 SlotObjStopAtFrame(SpaniTask* group, s32 index, s32 frame) {
    SpaniObj* sprite = gSlotTable[group->_14 + index].obj;

    if ((s32)(sprite->_5C >> 16) == frame) {
        sprite->_68 = SPANI_PLAY_MODE_STOP;
        return 1;
    }
    return 0;
}

// .text:0x80042D68 size:0x40
s32 SlotObjStopPastFrame(SpaniTask* group, s32 index, s32 frame) {
    SpaniObj* sprite = gSlotTable[group->_14 + index].obj;

    if ((s32)(sprite->_5C >> 16) >= frame) {
        sprite->_68 = SPANI_PLAY_MODE_STOP;
        return 1;
    }
    return 0;
}

// .text:0x80042D38 size:0x30
void MenuSetState(u16 scene) {
    gMenuState->previousStep = gMenuState->step;
    gMenuState->previousSubstep = gMenuState->substep;
    gMenuState->step = scene;
    gMenuState->substep = 0;
}

// .text:0x80042C44 size:0xF4
void sndFXRelated(u16 id) {
    switch (id) {
    case 3:
    case 0x20:
    case 0x40:
    case 0x400:
    case 0x800:
        break;
    case 0x100:
        sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
        break;
    case 0x200:
        sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
        break;
    case 1:
    case 2:
    case 4:
    case 8:
        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        break;
    }
}

// .text:0x80042BF0 size:0x54
s32 RandRangeInclusive(s32 min, s32 max) {
    s32 lo;
    s32 r;

    if (min == max) {
        return min;
    }
    if (min <= max) {
        lo = min;
    } else {
        lo = max;
        max = min;
    }
    r = (AdvanceMenuRandom() & 0xFFFF0000) >> 16;
    max = max - lo + 1;
    r %= max;
    return r + lo;
}

// .text:0x800426DC size:0x514
void transferStatsToInMemRoster(u8 team) {
    s32 slot;
    u8 t;
    u8 p;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        return;
    }
    slot = gPauseMenu.pause.slot[team] - 1;
    if (lbl_80361B20[inMemRoster[team][slot].stats.CharID] == 0) {
        return;
    }
    gGameSetup._4720[team]++;
    if (gGameSetup._4720[team] == 2) {
        gGameSetup._4720[team] = 0;
    }
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        gGameSetup._489B[team][slot] ^= 1;
        memcpy(lbl_802E4B00[team], gGameSetup._489B[team], 9);
    } else {
        gGameSetup._489B[0][slot] = 1;
    }
    if (gGameSetup._489B[team][slot] != 0) {
        inMemRoster[team][slot].stats.SlapContactSize += lbl_800E86F0[0];
        inMemRoster[team][slot].stats.ChargeContactSize += lbl_800E86F0[1];
        inMemRoster[team][slot].stats.SlapHitPower += lbl_800E86F0[2];
        inMemRoster[team][slot].stats.ChargeHitPower += lbl_800E86F0[3];
        inMemRoster[team][slot].stats.Speed += lbl_800E86F0[5];
        inMemRoster[team][slot].stats.ThrowingArm += lbl_800E86F0[6];
        inMemRoster[team][slot].stats.BuntingContactSize += lbl_800E86F0[4];
        inMemRoster[team][slot].stats.CurveBallSpeed += lbl_800E86F0[7];
        inMemRoster[team][slot].stats.FastBallSpeed += lbl_800E86F0[8];
        inMemRoster[team][slot].stats.cursedBall += lbl_800E86F0[9];
        inMemRoster[team][slot].stats.Curve += lbl_800E86F0[10];
        inMemRoster[team][slot].stats.curveControl += lbl_800E86F0[11];
        inMemRoster[team][slot].stats.BattingStatBar += 2;
        if (inMemRoster[team][slot].stats.BattingStatBar > 10) {
            inMemRoster[team][slot].stats.BattingStatBar = 10;
        }
        inMemRoster[team][slot].stats.PitchingStatBar += 2;
        if (inMemRoster[team][slot].stats.PitchingStatBar > 10) {
            inMemRoster[team][slot].stats.PitchingStatBar = 10;
        }
        inMemRoster[team][slot].stats.RunningStatBar += 2;
        if (inMemRoster[team][slot].stats.RunningStatBar > 10) {
            inMemRoster[team][slot].stats.RunningStatBar = 10;
        }
        inMemRoster[team][slot].stats.FieldingStatBar += 2;
        if (inMemRoster[team][slot].stats.FieldingStatBar > 10) {
            inMemRoster[team][slot].stats.FieldingStatBar = 10;
        }
    } else {
        t = inMemRoster[team][slot].stats.CharID / 9;
        p = inMemRoster[team][slot].stats.CharID % 9;
        copyRosterEntry(&inMemRoster[team][slot], &gGameSetup.chars[t][p]);
    }
}

// .text:0x80042598 size:0x144
s32 FindBattingSlotByPosition(u8 team, s32 charId) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (charId == lbl_80354720[team][i].position) {
            return i + 1;
        }
    }
    OSPanic("orderchange.c", 3433, "//OZ 戻り値がありません\b");
    return 0;
}
