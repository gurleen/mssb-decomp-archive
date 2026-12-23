#define SQRT2_LINKAGE extern
#include "menus/rep_0010.h"
#include "static/team_setup.h"
#include "static/scene.h"
#include "menus/rep_01A0.h"
#include "menus/rep_0200.h"
#include "menus/random.h"
#include "menus/scene.h"
// The weak dolsqrtf2 constants precede the first menu header in .rodata.
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "static/sprt.h"
#include "Dolphin/gx.h"
#include "Dolphin/pad.h"
#include "Dolphin/os.h"
#include "musyx/musyx.h"
#include "static/static_80062578.h"
#include "static/sound_bank.h"
#include "static/dvd_work.h"

// A ring buffer of 32 commands
typedef struct UnkQueue0010 {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u8 state;
    /* 0x15 */ u8 head;
    /* 0x16 */ u8 tail;
    /* 0x17 */ s8 entries[32];
} UnkQueue0010;

typedef struct UnkTask0010 {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0xC - 0x4];
    /* 0x0C */ struct UnkTask0010* _0C;
    /* 0x10 */ s16 _10;
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ u16 _14;
} UnkTask0010;

extern void* lbl_803CC1B8;

extern u32 lbl_2_bss_B644;

u32 lbl_2_data_0[2][SPRT_LAYER_COUNT] = {
    { 0xA40, 0, 0, 0, 0x900, 0x5E60, 0x4DE0, 0x2700, 0, 0, 0, 0, 0, 0x400, 0x8C0, 0x20, 0x6A0 },
    { 0 },
};
u32 lbl_2_data_B8[2] = { 0 };
struct {
    /* 0x0 */ s32 _0;
    /* 0x4 */ void (*_4)(void);
} lbl_2_data_C0 = { 0, MenuDrawSetAlphaTest };
u32 lbl_2_data_C8[4] = { 0x00000000, 0x000046E0, 0x06CF8800, 0x000046E0 };
UnkQueue0010* lbl_2_bss_4[5];
u32 lbl_2_bss_0;

extern void* fn_800B0A5C_insertQueue(void (*callback)(void), s32 priority);
extern void fn_800B0A14_removeQueue(void);
extern void GraphicAddToDrawList(s32 arg0, void* arg1);
extern void ClearModelFrameCallbacks(void);
extern void ModelSystemReset(void);
extern void fn_8004153C(void);
extern void PadSetStickThreshold(s32 arg0, s32 arg1);
extern void* ARAMTransfer(void* entry, void* dst, s32 arg2, u32 aram);
extern BOOL fn_80022A24(u8 stadium, u8 arg1);
extern void LoadQueueFreeAram(void);

// .text:0x00000A14 size:0x5C
void MenusStartPadLatchTasks(void) {
    fn_800B0A5C_insertQueue(MenuPadLatchTask, 0x1000);
    fn_800B0A5C_insertQueue(MenuPadLatchClearTask, 0xF000);
    lbl_803CBBCC->substep = 0;
    lbl_803CBBCC->step = 0;
}

// .text:0x00000978 size:0x9C
void MenusSelectEntryState(void) {
    u8 mode = lbl_80366158._1D;

    fn_800B0A5C_insertQueue(RunMenuState, 0x2000);
    switch (mode) {
    case 0:
        MenuSetState_menus(0x11);
        break;
    case 1:
        MenuSetState_menus(0xE);
        break;
    case 2:
        break;
    case 7:
        MenuSetState_menus(1);
        break;
    case 9:
        MenuSetState_menus(1);
        break;
    }
    lbl_80366158._1D = 1;
}

// .text:0x00000940 size:0x38
void fn_2_940(void) {
    if (lbl_803CBBCC->phase == 5) {
        fn_800B0A14_removeQueue();
    }
}

// .text:0x00000794 size:0x1AC
void MenusMainTask(void) {
    UnkTask0010* task = lbl_803CC1B8;

    switch (lbl_803CBBCC->phase) {
    case 0:
        task->_10 = 0;
        MenusStartPadLatchTasks();
        fn_800B0A5C_insertQueue(fn_2_940, 0x100);
        lbl_803CBBCC->phase++;
        break;
    case 1:
        lbl_803CBBCC->phase = 3;
        break;
    case 3:
        MenusSelectEntryState();
        lbl_803CBBCC->phase = 4;
    case 4:
        if (task->_10 == 0) {
            break;
        }
        lbl_803CBBCC->phase = 5;
    case 5:
        task->_0C->_10 = task->_10;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x00000708 size:0x8C
void MenusEntryTask(void) {
    UnkTask0010* task = lbl_803CC1B8;

    lbl_803CB750 += OSGetTick();
    fn_8004153C();
    PadSetStickThreshold(0x10, 0x1E);
    lbl_803CBBCC->phase = 0;
    task->_14 = 0;
    fn_800B0A5C_insertQueue(MenusMaskRefusedPads, 0x1000);
    ((UnkTask0010*)lbl_803CC1B8)->_00 = MenusBootLoadTask;
}

// .text:0x00000664 size:0xA4
void MenusMaskRefusedPads(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_803C66B0.active[i] == 1 || lbl_8034E9A0.ports[i] == -1) {
            lbl_8034E9A0.pads[i].held = 0;
            lbl_8034E9A0.pads[i].pressed = 0;
            lbl_8034E9A0.pads[i].repeat = 0;
        } else {
            lbl_8034E9A0.pads[i].held = lbl_803C77B8[lbl_8034E9A0.ports[i]].held;
            lbl_8034E9A0.pads[i].pressed = lbl_803C77B8[lbl_8034E9A0.ports[i]].pressed;
            lbl_8034E9A0.pads[i].repeat = lbl_803C77B8[lbl_8034E9A0.ports[i]].repeat;
        }
    }
}

// .text:0x00000554 size:0x110
void MenusBootLoadTask(void) {
    UnkTask0010* task = lbl_803CC1B8;

    switch (task->_14) {
    case 0:
        lbl_2_bss_B644 = OSGetTick();
        QueueSoundFileLoad(2, MenusPushSoundGroup);
        task->_14 = 1;
    case 1:
        if (((UnkTask0010*)lbl_803CC1B8)->_10 == 0) {
            break;
        }
        sndVolume(0x7F, 10, 0xFF);
        task->_14 = 2;
    case 2:
        ARAMTransfer(lbl_2_data_C8, &lbl_8034E9A0, 1, 0);
        task->_14 = 3;
        break;
    case 3:
        if (lbl_803C6CF8.transfer.idle == 1) {
            task->_00 = MenusMainTask;
            lbl_2_bss_4[0] = fn_800B0A5C_insertQueue(MenusLoadQueueTask, 0x8000);
        }
        break;
    }
}

// .text:0x00000510 size:0x44
s8 MenusLoadQueuePop(UnkQueue0010* queue) {
    if (queue->tail == queue->head) {
        return 0;
    }
    queue->tail = (queue->tail + 1) % 32;
    return queue->entries[queue->tail];
}

// .text:0x000004C4 size:0x4C
BOOL MenusLoadQueuePush(UnkQueue0010* queue, s8 command) {
    u8 next = (queue->head + 1) % 32;

    if (next == queue->tail) {
        return FALSE;
    }
    queue->head = next;
    queue->entries[queue->head] = command;
    return TRUE;
}

// .text:0x00000374 size:0x150
void MenusLoadQueueTask(void) {
    UnkQueue0010* queue = lbl_803CC1B8;

    switch (queue->state) {
    case 0:
        queue->state = MenusLoadQueuePop(queue);
        break;
    case 1:
        if (!fn_80022A24(g_d_GameSettings.StadiumID, g_d_GameSettings.miniGameStadiumIndicator)) {
            break;
        }
        if ((queue->state = MenusLoadQueuePop(queue)) != 2) {
            break;
        }
    case 2:
        LoadQueueFreeAram();
        queue->state = MenusLoadQueuePop(queue);
        break;
    }
}

// .text:0x00000328 size:0x4C
void MenusQueueStadiumLoad(void) {
    MenusLoadQueuePush(lbl_2_bss_4[0], 1);
}

// .text:0x000002DC size:0x4C
void MenusQueueFreeAram(void) {
    MenusLoadQueuePush(lbl_2_bss_4[0], 2);
}

// .text:0x000002D8 size:0x4
void fn_2_2D8(void) {}

// .text:0x000001A8 size:0x130
s32 MenuPadButtonToCode(u8 port, u8 kind, u16 mask) {
    u16 buttons = 0;
    s32 result = -1;

    switch (kind) {
    case 0:
        buttons = lbl_803C77B8[port].held;
        break;
    case 1:
        buttons = lbl_803CBBCC->buttons[port];
        break;
    case 2:
        buttons = lbl_803C77B8[port].repeat;
        break;
    }
    buttons &= mask;
    if (kind == 1) {
        lbl_803CBBCC->consumed |= 1 << port;
    }
    if (buttons & PAD_BUTTON_A) {
        result = 4;
    } else if (buttons & PAD_BUTTON_B) {
        result = 5;
    } else if (buttons & PAD_BUTTON_UP) {
        result = 0;
    } else if (buttons & PAD_BUTTON_DOWN) {
        result = 1;
    } else if (buttons & PAD_BUTTON_LEFT) {
        result = 2;
    } else if (buttons & PAD_BUTTON_RIGHT) {
        result = 3;
    } else if (buttons & PAD_TRIGGER_L) {
        result = 6;
    } else if (buttons & PAD_TRIGGER_R) {
        result = 7;
    }
    return result;
}

// .text:0x00000160 size:0x48
void MenuPadLatchTask(void) {
    lbl_803CBBCC->buttons[0] |= lbl_803C77B8[0].pressed;
    lbl_803CBBCC->buttons[1] |= lbl_803C77B8[1].pressed;
    lbl_803CBBCC->consumed = 0;
}

// .text:0x00000110 size:0x50
void MenuPadLatchClearTask(void) {
    u8 i;

    for (i = 0; i < 2; i++) {
        if (lbl_803CBBCC->consumed & (1 << i)) {
            lbl_803CBBCC->buttons[i] = 0;
        }
    }
}

// .text:0x00000088 size:0x88
void _prolog(void) {
    lbl_803CBBCC = &lbl_800E877C;
    lbl_800E877C.step = 0;
    GraphicAddToDrawList(0, &lbl_2_data_C0);
    fn_800B0A5C_insertQueue(MenusEntryTask, 0x8000);
    fn_80062744();
    ClearModelFrameCallbacks();
    fn_80036C88(lbl_2_data_0[0], lbl_2_data_0[1]);
    fn_800B0D28(lbl_2_data_0[1]);
}

// .text:0x00000068 size:0x20
void _epilog(void) {
    ModelSystemReset();
}

// .text:0x0000003C size:0x2C
void fn_2_3C(void) {
    GraphicAddToDrawList(0, &lbl_2_data_C0);
}

// .text:0x00000000 size:0x3C
void MenuDrawSetAlphaTest(void) {
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
}
