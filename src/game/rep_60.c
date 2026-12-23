#include "game/rep_60.h"
#include "static/aram_queue.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/os.h"
#include "game/rep_1C0.h"
#include "game/rep_1D58.h"
#include "game/rep_1E08.h"
#include "game/rep_31A0.h"
#include "static/dvd_work.h"

typedef struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
} UnkLoadParent60;

typedef struct {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ UnkLoadParent60* _0C;
    /* 0x10 */ s16 state;
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ void* data;
} UnkLoadTask60;

typedef struct {
    /* 0x00 */ u32 _00[4];
} UnkAramEntry60; // size: 0x10

extern UnkLoadTask60* gCurrentTask;
extern UnkAramEntry60 lbl_800EFBE8[21];

extern struct {
    /* 0x000 */ u8 _000[0x4];
    /* 0x004 */ void* _004;
} gModelSystem;

extern struct {
    /* 0x00 */ u8 _00[0x6A];
    /* 0x6A */ u8 _6A;
} g_StadiumObjState;

extern struct {
    /* 0x000 */ u8 _000[0x3B0];
    /* 0x3B0 */ u8 _3B0;
} gStadiumFx;

extern struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ u8 _10;
} lbl_3_data_228;

extern void* ARAMTransfer(UnkAramEntry60* entry, int arg1, int arg2, u32 aram);
extern void ModelSelectLightSet(void);
extern void LoadQueueFreeAram(void);
extern void fn_800B0A14_removeQueue(void);

// .text:0x0000065C size:0x278 mapped:0x8063F6F0
void manageLoadingState(void) {
    UnkLoadTask60* task = gCurrentTask;

    switch (task->state) {
    case 0:
        if (gLoadQueue._1CC != 0) {
            if (gDvdSys.transfer.idle != 1) {
                break;
            }
            gModelSystem._004 = task->data = ARAMTransfer(
                &lbl_800EFBE8[g_d_GameSettings.StadiumID * 3 + g_d_GameSettings.miniGameStadiumIndicator], 0, 3,
                (u32)gLoadQueue._1CC);
            OSReport("Sta %d-%d aram:%x -> mem:%x\n", g_d_GameSettings.StadiumID,
                     g_d_GameSettings.miniGameStadiumIndicator, (u32)gLoadQueue._1CC, task->data);
        } else {
            gModelSystem._004 = task->data = ARAMTransfer(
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
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x000004F4 size:0x168 mapped:0x8063F588
void manageStadiumLoading(void) {
    UnkLoadTask60* task = gCurrentTask;

    switch (task->state) {
    case 0:
        ModelSelectLightSet();
        gModelSystem._004 = ARAMTransfer(
            &lbl_800EFBE8[g_d_GameSettings.StadiumID * 3 + g_d_GameSettings.miniGameStadiumIndicator], 0, 0, 0);
        task->state++;
        break;
    case 1:
        if (gDvdSys.transfer.idle == 1) {
            StadiumFileLoad(gModelSystem._004);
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
        fn_800B0A14_removeQueue();
        break;
    }
}
