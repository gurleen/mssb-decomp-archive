#ifndef __GAME_HUD_H_
#define __GAME_HUD_H_

#include "mssbTypes.h"
#include "static/spani_work.h"

typedef struct UnkTask1770 {
    union {
        /* 0x00 */ void (*update)(void);
        /* 0x00 */ SpaniTask sprites;
    };
    /* 0x18 */ u16 _18;
    /* 0x1A */ u16 _1A;
    /* 0x1C */ u16 _1C[4];
} UnkTask1770;

typedef struct {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u16 _2;
    /* 0x4 */ u16 _4[8];
} PauseLayout; // size: 0x14

typedef struct {
    /* 0x0 */ u16 count;
    /* 0x2 */ u16 frame;
    /* 0x4 */ u16 icons[7];
} PauseOptions; // size: 0x12

extern struct {
    /* 0x00 */ u8 _00[0x96];
    /* 0x96 */ u8 _96;
    /* 0x97 */ u8 _97;
    /* 0x98 */ u8 _98;
    /* 0x99 */ u8 _99;
    /* 0x9A */ u8 _9A;
    /* 0x9B */ u8 _9B;
    /* 0x9C */ u8 _9C;
    /* 0x9D */ u8 _9D;
    /* 0x9E */ u8 _9E;
    /* 0x9F */ u8 _9F;
    /* 0xA0 */ u8 _A0;
    /* 0xA1 */ u8 _A1;
    /* 0xA2 */ u8 _A2;
    /* 0xA3 */ u8 _A3;
    /* 0xA4 */ u8 _A4;
    /* 0xA5 */ u8 _A5;
    /* 0xA6 */ u8 _A6;
    /* 0xA7 */ u8 _A7;
    /* 0xA8 */ u8 _A8;
    /* 0xA9 */ u8 _A9;
    /* 0xAA */ u8 _AA;
    /* 0xAB */ u8 _AB;
    /* 0xAC */ u8 _AC;
    /* 0xAD */ u8 _AD;
    /* 0xAE */ u8 _AE;
    /* 0xAF */ u8 _AF;
    /* 0xB0 */ u8 _B0;
    /* 0xB1 */ u8 _B1;
    /* 0xB2 */ u8 _B2;
    /* 0xB3 */ u8 _B3;
    /* 0xB4 */ u8 _B4;
    /* 0xB5 */ u8 _B5;
    /* 0xB6 */ u8 _B6;
    /* 0xB7 */ u8 _B7;
    /* 0xB8 */ u8 _B8;
    /* 0xB9 */ u8 _B9;
    /* 0xBA */ u8 _BA;
    /* 0xBB */ u8 _BB;
    /* 0xBC */ u8 _BC;
    /* 0xBD */ u8 _BD;
    /* 0xBE */ u8 _BE;
    /* 0xBF */ u8 _BF;
    /* 0xC0 */ u8 _C0;
    /* 0xC1 */ u8 _C1;
    /* 0xC2 */ u8 _C2;
    /* 0xC3 */ u8 _C3;
    /* 0xC4 */ u8 _C4;
    /* 0xC5 */ u8 _C5;
    /* 0xC6 */ u8 _C6;
    /* 0xC7 */ u8 _C7;
    /* 0xC8 */ u8 _C8;
    /* 0xC9 */ u8 _C9;
    /* 0xCA */ u8 _CA;
    /* 0xCB */ u8 _CB;
    /* 0xCC */ u8 _CC;
    /* 0xCD */ u8 _CD;
    /* 0xCE */ u8 _CE;
    /* 0xCF */ u8 _CF;
    /* 0xD0 */ u8 _D0;
    /* 0xD1 */ u8 _D1;
    /* 0xD2 */ u8 _D2;
    /* 0xD3 */ u8 _D3;
    /* 0xD4 */ u8 _D4;
    /* 0xD5 */ u8 _D5;
    /* 0xD6 */ u8 _D6;
    /* 0xD7 */ u8 _D7;
    /* 0xD8 */ u8 _D8;
    /* 0xD9 */ u8 _D9;
    /* 0xDA */ u8 _DA;
} lbl_3_common_bss_32724;

extern struct {
    /* 0x000 */ s32 _000;
    /* 0x004 */ u8 _004[0xC - 0x4];
    /* 0x00C */ s16 _00C;
    /* 0x00E */ u8 _00E[0x12 - 0xE];
    /* 0x012 */ s16 _012;
    /* 0x014 */ u8 _014[0x1D0 - 0x14];
    /* 0x1D0 */ u8 _1D0;
    /* 0x1D1 */ u8 _1D1;
    /* 0x1D2 */ u8 _1D2;
    /* 0x1D3 */ u8 _1D3;
    /* 0x1D4 */ u8 _1D4;
    /* 0x1D5 */ u8 _1D5;
    /* 0x1D6 */ u8 _1D6[0x1D9 - 0x1D6];
    /* 0x1D9 */ u8 _1D9;
    /* 0x1DA */ s8 _1DA;
    /* 0x1DB */ u8 _1DB[0x221 - 0x1DB];
    /* 0x221 */ u8 _221;
    /* 0x222 */ u8 _222[0x23F - 0x222];
    /* 0x23F */ u8 _23F[2];
} lbl_3_common_bss_34C90;

extern void* lbl_803CC1B8;

extern struct {
    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _01[0x8 - 0x1];
    /* 0x08 */ u8 _08;
    /* 0x09 */ u8 _09;
    /* 0x0A */ u8 _0A[0x26 - 0xA];
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
} lbl_8034E978;

extern SpaniDesc lbl_3_data_D648[11];
extern SpaniDesc lbl_3_data_D7A8[2];
extern PauseLayout lbl_3_data_D7E8[6];
extern PauseOptions lbl_3_data_D860[19];
extern u8 lbl_3_data_D9B8[6][7];
extern SpaniDesc lbl_3_data_D9E4[3];
extern u16 lbl_3_data_DA44[2][3];
extern SpaniDesc lbl_3_data_DA50[52];
extern u16 lbl_3_data_E0D0[8];

#endif // !__GAME_HUD_H_
