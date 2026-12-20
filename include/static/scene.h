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

// The scene fader's state
typedef struct SceneState {
    /* 0x00 */ void* tex;
    /* 0x04 */ void* image;
    /* 0x08 */ u16 duration;
    /* 0x0A */ u8 _0A[0xC - 0xA];
    /* 0x0C */ u16 _0C;
    /* 0x0E */ u16 _0E;
    /* 0x10 */ u8 scene;
    /* 0x11 */ u8 next;
    /* 0x12 */ u8 _12;
    /* 0x13 */ u8 _13;
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 _17;
    /* 0x18 */ u8 _18;
    /* 0x19 */ u8 step;
    /* 0x1A */ u8 _1A;
    /* 0x1B */ u8 _1B;
} SceneState; // size: 0x1C

extern SceneGlobals lbl_80366158;
extern SceneState lbl_8037169C;

#endif // !__STATIC_SCENE_H_
