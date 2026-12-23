#ifndef __STATIC_SOUND_H_
#define __STATIC_SOUND_H_

#include "mssbTypes.h"

typedef struct SoundConfig {
    /* 0x00 */ u8 voices;
    /* 0x01 */ u8 music;
    /* 0x02 */ u8 sfx;
    /* 0x03 */ u8 studios;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u32 aramSize;
} SoundConfig; // size: 0xC

void soundQuit(void);
void initSound(SoundConfig* config, u8* aiStack, u8* heap, u32 heapSize);
void SndFreeNoOp(void* addr);
void SndFree(void* addr);
void* SndAlloc(u32 size);

#endif // !__STATIC_SOUND_H_
