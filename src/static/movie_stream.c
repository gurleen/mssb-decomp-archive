#include "static/movie.h"
#include "static/movie_stream.h"
#include "static/dvd_work.h"
#include "static/dvdsys.h"
#include "static/static_800ACF14.h"
#include "Unknown/File_0x800a6304.h"
#include "Dolphin/ar.h"
#include "Dolphin/os.h"
#include "string.h"

#define ALIGN32(x) (((x) + 31) & ~31)

u32 lbl_803CC1AC;
u8 lbl_803CC1A8;

extern void ARQSetChunkSize(u32 size);
extern void ARQFlushQueue(void);

// .text:0x800B05E4 size:0x140
void MovieRingInit(s32 aramSize, u32 size) {
    MovieRing* ring = &lbl_803C79D4;
    MovieBuffer* buf = &lbl_803C7A00;

    lbl_803CC1A8 = 0;
    memset(ring, 0, sizeof(MovieRing));
    if (aramSize == -1) {
        ring->size = lbl_803CC1AC < gAramHeap.free ? lbl_803CC1AC : gAramHeap.free;
    } else {
        ring->size = lbl_803CC1AC < aramSize ? lbl_803CC1AC : aramSize;
    }
    ring->size = ALIGN32(ring->size);
    ring->readPos = ring->writePos = ring->start = AramStackAllocLow(ring->size);
    ring->end = ring->start + ring->size;
    ARQSetChunkSize(0x1000);
    ARQFlushQueue();
    size = ALIGN32(size);
    buf->streamSize = lbl_803C6CF8.streamSize;
    buf->streamStart = lbl_803C6CF8.bufEnd - lbl_803C6CF8.streamSize;
    buf->streamSize = lbl_803C6CF8.streamSize;
    buf->data = _OSAllocFromHeap(32, size);
    buf->end = (u32)buf->data + size;
    buf->writePos = (u32)buf->data;
    buf->readPos = (u32)buf->data;
    buf->size = size;
    buf->available = 0;
    buf->consumed = 0;
}

// .text:0x800B0580 size:0x64
void MovieRingWriteDone(u32 request) {
    MovieRing* ring = &lbl_803C79D4;

    ring->writePos += ring->writeSize;
    if (ring->writePos >= ring->end) {
        ring->writePos -= ring->size;
    }
    lbl_803C79D4.bytesWritten += ring->writeSize;
    lbl_803C79D4.available += ring->writeSize;
    lbl_803C79D4.transfer = 0;
}

// .text:0x800B03F4 size:0x18C
void MovieRingWriteAram(u8* src, u32 size) {
    MovieRing* ring = &lbl_803C79D4;
    u32 first;
    u32 second;
    u32 end;

    if (ring->writePos + size > ring->end) {
        first = ring->end - ring->writePos;
        second = size - first;
    } else {
        first = size;
        second = 0;
    }
    if (second != 0) {
        end = ring->start + second;
    } else {
        end = ring->writePos + size;
    }
    if ((ring->writePos > ring->readPos && end > ring->readPos && second != 0) ||
        (ring->writePos < ring->readPos && end > ring->readPos)) {
        ring->transfer = 3;
        return;
    }
    if (lbl_803C79D4.available > lbl_803C79D4.size) {
        while (TRUE) {
        }
    }
    ring->writeSize = size;
    lbl_803CC1A8++;
    ring->transfer = 1;
    DCFlushRangeNoSync(src, first);
    ARQPostRequest(&lbl_803C7994[0], 0, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_HIGH, (u32)src, ring->writePos, first,
                   MovieRingWriteDone);
    if (second != 0) {
        while (ring->transfer != 0) {
        }
        ring->transfer = 1;
        DCFlushRangeNoSync(src + first, second);
        ARQPostRequest(&lbl_803C7994[1], 0, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_HIGH, (u32)src + first, ring->start,
                       second, MovieRingWriteDone);
    }
}

// .text:0x800B0390 size:0x64
void MovieRingReadDone(u32 request) {
    MovieRing* ring = &lbl_803C79D4;

    ring->readPos += ring->readSize;
    if (ring->readPos >= ring->end) {
        ring->readPos -= ring->size;
    }
    lbl_803C79D4.available -= ring->readSize;
    lbl_803C79D4.bytesRead += ring->readSize;
    lbl_803C79D4.transfer = 0;
}

// .text:0x800B0230 size:0x160
void MovieRingReadAram(u8* dest, u32 size) {
    MovieRing* ring = &lbl_803C79D4;
    u32 first;
    u32 second;
    u32 end;

    if (size != 0) {
        end = ring->readPos + size;
        if (end > ring->end) {
            first = ring->end - ring->readPos;
            second = size - first;
        } else {
            first = size;
            second = 0;
        }
        if (second != 0) {
            end = ring->start + second;
        }
        if ((ring->writePos > ring->readPos && end > ring->writePos) ||
            (ring->writePos < ring->readPos && end > ring->writePos && second != 0)) {
            ring->transfer = 3;
            return;
        }
        ring->readSize = size;
        ring->transfer = 2;
        DCInvalidateRange(dest, first);
        ARQPostRequest(&lbl_803C78C4.requests[0], 0, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_HIGH, ring->readPos, (u32)dest, first,
                       MovieRingReadDone);
        DCInvalidateRange(dest, first);
        if (second != 0) {
            while (ring->transfer != 0) {
            }
            ring->transfer = 2;
            DCInvalidateRange(dest + first, second);
            ARQPostRequest(&lbl_803C78C4.requests[1], 0, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_HIGH, ring->start, (u32)dest + first,
                           second, MovieRingReadDone);
            DCInvalidateRange(dest + first, second);
        }
    }
}

// .text:0x800B0134 size:0xFC
s32 MovieRingStoreFromDvd(u32 size) {
    BOOL enabled;
    u32 first;
    u32 second;
    u8* src;
    u8* wrap;

    while (lbl_803C6CF8.streamDone < size) {
    }
    enabled = OSDisableInterrupts();
    if (lbl_803C6CF8.readPtr + size < lbl_803C7A00.streamStart + lbl_803C7A00.streamSize) {
        src = lbl_803C6CF8.readPtr;
        first = size;
        wrap = NULL;
        second = 0;
    } else {
        first = (lbl_803C7A00.streamStart + lbl_803C7A00.streamSize) - lbl_803C6CF8.readPtr;
        src = lbl_803C6CF8.readPtr;
        wrap = lbl_803C7A00.streamStart;
        second = size - first;
    }
    OSRestoreInterrupts(enabled);
    if (size >= first) {
        MovieRingWriteAram(src, size);
    } else {
        MovieRingWriteAram(src, first);
        while (lbl_803C79D4.transfer != 0) {
        }
        MovieRingWriteAram(wrap, second);
    }
    while (lbl_803C79D4.transfer != 0) {
    }
    if (size != 0) {
        DvdStreamConsume(size);
    }
    return 1;
}

// .text:0x800B0008 size:0x12C
s32 MovieRingRefill(u32 size) {
    MovieBuffer* buf = &lbl_803C7A00;
    u32 aligned = ALIGN32(size);
    u32 first;
    u32 second;
    u8* wrap;

    if (buf->available >= buf->size) {
        return 1;
    }
    if (buf->writePos + aligned > buf->end) {
        first = buf->end - buf->writePos;
        wrap = buf->data;
        second = aligned - first;
    } else {
        first = aligned;
        wrap = NULL;
        second = 0;
    }
    MovieRingReadAram((u8*)buf->writePos, first);
    while (lbl_803C79D4.transfer != 0) {
    }
    if (second != 0) {
        MovieRingReadAram(wrap, second);
        while (lbl_803C79D4.transfer != 0) {
        }
    }
    if (buf->writePos + aligned < buf->end) {
        buf->writePos += first;
    } else {
        buf->writePos = (u32)buf->data + second;
    }
    buf->available += aligned;
    if (lbl_803C79D4.bytesRead > lbl_803CC1AC) {
        memset((void*)(buf->writePos - (lbl_803C79D4.bytesRead - lbl_803CC1AC)), 0, lbl_803C79D4.bytesRead - lbl_803CC1AC);
    }
    return 1;
}

// .text:0x800AFFC0 size:0x48
void MovieRingConsume(u32 n) {
    MovieBuffer* buf = &lbl_803C7A00;

    buf->readPos += n;
    if (buf->readPos >= buf->end) {
        buf->readPos -= buf->size;
    }
    buf->available -= n;
    buf->consumed += n;
}

// .text:0x800AFFB0 size:0x10
BOOL MovieRingBusy(void) {
    return lbl_803C79D4.primed;
}

// MovieRingStoreFromDvd with the stream pointer read once; MovieRingFill inlines this form.
static inline s32 streamToAram(u32 size) {
    BOOL enabled;
    u32 first;
    u32 second;
    u8* src;
    u8* wrap;

    while (lbl_803C6CF8.streamDone < size) {
    }
    enabled = OSDisableInterrupts();
    src = lbl_803C6CF8.readPtr;
    if (src + size < lbl_803C7A00.streamStart + lbl_803C7A00.streamSize) {
        first = size;
        wrap = NULL;
        second = 0;
    } else {
        first = (lbl_803C7A00.streamStart + lbl_803C7A00.streamSize) - src;
        wrap = lbl_803C7A00.streamStart;
        second = size - first;
    }
    OSRestoreInterrupts(enabled);
    if (size >= first) {
        MovieRingWriteAram(src, size);
    } else {
        MovieRingWriteAram(src, first);
        while (lbl_803C79D4.transfer != 0) {
        }
        MovieRingWriteAram(wrap, second);
    }
    while (lbl_803C79D4.transfer != 0) {
    }
    if (size != 0) {
        DvdStreamConsume(size);
    }
    return 1;
}

// .text:0x800AFD4C size:0x264
s32 MovieRingFill(void) {
    MovieRing* ring = &lbl_803C79D4;
    u32 size;

    if (ring->primed != 0) {
        return 1;
    }
    if (ring->size > ring->bytesWritten + 0x4000) {
        size = 0x4000;
    } else {
        size = ring->size - ring->bytesWritten;
    }
    streamToAram(size);
    if (lbl_803C79D4.bytesWritten >= ring->size) {
        MovieRingRefill(lbl_803C7A00.size);
        // A discarded read of the volatile counter; the target loads it here.
        lbl_803C79D4.bytesWritten;
        DvdStreamStop();
        while (lbl_803C6CF8.transfer.idle != 1) {
        }
        ring->primed = 1;
        return 1;
    }
    return 1;
}

// .text:0x800AFC10 size:0x13C
void MovieRingReset(void) {
    MovieBuffer* buf = &lbl_803C7A00;
    MovieRing* ring = &lbl_803C79D4;

    ring->writePos = ring->start;
    ring->readPos = ring->start;
    ring->bytesRead = 0;
    buf->writePos = (u32)buf->data;
    buf->readPos = (u32)buf->data;
    buf->available = 0;
    buf->consumed = 0;
    MovieRingRefill(buf->size);
}

// .text:0x800AFBF0 size:0x20
void MovieRingFreeAram(void) {
    AramStackFreeLow();
}
