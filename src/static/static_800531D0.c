#include "static/static_800531D0.h"
#include "static/team_setup.h"
#include "static/menu_screen.h"
#include "static/menu_sprites.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "static/spani_default.h"
#include "static/static_80021188.h"
#include "static/static_80062578.h"
#include "static/selection_state.h"

typedef struct SpaniObj {
    /* 0x00 */ struct SpaniObj* parent;
    /* 0x04 */ struct SpaniObj* next;
    /* 0x08 */ struct SpaniObj* child;
    /* 0x0C */ Mtx mtx;
    /* 0x3C */ Vec _3C;
    /* 0x48 */ Vec _48;
    /* 0x54 */ u32 _54;
    /* 0x58 */ SpaniColor color;
    /* 0x5C */ u32 _5C;
    /* 0x60 */ s32 _60;
    /* 0x64 */ u16 _64;
    /* 0x66 */ u8 _66; // index into lbl_803C4BE0
    /* 0x67 */ u8 _67;
    /* 0x68 */ u8 _68;
    /* 0x69 */ u8 _69;
    /* 0x6A */ u8 _6A[0x6C - 0x6A];
    /* 0x6C */ f32 _6C;
    /* 0x70 */ u8 _70;
    /* 0x71 */ u8 _71;
    /* 0x72 */ s16 _72;
    union {
        /* 0x74 */ SpaniColor _74;
        /* 0x74 */ u32 _74_rgba;
    };
    /* 0x78 */ Mtx _78;
    /* 0xA8 */ u8 _A8;
    /* 0xA9 */ u8 _A9[0xAC - 0xA9];
    /* 0xAC */ u16 _AC[10];
} SpaniObj; // size: 0xC0

typedef struct SpaniTask {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ u8 _04[0x14 - 0x4];
    /* 0x14 */ u16 _14; // first slot in lbl_80371C30
    /* 0x16 */ u16 _16; // slot count
} SpaniTask;

typedef struct SpaniSlot {
    /* 0x0 */ SpaniObj* obj;
    /* 0x4 */ SpaniTask* task;
} SpaniSlot; // size: 0x8

extern SpaniSlot lbl_80371C30[];

static inline SpaniObj* getSpaniObj(SpaniTask* task, s32 id) {
    return lbl_80371C30[task->_14 + id].obj;
}

extern s32 SlotObjStopAtFrame(void* task, s32 index, s32 value);

extern s32 TextMeasureWidth(s32 id);
extern s32 TextCreateForObject(SpaniTask* task, s32 i, u16 arg2, s32 font, s32 str, BOOL flag);
extern void TextSetString(s32 id, s32 arg1, s32 arg2);
extern void TextClearSlot(s32 id);
extern void TextReleaseTaskRefs(SpaniTask* task);
extern SpaniTask* lbl_803CC1B8;

u8 lbl_802E4BB0[16];

static inline BOOL isLockState(s32 lock, s32 state) {
    return lock == state ? TRUE : FALSE;
}

static inline BOOL isAnimDone(void* task, s32 id, s32 frame) {
    return SlotObjStopAtFrame(task, id, frame) != 0;
}

static inline u8 stopAtEnd(SpaniTask* task, s32 id, s32 frame) {
    if ((s32)(getSpaniObj(task, id)->_5C >> 16) >= frame) {
        getSpaniObj(task, id)->_68 = 0;
        return TRUE;
    }
    return FALSE;
}

static inline u8 stopAtStart(SpaniTask* task, s32 id) {
    if ((s32)(getSpaniObj(task, id)->_5C >> 16) <= 0) {
        getSpaniObj(task, id)->_68 = 0;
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
    return lbl_80371C30[task->_14 + id + offset].obj;
}

static inline void setScreen(s16 id) {
    lbl_8034E978._00 = id;
    lbl_8034E978._09 = lbl_8034E978._08;
    lbl_8034E978._08 = lbl_800FEF70[id].frame;
}

// .text:0x800569C8 size:0x11C
void fn_800569C8(void) {
    if (g_d_GameSettings._06 == 2) {
        fn_800B0A5C_insertQueue(ScreenBannerTaskInit, 0);
        if (g_d_GameSettings.GameModeSelected == 5) {
            setScreen(0x15);
        } else {
            setScreen(7);
        }
    } else if (g_d_GameSettings.GameModeSelected == 5) {
        setScreen(0x14);
    } else {
        setScreen(6);
    }
    fn_800B0A5C_insertQueue(fn_80056120, 0x3000);
}

// .text:0x80056120 size:0x8A8
void fn_80056120(void) {
    SpaniTask* task = lbl_803CC1B8;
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
            lbl_80371C30[task->_14 + 0x1D + i - 2].obj->_5C = (i - 2) << 16;
            lbl_80371C30[task->_14 + 0x1D + i - 2].obj->_54 &= ~2;
        }
    }
    lbl_80371C30[task->_14 + 0xC + lbl_803C5F04.option[1]].obj->_64 = 0x107;
    lbl_80371C30[task->_14 + 0xE + (lbl_803C5F04.option[2] ^ 1)].obj->_64 = 0x107;
    SlotObjSetLayerCell(task, 0x20, 1, 0xF9, lbl_803C5F04.option[2] ^ 1);
    lbl_80371C30[task->_14 + 0x10 + lbl_803C5F04.option[3]].obj->_64 = 0x109;
    SlotObjSetLayerCell(task, 0x21, 1, 0xF9, lbl_803C5F04.option[3] + 2);
    lbl_80371C30[task->_14 + 0x15 + (lbl_803C5F04.option[4] ^ 1)].obj->_64 = 0x107;
    SlotObjSetLayerCell(task, 0x22, 1, 0xF9, lbl_803C5F04.option[4] ^ 1);
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings._10 == 0 && i != 0) {
            SlotObjSetLayerCell(task, i + 0xC, 1, 0x116, 0xD);
        } else {
            SlotObjSetLayerCell(task, i + 0xC, 1, 0x116, lbl_8034E9A0.ports[i] + 9);
        }
        SlotObjSetLayerCell(task, i + 0xE, 1, 0x116, i + 2);
        SlotObjSetLayerCell(task, i + 0x15, 1, 0x116, i + 2);
    }
    for (i = 0; i < 5; i++) {
        SlotObjSetLayerCell(task, i + 0x10, 1, 0x116, i + 4);
    }
    for (i = 0; i < 2; i++) {
        lbl_80371C30[task->_14 + 0x18 + i].obj->_5C = lbl_8034E9A0.logos[i] << 16;
    }
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings._10 == 0 && i != 0) {
            if (lbl_8034E9A0.ports[0] == 0) {
                SlotObjSetLayerCell(task, i + 0x27, 1, 0x46, 5);
            } else {
                SlotObjSetLayerCell(task, i + 0x27, 1, 0x46, 4);
            }
        } else {
            SlotObjSetLayerCell(task, i + 0x27, 1, 0x46, lbl_8034E9A0.ports[i]);
        }
        star = FALSE;
        if (g_d_GameSettings.GameModeSelected == 5 && i != 0) {
            star = TRUE;
        }
        if (star) {
            captain = starMissionCompletionTracker.signedOpponentCaptain;
        } else {
            captain = lbl_8034E9A0.captains[i];
        }
        lbl_80371C30[task->_14 + 0x3D + i].obj->_5C = (u32)captain << 16;
        SlotObjSetLayerCell(task, i * 4 + 0x2B, 1, 0x11A, 0);
        SlotObjSetLayerCell(task, i * 4 + 0x2C, 1, 0x11A, 1);
        SlotObjSetLayerCell(task, i * 4 + 0x2D, 1, 0x11A, 2);
        SlotObjSetLayerCell(task, i * 4 + 0x2E, 1, 0x11A, 3);
        for (j = 0; j < 4; j++) {
            if (j == 0) {
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 1, 0x116, 1);
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 2, 0x116, 0);
                lbl_80371C30[task->_14 + 0x33 + j + i * 4].obj->_5C = lbl_803C5F04.toggle[i][j] * (10 << 16);
            } else if (j == 3) {
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 1, 0x116, 2);
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 2, 0x116, 3);
                lbl_80371C30[task->_14 + 0x33 + j + i * 4].obj->_5C = (lbl_803C5F04.toggle[i][j] ^ 1) * (10 << 16);
            } else {
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 1, 0x116, 1);
                SlotObjSetLayerCell(task, j + 0x33 + i * 4, 2, 0x116, 0xE);
                lbl_80371C30[task->_14 + 0x33 + j + i * 4].obj->_5C = lbl_803C5F04.toggle[i][j] * (10 << 16);
            }
            if (lbl_803C5F04.toggle[i][j] != 0) {
                if (j != 3) {
                    lbl_80371C30[task->_14 + 0x47 + j * 4 + i].obj->_54 |= 2;
                    lbl_80371C30[task->_14 + 0x49 + j * 4 + i].obj->_54 &= ~2;
                } else {
                    lbl_80371C30[task->_14 + 0x47 + j * 4 + i].obj->_54 &= ~2;
                    lbl_80371C30[task->_14 + 0x49 + j * 4 + i].obj->_54 |= 2;
                }
            } else if (j != 3) {
                lbl_80371C30[task->_14 + 0x47 + j * 4 + i].obj->_54 &= ~2;
                lbl_80371C30[task->_14 + 0x49 + j * 4 + i].obj->_54 |= 2;
            } else {
                lbl_80371C30[task->_14 + 0x47 + j * 4 + i].obj->_54 |= 2;
                lbl_80371C30[task->_14 + 0x49 + j * 4 + i].obj->_54 &= ~2;
            }
        }
    }
    if (g_d_GameSettings.GameModeSelected == 5) {
        SlotObjSetLayerCell(task, 0x57, 1, 0x20, g_d_GameSettings.StadiumID);
    } else {
        getSpaniObj(task, 0x57)->_54 &= ~2;
    }
    lbl_803C5EE0._15 = 0;
    lbl_803CC1B8->func = fn_800559EC;
}

static inline s32 countAnimDone(void* task, s32 id, s32 frame, s32* count) {
    (*count)++;
    return SlotObjStopAtFrame(task, id, frame) != 0;
}

static inline void checkOptionEntry(SpaniTask* task, s32 port) {
    s32 done;
    s32 count;

    if (lbl_803C66B0.rows[8].port[port] == 1) {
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
            if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == 5) {
                done += countAnimDone(task, 0x57, 0x14, &count);
            }
        }
        done += countAnimDone(task, 0x1B, 0x21, &count);
        done += countAnimDone(task, 0x58, 10, &count);
        if (done == count) {
            PadUnlock(port);
            lbl_803C66B0.rows[8].port[port] = 2;
        }
    }
}

static inline void checkOptionExit(SpaniTask* task, s32 port) {
    s32 done;
    s32 count;

    if (lbl_803C66B0.rows[8].port[port] == 1) {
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
        if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == 5) {
            done += countAnimDone(task, 0x57, 0x1E, &count);
        }
        if (done == count) {
            lbl_803C5EE0._15 = 1;
            PadUnlock(port);
            lbl_803C66B0.rows[8].port[port] = 2;
        }
    }
}

static inline void resetOptionCursors(SpaniTask* task) {
    s8 a;
    s8 b;

    if (lbl_803C66B0.rows[8].port[0] == 0) {
        a = lbl_803C5F04.cursor[0];
        b = lbl_803C5F04.cursor[1];
        lbl_803C5F04.prevCursor[1] = 0;
        lbl_803C5F04.cursor[1] = 0;
        lbl_803C5F04.prevCursor[0] = 0;
        lbl_803C5F04.cursor[0] = 0;
        getSpaniObj(task, 0x26)->_68 = 4;
        getSpaniObj(task, 0x29)->_68 = 4;
        getSpaniObj(task, 0x2A)->_68 = 4;
        getSpaniObj(task, 0xB)->_54 |= 2;
        getSpaniObj(task, 0xB)->_68 = 1;
        lbl_80371C30[task->_14 + 0x2B + a].obj->_5C = 10 << 16;
        lbl_80371C30[task->_14 + 0x2B + a].obj->_68 = 4;
        lbl_80371C30[task->_14 + 0x3F + a * 2].obj->_68 = 4;
        if (g_d_GameSettings._10 == 1) {
            lbl_80371C30[task->_14 + 0x2F + b].obj->_5C = 10 << 16;
            lbl_80371C30[task->_14 + 0x2F + b].obj->_68 = 4;
            lbl_80371C30[task->_14 + 0x40 + b * 2].obj->_68 = 4;
        }
        getSpaniObj(task, 0)->_68 = 1;
        getSpaniObj(task, 0x58)->_68 = 4;
        fn_800626EC(0);
        lbl_803C66B0.rows[8].port[0] = 1;
    }
    if (lbl_803C66B0.rows[8].port[0] == 1 && isAnimDone(task, 0x58, 10) == TRUE) {
        PadUnlock(0);
        lbl_803C66B0.rows[8].port[0] = 2;
    }
}

// .text:0x800559EC size:0x734
void fn_800559EC(void) {
    SpaniTask* task = lbl_803CC1B8;
    s32 port;

    for (port = 0; port < 2; port++) {
        switch (lbl_803C66B0.step[port]) {
        case 41:
            fn_80055798(task, port);
            checkOptionEntry(task, port);
            break;
        case 42:
            if (lbl_803C66B0.rows[8].port[port] == 0) {
                if (lbl_803C5F04._36 == 0) {
                    getSpaniObj(task, 0)->_68 = 4;
                    if (lbl_803C5F04.option[1] == 1) {
                        getSpaniObj(task, 0x1A)->_68 = 4;
                    } else {
                        getSpaniObj(task, 0x1A)->_68 = 1;
                    }
                } else {
                    getSpaniObj(task, 0x26)->_68 = 4;
                }
                getSpaniObj(task, 6)->_68 = 4;
                getSpaniObj(task, 0x1B)->_68 = 4;
                getSpaniObj(task, 0x17)->_68 = 4;
                getSpaniObj(task, 0x1C)->_68 = 4;
                if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == 5) {
                    getSpaniObj(task, 0x57)->_5C = 0x14 << 16;
                    getSpaniObj(task, 0x57)->_68 = 1;
                }
                fn_800626EC(port);
                lbl_803C66B0.rows[8].port[port] = 1;
            }
            checkOptionExit(task, port);
            break;
        case 43:
            fn_80055374(task, port);
            if (lbl_803C66B0.rows[8].port[port] == 1 && isAnimDone(task, 0x58, 0x14) == TRUE) {
                PadUnlock(port);
                lbl_803C66B0.rows[8].port[port] = 2;
            }
            break;
        case 44:
            resetOptionCursors(task);
            break;
        case 48:
            fn_80054B00(task, port);
            fn_80054910(task, port);
            break;
        case 49:
            if (lbl_803C66B0.rows[8].port[port] == 0) {
                getSpaniObj(task, 0)->_68 = 4;
                getSpaniObj(task, 6)->_68 = 4;
                getSpaniObj(task, 0xB)->_5C = 10 << 16;
                getSpaniObj(task, 0xB)->_68 = 4;
                getSpaniObj(task, 0x1B)->_68 = 1;
                if (lbl_803C5F04._36 == 0) {
                    getSpaniObj(task, 0x58)->_68 = 4;
                } else {
                    getSpaniObj(task, 0x58)->_68 = 1;
                }
                fn_800626EC(port);
                lbl_803C66B0.rows[8].port[port] = 1;
            }
            if (lbl_803C66B0.rows[8].port[port] == 1 && g_d_GameSettings.GameModeSelected != 0) {
                PadUnlock(port);
                lbl_803C66B0.rows[8].port[port] = 2;
            }
            break;
        }
    }
    if (lbl_803C5EE0._15 != 0) {
        lbl_803C5EE0._15 = 0;
        SlotTaskRelease(task);
        fn_800B0A14_removeQueue();
    }
}

// .text:0x80055798 size:0x254
void fn_80055798(SpaniTask* task, s32 port) {
    s32 i;

    if (isLockState(lbl_803C66B0.rows[8].port[port], 0)) {
        if (lbl_803C5F04._36 == 0) {
            if (lbl_803C5F04.option[1] == 1) {
                lbl_80371C30[task->_14 + 0x1A].obj->_68 = 1;
            } else {
                getSpaniObj(task, 0x1A)->_5C = 0x1E0000;
                getSpaniObj(task, 0x1A)->_68 = 4;
            }
            lbl_80371C30[task->_14 + 0x6].obj->_68 = 1;
            lbl_80371C30[task->_14 + 0xB].obj->_68 = 1;
            lbl_80371C30[task->_14 + 0x1B].obj->_68 = 1;
            lbl_80371C30[task->_14 + 0x1C].obj->_68 = 1;
            for (i = 0; i < 3; i++) {
                getSpaniObj(task, i + 0x20)->_68 = 1;
            }
            if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == 5) {
                getSpaniObj(task, 0x57)->_5C = 0x1E0000;
                getSpaniObj(task, 0x57)->_68 = 4;
            }
        } else {
            lbl_80371C30[task->_14 + 0x26].obj->_68 = 1;
            lbl_80371C30[task->_14 + 0x29].obj->_68 = 1;
            lbl_80371C30[task->_14 + 0x2A].obj->_68 = 1;
            lbl_80371C30[task->_14 + 0x6].obj->_68 = 1;
            lbl_80371C30[task->_14 + 0xB].obj->_68 = 1;
            lbl_80371C30[task->_14 + 0x1B].obj->_68 = 1;
        }
        lbl_80371C30[task->_14 + 0x58].obj->_68 = 1;
        fn_800626EC(port);
        lbl_803C66B0.rows[8].port[port] = 1;
    }
}

static inline void animRowSelection(SpaniTask* task, u8 row, s8 sel) {
    switch (row) {
    case 1:
        lbl_80371C30[task->_14 + 0xC + sel].obj->_64 = 0x107;
        lbl_80371C30[task->_14 + 0xC + sel].obj->_5C = 10 << 16;
        lbl_80371C30[task->_14 + 0xC + sel].obj->_68 = 4;
        break;
    case 2:
        lbl_80371C30[task->_14 + 0xE + (sel ^ 1)].obj->_64 = 0x107;
        lbl_80371C30[task->_14 + 0xE + (sel ^ 1)].obj->_5C = 10 << 16;
        lbl_80371C30[task->_14 + 0xE + (sel ^ 1)].obj->_68 = 4;
        break;
    case 3:
        lbl_80371C30[task->_14 + 0x10 + sel].obj->_64 = 0x109;
        lbl_80371C30[task->_14 + 0x10 + sel].obj->_5C = 10 << 16;
        lbl_80371C30[task->_14 + 0x10 + sel].obj->_68 = 4;
        break;
    case 4:
        lbl_80371C30[task->_14 + 0x15 + (sel ^ 1)].obj->_64 = 0x107;
        lbl_80371C30[task->_14 + 0x15 + (sel ^ 1)].obj->_5C = 10 << 16;
        lbl_80371C30[task->_14 + 0x15 + (sel ^ 1)].obj->_68 = 4;
        break;
    }
}

// .text:0x80055374 size:0x424
void fn_80055374(SpaniTask* task, s32 port) {
    s8 id;
    s8 next;
    s32 i;

    if (isLockState(lbl_803C66B0.rows[8].port[port], 0)) {
        id = 0x15;
        if (g_d_GameSettings.GameModeSelected != 5) {
            id = 7;
        }
        setScreen(id);
        lbl_80371C30[task->_14 + 0x26].obj->_68 = 1;
        lbl_80371C30[task->_14 + 0x29].obj->_68 = 1;
        lbl_80371C30[task->_14 + 0x2A].obj->_68 = 1;
        next = lbl_803C5F04.prevCursor[port];
        lbl_803C5F04.prevCursor[port] = 0;
        getTeamObj(task, next, 1)->_5C = 0;
        getTeamObj(task, next, 1)->_68 = 0;
        animRowSelection(task, next, lbl_803C5F04.option[(u8)next]);
        getSpaniObj(task, 0)->_5C = 10 << 16;
        getSpaniObj(task, 0)->_68 = 4;
        for (i = 0; i < 2; i++) {
            if (g_d_GameSettings._10 != 0 || i == 0) {
                lbl_80371C30[task->_14 + 0x2B + lbl_803C5F04.cursor[i] + i * 4].obj->_68 = 1;
                lbl_80371C30[task->_14 + 0x3F + lbl_803C5F04.cursor[i] * 2 + i].obj->_68 = 1;
            }
        }
        lbl_80371C30[task->_14 + 0xB].obj->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x58].obj->_68 = 1;
        fn_800626EC(port);
        lbl_803C66B0.rows[8].port[port] = 1;
    }
}

// .text:0x80054B00 size:0x874
void fn_80054B00(SpaniTask* task, s32 port) {
    s8 cur;
    s8 next;
    s8 a;
    s8 b;

    if (isLockState(lbl_803C66B0.rows[8].port[port], 0)) {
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
                    getTeamObj(task, next, 1)->_68 = 0;
                    getSpaniObj(task, 0xB)->_5C = 0;
                    getSpaniObj(task, 0xB)->_68 = 1;
                    animRowSelection(task, next, lbl_803C5F04.option[(u8)next]);
                } else if (next == 0) {
                    getTeamObj(task, cur, 1)->_68 = 1;
                    getSpaniObj(task, 0xB)->_5C = 10 << 16;
                    getSpaniObj(task, 0xB)->_68 = 4;
                } else if (next != 0) {
                    getTeamObj(task, cur, 1)->_68 = 1;
                    getTeamObj(task, next, 1)->_5C = 0;
                    getTeamObj(task, next, 1)->_68 = 0;
                    animRowSelection(task, next, lbl_803C5F04.option[(u8)next]);
                }
            } else {
                if (port == 0) {
                    getSpaniObj(task, 0xB)->_5C = 0;
                    getSpaniObj(task, 0xB)->_68 = 0;
                }
                lbl_80371C30[task->_14 + 0x2B + cur + port * 4].obj->_68 = 1;
                lbl_80371C30[task->_14 + 0x3F + cur * 2 + port].obj->_68 = 1;
                lbl_80371C30[task->_14 + 0x2B + next + port * 4].obj->_5C = 0;
                lbl_80371C30[task->_14 + 0x2B + next + port * 4].obj->_68 = 0;
                lbl_80371C30[task->_14 + 0x3F + next * 2 + port].obj->_68 = 4;
            }
            if (lbl_803C5F04._36 == 0) {
                fn_800542C4(cur, next, task);
            }
        } else if (next == cur && a != b) {
            if (lbl_803C5F04._36 == 0 && cur != 0) {
                fn_800542C4(cur, next, task);
            } else if (lbl_803C5F04._36 == 1) {
                if (lbl_803C5F04.dir[port] == 0) {
                    lbl_80371C30[task->_14 + 0x33 + cur + port * 4].obj->_68 = 4;
                    lbl_80371C30[task->_14 + 0x47 + cur * 4 + port].obj->_54 &= ~2;
                    lbl_80371C30[task->_14 + 0x49 + cur * 4 + port].obj->_54 |= 2;
                    lbl_80371C30[task->_14 + 0x47 + cur * 4 + port].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 0x49 + cur * 4 + port].obj->_68 = 1;
                } else {
                    lbl_80371C30[task->_14 + 0x33 + cur + port * 4].obj->_68 = 1;
                    lbl_80371C30[task->_14 + 0x47 + cur * 4 + port].obj->_54 |= 2;
                    lbl_80371C30[task->_14 + 0x49 + cur * 4 + port].obj->_54 &= ~2;
                    lbl_80371C30[task->_14 + 0x47 + cur * 4 + port].obj->_68 = 1;
                    lbl_80371C30[task->_14 + 0x49 + cur * 4 + port].obj->_68 = 0;
                }
            }
        }
        fn_800626EC(port);
        lbl_803C66B0.rows[8].port[port] = 1;
    }
}

// .text:0x80054910 size:0x1F0
void fn_80054910(void* task, s32 port) {
    s8 cur;
    s8 next;
    s8 a;
    s8 b;
    s32 done;
    s32 waited;

    if (isLockState(lbl_803C66B0.rows[8].port[port], 1)) {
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
            lbl_803C66B0.rows[8].port[port] = 2;
        }
    }
}

// .text:0x800542C4 size:0x64C
void fn_800542C4(u8 row, u8 cur, SpaniTask* task) {
    s32 i;
    s8 sel = lbl_803C5F04.option[row];
    s8 sel2 = lbl_803C5F04.prevOption[row];

    switch (row) {
    case 1:
        for (i = 0; i < 2; i++) {
            lbl_80371C30[task->_14 + 0xC + i].obj->_64 = 0x106;
            if (i == sel) {
                lbl_80371C30[task->_14 + 0xC + i].obj->_68 = 1;
            } else if (row == cur) {
                lbl_80371C30[task->_14 + 0xC + i].obj->_5C = 10 << 16;
                lbl_80371C30[task->_14 + 0xC + i].obj->_68 = 4;
            }
            if (row == cur) {
                if (sel != 0) {
                    getSpaniObj(task, 0x1A)->_5C = 0x19 << 16;
                    getSpaniObj(task, 0x1A)->_68 = 4;
                } else {
                    getSpaniObj(task, 0x1A)->_5C = 5 << 16;
                    getSpaniObj(task, 0x1A)->_68 = 1;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            lbl_80371C30[task->_14 + 0xE + i].obj->_64 = 0x106;
            if ((i == sel) ^ 1) {
                lbl_80371C30[task->_14 + 0xE + i].obj->_68 = 1;
            } else if (row == cur) {
                lbl_80371C30[task->_14 + 0xE + i].obj->_5C = 10 << 16;
                lbl_80371C30[task->_14 + 0xE + i].obj->_68 = 4;
            }
        }
        getSpaniObj(task, 0x20)->_5C = 0;
        getSpaniObj(task, 0x23)->_5C = 10 << 16;
        SlotObjSetLayerCell(task, 0x20, 1, 0xF9, lbl_803C5F04.option[2] ^ 1);
        SlotObjSetLayerCell(task, 0x23, 1, 0xF9, lbl_803C5F04.prevOption[2] ^ 1);
        getSpaniObj(task, 0x20)->_68 = 1;
        getSpaniObj(task, 0x23)->_68 = 4;
        break;
    case 3:
        for (i = 0; i < 5; i++) {
            if (i == sel) {
                lbl_80371C30[task->_14 + 0x10 + i].obj->_64 = 0x108;
                lbl_80371C30[task->_14 + 0x10 + i].obj->_68 = 1;
            } else if (i == sel2 && row == cur) {
                lbl_80371C30[task->_14 + 0x10 + i].obj->_64 = 0x108;
                lbl_80371C30[task->_14 + 0x10 + i].obj->_5C = 10 << 16;
                lbl_80371C30[task->_14 + 0x10 + i].obj->_68 = 4;
            }
        }
        getSpaniObj(task, 0x21)->_5C = 0;
        getSpaniObj(task, 0x24)->_5C = 10 << 16;
        SlotObjSetLayerCell(task, 0x21, 1, 0xF9, lbl_803C5F04.option[3] + 2);
        SlotObjSetLayerCell(task, 0x24, 1, 0xF9, lbl_803C5F04.prevOption[3] + 2);
        getSpaniObj(task, 0x21)->_68 = 1;
        getSpaniObj(task, 0x24)->_68 = 4;
        break;
    case 4:
        for (i = 0; i < 2; i++) {
            lbl_80371C30[task->_14 + 0x15 + i].obj->_64 = 0x106;
            if ((i == sel) ^ 1) {
                lbl_80371C30[task->_14 + 0x15 + i].obj->_68 = 1;
            } else if (row == cur) {
                lbl_80371C30[task->_14 + 0x15 + i].obj->_5C = 10 << 16;
                lbl_80371C30[task->_14 + 0x15 + i].obj->_68 = 4;
            }
        }
        getSpaniObj(task, 0x22)->_5C = 0;
        getSpaniObj(task, 0x25)->_5C = 10 << 16;
        SlotObjSetLayerCell(task, 0x22, 1, 0xF9, lbl_803C5F04.option[4] ^ 1);
        SlotObjSetLayerCell(task, 0x25, 1, 0xF9, lbl_803C5F04.prevOption[4] ^ 1);
        getSpaniObj(task, 0x22)->_68 = 1;
        getSpaniObj(task, 0x25)->_68 = 4;
        break;
    }
}

static inline void resetMenuText(void) {
    s32 i;

    lbl_8034E978._25 = 0;
    lbl_8034E978._24 = 0;
    lbl_8034E978._05 = 0;
    lbl_8034E978._04 = 0;
    for (i = 0; i < 10; i++) {
        lbl_8034E978._0A[i] = -1;
    }
}

// .text:0x80053FE8 size:0x2DC
void ScreenBannerTaskInit(void) {
    SpaniTask* task = lbl_803CC1B8;
    s32 i;

    resetMenuText();
    SlotTaskCreate(task, lbl_800FEB30);
    getSpaniObj(task, 6)->_5C = (lbl_8034E978._03 + lbl_800FEF70[lbl_8034E978._00]._00) << 16;
    getSpaniObj(task, 5)->_5C = lbl_800FEF70[lbl_8034E978._00]._06 << 16;
    SlotObjSetLayerCell(task, 5, 1, 0xEF, lbl_800FEF70[lbl_8034E978._00]._02);
    getSpaniObj(task, 4)->_5C = lbl_800FEF70[lbl_8034E978._00]._04 << 16;
    getSpaniObj(task, 3)->_5C = lbl_800FEF70[lbl_8034E978._00]._06 << 16;
    lbl_8034E978._27 = 1;
    getSpaniObj(task, 7)->_5C = lbl_8034E978._08 << 16;
    getSpaniObj(task, 8)->_5C = lbl_8034E978._09 << 16;
    if (lbl_800FEF70[lbl_8034E978._00].textBegin != 0xFFFF) {
        lbl_8034E978._14 = lbl_800FEF70[lbl_8034E978._00].textEnd - lbl_800FEF70[lbl_8034E978._00].textBegin;
        for (i = 0; i < 10; i++) {
            if (i < lbl_8034E978._14) {
                lbl_8034E978._0A[i] = TextCreateForObject(task, i + 0x16, 0, 0, i + lbl_800FEF70[lbl_8034E978._00].textBegin, 0);
            } else {
                lbl_8034E978._0A[i] = TextCreateForObject(task, i + 0x16, 0, 0, lbl_800FEF70[lbl_8034E978._00].textBegin, 0);
            }
        }
    } else {
        getSpaniObj(task, 9)->_54 &= ~2;
    }
    lbl_8034E978._26 = 0;
    lbl_803CC1B8->func = ScreenBannerTaskUpdate;
}

// .text:0x80053810 size:0x7D8
void ScreenBannerTaskUpdate(void) {
    SpaniTask* task = lbl_803CC1B8;
    s32 i;
    s32 done;

    if (lbl_8034E978._26 != 0 ? TRUE : FALSE) {
        lbl_8034E978._26 = 0;
    } else {
        switch (lbl_8034E978._06) {
        case 0:
            if (lbl_8034E978._04 == 0) {
                lbl_8034E978._04 = 1;
                getSpaniObj(task, 0)->_5C = 0;
            }
            if (lbl_8034E978._05 != 0) {
                getSpaniObj(task, 0)->_68 = 1;
                getSpaniObj(task, 9)->_68 = 4;
                lbl_8034E978._05 = 0;
                lbl_8034E978._24 = 1;
            }
            if (lbl_8034E978._24 == 0) {
                stopAtEnd(task, 0, 0x14);
            } else if (lbl_8034E978._24 != 0) {
                if (isStopAtEnd(task, 0, 0x28) + isStopAtStart(task, 9) == 2) {
                    lbl_8034E978._24 = 0;
                    lbl_8034E978._04 = 0;
                    lbl_8034E978._25 = 1;
                }
            }
            if (lbl_8034E978._01 != lbl_8034E978._00 || lbl_8034E978._02 != lbl_8034E978._03) {
                getSpaniObj(task, 6)->_5C = (lbl_8034E978._03 + lbl_800FEF70[lbl_8034E978._00]._00) << 16;
                SlotObjSetLayerCell(task, 5, 1, 0xEF, lbl_800FEF70[lbl_8034E978._00]._02);
                getSpaniObj(task, 5)->_5C = lbl_800FEF70[lbl_8034E978._00]._06 << 16;
                getSpaniObj(task, 6)->_5C = lbl_800FEF70[lbl_8034E978._00]._04 << 16;
                getSpaniObj(task, 1)->_5C = 0;
                getSpaniObj(task, 2)->_5C = 10 << 16;
                getSpaniObj(task, 1)->_68 = 1;
                getSpaniObj(task, 2)->_68 = 4;
                getSpaniObj(task, 7)->_5C = lbl_8034E978._08 << 16;
                if (lbl_8034E978._27 != 0) {
                    getSpaniObj(task, 8)->_5C = lbl_8034E978._08 << 16;
                    lbl_8034E978._27 = 0;
                } else {
                    getSpaniObj(task, 8)->_5C = lbl_8034E978._09 << 16;
                }
                lbl_8034E978._14 = lbl_800FEF70[lbl_8034E978._00].textEnd - lbl_800FEF70[lbl_8034E978._00].textBegin;
                if (lbl_8034E978._14 == 0) {
                    getSpaniObj(task, 9)->_54 &= ~2;
                }
                for (i = 0; i < 10; i++) {
                    if (i < lbl_8034E978._14) {
                        lbl_80371C30[task->_14 + 0x16 + i].obj->_54 |= 2;
                        if (lbl_8034E978._0A[i] != -1) {
                            TextSetString(lbl_8034E978._0A[i], 0, i + lbl_800FEF70[lbl_8034E978._00].textBegin);
                        } else {
                            lbl_8034E978._0A[i] = TextCreateForObject(task, i + 0x16, 0, 0, i + lbl_800FEF70[lbl_8034E978._00].textBegin, 0);
                        }
                    } else {
                        lbl_80371C30[task->_14 + 0x16 + i].obj->_54 &= ~2;
                    }
                    if (i == 0) {
                        lbl_80371C30[task->_14 + 10 + i].obj->_54 |= 2;
                    }
                    lbl_80371C30[task->_14 + 10 + i].obj->_5C = 0;
                    lbl_80371C30[task->_14 + 10 + i].obj->_68 = 0;
                    if (i != 0) {
                        lbl_80371C30[task->_14 + 10 + i].obj->_5C = 0;
                        lbl_80371C30[task->_14 + 10 + i].obj->_54 &= ~2;
                        lbl_80371C30[task->_14 + 0x16 + i].obj->_5C = 0;
                        lbl_80371C30[task->_14 + 0x16 + i].obj->_54 &= ~2;
                    }
                }
                lbl_8034E978._20 = 0;
                lbl_8034E978._23 = 0;
            }
            ScreenBannerUpdateLines(task);
            break;
        case 1:
            if (lbl_8034E978._07 == 0) {
                getSpaniObj(task, 0)->_68 = 4;
                getSpaniObj(task, 3)->_54 &= ~2;
                lbl_8034E978._07 = 1;
            } else {
                done = isStopAtStart(task, 0);
                if (done == 1) {
                    lbl_8034E978._07 = 0;
                    lbl_8034E978._06 = 0;
                }
            }
            break;
        case 2:
            if (lbl_8034E978._07 == 0) {
                getSpaniObj(task, 0)->_68 = 1;
                getSpaniObj(task, 3)->_54 |= 2;
                lbl_8034E978._07 = 1;
            } else {
                done = isStopAtEnd(task, 0, 0x14);
                if (done == 1) {
                    lbl_8034E978._07 = 0;
                    lbl_8034E978._06 = 0;
                }
            }
            break;
        }
        lbl_8034E978._01 = lbl_8034E978._00;
        lbl_8034E978._02 = lbl_8034E978._03;
        if (lbl_8034E978._25 == 0) {
            return;
        }
    }
    lbl_8034E978._01 = 0;
    lbl_8034E978._00 = 0;
    lbl_8034E978._20 = 0;
    lbl_8034E978._21 = 0;
    lbl_8034E978._22 = 0;
    lbl_8034E978._03 = 0;
    for (i = 0; i < 10; i++) {
        TextClearSlot(lbl_8034E978._0A[i]);
    }
    TextReleaseTaskRefs(task);
    SlotTaskRelease(task);
    fn_800B0A14_removeQueue();
}

// .text:0x800531D0 size:0x640
void ScreenBannerUpdateLines(SpaniTask* task) {
    s32 i;
    s32 len;

    if (lbl_800FEF70[lbl_8034E978._00].textBegin != 0xFFFF) {
        if (lbl_8034E978._20 == 0) {
            for (i = 0; i < lbl_8034E978._14; i++) {
                getTeamObj(task, i, 0x16)->_54 |= 2;
            }
            getSpaniObj(task, 9)->_54 |= 2;
            if ((getSpaniObj(task, 9)->_5C >> 16) == 0xF) {
                if (lbl_8034E978._23 == 0) {
                    len = TextMeasureWidth(lbl_8034E978._0A[0]);
                    for (i = 0; i < 10; i++) {
                        lbl_8034E978._16[i] = 0xFF;
                    }
                    lbl_8034E978._15 = 0;
                    getSpaniObj(task, 10)->_5C = len << 16;
                    getSpaniObj(task, 10)->_68 = 0;
                    getSpaniObj(task, 0x15)->_5C = 0;
                    getSpaniObj(task, 0x15)->_54 |= 2;
                    if (lbl_800FEF70[lbl_8034E978._00]._0E != 0) {
                        getSpaniObj(task, 0x15)->_68 = 1;
                        lbl_8034E978._23 = 1;
                    } else {
                        getSpaniObj(task, 0x15)->_68 = 0;
                    }
                }
                if ((getSpaniObj(task, 0x15)->_5C >> 16) > 0xF && lbl_8034E978._23 != 0) {
                    lbl_8034E978._20 = 1;
                    lbl_8034E978._23 = 0;
                }
            }
        } else if (lbl_8034E978._20 == 1) {
            if ((getSpaniObj(task, 0x15)->_5C >> 16) == 0x73) {
                lbl_8034E978._20 = 2;
                getSpaniObj(task, 10)->_68 = 1;
            }
        } else if (lbl_8034E978._20 == 2) {
            TextMeasureWidth(lbl_8034E978._0A[lbl_8034E978._15]);
            len = TextMeasureWidth(lbl_8034E978._0A[lbl_8034E978._15]);
            if ((lbl_80371C30[task->_14 + 10 + lbl_8034E978._15].obj->_5C >> 16) > len) {
                lbl_8034E978._16[lbl_8034E978._15] = lbl_8034E978._15;
                lbl_8034E978._15++;
                if (lbl_8034E978._15 == lbl_8034E978._14) {
                    lbl_8034E978._15 = 0;
                }
                lbl_80371C30[task->_14 + 10 + lbl_8034E978._15].obj->_54 |= 2;
                lbl_80371C30[task->_14 + 10 + lbl_8034E978._15].obj->_5C = 0;
                lbl_80371C30[task->_14 + 10 + lbl_8034E978._15].obj->_68 = 1;
            }
            for (i = 0; i < 10; i++) {
                if (lbl_8034E978._16[i] != 0xFF) {
                    SpaniObj* obj = lbl_80371C30[task->_14 + 10 + lbl_8034E978._16[i]].obj;
                    if ((obj->_5C >> 16) == 0x500) {
                        obj->_5C = 0;
                        lbl_80371C30[task->_14 + 10 + lbl_8034E978._16[i]].obj->_68 = 0;
                        lbl_80371C30[task->_14 + 10 + lbl_8034E978._16[i]].obj->_54 &= ~2;
                    }
                }
            }
        }
    } else if (lbl_8034E978._20 != 0) {
        s32 j;

        for (j = 0; j < 10; j++) {
            lbl_80371C30[task->_14 + 0x16 + j].obj->_54 &= ~2;
            lbl_80371C30[task->_14 + 10 + j].obj->_5C = 0;
            lbl_80371C30[task->_14 + 10 + j].obj->_68 = 0;
        }
        getSpaniObj(task, 9)->_54 &= ~2;
        getSpaniObj(task, 0x15)->_5C = 0;
        getSpaniObj(task, 0x15)->_68 = 0;
        lbl_8034E978._20 = 0;
    }
}
