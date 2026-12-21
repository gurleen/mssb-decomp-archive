#ifndef __GAME_SOUND_STATE_H_
#define __GAME_SOUND_STATE_H_

#include "musyx/musyx.h"

typedef struct {
    /* 0x0000 */ SND_LISTENER listener;
    /* 0x0090 */ SND_EMITTER emitters[100];
    /* 0x1FD0 */ u8 emitterType[100];
    /* 0x2034 */ u8 emitterActive[100];
    /* 0x2098 */ u8 _2098[100];
    /* 0x20FC */ u8 _20FC;
    /* 0x20FD */ u8 _20FD;
} GameEmitterState; // size: 0x2100

extern GameEmitterState lbl_3_common_bss_32B20;

#endif // !__GAME_SOUND_STATE_H_
