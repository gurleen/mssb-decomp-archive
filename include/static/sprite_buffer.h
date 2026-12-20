#ifndef __STATIC_SPRITE_BUFFER_H_
#define __STATIC_SPRITE_BUFFER_H_

#include "mssbTypes.h"
#include "static/static_80009E94.h"
#include "static/static_8000BA3C.h"

typedef struct SpriteVertex {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ u32 color;
    /* 0x10 */ s16 u;
    /* 0x12 */ s16 v;
} SpriteVertex; // size: 0x14

typedef struct ShapeParams {
    /* 0x00 */ Mtx mtx;
    /* 0x30 */ u8 _30[0x40 - 0x30];
    /* 0x40 */ f32 radius;
    /* 0x44 */ f32 _44;
    /* 0x48 */ u32 color0;
    /* 0x4C */ u32 color1;
    /* 0x50 */ s16 _50;
    /* 0x52 */ s16 _52;
    /* 0x54 */ u8 _54;
    /* 0x55 */ u8 _55;
} ShapeParams;

typedef struct SpriteBuffer {
    union {
        /* 0x00 */ SpriteVertex v[4];
        /* 0x00 */ ShapeParams shape;
    };
    /* 0x58 */ u8 _58[0x64 - 0x58];
    /* 0x64 */ MtxPtr mtx;
    union {
        /* 0x68 */ u32 color;
        /* 0x68 */ u8 rgba[4];
    };
    /* 0x6C */ SpriteNest* nest;
    /* 0x70 */ struct TexFile* tex;
    /* 0x74 */ u8 _74[0x78 - 0x74];
    /* 0x78 */ struct SpriteDesc* sprite;
    /* 0x7C */ u16 flag;
    /* 0x7E */ u8 _7E;
    /* 0x7F */ u8 _7F;
    /* 0x80 */ u8 _80[0x84 - 0x80];
    /* 0x84 */ u32 (*callback)(struct SpriteBuffer* buf);
    /* 0x88 */ SpriteNestCallback nestCallback;
    /* 0x8C */ u8 _8C[0x90 - 0x8C];
} SpriteBuffer; // size: 0x90

extern SpriteBuffer lbl_80366188;

#endif // !__STATIC_SPRITE_BUFFER_H_
