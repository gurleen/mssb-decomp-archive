#ifndef __STATIC_STATIC_80021AC8_H_
#define __STATIC_STATIC_80021AC8_H_

#include "mssbTypes.h"
#include "Unknown/File_0x800a6304.h"

#include "static/aram_queue.h"

// An ARAM file table entry
typedef struct SoundFile {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 size;
    /* 0x08 */ u32 aram;
    /* 0x0C */ u32 _0C;
} SoundFile;

void fn_80021AC8(void);
void* fn_80021ADC(s32 index, void* dst);
void* fn_80021BBC(s32 index, void* dst);
void* LoadQueueCharModelFiles(s32 player, s32 part, void* dst);
void* LoadQueueRequest(s32 player, void* dst);
void LoadQueueChainCharFile(void* file, u8* data, s32 id);
void LoadQueueChainFile(void* file, u8* data, s32 index);
void LoadQueueClearBusy(void);
void LoadQueueStepTask(void);
void LoadQueueResetFlags(void);
void LoadQueueInit(void);
void LoadQueueFreeAram(void);
BOOL fn_80022A24(s32 stadium, s32 part);
void fn_80022B14(void);
BOOL LoadQueuePump(void);
BOOL LoadQueuePush(void* file, void* dst, s32 arg2, s32 arg3, void (*callback)(void* file, void* dst, void* user), void* user);
void ResetLoadQueue(void);

// Defined in units not yet split
void* ARAMTransfer(void* file, void* dst, s32 arg2, s32 arg3);
void DvdSysCancel(void);

#endif // !__STATIC_STATIC_80021AC8_H_
