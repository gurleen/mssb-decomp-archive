#include "challenge/movie_test.h"
#include "static/scene.h"
#include "static/heap.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/pad.h"
#include "string.h"
#include "static/objinit.h"
#include "static/movie.h"
#include "static/task_queue.h"
#include "static/lzss_reader.h"

typedef struct Task7BA0Parent {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ u16 _10;
} Task7BA0Parent;

typedef struct Task7BA0 {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0xC - 0x4];
    /* 0x0C */ Task7BA0Parent* _0C;
    /* 0x10 */ u8 _10[0x14 - 0x10];
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
} Task7BA0;

typedef struct Work7BA0 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ void* _04;
    /* 0x08 */ void* _08;
    /* 0x0C */ void* _0C;
} Work7BA0; // size: 0x10



AssetLoadInstructions lbl_1_data_112D8[2] = {
    { 0x00000000, 0, 0, 0x05233458, 0x00012000, 0x05233458 },
    { 0 },
};
s32 lbl_1_data_112F8[2] = { 0 };

Work7BA0 lbl_1_bss_47058;

// .text:0x238 size:0x60
void MovieTestEnter(void) {
    Task7BA0* task = (Task7BA0*)gCurrentTask;

    HeapSetLow(gSystem.moduleHeapLo);
    task->_14 = 0;
    task->_15 = 0;
    ((Task7BA0*)gCurrentTask)->_00 = MovieTestMenu;
}

// .text:0x1B4 size:0x84
void MovieTestMenu(void) {
    Task7BA0* task = (Task7BA0*)gCurrentTask;

    if (gPadStates[0].repeat & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) {
        task->_15 ^= 1;
    } else if (gPadStates[0].repeat & PAD_BUTTON_A) {
        task->_14 = 0;
        ((Task7BA0*)gCurrentTask)->_00 = MovieTestPlay;
    } else if (gPadStates[0].repeat & PAD_BUTTON_B) {
        ((Task7BA0*)gCurrentTask)->_0C->_10 = 1;
        RemoveQueue();
    }
}

// .text:0x0 size:0x1B4
void MovieTestPlay(void) {
    Work7BA0* work = &lbl_1_bss_47058;
    Task7BA0* task = (Task7BA0*)gCurrentTask;
    u32 size;

    switch (task->_14) {
    case 0:
        work->_0C = _OSAllocFromHeap(0x20, 0x1C0);
        memset(work->_0C, 0, 0x1C0);
        work->_00 = 0x400000;
        work->_04 = _OSAllocFromHeap(0x20, 0x400000);
        MovieInit(work->_04, work->_00);
        task->_14++;
        break;
    case 1:
        MovieOpen(&lbl_1_data_112D8[task->_15], work->_0C, 1, 0);
        task->_14++;
    case 2:
        if (MovieIsOpen()) {
            size = MovieGetBufferSize(work->_0C);
            work->_08 = _OSAllocFromHeap(0x20, size);
            MovieSetBuffer(work->_0C, work->_08);
            MoviePlay(work->_0C, 1);
            task->_14++;
        }
        break;
    case 3:
        if (gPadStates[0].pressed & PAD_BUTTON_B) {
            MovieStop(work->_0C);
            task->_14++;
        }
    case 4:
        if (MovieIsStopped(work->_0C)) {
            MovieClose(work->_0C);
            MovieQuit();
            HeapSetLow(gSystem.moduleHeapLo);
            task->_14 = 0;
            ((Task7BA0*)gCurrentTask)->_00 = MovieTestMenu;
        } else {
            MovieUpdateFrameTask();
        }
        break;
    }
}
