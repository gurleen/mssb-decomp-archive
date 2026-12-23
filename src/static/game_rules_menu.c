#include "static/spani_enums.h"
#include "static/game_rules_menu.h"
#include "static/team_setup.h"
#include "static/menu_screen.h"
#include "static/menu_sprites.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "static/spani_default.h"
#include "static/sound_system.h"
#include "static/static_80062578.h"
#include "static/selection_state.h"
#include "static/orderchange.h"
#include "static/text.h"
#include "static/spani_work.h"

static inline SpaniObj* getSpaniObj(SpaniTask* task, s32 id) {
    return gSlotTable[task->_14 + id].obj;
}


extern SpaniTask* gCurrentTask;

u8 lbl_802E4BB0[16];

static inline BOOL isLockState(s32 lock, s32 state) {
    return lock == state ? TRUE : FALSE;
}

static inline BOOL isAnimDone(void* task, s32 id, s32 frame) {
    return SlotObjStopAtFrame(task, id, frame) != 0;
}

static inline u8 stopAtEnd(SpaniTask* task, s32 id, s32 frame) {
    if ((s32)(getSpaniObj(task, id)->_5C >> 16) >= frame) {
        getSpaniObj(task, id)->_68 = SPANI_PLAY_MODE_STOP;
        return TRUE;
    }
    return FALSE;
}

static inline u8 stopAtStart(SpaniTask* task, s32 id) {
    if ((s32)(getSpaniObj(task, id)->_5C >> 16) <= 0) {
        getSpaniObj(task, id)->_68 = SPANI_PLAY_MODE_STOP;
        return TRUE;
    }
    return FALSE;
}

static inline BOOL isStopAtEnd(SpaniTask* task, s32 id, s32 frame) {
    return stopAtEnd(task, id, frame) != 0;
}

static inline BOOL isStopAtStart(SpaniTask* task, s32 id) {
    return stopAtStart(task, id) != 0;
}

static inline SpaniObj* getTeamObj(SpaniTask* task, s32 offset, s32 id) {
    return gSlotTable[task->_14 + id + offset].obj;
}

static inline void setScreen(s16 id) {
    gScreenBanner._00 = id;
    gScreenBanner._09 = gScreenBanner._08;
    gScreenBanner._08 = gScreenBannerTable[id].frame;
}

// .text:0x800569C8 size:0x11C
void MatchOptionsViewOpen(void) {
    if (g_d_GameSettings._06 == 2) {
        InsertQueue(ScreenBannerTaskInit, 0);
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            setScreen(0x15);
        } else {
            setScreen(7);
        }
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        setScreen(0x14);
    } else {
        setScreen(6);
    }
    InsertQueue(MatchOptionsViewCreate, 0x3000);
}

// .text:0x80056120 size:0x8A8
void MatchOptionsViewCreate(void) {
    SpaniTask* task = gCurrentTask;
    s32 i;
    s32 j;
    BOOL star;
    s32 captain;

    for (i = 0; i < 4; i++) {
        lbl_802E4BB0[i * 4] = lbl_803C5F04.toggle[i][0];
        lbl_802E4BB0[i * 4 + 1] = lbl_803C5F04.toggle[i][1];
        lbl_802E4BB0[i * 4 + 2] = lbl_803C5F04.toggle[i][2];
        lbl_802E4BB0[i * 4 + 3] = lbl_803C5F04.toggle[i][3];
    }
    lbl_802E4BB0[2] = lbl_803C5F04.option[2];
    lbl_802E4BB0[3] = lbl_803C5F04.option[3];
    lbl_802E4BB0[4] = lbl_803C5F04.option[4];
    for (i = 0; i < 4; i++) {
        lbl_803C5EE0.cursor[i] = lbl_803C5F04.cursor[i];
    }
    SlotTaskCreate(task, lbl_800FF540);
    for (i = 1; i < 5; i++) {
        SlotObjSetLayerCell(task, i + 1, 1, 0x110, i - 1);
        if (i > 1) {
            gSlotTable[task->_14 + 0x1D + i - 2].obj->_5C = (i - 2) << 16;
            gSlotTable[task->_14 + 0x1D + i - 2].obj->_54 &= ~SPANI_FLAG_VISIBLE;
        }
    }
    gSlotTable[task->_14 + 0xC + lbl_803C5F04.option[1]].obj->_64 = 0x107;
    gSlotTable[task->_14 + 0xE + (lbl_803C5F04.option[2] ^ 1)].obj->_64 = 0x107;
    SlotObjSetLayerCell(task, 0x20, 1, 0xF9, lbl_803C5F04.option[2] ^ 1);
    gSlotTable[task->_14 + 0x10 + lbl_803C5F04.option[3]].obj->_64 = 0x109;
    SlotObjSetLayerCell(task, 0x21, 1, 0xF9, lbl_803C5F04.option[3] + 2);
    gSlotTable[task->_14 + 0x15 + (lbl_803C5F04.option[4] ^ 1)].obj->_64 = 0x107;
    SlotObjSetLayerCell(task, 0x22, 1, 0xF9, lbl_803C5F04.option[4] ^ 1);
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings._10 == 0 && i != 0) {
            SlotObjSetLayerCell(task, i + 0xC, 1, 0x116, 0xD);
        } else {
            SlotObjSetLayerCell(task, i + 0xC, 1, 0x116, gGameSetup.ports[i] + 9);
        }
        SlotObjSetLayerCell(task, i + 0xE, 1, 0x116, i + 2);
        SlotObjSetLayerCell(task, i + 0x15, 1, 0x116, i + 2);
    }
    for (i = 0; i < 5; i++) {
        SlotObjSetLayerCell(task, i + 0x10, 1, 0x116, i + 4);
    }
    for (i = 0; i < 2; i++) {
        gSlotTable[task->_14 + 0x18 + i].obj->_5C = gGameSetup.logos[i] << 16;
    }
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings._10 == 0 && i != 0) {
            if (gGameSetup.ports[0] == 0) {
                SlotObjSetLayerCell(task, i + 0x27, 1, 0x46, 5);
            } else {
                SlotObjSetLayerCell(task, i + 0x27, 1, 0x46, 4);
            }
        } else {
            SlotObjSetLayerCell(task, i + 0x27, 1, 0x46, gGameSetup.ports[i]);
        }
        star = FALSE;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && i != 0) {
            star = TRUE;
        }
        if (star) {
            captain = starMissionCompletionTracker.signedOpponentCaptain;
        } else {
            captain = gGameSetup.captains[i];
        }
        gSlotTable[task->_14 + 0x3D + i].obj->_5C = (u32)captain << 16;
        SlotObjSetLayerCell(task, i * 4 + 0x2B, 1, 0x11A, 0);
        SlotObjSetLayerCell(task, i * 4 + 0x2C, 1, 0x11A, 1);
        SlotObjSetLayerCell(task, i * 4 + 0x2D, 1, 0x11A, 2);
        SlotObjSetLayerCell(task, i * 4 + 0x2E, 1, 0x11A, 3);
        for (j = 0; j < 4; j++) {
            if (j == 0) {
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 1, 0x116, 1);
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 2, 0x116, 0);
                gSlotTable[task->_14 + 0x33 + j + i * 4].obj->_5C = lbl_803C5F04.toggle[i][j] * (10 << 16);
            } else if (j == 3) {
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 1, 0x116, 2);
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 2, 0x116, 3);
                gSlotTable[task->_14 + 0x33 + j + i * 4].obj->_5C = (lbl_803C5F04.toggle[i][j] ^ 1) * (10 << 16);
            } else {
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 1, 0x116, 1);
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 2, 0x116, 0xE);
                gSlotTable[task->_14 + 0x33 + j + i * 4].obj->_5C = lbl_803C5F04.toggle[i][j] * (10 << 16);
            }
            if (lbl_803C5F04.toggle[i][j] != 0) {
                if (j != 3) {
                    gSlotTable[task->_14 + 0x47 + j * 4 + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x49 + j * 4 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                } else {
                    gSlotTable[task->_14 + 0x47 + j * 4 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x49 + j * 4 + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                }
            } else if (j != 3) {
                gSlotTable[task->_14 + 0x47 + j * 4 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x49 + j * 4 + i].obj->_54 |= SPANI_FLAG_VISIBLE;
            } else {
                gSlotTable[task->_14 + 0x47 + j * 4 + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x49 + j * 4 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            }
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        SlotObjSetLayerCell(task, 0x57, 1, 0x20, g_d_GameSettings.StadiumID);
    } else {
        getSpaniObj(task, 0x57)->_54 &= ~SPANI_FLAG_VISIBLE;
    }
    lbl_803C5EE0._15 = 0;
    gCurrentTask->fn = MatchOptionsViewTask;
}

static inline s32 countAnimDone(void* task, s32 id, s32 frame, s32* count) {
    (*count)++;
    return SlotObjStopAtFrame(task, id, frame) != 0;
}

static inline void checkOptionEntry(SpaniTask* task, s32 port) {
    s32 done;
    s32 count;

    if (gPadStep.rows[8].port[port] == 1) {
        done = 0;
        count = 0;
        if (lbl_803C5F04._36 == 0) {
            if (lbl_803C5F04.option[1] == 1) {
                count++;
                done += (SlotObjStopAtFrame(task, 0x1A, 5) != 0);
            } else {
                count++;
                done += (SlotObjStopAtFrame(task, 0x1A, 0x19) != 0);
            }
            if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                done += countAnimDone(task, 0x57, 0x14, &count);
            }
        }
        done += countAnimDone(task, 0x1B, 0x21, &count);
        done += countAnimDone(task, 0x58, 10, &count);
        if (done == count) {
            PadUnlock(port);
            gPadStep.rows[8].port[port] = 2;
        }
    }
}

static inline void checkOptionExit(SpaniTask* task, s32 port) {
    s32 done;
    s32 count;

    if (gPadStep.rows[8].port[port] == 1) {
        done = 0;
        count = 0;
        if (lbl_803C5F04._36 == 0) {
            if (lbl_803C5F04.option[1] == 1) {
                done += countAnimDone(task, 0x1A, 0, &count);
            } else {
                done += countAnimDone(task, 0x1A, 0x1E, &count);
            }
        }
        done += countAnimDone(task, 0x1B, 0, &count);
        if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            done += countAnimDone(task, 0x57, 0x1E, &count);
        }
        if (done == count) {
            lbl_803C5EE0._15 = 1;
            PadUnlock(port);
            gPadStep.rows[8].port[port] = 2;
        }
    }
}

static inline void resetOptionCursors(SpaniTask* task) {
    s8 a;
    s8 b;

    if (gPadStep.rows[8].port[0] == 0) {
        a = lbl_803C5F04.cursor[0];
        b = lbl_803C5F04.cursor[1];
        lbl_803C5F04.prevCursor[1] = 0;
        lbl_803C5F04.cursor[1] = 0;
        lbl_803C5F04.prevCursor[0] = 0;
        lbl_803C5F04.cursor[0] = 0;
        getSpaniObj(task, 0x26)->_68 = SPANI_PLAY_MODE_REVERSE;
        getSpaniObj(task, 0x29)->_68 = SPANI_PLAY_MODE_REVERSE;
        getSpaniObj(task, 0x2A)->_68 = SPANI_PLAY_MODE_REVERSE;
        getSpaniObj(task, 0xB)->_54 |= SPANI_FLAG_VISIBLE;
        getSpaniObj(task, 0xB)->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x2B + a].obj->_5C = 10 << 16;
        gSlotTable[task->_14 + 0x2B + a].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        gSlotTable[task->_14 + 0x3F + a * 2].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        if (g_d_GameSettings._10 == 1) {
            gSlotTable[task->_14 + 0x2F + b].obj->_5C = 10 << 16;
            gSlotTable[task->_14 + 0x2F + b].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 0x40 + b * 2].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        }
        getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSpaniObj(task, 0x58)->_68 = SPANI_PLAY_MODE_REVERSE;
        PadAddLock(0);
        gPadStep.rows[8].port[0] = 1;
    }
    if (gPadStep.rows[8].port[0] == 1 && isAnimDone(task, 0x58, 10) == TRUE) {
        PadUnlock(0);
        gPadStep.rows[8].port[0] = 2;
    }
}

// .text:0x800559EC size:0x734
void MatchOptionsViewTask(void) {
    SpaniTask* task = gCurrentTask;
    s32 port;

    for (port = 0; port < 2; port++) {
        switch (gPadStep.step[port]) {
        case 41:
            MatchOptionsViewAnimateOpen(task, port);
            checkOptionEntry(task, port);
            break;
        case 42:
            if (gPadStep.rows[8].port[port] == 0) {
                if (lbl_803C5F04._36 == 0) {
                    getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_REVERSE;
                    if (lbl_803C5F04.option[1] == 1) {
                        getSpaniObj(task, 0x1A)->_68 = SPANI_PLAY_MODE_REVERSE;
                    } else {
                        getSpaniObj(task, 0x1A)->_68 = SPANI_PLAY_MODE_FORWARD;
                    }
                } else {
                    getSpaniObj(task, 0x26)->_68 = SPANI_PLAY_MODE_REVERSE;
                }
                getSpaniObj(task, 6)->_68 = SPANI_PLAY_MODE_REVERSE;
                getSpaniObj(task, 0x1B)->_68 = SPANI_PLAY_MODE_REVERSE;
                getSpaniObj(task, 0x17)->_68 = SPANI_PLAY_MODE_REVERSE;
                getSpaniObj(task, 0x1C)->_68 = SPANI_PLAY_MODE_REVERSE;
                if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                    getSpaniObj(task, 0x57)->_5C = 0x14 << 16;
                    getSpaniObj(task, 0x57)->_68 = SPANI_PLAY_MODE_FORWARD;
                }
                PadAddLock(port);
                gPadStep.rows[8].port[port] = 1;
            }
            checkOptionExit(task, port);
            break;
        case 43:
            MatchOptionsViewShowControlPage(task, port);
            if (gPadStep.rows[8].port[port] == 1 && isAnimDone(task, 0x58, 0x14) == TRUE) {
                PadUnlock(port);
                gPadStep.rows[8].port[port] = 2;
            }
            break;
        case 44:
            resetOptionCursors(task);
            break;
        case 48:
            MatchOptionsViewAnimateChange(task, port);
            MatchOptionsViewWaitChangeAnim(task, port);
            break;
        case 49:
            if (gPadStep.rows[8].port[port] == 0) {
                getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_REVERSE;
                getSpaniObj(task, 6)->_68 = SPANI_PLAY_MODE_REVERSE;
                getSpaniObj(task, 0xB)->_5C = 10 << 16;
                getSpaniObj(task, 0xB)->_68 = SPANI_PLAY_MODE_REVERSE;
                getSpaniObj(task, 0x1B)->_68 = SPANI_PLAY_MODE_FORWARD;
                if (lbl_803C5F04._36 == 0) {
                    getSpaniObj(task, 0x58)->_68 = SPANI_PLAY_MODE_REVERSE;
                } else {
                    getSpaniObj(task, 0x58)->_68 = SPANI_PLAY_MODE_FORWARD;
                }
                PadAddLock(port);
                gPadStep.rows[8].port[port] = 1;
            }
            if (gPadStep.rows[8].port[port] == 1 && g_d_GameSettings.GameModeSelected != GAME_TYPE_EXHIBITION_GAME) {
                PadUnlock(port);
                gPadStep.rows[8].port[port] = 2;
            }
            break;
        }
    }
    if (lbl_803C5EE0._15 != 0) {
        lbl_803C5EE0._15 = 0;
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x80055798 size:0x254
void MatchOptionsViewAnimateOpen(SpaniTask* task, s32 port) {
    s32 i;

    if (isLockState(gPadStep.rows[8].port[port], 0)) {
        if (lbl_803C5F04._36 == 0) {
            if (lbl_803C5F04.option[1] == 1) {
                gSlotTable[task->_14 + 0x1A].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                getSpaniObj(task, 0x1A)->_5C = 0x1E0000;
                getSpaniObj(task, 0x1A)->_68 = SPANI_PLAY_MODE_REVERSE;
            }
            gSlotTable[task->_14 + 0x6].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0xB].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x1B].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x1C].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            for (i = 0; i < 3; i++) {
                getSpaniObj(task, i + 0x20)->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                getSpaniObj(task, 0x57)->_5C = 0x1E0000;
                getSpaniObj(task, 0x57)->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        } else {
            gSlotTable[task->_14 + 0x26].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x29].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x2A].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x6].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0xB].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x1B].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        }
        gSlotTable[task->_14 + 0x58].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        PadAddLock(port);
        gPadStep.rows[8].port[port] = 1;
    }
}

static inline void animRowSelection(SpaniTask* task, u8 row, s8 sel) {
    switch (row) {
    case 1:
        gSlotTable[task->_14 + 0xC + sel].obj->_64 = 0x107;
        gSlotTable[task->_14 + 0xC + sel].obj->_5C = 10 << 16;
        gSlotTable[task->_14 + 0xC + sel].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        break;
    case 2:
        gSlotTable[task->_14 + 0xE + (sel ^ 1)].obj->_64 = 0x107;
        gSlotTable[task->_14 + 0xE + (sel ^ 1)].obj->_5C = 10 << 16;
        gSlotTable[task->_14 + 0xE + (sel ^ 1)].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        break;
    case 3:
        gSlotTable[task->_14 + 0x10 + sel].obj->_64 = 0x109;
        gSlotTable[task->_14 + 0x10 + sel].obj->_5C = 10 << 16;
        gSlotTable[task->_14 + 0x10 + sel].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        break;
    case 4:
        gSlotTable[task->_14 + 0x15 + (sel ^ 1)].obj->_64 = 0x107;
        gSlotTable[task->_14 + 0x15 + (sel ^ 1)].obj->_5C = 10 << 16;
        gSlotTable[task->_14 + 0x15 + (sel ^ 1)].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        break;
    }
}

// .text:0x80055374 size:0x424
void MatchOptionsViewShowControlPage(SpaniTask* task, s32 port) {
    s8 id;
    s8 next;
    s32 i;

    if (isLockState(gPadStep.rows[8].port[port], 0)) {
        id = 0x15;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            id = 7;
        }
        setScreen(id);
        gSlotTable[task->_14 + 0x26].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x29].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x2A].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        next = lbl_803C5F04.prevCursor[port];
        lbl_803C5F04.prevCursor[port] = 0;
        getTeamObj(task, next, 1)->_5C = 0;
        getTeamObj(task, next, 1)->_68 = SPANI_PLAY_MODE_STOP;
        animRowSelection(task, next, lbl_803C5F04.option[(u8)next]);
        getSpaniObj(task, 0)->_5C = 10 << 16;
        getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_REVERSE;
        for (i = 0; i < 2; i++) {
            if (g_d_GameSettings._10 != 0 || i == 0) {
                gSlotTable[task->_14 + 0x2B + lbl_803C5F04.cursor[i] + i * 4].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x3F + lbl_803C5F04.cursor[i] * 2 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        }
        gSlotTable[task->_14 + 0xB].obj->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x58].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        PadAddLock(port);
        gPadStep.rows[8].port[port] = 1;
    }
}

// .text:0x80054B00 size:0x874
void MatchOptionsViewAnimateChange(SpaniTask* task, s32 port) {
    s8 cur;
    s8 next;
    s8 a;
    s8 b;

    if (isLockState(gPadStep.rows[8].port[port], 0)) {
        cur = lbl_803C5F04.cursor[port];
        next = lbl_803C5F04.prevCursor[port];
        if (cur != 0) {
            if (lbl_803C5F04._36 == 0) {
                a = lbl_803C5F04.option[cur];
                b = lbl_803C5F04.prevOption[next];
            } else {
                a = lbl_803C5F04.toggle[port][cur];
                b = lbl_803C5F04.prevToggle[port][next];
            }
        } else if (lbl_803C5F04._36 == 1) {
            a = lbl_803C5F04.toggle[port][cur];
            b = lbl_803C5F04.prevToggle[port][next];
        }
        if (cur != next) {
            if (lbl_803C5F04._36 == 0) {
                if (cur == 0) {
                    getTeamObj(task, next, 1)->_5C = 0;
                    getTeamObj(task, next, 1)->_68 = SPANI_PLAY_MODE_STOP;
                    getSpaniObj(task, 0xB)->_5C = 0;
                    getSpaniObj(task, 0xB)->_68 = SPANI_PLAY_MODE_FORWARD;
                    animRowSelection(task, next, lbl_803C5F04.option[(u8)next]);
                } else if (next == 0) {
                    getTeamObj(task, cur, 1)->_68 = SPANI_PLAY_MODE_FORWARD;
                    getSpaniObj(task, 0xB)->_5C = 10 << 16;
                    getSpaniObj(task, 0xB)->_68 = SPANI_PLAY_MODE_REVERSE;
                } else if (next != 0) {
                    getTeamObj(task, cur, 1)->_68 = SPANI_PLAY_MODE_FORWARD;
                    getTeamObj(task, next, 1)->_5C = 0;
                    getTeamObj(task, next, 1)->_68 = SPANI_PLAY_MODE_STOP;
                    animRowSelection(task, next, lbl_803C5F04.option[(u8)next]);
                }
            } else {
                if (port == 0) {
                    getSpaniObj(task, 0xB)->_5C = 0;
                    getSpaniObj(task, 0xB)->_68 = SPANI_PLAY_MODE_STOP;
                }
                gSlotTable[task->_14 + 0x2B + cur + port * 4].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x3F + cur * 2 + port].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x2B + next + port * 4].obj->_5C = 0;
                gSlotTable[task->_14 + 0x2B + next + port * 4].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 0x3F + next * 2 + port].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            }
            if (lbl_803C5F04._36 == 0) {
                MatchOptionsViewAnimateOptionRow(cur, next, task);
            }
        } else if (next == cur && a != b) {
            if (lbl_803C5F04._36 == 0 && cur != 0) {
                MatchOptionsViewAnimateOptionRow(cur, next, task);
            } else if (lbl_803C5F04._36 == 1) {
                if (lbl_803C5F04.dir[port] == 0) {
                    gSlotTable[task->_14 + 0x33 + cur + port * 4].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                    gSlotTable[task->_14 + 0x47 + cur * 4 + port].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x49 + cur * 4 + port].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x47 + cur * 4 + port].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 0x49 + cur * 4 + port].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                } else {
                    gSlotTable[task->_14 + 0x33 + cur + port * 4].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x47 + cur * 4 + port].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x49 + cur * 4 + port].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x47 + cur * 4 + port].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x49 + cur * 4 + port].obj->_68 = SPANI_PLAY_MODE_STOP;
                }
            }
        }
        PadAddLock(port);
        gPadStep.rows[8].port[port] = 1;
    }
}

// .text:0x80054910 size:0x1F0
void MatchOptionsViewWaitChangeAnim(void* task, s32 port) {
    s8 cur;
    s8 next;
    s8 a;
    s8 b;
    s32 done;
    s32 waited;

    if (isLockState(gPadStep.rows[8].port[port], 1)) {
        cur = lbl_803C5F04.cursor[port];
        next = lbl_803C5F04.prevCursor[port];
        // The original only loads both option values for a nonzero cursor.
        if (cur != 0) {
            if (lbl_803C5F04._36 == 0) {
                a = lbl_803C5F04.option[cur];
                b = lbl_803C5F04.prevOption[next];
            } else {
                a = lbl_803C5F04.toggle[port][cur];
                b = lbl_803C5F04.prevToggle[port][next];
            }
        }
        done = 0;
        waited = 0;
        if (next == cur && a != b) {
            if (lbl_803C5F04._36 == 0 && cur != 0) {
                switch (cur) {
                case 1:
                    if (a != 0) {
                        waited++;
                        done = isAnimDone(task, 0x1A, 5);
                    } else {
                        waited++;
                        done = isAnimDone(task, 0x1A, 0x19);
                    }
                    break;
                }
            } else if (lbl_803C5F04._36 == 1) {
                if (lbl_803C5F04.dir[port] == 0) {
                    waited++;
                    done = isAnimDone(task, cur + 0x33 + port * 4, 0);
                } else {
                    waited++;
                    done = isAnimDone(task, cur + 0x33 + port * 4, 10);
                }
            }
        }
        if (done == waited) {
            PadUnlock(port);
            gPadStep.rows[8].port[port] = 2;
        }
    }
}

// .text:0x800542C4 size:0x64C
void MatchOptionsViewAnimateOptionRow(u8 row, u8 cur, SpaniTask* task) {
    s32 i;
    s8 sel = lbl_803C5F04.option[row];
    s8 sel2 = lbl_803C5F04.prevOption[row];

    switch (row) {
    case 1:
        for (i = 0; i < 2; i++) {
            gSlotTable[task->_14 + 0xC + i].obj->_64 = 0x106;
            if (i == sel) {
                gSlotTable[task->_14 + 0xC + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (row == cur) {
                gSlotTable[task->_14 + 0xC + i].obj->_5C = 10 << 16;
                gSlotTable[task->_14 + 0xC + i].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            }
            if (row == cur) {
                if (sel != 0) {
                    getSpaniObj(task, 0x1A)->_5C = 0x19 << 16;
                    getSpaniObj(task, 0x1A)->_68 = SPANI_PLAY_MODE_REVERSE;
                } else {
                    getSpaniObj(task, 0x1A)->_5C = 5 << 16;
                    getSpaniObj(task, 0x1A)->_68 = SPANI_PLAY_MODE_FORWARD;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            gSlotTable[task->_14 + 0xE + i].obj->_64 = 0x106;
            if ((i == sel) ^ 1) {
                gSlotTable[task->_14 + 0xE + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (row == cur) {
                gSlotTable[task->_14 + 0xE + i].obj->_5C = 10 << 16;
                gSlotTable[task->_14 + 0xE + i].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        }
        getSpaniObj(task, 0x20)->_5C = 0;
        getSpaniObj(task, 0x23)->_5C = 10 << 16;
        SlotObjSetLayerCell(task, 0x20, 1, 0xF9, lbl_803C5F04.option[2] ^ 1);
        SlotObjSetLayerCell(task, 0x23, 1, 0xF9, lbl_803C5F04.prevOption[2] ^ 1);
        getSpaniObj(task, 0x20)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSpaniObj(task, 0x23)->_68 = SPANI_PLAY_MODE_REVERSE;
        break;
    case 3:
        for (i = 0; i < 5; i++) {
            if (i == sel) {
                gSlotTable[task->_14 + 0x10 + i].obj->_64 = 0x108;
                gSlotTable[task->_14 + 0x10 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (i == sel2 && row == cur) {
                gSlotTable[task->_14 + 0x10 + i].obj->_64 = 0x108;
                gSlotTable[task->_14 + 0x10 + i].obj->_5C = 10 << 16;
                gSlotTable[task->_14 + 0x10 + i].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        }
        getSpaniObj(task, 0x21)->_5C = 0;
        getSpaniObj(task, 0x24)->_5C = 10 << 16;
        SlotObjSetLayerCell(task, 0x21, 1, 0xF9, lbl_803C5F04.option[3] + 2);
        SlotObjSetLayerCell(task, 0x24, 1, 0xF9, lbl_803C5F04.prevOption[3] + 2);
        getSpaniObj(task, 0x21)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSpaniObj(task, 0x24)->_68 = SPANI_PLAY_MODE_REVERSE;
        break;
    case 4:
        for (i = 0; i < 2; i++) {
            gSlotTable[task->_14 + 0x15 + i].obj->_64 = 0x106;
            if ((i == sel) ^ 1) {
                gSlotTable[task->_14 + 0x15 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (row == cur) {
                gSlotTable[task->_14 + 0x15 + i].obj->_5C = 10 << 16;
                gSlotTable[task->_14 + 0x15 + i].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        }
        getSpaniObj(task, 0x22)->_5C = 0;
        getSpaniObj(task, 0x25)->_5C = 10 << 16;
        SlotObjSetLayerCell(task, 0x22, 1, 0xF9, lbl_803C5F04.option[4] ^ 1);
        SlotObjSetLayerCell(task, 0x25, 1, 0xF9, lbl_803C5F04.prevOption[4] ^ 1);
        getSpaniObj(task, 0x22)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSpaniObj(task, 0x25)->_68 = SPANI_PLAY_MODE_REVERSE;
        break;
    }
}

static inline void resetMenuText(void) {
    s32 i;

    gScreenBanner._25 = 0;
    gScreenBanner._24 = 0;
    gScreenBanner._05 = 0;
    gScreenBanner._04 = 0;
    for (i = 0; i < 10; i++) {
        gScreenBanner._0A[i] = -1;
    }
}

// .text:0x80053FE8 size:0x2DC
void ScreenBannerTaskInit(void) {
    SpaniTask* task = gCurrentTask;
    s32 i;

    resetMenuText();
    SlotTaskCreate(task, lbl_800FEB30);
    getSpaniObj(task, 6)->_5C = (gScreenBanner._03 + gScreenBannerTable[gScreenBanner._00]._00) << 16;
    getSpaniObj(task, 5)->_5C = gScreenBannerTable[gScreenBanner._00]._06 << 16;
    SlotObjSetLayerCell(task, 5, 1, 0xEF, gScreenBannerTable[gScreenBanner._00]._02);
    getSpaniObj(task, 4)->_5C = gScreenBannerTable[gScreenBanner._00]._04 << 16;
    getSpaniObj(task, 3)->_5C = gScreenBannerTable[gScreenBanner._00]._06 << 16;
    gScreenBanner._27 = 1;
    getSpaniObj(task, 7)->_5C = gScreenBanner._08 << 16;
    getSpaniObj(task, 8)->_5C = gScreenBanner._09 << 16;
    if (gScreenBannerTable[gScreenBanner._00].textBegin != 0xFFFF) {
        gScreenBanner._14 = gScreenBannerTable[gScreenBanner._00].textEnd - gScreenBannerTable[gScreenBanner._00].textBegin;
        for (i = 0; i < 10; i++) {
            if (i < gScreenBanner._14) {
                gScreenBanner._0A[i] = TextCreateForObject((struct TextModelSet*)task, i + 0x16, 0, 0, i + gScreenBannerTable[gScreenBanner._00].textBegin, 0);
            } else {
                gScreenBanner._0A[i] = TextCreateForObject((struct TextModelSet*)task, i + 0x16, 0, 0, gScreenBannerTable[gScreenBanner._00].textBegin, 0);
            }
        }
    } else {
        getSpaniObj(task, 9)->_54 &= ~SPANI_FLAG_VISIBLE;
    }
    gScreenBanner._26 = 0;
    gCurrentTask->fn = ScreenBannerTaskUpdate;
}

// .text:0x80053810 size:0x7D8
void ScreenBannerTaskUpdate(void) {
    SpaniTask* task = gCurrentTask;
    s32 i;
    s32 done;

    if (gScreenBanner._26 != 0 ? TRUE : FALSE) {
        gScreenBanner._26 = 0;
    } else {
        switch (gScreenBanner._06) {
        case 0:
            if (gScreenBanner._04 == 0) {
                gScreenBanner._04 = 1;
                getSpaniObj(task, 0)->_5C = 0;
            }
            if (gScreenBanner._05 != 0) {
                getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_FORWARD;
                getSpaniObj(task, 9)->_68 = SPANI_PLAY_MODE_REVERSE;
                gScreenBanner._05 = 0;
                gScreenBanner._24 = 1;
            }
            if (gScreenBanner._24 == 0) {
                stopAtEnd(task, 0, 0x14);
            } else if (gScreenBanner._24 != 0) {
                if (isStopAtEnd(task, 0, 0x28) + isStopAtStart(task, 9) == 2) {
                    gScreenBanner._24 = 0;
                    gScreenBanner._04 = 0;
                    gScreenBanner._25 = 1;
                }
            }
            if (gScreenBanner._01 != gScreenBanner._00 || gScreenBanner._02 != gScreenBanner._03) {
                getSpaniObj(task, 6)->_5C = (gScreenBanner._03 + gScreenBannerTable[gScreenBanner._00]._00) << 16;
                SlotObjSetLayerCell(task, 5, 1, 0xEF, gScreenBannerTable[gScreenBanner._00]._02);
                getSpaniObj(task, 5)->_5C = gScreenBannerTable[gScreenBanner._00]._06 << 16;
                getSpaniObj(task, 6)->_5C = gScreenBannerTable[gScreenBanner._00]._04 << 16;
                getSpaniObj(task, 1)->_5C = 0;
                getSpaniObj(task, 2)->_5C = 10 << 16;
                getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_FORWARD;
                getSpaniObj(task, 2)->_68 = SPANI_PLAY_MODE_REVERSE;
                getSpaniObj(task, 7)->_5C = gScreenBanner._08 << 16;
                if (gScreenBanner._27 != 0) {
                    getSpaniObj(task, 8)->_5C = gScreenBanner._08 << 16;
                    gScreenBanner._27 = 0;
                } else {
                    getSpaniObj(task, 8)->_5C = gScreenBanner._09 << 16;
                }
                gScreenBanner._14 = gScreenBannerTable[gScreenBanner._00].textEnd - gScreenBannerTable[gScreenBanner._00].textBegin;
                if (gScreenBanner._14 == 0) {
                    getSpaniObj(task, 9)->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                for (i = 0; i < 10; i++) {
                    if (i < gScreenBanner._14) {
                        gSlotTable[task->_14 + 0x16 + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                        if (gScreenBanner._0A[i] != -1) {
                            TextSetString(gScreenBanner._0A[i], 0, i + gScreenBannerTable[gScreenBanner._00].textBegin);
                        } else {
                            gScreenBanner._0A[i] = TextCreateForObject((struct TextModelSet*)task, i + 0x16, 0, 0, i + gScreenBannerTable[gScreenBanner._00].textBegin, 0);
                        }
                    } else {
                        gSlotTable[task->_14 + 0x16 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    }
                    if (i == 0) {
                        gSlotTable[task->_14 + 10 + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                    }
                    gSlotTable[task->_14 + 10 + i].obj->_5C = 0;
                    gSlotTable[task->_14 + 10 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
                    if (i != 0) {
                        gSlotTable[task->_14 + 10 + i].obj->_5C = 0;
                        gSlotTable[task->_14 + 10 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x16 + i].obj->_5C = 0;
                        gSlotTable[task->_14 + 0x16 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    }
                }
                gScreenBanner._20 = 0;
                gScreenBanner._23 = 0;
            }
            ScreenBannerUpdateLines(task);
            break;
        case 1:
            if (gScreenBanner._07 == 0) {
                getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_REVERSE;
                getSpaniObj(task, 3)->_54 &= ~SPANI_FLAG_VISIBLE;
                gScreenBanner._07 = 1;
            } else {
                done = isStopAtStart(task, 0);
                if (done == 1) {
                    gScreenBanner._07 = 0;
                    gScreenBanner._06 = 0;
                }
            }
            break;
        case 2:
            if (gScreenBanner._07 == 0) {
                getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_FORWARD;
                getSpaniObj(task, 3)->_54 |= SPANI_FLAG_VISIBLE;
                gScreenBanner._07 = 1;
            } else {
                done = isStopAtEnd(task, 0, 0x14);
                if (done == 1) {
                    gScreenBanner._07 = 0;
                    gScreenBanner._06 = 0;
                }
            }
            break;
        }
        gScreenBanner._01 = gScreenBanner._00;
        gScreenBanner._02 = gScreenBanner._03;
        if (gScreenBanner._25 == 0) {
            return;
        }
    }
    gScreenBanner._01 = 0;
    gScreenBanner._00 = 0;
    gScreenBanner._20 = 0;
    gScreenBanner._21 = 0;
    gScreenBanner._22 = 0;
    gScreenBanner._03 = 0;
    for (i = 0; i < 10; i++) {
        TextClearSlot(gScreenBanner._0A[i]);
    }
    TextReleaseTaskRefs((struct TextModelSet*)task);
    SlotTaskRelease(task);
    RemoveQueue();
}

// .text:0x800531D0 size:0x640
void ScreenBannerUpdateLines(SpaniTask* task) {
    s32 i;
    s32 len;

    if (gScreenBannerTable[gScreenBanner._00].textBegin != 0xFFFF) {
        if (gScreenBanner._20 == 0) {
            for (i = 0; i < gScreenBanner._14; i++) {
                getTeamObj(task, i, 0x16)->_54 |= SPANI_FLAG_VISIBLE;
            }
            getSpaniObj(task, 9)->_54 |= SPANI_FLAG_VISIBLE;
            if ((getSpaniObj(task, 9)->_5C >> 16) == 0xF) {
                if (gScreenBanner._23 == 0) {
                    len = TextMeasureWidth(gScreenBanner._0A[0]);
                    for (i = 0; i < 10; i++) {
                        gScreenBanner._16[i] = 0xFF;
                    }
                    gScreenBanner._15 = 0;
                    getSpaniObj(task, 10)->_5C = len << 16;
                    getSpaniObj(task, 10)->_68 = SPANI_PLAY_MODE_STOP;
                    getSpaniObj(task, 0x15)->_5C = 0;
                    getSpaniObj(task, 0x15)->_54 |= SPANI_FLAG_VISIBLE;
                    if (gScreenBannerTable[gScreenBanner._00]._0E != 0) {
                        getSpaniObj(task, 0x15)->_68 = SPANI_PLAY_MODE_FORWARD;
                        gScreenBanner._23 = 1;
                    } else {
                        getSpaniObj(task, 0x15)->_68 = SPANI_PLAY_MODE_STOP;
                    }
                }
                if ((getSpaniObj(task, 0x15)->_5C >> 16) > 0xF && gScreenBanner._23 != 0) {
                    gScreenBanner._20 = 1;
                    gScreenBanner._23 = 0;
                }
            }
        } else if (gScreenBanner._20 == 1) {
            if ((getSpaniObj(task, 0x15)->_5C >> 16) == 0x73) {
                gScreenBanner._20 = 2;
                getSpaniObj(task, 10)->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        } else if (gScreenBanner._20 == 2) {
            TextMeasureWidth(gScreenBanner._0A[gScreenBanner._15]);
            len = TextMeasureWidth(gScreenBanner._0A[gScreenBanner._15]);
            if ((gSlotTable[task->_14 + 10 + gScreenBanner._15].obj->_5C >> 16) > len) {
                gScreenBanner._16[gScreenBanner._15] = gScreenBanner._15;
                gScreenBanner._15++;
                if (gScreenBanner._15 == gScreenBanner._14) {
                    gScreenBanner._15 = 0;
                }
                gSlotTable[task->_14 + 10 + gScreenBanner._15].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 10 + gScreenBanner._15].obj->_5C = 0;
                gSlotTable[task->_14 + 10 + gScreenBanner._15].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            for (i = 0; i < 10; i++) {
                if (gScreenBanner._16[i] != 0xFF) {
                    SpaniObj* obj = gSlotTable[task->_14 + 10 + gScreenBanner._16[i]].obj;
                    if ((obj->_5C >> 16) == 0x500) {
                        obj->_5C = 0;
                        gSlotTable[task->_14 + 10 + gScreenBanner._16[i]].obj->_68 = SPANI_PLAY_MODE_STOP;
                        gSlotTable[task->_14 + 10 + gScreenBanner._16[i]].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    }
                }
            }
        }
    } else if (gScreenBanner._20 != 0) {
        s32 j;

        for (j = 0; j < 10; j++) {
            gSlotTable[task->_14 + 0x16 + j].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 10 + j].obj->_5C = 0;
            gSlotTable[task->_14 + 10 + j].obj->_68 = SPANI_PLAY_MODE_STOP;
        }
        getSpaniObj(task, 9)->_54 &= ~SPANI_FLAG_VISIBLE;
        getSpaniObj(task, 0x15)->_5C = 0;
        getSpaniObj(task, 0x15)->_68 = SPANI_PLAY_MODE_STOP;
        gScreenBanner._20 = 0;
    }
}
