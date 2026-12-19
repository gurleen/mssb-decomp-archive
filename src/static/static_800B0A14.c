#include "static/static_800B0A14.h"

typedef struct QueueTask {
    /* 0x00 */ void (*func)(void* arg);
    /* 0x04 */ struct QueueTask* volatile prev;
    /* 0x08 */ struct QueueTask* volatile next;
    /* 0x0C */ struct QueueTask* parent;
    /* 0x10 */ u16 _10;
    /* 0x12 */ u16 priority;
    /* 0x14 */ s32 _14;
    /* 0x18 */ u32 _18[10];
} QueueTask; // size: 0x40

extern QueueTask lbl_803C7A24[64];
extern void PrepFilesToBeLoaded(void* arg);

QueueTask lbl_80111300 = { PrepFilesToBeLoaded };

QueueTask* lbl_803CC1B8;
volatile u16 lbl_803CC1B4;
u16 lbl_803CC1B2;
u16 lbl_803CC1B0;

// .text:0x800B0CB8 size:0x70
void RunDrawScripts_with_stack_variables(void) {
    s32 rootArgs[7];
    s32 frameArgs[5];
    QueueTask* task;

    lbl_803CC1B8 = &lbl_80111300;
    lbl_80111300.func(rootArgs);
    task = &lbl_803C7A24[lbl_803CC1B0 * 2];
    do {
        lbl_803CC1B8 = task;
        task->func(frameArgs);
        task = task->next;
    } while (task != NULL);
}

// .text:0x800B0CB4 size:0x4
void nop_function(void* arg) {
}

// .text:0x800B0C80 size:0x34
void fn_800B0C80(void (*func)(void*)) {
    s32 i;
    QueueTask* task;

    if (func == NULL) {
        func = nop_function;
    }
    task = lbl_803C7A24;
    i = 3;
    do {
        task->func = func;
        task += 2;
    } while (--i);
}

static inline void initQueueSentinels(QueueTask* head, QueueTask* tail) {
    head->prev = NULL;
    head->next = tail;
    head->parent = &lbl_80111300;
    head->_10 = 0;
    head->priority = 0;
    tail->prev = head;
    tail->next = NULL;
    tail->parent = &lbl_80111300;
    tail->_10 = 0;
    tail->priority = 0xFFFF;
}

// .text:0x800B0BE8 size:0x98
void resetAllDrawingStructs(void) {
    s32 i;
    QueueTask* task;

    task = lbl_803C7A24;
    i = 3;
    do {
        initQueueSentinels(task, task + 1);
        task += 2;
    } while (--i);
    task = &lbl_803C7A24[6];
    i = 64 - 6;
    do {
        task->func = NULL;
        task++;
    } while (--i);
    lbl_803CC1B2 = 0;
    lbl_803CC1B0 = 0;
    lbl_803CC1B4 = 5;
}

// .text:0x800B0B2C size:0xBC
void resetAllDrawingStructs_tonop(void) {
    s32 i;
    QueueTask* task;

    resetAllDrawingStructs();
    task = lbl_803C7A24;
    i = 6;
    do {
        task->func = nop_function;
        task++;
    } while (--i);
}

// .text:0x800B0A5C size:0xD0
QueueTask* fn_800B0A5C_insertQueue(void (*func)(void*), u16 priority) {
    QueueTask* next;
    QueueTask* prev;
    QueueTask* task;
    u16 slot;

    // Each scan step writes both the incremented and the wrapped cursor.
    do {
        slot = ++lbl_803CC1B4 & 63;
        lbl_803CC1B4 = slot;
    } while (lbl_803C7A24[slot].func != NULL);
    next = &lbl_803C7A24[lbl_803CC1B0 * 2];
    do {
        next = next->next;
    } while (next->priority < priority);
    task = &lbl_803C7A24[slot];
    prev = next->prev;
    next->prev = task;
    prev->next = task;
    task->func = func;
    task->prev = prev;
    task->next = next;
    task->parent = lbl_803CC1B8;
    task->_10 = 0;
    task->priority = priority;
    lbl_803CC1B2++;
    task->_14 = 0;
    task->_18[0] = task->_18[1] = 0;
    task->_18[2] = task->_18[3] = 0;
    task->_18[4] = task->_18[5] = 0;
    task->_18[6] = task->_18[7] = 0;
    task->_18[8] = task->_18[9] = 0;
    return task;
}

// .text:0x800B0A14 size:0x48
void fn_800B0A14_removeQueue(void) {
    if (lbl_803CC1B2 != 0) {
        QueueTask* prev = lbl_803CC1B8->prev;

        prev->next = lbl_803CC1B8->next;
        lbl_803CC1B8->next->prev = lbl_803CC1B8->prev;
        lbl_803CC1B8->func = NULL;
        lbl_803CC1B2--;
    }
}
