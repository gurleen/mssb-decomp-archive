#include "challenge/sprite_anim_test.h"
#include "challenge/work.h"
#include "static/text_state.h"
#include "static/scene.h"
#include "static/heap.h"
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "static/spani_desc.h"
#include "static/spani_enums.h"
#include "Dolphin/pad.h"
#include "static/task.h"

typedef struct Task0250 {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0xC - 0x4];
    /* 0x0C */ struct Task0250* _0C;
    /* 0x10 */ s16 _10;
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ u16 _14;
    /* 0x16 */ u8 _16[0x18 - 0x16];
    /* 0x18 */ u16 _18;
    /* 0x1A */ u8 _1A;
} Task0250;

typedef struct AramEntry0250 {
    /* 0x0 */ u32 _0[4];
} AramEntry0250; // size: 0x10

typedef struct Sprite0250 {
    /* 0x00 */ u8 _00[0x48];
    /* 0x48 */ f32 _48;
    /* 0x4C */ f32 _4C;
    /* 0x50 */ u8 _50[0x5C - 0x50];
    /* 0x5C */ s32 _5C;
    /* 0x60 */ u8 _60[0x64 - 0x60];
    /* 0x64 */ s16 _64;
    /* 0x66 */ u8 _66;
} Sprite0250;

typedef struct SpriteSize0250 {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ s16 _14;
    /* 0x16 */ s16 _16;
} SpriteSize0250;

extern void* gCurrentTask;

extern struct {
    /* 0x00 */ Sprite0250* _00;
    /* 0x04 */ u8 _04[0x8 - 0x4];
} gSlotTable[];

extern struct {
    /* 0x00 */ u8 _00[0x69];
    /* 0x69 */ u8 _69;
    /* 0x6A */ u8 _6A[0xC0 - 0x6A];
} gSlotRecs[];

extern void SlotTaskRelease(Task0250* task);
extern void SlotTaskCreate(Task0250* task, SpaniDesc* desc);
extern s32 SpaniLoad(AramEntry0250* entry, u8 arg1);
extern void SpaniUnregisterAll(void);
extern void SpaniUnregister(s32 id);
extern void SlotRecFree(s32 id);
extern void SlotRecClampFrame(s32 arg0, s32 id);
extern SpriteSize0250* SpaniFindKey(u8 id, s32 arg1, u16 arg2, s16 arg3);
extern void SpaniSetKeyValue(u8 id, s32 arg1, u16 arg2, s32 arg3);
extern u16 SpaniKeyAtFrame(u8 id, s32 arg1, s32 arg2);

// .data
struct {
    /* 0x00 */ s32 _00[8];
    /* 0x20 */ char _20[5][0x20];
} lbl_1_data_AB0 = {
    { 0x00030000 },
    { " 2D   VIEWER", "MOVIE VIEWER", "TEST MOVIE 0", "TEST MOVIE 1", "TEST MOVIE 2" },
};

AramEntry0250 lbl_1_data_B70 = { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 };

u32 lbl_1_data_B80 = 0x10000;
static s32 lbl_1_data_B84 = 3000;

SpaniDesc lbl_1_data_B88[2] = {
    { SPANI_DESC_KIND_SPRITE, 0, 0.0f, 0.0f, { 0xFF, 0xFF, 0xFF, 0xFF }, SPANI_PLAY_MODE_FORWARD, 5, 0xFF, 0, { 0 }, 0.0f, 0, 1, 0 },
    { SPANI_DESC_KIND_END },
};

static SpaniDesc lbl_1_data_BC8[5] = {
    { SPANI_DESC_KIND_SPRITE, 0, 0.0f, 0.0f, { 0xFF, 0xFF, 0xFF, 0xFF }, SPANI_PLAY_MODE_FORWARD, 5, 0xFF, 0, { 0 }, 0.0f, 0, 1, 0 },
    { SPANI_DESC_KIND_SPRITE, 0, 0.0f, 0.0f, { 0xFF, 0xFF, 0xFF, 0xFF }, SPANI_PLAY_MODE_FORWARD, 5, 0xFF, 0, { 0 }, 0.0f, 0, 1, 0 },
    { SPANI_DESC_KIND_SPRITE, 0, 0.0f, 0.0f, { 0xFF, 0xFF, 0xFF, 0xFF }, SPANI_PLAY_MODE_FORWARD, 5, 0xFF, 0, { 0 }, 0.0f, 0, 1, 0 },
    { SPANI_DESC_KIND_SPRITE, 2, 0.0f, 0.0f, { 0xFF, 0xFF, 0xFF, 0xFF }, SPANI_PLAY_MODE_FORWARD, 5, 0xFF, 0, { 0 }, 0.0f, 0, 1, 0 },
    { SPANI_DESC_KIND_END },
};

static SpaniDesc lbl_1_data_C68[3] = {
    { SPANI_DESC_KIND_SPRITE, 5, 0.0f, 0.0f, { 0xFF, 0xFF, 0xFF, 0xFF }, SPANI_PLAY_MODE_FORWARD, 5, 0xFF, 0, { 0 }, 0.0f, 0, 1, 0 },
    { SPANI_DESC_KIND_SPRITE, 4, 0.0f, 0.0f, { 0xFF, 0xFF, 0xFF, 0xFF }, SPANI_PLAY_MODE_FORWARD, 5, 0xFF, 0, { 0 }, 0.0f, 0, 1, 0 },
    { SPANI_DESC_KIND_END },
};

SpaniDesc lbl_1_data_CC8[3] = {
    { SPANI_DESC_KIND_SPRITE, 8, 0.0f, 0.0f, { 0xFF, 0xFF, 0xFF, 0xFF }, SPANI_PLAY_MODE_FORWARD, 5, 0xFF, 10, { 0 }, 0.0f, 0, 1, 0 },
    { SPANI_DESC_KIND_SPRITE, 9, 0.0f, 0.0f, { 0xFF, 0xFF, 0xFF, 0xFF }, SPANI_PLAY_MODE_FORWARD, 5, 0xFF, 10, { 0 }, 0.0f, 0, 1, 0 },
    { SPANI_DESC_KIND_END },
};

char lbl_1_data_D28[12][0x20] = {
    "TEX_TEST1", "TEX_TEST2", "TEX_TEST3", "TEX_TEST4", "TEX_TEST5", "TEX_TEST6",
    "TEX_TEST7", "TEX_TEST8", "TEX_TEST9", "TEX_TEST10", "TEX_TEST11", "GAME_TD",
};

static u8 lbl_1_data_EA8[0x64] = {
    0x00, 0x03, 0x0D, 0x0E, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x2E, 0x00, 0x00, 0x00, 0x4C,
    0x83, 0xA4, 0x89, 0x46, 0x40, 0x02, 0x83, 0x26, 0x85, 0x98, 0x40, 0x02, 0x00, 0x7C, 0x00, 0x4D,
    0x00, 0x8A, 0x00, 0x3E, 0x00, 0x90, 0x40, 0x02, 0x82, 0x59, 0x8C, 0xC5, 0x40, 0x00, 0x00, 0x27,
    0x00, 0x36, 0x00, 0x24, 0x00, 0x27, 0x00, 0x24, 0x00, 0x36, 0x00, 0x27, 0x00, 0x36, 0x00, 0x24,
    0x00, 0x29, 0x00, 0x24, 0x00, 0x27, 0x00, 0x36, 0x00, 0x29, 0x40, 0x00, 0x00, 0x2A, 0x00, 0x27,
    0x00, 0x36, 0x00, 0x2A, 0x00, 0x29, 0x00, 0x36, 0x00, 0x2B, 0x00, 0x29, 0x00, 0x36, 0x00, 0x36,
    0x00, 0x2B, 0x40, 0x00,
};

static AramEntry0250 lbl_1_data_F0C[11] = {
    { 0x0000040B, 0x4005BDE4, 0x0EAB5000, 0x000161A0 },
    { 0x0000040B, 0x40002BDC, 0x0EACB800, 0x00001430 },
    { 0x0000040B, 0x40004E98, 0x0EACD000, 0x00001E18 },
    { 0x0000040B, 0x40011910, 0x0EACF000, 0x00006C30 },
    { 0x0000040B, 0x40006038, 0x0EAD6000, 0x0000338C },
    { 0x0000040B, 0x40006044, 0x0EAD9800, 0x00003390 },
    { 0x0000040B, 0x40004380, 0x0EADD000, 0x000018DC },
    { 0x0000040B, 0x4000124C, 0x0EADF000, 0x00000488 },
    { 0x0000040B, 0x40000478, 0x0EADF800, 0x00000208 },
    { 0x0000040B, 0x40002E6C, 0x0EAE0000, 0x00001510 },
    { 0x0000040B, 0x4000785C, 0x0EAE1800, 0x000023A8 },
};

u8 lbl_1_data_FBC[2] = { 1, 0 };
static u16 lbl_1_data_FBE = 3;

// .bss
static u8 lbl_1_bss_2FD0;
static Task0250* lbl_1_bss_2FCC;
static u8* lbl_1_bss_2FC8;
static s32 lbl_1_bss_2FC4;
static u16 lbl_1_bss_2FC0;
static s32 lbl_1_bss_2FBC;
static u16 lbl_1_bss_2FBA;
static u8 lbl_1_bss_2FB9;
static u8 lbl_1_bss_2FB8;
static s32 lbl_1_bss_2FB4;
static u16 lbl_1_bss_2FB2;
static u8 lbl_1_bss_2FB1;
static u8 lbl_1_bss_2FB0;
static u8 lbl_1_bss_2FAF;
static u8 lbl_1_bss_2FAE;
static u16 lbl_1_bss_2FAC;
static s8 lbl_1_bss_2FAA;
static u16 lbl_1_bss_2FA8;

// .text:0x00009AB0 size:0x3F0
void SpaniBankPageTest(void) {
    Task0250* task = gCurrentTask;

    switch (task->_10) {
    case 0:
        FixupOffsetTable((RelocTable*)lbl_1_data_EA8);
        lbl_1_bss_2FC8 = lbl_1_data_EA8 + 4;
        ResetChallengeFlags();
        task->_1A = 0;
        lbl_1_bss_2FC4 = 0;
        lbl_1_bss_2FAA = 0;
        lbl_1_bss_2FAF = 0;
        lbl_1_bss_2FB1 = 1;
        lbl_1_bss_2FD0 = 0;
        ((Task0250*)gCurrentTask)->_10 = 1;
        break;
    case 1:
        if (lbl_1_bss_2FC4 > 11) {
            ((Task0250*)gCurrentTask)->_10 = 2;
        } else if (SpaniLoad(&lbl_1_data_F0C[lbl_1_bss_2FC4], lbl_1_bss_2FC4) != 0) {
            lbl_1_bss_2FC4++;
        }
        break;
    case 2:
        SpaniBankPageTestInput();
        switch (lbl_1_bss_2FAA) {
        case 0:
            if (lbl_1_bss_2FD0 == 0) {
                lbl_1_bss_2FD0 = 1;
                break;
            }
            if (lbl_1_bss_2FAF == 1) {
                if (--lbl_1_data_B84 < 0) {
                    lbl_1_data_B84 = 3000;
                }
                if (lbl_1_data_B84 % 10 == 0) {
                    SpaniTestShowCount(lbl_1_data_B84);
                }
            }
            lbl_1_bss_2FD0 = 2;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (lbl_1_bss_2FD0 == 0) {
                lbl_1_bss_2FD0 = 1;
                break;
            }
            if (lbl_1_bss_2FD0 == 1) {
                SpaniTestStartPageSprite();
            }
            lbl_1_bss_2FD0 = 2;
            break;
        case 11:
            if (lbl_1_bss_2FD0 == 0) {
                lbl_1_bss_2FD0 = 1;
                break;
            }
            lbl_1_bss_2FD0 = 2;
            break;
        case 10:
            if (lbl_1_bss_2FD0 == 0) {
                lbl_1_bss_2FD0 = 1;
                break;
            }
            if (lbl_1_bss_2FD0 == 1) {
                if (lbl_1_bss_2FAF == 1 || lbl_1_bss_2FAF == 3) {
                    SpaniTestStartPage10Sprite();
                } else {
                    SpaniTestStartPage10Sprite();
                }
            }
            lbl_1_bss_2FD0 = 2;
            break;
        }
        break;
    }
}

// .text:0x000097E4 size:0x2CC
void SpaniBankPageTestInput(void) {
    Task0250* task = gCurrentTask;

    switch (gPadStates[0].repeat) {
    case PAD_BUTTON_A:
        lbl_1_bss_2FB0 = 0;
        lbl_1_bss_2FB1 = 0;
        lbl_1_bss_2FD0 = 0;
        if (++lbl_1_bss_2FAF == 3) {
            lbl_1_bss_2FAF = 0;
        }
        if (lbl_1_bss_2FAA != 11) {
            SlotTaskRelease(lbl_1_bss_2FCC);
        }
        lbl_1_bss_2FAE = 0;
        break;
    case PAD_BUTTON_B:
        SlotTaskRelease(lbl_1_bss_2FCC);
        SpaniUnregisterAll();
        HeapSetLow(gSystem.moduleHeapLo);
        task->_0C->_10 = 1;
        break;
    case PAD_BUTTON_Y:
        lbl_1_data_FBC[0] = 1;
        break;
    case PAD_BUTTON_X:
        lbl_1_data_FBC[0] = 0;
        break;
    case PAD_TRIGGER_R:
        lbl_1_data_B80 = 0;
        break;
    case PAD_BUTTON_START:
        lbl_1_data_B80 = 0x10000;
        break;
    case PAD_BUTTON_UP:
        if (task->_1A != 0) {
            task->_1A--;
        } else {
            task->_1A = 1;
        }
        break;
    case PAD_BUTTON_DOWN:
        task->_1A++;
        if (task->_1A == 2) {
            task->_1A = 0;
        }
        break;
    case PAD_BUTTON_LEFT:
        switch (task->_1A) {
        case 0:
            lbl_1_bss_2FB8 = 0;
            lbl_1_bss_2FAA++;
            if (lbl_1_bss_2FAA >= 12) {
                lbl_1_bss_2FAA = 0;
            }
            break;
        case 1:
            lbl_1_data_B80 += 1000;
            if (lbl_1_data_B80 > 0x70000) {
                lbl_1_data_B80 = 0x70000;
            }
            break;
        }
        lbl_1_bss_2FD0 = 0;
        break;
    case PAD_BUTTON_RIGHT:
        switch (task->_1A) {
        case 0:
            lbl_1_bss_2FB8 = 0;
            lbl_1_bss_2FAA--;
            if (lbl_1_bss_2FAA < 0) {
                lbl_1_bss_2FAA = 11;
            }
            break;
        case 1:
            lbl_1_data_B80 -= 1000;
            if (lbl_1_data_B80 >= (u32)-1000) {
                lbl_1_data_B80 = 0;
            }
            break;
        }
        lbl_1_bss_2FD0 = 0;
        break;
    case PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT:
    case PAD_TRIGGER_Z:
    case PAD_TRIGGER_L:
        break;
    }
}

// .text:0x000097B8 size:0x2C
void SpaniTestStartPageSprite(void) {
    InsertQueue(SpaniTestPageSpriteTask, 2);
}

// .text:0x0000973C size:0x7C
void SpaniTestPageSpriteTask(void) {
    Task0250* task = gCurrentTask;

    SlotTaskCreate(task, lbl_1_data_B88);
    gSlotTable[task->_14]._00->_66 = lbl_1_bss_2FAA;
    task->_18 = 0;
    ((Task0250*)gCurrentTask)->_00 = SpaniTestPageSpriteWait;
}

// .text:0x000096D4 size:0x68
void SpaniTestPageSpriteWait(void) {
    Task0250* task = gCurrentTask;
    task->_18++;
    if ((gPadStates[0].pressed & PAD_BUTTON_LEFT) || (gPadStates[0].pressed & PAD_BUTTON_RIGHT)) {
        SlotTaskRelease(task);
        RemoveQueue();
    }
    lbl_1_bss_2FB9 = lbl_1_bss_2FAA;
}

// .text:0x000096D0 size:0x4
void fn_1_96D0(void) {
}

// .text:0x000096A4 size:0x2C
void SpaniTestStartCounter(void) {
    InsertQueue(SpaniTestCounterTask, 2);
}

// .text:0x00009380 size:0x324
void SpaniTestCounterTask(void) {
    Task0250* task = gCurrentTask;
    u8 id = lbl_1_data_BC8[0]._14;
    SpriteSize0250* size;
    s32 n;
    u16 frame;

    lbl_1_bss_2FCC = task;
    if (lbl_1_bss_2FAF == 0) {
        SlotTaskCreate(task, lbl_1_data_BC8);
        frame = SpaniKeyAtFrame(id, 1, 4);
        SpaniSetKeyValue(id, 0, frame, 2);
        SpaniSetKeyValue(id, 1, 0x11, 3);
    } else if (lbl_1_bss_2FAF == 1) {
        SlotTaskCreate(task, lbl_1_data_BC8);
        n = lbl_1_data_B84;
        gSlotTable[lbl_1_bss_2FCC->_14]._00->_5C = 0x80000;
        SpaniSetKeyValue(id, 0, n / 1000 + 10, 4);
        n %= 1000;
        gSlotTable[lbl_1_bss_2FCC->_14 + 1]._00->_5C = 0xC0000;
        SpaniSetKeyValue(id, 1, n / 100 + 10, 5);
        n %= 100;
        gSlotTable[lbl_1_bss_2FCC->_14 + 2]._00->_5C = 0x100000;
        SpaniSetKeyValue(id, 2, n / 10 + 10, 6);
    } else {
        SlotTaskCreate(task, lbl_1_data_C68);
        size = SpaniFindKey(lbl_1_data_C68[0]._14, 1, lbl_1_bss_2FC0, -1);
        gSlotTable[task->_14]._00->_48 = size->_14 / 2;
        gSlotTable[task->_14]._00->_4C = size->_16 / 2;
        SlotRecFree(1);
        SpaniSetKeyValue(lbl_1_data_C68[0]._14, 0, lbl_1_data_FBE, 1);
        if (++lbl_1_bss_2FC0 > 7) {
            lbl_1_bss_2FC0 = 0;
        }
        if (++lbl_1_data_FBE > 9) {
            lbl_1_data_FBE = 0;
        }
    }
    task->_18 = 0;
    ((Task0250*)gCurrentTask)->_00 = SpaniTestCounterUpdate;
}

// .text:0x00009290 size:0xF0
void SpaniTestCounterUpdate(void) {
    Task0250* task = gCurrentTask;

    task->_18++;
    if (lbl_1_bss_2FAF == 0) {
        SlotRecClampFrame(3, 0);
        SlotRecClampFrame(7, 1);
        SlotRecFree(2);
    } else if (lbl_1_bss_2FAF == 1) {
        SlotRecClampFrame(11, 0);
        SlotRecClampFrame(15, 1);
        SlotRecClampFrame(19, 2);
    } else {
        SlotRecFree(2);
        SlotRecFree(3);
    }
    if (lbl_1_bss_2FB9 != lbl_1_bss_2FAA) {
        SlotTaskRelease(task);
        RemoveQueue();
    }
    if (gPadStates[0].pressed & PAD_BUTTON_B) {
        RemoveQueue();
    }
}

// .text:0x000090E4 size:0x1AC
void SpaniTestShowCount(s32 n) {
    SlotTaskRelease(lbl_1_bss_2FCC);
    SlotTaskCreate(lbl_1_bss_2FCC, lbl_1_data_BC8);
    gSlotTable[lbl_1_bss_2FCC->_14]._00->_5C = 0x80000;
    SpaniSetKeyValue(lbl_1_data_BC8[0]._14, 0, n / 1000 + 10, 4);
    n %= 1000;
    gSlotTable[lbl_1_bss_2FCC->_14 + 1]._00->_5C = 0xC0000;
    SpaniSetKeyValue(lbl_1_data_BC8[0]._14, 1, n / 100 + 10, 5);
    n %= 100;
    gSlotTable[lbl_1_bss_2FCC->_14 + 2]._00->_5C = 0x100000;
    SpaniSetKeyValue(lbl_1_data_BC8[0]._14, 2, n / 10 + 10, 6);
}

// .text:0x000090B8 size:0x2C
void SpaniTestStartPage10Sprite(void) {
    InsertQueue(SpaniTestPage10SpriteTask, 2);
}

// .text:0x00008F34 size:0x184
void SpaniTestPage10SpriteTask(void) {
    Task0250* task = gCurrentTask;
    SpriteSize0250* size;

    if (gPadStates[0].pressed & PAD_BUTTON_B) {
        SlotTaskRelease(lbl_1_bss_2FCC);
        RemoveQueue();
        return;
    }
    lbl_1_bss_2FCC = task;
    SlotTaskCreate(task, lbl_1_data_CC8);
    if (lbl_1_bss_2FAF == 1 || lbl_1_bss_2FAF == 3) {
        size = SpaniFindKey(lbl_1_data_CC8[0]._14, 1, lbl_1_bss_2FAC, lbl_1_bss_2FAC + 2);
        gSlotTable[task->_14]._00->_48 = size->_14;
        gSlotTable[task->_14]._00->_4C = size->_16;
        SlotRecFree(1);
        if (++lbl_1_bss_2FAC > 3) {
            lbl_1_bss_2FAC = 0;
        }
    } else {
        gSlotTable[task->_14]._00->_64 = 7;
        SlotRecFree(1);
        SlotRecFree(2);
        SlotRecFree(3);
    }
    ((Task0250*)gCurrentTask)->_00 = SpaniTestPage10SpriteUpdate;
}

// .text:0x00008DBC size:0x178
void SpaniTestPage10SpriteUpdate(void) {
    Task0250* task = gCurrentTask;

    task->_18++;
    if (lbl_1_bss_2FAF == 1 || lbl_1_bss_2FAF == 3) {
        if (gSlotRecs[0]._69 == 1) {
            if (lbl_1_bss_2FAE == 0) {
                RemoveQueue();
                lbl_1_bss_2FAE = 1;
                return;
            }
            SpaniTestApplyNextKeySize();
        }
        SlotRecFree(2);
        SlotRecFree(3);
    }
    if ((gPadStates[0].pressed & PAD_BUTTON_LEFT) || (gPadStates[0].pressed & PAD_BUTTON_RIGHT)) {
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x00008CD4 size:0xE8
void SpaniTestApplyNextKeySize(void) {
    SpriteSize0250* size = SpaniFindKey(lbl_1_data_CC8[0]._14, 1, lbl_1_bss_2FAC, lbl_1_bss_2FAC + 2);

    gSlotTable[lbl_1_bss_2FCC->_14]._00->_48 = size->_14;
    gSlotTable[lbl_1_bss_2FCC->_14]._00->_4C = size->_16;
    SlotRecFree(1);
    if (++lbl_1_bss_2FAC > 3) {
        lbl_1_bss_2FAC = 0;
    }
}

// .text:0x00008C9C size:0x38
void ResetChallengeFlags(void) {
    s32 i;

    lbl_1_common_bss_47698._00 = 0;
    i = 10;
    do {
        lbl_1_common_bss_47698._02[i] = 0;
    } while (--i != 0);
    lbl_1_common_bss_47698._0C = 0;
}

// .text:0x00008B90 size:0x10C
void SpaniTestMenu(void) {
    switch (lbl_1_common_bss_47674._00) {
    case 0:
        lbl_1_common_bss_47674._00++;
        break;
    case 1:
        SpaniTestMenuInput();
        break;
    }
}

// .text:0x00008B8C size:0x4
void fn_1_8B8C(void) {
}

// .text:0x00008A90 size:0xFC
void SpaniTestMenuInput(void) {
    Task0250* task = gCurrentTask;

    if (gPadStates[0].pressed & PAD_BUTTON_UP) {
        if (--lbl_1_common_bss_47674._04 < 0) {
            lbl_1_common_bss_47674._04 = 1;
        }
    } else if (gPadStates[0].pressed & PAD_BUTTON_DOWN) {
        if (++lbl_1_common_bss_47674._04 == 2) {
            lbl_1_common_bss_47674._04 = 0;
        }
    } else if (gPadStates[0].pressed & PAD_BUTTON_A) {
        if (lbl_1_common_bss_47674._04 == 0) {
            task->_00 = SpaniBankPageTest;
        } else {
            task->_00 = SpaniBankTest;
        }
    } else if (gPadStates[0].pressed & PAD_BUTTON_B) {
        lbl_1_common_bss_47674._00 = 0;
        SpaniUnregister(6);
        task->_0C->_10 = 1;
    }
}

// .text:0x000088D0 size:0x1C0
void SpaniBankTest(void) {
    switch (lbl_1_common_bss_47674._0C) {
    case 0:
        if (SpaniLoad(&lbl_1_data_B70, 6) != 0) {
            lbl_1_common_bss_47674._0D = 0;
            lbl_1_common_bss_47674._10 = 3;
            lbl_1_common_bss_47674._0C++;
        }
        break;
    case 1:
        SpaniBankTestInput();
        break;
    }
}

// .text:0x000088CC size:0x4
void fn_1_88CC(void) {
}

// .text:0x00008770 size:0x15C
void SpaniBankTestInput(void) {
    if (gPadStates[0].pressed & PAD_BUTTON_UP) {
        if (--lbl_1_common_bss_47674._08 < 0) {
            lbl_1_common_bss_47674._08 = 2;
        }
    } else if (gPadStates[0].pressed & PAD_BUTTON_DOWN) {
        if (++lbl_1_common_bss_47674._08 == 3) {
            lbl_1_common_bss_47674._08 = 0;
        }
    } else if (gPadStates[0].pressed & PAD_BUTTON_A) {
        if (lbl_1_common_bss_47674._0E == 0) {
            lbl_1_common_bss_47674._0D = 1;
            lbl_1_common_bss_47674._0E = 1;
        } else {
            lbl_1_common_bss_47674._0D = 2;
        }
        SpaniBankTestApplyChoice();
    } else if (gPadStates[0].pressed & PAD_BUTTON_B) {
        lbl_1_common_bss_47674._0C = 0;
        ((Task0250*)gCurrentTask)->_00 = SpaniTestMenu;
    }
}

// .text:0x000086E4 size:0x8C
void SpaniBankTestApplyChoice(void) {
    if (lbl_1_common_bss_47674._0D == 0) {
        return;
    }
    switch (lbl_1_common_bss_47674._08) {
    case 0:
        if (lbl_1_common_bss_47674._0F == lbl_1_common_bss_47674._10) {
            return;
        }
        lbl_1_common_bss_47674._10 = lbl_1_common_bss_47674._0F;
        lbl_1_common_bss_47674._0F = 0;
        break;
    case 1:
        lbl_1_common_bss_47674._10 = lbl_1_common_bss_47674._0F;
        lbl_1_common_bss_47674._0F = 1;
        break;
    case 2:
        lbl_1_common_bss_47674._10 = lbl_1_common_bss_47674._0F;
        lbl_1_common_bss_47674._0F = 2;
        break;
    }
    lbl_1_common_bss_47674._0D = 0;
}

// .text:0x000086BC size:0x28
void SpaniBankTestSpriteStart(void) {
    ((Task0250*)gCurrentTask)->_18 = 0;
    ((Task0250*)gCurrentTask)->_00 = SpaniBankTestSpriteUpdate;
}

// .text:0x00008624 size:0x98
void SpaniBankTestSpriteUpdate(void) {
    Task0250* task = gCurrentTask;

    if (gPadStates[0].pressed & PAD_BUTTON_A) {
        gSlotTable[task->_14]._00->_5C = 0;
        task->_18 = 0;
    }
    if (lbl_1_common_bss_47674._0F != 0 || lbl_1_common_bss_47674._0C == 0) {
        SlotTaskRelease(task);
        RemoveQueue();
    }
    task->_18++;
}
