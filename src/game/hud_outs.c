#include "game/hud_outs.h"
#include "game/hud_state.h"
#include "static/spani_work.h"
#include "static/sound_system.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"

typedef struct HudOutsTask {
    /* 0x00 */ SpaniTask spani;
    /* 0x18 */ u16 _18;
    /* 0x1A */ u8 _1A[0x1C - 0x1A];
    /* 0x1C */ u16 _1C;
} HudOutsTask;

extern void* gCurrentTask;

extern SpaniDesc lbl_3_data_D5B8[4];


// .text:0x000912B4 size:0x188 mapped:0x806D0348
void HudOutsCreate(void) {
    HudOutsTask* task = gCurrentTask;
    s32 i;

    SlotTaskCreate(&task->spani, lbl_3_data_D5B8);
    task->_1C = 9;
    for (i = 1; i < 3; i++) {
        gSlotTable[task->spani._14 + i].obj->_5C = (i - 1) << 16;
    }

    HudOutsRefresh(task);

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        for (i = 0; i < 3; i++) {
            gSlotTable[task->spani._14 + i].obj->_48.y = 56.0f;
        }
    }
    task->_18 = 0;
    ((HudOutsTask*)gCurrentTask)->spani.fn = HudOutsUpdate;
}

// .text:0x000911A8 size:0x10C mapped:0x806D023C
void HudOutsUpdate(void) {
    HudOutsTask* task = gCurrentTask;

    if (gGameScene._96 != 0 || g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
        gGameScene._97 = 0;
        SlotTaskRelease(&task->spani);
        RemoveQueue();
        return;
    }
    task->_18++;
    HudOutsRefresh(task);
}

// .text:0x000910F4 size:0xB4 mapped:0x806D0188
void HudOutsRefresh(HudOutsTask* task) {
    s32 i;
    s32 outs;
    s32 type;

    outs = g_Strikes.outs;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        outs = g_Minigame._190D - g_Minigame._1910;
    }
    for (i = 0; i < 2; i++) {
        type = 3;
        if (task->_1C != outs) {
            if (outs >= i + 1) {
                type = 2;
            }
            SlotObjPatchLayerCell(&task->spani, i + 1, i + 1, 0x107, type);
        }
    }
    task->_1C = outs;
}
