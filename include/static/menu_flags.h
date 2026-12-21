#ifndef __STATIC_MENU_FLAGS_H_
#define __STATIC_MENU_FLAGS_H_

#include "mssbTypes.h"

// The team selection screen saves two lineups here. The menu reset
// clears exactly 0x3A bytes, including the last transition flag.
typedef struct MenuFlags {
    /* 0x00 */ u8 _00[5];
    /* 0x05 */ u8 _05;
    /* 0x06 */ u8 _06[2];
    /* 0x08 */ u8 _08[2];
    /* 0x0A */ u8 _0A[2];
    /* 0x0C */ s8 _0C[2];
    /* 0x0E */ u8 _0E;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ u8 _10;
    /* 0x11 */ u8 _11;
    /* 0x12 */ s16 lineup[2][9];
    /* 0x36 */ u8 _36;
    /* 0x37 */ u8 _37;
    /* 0x38 */ u8 _38;
    /* 0x39 */ u8 _39;
} MenuFlags; // size: 0x3A

extern MenuFlags lbl_803C5EA4;

#endif // !__STATIC_MENU_FLAGS_H_
