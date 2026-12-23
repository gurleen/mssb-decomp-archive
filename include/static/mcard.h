#ifndef __STATIC_MCARD_H_
#define __STATIC_MCARD_H_

#include "mssbTypes.h"

typedef struct McardSlot {
    /* 0x00 */ u64 serial;
    /* 0x08 */ s32 probe;
    /* 0x0C */ s32 memSize;
    /* 0x10 */ s32 sectorSize;
    /* 0x14 */ s32 freeBlocks;
    /* 0x18 */ s32 bytesFree;
    /* 0x1C */ s32 filesFree;
    /* 0x20 */ s32 totalBlocks;
    /* 0x24 */ u8 _24[0x28 - 0x24];
} McardSlot;

typedef struct McardState {
    /* 0x00 */ McardSlot slots[2];
    /* 0x50 */ s32 lastResult;
    /* 0x54 */ u8 error;
    /* 0x55 */ u8 op;
    /* 0x56 */ u8 bannerSet;
    /* 0x57 */ u8 iconCount;
    /* 0x58 */ s32 xferred;
    /* 0x5C */ u8 percent;
    /* 0x5D */ u8 _5D[3];
} McardState;

typedef s32 (*McardCallback)(void* buf, u32 size, s32 mask);

typedef struct McardRequest {
    /* 0x00 */ const char* name;
    /* 0x04 */ void* buf;
    /* 0x08 */ s32 size;
    /* 0x0C */ u8 chan;
    /* 0x0D */ u8 async;
    /* 0x0E */ u8 retries;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ McardCallback callback;
    /* 0x14 */ s32 mask;
    /* 0x18 */ s32 _18;
} McardRequest;

extern McardState lbl_803C7838;

void MCStartDelete(u8 chan, u8 async, u64 serial);
void MCDeleteMountTask(void);
void MCDeleteTask(void);
void MCStartFormat(u8 chan, u8 async, u64 serial);
void MCFormatTask(void);
void MCStartFindFile(u8 chan, u8 async, const char* fileName, u64 serial, u8 checkSerial);
void MCFindFileTask(void);
void MCStartLoad(struct McardRequest* req, u64 serial);
void MCLoadMountTask(void);
void MCStartSave(struct McardRequest* req, u64 serial);
void MCSaveMountTask(void);
void MCStartSpaceCheck(u8 chan, u8 async, s16 fileNo, const char* fileName, u64 serial);
void MCSpaceCheckTask(void);
u16 MCCalcCrc16(const void* data, s32 len);
void MCProbeTask(void);
void MCReadTask(void);
void MCWriteTask(void);
void McardSetupSaveFile(const char* fileName, void* banner, s32 bannerSize, void* icon, u32 iconSize, s32 iconSpeed, s32 iconAnim, const char* comment, const char* comment2, s32 blocks);
s32 McardBlocksNeeded(s32 banner, s32 size, s32 dataSize);
void MCStop(void);
void MCStart(void);
void MCInit(void);
void MCSetResult(s32 result);

#endif // !__STATIC_MCARD_H_
