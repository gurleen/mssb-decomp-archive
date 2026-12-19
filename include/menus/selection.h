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

#endif // !__MENUS_SELECTION_H_
