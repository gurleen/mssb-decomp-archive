#ifndef __STATIC_MOVIE_STREAM_H_
#define __STATIC_MOVIE_STREAM_H_

#include "types.h"
#include "Dolphin/ar.h"

// The DVD stream fills a ring in ARAM. The decoder reads from a smaller
// circular buffer in main memory, refilled in cache-line multiples.
typedef struct MovieRing {
    /* 0x00 */ u32 start;
    /* 0x04 */ u32 end;
    /* 0x08 */ u32 readPos;
    /* 0x0C */ u32 writePos;
    /* 0x10 */ u32 size;
    /* 0x14 */ u32 available;
    /* 0x18 */ volatile u32 writeSize;
    /* 0x1C */ volatile u32 bytesWritten;
    /* 0x20 */ volatile u32 bytesRead;
    /* 0x24 */ volatile u32 readSize;
    /* 0x28 */ u8 primed;
    /* 0x29 */ volatile u8 transfer;
} MovieRing; // size: 0x2C

typedef struct MovieBuffer {
    /* 0x00 */ u8* streamStart;
    /* 0x04 */ u32 streamSize;
    /* 0x08 */ void* data;
    /* 0x0C */ u32 end;
    /* 0x10 */ u32 readPos;
    /* 0x14 */ u32 writePos;
    /* 0x18 */ u32 size;
    /* 0x1C */ u32 available;
    /* 0x20 */ u32 consumed;
} MovieBuffer; // size: 0x24

extern ARQRequest lbl_803C7994[2];

typedef struct MovieReadQueue {
    ARQRequest requests[2];
#ifdef __MWERKS__
    // Extra common storage in the original link. See docs/common_bss.md.
    u8 reserved[sizeof(lbl_803C7994) + sizeof(MovieRing) + sizeof(MovieBuffer)];
#endif
} MovieReadQueue;

extern MovieReadQueue lbl_803C78C4;
extern MovieRing lbl_803C79D4;
extern MovieBuffer lbl_803C7A00;
extern u32 lbl_803CC1AC;

#endif // __STATIC_MOVIE_STREAM_H_
