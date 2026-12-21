#ifndef __MENUS_SELECTION_H_
#define __MENUS_SELECTION_H_

#include "mssbTypes.h"

typedef struct MenuSelectionState {
    /* 0x0 */ u8 randomizing;
    /* 0x1 */ s8 countdown;
    /* 0x2 */ u8 _2;
    /* 0x3 */ u8 _3;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5;
    /* 0x6 */ u8 _6[2];
} MenuSelectionState;

extern MenuSelectionState lbl_803CBCD8;
extern u8 lbl_803CBCE0;

// Selection state shared by the team and four-port menus.
typedef struct MenuPortState {
    /* 0x00 */ s8 _00;
    /* 0x01 */ s8 _01;
    /* 0x02 */ s8 _02[10];
    /* 0x0C */ s32 _0C;
    union {
        /* 0x10 */ u8 _10[4];
        struct {
            /* 0x10 */ u8 _10Teams[2];
            /* 0x12 */ u8 _12[2];
        };
    };
    /* 0x14 */ u8 _14[4];
    /* 0x18 */ u8 _18;
    /* 0x19 */ u8 _19;
    /* 0x1A */ u8 _1A;
    /* 0x1B */ u8 _1B;
    /* 0x1C */ u8 _1C[4];
    /* 0x20 */ u8 _20;
    /* 0x21 */ s8 _21;
    /* 0x22 */ s8 _22;
    /* 0x23 */ u8 _23[2];
    /* 0x25 */ u8 _25[2];
    /* 0x27 */ s8 _27[4];
    /* 0x2B */ u8 _2B[2];
    /* 0x2D */ u8 _2D;
    /* 0x2E */ u8 _2E[2];
    /* 0x30 */ u8 _30[2];
    /* 0x32 */ u8 _32;
    /* 0x33 */ u8 _33[0x40 - 0x33];
    /* 0x40 */ u8 _40[2];
    /* 0x42 */ u8 _42[4];
    /* 0x46 */ u8 _46[4];
    /* 0x4A */ u8 _4A;
    /* 0x4B */ u8 _4B;
    /* 0x4C */ s8 _4C;
    /* 0x4D */ s8 _4D;
    /* 0x4E */ s8 _4E;
    /* 0x4F */ s8 _4F;
    /* 0x50 */ s8 _50;
    /* 0x51 */ s8 _51;
    /* 0x52 */ u8 _52[2];
} MenuPortState; // size: 0x54

typedef struct Slot0568 {
    /* 0x00 */ u8* _00;
    /* 0x04 */ u8 _04[0x60 - 0x4];
    /* 0x60 */ s8 _60;
    /* 0x61 */ s8 _61;
    /* 0x62 */ u8 _62[0x64 - 0x62];
} Slot0568; // size: 0x64

typedef struct {
    /* 0x0 */ u16 _0;
    /* 0x2 */ s16 _2;
    /* 0x4 */ s16 _4;
    /* 0x6 */ s8 _6;
    /* 0x7 */ s8 _7;
    /* 0x8 */ s8 _8;
    /* 0x9 */ s8 _9;
    /* 0xA */ u8 _A;
    /* 0xB */ u8 _B;
    /* 0xC */ u8 _C;
    /* 0xD */ u8 _D;
    /* 0xE */ u8 _E;
    /* 0xF */ u8 _F;
} MenuChoice; // size: 0x10

extern MenuPortState lbl_2_bss_100B8;
extern Slot0568 lbl_2_bss_101AC[4];
extern MenuChoice lbl_2_bss_1033C;

#endif // !__MENUS_SELECTION_H_
