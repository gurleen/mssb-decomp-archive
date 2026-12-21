#ifndef __GAME_PITCHING_STATE_H_
#define __GAME_PITCHING_STATE_H_

#include "mssbTypes.h"

typedef struct {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x2 */ s8 _2;
    /* 0x3 */ s8 _3;
    /* 0x4 */ s8 _4;
} PitcherGameState; // size: 0x5

extern s8 lbl_3_common_bss_32888[2][100];
extern PitcherGameState lbl_3_common_bss_32A38[2][9];

#endif // !__GAME_PITCHING_STATE_H_
