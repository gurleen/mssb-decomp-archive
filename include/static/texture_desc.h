#ifndef __STATIC_TEXTURE_DESC_H_
#define __STATIC_TEXTURE_DESC_H_

#include "mssbTypes.h"

typedef struct TextureDesc {
    /* 0x00 */ void* image;
    /* 0x04 */ void* tlut;
    /* 0x08 */ u16 height;
    /* 0x0A */ u16 width;
    /* 0x0C */ u8 wrapS;
    /* 0x0D */ u8 wrapT;
    /* 0x0E */ u8 minFilter;
    /* 0x0F */ u8 magFilter;
    /* 0x10 */ f32 lodBias;
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 minLOD;
    /* 0x16 */ u8 maxLOD;
    /* 0x17 */ u8 format;
    /* 0x18 */ u16 tlutCount;
    /* 0x1A */ u8 tlutFormat;
    /* 0x1B */ u8 _1B;
    /* 0x1C */ u16 _1C; // in a texture file, the index of the entry that holds this one's header
    /* 0x1E */ u8 _1E[0x20 - 0x1E];
} TextureDesc; // size: 0x20

#endif // !__STATIC_TEXTURE_DESC_H_
