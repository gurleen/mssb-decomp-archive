#include "game/stadium_load.h"
#include "static/aram_queue.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/os.h"
#include "game/stadium_render.h"
#include "game/stadium_objects.h"
#include "game/stadium_effects.h"
#include "game/minigame_flow.h"
#include "static/dvd_work.h"
#include "static/load_queue.h"
#include "static/model.h"
#include "static/model_work.h"
#include "static/sound_system.h"
#include "game/effects_state.h"
#include "game/stadium_state.h"

typedef struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
} LoadParentTask60;

typedef struct {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ LoadParentTask60* _0C;
    /* 0x10 */ s16 state;
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ void* data;
} StadiumLoadTask60;

extern StadiumLoadTask60* gCurrentTask;
extern AramFileEntry lbl_800EFBE8[21];

extern struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ u8 _10;
} lbl_3_data_228;

// .text:0x0000065C size:0x278 mapped:0x8063F6F0
void manageLoadingState(void) {
    StadiumLoadTask60* task = gCurrentTask;

    switch (task->state) {
    case 0:
        if (gLoadQueue._1CC != 0) {
            if (gDvdSys.transfer.idle != 1) {
                break;
            }
            gModelSystem._04 = task->data = ARAMTransfer(
                &lbl_800EFBE8[g_d_GameSettings.StadiumID * 3 + g_d_GameSettings.miniGameStadiumIndicator], 0, 3,
                (u32)gLoadQueue._1CC);
            OSReport("Sta %d-%d aram:%x -> mem:%x\n", g_d_GameSettings.StadiumID,
                     g_d_GameSettings.miniGameStadiumIndicator, (u32)gLoadQueue._1CC, task->data);
        } else {
            gModelSystem._04 = task->data = ARAMTransfer(
                &lbl_800EFBE8[g_d_GameSettings.StadiumID * 3 + g_d_GameSettings.miniGameStadiumIndicator], 0, 0, 0);
        }
        task->state = 1;
        break;
    case 1:
        if (gDvdSys.transfer.idle == 1) {
            StadiumFileLoad(task->data);
            task->state = 2;
            LoadQueueFreeAram();
        }
        break;
    case 2:
        switch (StadiumLoadResource(g_d_GameSettings.StadiumID)) {
        case 0:
            break;
        case 1:
            task->state = 3;
            break;
        case -1:
            task->state = 4;
            break;
        }
        break;
    case 3:
        if (g_StadiumObjState._6A == 0) {
            task->state = 4;
        }
        break;
    case 4:
        if (StadiumFxLoadResources()) {
            task->state = 5;
        }
        break;
    case 5:
        if (gStadiumFx._3B0 == 0) {
            task->state = 6;
        }
        break;
    case 6:
        fn_3_BD7D8();
        task->state = 7;
        break;
    case 7:
        if (CameraLoadResources()) {
            task->state = 8;
        }
        break;
    case 8:
        if (gDvdSys.transfer.idle == 1) {
            CameraAllocBuffers();
            task->state = 9;
        }
        break;
    default:
        task->_0C->_10 = 1;
        lbl_3_data_228._10 = 1;
        RemoveQueue();
        break;
    }
}

// .text:0x000004F4 size:0x168 mapped:0x8063F588
void manageStadiumLoading(void) {
    StadiumLoadTask60* task = gCurrentTask;

    switch (task->state) {
    case 0:
        ModelSelectLightSet();
        gModelSystem._04 = ARAMTransfer(
            &lbl_800EFBE8[g_d_GameSettings.StadiumID * 3 + g_d_GameSettings.miniGameStadiumIndicator], 0, 0, 0);
        task->state++;
        break;
    case 1:
        if (gDvdSys.transfer.idle == 1) {
            StadiumFileLoad(gModelSystem._04);
            task->state++;
        }
        break;
    case 2:
        switch (StadiumLoadResource(g_d_GameSettings.StadiumID)) {
        case 0:
            break;
        case 1:
            task->state = 3;
            break;
        case -1:
            task->state = 4;
            break;
        }
        break;
    case 3:
        if (g_StadiumObjState._6A == 0) {
            task->state++;
        }
        break;
    default:
        task->_0C->_10 = 1;
        lbl_3_data_228._10 = 1;
        RemoveQueue();
        break;
    }
}
