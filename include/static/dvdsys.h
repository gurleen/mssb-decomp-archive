#ifndef __STATIC_DVDSYS_H_
#include "static/file_entry.h"
#define __STATIC_DVDSYS_H_

#include "mssbTypes.h"
#include "Dolphin/dvd.h"

#include "static/lzss_reader.h"

u32 DvdSysSetTimeout(u8 on, u32 timeout);
void DvdSysOnAramWriteDone(u32 request);
void DvdSysResumeDecompressThread(u32 request);
void DvdReadThread(void);
void DvdStreamStop(void);
void DvdStreamConsume(s32 consumed);
void DvdStreamStart(AssetLoadInstructions* instr, u8* buf, s32 size);
void DvdStreamReadCallback(s32 result, DVDFileInfo* fileInfo);
void* ARAMTransfer(AssetLoadInstructions* instr, void* dst, u8 mode, u32 aram);
BOOL DvdSysFastOpen(FileEntry* file, DVDFileInfo* fileInfo);
void DvdSysCancel(void);
void DvdCancelCallback(s32 result, DVDCommandBlock* block);
void DvdCancelFreeCallback(s32 result, DVDCommandBlock* block);
void DvdSysInit(void);
void DvdDecompressThread(void);
void DvdHandleResult(s32 result, DVDFileInfo* fileInfo);
void DvdSysNoopCallback(void);

#endif // !__STATIC_DVDSYS_H_
