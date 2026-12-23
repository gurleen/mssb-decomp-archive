#ifndef __UNKNOWN_FILE_0X800A6304_H_
#define __UNKNOWN_FILE_0X800A6304_H_

#include "types.h"

typedef struct AramBlock {
    u32 address;
    u32 size;
} AramBlock;

typedef struct AramHeap {
    /* 0x000 */ u32 free;
    /* 0x004 */ u32 lowCount;
    /* 0x008 */ u32 highCount;
    /* 0x00C */ AramBlock low[32];
    /* 0x10C */ AramBlock high[32];
} AramHeap;

extern AramHeap gAramHeap;

void AramStackFreeHigh(void);
u32 AramStackAllocHigh(u32 size);
void AramStackFreeLow(void);
u32 AramStackAllocLow(u32 size);
void AramStackInit(void);

#endif
