#include "challenge/rep_7BA0.h"
#include "static/scene.h"
#include "static/static_800ACF14.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/pad.h"
#include "string.h"
#include "static/objinit.h"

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

// A movie's location: a flag, its size, its offset and its size again
typedef struct Movie7BA0 {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
} Movie7BA0; // size: 0x10

typedef struct Work7BA0 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ void* _04;
    /* 0x08 */ void* _08;
    /* 0x0C */ void* _0C;
} Work7BA0; // size: 0x10

extern void* lbl_803CC1B8;

extern void MovieUpdateFrameTask(void);
extern void MovieSetBuffer(void* arg0, void* arg1);
extern u32 MovieGetBufferSize(void* arg0);
extern s32 MovieIsStopped(void* arg0);
extern void MovieStop(void* arg0);
extern void MoviePlay(void* arg0, s32 arg1);
extern void MovieClose(void* arg0);
extern s32 MovieIsOpen(void);
extern s32 MovieOpen(void* arg0, void* arg1, s32 arg2, s32 arg3);
extern void MovieQuit(void);
extern void MovieInit(void* arg0, u32 arg1);
extern void fn_800B0A14_removeQueue(void);

Movie7BA0 lbl_1_data_112D8[2] = {
    { 0x00000000, 0x05233458, 0x00012000, 0x05233458 },
    { 0 },
};
s32 lbl_1_data_112F8[2] = { 0 };

Work7BA0 lbl_1_bss_47058;

// .text:0x238 size:0x60
void MovieTestEnter(void) {
    Task7BA0* task = lbl_803CC1B8;

    HeapSetLow(lbl_80366158.moduleHeapLo);
    task->_14 = 0;
    task->_15 = 0;
    ((Task7BA0*)lbl_803CC1B8)->_00 = MovieTestMenu;
}

// .text:0x1B4 size:0x84
void MovieTestMenu(void) {
    Task7BA0* task = lbl_803CC1B8;

    if (lbl_803C77B8[0].repeat & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) {
        task->_15 ^= 1;
    } else if (lbl_803C77B8[0].repeat & PAD_BUTTON_A) {
        task->_14 = 0;
        ((Task7BA0*)lbl_803CC1B8)->_00 = MovieTestPlay;
    } else if (lbl_803C77B8[0].repeat & PAD_BUTTON_B) {
        ((Task7BA0*)lbl_803CC1B8)->_0C->_10 = 1;
        fn_800B0A14_removeQueue();
    }
}

// .text:0x0 size:0x1B4
void MovieTestPlay(void) {
    Work7BA0* work = &lbl_1_bss_47058;
    Task7BA0* task = lbl_803CC1B8;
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
        if (lbl_803C77B8[0].pressed & PAD_BUTTON_B) {
            MovieStop(work->_0C);
            task->_14++;
        }
    case 4:
        if (MovieIsStopped(work->_0C)) {
            MovieClose(work->_0C);
            MovieQuit();
            HeapSetLow(lbl_80366158.moduleHeapLo);
            task->_14 = 0;
            ((Task7BA0*)lbl_803CC1B8)->_00 = MovieTestMenu;
        } else {
            MovieUpdateFrameTask();
        }
        break;
    }
}
