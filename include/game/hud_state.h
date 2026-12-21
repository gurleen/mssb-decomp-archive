#ifndef __GAME_HUD_STATE_H_
#define __GAME_HUD_STATE_H_

#include "static/anim_state.h"

struct TexSet3880;
struct sHdr;

// The minigame loader populates the model, texture and animation pointers.
// The at-bat and replay code also use the HUD fields beginning at 0x90.
typedef struct {
    /* 0x00 */ void* files[1];
    /* 0x04 */ AnimState states[1];
    /* 0x60 */ struct sHdr* skin;
    /* 0x64 */ struct TexSet3880* textures[3];
    /* 0x70 */ void* animations[3];
    /* 0x7C */ u8 _7C[0x90 - 0x7C];
    /* 0x90 */ s16 _90;
    /* 0x92 */ s16 _92;
    /* 0x94 */ u8 _94[2];
    /* 0x96 */ u8 _96;
    /* 0x97 */ u8 _97;
    /* 0x98 */ u8 _98;
    /* 0x99 */ u8 _99;
    /* 0x9A */ u8 _9A;
    /* 0x9B */ u8 _9B;
    /* 0x9C */ u8 _9C;
    /* 0x9D */ u8 _9D;
    /* 0x9E */ s16 _9E;
    /* 0xA0 */ s16 _A0;
    /* 0xA2 */ s16 _A2;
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
    /* 0xB9 */ s8 _B9;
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
    /* 0xDB */ u8 _DB;
    /* 0xDC */ u8 _DC;
} GameHudState; // size: 0xE0

extern GameHudState lbl_3_common_bss_32724;

#endif // !__GAME_HUD_STATE_H_
