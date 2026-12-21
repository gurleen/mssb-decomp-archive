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

void fn_800ACF14(void* ptr);
void* fn_800ACF34(s32 align, u32 size);
void fn_800ACF78(void* ptr, u32 size);
void fn_800ACFB0(void* ptr);
void* _OSAllocFromHeap(s32 align, u32 size);
void fn_800AD01C(void* hi);
void fn_800AD038(void* lo);
void fn_800AD054(void* lo, void* hi);

#endif // !__STATIC_STATIC_800ACF14_H_
