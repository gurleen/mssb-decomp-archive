#ifndef __STATIC_TEXT_STATE_H_
#define __STATIC_TEXT_STATE_H_

#include "mssbTypes.h"

typedef struct TextBox {
    /* 0x00 */ void* _00;
    /* 0x04 */ u16* text;
    /* 0x08 */ s32 _08;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ u16 x;
    /* 0x12 */ u16 y;
    /* 0x14 */ s16 _14;
    /* 0x16 */ s16 _16;
    /* 0x18 */ s16 _18[4];
    /* 0x20 */ s16 _20[4];
    /* 0x28 */ s16 charLimit;
    /* 0x2A */ u8 state;
    /* 0x2B */ u8 group;
    /* 0x2C */ u8 font;
    /* 0x2D */ s8 spacing;
    /* 0x2E */ s8 _2E;
    /* 0x2F */ u8 alignX;
    /* 0x30 */ u8 alignY;
    /* 0x31 */ u8 delay;
    /* 0x32 */ u8 timer;
    /* 0x33 */ u8 _33;
    /* 0x34 */ u8 doneTyping;
    /* 0x35 */ u8 _35;
    /* 0x36 */ u8 _36;
    /* 0x37 */ u8 _37;
} TextBox; // size: 0x38

typedef struct TextSlot {
    /* 0x0 */ struct TextModel* model;
    /* 0x4 */ u16 box;
    /* 0x6 */ u16 _06;
} TextSlot; // size: 0x8

typedef struct FontInfo {
    /* 0x00 */ s32 _00;
    /* 0x04 */ u16* _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ u8 _0C[0x14 - 0xC];
    /* 0x14 */ u16* _14;
    /* 0x18 */ s32 _18;
    /* 0x1C */ u16* _1C;
} FontInfo;

typedef struct FontHeader {
    /* 0x00 */ s32 _00;
    /* 0x04 */ FontInfo info;
} FontHeader;

typedef struct RelocTable {
    /* 0x0 */ u16 count;
    /* 0x2 */ u16 _02;
    // FixupOffsetTable converts the offsets to pointers in place.
    union {
        /* 0x4 */ u32 offsets[1];
        /* 0x4 */ u16* strings[1];
    };
} RelocTable;

typedef struct TextState {
    /* 0x000 */ TextBox boxes[30];
    /* 0x690 */ TextSlot slots[30];
    /* 0x780 */ u32* _780;
    /* 0x784 */ struct TexFile* textures[4];
    /* 0x794 */ struct TexFile* icons;
    /* 0x798 */ RelocTable* fonts[7];
    /* 0x7B4 */ FontInfo* info;
    /* 0x7B8 */ void* _7B8[4];
    /* 0x7C8 */ void* _7C8[9];
    /* 0x7EC */ u16* _7EC;
    /* 0x7F0 */ s32 _7F0;
    /* 0x7F4 */ u16* _7F4;
    /* 0x7F8 */ s32 _7F8;
    /* 0x7FC */ u8 _7FC;
    /* 0x7FD */ u8 _7FD;
    /* 0x7FE */ u8 mask;
    /* 0x7FF */ u8 _7FF;
} TextState; // size: 0x800

extern TextState lbl_80366B18;
extern u16 lbl_80366218[0x480];

void FixupOffsetTable(RelocTable* table);

#endif // !__STATIC_TEXT_STATE_H_
