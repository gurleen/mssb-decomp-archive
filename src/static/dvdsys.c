#include "static/dvdsys.h"
#include "static/dvd_work.h"
#include "static/graphic.h"
#include "static/heap.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/os.h"
#include "Dolphin/dvd.h"
#include "Dolphin/ar.h"

static DVDFileInfo lbl_802ECF80;
static u8 lbl_802EBF80[0x1000];
static u8 lbl_802EAF80[0x1000];

void (*lbl_8010F420[16])(void) = {
    DvdSysNoopCallback, DvdSysNoopCallback, DvdSysNoopCallback, DvdSysNoopCallback, DvdSysNoopCallback, DvdSysNoopCallback, DvdSysNoopCallback,
    DvdSysNoopCallback, DvdSysNoopCallback, DvdSysNoopCallback, DvdSysNoopCallback, DvdSysNoopCallback, DvdSysNoopCallback,
};
// .text:0x800A7AD4 size:0x4
void DvdSysNoopCallback(void) {
}

// .text:0x800A7A80 size:0x54
void DvdHandleResult(s32 result, DVDFileInfo* fileInfo) {
    if (result == -3) {
        gDvdSys.remaining = 0;
        gDvdSys.chunk = 0;
    } else if (result != -1) {
        OSResumeThread(&gDvdSys.readThread);
    }
}

// .text:0x800A77A0 size:0x2E0
void DvdDecompressThread(void) {
    s32 done;
    u8* prev;
    s32 chunk;

    while (TRUE) {
        OSSuspendThread(&gDvdSys.readThread);
        gDvdSys.remaining -= gDvdSys.chunk;
        prev = gDvdSys.readPtr;
        gDvdSys.readPtr = prev + gDvdSys.chunk;
        done = gDvdSys.readSize - gDvdSys.remaining;
        switch (gDvdSys.mode) {
        case 0:
        case 3:
            gDataDecompressorValues.segmentCount++;
            if (gDvdSys.readPtr == gDataDecompressorValues.DataReadTop) {
                gDvdSys.readPtr = gDvdSys.bufStart;
            }
            if (OSIsThreadSuspended(&gDataDecompressorValues.t) == 1) {
                OSResumeThread(&gDataDecompressorValues.t);
            }
            break;
        case 2:
            DCFlushRange(prev, (gDvdSys.chunk + 0x1F) & ~0x1F);
            ARQPostRequest(&gDvdSys.aramReq[gDvdSys.aramReqIndex], 2000, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_LOW, (u32)prev,
                           gDvdSys.aramAddr, (gDvdSys.chunk + 0x1F) & ~0x1F, (ARQCallback)DvdSysOnAramWriteDone);
            if (gDvdSys.readPtr == gDvdSys.aramBufEnd) {
                gDvdSys.readPtr = gDvdSys.bufStart;
            }
            gDvdSys.aramReqIndex = (gDvdSys.aramReqIndex + 1) % 4;
            gDvdSys.aramAddr += (gDvdSys.chunk + 0x1F) & ~0x1F;
            break;
        }
        if (gDvdSys.remaining == 0) {
            if (gDvdSys.mode == 1 || gDvdSys.mode == 4) {
                gDvdSys.transfer.status = 1;
            }
            DVDClose(gDvdSys.fileInfo);
            continue;
        }
        chunk = gDvdSys.remaining >= 0x8000 ? 0x8000 : gDvdSys.remaining;
        switch (gDvdSys.mode) {
        case 0:
            OSWaitSemaphore(&gDataDecompressorValues.s[0]);
        case 1:
            gDvdSys.chunk = chunk;
            DVDReadAsyncPrio(gDvdSys.fileInfo, gDvdSys.readPtr, chunk, gDvdSys.diskOffset + done, DvdHandleResult, 2);
            break;
        case 2:
            OSWaitSemaphore(&gDvdSys.aramSem);
            gDvdSys.chunk = chunk;
            DVDReadAsyncPrio(gDvdSys.fileInfo, gDvdSys.readPtr, chunk, gDvdSys.diskOffset + done, DvdHandleResult, 2);
            break;
        case 3:
            OSWaitSemaphore(&gDataDecompressorValues.s[0]);
            gDvdSys.chunk = chunk;
            DCInvalidateRange(gDvdSys.readPtr, chunk);
            ARQPostRequest(&gDvdSys.aramReq[gDvdSys.aramReqIndex], 2000, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW,
                           gDvdSys.aramAddr, (u32)gDvdSys.readPtr, (gDvdSys.chunk + 0x1F) & ~0x1F,
                           (ARQCallback)DvdSysResumeDecompressThread);
            gDvdSys.aramReqIndex = (gDvdSys.aramReqIndex + 1) % 4;
            gDvdSys.aramAddr += (gDvdSys.chunk + 0x1F) & ~0x1F;
            break;
        }
    }
}

// .text:0x800A76BC size:0xE4
void DvdSysInit(void) {
    DVDInit();
    gDvdSys.transfer.status = 1;
    gDataDecompressorValues._35C = NULL;
    gDvdSys.tempBuf = NULL;
    gDvdSys.fileInfo = &lbl_802ECF80;
    gDvdSys.driveCallbacks = lbl_8010F420;
    OSCreateThread(&gDvdSys.thread, (void* (*)(void*))DvdReadThread, NULL, lbl_802EBF80 + 0x1000, 0x1000, 14, OS_THREAD_ATTR_DETACH);
    OSResumeThread(&gDvdSys.thread);
    OSCreateThread(&gDvdSys.readThread, (void* (*)(void*))DvdDecompressThread, NULL, lbl_802EAF80 + 0x1000, 0x1000, 8,
                   OS_THREAD_ATTR_DETACH);
    OSResumeThread(&gDvdSys.readThread);
    gDvdSys.timeoutOn = 0;
}

// .text:0x800A7670 size:0x4C
void DvdCancelFreeCallback(s32 result, DVDCommandBlock* block) {
    gDvdSys.transfer.status = 1;
    if (gDvdSys.tempBuf != NULL) {
        HeapFreeHigh(gDvdSys.tempBuf);
        gDvdSys.tempBuf = NULL;
    }
}

// .text:0x800A75EC size:0x84
void DvdCancelCallback(s32 result, DVDCommandBlock* block) {
    OSCancelThread(&gDataDecompressorValues.t);
    StartThreadForReadingFromDisk();
    gDvdSys.transfer.status = 1;
    if (gDataDecompressorValues._35C != NULL) {
        HeapFreeHigh(gDataDecompressorValues._35C);
        gDataDecompressorValues._35C = NULL;
    }
    if (gDvdSys.tempBuf != NULL) {
        HeapFreeHigh(gDvdSys.tempBuf);
        gDvdSys.tempBuf = NULL;
    }
}

// .text:0x800A7568 size:0x84
void DvdSysCancel(void) {
    DVDCBCallback callback;

    gDvdSys.transfer.command = 0;
    gDvdSys.driveStatus = 0;
    if (gDvdSys.transfer.idle != 1) {
        if (gDvdSys.mode == 0 || gDvdSys.mode == 3) {
            callback = DvdCancelCallback;
        } else {
            callback = DvdCancelFreeCallback;
        }
        DVDCancelAsync(&gDvdSys.fileInfo->cBlock, callback);
        ARQRemoveOwnerRequest(2000);
    }
}

// .text:0x800A7544 size:0x24
s32 ConvertPathToEntryNum(FileEntry* file) {
    return DVDConvertPathToEntrynum(file->path);
}

// .text:0x800A750C size:0x38
BOOL DvdSysFastOpen(FileEntry* file, DVDFileInfo* fileInfo) {
    return DVDFastOpen(gDvdSys.entryNum, fileInfo) != 0;
}

// .text:0x800A70DC size:0x430
void* ARAMTransfer(AssetLoadInstructions* instr, void* dst, u8 mode, u32 aram) {
    void* result;
    s32 size;
    s32 chunk;

    DvdSysCancel();
    gDvdSys._720 = instr->compressionConstants;
    gDvdSys.readOffset = 0;
    gDvdSys.chunk = 0;
    gDvdSys.diskOffset = instr->diskLocation;
    gDvdSys.diskSize = ((u32*)instr)[1];
    gDataDecompressorValues.compressedFlag = instr->compressionFlag;
    gDvdSys.instr = instr;
    gDvdSys.mode = mode;
    while (gDvdSys.transfer.idle != 1) {
    }
    DVDFastOpen(gDvdSys.entryNum, gDvdSys.fileInfo);
    size = (instr->compressedSize + 0x1F) & ~0x1F;
    if (dst == NULL) {
        if (gDvdSys.mode == 0 || gDvdSys.mode == 3) {
            dst = _OSAllocFromHeap(0x20, ((gDvdSys.diskSize & 0x0FFFFFFF) + 0x1F) & ~0x1F);
        } else if (gDvdSys.mode == 2) {
            OSPanic("dvdsys.c", 554, "ARAM直接転送の場合は読込先アドレスが必須です。\n");
        } else {
            dst = _OSAllocFromHeap(0x20, size);
        }
    }
    if (aram == 0) {
        if (gDvdSys.mode == 3) {
            OSPanic("dvdsys.c", 564, "ARAM->RAM転送の場合はARAMアドレスが必須です。\n");
        }
        if (gDvdSys.mode == 4) {
            OSPanic("dvdsys.c", 568, "ARAM->RAM転送の場合はARAMアドレスが必須です。\n");
        }
    }
    gDvdSys.readSize = size;
    gDvdSys.remaining = size;
    chunk = gDvdSys.remaining >= 0x8000 ? 0x8000 : gDvdSys.remaining;
    result = dst;
    gDvdSys.chunk = chunk;
    if (gDvdSys.mode == 0) {
        gDvdSys.bufEnd = dst;
        dst = gDvdSys.tempBuf = HeapAllocHigh(0x20, 0x20000);
        SetReadParameters(instr, gDvdSys.tempBuf, gDvdSys.bufEnd, 1);
    } else if (gDvdSys.mode == 2) {
        OSInitSemaphore(&gDvdSys.aramSem, 3);
        gDvdSys.aramBase = (u32)dst;
        gDvdSys.aramAddr = (u32)dst;
        dst = gDvdSys.tempBuf = HeapAllocHigh(0x20, 0x20000);
        gDvdSys.aramBufEnd = (u8*)gDvdSys.tempBuf + 0x20000;
        gDvdSys.aramReqIndex = 0;
    } else if (gDvdSys.mode == 3) {
        gDvdSys.aramBase = aram;
        gDvdSys.aramAddr = aram;
        gDvdSys.bufEnd = dst;
        dst = gDvdSys.tempBuf = HeapAllocHigh(0x20, 0x20000);
        gDvdSys.aramReqIndex = 0;
        SetReadParameters(instr, gDvdSys.tempBuf, gDvdSys.bufEnd, 2);
    } else if (gDvdSys.mode == 4) {
        gDvdSys.aramBase = aram;
        gDvdSys.aramAddr = aram;
        gDvdSys.bufEnd = dst;
        gDvdSys.chunk = gDvdSys.remaining;
    }
    gDvdSys.bufStart = dst;
    gDvdSys.readPtr = dst;
    gDvdSys.transfer.status = 0x200;
    if (gDvdSys.mode == 3 || gDvdSys.mode == 4) {
        DCInvalidateRange(gDvdSys.readPtr, gDvdSys.chunk);
        ARQPostRequest(&gDvdSys.aramReq[gDvdSys.aramReqIndex], 2000, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW,
                       gDvdSys.aramAddr, (u32)gDvdSys.readPtr, (gDvdSys.chunk + 0x1F) & ~0x1F,
                       (ARQCallback)DvdSysResumeDecompressThread);
        gDvdSys.aramReqIndex = (gDvdSys.aramReqIndex + 1) % 4;
        gDvdSys.aramAddr += (gDvdSys.chunk + 0x1F) & ~0x1F;
    } else {
        DVDReadAsyncPrio(gDvdSys.fileInfo, dst, gDvdSys.chunk, gDvdSys.diskOffset, DvdHandleResult, 2);
    }
    if (gDvdSys.timeoutOn) {
        u32 t = size * 180;
        gDvdSys.timeout = gDvdSys.timeoutReset = (t >> 21) < 180 ? 180 : t >> 22;
    }
    return result;
}

static inline void ReadNextChunk(void) {
    s32 avail;
    s32 len;

    if (gDvdSys.writePtr >= gDvdSys.readPtr) {
        avail = gDvdSys.bufEnd - gDvdSys.writePtr;
    } else {
        avail = gDvdSys.readPtr - gDvdSys.writePtr;
    }
    if (avail > gDvdSys.remaining) {
        avail = gDvdSys.remaining;
    }
    len = 0x4000;
    if (avail < 0x4000) {
        len = avail;
    }
    if (len != 0) {
        DVDReadAsyncPrio(gDvdSys.fileInfo, gDvdSys.writePtr, len, gDvdSys.diskOffset + gDvdSys.readOffset,
                         DvdStreamReadCallback, 2);
    }
}

// .text:0x800A6F94 size:0x148
void DvdStreamReadCallback(s32 result, DVDFileInfo* fileInfo) {
    if (result > 0) {
        gDvdSys.streamDone += result;
        gDvdSys.readOffset += result;
        gDvdSys.writePtr += result;
        gDvdSys.remaining -= result;
        if (gDvdSys.writePtr == gDvdSys.bufEnd) {
            gDvdSys.writePtr = gDvdSys.bufStart;
        }
        if (gDvdSys.streamDone == gDvdSys.streamSize) {
            gDvdSys.streamEnd = 1;
            gDvdSys.transfer.command = 0;
        } else if (gDvdSys.readOffset == gDvdSys.readSize) {
            gDvdSys.transfer.status = 1;
        } else {
            ReadNextChunk();
        }
    } else if (result == -3) {
        gDvdSys.transfer.command = 0;
        DVDClose(fileInfo);
    }
}

// .text:0x800A6E24 size:0x170
void DvdStreamStart(AssetLoadInstructions* instr, u8* buf, s32 size) {
    DvdSysCancel();
    gDvdSys.instr = instr;
    gDvdSys.readOffset = 0;
    gDvdSys.diskOffset = instr->diskLocation;
    gDvdSys.remaining = gDvdSys.readSize = (instr->compressedSize + 0x1F) & ~0x1F;
    gDvdSys.writePtr = buf;
    gDvdSys.readPtr = buf;
    gDvdSys.bufStart = buf;
    gDvdSys.streamDone = 0;
    gDvdSys.streamEnd = 0;
    gDvdSys.streamSize = size;
    gDvdSys.bufEnd = buf + size;
    while (gDvdSys.transfer.idle != 1) {
    }
    DVDFastOpen(gDvdSys.entryNum, gDvdSys.fileInfo);
    gDvdSys.transfer.status = 0x400;
    ReadNextChunk();
}

// .text:0x800A6D10 size:0x114
void DvdStreamConsume(s32 consumed) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    gDvdSys.readPtr += consumed;
    if (gDvdSys.readPtr >= gDvdSys.bufEnd) {
        gDvdSys.readPtr -= gDvdSys.streamSize;
    }
    gDvdSys.streamDone -= consumed;
    if (gDvdSys.streamEnd) {
        gDvdSys.transfer.command = 4;
        gDvdSys.streamEnd = 0;
        ReadNextChunk();
    }
    OSRestoreInterrupts(enabled);
}

// .text:0x800A6C80 size:0x90
void DvdStreamStop(void) {
    DvdSysCancel();
    gDvdSys.remaining = 0;
    gDvdSys.streamDone = 0;
}

// .text:0x800A6900 size:0x380
void DvdReadThread(void) {
    s8 status;
    s32 chunk;

    while (TRUE) {
        OSSleepThread(&gGraphic.retraceQueue);
        gDvdSys.driveStatus = DVDGetDriveStatus();
        gDvdSys.driveCallbacks[gDvdSys.driveStatus + 1]();
        if (gDvdSys.timeoutOn && gDvdSys.transfer.command == 2 && gDvdSys.timeout != 0) {
            switch (gDvdSys.driveStatus) {
            case DVD_STATE_END:
                gDvdSys.timeout--;
                break;
            default:
                gDvdSys.timeout = gDvdSys.timeoutReset;
                break;
            }
        }
        switch (gDvdSys.transfer.command) {
        case 0:
            break;
        case 1:
            status = DVDGetCommandBlockStatus(&gDvdSys.fileInfo->cBlock);
            if ((status == DVD_STATE_END) | (status == DVD_STATE_CANCELED)) {
                gDvdSys.readOffset = 0;
                gDvdSys.readPtr = gDvdSys.bufStart;
                gDvdSys.remaining = gDvdSys.readSize;
                if (gDvdSys.timeoutOn) {
                    gDvdSys.timeout = gDvdSys.timeoutReset;
                }
                DVDFastOpen(gDvdSys.entryNum, gDvdSys.fileInfo);
                if (gDvdSys.mode == 0) {
                    SetReadParameters(gDvdSys.instr, gDvdSys.tempBuf, gDvdSys.bufEnd, 1);
                } else if (gDvdSys.mode == 3) {
                    SetReadParameters(gDvdSys.instr, gDvdSys.tempBuf, gDvdSys.bufEnd, 2);
                    gDvdSys.aramAddr = gDvdSys.aramBase;
                }
                chunk = gDvdSys.remaining >= 0x8000 ? 0x8000 : gDvdSys.remaining;
                gDvdSys.chunk = chunk;
                if (gDvdSys.mode == 3) {
                    DCInvalidateRange(gDvdSys.readPtr, chunk);
                    ARQPostRequest(&gDvdSys.aramReq[gDvdSys.aramReqIndex], 2000, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW,
                                   gDvdSys.aramAddr, (u32)gDvdSys.readPtr, (gDvdSys.chunk + 0x1F) & ~0x1F,
                                   (ARQCallback)DvdSysResumeDecompressThread);
                    gDvdSys.aramReqIndex = (gDvdSys.aramReqIndex + 1) % 4;
                    gDvdSys.aramAddr += (gDvdSys.chunk + 0x1F) & ~0x1F;
                } else {
                    DVDReadAsyncPrio(gDvdSys.fileInfo, gDvdSys.bufStart, gDvdSys.chunk, gDvdSys.diskOffset,
                                     DvdHandleResult, 2);
                }
                gDvdSys.transfer.command = 2;
            }
            break;
        case 2:
            if (gDvdSys.mode == 0 || gDvdSys.mode == 3) {
                if (!gDataDecompressorValues.ShouldWriteDataFlag) {
                    DCFlushRangeNoSync(gDvdSys.bufEnd, gDataDecompressorValues.CachedBytesToRead);
                    if (gDvdSys.tempBuf != NULL) {
                        HeapFreeHigh(gDvdSys.tempBuf);
                        gDvdSys.tempBuf = NULL;
                    }
                    gDvdSys.transfer.status = 1;
                } else if (gDataDecompressorValues.error != 0 || (gDvdSys.timeoutOn && gDvdSys.timeout == 0)) {
                    DVDCancel(&gDvdSys.fileInfo->cBlock);
                    OSCancelThread(&gDataDecompressorValues.t);
                    StartThreadForReadingFromDisk();
                    OSCancelThread(&gDvdSys.readThread);
                    OSCreateThread(&gDvdSys.readThread, (void* (*)(void*))DvdDecompressThread, NULL, lbl_802EAF80 + 0x1000,
                                   0x1000, 8, OS_THREAD_ATTR_DETACH);
                    OSResumeThread(&gDvdSys.readThread);
                    gDvdSys.transfer.command = 1;
                    OSReport("\nDecode Error Retry : EntryNo%d %x Err:%d\n", gDvdSys.entryNum, gDvdSys.instr->diskLocation,
                             gDataDecompressorValues.error);
                }
            }
            break;
        case 3:
            DvdCancelFreeCallback(0, NULL);
            break;
        case 4:
            break;
        }
    }
}

// .text:0x800A68D4 size:0x2C
void DvdSysResumeDecompressThread(u32 request) {
    OSResumeThread(&gDvdSys.readThread);
}

// .text:0x800A6890 size:0x44
void DvdSysOnAramWriteDone(u32 request) {
    if (gDvdSys.remaining == 0) {
        gDvdSys.transfer.command = 3;
    } else {
        OSSignalSemaphore(&gDvdSys.aramSem);
    }
}

// .text:0x800A6870 size:0x20
u32 DvdSysSetTimeout(u8 on, u32 timeout) {
    u32 old;

    gDvdSys.timeoutOn = on;
    old = gDvdSys.timeoutReset;
    if (on) {
        gDvdSys.timeoutReset = timeout;
    }
    return old;
}
