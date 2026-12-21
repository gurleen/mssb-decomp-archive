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

void fn_800A6304(void);
u32 fn_800A6354(u32 size);
void fn_800A63C8(void);
u32 fn_800A6418(u32 size);
void fn_800A648C(void);

#endif
