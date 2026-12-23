#ifndef __STATIC_STATIC_800A8518_H_
#define __STATIC_STATIC_800A8518_H_

#include "mssbTypes.h"
#include "Dolphin/dvd.h"
#include "static/file_entry.h"

// One queued audio stream track
typedef struct StreamEntry {
    /* 0x00 */ struct StreamEntry* prev;
    /* 0x04 */ struct StreamEntry* next;
    /* 0x08 */ u32 flags;
    /* 0x0C */ void (*callback)(u32 event);
    /* 0x10 */ DVDFileInfo fileInfo;
    /* 0x4C */ FileEntry* file;
} StreamEntry; // size: 0x50

extern FileEntry lbl_800E87B4[15];
extern u8 lbl_800E88A4[16][2];
extern StreamEntry lbl_8034E478[16];

BOOL StreamControl(s32 cmd);
void StreamCommandSync(s32 cmd);
u32 GetStreamVolume(void);
void SetStreamVolume(u8 left, u8 right);
struct StreamEntry* StreamGetCurrent(void);
u32 StreamGetState(void);
u32 StreamGetLoop(void);
void StreamSetState(s32 cmd);
void StreamSetLoop(u32 mode);
void StreamStopAll(void (*callback)(void));
s32 StreamRemove(struct StreamEntry* entry);
s32 LoadFile(FileEntry* file, struct StreamEntry* entry, u32 flags, void (*callback)(u32 event), s32 unique);
s32 StreamAdd(FileEntry* file, struct StreamEntry* entry, u32 flags, void (*callback)(u32 event));
void StreamInit(void);
void StreamSkipPrev(s32 result, DVDCommandBlock* block);
void StreamSkipNext(s32 result, DVDCommandBlock* block);
void StreamStopCurrent(s32 result, DVDCommandBlock* block);
void StreamStopAllDone(s32 result, DVDCommandBlock* block);
void StreamAiCallback(u32 count);
void StreamPlayAddrCallback(s32 result, DVDCommandBlock* block);
void StreamStopPlayback(s32 result, DVDFileInfo* fileInfo);
void StreamStartPlayback(s32 result, DVDFileInfo* fileInfo);
void fn_800A94A8(s32 result, DVDCommandBlock* block);

#endif // !__STATIC_STATIC_800A8518_H_
