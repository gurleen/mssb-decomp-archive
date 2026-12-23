#include "Unknown/File_0x800a6304.h"
#include "string.h"

// .text:0x800A6304 size:0x50
void AramStackFreeHigh(void) {
    if (gAramHeap.highCount != 0) {
        gAramHeap.free += gAramHeap.high[gAramHeap.highCount].size;
        gAramHeap.high[gAramHeap.highCount].address = 0;
        gAramHeap.high[gAramHeap.highCount--].size = 0;
    }
}

// .text:0x800A6354 size:0x74
u32 AramStackAllocHigh(u32 size) {
    AramHeap* heap = &gAramHeap;
    u32 previous;
    u32 address;

    size = ALIGN_NEXT(size, 32);
    previous = heap->high[heap->highCount].address;
    heap->highCount++;
    address = heap->high[heap->highCount].address = previous - size;
    heap->high[heap->highCount].size = size;
    heap->free = address - (heap->low[heap->lowCount].address + heap->low[heap->lowCount].size);
    return heap->high[heap->highCount].address;
}

// .text:0x800A63C8 size:0x50
void AramStackFreeLow(void) {
    if (gAramHeap.lowCount != 0) {
        gAramHeap.free += gAramHeap.low[gAramHeap.lowCount].size;
        gAramHeap.low[gAramHeap.lowCount].address = 0;
        gAramHeap.low[gAramHeap.lowCount--].size = 0;
    }
}

// .text:0x800A6418 size:0x74
u32 AramStackAllocLow(u32 size) {
    AramHeap* heap = &gAramHeap;
    u32 previous;
    u32 address;

    size = ALIGN_NEXT(size, 32);
    previous = heap->low[heap->lowCount].address;
    address = previous + heap->low[heap->lowCount++].size;
    heap->low[heap->lowCount].address = address;
    heap->low[heap->lowCount].size = size;
    heap->free = heap->high[heap->highCount].address - (address + size);
    return heap->low[heap->lowCount].address;
}

// .text:0x800A648C size:0x54
void AramStackInit(void) {
    memset(&gAramHeap, 0, sizeof(gAramHeap));
    gAramHeap.low[0].address = 0x804000;
    gAramHeap.high[0].address = 0x1000000;
    gAramHeap.free = 0x7FC000;
}
