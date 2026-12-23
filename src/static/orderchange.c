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
#include "static/static_8004157C.h"
#include "static/spani_default.h"
#include "static/spani_work.h"
#include "static/static_80062578.h"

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

extern u8 lbl_800EFBA4[16];

u8 lbl_802E4B14[2][9];
u8 lbl_802E4B00[2][9];

extern void characterSelectScreen(s32 team);
extern void unsure_FillRosterPositions(s32 team);
extern void SetMenuNumber(void);
extern void fn_800B0A14_removeQueue(void);
extern void MessageWindowRequestClose(void);
extern s32 MessageWindowPollYesNo(u16 buttons);
extern void MessageWindowCreate(void);
extern void PickRandomStadium(void);
extern void TeamLocateCaptains(void);
extern void PopSoundGroupsToBase(void);
extern void changeScene(s32 arg0, s32 arg1);

u8 lbl_803CBCE0;
MenuSelectionState lbl_803CBCD8;
LineupEntry lbl_803CBCD0[2];
u8 lbl_803CBCCC[4];
u8 lbl_803CBCC9;
u8 lbl_803CBCC8;

extern void* fn_800B0A5C_insertQueue(void (*callback)(void), s32 priority);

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
void fn_80048764(void) {
    switch (lbl_803CBBCC->substep) {
    case 0:
        if (lbl_803C66B0.active[0] == 0 && lbl_803C66B0.active[1] == 0) {
            fn_800486E0(0x1000, -1, 0);
            lbl_803CBBCC->substep++;
        }
        break;
    case 1:
        break;
    }
}

// .text:0x800486E0 size:0x84
void fn_800486E0(s32 priority, s8 team, u8 player) {
    fn_800B0A5C_insertQueue(pauseMenuSelection, priority);
    lbl_803297E0.pause.state = 0;
    lbl_803297E0.pause.team = team;
    lbl_803297E0.pause._0A = 0;
    if (g_d_GameSettings._06 != 2) {
        lbl_803297E0.pause.player = 0;
    } else {
        lbl_803297E0.pause.player = player;
    }
}

// .text:0x80047FE4 size:0x6FC
void pauseMenuSelection(void) {
    PadButtons pad;
    s32 i;
    u8 kind;

    switch (lbl_803297E0.pause.state) {
    case 0:
        fn_80047CE0();
        break;
    case 1:
        lbl_803297E0.pause.slot[0] = lbl_803297E0.pause.slot[1] = 0;
        lbl_803297E0.pause._12[0] = lbl_803297E0.pause._12[1] = 0;
        lbl_803297E0.pause.state++;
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
        if (lbl_803C66B0.step[0] == 0) {
            pad.held = lbl_803297E0.pads[lbl_8034E9A0.ports[0]].held;
            pad.pressed = lbl_803297E0.pads[lbl_8034E9A0.ports[0]].pressed;
            pad.repeat = lbl_803297E0.pads[lbl_8034E9A0.ports[0]].repeat;
            if (pad.pressed & 0x200) {
                lbl_803297E0.pause._45 = 3;
                sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
                lbl_803297E0.pause.state = 10;
            }
        }
        break;
    case 5:
        challengeStarMenu();
        break;
    case 6:
        switch (lbl_803CBCC9) {
        case 0:
            fn_800B0A5C_insertQueue(MessageWindowCreate, 0x3000);
            lbl_803CBCC9++;
            break;
        case 1:
            switch (MessageWindowPollYesNo(lbl_8034E9A0.pads[lbl_8034E9A0.ports[lbl_803CBD24._4]].pressed)) {
            case 0:
                break;
            case 1:
                MessageWindowRequestClose();
                break;
            case 3:
                characterSelectScreen(0);
                characterSelectScreen(1);
                PickRandomStadium();
                lbl_8034E978._26 = 1;
                changeScene(0xF, 6);
                lbl_803CBD24._4 = 0;
                lbl_803CBCC9 = 0;
                lbl_803297E0.pause.state = 10;
                break;
            case 2:
                MessageWindowRequestClose();
                break;
            case 4:
                lbl_803CBD24._4 = 0;
                lbl_803CBCC9 = 0;
                lbl_803297E0.pause._27 = 0;
                lbl_803297E0.pause.state = 2;
                break;
            }
            break;
        }
        break;
    case 10:
        if (lbl_803297E0.pause._27 != 0) {
            lbl_8034E9A0._48AD = 1;
            lbl_803C66B0.mode = 0;
            memset(lbl_803C66B0.rows[0].port, 0, sizeof(lbl_803C66B0.rows[0].port));
            lbl_803297E0.pause._16[0] = lbl_803297E0.pause._16[1] = lbl_803297E0.pause._18[0] = lbl_803297E0.pause._18[1] = 0;
            LoopSound0Stop();
            PopSoundGroupsToBase();
            SpaniUnregister(0xF);
            SpaniUnregister(0x12);
            SpaniUnregister(9);
            SpaniUnregister(6);
            lbl_8034E9A0._48AF = 1;
            lbl_8034E9A0._48B1 = 1;
            lbl_803297E0.pause._27 = 0;
            MenuSetState(4);
        } else {
            if (lbl_8034E978._24 != 0) {
                break;
            }
            if (g_d_GameSettings.GameModeSelected == 5) {
                kind = lbl_803297E0.pause.playerMode[lbl_803297E0.pause.player];
                if (kind != 2 && kind != 3) {
                    for (i = 0; i < 9; i++) {
                        starMissionCompletionTracker.slots[i].charId = inMemRoster[0][i].stats.CharID;
                        starMissionCompletionTracker.slots[i].battingSlot = lbl_80354720[0][i].battingSlot;
                        starMissionCompletionTracker.slots[i].position = lbl_80354720[0][i].position;
                        starMissionCompletionTracker.slots[i]._4 =
                            inMemRoster[0][i].stats.BattingStance +
                            inMemRoster[0][i].stats.FieldingArm * 2;
                    }
                    lbl_803297E0.pause._69 = 0;
                }
            }
            if (g_d_GameSettings.GameModeSelected == 5 && g_d_GameSettings._06 == 2 && lbl_803297E0.pause.playerMode[lbl_803297E0.pause.player] == 2 &&
                lbl_803297E0.pause._45 != 0) {
                break;
            }
            lbl_803297E0.pause._08[0] = 0;
            lbl_803297E0.pause._04[0] = lbl_803297E0.pause._04[1] = 0;
            lbl_803297E0.pause._16[0] = lbl_803297E0.pause._16[1] = lbl_803297E0.pause._18[0] = lbl_803297E0.pause._18[1] = 0;
            TeamLocateCaptains();
            if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == 5) {
                MenuSetState(0xD);
            } else if (g_d_GameSettings._06 == 2) {
                if (lbl_803297E0.pause.playerMode[lbl_803297E0.pause.player] == 2 ||
                    lbl_803297E0.pause.playerMode[lbl_803297E0.pause.player] == 3 ||
                    (lbl_803C66B0.active[0] == 0 && lbl_803C66B0.active[1] == 0)) {
                    lbl_803297E0.pause._0A = 1;
                    lbl_803297E0.pause._08[0] = 0;
                } else {
                    break;
                }
            } else {
                MenuSetState(0xC);
            }
        }
        kind = lbl_803297E0.pause.playerMode[lbl_803297E0.pause.player];
        if (kind != 2 && kind != 3) {
            lbl_803297E0.pause._0C[1] = 1;
        }
        lbl_803297E0.pause.state = 0;
        fn_800B0A14_removeQueue();
        break;
    case 12:
        if (lbl_803C66B0.active[0] == 0 && lbl_803C66B0.active[1] == 0) {
            memset(lbl_8034E9A0._489B, 0, sizeof(lbl_8034E9A0._489B));
            lbl_803297E0.pause._16[0] = lbl_803297E0.pause._16[1] = 0;
            lbl_803297E0.pause._0C[1] = 1;
            lbl_803297E0.pause.state = 13;
        }
        break;
    case 13:
        lbl_803297E0.pause.state = 0;
        lbl_803297E0.pause._29[0] = lbl_803297E0.pause._29[1] = 0;
        lbl_803297E0.pause._16[0] = lbl_803297E0.pause._16[1] = lbl_803297E0.pause._18[0] = lbl_803297E0.pause._18[1] = 0;
        lbl_803C5EA4._36 = 1;
        lbl_803C5EA4._37 = lbl_803C5EA4._38;
        lbl_803C5EA4._38 = 0;
        MenuSetState(10);
        fn_800B0A14_removeQueue();
        break;
    case 14:
        if (lbl_803C66B0.active[0] == 0 && lbl_803C66B0.active[1] == 0) {
            lbl_803297E0.pause.state = 10;
        }
        break;
    }
}

// .text:0x80047CE0 size:0x304
void fn_80047CE0(void) {
    s32 i;
    u8 kind;

    lbl_8034E9A0._4720[0] = 0;
    lbl_8034E9A0._4720[1] = 0;
    for (i = 0; i < 2; i++) {
        lbl_803297E0.pause._1A[i] = g_d_GameSettings._06 == 2 ? TRUE : FALSE;
    }
    lbl_803297E0.pause._06[0] = lbl_803297E0.pause._06[1] = 0xFF;
    lbl_803297E0.pause._04[0] = lbl_803297E0.pause._04[1] = 0;
    lbl_803297E0.pause._08[1] = lbl_803297E0.pause._08[0] = 0;
    lbl_803297E0.pause._0B = 0;
    lbl_803297E0.pause.slot[0] = lbl_803297E0.pause.slot[1] = lbl_803297E0.pause.prevSlot[0] = lbl_803297E0.pause.prevSlot[1] = 0;
    lbl_803297E0.pause._12[0] = lbl_803297E0.pause._12[1] = lbl_803297E0.pause._14[0] = lbl_803297E0.pause._14[1] = 0;
    lbl_803297E0.pause._1A[0] = lbl_803297E0.pause._1A[1] = lbl_803297E0.pause._1C[0] = lbl_803297E0.pause._1C[1] = 0;
    lbl_803297E0.pause._16[0] = lbl_803297E0.pause._16[1] = 0;
    lbl_803297E0.pause._1E[0] = lbl_803297E0.pause._1E[1] = 0;
    lbl_803297E0.pause._20[0] = lbl_803297E0.pause._20[1] = 0;
    lbl_8034E9A0.setupFlags[5] = 1;
    lbl_803C66B0.teamForPort[0] = 0;
    lbl_803C66B0.teamForPort[1] = 1;
    if (g_d_GameSettings._06 != 2) {
        if (g_d_GameSettings.GameModeSelected != 5 && lbl_803CBBCC->previousStep == 10) {
            characterSelectScreen(0);
            characterSelectScreen(1);
        } else if (g_d_GameSettings.GameModeSelected == 5 && starMissionCompletionTracker._4445 == 0) {
            FillEmptyRosterSlots();
            unsure_FillRosterPositions(1);
            characterSelectScreen(1);
        }
        lbl_803297E0.pause.playerMode[1] = 0;
        lbl_803297E0.pause.playerMode[lbl_803297E0.pause.player] = 0;
        lbl_803C5EA4._36 = 1;
        lbl_803C5EA4._37 = lbl_803C5EA4._38;
        lbl_803C5EA4._38 = 1;
    } else if (lbl_803297E0.pause.playerMode[lbl_803297E0.pause.player] == 0) {
        lbl_803297E0.pause._1A[0] = lbl_803297E0.pause._1A[1] = 1;
    } else {
        lbl_803297E0.pause._1A[0] = lbl_803297E0.pause._1A[1] = 0;
    }
    SetMenuNumber();
    if (g_d_GameSettings._06 != 2 && lbl_803CBBCC->previousStep != 10 && g_d_GameSettings._10 == 0 &&
        g_d_GameSettings.GameModeSelected != 5) {
        lbl_803297E0.pause._0B = 1;
        lbl_803297E0.pause._16[0] = 1;
        RequestMovie(0, 0x39);
        RequestMovie(1, 0x39);
        lbl_803297E0.pause.state = 1;
        return;
    }
    kind = lbl_803297E0.pause.playerMode[lbl_803297E0.pause.player];
    if (kind != 2 && kind != 3) {
        RequestMovie(0, 0x38);
        if (g_d_GameSettings._06 != 2) {
            RequestMovie(1, 0x38);
        } else if (g_d_GameSettings._06 == 2) {
            RequestMovie(1, 0x38);
        }
        lbl_803297E0.pause.state = 1;
    } else if (kind == 2) {
        lbl_803297E0.pause._45 = 1;
        lbl_803297E0.pause.state = 4;
    } else {
        lbl_803297E0.pause._5A = 1;
        lbl_803297E0.pause.state = 5;
    }
}

// .text:0x800471F4 size:0xAEC
u8 OrderChangeSwapBatter(u8 mode, u8 player) {
    s32 i;
    u8 tmp;

    if (mode == 0) {
        for (i = 0; i < 9; i++) {
            if (i == lbl_803297E0.pause.slot[player] - 1) {
                lbl_803CBCCC[player] = i;
                copyRosterEntry(&lbl_803C5144[player], &inMemRoster[player][lbl_803CBCCC[player]]);
                lbl_803CBCD0[player].position = lbl_80354720[player][lbl_803CBCCC[player]].position;
                memcpy(lbl_802E4B14[player], lbl_8034E9A0._47F9[player][lbl_803CBCCC[player]], 9);
                memcpy(lbl_802E4B00[player], lbl_8034E9A0._489B[player], 9);
            }
        }
    } else {
        for (i = 0; i < 9; i++) {
            if (i == lbl_803297E0.pause.slot[player] - 1) {
                if (lbl_803297E0.pause._1A[player] == 0) {
                    copyRosterEntry(&inMemRoster[player][lbl_803CBCCC[player]], &inMemRoster[player][i]);
                    lbl_80354720[player][lbl_803CBCCC[player]].position = lbl_80354720[player][i].position;
                    memcpy(lbl_8034E9A0._47F9[player][lbl_803CBCCC[player]], lbl_8034E9A0._47F9[player][i], 9);
                    copyRosterEntry(&inMemRoster[player][i], &lbl_803C5144[player]);
                    lbl_80354720[player][i].position = lbl_803CBCD0[player].position;
                    tmp = lbl_802E4B14[player][i];
                    lbl_802E4B14[player][i] = lbl_802E4B14[player][lbl_803CBCCC[player]];
                    lbl_802E4B14[player][lbl_803CBCCC[player]] = tmp;
                    memcpy(lbl_8034E9A0._47F9[player][i], lbl_802E4B14[player], 9);
                    tmp = lbl_802E4B00[player][i];
                    lbl_802E4B00[player][i] = lbl_802E4B00[player][lbl_803CBCCC[player]];
                    lbl_802E4B00[player][lbl_803CBCCC[player]] = tmp;
                    memcpy(lbl_8034E9A0._489B[player], lbl_802E4B00[player], 9);
                    lbl_803297E0.swap[player][0] = lbl_803CBCCC[player];
                    lbl_803297E0.swap[player][1] = i;
                } else {
                    lbl_803297E0.swap[player][0] = lbl_803CBCCC[player];
                    lbl_80354720[player][lbl_803CBCCC[player]].position = lbl_80354720[player][i].position;
                    lbl_803297E0.swap[player][1] = i;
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

    if (lbl_803C66B0.active[0] != 0 || lbl_803C66B0.active[1] != 0) {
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
            if (lbl_803297E0.pause._0B == 0) {
                player = 0;
            } else {
                player = 1;
            }
        }
    } else {
        player = team;
    }
    memset(&pad, 0, sizeof(pad));
    pad.held = lbl_803297E0.pause.team == -1 ? lbl_8034E9A0.pads[team].held : lbl_803297E0.pads[team].held;
    pad.pressed = lbl_803297E0.pause.team == -1 ? lbl_8034E9A0.pads[team].pressed : lbl_803297E0.pads[team].pressed;
    pad.repeat = lbl_803297E0.pause.team == -1 ? lbl_8034E9A0.pads[team].repeat : lbl_803297E0.pads[team].repeat;
    locked = lbl_803297E0.pause._16[player];
    if (locked != 0) {
        pad.held &= 0x200;
        pad.pressed &= 0x200;
        pad.repeat &= 0x200;
    }
    if (pad.pressed & 0x10) {
        if (lbl_803297E0.pause._29[player] != 0) {
            lbl_803297E0.pause._29[player] = 0;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        } else if (lbl_803297E0.pause.slot[player] != 0) {
            lbl_803297E0.pause._29[player] = 1;
            lbl_803297E0.pause._2D[player] = 1;
            lbl_803297E0.pause._2F[player] = 0;
            sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
        }
    } else if (pad.repeat & 8) {
        if (lbl_803297E0.pause._29[player] == 0 && (g_d_GameSettings.GameModeSelected != 5 || lbl_803297E0.pause._38 == 0) && locked == 0) {
            OrderChangeCursorVertical(0, player);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad.repeat & 4) {
        if (lbl_803297E0.pause._29[player] == 0 && (g_d_GameSettings.GameModeSelected != 5 || lbl_803297E0.pause._38 == 0) && locked == 0) {
            OrderChangeCursorVertical(1, player);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad.repeat & 1) {
        if (lbl_803297E0.pause._29[player] != 0) {
            if (lbl_803297E0.pause._2F[player] == 1) {
                lbl_803297E0.pause._2F[player] = 0;
                lbl_803297E0.pause._2B[player] = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        } else if ((g_d_GameSettings.GameModeSelected != 5 || lbl_803297E0.pause._38 == 0) && locked == 0) {
            OrderChangeCursorPosition(0, player);
        }
    } else if (pad.repeat & 2) {
        if (lbl_803297E0.pause._29[player] != 0) {
            if (lbl_803297E0.pause._2F[player] == 0) {
                lbl_803297E0.pause._2F[player] = 1;
                lbl_803297E0.pause._2B[player] = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        } else if ((g_d_GameSettings.GameModeSelected != 5 || lbl_803297E0.pause._38 == 0) && locked == 0) {
            OrderChangeCursorPosition(1, player);
        }
    } else if (pad.pressed & 0x20) {
        if (lbl_803297E0.pause._29[player] != 0) {
            lbl_803297E0.pause._29[player] = 0;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            return;
        }
        if (lbl_803297E0.pause.playerMode[player] != 1 && (g_d_GameSettings.GameModeSelected != 5 || lbl_803297E0.pause._38 == 0) && g_d_GameSettings._06 != 2 &&
            lbl_803297E0.pause._1A[player] != 1) {
            lbl_803297E0.pause._1C[(u8)player] = lbl_803297E0.pause._1A[(u8)player];
            if (g_d_GameSettings._06 != 2) {
                lbl_803297E0.pause._12[(u8)player]++;
                if ((s8)lbl_803297E0.pause._12[(u8)player] > 1) {
                    lbl_803297E0.pause._12[(u8)player] = 1;
                }
                if (lbl_803297E0.pause._1A[(u8)player] != 1) {
                    lbl_803297E0.pause._1A[(u8)player] = 1;
                }
                RequestMovie((u8)player, 0x3C);
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
                return;
            }
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        }
    } else if (pad.pressed & 0x40) {
        if (lbl_803297E0.pause._29[player] != 0) {
            lbl_803297E0.pause._29[player] = 0;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            return;
        }
        if (lbl_803297E0.pause.playerMode[player] != 1 && (g_d_GameSettings.GameModeSelected != 5 || lbl_803297E0.pause._38 == 0) && g_d_GameSettings._06 != 2 &&
            lbl_803297E0.pause._1A[player] != 0) {
            lbl_803297E0.pause._1C[(u8)player] = lbl_803297E0.pause._1A[(u8)player];
            if (g_d_GameSettings._06 != 2) {
                lbl_803297E0.pause._12[(u8)player]--;
                if ((s8)lbl_803297E0.pause._12[(u8)player] < 0) {
                    lbl_803297E0.pause._12[(u8)player] = 0;
                }
                if (lbl_803297E0.pause._1A[(u8)player] != 0) {
                    lbl_803297E0.pause._1A[(u8)player] = 0;
                }
                RequestMovie((u8)player, 0x3C);
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
                return;
            }
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        }
    } else if (pad.pressed & 0x400) {
        if (lbl_803297E0.pause._29[player] != 0) {
            lbl_803297E0.pause._29[player] = 0;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            return;
        }
        if (lbl_803297E0.pause.slot[player] != 0 && lbl_803297E0.pause.playerMode[player] != 1 && (g_d_GameSettings.GameModeSelected != 5 || lbl_803297E0.pause._38 == 0) &&
            g_d_GameSettings._06 != 2 && locked == 0) {
            lbl_803297E0.pause._20[player] = 1;
        }
    } else if (pad.pressed & 0x800) {
        if (lbl_803297E0.pause._29[player] != 0) {
            lbl_803297E0.pause._29[player] = 0;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            return;
        }
        slot = lbl_803297E0.pause.slot[player];
        if (slot != 0 && g_d_GameSettings._06 != 2) {
            if (g_d_GameSettings.GameModeSelected == 5) {
                if (lbl_803297E0.pause._39[0] == 0) {
                    lbl_803297E0.pause.charId = inMemRoster[0][lbl_803297E0.pause.slot[0] - 1].stats.CharID;
                    lbl_803297E0.pause._39[0] = 1;
                    lbl_803297E0.pause._39[1] = 1;
                    lbl_803297E0.pause.prevStarCursor = 0;
                    lbl_803297E0.pause.starCursor = 0;
                    lbl_803297E0.pause._3C = 1;
                    lbl_803297E0.pause.state = 3;
                    sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
                }
            } else if (lbl_80361B20[inMemRoster[player][slot - 1].stats.CharID] != 0 &&
                   lbl_803297E0.pause._66[player] == 0) {
                lbl_803297E0.pause._66[player] = 1;
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
            }
        }
    } else if (pad.pressed & 0x100) {
        if (lbl_803297E0.pause._29[player] != 0) {
            lbl_803297E0.pause._29[player] = 0;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            return;
        }
        if (locked != 0 || lbl_803C66B0.active[0] != 0 || lbl_803C66B0.active[1] != 0) {
            return;
        }
        if (g_d_GameSettings._06 == 2 && lbl_803297E0.pause.slot[player] != 0 && lbl_803297E0.pause.playerMode[player] == 1) {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            return;
        }
        if (g_d_GameSettings.GameModeSelected == 5 && lbl_803297E0.pause._38 != 0 && lbl_80361B20[0xE4] == 0) {
            lbl_803297E0.pause._38 = 0;
            lbl_803297E0.pause._33 = 1;
            RequestMovie(0, 0x46);
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            return;
        }
        slot = lbl_803297E0.pause.slot[player];
        if (slot == 0) {
            if (lbl_803297E0.pause._16[0] != 0 && lbl_803297E0.pause._16[1] != 0) {
                lbl_803297E0.pause.state = 14;
            }
            if (lbl_803297E0.pause.slot[player] != 0) {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                return;
            }
            if (g_d_GameSettings._06 == 2) {
                RequestMovie(player, 0x43);
                lbl_803297E0.pause.state = 14;
            } else if (g_d_GameSettings.GameModeSelected == 5) {
                RequestMovie(0, 0x43);
                lbl_803297E0.pause.state = 14;
            } else if (g_d_GameSettings._10 == 0 && lbl_803297E0.pause._16[0] == 0) {
                if (g_d_GameSettings._06 == 2) {
                    lbl_803297E0.pause.state = 10;
                    RequestMovie(player, 0x33);
                } else {
                    lbl_803297E0.pause._08[0] = 1;
                    lbl_803297E0.pause._04[player] = 0;
                    lbl_803297E0.pause._0B = 1;
                    lbl_803297E0.pause._16[0] = 1;
                    RequestMovie(player, 0x3F);
                }
                lbl_803297E0.pause._16[0] = 1;
            } else if (g_d_GameSettings._10 == 0 && lbl_803297E0.pause._16[1] == 0) {
                lbl_803297E0.pause._16[1] = 1;
                if (lbl_803297E0.pause._16[0] != 0 && lbl_803297E0.pause._16[1] != 0) {
                    RequestMovie(0, 0x43);
                    RequestMovie(1, 0x43);
                    lbl_803297E0.pause.state = 14;
                }
            } else if (g_d_GameSettings._10 == 1) {
                lbl_803297E0.pause._16[player] = 1;
                if (lbl_803297E0.pause._16[0] != 0 && lbl_803297E0.pause._16[1] != 0) {
                    if (lbl_803297E0.pause._18[player ^ 1] != 0) {
                        lbl_803297E0.pause._16[player] = 0;
                        return;
                    }
                    RequestMovie(0, 0x43);
                    RequestMovie(1, 0x43);
                    lbl_803297E0.pause.state = 14;
                } else {
                    lbl_803297E0.pause._18[player] = 1;
                    RequestMovie(player, 0x41);
                }
            }
        } else if (lbl_803297E0.pause._04[player] == 0) {
            lbl_803297E0.pause.prevSlot[player] = slot;
            lbl_803297E0.pause._06[player] = OrderChangeSwapBatter(lbl_803297E0.pause._04[player], player);
            lbl_803297E0.pause._04[player] = 1;
            RequestMovie(player, 0x3B);
            lbl_803CBCC8 = 1;
        } else {
            lbl_803297E0.pause.prevSlot[player] = slot;
            lbl_803297E0.pause._06[player] = OrderChangeSwapBatter(lbl_803297E0.pause._04[player], player);
            lbl_803297E0.pause._04[player] = 0;
            RequestMovie(player, 0x3B);
            lbl_803297E0.pause._1E[player] = 1;
        }
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
    } else if (pad.pressed & 0x200) {
        if (lbl_803297E0.pause._29[player] != 0) {
            lbl_803297E0.pause._29[player] = 0;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            return;
        }
        if (g_d_GameSettings.GameModeSelected == 5 && lbl_803297E0.pause._38 != 0) {
            lbl_803297E0.pause._38 = 0;
            lbl_803297E0.pause._33 = 1;
            RequestMovie(0, 0x46);
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            return;
        }
        if (lbl_803297E0.pause._04[player] != 0) {
            lbl_803297E0.pause._16[player] = 0;
            lbl_803297E0.pause._04[player] = 0;
            if (lbl_803297E0.pause.slot[player] != lbl_803297E0.pause.prevSlot[player]) {
                RequestMovie(player, 0x44);
            } else {
                lbl_803297E0.pause._06[player] = 0xFF;
            }
        } else if (lbl_803297E0.pause.slot[player] == 0) {
            if (lbl_803297E0.pause._04[player] != 0) {
                lbl_803297E0.pause._04[player] = 0;
                RequestMovie(player, 0x3B);
            } else if (lbl_803297E0.pause.slot[player] != 0) {
                lbl_803297E0.pause._14[player] = lbl_803297E0.pause._12[player];
                lbl_803297E0.pause.slot[player] = 0;
                RequestMovie(player, 0x3C);
            } else if (g_d_GameSettings._10 == 0 && lbl_803297E0.pause._0B != 0) {
                lbl_803297E0.pause._16[0] = 0;
                lbl_803297E0.pause._12[lbl_803297E0.pause._0B] = 0;
                lbl_803297E0.pause.slot[lbl_803297E0.pause._0B] = 0;
                lbl_803297E0.pause._0B = 0;
                lbl_803297E0.pause._08[0] = 0;
                lbl_803297E0.pause._12[lbl_803297E0.pause._0B] = 0;
                lbl_803297E0.pause.slot[lbl_803297E0.pause._0B] = 0;
                RequestMovie(player, 0x40);
            } else if (locked != 0) {
                RequestMovie(player, 0x42);
                lbl_803297E0.pause._16[player] = 0;
                lbl_803297E0.pause._18[player] = 0;
            } else {
                for (i = 0; i < 2; i++) {
                    lbl_803297E0.pause._12[i] = 0;
                    lbl_803297E0.pause.slot[i] = 0;
                }
                lbl_803297E0.pause._0B = 0;
                if (g_d_GameSettings._06 != 2) {
                    RequestMovie(0, 0x3A);
                    RequestMovie(1, 0x3A);
                    lbl_803297E0.pause.state = 12;
                } else {
                    RequestMovie(player, 0x43);
                    lbl_803297E0.pause.state = 14;
                }
            }
        } else if (lbl_803297E0.pause.slot[player] != 0) {
            lbl_803297E0.pause.prevSlot[player] = lbl_803297E0.pause.slot[player];
            lbl_803297E0.pause.slot[player] = 0;
            RequestMovie(player, 0x3E);
        } else if (lbl_803297E0.pause._08[0] != 0) {
            lbl_803297E0.pause._08[0] = 0;
            lbl_803297E0.pause.slot[player] = 0;
            lbl_803297E0.pause._16[player] = 0;
        } else if (g_d_GameSettings._06 == 2) {
            lbl_803297E0.pause.state = 10;
            RequestMovie(0, 0x33);
        } else {
            lbl_803297E0.pause._16[player] = 0;
            lbl_803297E0.pause.state = 12;
            RequestMovie(player, 0x33);
        }
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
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
    lbl_803297E0.pause.prevSlot[player] = lbl_803297E0.pause.slot[player];
    if (dir == 0) {
        if (lbl_803297E0.pause._1A[player] == 0) {
            lbl_803297E0.pause.slot[player]--;
            if (lbl_803297E0.pause._04[player] != 0 && lbl_803297E0.pause.slot[player] < 1) {
                lbl_803297E0.pause.slot[player] = 9;
                RequestMovie(player, 0x3B);
                return;
            }
            if (lbl_803297E0.pause.prevSlot[player] == 0) {
                lbl_803297E0.pause.slot[player] = 9;
                RequestMovie(player, 0x3D);
                return;
            }
            if (lbl_803297E0.pause.slot[player] == 0) {
                RequestMovie(player, 0x3E);
                return;
            }
            RequestMovie(player, 0x3B);
            return;
        }
        if (lbl_803297E0.pause.prevSlot[player] == 0) {
            lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 1);
            RequestMovie(player, 0x3D);
            return;
        }
        switch (lbl_80354720[player][lbl_803297E0.pause.slot[player] - 1].position) {
            case 0:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 5);
                break;
            case 1:
                lbl_803297E0.pause.slot[player] = FindEmptySlot(player);
                break;
            case 2:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 8);
                break;
            case 3:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 7);
                break;
            case 4:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 6);
                break;
            case 5:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 7);
                break;
            case 6:
                if (lbl_803297E0.pause._04[player] != 0) {
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                    RequestMovie(player, 0x3B);
                } else {
                    lbl_803297E0.pause.slot[player] = 0;
                    RequestMovie(player, 0x3E);
                }
                break;
            case 8:
                if (lbl_803297E0.pause._04[player] != 0) {
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                    RequestMovie(player, 0x3B);
                } else {
                    lbl_803297E0.pause.slot[player] = 0;
                    RequestMovie(player, 0x3E);
                }
                break;
            case 7:
                if (lbl_803297E0.pause._04[player] != 0) {
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 1);
                    RequestMovie(player, 0x3B);
                } else {
                    lbl_803297E0.pause.slot[player] = 0;
                    RequestMovie(player, 0x3E);
                }
                break;
        }
        if (lbl_803297E0.pause.slot[player] != 0 && lbl_803297E0.pause.prevSlot[player] != lbl_803297E0.pause.slot[player]) {
            RequestMovie(player, 0x3B);
        }
    } else {
        if (lbl_803297E0.pause._1A[player] == 0) {
            lbl_803297E0.pause.slot[player]++;
            if (lbl_803297E0.pause._04[player] != 0 && lbl_803297E0.pause.slot[player] == 10) {
                lbl_803297E0.pause.slot[player] = 1;
                RequestMovie(player, 0x3B);
                return;
            }
            if (lbl_803297E0.pause.slot[player] == 10) {
                lbl_803297E0.pause.slot[player] = 0;
                RequestMovie(player, 0x3E);
                return;
            }
            if (lbl_803297E0.pause.prevSlot[player] == 0) {
                RequestMovie(player, 0x3D);
                return;
            }
            RequestMovie(player, 0x3B);
            return;
        }
        if (lbl_803297E0.pause.prevSlot[player] == 0) {
            lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 7);
            RequestMovie(player, 0x3D);
            return;
        }
        switch (lbl_80354720[player][lbl_803297E0.pause.slot[player] - 1].position) {
            case 0:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 1);
                break;
            case 2:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 1);
                break;
            case 4:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 1);
                break;
            case 3:
                lbl_803297E0.pause.slot[player] = FindEmptySlot(player);
                break;
            case 5:
                lbl_803297E0.pause.slot[player] = FindEmptySlot(player);
                break;
            case 7:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 5);
                break;
            case 6:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                break;
            case 8:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                break;
            case 1:
                if (lbl_803297E0.pause._04[player] != 0) {
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 7);
                    RequestMovie(player, 0x3B);
                } else {
                    lbl_803297E0.pause.slot[player] = 0;
                    RequestMovie(player, 0x3E);
                }
                break;
        }
        if (lbl_803297E0.pause.slot[player] != 0 && lbl_803297E0.pause.prevSlot[player] != lbl_803297E0.pause.slot[player]) {
            RequestMovie(player, 0x3B);
        }
    }
}

// .text:0x80043880 size:0x1418
void OrderChangeCursorPosition(u8 dir, u8 player) {
    if (lbl_803297E0.pause.slot[player] != 0 && (g_d_GameSettings._06 != 2 || lbl_803297E0.pause._1A[player] == 1) &&
        (lbl_803297E0.pause._1A[player] == 1 || g_d_GameSettings._06 == 2)) {
        lbl_803297E0.pause._14[player] = lbl_803297E0.pause._12[player];
        if (dir == 0) {
            if (lbl_803297E0.pause.slot[player] != 0 && lbl_803297E0.pause._1A[player] == 1) {
                lbl_803297E0.pause.prevSlot[player] = lbl_803297E0.pause.slot[player];
                switch (lbl_80354720[player][lbl_803297E0.pause.slot[player] - 1].position) {
                case 0:
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                    break;
                case 1:
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                    break;
                case 2:
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 3);
                    break;
                case 3:
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 5);
                    break;
                case 7:
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 6);
                    break;
                case 8:
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 7);
                    break;
                case 4:
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                    break;
                case 5:
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                    break;
                case 6:
                    lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 8);
                    break;
                }
                if (lbl_803297E0.pause.prevSlot[player] != lbl_803297E0.pause.slot[player]) {
                    RequestMovie(player, 0x3B);
                }
            }
        } else if (lbl_803297E0.pause.slot[player] == 0) {
            if (g_d_GameSettings._06 != 2) {
                lbl_803297E0.pause._12[player]++;
                if (lbl_803297E0.pause._1A[player] > 1) {
                    lbl_803297E0.pause._1A[player] = 1;
                }
                switch (lbl_803297E0.pause._1A[player]) {
                case 0:
                    lbl_803297E0.pause._1A[player] = 0;
                    break;
                case 1:
                    lbl_803297E0.pause._1A[player] = 1;
                    break;
                }
                RequestMovie(player, 0x3C);
            } else {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                return;
            }
        } else if (lbl_803297E0.pause.slot[player] != 0 && lbl_803297E0.pause._1A[player] == 1) {
            lbl_803297E0.pause.prevSlot[player] = lbl_803297E0.pause.slot[player];
            switch (lbl_80354720[player][lbl_803297E0.pause.slot[player] - 1].position) {
            case 0:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                break;
            case 1:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                break;
            case 4:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 5);
                break;
            case 5:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 3);
                break;
            case 6:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 7);
                break;
            case 7:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 8);
                break;
            case 8:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 6);
                break;
            case 2:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 4);
                break;
            case 3:
                lbl_803297E0.pause.slot[player] = FindBattingSlotByPosition(player, 2);
                break;
            }
            if (lbl_803297E0.pause.prevSlot[player] != lbl_803297E0.pause.slot[player]) {
                RequestMovie(player, 0x3B);
            }
        }
        if (dir == 0) {
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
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
    pad.held = g_d_GameSettings._06 == 2 ? lbl_803297E0.pads[lbl_8034E9A0.ports[0]].held : lbl_8034E9A0.pads[0].held;
    pad.pressed =
        g_d_GameSettings._06 == 2 ? lbl_803297E0.pads[lbl_8034E9A0.ports[0]].pressed : lbl_8034E9A0.pads[0].pressed;
    pad.repeat =
        g_d_GameSettings._06 == 2 ? lbl_803297E0.pads[lbl_8034E9A0.ports[0]].repeat : lbl_8034E9A0.pads[0].repeat;
    kind = starMissionCompletionTracker.characters[lbl_803297E0.pause.baseCharId].variantClassification;
    count = lbl_8010B42C[kind];
    if (kind == 3) {
        single = TRUE;
    }
    if (pad.repeat & 8) {
        if (!single) {
            lbl_803297E0.pause.prevStarCursor = lbl_803297E0.pause.starCursor;
            lbl_803297E0.pause.starCursor -= count / 2;
            if (lbl_803297E0.pause.starCursor < 0) {
                lbl_803297E0.pause.starCursor += count;
            }
            if (lbl_803297E0.pause.prevStarCursor != lbl_803297E0.pause.starCursor) {
                lbl_803297E0.pause._3C = 2;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        }
    } else if (pad.repeat & 4) {
        if (!single) {
            lbl_803297E0.pause.prevStarCursor = lbl_803297E0.pause.starCursor;
            lbl_803297E0.pause.starCursor += count / 2;
            if (lbl_803297E0.pause.starCursor >= count) {
                lbl_803297E0.pause.starCursor = lbl_803297E0.pause.starCursor - count;
            }
            if (lbl_803297E0.pause.prevStarCursor != lbl_803297E0.pause.starCursor) {
                lbl_803297E0.pause._3C = 2;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        }
    } else if (pad.repeat & 1) {
        if (!single) {
            lbl_803297E0.pause.prevStarCursor = lbl_803297E0.pause.starCursor;
            lbl_803297E0.pause.starCursor--;
            if (lbl_803297E0.pause.starCursor < 0 && lbl_803297E0.pause.starCursor < count / 2) {
                lbl_803297E0.pause.starCursor = count / 2 - 1;
            } else if (lbl_803297E0.pause.starCursor < count / 2 && lbl_803297E0.pause.starCursor >= count / 2 - 1) {
                lbl_803297E0.pause.starCursor = count - 1;
            }
        } else {
            lbl_803297E0.pause.prevStarCursor = lbl_803297E0.pause.starCursor;
            lbl_803297E0.pause.starCursor--;
            if (lbl_803297E0.pause.starCursor < 0) {
                lbl_803297E0.pause.starCursor = count - 1;
            }
        }
        if (lbl_803297E0.pause.prevStarCursor != lbl_803297E0.pause.starCursor) {
            lbl_803297E0.pause._3C = 2;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad.repeat & 2) {
        if (!single) {
            lbl_803297E0.pause.prevStarCursor = lbl_803297E0.pause.starCursor;
            lbl_803297E0.pause.starCursor++;
            if (lbl_803297E0.pause.starCursor > count / 2 - 1 && lbl_803297E0.pause.starCursor <= count / 2) {
                lbl_803297E0.pause.starCursor = 0;
            } else if (lbl_803297E0.pause.starCursor > count - 1 && lbl_803297E0.pause.starCursor >= count / 2) {
                lbl_803297E0.pause.starCursor = count / 2;
            }
        } else {
            lbl_803297E0.pause.prevStarCursor = lbl_803297E0.pause.starCursor;
            lbl_803297E0.pause.starCursor++;
            if (lbl_803297E0.pause.starCursor == count) {
                lbl_803297E0.pause.starCursor = 0;
            }
        }
        if (lbl_803297E0.pause.prevStarCursor != lbl_803297E0.pause.starCursor) {
            lbl_803297E0.pause._3C = 2;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad.pressed & 0x100 || pad.pressed & 0x200) {
        lbl_803297E0.pause._3C = 3;
        if (pad.pressed & 0x100) {
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else {
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        lbl_803297E0.pause.state = 2;
    }
}

// .text:0x80042DE8 size:0x5A4
void challengeStarMenu(void) {
    PadButtons pad;
    u8 single = FALSE;
    s32 kind;

    memset(&pad, 0, sizeof(pad));
    if (lbl_803297E0.pause._5A != 0) {
        return;
    }
    pad.held = lbl_803297E0.pads[lbl_8034E9A0.ports[0]].held;
    pad.pressed = lbl_803297E0.pads[lbl_8034E9A0.ports[0]].pressed;
    pad.repeat = lbl_803297E0.pads[lbl_8034E9A0.ports[0]].repeat;
    kind = (u8)starMissionCompletionTracker.characters[lbl_803297E0.pause.baseCharId].variantClassification;
    if (kind == 3) {
        single = TRUE;
    }
    if (pad.repeat & 8) {
        if (lbl_803297E0.pause.inStars != 0) {
            if (!single) {
                lbl_803297E0.pause.prevStar = lbl_803297E0.pause.star;
                lbl_803297E0.pause.star -= lbl_803297E0.pause.starCount / 2;
                if (lbl_803297E0.pause.star < 0) {
                    lbl_803297E0.pause.star += lbl_803297E0.pause.starCount;
                }
                if (lbl_803297E0.pause.prevStar != lbl_803297E0.pause.star) {
                    lbl_803297E0.pause._5A = 4;
                    sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
                }
            }
        } else {
            lbl_803297E0.pause.prevRow = lbl_803297E0.pause.row;
            lbl_803297E0.pause.row--;
            if (lbl_803297E0.pause.row < 0) {
                lbl_803297E0.pause.row = 8;
            }
            if (lbl_803297E0.pause.prevRow != lbl_803297E0.pause.row) {
                lbl_803297E0.pause._5A = 3;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        }
    } else if (pad.repeat & 4) {
        if (lbl_803297E0.pause.inStars != 0) {
            if (!single) {
                lbl_803297E0.pause.prevStar = lbl_803297E0.pause.star;
                lbl_803297E0.pause.star += lbl_803297E0.pause.starCount / 2;
                if (lbl_803297E0.pause.star >= lbl_803297E0.pause.starCount) {
                    lbl_803297E0.pause.star = lbl_803297E0.pause.star - lbl_803297E0.pause.starCount;
                }
                if (lbl_803297E0.pause.prevStar != lbl_803297E0.pause.star) {
                    lbl_803297E0.pause._5A = 4;
                    sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
                }
            }
        } else {
            lbl_803297E0.pause.prevRow = lbl_803297E0.pause.row;
            lbl_803297E0.pause.row++;
            if (lbl_803297E0.pause.row == 9) {
                lbl_803297E0.pause.row = 0;
            }
            if (lbl_803297E0.pause.prevRow != lbl_803297E0.pause.row) {
                lbl_803297E0.pause._5A = 3;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        }
    } else if (pad.repeat & 1) {
        if (lbl_803297E0.pause.inStars != 0) {
            if (!single) {
                lbl_803297E0.pause.prevStar = lbl_803297E0.pause.star;
                lbl_803297E0.pause.star--;
                if (lbl_803297E0.pause.star < 0 && lbl_803297E0.pause.star < lbl_803297E0.pause.starCount / 2) {
                    lbl_803297E0.pause.star = lbl_803297E0.pause.starCount / 2 - 1;
                } else if (lbl_803297E0.pause.star < lbl_803297E0.pause.starCount / 2 && lbl_803297E0.pause.star >= lbl_803297E0.pause.starCount / 2 - 1) {
                    lbl_803297E0.pause.star = lbl_803297E0.pause.starCount - 1;
                }
            } else {
                lbl_803297E0.pause.prevStar = lbl_803297E0.pause.star;
                lbl_803297E0.pause.star--;
                if (lbl_803297E0.pause.star < 0) {
                    lbl_803297E0.pause.star = lbl_803297E0.pause.starCount - 1;
                }
            }
            if (lbl_803297E0.pause.prevStar != lbl_803297E0.pause.star) {
                lbl_803297E0.pause._5A = 4;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        }
    } else if (pad.repeat & 2) {
        if (lbl_803297E0.pause.inStars != 0) {
            if (!single) {
                lbl_803297E0.pause.prevStar = lbl_803297E0.pause.star;
                lbl_803297E0.pause.star++;
                if (lbl_803297E0.pause.star > lbl_803297E0.pause.starCount / 2 - 1 && lbl_803297E0.pause.star <= lbl_803297E0.pause.starCount / 2) {
                    lbl_803297E0.pause.star = 0;
                } else if (lbl_803297E0.pause.star > lbl_803297E0.pause.starCount - 1 && lbl_803297E0.pause.star >= lbl_803297E0.pause.starCount / 2) {
                    lbl_803297E0.pause.star = lbl_803297E0.pause.starCount / 2;
                }
            } else {
                lbl_803297E0.pause.prevStar = lbl_803297E0.pause.star;
                lbl_803297E0.pause.star++;
                if (lbl_803297E0.pause.star == lbl_803297E0.pause.starCount) {
                    lbl_803297E0.pause.star = 0;
                }
            }
            if (lbl_803297E0.pause.prevStar != lbl_803297E0.pause.star) {
                lbl_803297E0.pause._5A = 4;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        }
    } else if (pad.pressed & 0x100) {
        if (lbl_803297E0.pause.inStars == 0) {
            lbl_803297E0.pause.inStars ^= 1;
            lbl_803297E0.pause._5A = 5;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        }
    } else if (pad.pressed & 0x200) {
        if (lbl_803297E0.pause.inStars == 0) {
            lbl_803297E0.pause._5A = 2;
            lbl_803297E0.pause.prevStar = 0;
            lbl_803297E0.pause.star = 0;
            lbl_803297E0.pause.prevRow = 0;
            lbl_803297E0.pause.row = 0;
            lbl_803297E0.pause.state = 10;
        } else {
            lbl_803297E0.pause.inStars ^= 1;
            lbl_803297E0.pause.prevStar = 0;
            lbl_803297E0.pause.star = 0;
            lbl_803297E0.pause._5A = 6;
        }
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
    }
}

// .text:0x80042DA8 size:0x40
s32 SlotObjStopAtFrame(SpaniTask* group, s32 index, s32 frame) {
    SpaniObj* sprite = lbl_80371C30[group->_14 + index].obj;

    if ((s32)(sprite->_5C >> 16) == frame) {
        sprite->_68 = 0;
        return 1;
    }
    return 0;
}

// .text:0x80042D68 size:0x40
s32 SlotObjStopPastFrame(SpaniTask* group, s32 index, s32 frame) {
    SpaniObj* sprite = lbl_80371C30[group->_14 + index].obj;

    if ((s32)(sprite->_5C >> 16) >= frame) {
        sprite->_68 = 0;
        return 1;
    }
    return 0;
}

// .text:0x80042D38 size:0x30
void MenuSetState(u16 scene) {
    lbl_803CBBCC->previousStep = lbl_803CBBCC->step;
    lbl_803CBBCC->previousSubstep = lbl_803CBBCC->substep;
    lbl_803CBBCC->step = scene;
    lbl_803CBBCC->substep = 0;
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
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        break;
    case 0x200:
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        break;
    case 1:
    case 2:
    case 4:
    case 8:
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        break;
    }
}

// .text:0x80042BF0 size:0x54
s32 randRange_FUN_80042bf0(s32 min, s32 max) {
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

    if (g_d_GameSettings.GameModeSelected == 5) {
        return;
    }
    slot = lbl_803297E0.pause.slot[team] - 1;
    if (lbl_80361B20[inMemRoster[team][slot].stats.CharID] == 0) {
        return;
    }
    lbl_8034E9A0._4720[team]++;
    if (lbl_8034E9A0._4720[team] == 2) {
        lbl_8034E9A0._4720[team] = 0;
    }
    if (g_d_GameSettings.GameModeSelected != 5) {
        lbl_8034E9A0._489B[team][slot] ^= 1;
        memcpy(lbl_802E4B00[team], lbl_8034E9A0._489B[team], 9);
    } else {
        lbl_8034E9A0._489B[0][slot] = 1;
    }
    if (lbl_8034E9A0._489B[team][slot] != 0) {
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
        copyRosterEntry(&inMemRoster[team][slot], &lbl_8034E9A0.chars[t][p]);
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
