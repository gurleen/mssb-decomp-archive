#ifndef __STATIC_MENU_TRANSITION_H_
#define __STATIC_MENU_TRANSITION_H_

#include "mssbTypes.h"

typedef struct MenuTransition {
    /* 0x0 */ u16 fontLoadStep;
    /* 0x2 */ u8 _2;
    /* 0x3 */ u8 _3;
    /* 0x4 */ u8 _4;
} MenuTransition;

extern MenuTransition lbl_803CBD24;

#endif // !__STATIC_MENU_TRANSITION_H_
