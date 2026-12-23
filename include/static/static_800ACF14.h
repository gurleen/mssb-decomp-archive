#ifndef __STATIC_STATIC_800ACF14_H_
#define __STATIC_STATIC_800ACF14_H_

#include "mssbTypes.h"

// The game and sound heaps keep this header immediately before each payload.
typedef struct HeapBlock {
    /* 0x0 */ u8* prev;
    /* 0x4 */ u32 size;
} HeapBlock;

typedef struct GameHeap {
    /* 0x0 */ u32 free;
    /* 0x4 */ u8* lo;
    /* 0x8 */ u8* hi;
} GameHeap;

extern GameHeap lbl_803C7898;

void HeapFreeHigh(void* ptr);
void* HeapAllocHigh(s32 align, u32 size);
void HeapResizeLow(void* ptr, u32 size);
void HeapFreeLow(void* ptr);
void* _OSAllocFromHeap(s32 align, u32 size);
void HeapSetHigh(void* hi);
void HeapSetLow(void* lo);
void HeapSetBounds(void* lo, void* hi);

#endif // !__STATIC_STATIC_800ACF14_H_
