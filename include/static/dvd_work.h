#ifndef __STATIC_DVD_WORK_H_
#define __STATIC_DVD_WORK_H_

#include "Dolphin/ar.h"
#include "Dolphin/dvd.h"
#include "Dolphin/os.h"
#include "Unknown/File_0x800a64e0.h"

typedef struct DvdSys {
    /* 0x000 */ OSThread thread;
    /* 0x318 */ OSThread readThread;
    /* 0x630 */ OSSemaphore aramSem;
    /* 0x63C */ ARQRequest aramReq[4];
    /* 0x6BC */ u8* aramBufEnd;
    /* 0x6C0 */ u32 aramAddr;
    /* 0x6C4 */ u32 aramBase;
    /* 0x6C8 */ u8 aramReqIndex;
    /* 0x6CC */ void (**driveCallbacks)(void);
    /* 0x6D0 */ u32 timeoutReset;
    /* 0x6D4 */ u32 timeout;
    /* 0x6D8 */ u8 timeoutOn;
    /* 0x6DC */ DVDFileInfo* fileInfo;
    /* 0x6E0 */ u32 diskSize;
    /* 0x6E4 */ u32 diskOffset;
    /* 0x6E8 */ u32 readOffset;
    /* 0x6EC */ u32 readSize;
    /* 0x6F0 */ s32 remaining;
    /* 0x6F4 */ s32 chunk;
    /* 0x6F8 */ u8* bufStart;
    /* 0x6FC */ void* tempBuf;
    /* 0x700 */ u8* bufEnd;
    /* 0x704 */ u8* writePtr;
    /* 0x708 */ u8* readPtr;
    /* 0x70C */ s32 streamSize;
    /* 0x710 */ s32 streamDone;
    /* 0x714 */ volatile union {
        u16 status;
        // The GameCube stores the high byte first. Writing status = 1
        // clears the command and marks the loader idle in one store.
        struct {
            u8 command;
            s8 idle;
        };
    } transfer;
    /* 0x716 */ u8 _716;
    /* 0x717 */ u8 mode;
    /* 0x718 */ s32 entryNum;
    /* 0x71C */ AssetLoadInstructions* instr;
    /* 0x720 */ s16 _720;
    /* 0x722 */ s8 driveStatus;
    /* 0x723 */ u8 streamEnd;
} DvdSys; // size: 0x728

extern DvdSys lbl_803C6CF8;

#endif // __STATIC_DVD_WORK_H_
