#ifndef __GAME_PAUSE_STATE_H_
#define __GAME_PAUSE_STATE_H_

#include "mssbTypes.h"

typedef struct {
    /* 0x0 */ s16 roster;
    /* 0x2 */ s16 newRoster;
    /* 0x4 */ s16 position;
    /* 0x6 */ s16 newPosition;
} PositionChange; // size: 0x8

typedef struct GamePauseState {
    /* 0x000 */ s32 _000;
    /* 0x004 */ u16 _004;
    /* 0x006 */ u16 _006;
    /* 0x008 */ u16 _008;
    /* 0x00A */ s16 _00A;
    /* 0x00C */ s16 _00C;
    /* 0x00E */ s16 _00E;
    /* 0x010 */ s16 _010;
    /* 0x012 */ s16 _012;
    /* 0x014 */ PositionChange changes[2][10];
    /* 0x0B4 */ u8 _0B4[0x168 - 0xB4];
    /* 0x168 */ s16 _168[2][10][2];
    /* 0x1B8 */ u8 _1B8[0x1D0 - 0x1B8];
    /* 0x1D0 */ u8 _1D0;
    /* 0x1D1 */ u8 _1D1;
    /* 0x1D2 */ u8 _1D2;
    /* 0x1D3 */ u8 _1D3;
    /* 0x1D4 */ u8 _1D4;
    /* 0x1D5 */ u8 _1D5;
    /* 0x1D6 */ u8 _1D6;
    /* 0x1D7 */ u8 _1D7;
    /* 0x1D8 */ u8 _1D8;
    /* 0x1D9 */ u8 _1D9;
    /* 0x1DA */ s8 _1DA;
    /* 0x1DB */ u8 _1DB;
    /* 0x1DC */ u8 _1DC;
    /* 0x1DD */ u8 _1DD[0x201 - 0x1DD];
    /* 0x201 */ u8 _201;
    /* 0x202 */ u8 _202[2];
    /* 0x204 */ u8 _204[2];
    /* 0x206 */ s8 _206;
    /* 0x207 */ u8 _207;
    /* 0x208 */ u8 _208;
    /* 0x209 */ u8 _209;
    /* 0x20A */ u8 _20A[2][9];
    /* 0x21C */ u8 _21C[2];
    /* 0x21E */ u8 _21E[2];
    /* 0x220 */ u8 _220;
    /* 0x221 */ u8 _221;
    /* 0x222 */ u8 _222;
    /* 0x223 */ u8 _223[0x23F - 0x223];
    /* 0x23F */ u8 _23F[2];
    /* 0x241 */ u8 _241;
    /* 0x242 */ s16 _242[9];
    /* 0x254 */ s16 _254;
    /* 0x256 */ s16 _256;
    /* 0x258 */ s16 _258;
    /* 0x25A */ s16 _25A;
    /* 0x25C */ s16 _25C;
    /* 0x25E */ s16 _25E;
    /* 0x260 */ u8 _260;
    /* 0x261 */ u8 _261[3];
} GamePauseState; // size: 0x264

extern GamePauseState lbl_3_common_bss_34C90;

#endif // !__GAME_PAUSE_STATE_H_
