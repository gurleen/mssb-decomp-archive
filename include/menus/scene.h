#ifndef __MENUS_SCENE_H_
#define __MENUS_SCENE_H_

#include "mssbTypes.h"

typedef struct MenuSceneState {
    /* 0x00 */ u16 phase;
    /* 0x02 */ u16 step;
    /* 0x04 */ u16 substep;
    /* 0x06 */ u16 previousStep;
    /* 0x08 */ u16 previousSubstep;
    /* 0x0A */ u8 _0A[2];
    /* 0x0C */ u16 buttons[2];
    /* 0x10 */ u8 consumed;
    /* 0x11 */ u8 _11[0x30 - 0x11];
    /* 0x30 */ s16 _30;
    /* 0x32 */ s16 _32;
    /* 0x34 */ u8 _34;
    /* 0x35 */ u8 _35[3];
} MenuSceneState; // size: 0x38

// State passed between menu selection and transition callbacks.
typedef struct MenuSceneTransition {
    /* 0x0 */ u8 step;
    /* 0x1 */ u8 selection;
    /* 0x2 */ u8 _2;
    /* 0x3 */ u8 _3;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5;
} MenuSceneTransition;

extern MenuSceneTransition lbl_803CBBC4;
extern MenuSceneState* lbl_803CBBCC;
extern MenuSceneState lbl_800E877C;
extern MenuSceneState* lbl_2_bss_1A823C;

#endif // !__MENUS_SCENE_H_
