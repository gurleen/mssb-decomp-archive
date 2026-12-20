#ifndef __STATIC_ANIM_STATE_H_
#define __STATIC_ANIM_STATE_H_

#include "mssbTypes.h"

typedef struct AnimClipSrc {
    /* 0x0 */ u16 length;
    /* 0x2 */ u16 keyCount;
    // The packed animation keys follow this header.
} AnimClipSrc;

typedef union AnimKey {
    u32 raw;
    struct {
        u32 flags : 4;
        u32 frame : 12;
        u32 value : 16;
    } f;
    // Blend tracks split the value into an easing percentage and a clip index.
    struct {
        u32 useEase : 1;
        u32 last : 1;
        u32 useOverride : 1;
        u32 _3 : 1;
        u32 frame : 12;
        u8 ease;
        u8 clip;
    } blend;
} AnimKey;

typedef struct AnimClip {
    /* 0x0 */ u16 length;
    /* 0x2 */ u16 keyCount;
    /* 0x4 */ AnimKey* keys;
} AnimClip; // size: 0x8

// Tracks the frame, key and remaining loops of one clip.
typedef struct AnimSub {
    /* 0x00 */ f32 frame;
    /* 0x04 */ f32 speed;
    /* 0x08 */ u16 _08;
    /* 0x0A */ u16 clipIndex;
    /* 0x0C */ u16 key;
    /* 0x0E */ s16 loops; // -1 loops forever
    /* 0x10 */ u8 _10;
    /* 0x11 */ u8 active : 1;
    /* 0x11 */ u8 _11_1 : 2;
    /* 0x11 */ u8 _11_3 : 2;
    /* 0x11 */ u8 _11_5 : 3;
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ s32 _14;
    /* 0x18 */ AnimClip clips[1];
} AnimSub; // size: 0x20

typedef struct AnimHdr {
    /* 0x0 */ u32 clipCount;
    /* 0x4 */ AnimClipSrc** clips;
    /* 0x8 */ s8** sets;
    /* 0xC */ u32 setCount;
} AnimHdr;

typedef struct AnimState {
    /* 0x00 */ AnimHdr* hdr;
    /* 0x04 */ AnimClipSrc** clips;
    /* 0x08 */ s8** sets;
    /* 0x0C */ AnimSub sub;
    /* 0x2C */ void* file;
    /* 0x30 */ s8* setPtrs[10];
    /* 0x58 */ s8 current;
    /* 0x59 */ u8 _59;
} AnimState; // size: 0x5C

#endif // !__STATIC_ANIM_STATE_H_
