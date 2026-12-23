#ifndef __STATIC_SPANI_DESC_H_
#define __STATIC_SPANI_DESC_H_

#include "types.h"

typedef struct SpaniColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} SpaniColor;

// SlotTaskCreate stops at a descriptor whose _00 is 3.
typedef struct SpaniDesc {
    /* 0x00 */ u16 _00;
    /* 0x02 */ u16 _02;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ SpaniColor color;
    /* 0x10 */ u8 _10;
    /* 0x11 */ u8 _11;
    /* 0x12 */ s16 _12; // index of the parent in the list, 0xFF for none
    /* 0x14 */ u8 _14; // id in gSpaniBankIds
    /* 0x15 */ u8 _15[0x18 - 0x15];
    /* 0x18 */ f32 _18;
    /* 0x1C */ u8 _1C;
    /* 0x1D */ u8 _1D;
    /* 0x1E */ s16 _1E;
} SpaniDesc; // size: 0x20

#endif // !__STATIC_SPANI_DESC_H_
