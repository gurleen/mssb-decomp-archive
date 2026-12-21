#ifndef __STATIC_PAD_STATE_H_
#define __STATIC_PAD_STATE_H_

#include "mssbTypes.h"

typedef struct PadSticks {
    /* 0x0 */ s8 stickX;
    /* 0x1 */ s8 stickY;
    /* 0x2 */ s8 substickX;
    /* 0x3 */ s8 substickY;
} PadSticks;

typedef struct PadAnalog {
    /* 0x0 */ u8 triggerLeft;
    /* 0x1 */ u8 triggerRight;
    /* 0x2 */ u8 analogA;
    /* 0x3 */ u8 analogB;
} PadAnalog;

typedef struct PadState {
    /* 0x00 */ u16 held;
    /* 0x02 */ u16 pressed;
    /* 0x04 */ u16 repeat;
    /* 0x06 */ u16 prev;
    /* 0x08 */ s8 err;
    /* 0x09 */ u8 motorState;
    /* 0x0A */ u8 motorTime;
    /* 0x0B */ u8 motorCmd;
    /* 0x0C */ s8 repeatDelay;
    /* 0x0D */ s8 repeatTimer;
    /* 0x0E */ u8 _0E[2];
    /* 0x10 */ PadSticks sticks;
    /* 0x14 */ PadAnalog analog;
    /* 0x18 */ u32 dirs;
    /* 0x1C */ u8 _1C[4];
} PadState; // size: 0x20

extern PadState lbl_803C77B8[4];

#endif // !__STATIC_PAD_STATE_H_
