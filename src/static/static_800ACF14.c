#include "static/static_800ACF14.h"

// A heap that allocates from both ends of one arena; each block keeps the
// previous end and its own size in the 8 bytes before it.
typedef struct HeapBlock {
    /* 0x0 */ u8* prev;
    /* 0x4 */ u32 size;
} HeapBlock;

typedef struct Heap {
    /* 0x0 */ u32 free;
    /* 0x4 */ u8* lo;
    /* 0x8 */ u8* hi;
} Heap;

extern Heap lbl_803C7898;

// .text:0x800AD054 size:0x1C
void fn_800AD054(void* lo, void* hi) {
    lbl_803C7898.lo = lo;
    lbl_803C7898.hi = hi;
    lbl_803C7898.free = (u8*)hi - (u8*)lo;
}

// .text:0x800AD038 size:0x1C
void fn_800AD038(void* lo) {
    lbl_803C7898.lo = lo;
    lbl_803C7898.free = lbl_803C7898.hi - (u8*)lo;
}

// .text:0x800AD01C size:0x1C
void fn_800AD01C(void* hi) {
    lbl_803C7898.hi = hi;
    lbl_803C7898.free = (u8*)hi - lbl_803C7898.lo;
}

// .text:0x800ACFD0 size:0x4C
void* _OSAllocFromHeap(s32 align, u32 size) {
    u8* lo;
    u8* hi;
    u8* p;
    HeapBlock* hdr;
    u32 length;
    u32 avail;
    u32 offset;
    u32 end;

    end = ALIGN_NEXT(size, 4);
    hi = lbl_803C7898.hi;
    lo = lbl_803C7898.lo;
    p = (u8*)(-align & ((u32)lo + align + 7));
    hdr = (HeapBlock*)p - 1;
    offset = p - lo;
    length = offset + end;
    end += (u32)p;
    avail = hi - (u8*)end;
    hdr->prev = lo;
    hdr->size = length;
    lbl_803C7898.free = avail;
    lbl_803C7898.lo = (u8*)end;
    return p;
}

// .text:0x800ACFB0 size:0x20
void fn_800ACFB0(void* ptr) {
    lbl_803C7898.lo = ((HeapBlock*)ptr)[-1].prev;
    lbl_803C7898.free = lbl_803C7898.hi - lbl_803C7898.lo;
}

// .text:0x800ACF78 size:0x38
void fn_800ACF78(void* ptr, u32 size) {
    u8* start;
    u32 offset;

    size = ALIGN_NEXT(size, 4);
    offset = (u8*)ptr - (start = ((HeapBlock*)ptr)[-1].prev);
    size += offset;
    lbl_803C7898.lo = start + size;
    lbl_803C7898.free = lbl_803C7898.hi - lbl_803C7898.lo;
    ((HeapBlock*)ptr)[-1].size = size;
}

// .text:0x800ACF34 size:0x44
void* fn_800ACF34(s32 align, u32 size) {
    u8* hi = lbl_803C7898.hi;
    u8* lo = lbl_803C7898.lo;
    u8* p;
    HeapBlock* hdr;
    u32 length;
    u32 avail;

    size = ALIGN_NEXT(size, 4);
    p = (u8*)(-align & (u32)(hi - size));
    hdr = (HeapBlock*)p - 1;
    length = hi - (u8*)hdr;
    avail = (u8*)hdr - lo;
    hdr->prev = hi;
    hdr->size = length;
    lbl_803C7898.free = avail;
    lbl_803C7898.hi = (u8*)hdr;
    return p;
}

// .text:0x800ACF14 size:0x20
void fn_800ACF14(void* ptr) {
    lbl_803C7898.hi = ((HeapBlock*)ptr)[-1].prev;
    lbl_803C7898.free = lbl_803C7898.hi - lbl_803C7898.lo;
}
