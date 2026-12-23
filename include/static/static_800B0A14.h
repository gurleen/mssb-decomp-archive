#ifndef __STATIC_STATIC_800B0A14_H_
#define __STATIC_STATIC_800B0A14_H_

#include "mssbTypes.h"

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
extern QueueTask* lbl_803CC1B8;

void fn_800B0A14_removeQueue(void);
struct QueueTask* fn_800B0A5C_insertQueue(void (*func)(void*), u16 priority);
void resetAllDrawingStructs_tonop(void);
void resetAllDrawingStructs(void);
void TaskPoolSetFunc(void (*func)(void*));
void nop_function(void* arg);
void RunDrawScripts_with_stack_variables(void);

#endif // !__STATIC_STATIC_800B0A14_H_
