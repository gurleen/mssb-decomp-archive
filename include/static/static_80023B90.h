#ifndef __STATIC_STATIC_80023B90_H_
#define __STATIC_STATIC_80023B90_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "Dolphin/GX/GXTypes.h"

typedef struct LightDesc {
    /* 0x0 */ u16 height;
    /* 0x2 */ u16 pitch;
    /* 0x4 */ u16 yaw;
    /* 0x6 */ u8 r;
    /* 0x7 */ u8 g;
    /* 0x8 */ u8 b;
} LightDesc; // size: 0xA

typedef struct LightPos {
    /* 0x00 */ Vec pos;
    /* 0x0C */ GXColor color;
} LightPos; // size: 0x10

typedef struct LightSet {
    /* 0x0000 */ LightDesc lights[4];
    /* 0x0028 */ GXColor ambient;
} LightSet; // size: 0x2C

extern LightSet lbl_800F7478[14];
extern LightPos lbl_80367318[4];

void LightPolarToWorld(LightDesc* desc, LightPos* light);

#endif // !__STATIC_STATIC_80023B90_H_
