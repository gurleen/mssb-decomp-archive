#define SQRT2_LINKAGE extern
#include "menus/menus_main.h"
#include "static/team_setup.h"
#include "static/scene.h"
#include "menus/menu_sound.h"
#include "menus/yd_step.h"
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
#include "static/sound_system.h"
#include "static/graphic.h"
#include "static/model.h"
#include "static/mcard_tasks.h"
#include "static/pad_read.h"
#include "static/load_queue.h"

// A ring buffer of 32 commands
typedef struct MenusLoadQueue {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u8 state;
    /* 0x15 */ u8 head;
    /* 0x16 */ u8 tail;
    /* 0x17 */ s8 entries[32];
} MenusLoadQueue;

typedef struct MenusTask {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0xC - 0x4];
    /* 0x0C */ struct MenusTask* _0C;
    /* 0x10 */ s16 _10;
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ u16 _14;
} MenusTask;

extern void* gCurrentTask;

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
MenusLoadQueue* lbl_2_bss_4[5];
u32 lbl_2_bss_0;


// .text:0x00000A14 size:0x5C
void MenusStartPadLatchTasks(void) {
    InsertQueue(MenuPadLatchTask, 0x1000);
    InsertQueue(MenuPadLatchClearTask, 0xF000);
    gMenuState->substep = 0;
    gMenuState->step = 0;
}

// .text:0x00000978 size:0x9C
void MenusSelectEntryState(void) {
    u8 mode = gSystem._1D;

    InsertQueue(RunMenuState, 0x2000);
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
    gSystem._1D = 1;
}

// .text:0x00000940 size:0x38
void MenusPhaseExitWatchTask(void) {
    if (gMenuState->phase == 5) {
        RemoveQueue();
    }
}

// .text:0x00000794 size:0x1AC
void MenusMainTask(void) {
    MenusTask* task = gCurrentTask;

    switch (gMenuState->phase) {
    case 0:
        task->_10 = 0;
        MenusStartPadLatchTasks();
        InsertQueue(MenusPhaseExitWatchTask, 0x100);
        gMenuState->phase++;
        break;
    case 1:
        gMenuState->phase = 3;
        break;
    case 3:
        MenusSelectEntryState();
        gMenuState->phase = 4;
    case 4:
        if (task->_10 == 0) {
            break;
        }
        gMenuState->phase = 5;
    case 5:
        task->_0C->_10 = task->_10;
        RemoveQueue();
        break;
    }
}

// .text:0x00000708 size:0x8C
void MenusEntryTask(void) {
    MenusTask* task = gCurrentTask;

    lbl_803CB750 += OSGetTick();
    InitSaveFileSizes();
    PadSetStickThreshold(0x10, 0x1E);
    gMenuState->phase = 0;
    task->_14 = 0;
    InsertQueue(MenusMaskRefusedPads, 0x1000);
    ((MenusTask*)gCurrentTask)->_00 = MenusBootLoadTask;
}

// .text:0x00000664 size:0xA4
void MenusMaskRefusedPads(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gPadStep.active[i] == 1 || gGameSetup.ports[i] == -1) {
            gGameSetup.pads[i].held = 0;
            gGameSetup.pads[i].pressed = 0;
            gGameSetup.pads[i].repeat = 0;
        } else {
            gGameSetup.pads[i].held = gPadStates[gGameSetup.ports[i]].held;
            gGameSetup.pads[i].pressed = gPadStates[gGameSetup.ports[i]].pressed;
            gGameSetup.pads[i].repeat = gPadStates[gGameSetup.ports[i]].repeat;
        }
    }
}

// .text:0x00000554 size:0x110
void MenusBootLoadTask(void) {
    MenusTask* task = gCurrentTask;

    switch (task->_14) {
    case 0:
        lbl_2_bss_B644 = OSGetTick();
        QueueSoundFileLoad(2, MenusPushSoundGroup);
        task->_14 = 1;
    case 1:
        if (((MenusTask*)gCurrentTask)->_10 == 0) {
            break;
        }
        sndVolume(0x7F, 10, 0xFF);
        task->_14 = 2;
    case 2:
        ARAMTransfer(lbl_2_data_C8, &gGameSetup, 1, 0);
        task->_14 = 3;
        break;
    case 3:
        if (gDvdSys.transfer.idle == 1) {
            task->_00 = MenusMainTask;
            lbl_2_bss_4[0] = InsertQueue(MenusLoadQueueTask, 0x8000);
        }
        break;
    }
}

// .text:0x00000510 size:0x44
s8 MenusLoadQueuePop(MenusLoadQueue* queue) {
    if (queue->tail == queue->head) {
        return 0;
    }
    queue->tail = (queue->tail + 1) % 32;
    return queue->entries[queue->tail];
}

// .text:0x000004C4 size:0x4C
BOOL MenusLoadQueuePush(MenusLoadQueue* queue, s8 command) {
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
    MenusLoadQueue* queue = gCurrentTask;

    switch (queue->state) {
    case 0:
        queue->state = MenusLoadQueuePop(queue);
        break;
    case 1:
        if (!LoadQueueStadiumAram(g_d_GameSettings.StadiumID, g_d_GameSettings.miniGameStadiumIndicator)) {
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
        buttons = gPadStates[port].held;
        break;
    case 1:
        buttons = gMenuState->buttons[port];
        break;
    case 2:
        buttons = gPadStates[port].repeat;
        break;
    }
    buttons &= mask;
    if (kind == 1) {
        gMenuState->consumed |= 1 << port;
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
    gMenuState->buttons[0] |= gPadStates[0].pressed;
    gMenuState->buttons[1] |= gPadStates[1].pressed;
    gMenuState->consumed = 0;
}

// .text:0x00000110 size:0x50
void MenuPadLatchClearTask(void) {
    u8 i;

    for (i = 0; i < 2; i++) {
        if (gMenuState->consumed & (1 << i)) {
            gMenuState->buttons[i] = 0;
        }
    }
}

// .text:0x00000088 size:0x88
void _prolog(void) {
    gMenuState = &lbl_800E877C;
    lbl_800E877C.step = 0;
    GraphicAddToDrawList(0, &lbl_2_data_C0);
    InsertQueue(MenusEntryTask, 0x8000);
    ResetPadLockCounts();
    ClearModelFrameCallbacks();
    SprtFitLayerSizes(lbl_2_data_0[0], lbl_2_data_0[1]);
    SprtSetLayerSizes(lbl_2_data_0[1]);
}

// .text:0x00000068 size:0x20
void _epilog(void) {
    ModelSystemReset();
}

// .text:0x0000003C size:0x2C
void MenuDrawQueueAlphaTest(void) {
    GraphicAddToDrawList(0, &lbl_2_data_C0);
}

// .text:0x00000000 size:0x3C
void MenuDrawSetAlphaTest(void) {
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
}
