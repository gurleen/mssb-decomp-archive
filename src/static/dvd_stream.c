#include "static/dvd_stream.h"
#include "static/dvdsys.h"
#include "Dolphin/os.h"
#include "Dolphin/dvd.h"
#include "Dolphin/ai.h"
#include "static/dvd_work.h"

extern BOOL DVDPrepareStreamAsync(DVDFileInfo* fileInfo, u32 length, u32 offset, DVDCallback callback);
extern BOOL DVDStopStreamAtEndAsync(DVDCommandBlock* block, DVDCBCallback callback);
extern BOOL DVDGetStreamPlayAddrAsync(DVDCommandBlock* block, DVDCBCallback callback);
extern BOOL DVDGetStreamErrorStatusAsync(DVDCommandBlock* block, DVDCBCallback callback);

static DVDCommandBlock lbl_802EF290;
static DVDCommandBlock lbl_802EF260;
static DVDCommandBlock lbl_802EF230;
static DVDCommandBlock lbl_802EF200;
static DVDCommandBlock lbl_802EF1D0;
static DVDCommandBlock lbl_802EF1A0;
static DVDCommandBlock lbl_802EF170;
static DVDCommandBlock lbl_802EF140;

StreamEntry* gStreamCurrent;
StreamEntry* gStreamQueueHead;
StreamEntry* gStreamQueueTail;
volatile u32 gStreamState;
volatile u32 lbl_803CC144;
volatile u32 gStreamLoop;
volatile s32 lbl_803CC13C;
volatile u32 lbl_803CC138;
volatile u8 gStreamVolLeft;
volatile u8 gStreamVolRight;
u32 lbl_803CC130;
volatile u32 lbl_803CC12C;
void (*gStreamStopCallback)(void);

static inline void Notify(StreamEntry* entry, u32 mask) {
    if (entry != NULL && entry->callback != NULL && (entry->flags & mask)) {
        entry->callback(entry->flags & mask);
    }
}

static inline void PrepareCurrent(void) {
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    DVDPrepareStreamAsync(&gStreamCurrent->fileInfo, 0, 0, StreamStartPlayback);
}

static inline void CloseAll(void) {
    StreamEntry* entry;

    AISetStreamPlayState(0);
    for (entry = gStreamQueueHead; entry != NULL; entry = entry->next) {
        DVDClose(&entry->fileInfo);
    }
    gStreamQueueHead = NULL;
    gStreamQueueTail = NULL;
    gStreamCurrent = NULL;
    gStreamState = 0;
    if (gStreamStopCallback != NULL) {
        gStreamStopCallback();
        gStreamStopCallback = NULL;
    }
    gStreamState = 0;
    lbl_803CC130 = 0;
}

// .text:0x800A94A8 size:0x1C
void StreamErrorStatusCallback(s32 result, DVDCommandBlock* block) {
    if ((u8)result == 0) {
        lbl_803CC12C = 1;
        lbl_803CC13C = 0;
    }
}

// .text:0x800A9424 size:0x84
void StreamStartPlayback(s32 result, DVDFileInfo* fileInfo) {
    AISetStreamVolLeft(gStreamVolLeft);
    AISetStreamVolRight(gStreamVolRight);
    AIResetStreamSampleCount();
    AISetStreamTrigger(lbl_803CC138);
    AISetStreamPlayState(1);
    DVDStopStreamAtEndAsync(&lbl_802EF290, NULL);
    gStreamState = 1;
    Notify(gStreamCurrent, 1);
}

// .text:0x800A93AC size:0x78
void StreamStopPlayback(s32 result, DVDFileInfo* fileInfo) {
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    DVDStopStreamAtEndAsync(&lbl_802EF260, NULL);
    gStreamState = 2;
    Notify(gStreamCurrent, 0x20);
}

// .text:0x800A91B0 size:0x1FC
void StreamPlayAddrCallback(s32 result, DVDCommandBlock* block) {
    lbl_803CC13C = result;
    if (lbl_803CC12C) {
        lbl_803CC12C = 0;
        Notify(gStreamCurrent, 0x10);
        gStreamState = 3;
        switch (gStreamLoop) {
        case 0:
            if (gStreamCurrent != NULL) {
                if (gStreamCurrent->next != NULL) {
                    gStreamCurrent = gStreamCurrent->next;
                    PrepareCurrent();
                } else {
                    gStreamCurrent = gStreamQueueHead;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    gStreamState = 0;
                }
            }
            break;
        case 1:
            if (gStreamCurrent != NULL) {
                if (gStreamCurrent->next != NULL) {
                    gStreamCurrent = gStreamCurrent->next;
                    PrepareCurrent();
                } else {
                    gStreamCurrent = gStreamQueueHead;
                    PrepareCurrent();
                }
            }
            break;
        case 2:
            if (gStreamCurrent != NULL) {
                PrepareCurrent();
            }
            break;
        }
    } else {
        DVDGetStreamErrorStatusAsync(&lbl_802EF230, StreamErrorStatusCallback);
    }
}

// .text:0x800A9168 size:0x48
void StreamAiCallback(u32 count) {
    AISetStreamTrigger(count + lbl_803CC138);
    if (gStreamCurrent != NULL) {
        DVDGetStreamPlayAddrAsync(&lbl_802EF200, StreamPlayAddrCallback);
    }
}

// .text:0x800A90E4 size:0x84
void StreamStopAllDone(s32 result, DVDCommandBlock* block) {
    CloseAll();
}

// .text:0x800A908C size:0x58
void StreamStopCurrent(s32 result, DVDCommandBlock* block) {
    AISetStreamPlayState(0);
    Notify(gStreamCurrent, 2);
    gStreamState = 0;
}

static inline void AdvanceNext(void) {
    BOOL enabled = OSDisableInterrupts();
    if (gStreamCurrent != NULL && gStreamCurrent->next != NULL) {
        gStreamCurrent = gStreamCurrent->next;
    }
    OSRestoreInterrupts(enabled);
}

static inline void AdvancePrev(void) {
    BOOL enabled = OSDisableInterrupts();
    if (gStreamCurrent != NULL && gStreamCurrent->prev != NULL) {
        gStreamCurrent = gStreamCurrent->prev;
    }
    OSRestoreInterrupts(enabled);
}

// .text:0x800A9034 size:0x58
void StreamSkipNext(s32 result, DVDCommandBlock* block) {
    AISetStreamPlayState(0);
    AdvanceNext();
    gStreamState = 0;
    StreamSetState(lbl_803CC144);
}

// .text:0x800A8FDC size:0x58
void StreamSkipPrev(s32 result, DVDCommandBlock* block) {
    AISetStreamPlayState(0);
    AdvancePrev();
    gStreamState = 0;
    StreamSetState(lbl_803CC144);
}

// .text:0x800A8F68 size:0x74
void StreamInit(void) {
    gStreamState = 0;
    gStreamLoop = 0;
    lbl_803CC13C = 0;
    lbl_803CC138 = 12000;
    gStreamVolLeft = 0xFF;
    gStreamCurrent = NULL;
    gStreamQueueHead = NULL;
    gStreamQueueTail = NULL;
    gStreamVolRight = 0xFF;
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AIRegisterStreamCallback(StreamAiCallback);
    AIResetStreamSampleCount();
    AISetStreamPlayState(0);
}

// .text:0x800A8E30 size:0x138
s32 StreamAdd(FileEntry* file, StreamEntry* entry, u32 flags, void (*callback)(u32 event)) {
    BOOL start = FALSE;
    s32 savedEntryNum;
    BOOL enabled;

    savedEntryNum = gDvdSys.entryNum;
    gDvdSys.entryNum = ConvertPathToEntryNum(file);
    if (DvdSysFastOpen(file, &entry->fileInfo) == 0) {
        return 1;
    }
    gDvdSys.entryNum = savedEntryNum;
    enabled = OSDisableInterrupts();
    entry->file = file;
    entry->flags = flags;
    entry->callback = callback;
    if (gStreamQueueHead == NULL) {
        gStreamQueueHead = entry;
        gStreamQueueTail = entry;
        entry->prev = NULL;
        entry->next = NULL;
        if (gStreamState == 1) {
            start = TRUE;
        }
    } else {
        gStreamQueueTail->next = entry;
        entry->prev = gStreamQueueTail;
        gStreamCurrent = entry;
        entry->next = NULL;
    }
    if (gStreamCurrent == NULL) {
        gStreamCurrent = entry;
    }
    OSRestoreInterrupts(enabled);
    Notify(entry, 8);
    if (start) {
        gStreamState = 3;
        DVDPrepareStreamAsync(&gStreamCurrent->fileInfo, 0, 0, StreamStartPlayback);
    }
    return 0;
}

// .text:0x800A8CBC size:0x174
s32 LoadFile(FileEntry* file, StreamEntry* entry, u32 flags, void (*callback)(u32 event), s32 unique) {
    StreamEntry* it;

    if ((unique & 1) && gStreamQueueHead != NULL) {
        for (it = gStreamQueueHead; it != NULL; it = it->next) {
            if (it == entry) {
                return 0x100;
            }
        }
    }
    return StreamAdd(file, entry, flags, callback);
}

// .text:0x800A8B78 size:0x144
s32 StreamRemove(StreamEntry* entry) {
    BOOL enabled;

    if (entry == gStreamCurrent) {
        return 2;
    }
    enabled = OSDisableInterrupts();
    DVDClose(&entry->fileInfo);
    if (entry == gStreamQueueHead && entry == gStreamQueueTail) {
        gStreamQueueHead = NULL;
        gStreamQueueTail = NULL;
        OSRestoreInterrupts(enabled);
        return 0;
    }
    if (entry == gStreamQueueHead) {
        gStreamQueueHead = entry->next;
        gStreamQueueHead->prev = NULL;
        if (gStreamLoop == 1) {
            gStreamQueueTail->next = gStreamQueueHead;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }
    if (entry == gStreamQueueTail) {
        gStreamQueueTail = entry->prev;
        gStreamQueueTail->next = NULL;
        if (gStreamLoop == 1) {
            gStreamQueueTail->next = gStreamQueueHead;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }
    if (entry->prev != NULL && entry->next != NULL) {
        entry->prev->next = entry->next;
        entry->next->prev = entry->prev;
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

// .text:0x800A8AB8 size:0xC0
void StreamStopAll(void (*callback)(void)) {
    u32 state;

    if (gStreamState != 3) {
        state = gStreamState;
        gStreamStopCallback = callback;
        gStreamState = 3;
        if (state == 1) {
            DVDCancelStreamAsync(&lbl_802EF1D0, StreamStopAllDone);
        } else {
            CloseAll();
        }
    }
}

// .text:0x800A8AB0 size:0x8
void StreamSetLoop(u32 mode) {
    gStreamLoop = mode;
}

// .text:0x800A88D8 size:0x1D8
void StreamSetState(s32 cmd) {
    if (gStreamState == cmd || gStreamState == 3) {
        return;
    }
    switch (cmd) {
    case 0:
        if (gStreamCurrent != NULL) {
            gStreamState = 3;
            AISetStreamVolLeft(0);
            AISetStreamVolRight(0);
            DVDCancelStreamAsync(&lbl_802EF1A0, StreamStopCurrent);
        }
        break;
    case 1:
        if (gStreamState == 2) {
            AISetStreamVolLeft(gStreamVolLeft);
            AISetStreamVolRight(gStreamVolRight);
            AIResetStreamSampleCount();
            AISetStreamTrigger(lbl_803CC138);
            AISetStreamPlayState(1);
            gStreamState = 1;
            if (gStreamCurrent != NULL) {
                Notify(gStreamCurrent, 1);
            }
        } else if (gStreamCurrent != NULL) {
            gStreamState = 3;
            DVDPrepareStreamAsync(&gStreamCurrent->fileInfo, 0, 0, StreamStartPlayback);
        } else {
            gStreamState = 1;
        }
        lbl_803CC12C = 0;
        break;
    case 4:
        if (gStreamState == 0) {
            if (gStreamCurrent != NULL) {
                gStreamState = 3;
                DVDPrepareStreamAsync(&gStreamCurrent->fileInfo, 0, 0, StreamStopPlayback);
            }
            lbl_803CC12C = 0;
        }
        break;
    case 2:
        AISetStreamPlayState(0);
        if (gStreamState == 1) {
            gStreamState = 2;
        }
        Notify(gStreamCurrent, 4);
        break;
    }
}

// .text:0x800A88D0 size:0x8
u32 StreamGetLoop(void) {
    return gStreamLoop;
}

// .text:0x800A88C8 size:0x8
u32 StreamGetState(void) {
    return gStreamState;
}

// .text:0x800A88C0 size:0x8
StreamEntry* StreamGetCurrent(void) {
    return gStreamCurrent;
}

// .text:0x800A8878 size:0x48
void SetStreamVolume(u8 left, u8 right) {
    gStreamVolLeft = left;
    gStreamVolRight = right;
    if (gStreamState == 1) {
        AISetStreamVolLeft(left);
        AISetStreamVolRight(right);
    }
}

// .text:0x800A8864 size:0x14
u32 GetStreamVolume(void) {
    return (u16)((gStreamVolLeft << 8) | gStreamVolRight);
}

static inline BOOL StreamCommand(s32 cmd) {
    s32 state;

    if (gStreamCurrent != NULL) {
        if (gStreamState == 3) {
            return FALSE;
        }
        switch (cmd) {
        case 1:
            StreamSetState(1);
            break;
        case 2:
            StreamSetState(2);
            break;
        case 3:
            StreamSetState(0);
            break;
        case 4:
            if (gStreamState != 3 && gStreamCurrent != NULL) {
                lbl_803CC144 = gStreamState;
                gStreamState = 3;
                if (lbl_803CC144 == 1) {
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    DVDCancelStreamAsync(&lbl_802EF170, StreamSkipNext);
                } else {
                    AdvanceNext();
                    gStreamState = lbl_803CC144;
                }
            }
            break;
        case 5:
            if (gStreamState != 3 && gStreamCurrent != NULL) {
                lbl_803CC144 = gStreamState;
                gStreamState = 3;
                if (lbl_803CC144 == 1) {
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    DVDCancelStreamAsync(&lbl_802EF140, StreamSkipPrev);
                } else {
                    AdvancePrev();
                    gStreamState = lbl_803CC144;
                }
            }
            break;
        }
    }
    return TRUE;
}

// .text:0x800A86B4 size:0x1B0
void StreamCommandSync(s32 cmd) {
    while (!StreamCommand(cmd)) {
    }
}

// .text:0x800A8518 size:0x19C
BOOL StreamControl(s32 cmd) {
    return StreamCommand(cmd);
}
