#include "static/order_change_screen.h"
#include "static/team_setup.h"
#include "static/pause_menu.h"
#include "static/menu_screen.h"
#include "static/menu_sprites.h"
#include "static/mission_tables.h"
#include "static/text_state.h"
#include "static/lineup.h"
#include "static/UnknownHomes_Static.h"
#include "static/character.h"
#include "game/UnknownHomes_Game.h"
#include "static/spani_default.h"
#include "static/sound_system.h"
#include "static/game_rules_menu.h"
#include "static/static_80062578.h"
#include "static/mb_subfunc.h"
#include "static/sub.h"
#include "static/text.h"
#include "static/challenge_missions.h"
#include "static/orderchange.h"
#include "static/save_flags.h"
#include "static/spani_work.h"
#include "static/spani_enums.h"
#include "mssbTypes.h"
#include "string.h"

extern SpaniTask* gCurrentTask;
extern u8 gSfxVolumes[16];

static inline BOOL isAnimDone(void* task, s32 id, s32 frame) {
    return SlotObjStopAtFrame(task, id, frame) != 0;
}

static inline BOOL isStarAnimDone(void* task, s32 alt, s32 normal) {
    s32 result = SlotObjStopAtFrame(task, g_d_GameSettings._06 == 2 ? alt : normal, 0);
    return result != 0;
}

static inline BOOL isAnimAt(void* task, s32 id, s32 frame) {
    return SlotObjStopPastFrame(task, id, frame) != 0;
}

static inline BOOL isLockState(s32 lock, s32 state) {
    return lock == state ? TRUE : FALSE;
}

static inline SpaniObj* getSpaniObj(SpaniTask* task, s32 id) {
    return gSlotTable[task->_14 + id].obj;
}

static inline SpaniObj* getTeamObj(SpaniTask* task, s32 offset, s32 id) {
    return gSlotTable[task->_14 + id + offset].obj;
}

static inline SpaniObj* getGridObj(SpaniTask* task, s32 col, s32 row, s32 id) {
    return gSlotTable[task->_14 + id + col + row].obj;
}

static inline void setScreen(s16 id) {
    gScreenBanner._00 = id;
    gScreenBanner._09 = gScreenBanner._08;
    gScreenBanner._08 = gScreenBannerTable[id].frame;
}

// .text:0x8006236C size:0x20C
void SetMenuNumber(void) {
    s32 i;
    u8 found = FALSE;
    s16 id;
    u8 mode;

    if (g_d_GameSettings._06 != 2) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            id = 0x16;
        } else {
            for (i = 0; i < 54; i++) {
                if (lbl_80361B20[i]) {
                    found = TRUE;
                    break;
                }
            }
            if (found) {
                id = 4;
            } else {
                id = 3;
            }
        }
        setScreen(id);
    }
    mode = gPauseMenu.pause.playerMode[gPauseMenu.pause.player];
    if (mode != 2 && mode != 3) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && gPauseMenu.pause._38 != 0 && lbl_80361B20[0xE4] == 0) {
            InsertQueue(ChallengeOrderOverlayInitTask, 0x3000);
        }
        InsertQueue(OrderChangeScreenBuild, 0x3000);
    } else if (mode == 2) {
        InsertQueue(StarMissionPanelBuild, 0x3000);
    } else {
        InsertQueue(starMenu, 0x3000);
    }
}

// Keep the slot in the caller so GC/2.6 can reuse the team register for it.
static inline void initChallengeOrderRows(SpaniTask* task, s32* slot) {
    s32 i;
    u8 flag;

    for (i = 0; i < 9; i++) {
        *slot = lbl_80354720[0][i].position;
        SlotObjSetLayerCell(task, *slot + 0x10A, 1, 0x83, inMemRoster[0][i].stats.CharID);
        getTeamObj(task, i, 0xE6)->_54 &= ~SPANI_FLAG_VISIBLE;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            flag = starMissionCompletionTracker._43D6[inMemRoster[0][i].stats.CharID];
        } else {
            flag = gGameSetup._489B[0][i];
        }
        if (flag != 0) {
            getTeamObj(task, *slot, 0x140)->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, *slot, 0x152)->_54 |= SPANI_FLAG_VISIBLE;
            getTeamObj(task, *slot, 0x152)->_5C = 0;
            getTeamObj(task, *slot, 0x152)->_68 = SPANI_PLAY_MODE_FORWARD;
        } else {
            getTeamObj(task, *slot, 0x152)->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        getTeamObj(task, i, 0x12E)->_54 &= ~SPANI_FLAG_VISIBLE;
        getTeamObj(task, i, 0xF8)->_64 = gGameSetup.ports[0] + 30;
    }
}

// .text:0x80061B9C size:0x7D0
void OrderChangeScreenBuild(void) {
    SpaniTask* task = gCurrentTask;
    s32 slot;
    s8 team;
    s32 i;
    u8 left;
    BOOL cpu;
    s32 port;

    gPauseMenu.pause._0C[1] = 0;
    team = gPauseMenu.pause.player;
    if (g_d_GameSettings._06 != 2) {
        SlotTaskCreate(task, lbl_801000A8);
        port = gGameSetup.ports[0];
        getSpaniObj(task, 0x10)->_5C = port << 16;
        if (g_d_GameSettings._10 == 0) {
            getSpaniObj(task, 0x11)->_5C = ((s8)(gGameSetup.ports[0] == 0) + 4) << 16;
        } else {
            if (g_d_GameSettings._10 == 0) {
                port = 5;
                if (gGameSetup.ports[1] != -1) {
                    port = gGameSetup.ports[1] + 4;
                }
            } else {
                port = gGameSetup.ports[1];
            }
            getSpaniObj(task, 0x11)->_5C = port << 16;
        }
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            for (i = 0; i < 9; i++) {
                gSlotTable[task->_14 + 0x164 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            }
            getSpaniObj(task, 0x1D2)->_54 &= ~SPANI_FLAG_VISIBLE;
            OrderChangeInitLineupRows(task);
            OrderChangeInitFieldIcons(task);
        } else {
            getSpaniObj(task, 0x1D2)->_54 &= ~SPANI_FLAG_VISIBLE;
            OrderChangeInitChallengeRows(task);
            initChallengeOrderRows(task, &slot);
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            getSpaniObj(task, 0x17)->_54 &= ~SPANI_FLAG_VISIBLE;
        }
    } else {
        SlotTaskCreate(task, lbl_801041C8);
        if (g_d_GameSettings.home_AwaySetting) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && (s32)starMissionCompletionTracker.opponentCaptain == CHAR_ID_BOWSERJR) {
                if (team != 0) {
                    left = TRUE;
                } else {
                    left = FALSE;
                }
            } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && (s32)starMissionCompletionTracker.opponentCaptain == CHAR_ID_BOWSERJR) {
                if (team != 0) {
                    left = TRUE;
                } else {
                    left = TRUE;
                }
            } else if (team == 0) {
                left = TRUE;
            } else {
                left = FALSE;
            }
        } else if (team != 0) {
            left = TRUE;
        } else {
            left = FALSE;
        }
        if (left) {
            getSpaniObj(task, 6)->_54 &= ~SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 9)->_54 &= ~SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 7)->_5C = (gGameSetup.logos[team] % 4) << 16;
            getSpaniObj(task, 10)->_5C = (gGameSetup.logos[team] % 4) << 16;
        } else {
            getSpaniObj(task, 7)->_54 &= ~SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 10)->_54 &= ~SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 6)->_5C = (gGameSetup.logos[team] % 4) << 16;
            getSpaniObj(task, 9)->_5C = (gGameSetup.logos[team] % 4) << 16;
        }
        cpu = FALSE;
        if (g_d_GameSettings._10 == 0 && team != 0) {
            cpu = TRUE;
        }
        if (cpu) {
            if (gGameSetup.ports[team] == -1) {
                port = (team != 0) + 4;
            } else {
                port = gGameSetup.ports[team] + 4;
            }
        } else {
            port = gGameSetup.ports[team];
        }
        getSpaniObj(task, 12)->_5C = port << 16;
        getSpaniObj(task, 2)->_5C = 20 << 16;
        getSpaniObj(task, 2)->_68 = SPANI_PLAY_MODE_STOP;
        getSpaniObj(task, 4)->_5C = 20 << 16;
        getSpaniObj(task, 5)->_5C = 24 << 16;
        getSpaniObj(task, 4)->_68 = SPANI_PLAY_MODE_STOP;
        getSpaniObj(task, 5)->_68 = SPANI_PLAY_MODE_STOP;
        getSpaniObj(task, 8)->_5C = 10 << 16;
        getSpaniObj(task, 8)->_68 = SPANI_PLAY_MODE_STOP;
        if (gPauseMenu.pause.playerMode[team] == 1) {
            getSpaniObj(task, 0x50)->_64 = 40;
            getSpaniObj(task, 1)->_64 = 71;
            getSpaniObj(task, 1)->_5C = 20 << 16;
            getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_STOP;
        }
        PauseOrderInitLineupRows(task);
        PauseOrderInitFieldIcons(task);
    }
    gCurrentTask->fn = OrderChangeScreenTask;
}

static inline s32 countAnimDone(void* task, s32 id, s32 frame, s32* count) {
    (*count)++;
    return SlotObjStopAtFrame(task, id, frame) != 0;
}

static inline void startOrderStep38(SpaniTask* task, s32 port) {
    if (isLockState(gPadStep.rows[9].port[port], 0)) {
        getSpaniObj(task, 0)->_5C = 0;
        getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_FORWARD;
        if (gPauseMenu.pause.playerMode[port] != 1) {
            getSpaniObj(task, 1)->_5C = 0;
            getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_FORWARD;
        }
        getSpaniObj(task, 3)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSpaniObj(task, 0xE)->_5C = 0;
        getSpaniObj(task, 0xE)->_68 = SPANI_PLAY_MODE_FORWARD;
        PadAddLock(port);
        gPadStep.rows[9].port[port] = 1;
    }
}

static inline void checkOrderStep38(SpaniTask* task, s32 port) {
    s32 done;
    s32 count;

    if (gPadStep.rows[9].port[port] == 1) {
        done = 0;
        count = 0;
        done += countAnimDone(task, 0, 20, &count);
        if (gPauseMenu.pause.playerMode[port] != 1) {
            done += countAnimDone(task, 1, 20, &count);
        }
        if (done == count) {
            PadUnlock(port);
            gPadStep.rows[9].port[port] = 2;
        }
    }
}

static inline void orderStep3A(SpaniTask* task, s32 port) {
    s32 done;
    s32 count;

    if (isLockState(gPadStep.rows[9].port[port], 0)) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            if (g_d_GameSettings._10 == 0 && port != 0) {
                getSpaniObj(task, port)->_5C = 30 << 16;
                getSpaniObj(task, port)->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                getSpaniObj(task, port)->_5C = 20 << 16;
                getSpaniObj(task, port)->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        } else {
            getSpaniObj(task, port)->_5C = 20 << 16;
            getSpaniObj(task, port)->_68 = SPANI_PLAY_MODE_REVERSE;
        }
        PadAddLock(port);
        gPadStep.rows[9].port[port] = 1;
    }
    if (gPadStep.rows[9].port[port] == 1) {
        done = 0;
        count = 0;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            if (g_d_GameSettings._10 == 0 && port != 0) {
                done += countAnimDone(task, port, 50, &count);
            } else {
                done += countAnimDone(task, port, 0, &count);
            }
        } else {
            done += countAnimDone(task, port, 0, &count);
        }
        if (done == count) {
            PadUnlock(port);
            gPadStep.rows[9].port[port] = 2;
        }
    }
}

static inline void orderStep3C(SpaniTask* task, s32 port) {
    s32 done;
    s32 count;

    if (g_d_GameSettings._06 != 2) {
        OrderChangeStartViewSwitch(task, port);
        if (isLockState(gPadStep.rows[9].port[port], 1)) {
            done = 0;
            count = 0;
            switch (gPauseMenu.pause._1A[port]) {
            case 0:
                if (gPauseMenu.pause._1C[port] == 1) {
                    done += countAnimDone(task, port + 0x14, 10, &count);
                }
                break;
            case 1:
                if (gPauseMenu.pause._1C[port] != 1) {
                    done += countAnimDone(task, port + 0x14, 20, &count);
                }
                break;
            }
            if (done == count) {
                PadUnlock(port);
                gPadStep.rows[9].port[port] = 2;
            }
        }
    }
}

static inline void orderStep3D(SpaniTask* task, s32 port) {
    if (g_d_GameSettings._06 != 2) {
        OrderChangeStartCursorFromConfirm(task, port);
        if (isLockState(gPadStep.rows[9].port[port], 1)) {
            PadUnlock(port);
            gPadStep.rows[9].port[port] = 2;
        }
    } else {
        PauseOrderStartCursorFromConfirm(task, port);
        if (isLockState(gPadStep.rows[9].port[port], 1)) {
            PadUnlock(port);
            gPadStep.rows[9].port[port] = 2;
        }
    }
}

static inline void orderStep3B(SpaniTask* task, s32 port) {
    OrderChangeUpdateSelection(task, port);
}

static inline void orderStep3F(SpaniTask* task, s32 port) {
    s32 done;

    if (g_d_GameSettings._06 != 2) {
        if (isLockState(gPadStep.rows[9].port[port], 0)) {
            getSpaniObj(task, 0)->_5C = 20 << 16;
            getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 1)->_5C = 30 << 16;
            getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_REVERSE;
            getSpaniObj(task, 0x18)->_5C = 10 << 16;
            getSpaniObj(task, 0x18)->_68 = SPANI_PLAY_MODE_REVERSE;
            getSpaniObj(task, 0x19)->_5C = 0;
            getSpaniObj(task, 0x19)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 0x12)->_5C = 10 << 16;
            getSpaniObj(task, 0x12)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 0x13)->_5C = 20 << 16;
            getSpaniObj(task, 0x13)->_68 = SPANI_PLAY_MODE_REVERSE;
            PadAddLock(port);
            gPadStep.rows[9].port[port] = 1;
        }
        if (gPadStep.rows[9].port[port] == 1) {
            done = isAnimDone(task, 0, 30);
            done += isAnimDone(task, 1, 20);
            done += isAnimDone(task, 0x12, 20);
            done += isAnimDone(task, 0x13, 10);
            if (done == 4) {
                PadUnlock(port);
                gPadStep.rows[9].port[port] = 2;
            }
        }
    }
}

static inline void orderStep40(SpaniTask* task, s32 port) {
    s32 done;

    if (g_d_GameSettings._06 != 2) {
        if (isLockState(gPadStep.rows[9].port[port], 0)) {
            getSpaniObj(task, 0)->_5C = 30 << 16;
            getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_REVERSE;
            getSpaniObj(task, 1)->_5C = 20 << 16;
            getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 0x18)->_5C = 0;
            getSpaniObj(task, 0x18)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 0x19)->_5C = 10 << 16;
            getSpaniObj(task, 0x19)->_68 = SPANI_PLAY_MODE_REVERSE;
            getSpaniObj(task, 0x12)->_5C = 20 << 16;
            getSpaniObj(task, 0x12)->_68 = SPANI_PLAY_MODE_REVERSE;
            getSpaniObj(task, 0x13)->_5C = 10 << 16;
            getSpaniObj(task, 0x13)->_68 = SPANI_PLAY_MODE_FORWARD;
            PadAddLock(port);
            gPadStep.rows[9].port[port] = 1;
        }
        if (gPadStep.rows[9].port[port] == 1) {
            done = isAnimDone(task, 0, 20);
            done += isAnimDone(task, 1, 30);
            done += isAnimDone(task, 0x12, 10);
            done += isAnimDone(task, 0x13, 20);
            if (done == 4) {
                PadUnlock(port);
                gPadStep.rows[9].port[port] = 2;
            }
        }
    }
}

static inline void orderStep41(SpaniTask* task, s32 port) {
    s32 done;

    if (isLockState(gPadStep.rows[9].port[port], 0)) {
        getSpaniObj(task, port)->_5C = 20 << 16;
        getSpaniObj(task, port)->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x18 + port].obj->_5C = 10 << 16;
        gSlotTable[task->_14 + 0x18 + port].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        gSlotTable[task->_14 + 0x12 + port].obj->_5C = 10 << 16;
        gSlotTable[task->_14 + 0x12 + port].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        PadAddLock(port);
        gPadStep.rows[9].port[port] = 1;
    }
    if (gPadStep.rows[9].port[port] == 1) {
        done = isAnimAt(task, port, 30);
        done += isAnimAt(task, port + 0x12, 20);
        if (done == 2) {
            gPauseMenu.pause._18[port] = 0;
            PadUnlock(port);
            gPadStep.rows[9].port[port] = 2;
        }
    }
}

static inline void orderStep42(SpaniTask* task, s32 port) {
    s32 done;

    if (isLockState(gPadStep.rows[9].port[port], 0)) {
        getSpaniObj(task, port)->_5C = 30 << 16;
        getSpaniObj(task, port)->_68 = SPANI_PLAY_MODE_REVERSE;
        gSlotTable[task->_14 + 0x18 + port].obj->_5C = 0;
        gSlotTable[task->_14 + 0x18 + port].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x12 + port].obj->_5C = 20 << 16;
        gSlotTable[task->_14 + 0x12 + port].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        PadAddLock(port);
        gPadStep.rows[9].port[port] = 1;
    }
    if (gPadStep.rows[9].port[port] == 1) {
        done = isAnimDone(task, port, 20);
        done += isAnimDone(task, port + 0x12, 10);
        if (done == 2) {
            PadUnlock(port);
            gPadStep.rows[9].port[port] = 2;
        }
    }
}

static inline void orderStep43(SpaniTask* task, s32 port) {
    s32 done;
    s32 count;

    OrderChangeStartTeamOutro(task, port);
    if (isLockState(gPadStep.rows[9].port[port], 1)) {
        done = 0;
        count = 0;
        if (g_d_GameSettings._06 != 2) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                done += countAnimDone(task, 0, 0, &count);
                done += countAnimDone(task, 1, 0, &count);
            } else if (g_d_GameSettings._10 == 0) {
                if (port != 0) {
                    done += countAnimDone(task, port, 0, &count);
                } else {
                    done += countAnimDone(task, port, 50, &count);
                }
            } else if ((getSpaniObj(task, port)->_5C >> 16) >= 30) {
                done += countAnimDone(task, port, 50, &count);
            } else {
                done += countAnimDone(task, port, 0, &count);
            }
        }
        if (done == count) {
            PadUnlock(port);
            gPadStep.rows[9].port[port] = 2;
        }
    }
}

static inline void orderStep44(SpaniTask* task, s32 port) {
    s8 cur;
    s8 last;
    s8 curSlot;
    s8 lastSlot;

    if (isLockState(gPadStep.rows[9].port[port], 0)) {
        cur = gPauseMenu.pause.slot[port] - 1;
        last = gPauseMenu.pause._06[port];
        if (gPauseMenu.pause._1A[port] == 0) {
            if (last != -1 && last != cur) {
                gSlotTable[task->_14 + 0x1C + last + port * 9].obj->_5C = 10 << 16;
                gSlotTable[task->_14 + 0x1C + last + port * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0x40 + last + port * 9].obj->_5C = 10 << 16;
                gSlotTable[task->_14 + 0x40 + last + port * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        } else {
            curSlot = lbl_80354720[port][cur].position;
            lastSlot = lbl_80354720[port][last].position;
            if (g_d_GameSettings._06 != 2) {
                if (last != -1 && lastSlot != curSlot) {
                    gSlotTable[task->_14 + 0x10A + lastSlot + port * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                    gSlotTable[task->_14 + 0xF8 + lastSlot + port * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                }
            } else if (last != -1 && lastSlot != curSlot) {
                gSlotTable[task->_14 + 0x23 + lastSlot].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0x1A + lastSlot].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        }
        gPauseMenu.pause._06[port] = -1;
        PadAddLock(port);
        gPadStep.rows[9].port[port] = 1;
    }
    if (gPadStep.rows[9].port[port] == 1) {
        PadUnlock(port);
        gPadStep.rows[9].port[port] = 2;
    }
}

static inline void orderStep45(SpaniTask* task, s32 port) {
    s32 k;
    s32 j;
    s8 flags;
    u8 played;

    played = FALSE;
    if (gPadStep.rows[9].port[0] == 0) {
        for (j = 0; j < 9; j++) {
            flags = starMissionCompletionTracker.characters[inMemRoster[1][j].stats.CharID].scoutFlagsAchieved;
            for (k = 0; k < flags; k++) {
                played = TRUE;
                gSlotTable[task->_14 + 0x16D + k + j * 5].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        }
        if (played) {
            if (g_d_GameSettings._06 == 2) {
                sndFXStartEx(0x1B1, 0x7F, 0x3F, 0);
            } else {
                sndFXStartEx(0x1E6, 0x7F, 0x3F, 0);
            }
        }
        PadAddLock(0);
        gPadStep.rows[9].port[0] = 1;
    }
    if (gPadStep.rows[9].port[0] == 1) {
        PadUnlock(0);
        gPadStep.rows[9].port[0] = 2;
    }
}

static inline void orderStep46(SpaniTask* task, s32 port) {
    getSpaniObj(task, 0x1D2)->_54 |= SPANI_FLAG_VISIBLE;
    getSpaniObj(task, 0x1D2)->_68 = SPANI_PLAY_MODE_FORWARD;
    gPadStep.step[0] = 0;
}

static inline void orderStep3E_0(SpaniTask* task, s32 port) {
    s8 prev;
    s8 slot;
    s32 j;

    if (isLockState(gPadStep.rows[9].port[port], 0)) {
        if (gPauseMenu.pause.slot[port] == 0) {
            prev = gPauseMenu.pause.prevSlot[port] - 1;
            slot = lbl_80354720[port][prev].position;
            switch (gPauseMenu.pause._1A[port]) {
            case 0:
                gSlotTable[task->_14 + 0x40 + prev + port * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0x1C + prev + port * 9].obj->_5C = 10 << 16;
                gSlotTable[task->_14 + 0x1C + prev + port * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                for (j = 0; j < 9; j++) {
                    gSlotTable[task->_14 + 0x64 + j + port * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                break;
            case 1:
                gSlotTable[task->_14 + 0x10A + slot + port * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0xF8 + slot + port * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0xE6 + slot + port * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                for (j = 0; j < 9; j++) {
                    gSlotTable[task->_14 + 0x12E + j + port * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                break;
            }
        }
        gSlotTable[task->_14 + 0x18 + port].obj->_5C = 0;
        gSlotTable[task->_14 + 0x18 + port].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        PadAddLock(port);
        gPadStep.rows[9].port[port] = 1;
    }
    if (gPadStep.rows[9].port[port] == 1) {
        PadUnlock(port);
        gPadStep.rows[9].port[port] = 2;
    }
}

static inline void orderStep3E_1(SpaniTask* task, s32 port) {
    s8 prev;
    s8 slot;
    s32 j;

    if (isLockState(gPadStep.rows[9].port[port], 0)) {
        switch (gPauseMenu.pause._1A[port]) {
        case 0:
            prev = gPauseMenu.pause.prevSlot[port] - 1;
            gSlotTable[task->_14 + 0x63 + prev].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 0x51 + prev].obj->_5C = 10 << 16;
            gSlotTable[task->_14 + 0x51 + prev].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            for (j = 0; j < 9; j++) {
                gSlotTable[task->_14 + 0x75 + j].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x35 + j].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            }
            break;
        case 1:
            slot = lbl_80354720[port][gPauseMenu.pause.prevSlot[port] - 1].position;
            gSlotTable[task->_14 + 0x23 + slot].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 0x1A + slot].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 0x11 + slot].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            for (j = 0; j < 9; j++) {
                gSlotTable[task->_14 + 0x35 + j].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x75 + j].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            }
            break;
        }
        getSpaniObj(task, 0xE)->_5C = 0;
        getSpaniObj(task, 0xE)->_68 = SPANI_PLAY_MODE_FORWARD;
        PadAddLock(port);
        gPadStep.rows[9].port[port] = 1;
    }
    if (gPadStep.rows[9].port[port] == 1) {
        PadUnlock(port);
        gPadStep.rows[9].port[port] = 2;
    }
}

static inline void helperW(SpaniTask* task, s32 team) {
    s32 done;

    if (gPauseMenu.pause._29[gPauseMenu.pause.player] != 0) {
        switch (gPauseMenu.pause._2F[team]) {
        case 0:
            PauseOrderShowPlayerStats(task);
            break;
        case 1:
            PauseOrderShowStarSkills(task);
            break;
        }
    } else {
        if (gPauseMenu.pause._2F[team] == 0) {
            if ((getSpaniObj(task, 0x118)->_5C >> 16) > 5) {
                getSpaniObj(task, 0x118)->_5C = 5 << 16;
            }
            getSpaniObj(task, 0x118)->_68 = SPANI_PLAY_MODE_REVERSE;
            getSpaniObj(task, 0x119)->_68 = SPANI_PLAY_MODE_REVERSE;
            getSpaniObj(task, 0x121)->_68 = SPANI_PLAY_MODE_REVERSE;
            done = isAnimDone(task, 0x118, 0);
            done += isAnimDone(task, 0x119, 0);
            done += isAnimDone(task, 0x121, 0);
            if (done == 3) {
                gPauseMenu.pause._2D[team] = 0;
            }
        } else {
            if ((getSpaniObj(task, 0x118)->_5C >> 16) > 5) {
                getSpaniObj(task, 0x118)->_5C = 5 << 16;
            }
            getSpaniObj(task, 0x118)->_68 = SPANI_PLAY_MODE_REVERSE;
            getSpaniObj(task, 0x12F)->_68 = SPANI_PLAY_MODE_REVERSE;
            if (isAnimDone(task, 0x12F, 0) == 1) {
                gPauseMenu.pause._2D[gPauseMenu.pause.player] = 0;
            }
        }
        gPauseMenu.pause._2B[gPauseMenu.pause.player] = 0;
    }
}

static inline void removeStarMenuTexts(SpaniTask* task) {
    s32 i;

    for (i = 0; i < 3; i++) {
        TextClearSlot(gPauseMenu.pause.texts[i]);
    }
    TextReleaseTaskRefs((struct TextModelSet*)task);
}

static inline void finishStarMenuAnimations(SpaniTask* task) {
    s32 done;

    if (gPauseMenu.pause._3B != 0) {
        done = 0;
        done += isStarAnimDone(task, 0x16E, 0x1D7);
        done += isStarAnimDone(task, 0x16A, 0x1D3);
        done += isStarAnimDone(task, 0x16C, 0x1D5);
        if (done == 3) {
            getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16A : 0x1D3)->_54 &= ~SPANI_FLAG_VISIBLE;
            getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16B : 0x1D4)->_54 &= ~SPANI_FLAG_VISIBLE;
            getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16C : 0x1D5)->_54 &= ~SPANI_FLAG_VISIBLE;
            getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16E : 0x1D7)->_54 &= ~SPANI_FLAG_VISIBLE;
            removeStarMenuTexts(task);
            gPauseMenu.pause._39[1] = 0;
            gPauseMenu.pause._3C = 0;
            gPauseMenu.pause._3B = 0;
        }
    }
}

static inline void orderStep39(void* task, s32 port) {
    s32 done;
    s32 count;

    if (isLockState(gPadStep.rows[9].port[port], 1)) {
        count = 1;
        done = (SlotObjStopAtFrame(task, port + 0x14, 10) != 0);
        if (g_d_GameSettings._10 == 0 && port == 0) {
            count++;
            done += (SlotObjStopAtFrame(task, port, 30) != 0);
            count++;
            done += (SlotObjStopAtFrame(task, port + 0x12, 20) != 0);
        } else {
            count++;
            done += (SlotObjStopAtFrame(task, port, 20) != 0);
            count++;
            done += (SlotObjStopAtFrame(task, port + 0x12, 10) != 0);
        }
        count++;
        done += (SlotObjStopAtFrame(task, port + 4, 20) != 0);
        count++;
        done += (SlotObjStopAtFrame(task, port + 10, 10) != 0);
        if (done == count) {
            if (g_d_GameSettings._10 == 0) {
                gPauseMenu.pause._23[port] = 1;
                if (gPauseMenu.pause._23[0] != 0 && gPauseMenu.pause._23[1] != 0) {
                    gPauseMenu.pause._23[1] = 0;
                    gPauseMenu.pause._23[0] = 0;
                    PadUnlock(0);
                    PadUnlock(1);
                    gPadStep.rows[9].port[0] = 2;
                    gPadStep.rows[9].port[1] = 2;
                }
            } else {
                PadUnlock(port);
                gPadStep.rows[9].port[port] = 2;
            }
        }
    }
}

// .text:0x80060184 size:0x1A18
void OrderChangeScreenTask(void) {
    SpaniTask* task = gCurrentTask;
    s32 i;
    u8 port;

    for (i = 0; i < 2; i++) {
        port = gPadStep.teamForPort[i];
        switch (gPadStep.step[i]) {
        case 0x38:
            if (g_d_GameSettings._06 != 2) {
                OrderChangeStartTeamIntro(task, port);
                OrderChangeWaitTeamIntro(task, port);
            } else {
                startOrderStep38(task, port);
                checkOrderStep38(task, port);
            }
            break;
        case 0x39:
            if (g_d_GameSettings._06 != 2) {
                OrderChangeStartSecondTurnIntro(task, port);
                orderStep39(task, port);
            }
            break;
        case 0x3A:
            orderStep3A(task, port);
            break;
        case 0x3C:
            orderStep3C(task, port);
            break;
        case 0x3D:
            orderStep3D(task, port);
            break;
        case 0x3E:
            if (g_d_GameSettings._06 != 2) {
                orderStep3E_0(task, port);
            } else {
                orderStep3E_1(task, port);
            }
            break;
        case 0x3B:
            orderStep3B(task, port);
            break;
        case 0x3F:
            orderStep3F(task, port);
            break;
        case 0x40:
            orderStep40(task, port);
            break;
        case 0x41:
            orderStep41(task, port);
            break;
        case 0x42:
            orderStep42(task, port);
            break;
        case 0x43:
            orderStep43(task, port);
            break;
        case 0x44:
            orderStep44(task, port);
            break;
        case 0x45:
            orderStep45(task, port);
            break;
        case 0x46:
            orderStep46(task, port);
            break;
        }
        OrderChangeUpdateTogglesAndPanels(task, port);
    }
    if (gPauseMenu.pause._0C[1] != 0) {
        gPauseMenu.pause._0C[1] = 0;
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x8005FCA0 size:0x4E4
void OrderChangeStartTeamIntro(SpaniTask* task, s32 team) {
    if (isLockState(gPadStep.rows[9].port[team], 0)) {
        getTeamObj(task, team, 4)->_5C = 0;
        getTeamObj(task, team, 4)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 6)->_5C = 14 << 16;
        getTeamObj(task, team, 6)->_68 = SPANI_PLAY_MODE_FORWARD;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            if (g_d_GameSettings._10 == 0 && team != 0) {
                getSpaniObj(task, team)->_5C = 0;
                getSpaniObj(task, team)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 2)->_5C = 0;
                getTeamObj(task, team, 2)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0x12)->_5C = 30 << 16;
                getTeamObj(task, team, 0x12)->_68 = SPANI_PLAY_MODE_REVERSE;
                getTeamObj(task, team, 0x14)->_5C = 0;
                getTeamObj(task, team, 0x14)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0x18)->_5C = 0;
                getTeamObj(task, team, 0x18)->_68 = SPANI_PLAY_MODE_STOP;
                getTeamObj(task, team, 0xA)->_54 |= SPANI_FLAG_VISIBLE;
                getTeamObj(task, team, 0xA)->_5C = 0;
                getTeamObj(task, team, 0xA)->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                getSpaniObj(task, team)->_5C = 0;
                getSpaniObj(task, team)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 2)->_5C = 0;
                getTeamObj(task, team, 2)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0xA)->_54 |= SPANI_FLAG_VISIBLE;
                getTeamObj(task, team, 0xA)->_5C = 0;
                getTeamObj(task, team, 0xA)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 2)->_5C = 0;
                getTeamObj(task, team, 2)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0x12)->_5C = 0;
                getTeamObj(task, team, 0x12)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0x14)->_5C = 0;
                getTeamObj(task, team, 0x14)->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        } else {
            getSpaniObj(task, team)->_5C = 0;
            getSpaniObj(task, team)->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, team, 0xA)->_54 |= SPANI_FLAG_VISIBLE;
            getTeamObj(task, team, 0xA)->_5C = 0;
            getTeamObj(task, team, 0xA)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 0x12)->_5C = 0;
            getSpaniObj(task, 0x12)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 0x14)->_5C = 0;
            getSpaniObj(task, 0x14)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 2)->_5C = 0;
            getSpaniObj(task, 2)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 3)->_5C = 0;
            getSpaniObj(task, 3)->_68 = SPANI_PLAY_MODE_FORWARD;
            if (gPauseMenu.pause._38 == 0) {
                getSpaniObj(task, 0x1D2)->_54 |= SPANI_FLAG_VISIBLE;
                getSpaniObj(task, 0x1D2)->_5C = 10 << 16;
                getSpaniObj(task, 0x1D2)->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        }
        PadAddLock(team);
        gPadStep.rows[9].port[team] = 1;
    }
}

// .text:0x8005F9D0 size:0x2D0
void OrderChangeWaitTeamIntro(SpaniTask* task, s32 team) {
    s32 done;
    s32 count;

    if (isLockState(gPadStep.rows[9].port[team], 1)) {
        count = 1;
        done = isAnimDone(task, team + 4, 20);
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            if (g_d_GameSettings._10 == 0 && team != 0) {
                count++;
                done += isAnimDone(task, team, 30);
                count++;
                done += isAnimDone(task, team + 10, 10);
                count++;
                done += isAnimDone(task, team + 0x12, 20);
                count++;
                done += isAnimDone(task, team + 0x14, 10);
            } else {
                count++;
                done += isAnimDone(task, team, 20);
                count++;
                done += isAnimDone(task, team + 10, 10);
                count++;
                done += isAnimDone(task, team + 0x12, 10);
                count++;
                done += isAnimDone(task, team + 0x14, 10);
            }
        } else {
            count++;
            done += isAnimDone(task, team, 20);
            count++;
            done += isAnimDone(task, team + 10, 10);
            count++;
            done += isAnimDone(task, 0x12, 10);
            count++;
            done += isAnimDone(task, 0x14, 10);
        }
        if (done == count) {
            if (g_d_GameSettings._10 == 0) {
                gPauseMenu.pause._23[team] = 1;
                if (gPauseMenu.pause._23[0] == 0 || gPauseMenu.pause._23[1] == 0) {
                    return;
                }
                gPauseMenu.pause._23[1] = 0;
                gPauseMenu.pause._23[0] = 0;
                PadUnlock(0);
                PadUnlock(1);
                gPadStep.rows[9].port[0] = 2;
                gPadStep.rows[9].port[1] = 2;
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                    RequestMovie(0, 0x45);
                }
            } else {
                PadUnlock(team);
                gPadStep.rows[9].port[team] = 2;
            }
        }
    }
}

// .text:0x8005F734 size:0x29C
void OrderChangeStartSecondTurnIntro(SpaniTask* task, s32 team) {
    if (isLockState(gPadStep.rows[9].port[team], 0)) {
        getSpaniObj(task, team)->_64 = 0x49;
        getSpaniObj(task, team)->_5C = 50 << 16;
        getSpaniObj(task, team)->_68 = SPANI_PLAY_MODE_REVERSE;
        getTeamObj(task, team, 2)->_64 = 0x52;
        getTeamObj(task, team, 2)->_5C = 0;
        getTeamObj(task, team, 2)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 4)->_5C = 0;
        getTeamObj(task, team, 4)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 6)->_5C = 14 << 16;
        getTeamObj(task, team, 6)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 0xA)->_54 |= SPANI_FLAG_VISIBLE;
        getTeamObj(task, team, 0xA)->_5C = 0;
        getTeamObj(task, team, 0xA)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 0x14)->_5C = 0;
        getTeamObj(task, team, 0x14)->_68 = SPANI_PLAY_MODE_FORWARD;
        if (g_d_GameSettings._10 == 0 && team == 0) {
            getTeamObj(task, team, 0x12)->_5C = 30 << 16;
            getTeamObj(task, team, 0x12)->_68 = SPANI_PLAY_MODE_REVERSE;
            getTeamObj(task, team, 0x18)->_5C = 0;
            getTeamObj(task, team, 0x18)->_68 = SPANI_PLAY_MODE_STOP;
        } else {
            getTeamObj(task, team, 0x12)->_5C = 0;
            getTeamObj(task, team, 0x12)->_68 = SPANI_PLAY_MODE_FORWARD;
        }
        PadAddLock(team);
        gPadStep.rows[9].port[team] = 1;
    }
}

// .text:0x8005F068 size:0x6CC
void OrderChangeStartViewSwitch(SpaniTask* task, s32 team) {
    s32 i;
    s8 cur;
    s8 slot;
    s8 prev;
    s8 prevSlot;

    if (isLockState(gPadStep.rows[9].port[team], 0)) {
        cur = gPauseMenu.pause.slot[team] - 1;
        slot = lbl_80354720[team][cur].position;
        if (gPauseMenu.pause._06[team] != 0xFF) {
            prev = gPauseMenu.pause._06[team];
            prevSlot = lbl_80354720[team][prev].position;
        }
        switch (gPauseMenu.pause._1A[team]) {
        case 0:
            if (gPauseMenu.pause._1C[team] == 1) {
                getTeamObj(task, team, 0x14)->_5C = 20 << 16;
                getTeamObj(task, team, 0x14)->_68 = SPANI_PLAY_MODE_REVERSE;
                getTeamObj(task, team, 0x1A)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0xE2)->_68 = SPANI_PLAY_MODE_REVERSE;
                getTeamObj(task, team, 0xE4)->_68 = SPANI_PLAY_MODE_REVERSE;
                for (i = 0; i < 9; i++) {
                    gSlotTable[task->_14 + 0x64 + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x1C + i + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x1C + i + team * 9].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 0x40 + i + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x40 + i + team * 9].obj->_68 = SPANI_PLAY_MODE_STOP;
                }
                if (cur >= 0 && cur < 9) {
                    gSlotTable[task->_14 + 0x1C + cur + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x1C + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x52 + cur + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x52 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x64 + cur + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x64 + cur + team * 9].obj->_64 = 0x2A;
                    gSlotTable[task->_14 + 0x64 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    OrderChangeHighlightChemistry(task, team, cur);
                    gSlotTable[task->_14 + 0x40 + cur + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x40 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    if (gPauseMenu.pause._06[team] != 0xFF) {
                        gSlotTable[task->_14 + 0x1C + prev + team * 9].obj->_5C = 10 << 16;
                        gSlotTable[task->_14 + 0x1C + prev + team * 9].obj->_68 = SPANI_PLAY_MODE_STOP;
                        gSlotTable[task->_14 + 0x40 + prev + team * 9].obj->_5C = 0;
                        gSlotTable[task->_14 + 0x40 + prev + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    }
                }
            }
            break;
        case 1:
            if (gPauseMenu.pause._1C[team] != 1) {
                for (i = 0; i < 9; i++) {
                    gSlotTable[task->_14 + 0x10A + i + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x10A + i + team * 9].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 0xF8 + i + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0xF8 + i + team * 9].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 0xE6 + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x12E + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                getTeamObj(task, team, 0x14)->_5C = 10 << 16;
                getTeamObj(task, team, 0x14)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0x1A)->_68 = SPANI_PLAY_MODE_REVERSE;
                getTeamObj(task, team, 0xE2)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0xE4)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0xE2)->_54 |= SPANI_FLAG_VISIBLE;
                getTeamObj(task, team, 0xE4)->_54 |= SPANI_FLAG_VISIBLE;
                if (cur >= 0 && cur < 9) {
                    gSlotTable[task->_14 + 0x10A + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0xF8 + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0xE6 + slot + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x12E + slot + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x12E + slot + team * 9].obj->_64 = 0x2A;
                    gSlotTable[task->_14 + 0x12E + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    OrderChangeHighlightChemistry(task, team, cur);
                    if (gPauseMenu.pause._06[team] != 0xFF) {
                        gSlotTable[task->_14 + 0x10A + prevSlot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 0xF8 + prevSlot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    }
                }
            }
            break;
        }
        PadAddLock(team);
        gPadStep.rows[9].port[team] = 1;
    }
}

// .text:0x8005EC88 size:0x3E0
void OrderChangeStartCursorFromConfirm(SpaniTask* task, s32 team) {
    s32 i;
    s32 cur;
    s8 slot;

    if (isLockState(gPadStep.rows[9].port[team], 0)) {
        if (gPauseMenu.pause.slot[team] != 0) {
            cur = gPauseMenu.pause.slot[team] - 1;
            slot = lbl_80354720[team][cur].position;
            for (i = 0; i < 9; i++) {
                gSlotTable[task->_14 + 0x64 + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x12E + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            }
            switch (gPauseMenu.pause._1A[team]) {
            case 0:
                gSlotTable[task->_14 + 0x40 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x1C + cur + team * 9].obj->_5C = 0;
                gSlotTable[task->_14 + 0x1C + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x52 + cur + team * 9].obj->_5C = 0;
                gSlotTable[task->_14 + 0x52 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x64 + cur + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x64 + cur + team * 9].obj->_64 = 0x2A;
                gSlotTable[task->_14 + 0x64 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                OrderChangeHighlightChemistry(task, team, cur);
                break;
            case 1:
                gSlotTable[task->_14 + 0x10A + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0xF8 + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x12E + slot + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x12E + slot + team * 9].obj->_64 = 0x2A;
                gSlotTable[task->_14 + 0x12E + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                OrderChangeHighlightChemistry(task, team, cur);
                break;
            }
        }
        getTeamObj(task, team, 0x18)->_5C = 10 << 16;
        getTeamObj(task, team, 0x18)->_68 = SPANI_PLAY_MODE_REVERSE;
        PadAddLock(team);
        gPadStep.rows[9].port[team] = 1;
    }
}

// .text:0x8005E9D8 size:0x2B0
void OrderChangeUpdateSelection(SpaniTask* task, s32 team) {
    u8 cur;
    s8 slot;

    if (gPauseMenu.pause.slot[team] != gPauseMenu.pause.prevSlot[team]) {
        OrderChangeMoveCursor(task, team);
        if (isLockState(gPadStep.rows[9].port[team], 1)) {
            PadUnlock(team);
            gPadStep.rows[9].port[team] = 2;
        }
    } else if (gPauseMenu.pause._04[team] != 0) {
        if (isLockState(gPadStep.rows[9].port[team], 0)) {
            cur = gPauseMenu.pause._06[team];
            slot = lbl_80354720[team][gPauseMenu.pause._06[team]].position;
            if (gPauseMenu.pause._1A[team] == 0) {
                gSlotTable[task->_14 + 0x1C + cur + team * 9].obj->_5C = 0xA0000;
                gSlotTable[task->_14 + 0x1C + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 0x40 + cur + team * 9].obj->_5C = 0;
                gSlotTable[task->_14 + 0x40 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (g_d_GameSettings._06 != 2) {
                gSlotTable[task->_14 + 0x10A + slot + team * 9].obj->_5C = 0;
                gSlotTable[task->_14 + 0x10A + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0xF8 + slot + team * 9].obj->_5C = 0;
                gSlotTable[task->_14 + 0xF8 + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                getTeamObj(task, slot, 0x23)->_5C = 0;
                getTeamObj(task, slot, 0x23)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, slot, 0x1A)->_5C = 0;
                getTeamObj(task, slot, 0x1A)->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            gPadStep.step[team] = 0;
            gPadStep.rows[9].port[team] = 2;
        }
    } else if (gPauseMenu.pause._04[team] == 0) {
        OrderChangeShowSwappedPlayers(task, team);
    }
}

// .text:0x8005DE14 size:0xBC4
void OrderChangeMoveCursor(SpaniTask* task, s32 team) {
    s32 i;
    s8 prev;
    s8 cur;
    s8 last;
    s8 slot;
    s8 prevSlot;
    s8 lastSlot;

    if (isLockState(gPadStep.rows[9].port[team], 0)) {
        cur = gPauseMenu.pause.slot[team] - 1;
        prev = gPauseMenu.pause.prevSlot[team] - 1;
        last = gPauseMenu.pause._06[team];
        if (gPauseMenu.pause._1A[team] == 0) {
            if (g_d_GameSettings._06 != 2) {
                for (i = 0; i < 9; i++) {
                    gSlotTable[task->_14 + 0x64 + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                getGridObj(task, cur, team * 9, 0x40)->_5C = 0;
                getGridObj(task, cur, team * 9, 0x40)->_68 = SPANI_PLAY_MODE_FORWARD;
                getGridObj(task, cur, team * 9, 0x1C)->_5C = 0;
                getGridObj(task, cur, team * 9, 0x1C)->_68 = SPANI_PLAY_MODE_FORWARD;
                getGridObj(task, cur, team * 9, 0x52)->_5C = 0;
                getGridObj(task, cur, team * 9, 0x52)->_68 = SPANI_PLAY_MODE_FORWARD;
                getGridObj(task, cur, team * 9, 0x64)->_54 |= SPANI_FLAG_VISIBLE;
                getGridObj(task, cur, team * 9, 0x64)->_64 = 0x2A;
                getGridObj(task, cur, team * 9, 0x64)->_68 = SPANI_PLAY_MODE_FORWARD;
                OrderChangeHighlightChemistry(task, team, cur);
                getGridObj(task, prev, team * 9, 0x40)->_5C = 0;
                getGridObj(task, prev, team * 9, 0x40)->_68 = SPANI_PLAY_MODE_REVERSE;
                getGridObj(task, prev, team * 9, 0x1C)->_5C = 10 << 16;
                getGridObj(task, prev, team * 9, 0x1C)->_68 = SPANI_PLAY_MODE_REVERSE;
                if (last != -1) {
                    getGridObj(task, last, team * 9, 0x1C)->_5C = 10 << 16;
                    getGridObj(task, last, team * 9, 0x1C)->_68 = SPANI_PLAY_MODE_STOP;
                    getGridObj(task, last, team * 9, 0x40)->_68 = SPANI_PLAY_MODE_FORWARD;
                }
            } else {
                slot = lbl_80354720[team][cur].position;
                for (i = 0; i < 9; i++) {
                    gSlotTable[task->_14 + 0x75 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x35 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                gSlotTable[task->_14 + 0x63 + cur].obj->_5C = 0;
                gSlotTable[task->_14 + 0x63 + cur].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x51 + cur].obj->_5C = 0;
                gSlotTable[task->_14 + 0x51 + cur].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x6C + cur].obj->_5C = 0;
                gSlotTable[task->_14 + 0x75 + cur].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x75 + cur].obj->_64 = 0x2A;
                gSlotTable[task->_14 + 0x6C + cur].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x75 + cur].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                OrderChangeHighlightChemistry(task, team, cur);
                gSlotTable[task->_14 + 0x63 + prev].obj->_5C = 0;
                gSlotTable[task->_14 + 0x63 + prev].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0x51 + prev].obj->_5C = 10 << 16;
                gSlotTable[task->_14 + 0x51 + prev].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0x35 + slot].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x35 + slot].obj->_64 = 0x2A;
                gSlotTable[task->_14 + 0x35 + slot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                if (last != -1) {
                    gSlotTable[task->_14 + 0x51 + last].obj->_5C = 10 << 16;
                    gSlotTable[task->_14 + 0x51 + last].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 0x63 + last].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                }
            }
        } else {
            slot = lbl_80354720[team][cur].position;
            prevSlot = lbl_80354720[team][prev].position;
            lastSlot = lbl_80354720[team][last].position;
            if (g_d_GameSettings._06 != 2) {
                getGridObj(task, slot, team * 9, 0x10A)->_68 = SPANI_PLAY_MODE_FORWARD;
                getGridObj(task, slot, team * 9, 0xF8)->_68 = SPANI_PLAY_MODE_FORWARD;
                getGridObj(task, slot, team * 9, 0xE6)->_54 |= SPANI_FLAG_VISIBLE;
                getGridObj(task, prevSlot, team * 9, 0x10A)->_68 = SPANI_PLAY_MODE_REVERSE;
                getGridObj(task, prevSlot, team * 9, 0xF8)->_68 = SPANI_PLAY_MODE_REVERSE;
                getGridObj(task, prevSlot, team * 9, 0xE6)->_54 &= ~SPANI_FLAG_VISIBLE;
                for (i = 0; i < 9; i++) {
                    gSlotTable[task->_14 + 0x12E + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                getGridObj(task, slot, team * 9, 0x12E)->_54 |= SPANI_FLAG_VISIBLE;
                getGridObj(task, slot, team * 9, 0x12E)->_64 = 0x2A;
                getGridObj(task, slot, team * 9, 0x12E)->_68 = SPANI_PLAY_MODE_FORWARD;
                OrderChangeHighlightChemistry(task, team, cur);
                if (last != -1) {
                    getGridObj(task, lastSlot, team * 9, 0x10A)->_68 = SPANI_PLAY_MODE_FORWARD;
                    getGridObj(task, lastSlot, team * 9, 0xF8)->_68 = SPANI_PLAY_MODE_FORWARD;
                }
            } else {
                gSlotTable[task->_14 + 0x23 + slot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x1A + slot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x11 + slot].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x23 + prevSlot].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0x1A + prevSlot].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0x11 + prevSlot].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                for (i = 0; i < 9; i++) {
                    gSlotTable[task->_14 + 0x35 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x75 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                gSlotTable[task->_14 + 0x6C + cur].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x6C + cur].obj->_5C = 0;
                gSlotTable[task->_14 + 0x6C + cur].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x75 + cur].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x75 + cur].obj->_64 = 0x2A;
                gSlotTable[task->_14 + 0x75 + cur].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x35 + slot].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x35 + slot].obj->_64 = 0x2A;
                gSlotTable[task->_14 + 0x35 + slot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                if (last != -1) {
                    gSlotTable[task->_14 + 0x23 + lastSlot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x1A + lastSlot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                }
                OrderChangeHighlightChemistry(task, team, cur);
            }
        }
        PadAddLock(team);
        gPadStep.rows[9].port[team] = 1;
    }
}

// .text:0x8005CCE4 size:0x1130
void OrderChangeShowSwappedPlayers(SpaniTask* task, s32 team) {
    u8 stance;
    u8 arm;
    u8 last;
    s32 cur;
    s8 curSlot;
    s8 lastSlot;
    s32 i;
    u8 flag;

    if (isLockState(gPadStep.rows[9].port[team], 0)) {
        last = gPauseMenu.pause._06[team];
        cur = gPauseMenu.pause.slot[team] - 1;
        curSlot = lbl_80354720[team][cur].position;
        lastSlot = lbl_80354720[team][last].position;
        if (gPauseMenu.pause._1A[team] == 0) {
            if (cur != last) {
                gSlotTable[task->_14 + 0x1C + last + team * 9].obj->_5C = 10 << 16;
                gSlotTable[task->_14 + 0x1C + last + team * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            }
            gSlotTable[task->_14 + 0x40 + last + team * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            SlotObjSetLayerCell(task, 0x40 + cur + team * 9, 1, 0x83, inMemRoster[team][cur].stats.CharID);
            SlotObjSetLayerCell(task, 0x40 + last + team * 9, 1, 0x83, inMemRoster[team][last].stats.CharID);
            gSlotTable[task->_14 + 0xD0 + cur + team * 9].obj->_5C = inMemRoster[team][cur].stats.CharacterClass << 16;
            gSlotTable[task->_14 + 0xD0 + last + team * 9].obj->_5C = inMemRoster[team][last].stats.CharacterClass << 16;
            stance = inMemRoster[team][cur].stats.BattingStance;
            arm = inMemRoster[team][cur].stats.FieldingArm;
            gSlotTable[task->_14 + 0xAC + cur + team * 9].obj->_5C = (stance + arm * 2) << 16;
            stance = inMemRoster[team][last].stats.BattingStance;
            arm = inMemRoster[team][last].stats.FieldingArm;
            gSlotTable[task->_14 + 0xAC + last + team * 9].obj->_5C = (stance + arm * 2) << 16;
            for (i = 0; i < 9; i++) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                    flag = starMissionCompletionTracker._43D6[inMemRoster[team][i].stats.CharID];
                } else {
                    flag = gGameSetup._489B[team][i];
                }
                if (flag != 0) {
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x76 : 0x7E)->_54 |= SPANI_FLAG_VISIBLE;
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x76 : 0x7E)->_68 = SPANI_PLAY_MODE_FORWARD;
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x88 : 0x87)->_54 |= SPANI_FLAG_VISIBLE;
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x88 : 0x87)->_5C = 15 << 16;
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x88 : 0x87)->_68 = SPANI_PLAY_MODE_FORWARD;
                } else if (lbl_80361B20[inMemRoster[team][i].stats.CharID] != 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x76 : 0x7E)->_54 |= SPANI_FLAG_VISIBLE;
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x76 : 0x7E)->_68 = SPANI_PLAY_MODE_FORWARD;
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x88 : 0x87)->_54 |= SPANI_FLAG_VISIBLE;
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x88 : 0x87)->_5C = 0;
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x88 : 0x87)->_68 = SPANI_PLAY_MODE_STOP;
                } else {
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x76 : 0x7E)->_54 &= ~SPANI_FLAG_VISIBLE;
                    getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x88 : 0x87)->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                if (g_d_GameSettings._06 != 2) {
                    gSlotTable[task->_14 + 0x64 + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                } else {
                    gSlotTable[task->_14 + 0x75 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                }
            }
            gSlotTable[task->_14 + 0x64 + cur + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x64 + cur + team * 9].obj->_64 = 0x2A;
            gSlotTable[task->_14 + 0x64 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            OrderChangeHighlightChemistry(task, team, cur);
        } else {
            if (g_d_GameSettings._06 != 2) {
                SlotObjSetLayerCell(task, 0x10A + lastSlot + team * 9, 1, 0x83, inMemRoster[team][last].stats.CharID);
                SlotObjSetLayerCell(task, 0x10A + curSlot + team * 9, 1, 0x83, inMemRoster[team][cur].stats.CharID);
                gSlotTable[task->_14 + 0x10A + curSlot + team * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0xF8 + curSlot + team * 9].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0x10A + lastSlot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0xF8 + lastSlot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                for (i = 0; i < 9; i++) {
                    u8 mode;
                    s8 slot;

                    mode = g_d_GameSettings.GameModeSelected;
                    slot = lbl_80354720[team][i].position;
                    if (mode == GAME_TYPE_CHALLENGE) {
                        flag = starMissionCompletionTracker._43D6[inMemRoster[team][i].stats.CharID];
                    } else {
                        flag = gGameSetup._489B[team][i];
                    }
                    if (flag != 0) {
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x140 : 0x3E)->_54 |= SPANI_FLAG_VISIBLE;
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x140 : 0x3E)->_68 = SPANI_PLAY_MODE_FORWARD;
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x152 : 0x47)->_54 |= SPANI_FLAG_VISIBLE;
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x152 : 0x47)->_5C = 15 << 16;
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x152 : 0x47)->_68 = SPANI_PLAY_MODE_FORWARD;
                    } else if (lbl_80361B20[inMemRoster[team][i].stats.CharID] != 0 && mode != GAME_TYPE_CHALLENGE) {
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x140 : 0x3E)->_54 |= SPANI_FLAG_VISIBLE;
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x140 : 0x3E)->_68 = SPANI_PLAY_MODE_FORWARD;
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x152 : 0x47)->_54 |= SPANI_FLAG_VISIBLE;
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x152 : 0x47)->_5C = 0;
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x152 : 0x47)->_68 = SPANI_PLAY_MODE_STOP;
                    } else {
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x140 : 0x3E)->_54 &= ~SPANI_FLAG_VISIBLE;
                        getTeamObj(task, slot, g_d_GameSettings._06 != 2 ? team * 9 + 0x152 : 0x47)->_54 &= ~SPANI_FLAG_VISIBLE;
                    }
                    gSlotTable[task->_14 + 0x12E + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                gSlotTable[task->_14 + 0x12E + lastSlot + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x12E + lastSlot + team * 9].obj->_64 = 0x2A;
                gSlotTable[task->_14 + 0x12E + lastSlot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                SlotObjSetLayerCell(task, lastSlot + 0x23, 1, 0x83, inMemRoster[team][last].stats.CharID);
                SlotObjSetLayerCell(task, curSlot + 0x23, 1, 0x83, inMemRoster[team][cur].stats.CharID);
                gSlotTable[task->_14 + 0x23 + curSlot].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0x1A + curSlot].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 0x23 + lastSlot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x1A + lastSlot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                for (i = 0; i < 9; i++) {
                    s8 slot;

                    slot = lbl_80354720[team][i].position;
                    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                        flag = starMissionCompletionTracker._43D6[inMemRoster[team][i].stats.CharID];
                    } else {
                        flag = gGameSetup._489B[team][i];
                    }
                    if (flag != 0 && (team != 1 || g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE)) {
                        gSlotTable[task->_14 + 0x3E + slot].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x3E + slot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 0x47 + slot].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x47 + slot].obj->_5C = 15 << 16;
                        gSlotTable[task->_14 + 0x47 + slot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 0x7E + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x7E + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 0x87 + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x87 + i].obj->_5C = 15 << 16;
                        gSlotTable[task->_14 + 0x87 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    } else if (lbl_80361B20[inMemRoster[team][i].stats.CharID] != 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                        gSlotTable[task->_14 + 0x3E + slot].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x3E + slot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 0x47 + slot].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x47 + slot].obj->_5C = 0;
                        gSlotTable[task->_14 + 0x47 + slot].obj->_68 = SPANI_PLAY_MODE_STOP;
                        gSlotTable[task->_14 + 0x7E + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x7E + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 0x87 + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x87 + i].obj->_5C = 0;
                        gSlotTable[task->_14 + 0x87 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
                    } else {
                        gSlotTable[task->_14 + 0x3E + slot].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x47 + slot].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                        getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x76 : 0x7E)->_54 &= ~SPANI_FLAG_VISIBLE;
                        getTeamObj(task, i, g_d_GameSettings._06 != 2 ? team * 9 + 0x88 : 0x87)->_54 &= ~SPANI_FLAG_VISIBLE;
                    }
                    gSlotTable[task->_14 + 0x35 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x75 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                }
                gSlotTable[task->_14 + 0x75 + last].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x75 + last].obj->_64 = 0x2A;
                gSlotTable[task->_14 + 0x75 + last].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x35 + lastSlot].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x35 + lastSlot].obj->_64 = 0x2A;
                gSlotTable[task->_14 + 0x35 + lastSlot].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            OrderChangeHighlightChemistry(task, team, last);
            gPauseMenu.pause.slot[team] = FindBattingSlotByPosition(team, lbl_80354720[team][last].position);
        }
        gPauseMenu.pause._06[team] = -1;
        gPadStep.step[team] = 0;
        gPadStep.rows[9].port[team] = 2;
    }
}

// .text:0x8005C830 size:0x4B4
void OrderChangeHighlightChemistry(SpaniTask* task, s32 team, s32 row) {
    s32 j;
    s32 i;
    s32 charID;

    for (j = 0; j < 9; j++) {
        charID = gGameSetup._47F9[team][row][j];
        for (i = 0; i < 9; i++) {
            s32 rosterID = inMemRoster[team][i].stats.CharID;

            if (rosterID == charID) {
                if (gPauseMenu.pause._1A[team] == 0) {
                    if (g_d_GameSettings._06 != 2) {
                        gSlotTable[task->_14 + 0x52 + i + team * 9].obj->_5C = 0;
                        gSlotTable[task->_14 + 0x52 + i + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 0x64 + i + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x64 + i + team * 9].obj->_64 = 0x2B;
                        gSlotTable[task->_14 + 0x64 + i + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    } else {
                        gSlotTable[task->_14 + 0x35 + lbl_80354720[team][i].position].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x35 + lbl_80354720[team][i].position].obj->_64 = 0x2B;
                        gSlotTable[task->_14 + 0x35 + lbl_80354720[team][i].position].obj->_5C = 0;
                        gSlotTable[task->_14 + 0x35 + lbl_80354720[team][i].position].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 0x6C + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x6C + i].obj->_5C = 0;
                        gSlotTable[task->_14 + 0x6C + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 0x75 + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                        gSlotTable[task->_14 + 0x75 + i].obj->_64 = 0x2B;
                        gSlotTable[task->_14 + 0x75 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    }
                } else if (g_d_GameSettings._06 != 2) {
                    gSlotTable[task->_14 + 0x12E + lbl_80354720[team][i].position + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x12E + lbl_80354720[team][i].position + team * 9].obj->_64 = 0x2B;
                    gSlotTable[task->_14 + 0x12E + lbl_80354720[team][i].position + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x12E + lbl_80354720[team][i].position + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                } else {
                    gSlotTable[task->_14 + 0x35 + lbl_80354720[team][i].position].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x35 + lbl_80354720[team][i].position].obj->_64 = 0x2B;
                    gSlotTable[task->_14 + 0x35 + lbl_80354720[team][i].position].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x35 + lbl_80354720[team][i].position].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x6C + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x6C + i].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x6C + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x75 + i].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x75 + i].obj->_64 = 0x2B;
                    gSlotTable[task->_14 + 0x75 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                }
            }
        }
    }
}

// .text:0x8005C5C4 size:0x26C
void OrderChangeStartTeamOutro(SpaniTask* task, s32 team) {
    if (isLockState(gPadStep.rows[9].port[team], 0)) {
        if (g_d_GameSettings._06 == 2) {
            getSpaniObj(task, 0)->_5C = 20 << 16;
            getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_REVERSE;
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            getSpaniObj(task, 0)->_5C = 20 << 16;
            getSpaniObj(task, 1)->_5C = 20 << 16;
            getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_REVERSE;
            getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_REVERSE;
        } else if (g_d_GameSettings._10 == 0) {
            if (team != 0) {
                getSpaniObj(task, team)->_5C = 20 << 16;
                getSpaniObj(task, team)->_68 = SPANI_PLAY_MODE_REVERSE;
            } else {
                getSpaniObj(task, team)->_5C = 30 << 16;
                getSpaniObj(task, team)->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        } else {
            if ((getSpaniObj(task, team)->_5C >> 16) == 30) {
                getSpaniObj(task, team)->_5C = 30 << 16;
                getSpaniObj(task, team)->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                getSpaniObj(task, team)->_5C = 20 << 16;
                getSpaniObj(task, team)->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        }
        getTeamObj(task, team, 0x16)->_5C = 10 << 16;
        getTeamObj(task, team, 0x18)->_68 = SPANI_PLAY_MODE_REVERSE;
        getTeamObj(task, team, 0x12)->_5C = 20 << 16;
        getTeamObj(task, team, 0x12)->_68 = SPANI_PLAY_MODE_FORWARD;
        PadAddLock(team);
        gPadStep.rows[9].port[team] = 1;
    }
}

// .text:0x8005C2B0 size:0x314
void OrderChangeInitLineupRows(SpaniTask* task) {
    s32 team;
    s32 i;
    u8 flag;

    for (team = 0; team < 2; team++) {
        for (i = 0; i < 9; i++) {
            SlotObjSetLayerCell(task, i + 0x40 + team * 9, 1, 0x83, inMemRoster[team][i].stats.CharID);
            getGridObj(task, i, team * 9, 0x2E)->_5C = i << 16;
            getGridObj(task, i, team * 9, 0xD0)->_5C = inMemRoster[team][i].stats.CharacterClass << 16;
            getGridObj(task, i, team * 9, 0xAC)->_5C = (inMemRoster[team][i].stats.BattingStance + inMemRoster[team][i].stats.FieldingArm * 2) << 16;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                flag = starMissionCompletionTracker._43D6[inMemRoster[team][i].stats.CharID];
            } else {
                flag = gGameSetup._489B[team][i];
            }
            if (flag != 0) {
                getGridObj(task, i, team * 9, 0x76)->_68 = SPANI_PLAY_MODE_FORWARD;
                getGridObj(task, i, team * 9, 0x88)->_54 |= SPANI_FLAG_VISIBLE;
                getGridObj(task, i, team * 9, 0x88)->_5C = 0;
                getGridObj(task, i, team * 9, 0x88)->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (lbl_80361B20[inMemRoster[team][i].stats.CharID] != 0) {
                getGridObj(task, i, team * 9, 0x76)->_68 = SPANI_PLAY_MODE_FORWARD;
                getGridObj(task, i, team * 9, 0x88)->_54 |= SPANI_FLAG_VISIBLE;
                getGridObj(task, i, team * 9, 0x88)->_5C = 0;
                getGridObj(task, i, team * 9, 0x88)->_68 = SPANI_PLAY_MODE_STOP;
            } else {
                getGridObj(task, i, team * 9, 0x88)->_54 &= ~SPANI_FLAG_VISIBLE;
            }
            getGridObj(task, i, team * 9, 0x64)->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        getTeamObj(task, team, 8)->_5C = gGameSetup.logos[team] << 16;
        getTeamObj(task, team, 0xC)->_5C = gGameSetup.logos[team] << 16;
    }
}

// .text:0x8005BF40 size:0x370
void OrderChangeInitFieldIcons(SpaniTask* task) {
    s32 team;
    s32 i;
    u8 flag;

    for (team = 0; team < 2; team++) {
        for (i = 0; i < 9; i++) {
            SlotObjSetLayerCell(task, lbl_80354720[team][i].position + 0x10A + team * 9, 1, 0x83, inMemRoster[team][i].stats.CharID);
            gSlotTable[task->_14 + 0xE6 + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                flag = starMissionCompletionTracker._43D6[inMemRoster[team][i].stats.CharID];
            } else {
                flag = gGameSetup._489B[team][i];
            }
            if (flag != 0) {
                gSlotTable[task->_14 + 0x140 + lbl_80354720[team][i].position + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x152 + lbl_80354720[team][i].position + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x152 + lbl_80354720[team][i].position + team * 9].obj->_5C = 0;
                gSlotTable[task->_14 + 0x152 + lbl_80354720[team][i].position + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (lbl_80361B20[inMemRoster[team][i].stats.CharID] != 0) {
                gSlotTable[task->_14 + 0x140 + lbl_80354720[team][i].position + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x152 + lbl_80354720[team][i].position + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x152 + lbl_80354720[team][i].position + team * 9].obj->_5C = 0;
                gSlotTable[task->_14 + 0x152 + lbl_80354720[team][i].position + team * 9].obj->_68 = SPANI_PLAY_MODE_STOP;
            } else {
                gSlotTable[task->_14 + 0x152 + lbl_80354720[team][i].position + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            }
            gSlotTable[task->_14 + 0x12E + i + team * 9].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            if (g_d_GameSettings._10 == 0 && team != 0) {
                gSlotTable[task->_14 + 0xF8 + i + team * 9].obj->_64 = (s8)(gGameSetup.ports[0] == 0) + 30;
            } else {
                gSlotTable[task->_14 + 0xF8 + i + team * 9].obj->_64 = gGameSetup.ports[team] + 30;
            }
        }
    }
}

// .text:0x8005BB5C size:0x3E4
void OrderChangeInitChallengeRows(SpaniTask* task) {
    s32 team;
    s32 i;
    s32 j;
    u8 flag;
    s8 flags;

    for (team = 0; team < 2; team++) {
        for (i = 0; i < 9; i++) {
            SlotObjSetLayerCell(task, i + 0x40 + team * 9, 1, 0x83, inMemRoster[team][i].stats.CharID);
            getGridObj(task, i, team * 9, 0x2E)->_5C = i << 16;
            if (team == 0) {
                getTeamObj(task, i, 0xD0)->_5C = inMemRoster[0][i].stats.CharacterClass << 16;
                getTeamObj(task, i, 0xAC)->_5C = (inMemRoster[0][i].stats.BattingStance + inMemRoster[0][i].stats.FieldingArm * 2) << 16;
                getTeamObj(task, i, 0x64)->_54 &= ~SPANI_FLAG_VISIBLE;
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                    flag = starMissionCompletionTracker._43D6[inMemRoster[team][i].stats.CharID];
                } else {
                    flag = gGameSetup._489B[team][i];
                }
                if (flag != 0 && team == 0) {
                    getTeamObj(task, i, 0x76)->_68 = SPANI_PLAY_MODE_FORWARD;
                    getTeamObj(task, i, 0x88)->_54 |= SPANI_FLAG_VISIBLE;
                    getTeamObj(task, i, 0x88)->_5C = 0;
                    getTeamObj(task, i, 0x88)->_68 = SPANI_PLAY_MODE_FORWARD;
                } else {
                    getTeamObj(task, i, 0x88)->_54 &= ~SPANI_FLAG_VISIBLE;
                }
            } else {
                getGridObj(task, i, team * 9, 0xD0)->_54 &= ~SPANI_FLAG_VISIBLE;
                getGridObj(task, i, team * 9, 0xAC)->_54 &= ~SPANI_FLAG_VISIBLE;
                getGridObj(task, i, team * 9, 0x88)->_54 &= ~SPANI_FLAG_VISIBLE;
                getGridObj(task, i, team * 9, 0x64)->_54 &= ~SPANI_FLAG_VISIBLE;
                flags = *((s8*)starMissionCompletionTracker.characters[inMemRoster[1][i].stats.CharID].scoutFlagPointer + starMissionCompletionTracker._4415 * 6 + starMissionCompletionTracker._441C + OFFSET_OF(ScoutFlagTable, flags));
                for (j = 0; j < 5; j++) {
                    if (j < flags) {
                        getGridObj(task, j, i * 5, 0x16D)->_5C = 0;
                        getGridObj(task, j, i * 5, 0x16D)->_68 = SPANI_PLAY_MODE_STOP;
                    } else if (j >= flags) {
                        getGridObj(task, j, i * 5, 0x16D)->_54 &= ~SPANI_FLAG_VISIBLE;
                    }
                }
            }
        }
        getTeamObj(task, team, 8)->_5C = gGameSetup.logos[team] << 16;
        getTeamObj(task, team, 0xC)->_5C = gGameSetup.logos[team] << 16;
    }
}

// .text:0x8005B760 size:0x3FC
void PauseOrderStartCursorFromConfirm(SpaniTask* task, s32 team) {
    s32 cur;
    s8 slot;
    s32 i;

    if (isLockState(gPadStep.rows[9].port[team], 0)) {
        if (gPauseMenu.pause.slot[team] != 0) {
            cur = gPauseMenu.pause.slot[team] - 1;
            slot = lbl_80354720[team][cur].position;
            for (i = 0; i < 9; i++) {
                gSlotTable[task->_14 + 0x75 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 0x35 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            }
            if (gPauseMenu.pause.playerMode[team] == 0) {
                getTeamObj(task, slot, 0x23)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, slot, 0x1A)->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                getTeamObj(task, cur, 0x63)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, cur, 0x51)->_54 |= SPANI_FLAG_VISIBLE;
                getTeamObj(task, cur, 0x51)->_5C = 0;
                getTeamObj(task, cur, 0x51)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, cur, 0x6C)->_54 |= SPANI_FLAG_VISIBLE;
                getTeamObj(task, cur, 0x6C)->_5C = 0;
                getTeamObj(task, cur, 0x6C)->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            getTeamObj(task, cur, 0x6C)->_54 |= SPANI_FLAG_VISIBLE;
            getTeamObj(task, cur, 0x6C)->_5C = 0;
            getTeamObj(task, cur, 0x6C)->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, cur, 0x75)->_54 |= SPANI_FLAG_VISIBLE;
            getTeamObj(task, cur, 0x75)->_64 = 0x2A;
            getTeamObj(task, cur, 0x75)->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, slot, 0x35)->_54 |= SPANI_FLAG_VISIBLE;
            getTeamObj(task, slot, 0x35)->_64 = 0x2A;
            getTeamObj(task, slot, 0x35)->_68 = SPANI_PLAY_MODE_FORWARD;
            OrderChangeHighlightChemistry(task, team, cur);
            getSpaniObj(task, 0xE)->_5C = 0;
            getSpaniObj(task, 0xE)->_68 = SPANI_PLAY_MODE_STOP;
        }
        PadAddLock(team);
        gPadStep.rows[9].port[team] = 1;
    }
}

// .text:0x8005B298 size:0x4C8
void PauseOrderInitLineupRows(SpaniTask* task) {
    u8 flag;
    ChallengeTrackingStruct* scout;
    s8 flags;
    s8 achieved;
    s32 i;
    s32 j;
    s8 team = gPauseMenu.pause.player;

    for (i = 0; i < 9; i++) {
        getTeamObj(task, i, 0x5A)->_5C = i << 16;
        getTeamObj(task, i, 0x6C)->_54 &= ~SPANI_FLAG_VISIBLE;
        if (gPauseMenu.pause.playerMode[team] == 0) {
            SlotObjSetLayerCell(task, i + 0x63, 1, 0x83, inMemRoster[team][i].stats.CharID);
            getTeamObj(task, i, 0xAB)->_5C = inMemRoster[team][i].stats.CharacterClass << 16;
            getTeamObj(task, i, 0x99)->_5C = (inMemRoster[team][i].stats.BattingStance + inMemRoster[team][i].stats.FieldingArm * 2) << 16;
            getTeamObj(task, i, 0x134)->_54 &= ~SPANI_FLAG_VISIBLE;
        } else {
            SlotObjSetLayerCell(task, i + 0x63, 1, 0x83, inMemRoster[1][i].stats.CharID);
            scout = &starMissionCompletionTracker.characters[inMemRoster[1][i].stats.CharID];
            flags = *((s8*)starMissionCompletionTracker.characters[inMemRoster[1][i].stats.CharID].scoutFlagPointer + starMissionCompletionTracker._4415 * 6 + starMissionCompletionTracker._441C + OFFSET_OF(ScoutFlagTable, flags));
            achieved = scout->scoutFlagsAchieved;
            for (j = 0; j < 5; j++) {
                if (j < flags && flags - achieved > j) {
                    getGridObj(task, j, i * 5, 0x13D)->_5C = 0;
                } else if (j < flags) {
                    getGridObj(task, j, i * 5, 0x13D)->_68 = SPANI_PLAY_MODE_FORWARD;
                    if (g_d_GameSettings._06 == 2) {
                        sndFXStartEx(0x1B1, 0x7F, 0x3F, 0);
                    } else {
                        sndFXStartEx(0x1E6, 0x7F, 0x3F, 0);
                    }
                } else if (j >= flags) {
                    getGridObj(task, j, i * 5, 0x13D)->_54 &= ~SPANI_FLAG_VISIBLE;
                }
            }
            getTeamObj(task, i, 0xAB)->_54 &= ~SPANI_FLAG_VISIBLE;
            getTeamObj(task, i, 0x99)->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            flag = starMissionCompletionTracker._43D6[inMemRoster[team][i].stats.CharID];
        } else {
            flag = gGameSetup._489B[team][i];
        }
        if (flag != 0 && (team != 1 || g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE)) {
            getTeamObj(task, i, 0x7E)->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, i, 0x87)->_54 |= SPANI_FLAG_VISIBLE;
            getTeamObj(task, i, 0x87)->_5C = 0;
            getTeamObj(task, i, 0x87)->_68 = SPANI_PLAY_MODE_FORWARD;
        } else if (lbl_80361B20[inMemRoster[team][i].stats.CharID] != 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            getTeamObj(task, i, 0x7E)->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, i, 0x87)->_54 |= SPANI_FLAG_VISIBLE;
            getTeamObj(task, i, 0x87)->_5C = 0;
            getTeamObj(task, i, 0x87)->_68 = SPANI_PLAY_MODE_STOP;
        } else {
            getTeamObj(task, i, 0x7E)->_54 &= ~SPANI_FLAG_VISIBLE;
            getTeamObj(task, i, 0x87)->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        getTeamObj(task, i, 0x75)->_54 &= ~SPANI_FLAG_VISIBLE;
    }
}

// .text:0x8005AF68 size:0x330
void PauseOrderInitFieldIcons(SpaniTask* task) {
    s32 slot;
    s32 i;
    s8 team = gPauseMenu.pause.player;
    u8 flag;

    for (i = 0; i < 9; i++) {
        if (gPauseMenu.pause.playerMode[team] != 2) {
            slot = lbl_80354720[team][i].position;
            SlotObjSetLayerCell(task, slot + 0x23, 1, 0x83, inMemRoster[team][i].stats.CharID);
            getTeamObj(task, i, 0x11)->_54 &= ~SPANI_FLAG_VISIBLE;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                flag = starMissionCompletionTracker._43D6[inMemRoster[team][i].stats.CharID];
            } else {
                flag = gGameSetup._489B[team][i];
            }
            if (flag != 0 && (team != 1 || g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE)) {
                getTeamObj(task, slot, 0x3E)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, slot, 0x47)->_54 |= SPANI_FLAG_VISIBLE;
                getTeamObj(task, slot, 0x47)->_5C = 0;
                getTeamObj(task, slot, 0x47)->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (lbl_80361B20[inMemRoster[team][i].stats.CharID] != 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                getTeamObj(task, slot, 0x3E)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, slot, 0x47)->_54 |= SPANI_FLAG_VISIBLE;
                getTeamObj(task, slot, 0x47)->_5C = 0;
                getTeamObj(task, slot, 0x47)->_68 = SPANI_PLAY_MODE_STOP;
            } else {
                getTeamObj(task, slot, 0x3E)->_54 &= ~SPANI_FLAG_VISIBLE;
                getTeamObj(task, slot, 0x47)->_54 &= ~SPANI_FLAG_VISIBLE;
            }
            getTeamObj(task, i, 0x35)->_54 &= ~SPANI_FLAG_VISIBLE;
            if (g_d_GameSettings._10 == 0 && team != 0) {
                getTeamObj(task, i, 0x1A)->_64 = (u8)(gGameSetup.ports[0] == 0) + 30;
            } else {
                getTeamObj(task, i, 0x1A)->_64 = gGameSetup.ports[team] + 30;
            }
        }
    }
}

static inline u16 getPadTrig(s32 pad, s32 team) {
    if (g_d_GameSettings._06 != 2) {
        return gGameSetup.pads[pad].pressed;
    }
    return gPauseMenu.pads[team].pressed;
}

// .text:0x8005A350 size:0xC18
void OrderChangeUpdateTogglesAndPanels(SpaniTask* task, s32 team) {
    s32 pad = team;
    s32 cur;
    s32 hand;
    s8 slot;
    s32 done;

    if (g_d_GameSettings._10 == 0) {
        if (team != 0) {
            return;
        }
        if (gPauseMenu.pause._0B != 0) {
            team = 1;
        } else {
            team = 0;
        }
    }
    switch (getPadTrig(pad, team)) {
    case 0x400:
        if (gPauseMenu.pause._1A[team] == 0 && g_d_GameSettings._06 != 2) {
            if (gPauseMenu.pause.slot[team] != 0) {
                cur = gPauseMenu.pause.slot[team] - 1;
                hand = inMemRoster[team][cur].stats.BattingStance + inMemRoster[team][cur].stats.FieldingArm * 2;
                hand++;
                if (hand == 4) {
                    hand = 0;
                }
                inMemRoster[team][cur].stats.BattingStance = hand % 2;
                inMemRoster[team][cur].stats.FieldingArm = hand / 2;
                gSlotTable[task->_14 + 0xAC + cur + team * 9].obj->_5C = hand << 16;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
            gPauseMenu.pause._20[team] = 0;
        }
        break;
    }
    if (gPauseMenu.pause._66[team] != 0) {
        if (g_d_GameSettings._06 != 2) {
            if (gPauseMenu.pause.slot[team] != 0) {
                transferStatsToInMemRoster(team);
                sndFXRelated(0x40);
            } else {
                sndFXStartEx(0x1BA, gSfxVolumes[3], 0x3F, 0);
            }
            if (gPauseMenu.pause.slot[team] != 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                cur = gPauseMenu.pause.slot[team] - 1;
                slot = lbl_80354720[team][cur].position;
                if (gGameSetup._489B[team][cur] != 0) {
                    gSlotTable[task->_14 + 0x76 + cur + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x76 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x88 + cur + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x88 + cur + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x88 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x140 + slot + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x140 + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x152 + slot + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x152 + slot + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x152 + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                } else {
                    gSlotTable[task->_14 + 0x88 + cur + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x88 + cur + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x88 + cur + team * 9].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 0x152 + slot + team * 9].obj->_54 |= SPANI_FLAG_VISIBLE;
                    gSlotTable[task->_14 + 0x152 + slot + team * 9].obj->_5C = 0;
                    gSlotTable[task->_14 + 0x152 + slot + team * 9].obj->_68 = SPANI_PLAY_MODE_STOP;
                }
            }
        }
        gPauseMenu.pause._66[team] = 0;
    }
    if (gPauseMenu.pause._2D[team] != 0) {
        if (g_d_GameSettings._06 != 2) {
            if (gPauseMenu.pause._29[team] != 0) {
                switch (gPauseMenu.pause._2F[team]) {
                case 0:
                    OrderChangeShowPlayerStats(task, team);
                    break;
                case 1:
                    OrderChangeShowStarSkills(task, team);
                    break;
                }
            } else {
                if (gPauseMenu.pause._2F[team] == 0) {
                    if ((getTeamObj(task, team, 0x19A)->_5C >> 16) > 5) {
                        getTeamObj(task, team, 0x19A)->_5C = 5 << 16;
                    }
                    getTeamObj(task, team, 0x19A)->_68 = SPANI_PLAY_MODE_REVERSE;
                    getTeamObj(task, team, 0x19C)->_68 = SPANI_PLAY_MODE_REVERSE;
                    getTeamObj(task, team, 0x1AC)->_68 = SPANI_PLAY_MODE_REVERSE;
                    done = isAnimDone(task, team + 0x19A, 0);
                    done += isAnimDone(task, team + 0x19C, 0);
                    done += isAnimDone(task, team + 0x1AC, 0);
                    if (done == 3) {
                        gPauseMenu.pause._2D[team] = 0;
                    }
                } else {
                    if ((getTeamObj(task, team, 0x19A)->_5C >> 16) > 5) {
                        getTeamObj(task, team, 0x19A)->_5C = 5 << 16;
                    }
                    getTeamObj(task, team, 0x19A)->_68 = SPANI_PLAY_MODE_REVERSE;
                    getTeamObj(task, team, 0x1C8)->_68 = SPANI_PLAY_MODE_REVERSE;
                    if (isAnimDone(task, team + 0x1C8, 0) == 1) {
                        gPauseMenu.pause._2D[team] = 0;
                    }
                }
                gPauseMenu.pause._2B[team] = 0;
            }
        } else {
            helperW(task, team);
        }
    }
    if (gPauseMenu.pause._39[0] != 0) {
        if (gPauseMenu.pause._39[1] != 0) {
            switch (gPauseMenu.pause._3C) {
            case 1:
                starMissionRelated1(task);
                break;
            case 2:
                OrderChangeMoveStarMissionCursor(task);
                break;
            case 3:
                if (gPauseMenu.pause._3B == 0) {
                    getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16E : 0x1D7)->_68 = SPANI_PLAY_MODE_REVERSE;
                    getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16A : 0x1D3)->_68 = SPANI_PLAY_MODE_REVERSE;
                    getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16C : 0x1D5)->_68 = SPANI_PLAY_MODE_REVERSE;
                    gPauseMenu.pause._3B = 1;
                }
                finishStarMenuAnimations(task);
                break;
            }
        } else {
            done = 0;
            done += isStarAnimDone(task, 0x16A, 0x1D3);
            done += isStarAnimDone(task, 0x16C, 0x1D5);
            if (done == 2) {
                gPauseMenu.pause._3B = 0;
                gPauseMenu.pause._39[0] = 0;
            }
        }
    }
}

// .text:0x80059B38 size:0x818
void starMissionRelated1(SpaniTask* task) {
    s32 i;
    u8 set;
    u8 level;
    s32 variant;
    s32 shown;
    s32 count;
    s32 text;

    if (gPauseMenu.pause._3B == 0) {
        gPauseMenu.pause.baseCharId = gCharInfoTable[gPauseMenu.pause.charId].baseId;
        variant = starMissionCompletionTracker.characters[gPauseMenu.pause.baseCharId].variantClassification;
        set = gCharInfoTable[gPauseMenu.pause.charId].set;
        level = gGameSetup.chars[gPauseMenu.pause.charId / 9][gPauseMenu.pause.charId % 9].stats.CharacterClass;
        switch (variant) {
        case 0:
            variant = 3;
            count = 10;
            break;
        case 1:
            variant = 2;
            count = 8;
            break;
        case 2:
            variant = 1;
            count = 6;
            break;
        case 3:
            variant = 0;
            count = 4;
            break;
        }
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16E : 0x1D7)->_54 |= SPANI_FLAG_VISIBLE;
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16E : 0x1D7)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16A : 0x1D3)->_54 |= SPANI_FLAG_VISIBLE;
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16A : 0x1D3)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16B : 0x1D4)->_54 |= SPANI_FLAG_VISIBLE;
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16B : 0x1D4)->_5C = variant << 16;
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16C : 0x1D5)->_54 |= SPANI_FLAG_VISIBLE;
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16C : 0x1D5)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x16D : 0x1D6)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x171 : 0x1DA)->_5C = level << 16;
        getSpaniObj(task, g_d_GameSettings._06 == 2 ? 0x172 : 0x1DB)->_5C = gPauseMenu.pause.charId << 16;
        gPauseMenu.pause.texts[0] = TextCreateForObject((struct TextModelSet*)task, g_d_GameSettings._06 == 2 ? 0x19B : 0x205, 0, 0, gPauseMenu.pause.baseCharId + 8, 0);
        gPauseMenu.pause.texts[1] = TextCreateForObject((struct TextModelSet*)task, g_d_GameSettings._06 == 2 ? 0x19C : 0x206, 1, 0, lbl_8010B3E8[set] + ChallengeCharStarLevel(gPauseMenu.pause.baseCharId), 0);
        shown = ChallengeCharStarLevel(gPauseMenu.pause.baseCharId);
        getSpaniObj(task, 0x1DC)->_5C = (4 - shown) << 16;
        if (starMissionCompletionTracker.characters[gPauseMenu.pause.baseCharId].inGameMissionTracker[gPauseMenu.pause.starCursor].shownOnPauseMenu != 0) {
            text = lbl_8010A768[set][gPauseMenu.pause.starCursor].textId;
        } else if (lbl_8010A768[set][gPauseMenu.pause.starCursor].level <= starMissionCompletionTracker._4415) {
            text = 0x1C5;
        } else {
            text = 0x1C6;
        }
        gPauseMenu.pause.texts[2] = TextCreateForObject((struct TextModelSet*)task, g_d_GameSettings._06 == 2 ? 0x19D : 0x207, 0, 0, text, 0);
        gText.boxes[gPauseMenu.pause.texts[2]].alignX = 1;
        for (i = 0; i < count; i++) {
            if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, i)) {
                getTeamObj(task, i, 0x1F1)->_54 |= SPANI_FLAG_VISIBLE;
                getTeamObj(task, i, 0x1F1)->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                getTeamObj(task, i, 0x1F1)->_54 &= ~SPANI_FLAG_VISIBLE;
            }
            getTeamObj(task, i, 0x1FB)->_54 &= ~SPANI_FLAG_VISIBLE;
            getTeamObj(task, i, 0x1E7)->_54 &= ~SPANI_FLAG_VISIBLE;
            getTeamObj(task, i, g_d_GameSettings._06 == 2 ? 0x173 : 0x1DD)->_5C = 0;
        }
        if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, gPauseMenu.pause.starCursor)) {
            getSpaniObj(task, 0x1D9)->_54 |= SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 0x1D9)->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x1E7 + gPauseMenu.pause.starCursor].obj->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x1E7 + gPauseMenu.pause.starCursor].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, gPauseMenu.pause.starCursor, g_d_GameSettings._06 == 2 ? 0x173 : 0x1DD)->_5C = 0x10000;
        } else {
            getSpaniObj(task, 0x1D9)->_54 &= ~SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x1E7 + gPauseMenu.pause.starCursor].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            getTeamObj(task, gPauseMenu.pause.starCursor, g_d_GameSettings._06 == 2 ? 0x173 : 0x1DD)->_5C = 0;
        }
        gSlotTable[task->_14 + 0x1FB + gPauseMenu.pause.starCursor].obj->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x1FB + gPauseMenu.pause.starCursor].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gPauseMenu.pause._3B = 1;
    }
    if (gPauseMenu.pause._3B != 0) {
        gPauseMenu.pause._3C = 0;
        gPauseMenu.pause._3B = 0;
    }
}

// .text:0x800596D4 size:0x464
void OrderChangeMoveStarMissionCursor(SpaniTask* task) {
    u8 set;
    s32 text;

    if (gPauseMenu.pause._3B == 0) {
        if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, gPauseMenu.pause.starCursor)) {
            getSpaniObj(task, 0x1D9)->_54 |= SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 0x1D9)->_5C = 0;
            getSpaniObj(task, 0x1D9)->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x1E7 + gPauseMenu.pause.starCursor].obj->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x1E7 + gPauseMenu.pause.starCursor].obj->_5C = 0;
            gSlotTable[task->_14 + 0x1E7 + gPauseMenu.pause.starCursor].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, gPauseMenu.pause.starCursor, g_d_GameSettings._06 == 2 ? 0x173 : 0x1DD)->_5C = 0x10000;
        } else {
            getSpaniObj(task, 0x1D9)->_54 &= ~SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x1E7 + gPauseMenu.pause.starCursor].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            getTeamObj(task, gPauseMenu.pause.starCursor, g_d_GameSettings._06 == 2 ? 0x173 : 0x1DD)->_5C = 0;
        }
        gSlotTable[task->_14 + 0x1FB + gPauseMenu.pause.starCursor].obj->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x1FB + gPauseMenu.pause.starCursor].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, gPauseMenu.pause.prevStarCursor)) {
            gSlotTable[task->_14 + 0x1E7 + gPauseMenu.pause.prevStarCursor].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            getTeamObj(task, gPauseMenu.pause.prevStarCursor, g_d_GameSettings._06 == 2 ? 0x173 : 0x1DD)->_5C = 0;
        } else {
            getTeamObj(task, gPauseMenu.pause.prevStarCursor, g_d_GameSettings._06 == 2 ? 0x173 : 0x1DD)->_5C = 0;
        }
        gSlotTable[task->_14 + 0x1FB + gPauseMenu.pause.prevStarCursor].obj->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x1FB + gPauseMenu.pause.prevStarCursor].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        set = gCharInfoTable[gPauseMenu.pause.baseCharId].set;
        if (starMissionCompletionTracker.characters[gPauseMenu.pause.baseCharId].inGameMissionTracker[gPauseMenu.pause.starCursor].shownOnPauseMenu != 0) {
            text = lbl_8010A768[set][gPauseMenu.pause.starCursor].textId;
        } else if (lbl_8010A768[set][gPauseMenu.pause.starCursor].level <= starMissionCompletionTracker._4415) {
            text = 0x1C5;
        } else {
            text = 0x1C6;
        }
        TextSetString(gPauseMenu.pause.texts[2], 0, text);
        gPauseMenu.pause._3B = 1;
    }
    if (gPauseMenu.pause._3B != 0) {
        gPauseMenu.pause._3C = 0;
        gPauseMenu.pause._3B = 0;
    }
}

// .text:0x80059458 size:0x27C
void OrderChangeSetAbilityIcons(SpaniTask* task, u8 team, s32 mask) {
    s32 i;
    s32 out[2];
    s32 n;
    memset(out, -1, 2);
    for (i = 0, n = 0; i < 14; i++) {
        if (mask & (1 << i)) {
            switch (i) {
            case 0:
                i++;
                break;
            case 1:
                out[n++] = 1;
                break;
            case 2:
                out[n++] = 2;
                break;
            case 3:
                out[n++] = 3;
                break;
            case 4:
                out[n++] = 4;
                break;
            case 5:
                out[n++] = 5;
                break;
            case 6:
                out[n++] = 6;
                break;
            case 7:
                out[n++] = 7;
                break;
            case 8:
                out[n++] = 8;
                break;
            case 9:
                out[n++] = 9;
                break;
            case 10:
                out[n++] = 10;
                break;
            case 11:
                out[n++] = 11;
                break;
            case 12:
                out[n++] = 12;
                break;
            default:
                out[n++] = 13;
                break;
            }
        }
    }
    out[0]--;
    out[1]--;
    for (i = 0; i < 2; i++) {
        if (out[i] < 0) {
            out[i] = 12;
        }
    }
    if (g_d_GameSettings._06 != 2) {
        getTeamObj(task, team, 0x1B4)->_5C = out[0] << 16;
        getTeamObj(task, team, 0x1B6)->_5C = out[1] << 16;
    } else {
        gSlotTable[task->_14 + 0x125].obj->_5C = out[0] << 16;
        gSlotTable[task->_14 + 0x126].obj->_5C = out[1] << 16;
    }
}

// .text:0x80058E0C size:0x64C
void OrderChangeShowPlayerStats(SpaniTask* task, u8 team) {
    u8 pushPull;
    u8 highLow;
    s16 charID;
    s32 kind;
    s32 fielding;
    CharacterStats* player;
    u8 stance;
    s32 frame;

    if (gPauseMenu.pause._2B[team] == 0) {
        player = &inMemRoster[team][gPauseMenu.pause.slot[team] - 1];
        charID = player->stats.CharID;
        fielding = player->stats.FieldingStats;
        pushPull = player->stats.HitTrajectoryPushPull;
        frame = charID << 16;
        highLow = player->stats.HitTrajectoryHighLow;
        stance = player->stats.BattingStance;
        getTeamObj(task, team, 0x19A)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 0x1B0)->_5C = frame;
        kind = GetCharacterCardIconFrame(charID);
        getTeamObj(task, team, 0x1B2)->_5C = kind << 16;
        getTeamObj(task, team, 0x1AC)->_5C = 0;
        getTeamObj(task, team, 0x1C4)->_5C = frame;
        OrderChangeSetAbilityIcons(task, team, fielding);
        getTeamObj(task, team, 0x1B8)->_5C = 0;
        getTeamObj(task, team, 0x1BA)->_5C = 1 << 16;
        getTeamObj(task, team, 0x1BC)->_5C = 2 << 16;
        getTeamObj(task, team, 0x1BE)->_5C = 3 << 16;
        getTeamObj(task, team, 0x1C0)->_5C = 4 << 16;
        getTeamObj(task, team, 0x1C2)->_5C = 5 << 16;
        getTeamObj(task, team, 0x1A0)->_5C = 0;
        getTeamObj(task, team, 0x1A2)->_5C = 0;
        getTeamObj(task, team, 0x1A4)->_5C = 0;
        getTeamObj(task, team, 0x1A6)->_5C = 0;
        getTeamObj(task, team, 0x1A8)->_5C = 0;
        getTeamObj(task, team, 0x1AA)->_5C = 0;
        switch (pushPull) {
        case 0:
            getTeamObj(task, team, 0x1A0)->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, team, 0x1A2)->_68 = SPANI_PLAY_MODE_STOP;
            getTeamObj(task, team, 0x1A4)->_68 = SPANI_PLAY_MODE_STOP;
            break;
        case 1:
            if (stance == 0) {
                getTeamObj(task, team, 0x1A0)->_68 = SPANI_PLAY_MODE_STOP;
                getTeamObj(task, team, 0x1A2)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0x1A4)->_68 = SPANI_PLAY_MODE_STOP;
            } else {
                getTeamObj(task, team, 0x1A0)->_68 = SPANI_PLAY_MODE_STOP;
                getTeamObj(task, team, 0x1A2)->_68 = SPANI_PLAY_MODE_STOP;
                getTeamObj(task, team, 0x1A4)->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            break;
        case 2:
            if (stance == 0) {
                getTeamObj(task, team, 0x1A0)->_68 = SPANI_PLAY_MODE_STOP;
                getTeamObj(task, team, 0x1A2)->_68 = SPANI_PLAY_MODE_STOP;
                getTeamObj(task, team, 0x1A4)->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                getTeamObj(task, team, 0x1A0)->_68 = SPANI_PLAY_MODE_STOP;
                getTeamObj(task, team, 0x1A2)->_68 = SPANI_PLAY_MODE_FORWARD;
                getTeamObj(task, team, 0x1A4)->_68 = SPANI_PLAY_MODE_STOP;
            }
            break;
        }
        switch (highLow) {
        case 0:
            getTeamObj(task, team, 0x1A6)->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, team, 0x1A8)->_68 = SPANI_PLAY_MODE_STOP;
            getTeamObj(task, team, 0x1AA)->_68 = SPANI_PLAY_MODE_STOP;
            break;
        case 1:
            getTeamObj(task, team, 0x1A6)->_68 = SPANI_PLAY_MODE_STOP;
            getTeamObj(task, team, 0x1A8)->_68 = SPANI_PLAY_MODE_FORWARD;
            getTeamObj(task, team, 0x1AA)->_68 = SPANI_PLAY_MODE_STOP;
            break;
        case 2:
            getTeamObj(task, team, 0x1A6)->_68 = SPANI_PLAY_MODE_STOP;
            getTeamObj(task, team, 0x1A8)->_68 = SPANI_PLAY_MODE_STOP;
            getTeamObj(task, team, 0x1AA)->_68 = SPANI_PLAY_MODE_FORWARD;
            break;
        }
        getTeamObj(task, team, 0x1C6)->_54 |= SPANI_FLAG_VISIBLE;
        getTeamObj(task, team, 0x1C6)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 0x19C)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 0x1AC)->_5C = 0;
        getTeamObj(task, team, 0x1AC)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 0x1D0)->_54 &= ~SPANI_FLAG_VISIBLE;
        getTeamObj(task, team, 0x1D0)->_68 = SPANI_PLAY_MODE_STOP;
        getTeamObj(task, team, 0x1C8)->_68 = SPANI_PLAY_MODE_REVERSE;
        gPauseMenu.pause._2B[team] = 1;
    }
}

// .text:0x80058B20 size:0x2EC
void OrderChangeShowStarSkills(SpaniTask* task, u8 team) {
    s32 slot;
    s32 charID;
    s32 captainIndex;
    s32 pitch;
    u8 star;
    s32 swing;
    s8 row;
    s8 col;
    s8 hit;
    s32 swingID;
    s32 pitchID;

    if (gPauseMenu.pause._2B[team] == 0) {
        getTeamObj(task, team, 0x1C6)->_54 &= ~SPANI_FLAG_VISIBLE;
        getTeamObj(task, team, 0x1C6)->_68 = SPANI_PLAY_MODE_STOP;
        getTeamObj(task, team, 0x19C)->_68 = SPANI_PLAY_MODE_REVERSE;
        getTeamObj(task, team, 0x1AC)->_68 = SPANI_PLAY_MODE_REVERSE;
        slot = gPauseMenu.pause.slot[team] - 1;
        charID = inMemRoster[team][slot].stats.CharID;
        row = charID / 9;
        col = charID % 9;
        star = gGameSetup.chars[row][col].stats.CaptainStarHitPitch;
        if (star == 0) {
            swing = (gGameSetup.chars[row][col].stats.NonCaptainStarSwing + 11) & 0xFF;
            pitch = (gGameSetup.chars[row][col].stats.NonCaptainStarPitch + 11) & 0xFF;
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            swing = (star - 1) & 0xFF;
            pitch = swing;
        } else {
            captainIndex = star - 1;
            hit = translateStarPitchHitIndex(captainIndex);
            if (hit != -1 && starMissionCompletionTracker._43C2[hit] == 0) {
                swing = (gGameSetup.chars[row][col].stats.NonCaptainStarSwing + 11) & 0xFF;
                pitch = (gGameSetup.chars[row][col].stats.NonCaptainStarPitch + 11) & 0xFF;
            } else {
                swing = captainIndex & 0xFF;
                pitch = (star - 1U) & 0xFF;
            }
        }
        swingID = translateStarSwing(swing);
        pitchID = translateStarPitch(pitch);
        getTeamObj(task, team, 0x1CC)->_64 = swingID;
        getTeamObj(task, team, 0x1CC)->_5C = 0;
        getTeamObj(task, team, 0x1CC)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 0x1CE)->_64 = pitchID;
        getTeamObj(task, team, 0x1CE)->_5C = 0;
        getTeamObj(task, team, 0x1CE)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 0x1D0)->_54 |= SPANI_FLAG_VISIBLE;
        getTeamObj(task, team, 0x1D0)->_68 = SPANI_PLAY_MODE_FORWARD;
        getTeamObj(task, team, 0x1C8)->_68 = SPANI_PLAY_MODE_FORWARD;
        gPauseMenu.pause._2B[team] = 1;
    }
}

// .text:0x80058644 size:0x4DC
void PauseOrderShowPlayerStats(SpaniTask* task) {
    s32 slot;
    s16 charID;
    s32 fielding;
    u8 pushPull;
    u8 highLow;
    u8 stance;
    s32 frame;

    if (gPauseMenu.pause._2B[gPauseMenu.pause.player] == 0) {
        slot = gPauseMenu.pause.slot[gPauseMenu.pause.player] - 1;
        charID = inMemRoster[gPauseMenu.pause.player][slot].stats.CharID;
        fielding = inMemRoster[gPauseMenu.pause.player][slot].stats.FieldingStats;
        pushPull = inMemRoster[gPauseMenu.pause.player][slot].stats.HitTrajectoryPushPull;
        frame = charID << 16;
        highLow = inMemRoster[gPauseMenu.pause.player][slot].stats.HitTrajectoryHighLow;
        stance = inMemRoster[gPauseMenu.pause.player][slot].stats.BattingStance;
        gSlotTable[task->_14 + 0x123].obj->_5C = frame;
        gSlotTable[task->_14 + 0x124].obj->_5C = GetCharacterCardIconFrame(charID) << 16;
        gSlotTable[task->_14 + 0x12D].obj->_5C = frame;
        OrderChangeSetAbilityIcons(task, gPauseMenu.pause.player, fielding);
        gSlotTable[task->_14 + 0x127].obj->_5C = 0;
        gSlotTable[task->_14 + 0x128].obj->_5C = 1 << 16;
        gSlotTable[task->_14 + 0x129].obj->_5C = 2 << 16;
        gSlotTable[task->_14 + 0x12A].obj->_5C = 3 << 16;
        gSlotTable[task->_14 + 0x12B].obj->_5C = 4 << 16;
        gSlotTable[task->_14 + 0x12C].obj->_5C = 5 << 16;
        gSlotTable[task->_14 + 0x11B].obj->_5C = 0;
        gSlotTable[task->_14 + 0x11C].obj->_5C = 0;
        gSlotTable[task->_14 + 0x11D].obj->_5C = 0;
        gSlotTable[task->_14 + 0x11E].obj->_5C = 0;
        gSlotTable[task->_14 + 0x11F].obj->_5C = 0;
        gSlotTable[task->_14 + 0x120].obj->_5C = 0;
        switch (pushPull) {
        case 0:
            gSlotTable[task->_14 + 0x11B].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x11C].obj->_68 = SPANI_PLAY_MODE_STOP;
            gSlotTable[task->_14 + 0x11D].obj->_68 = SPANI_PLAY_MODE_STOP;
            break;
        case 1:
            if (stance == 0) {
                gSlotTable[task->_14 + 0x11B].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 0x11C].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x11D].obj->_68 = SPANI_PLAY_MODE_STOP;
            } else {
                gSlotTable[task->_14 + 0x11B].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 0x11C].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 0x11D].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            break;
        case 2:
            if (stance == 0) {
                gSlotTable[task->_14 + 0x11B].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 0x11C].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 0x11D].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                gSlotTable[task->_14 + 0x11B].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 0x11C].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 0x11D].obj->_68 = SPANI_PLAY_MODE_STOP;
            }
            break;
        }
        switch (highLow) {
        case 0:
            gSlotTable[task->_14 + 0x11E].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x11F].obj->_68 = SPANI_PLAY_MODE_STOP;
            gSlotTable[task->_14 + 0x120].obj->_68 = SPANI_PLAY_MODE_STOP;
            break;
        case 1:
            gSlotTable[task->_14 + 0x11E].obj->_68 = SPANI_PLAY_MODE_STOP;
            gSlotTable[task->_14 + 0x11F].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x120].obj->_68 = SPANI_PLAY_MODE_STOP;
            break;
        case 2:
            gSlotTable[task->_14 + 0x11E].obj->_68 = SPANI_PLAY_MODE_STOP;
            gSlotTable[task->_14 + 0x11F].obj->_68 = SPANI_PLAY_MODE_STOP;
            gSlotTable[task->_14 + 0x120].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            break;
        }
        gSlotTable[task->_14 + 0x12E].obj->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x12E].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x119].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x121].obj->_5C = 0;
        gSlotTable[task->_14 + 0x121].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x133].obj->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x133].obj->_68 = SPANI_PLAY_MODE_STOP;
        gSlotTable[task->_14 + 0x12F].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        gPauseMenu.pause._2B[gPauseMenu.pause.player] = 1;
    }
}

// .text:0x80058394 size:0x2B0
void PauseOrderShowStarSkills(SpaniTask* task) {
    CharacterStats* player;
    s32 charID;
    s32 captainIndex;
    s32 pitch;
    u8 star;
    s32 swing;
    s8 row;
    s8 col;
    s8 hit;
    s32 swingID;
    s32 pitchID;

    if (gPauseMenu.pause._2B[gPauseMenu.pause.player] == 0) {
        gSlotTable[task->_14 + 0x12E].obj->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x12E].obj->_68 = SPANI_PLAY_MODE_STOP;
        gSlotTable[task->_14 + 0x119].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        gSlotTable[task->_14 + 0x121].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        player = &inMemRoster[gPauseMenu.pause.player][gPauseMenu.pause.slot[gPauseMenu.pause.player] - 1];
        charID = player->stats.CharID;
        row = charID / 9;
        col = charID % 9;
        star = gGameSetup.chars[row][col].stats.CaptainStarHitPitch;
        if (star == 0) {
            swing = (gGameSetup.chars[row][col].stats.NonCaptainStarSwing + 11) & 0xFF;
            pitch = (gGameSetup.chars[row][col].stats.NonCaptainStarPitch + 11) & 0xFF;
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            swing = (star - 1) & 0xFF;
            pitch = swing;
        } else {
            captainIndex = star - 1;
            hit = translateStarPitchHitIndex(captainIndex);
            if (hit != -1 && starMissionCompletionTracker._43C2[hit] == 0) {
                swing = (gGameSetup.chars[row][col].stats.NonCaptainStarSwing + 11) & 0xFF;
                pitch = (gGameSetup.chars[row][col].stats.NonCaptainStarPitch + 11) & 0xFF;
            } else {
                swing = captainIndex & 0xFF;
                pitch = (star - 1U) & 0xFF;
            }
        }
        swingID = translateStarSwing(swing);
        pitchID = translateStarPitch(pitch);
        gSlotTable[task->_14 + 0x131].obj->_64 = swingID;
        gSlotTable[task->_14 + 0x131].obj->_5C = 0;
        gSlotTable[task->_14 + 0x131].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x132].obj->_64 = pitchID;
        gSlotTable[task->_14 + 0x132].obj->_5C = 0;
        gSlotTable[task->_14 + 0x132].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x133].obj->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x133].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 0x12F].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gPauseMenu.pause._2B[gPauseMenu.pause.player] = 1;
    }
}

// .text:0x80058050 size:0x344
void StarMissionPanelBuild(void) {
    SpaniTask* task;
    s32 i;
    s32 j;

    SlotTaskCreate(task = gCurrentTask, lbl_80107688);
    for (i = 0; i < 9; i++) {
        gPauseMenu.pause.scoutFlagsRequired[i] = *((s8*)starMissionCompletionTracker.characters[inMemRoster[1][i].stats.CharID].scoutFlagPointer + starMissionCompletionTracker._4415 * 6 + starMissionCompletionTracker._441C + OFFSET_OF(ScoutFlagTable, flags));
        gPauseMenu.pause.scoutFlagsAchieved[i] = starMissionCompletionTracker.characters[inMemRoster[1][i].stats.CharID].scoutFlagsAchieved;
        for (j = 0; j < 5; j++) {
            if (j < gPauseMenu.pause.scoutFlagsRequired[i] && gPauseMenu.pause.scoutFlagsRequired[i] - gPauseMenu.pause.scoutFlagsAchieved[i] > j) {
                getGridObj(task, j, i * 5, 0x20)->_5C = 0;
            } else if (j >= gPauseMenu.pause.scoutFlagsRequired[i]) {
                getGridObj(task, j, i * 5, 0x20)->_54 &= ~SPANI_FLAG_VISIBLE;
            }
        }
        getTeamObj(task, i, 5)->_5C = i << 16;
        SlotObjSetLayerCell(task, i + 0xE, 1, 0x83, inMemRoster[1][i].stats.CharID);
    }
    getSpaniObj(task, 4)->_5C = 5 << 16;
    if ((s32)starMissionCompletionTracker.opponentCaptain == CHAR_ID_BOWSERJR) {
        if (g_d_GameSettings.home_AwaySetting ^ 1) {
            getSpaniObj(task, 2)->_54 |= SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 2)->_5C = (gGameSetup.logos[1] % 4) << 16;
        } else {
            getSpaniObj(task, 3)->_54 |= SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 3)->_5C = (gGameSetup.logos[1] % 4) << 16;
        }
    } else if (g_d_GameSettings.home_AwaySetting) {
        getSpaniObj(task, 2)->_54 |= SPANI_FLAG_VISIBLE;
        getSpaniObj(task, 2)->_5C = (gGameSetup.logos[1] % 4) << 16;
    } else {
        getSpaniObj(task, 3)->_54 |= SPANI_FLAG_VISIBLE;
        getSpaniObj(task, 3)->_5C = (gGameSetup.logos[1] % 4) << 16;
    }
    gCurrentTask->fn = StarMissionPanelTask;
}

static inline void showEarnedScoutFlags(SpaniTask* task) {
    s32 i;
    s32 j;
    u8 anyFlags;

    anyFlags = FALSE;
    if (gPauseMenu.pause._46 == 0) {
        for (i = 0; i < 9; i++) {
            for (j = 0; j < gPauseMenu.pause.scoutFlagsAchieved[i]; j++) {
                anyFlags = TRUE;
                getGridObj(task, j, i * 5, 0x20)->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        }
        if (anyFlags) {
            sndFXStartEx(0x1B1, 0x7F, 0x3F, 0);
        }
        gPauseMenu.pause._46 = 1;
    }
    if (gPauseMenu.pause._46 != 0) {
        gPauseMenu.pause._46 = 0;
        gPauseMenu.pause._45 = 0;
    }
}

// .text:0x80057CAC size:0x3A4
void StarMissionPanelTask(void) {
    SpaniTask* task = gCurrentTask;
    u8 flag;
    s32 i;

    flag = gPauseMenu.pause._45;
    switch (flag) {
    case 1:
        if (gPauseMenu.pause._46 == 0) {
            getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_FORWARD;
            for (i = 0; i < 9; i++) {
                getTeamObj(task, i, 0x17)->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            gPauseMenu.pause._46 = 1;
        }
        if (gPauseMenu.pause._46 != 0 && isAnimAt(task, 0, 10) == TRUE) {
            gPauseMenu.pause._46 = 0;
            gPauseMenu.pause._45 = 2;
        }
        break;
    case 2:
        showEarnedScoutFlags(task);
        break;
    case 3:
        if (gPauseMenu.pause._46 == 0) {
            getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_REVERSE;
            gPauseMenu.pause._46 = 1;
        }
        if (gPauseMenu.pause._46 != 0 && isAnimDone(task, 0, 0) == TRUE) {
            gPauseMenu.pause._47 = 1;
            gPauseMenu.pause._46 = 0;
            gPauseMenu.pause._45 = 0;
        }
        break;
    }
    if (gPauseMenu.pause._47 != 0) {
        gPauseMenu.pause._47 = 0;
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x80057C08 size:0xA4
void starMenu(void) {
    SpaniTask* task;
    s32 i;

    SlotTaskCreate(task = gCurrentTask, lbl_80108048);
    for (i = 0; i < 9; i++) {
        getTeamObj(task, i, 12)->_5C = i << 16;
        SlotObjSetLayerCell(task, i + 0x15, 1, 0x83, inMemRoster[0][i].stats.CharID);
    }
    gCurrentTask->fn = challengeCheckStarsMenuLoading;
}

// .text:0x800576F0 size:0x518
void challengeCheckStarsMenuLoading(void) {
    SpaniTask* task = gCurrentTask;
    s32 done;

    switch (gPauseMenu.pause._5A) {
    case 1:
        if (gPauseMenu.pause._5B == 0) {
            getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 0x1E)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 3)->_68 = SPANI_PLAY_MODE_FORWARD;
            ChallengeUpdateShownMissions();
            drawStarProgressionMenu(task);
            if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, gPauseMenu.pause.star)) {
                getSpaniObj(task, 0x23)->_54 |= SPANI_FLAG_VISIBLE;
                getSpaniObj(task, 0x23)->_5C = 0;
                getSpaniObj(task, 0x23)->_68 = SPANI_PLAY_MODE_FORWARD;
                getSpaniObj(task, 0x45)->_5C = 1 << 16;
            }
            gPauseMenu.pause._5B = 1;
        }
        if (gPauseMenu.pause._5B != 0 && isAnimDone(task, 1, 10) == TRUE) {
            gPauseMenu.pause._5B = 0;
            gPauseMenu.pause._5A = 0;
        }
        break;
    case 2:
        if (gPauseMenu.pause._5B == 0) {
            getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_REVERSE;
            getSpaniObj(task, 0x1E)->_68 = SPANI_PLAY_MODE_REVERSE;
            gPauseMenu.pause._5B = 1;
        }
        if (gPauseMenu.pause._5B != 0) {
            done = isAnimDone(task, 1, 0);
            done += isAnimDone(task, 0x1E, 0);
            if (done == 2) {
                gPauseMenu.pause._5C = 1;
                gPauseMenu.pause._5B = 0;
                gPauseMenu.pause._5A = 0;
                removeStarMenuTexts(task);
            }
        }
        break;
    case 3:
        if (gPauseMenu.pause._5B == 0) {
            gSlotTable[task->_14 + 3 + gPauseMenu.pause.row].obj->_5C = 0;
            gSlotTable[task->_14 + 3 + gPauseMenu.pause.row].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 3 + gPauseMenu.pause.prevRow].obj->_5C = 10 << 16;
            gSlotTable[task->_14 + 3 + gPauseMenu.pause.prevRow].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            drawStarProgressionMenu(task);
            if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, gPauseMenu.pause.star)) {
                getSpaniObj(task, 0x23)->_54 |= SPANI_FLAG_VISIBLE;
                getSpaniObj(task, 0x23)->_5C = 0;
                getSpaniObj(task, 0x23)->_68 = SPANI_PLAY_MODE_FORWARD;
                getSpaniObj(task, 0x45)->_5C = 1 << 16;
            } else {
                getSpaniObj(task, 0x23)->_54 &= ~SPANI_FLAG_VISIBLE;
                getSpaniObj(task, 0x45)->_5C = 0;
            }
            gPauseMenu.pause._5B = 1;
        }
        if (gPauseMenu.pause._5B != 0) {
            gPauseMenu.pause._5B = 0;
            gPauseMenu.pause._5A = 0;
        }
        break;
    case 4:
        someChallengeStarFunction2(task);
        break;
    case 6:
        someChallengeStarFunction(task);
        break;
    case 5:
        if (gPauseMenu.pause._5B == 0) {
            getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_FORWARD;
            getSpaniObj(task, 0x45)->_54 |= SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 0x45)->_68 = SPANI_PLAY_MODE_FORWARD;
            gPauseMenu.pause._5B = 1;
        }
        if (gPauseMenu.pause._5B != 0 && isAnimDone(task, 1, 20) == TRUE) {
            gPauseMenu.pause._5B = 0;
            gPauseMenu.pause._5A = 0;
        }
        break;
    }
    if (gPauseMenu.pause._5C != 0) {
        gPauseMenu.pause._5C = 0;
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x800572C0 size:0x430
void someChallengeStarFunction2(SpaniTask* task) {
    u8 set;
    u16 text;

    if (gPauseMenu.pause._5B == 0) {
        set = gCharInfoTable[gPauseMenu.pause.baseCharId].set;
        if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, gPauseMenu.pause.star)) {
            getSpaniObj(task, 0x23)->_54 |= SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 0x23)->_5C = 0;
            getSpaniObj(task, 0x23)->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x31 + gPauseMenu.pause.star].obj->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x31 + gPauseMenu.pause.star].obj->_5C = 0;
            gSlotTable[task->_14 + 0x31 + gPauseMenu.pause.star].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x45 + gPauseMenu.pause.star].obj->_5C = 0x10000;
        } else {
            getSpaniObj(task, 0x23)->_54 &= ~SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x31 + gPauseMenu.pause.star].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x45 + gPauseMenu.pause.star].obj->_5C = 0;
        }
        gSlotTable[task->_14 + 0x45 + gPauseMenu.pause.star].obj->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x45 + gPauseMenu.pause.star].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, gPauseMenu.pause.prevStar)) {
            gSlotTable[task->_14 + 0x31 + gPauseMenu.pause.prevStar].obj->_54 &= ~SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x27 + gPauseMenu.pause.prevStar].obj->_5C = 0;
        } else {
            gSlotTable[task->_14 + 0x27 + gPauseMenu.pause.prevStar].obj->_5C = 0;
        }
        gSlotTable[task->_14 + 0x45 + gPauseMenu.pause.prevStar].obj->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x45 + gPauseMenu.pause.prevStar].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        if (starMissionCompletionTracker.characters[gPauseMenu.pause.baseCharId].inGameMissionTracker[gPauseMenu.pause.star].shownOnPauseMenu != 0) {
            text = lbl_8010A768[set][gPauseMenu.pause.star].textId;
        } else if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, gPauseMenu.pause.star)) {
            text = lbl_8010A768[set][gPauseMenu.pause.star].textId;
        } else if (lbl_8010A768[set][gPauseMenu.pause.star].level <= starMissionCompletionTracker._4415) {
            text = 0x1C5;
        } else {
            text = 0x1C6;
        }
        TextSetString(gPauseMenu.pause.texts[2], 0, text);
        gPauseMenu.pause._5B = 1;
    }
    if (gPauseMenu.pause._5B != 0) {
        gPauseMenu.pause._5B = 0;
        gPauseMenu.pause._5A = 0;
    }
}

// .text:0x80056F70 size:0x350
void someChallengeStarFunction(SpaniTask* task) {
    s16 set;
    s32 i;
    s16 text;
    s32 mission;

    if (gPauseMenu.pause._5B == 0) {
        set = gCharInfoTable[gPauseMenu.pause.baseCharId].set;
        getSpaniObj(task, 1)->_68 = SPANI_PLAY_MODE_REVERSE;
        getSpaniObj(task, 0)->_68 = SPANI_PLAY_MODE_REVERSE;
        for (i = 0; i < gPauseMenu.pause.starCount; i++) {
            getTeamObj(task, i, 0x31)->_54 &= ~SPANI_FLAG_VISIBLE;
            getTeamObj(task, i, 0x45)->_5C = 0;
            getTeamObj(task, i, 0x45)->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        getSpaniObj(task, 0x23)->_54 &= ~SPANI_FLAG_VISIBLE;
        if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, gPauseMenu.pause.star)) {
            getSpaniObj(task, 0x23)->_54 |= SPANI_FLAG_VISIBLE;
            getSpaniObj(task, 0x23)->_5C = 0;
            getSpaniObj(task, 0x23)->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x31 + gPauseMenu.pause.star].obj->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x31 + gPauseMenu.pause.star].obj->_5C = 0;
            gSlotTable[task->_14 + 0x31 + gPauseMenu.pause.star].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 0x45 + gPauseMenu.pause.star].obj->_5C = 0x10000;
        }
        mission = gPauseMenu.pause.star;
        if (starMissionCompletionTracker.characters[gPauseMenu.pause.baseCharId].inGameMissionTracker[mission].shownOnPauseMenu != 0) {
            text = lbl_8010A768[set][mission].textId;
        } else if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, mission)) {
            text = lbl_8010A768[set][gPauseMenu.pause.star].textId;
        } else if (lbl_8010A768[set][gPauseMenu.pause.star].level <= starMissionCompletionTracker._4415) {
            text = 0x1C5;
        } else {
            text = 0x1C6;
        }
        TextSetString(gPauseMenu.pause.texts[2], 0, text);
        gPauseMenu.pause._5B = 1;
    }
    if (gPauseMenu.pause._5B && isAnimDone(task, 1, 10) == TRUE) {
        gPauseMenu.pause._5B = 0;
        gPauseMenu.pause._5A = 0;
    }
}

// .text:0x80056AE4 size:0x48C
void drawStarProgressionMenu(SpaniTask* task) {
    s16 charId;
    s16 set;
    s16 variant;
    s32 shown;
    u8 level;
    u16 text;
    s32 i;

    charId = inMemRoster[0][gPauseMenu.pause.row].stats.CharID;
    gPauseMenu.pause.baseCharId = gCharInfoTable[charId].baseId;
    set = gCharInfoTable[charId].set;
    variant = starMissionCompletionTracker.characters[gPauseMenu.pause.baseCharId].variantClassification;
    level = gGameSetup.chars[charId / 9][charId % 9].stats.CharacterClass;
    switch (variant) {
    case 0:
        variant = 3;
        gPauseMenu.pause.starCount = 10;
        break;
    case 1:
        variant = 2;
        gPauseMenu.pause.starCount = 8;
        break;
    case 2:
        variant = 1;
        gPauseMenu.pause.starCount = 6;
        break;
    case 3:
        variant = 0;
        gPauseMenu.pause.starCount = 4;
        break;
    }
    getSpaniObj(task, 0x1F)->_5C = variant << 16;
    getSpaniObj(task, 0x20)->_68 = SPANI_PLAY_MODE_FORWARD;
    getSpaniObj(task, 0x24)->_5C = level << 16;
    getSpaniObj(task, 0x25)->_5C = charId << 16;
    shown = ChallengeCharStarLevel(charId);
    getSpaniObj(task, 0x26)->_5C = (4 - shown) << 16;
    if (starMissionCompletionTracker.characters[gPauseMenu.pause.baseCharId].inGameMissionTracker[0].shownOnPauseMenu != 0) {
        text = lbl_8010A768[set][0].textId;
    } else if (lbl_8010A768[set][0].level <= starMissionCompletionTracker._4415) {
        text = 0x1C5;
    } else {
        text = 0x1C6;
    }
    if (gPauseMenu.pause._5A == 1) {
        gPauseMenu.pause.texts[0] = TextCreateForObject((struct TextModelSet*)task, 0x4F, 0, 0, charId + 8, 0);
        gPauseMenu.pause.texts[1] = TextCreateForObject((struct TextModelSet*)task, 0x50, 1, 0, lbl_8010B3E8[gCharInfoTable[charId].set] + ChallengeCharPendingStarLevel(gPauseMenu.pause.baseCharId), 0);
        gPauseMenu.pause.texts[2] = TextCreateForObject((struct TextModelSet*)task, 0x51, 0, 0, text, 0);
        gText.boxes[gPauseMenu.pause.texts[2]].alignX = 1;
    } else {
        TextSetString(gPauseMenu.pause.texts[0], 0, charId + 8);
        TextSetString(gPauseMenu.pause.texts[1], 0, lbl_8010B3E8[gCharInfoTable[charId].set] + ChallengeCharPendingStarLevel(gPauseMenu.pause.baseCharId));
        TextSetString(gPauseMenu.pause.texts[2], 0, text);
    }
    for (i = 0; i < gPauseMenu.pause.starCount; i++) {
        if (challengeStarRelatedInd(gPauseMenu.pause.baseCharId, i)) {
            gSlotTable[task->_14 + 0x3B + i].obj->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 0x3B + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        } else {
            gSlotTable[task->_14 + 0x3B + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        gSlotTable[task->_14 + 0x45 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x31 + i].obj->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 0x45 + i].obj->_5C = 0;
    }
}
