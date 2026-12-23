#ifndef __GAME_ROSTER_STATE_H_
#define __GAME_ROSTER_STATE_H_

#include "mssbTypes.h"

typedef struct {
    /* 0x0 */ s8 _0;
    /* 0x1 */ s8 _1;
} ScoutFlagProgress; // size: 0x2

typedef struct {
    /* 0x0 */ s8 _0;
    /* 0x1 */ s8 _1;
    /* 0x2 */ s8 _2;
    /* 0x3 */ s8 _3;
    /* 0x4 */ s8 _4;
} ScoutFlagAward; // size: 0x5

typedef struct {
    /* 0x00 */ ScoutFlagProgress _00[9];
    /* 0x12 */ ScoutFlagAward _12[9];
    /* 0x3F */ u8 _3F;
    /* 0x40 */ s16 _40;
    /* 0x42 */ s16 _42;
    /* 0x44 */ s16 _44;
    /* 0x46 */ u8 _46;
    /* 0x47 */ u8 _47;
    /* 0x48 */ u8 _48;
    /* 0x49 */ s8 _49;
    /* 0x4A */ s8 _4A;
    /* 0x4B */ u8 _4B[0x4E - 0x4B];
} StarMissionPlayState; // size: 0x4E

extern StarMissionPlayState lbl_3_common_bss_37400;

#endif // !__GAME_ROSTER_STATE_H_
