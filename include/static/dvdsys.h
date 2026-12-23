#ifndef __STATIC_DVDSYS_H_
#include "static/file_entry.h"
#define __STATIC_DVDSYS_H_

#include "mssbTypes.h"
#include "Dolphin/dvd.h"

#include "Unknown/File_0x800a64e0.h"

u32 fn_800A6870(u8 on, u32 timeout);
void fn_800A6890(u32 request);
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
void fn_800A7AD4(void);

#endif // !__STATIC_DVDSYS_H_
