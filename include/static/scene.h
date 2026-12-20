#ifndef __STATIC_SCENE_H_
#define __STATIC_SCENE_H_

#include "types.h"

typedef struct SceneGlobals {
    /* 0x00 */ void* heapLo;
    /* 0x04 */ void* heapHi;
    /* 0x08 */ void* moduleHeapLo;
    /* 0x0C */ u32 resetCode;
    /* 0x10 */ u8 _10[0x1C - 0x10];
    /* 0x1C */ u8 _1C;
    /* 0x1D */ u8 _1D;
    /* 0x1E */ u8 _1E;
    /* 0x1F */ u8 rumble;
    /* 0x20 */ u8 _20;
    /* 0x21 */ u8 _21;
    /* 0x22 */ u8 _22;
    /* 0x23 */ u8 _23;
    /* 0x24 */ u8 _24;
    /* 0x25 */ u8 _25;
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
    /* 0x28 */ u8 _28;
    /* 0x29 */ u8 _29;
    /* 0x2A */ u8 _2A;
    /* 0x2B */ u8 _2B[0x30 - 0x2B];
} SceneGlobals;

extern SceneGlobals lbl_80366158;

#endif // !__STATIC_SCENE_H_
