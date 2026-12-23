#ifndef MENUS_MAP_DATA_H
#define MENUS_MAP_DATA_H

#include "mssbTypes.h"
#include "Dolphin/vec.h"

typedef struct MenuStageTimes {
    /* 0x0 */ s16 _0;
    /* 0x2 */ s16 _2;
    /* 0x4 */ s16 _4;
} MenuStageTimes;

typedef struct {
    /* 0x00 */ Vec _00;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ s32 _10;
} MenuMapSpot; // size: 0x14

// Frames _00 through _04 show caption _08. A value of -1 ends the list.
typedef struct {
    /* 0x0 */ s32 _00;
    /* 0x4 */ s32 _04;
    /* 0x8 */ s32 _08;
} MenuCaptionCue; // size: 0xC

typedef struct {
    /* 0x0 */ s16 _0;
    /* 0x2 */ s16 _2;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5;
} AnimEntry0B08; // size: 0x6

typedef struct MenuSlot0788 {
    /* 0x0 */ u8 _0[0x2];
    /* 0x2 */ u8 _2;
    /* 0x3 */ u8 _3;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5[0x7 - 0x5];
    /* 0x7 */ u8 _7;
    /* 0x8 */ u8 _8;
    /* 0x9 */ u8 _9;
} MenuSlot0788; // size: 0xA

extern u8 lbl_2_data_2E40[4];
extern s16 lbl_2_data_2E44[4][4];
extern u8 lbl_2_data_2E64[8];
extern s16 lbl_2_data_2E6C[10];
extern MenuStageTimes lbl_2_data_2E80[6];
extern Vec lbl_2_data_2EA4[57];
extern Vec lbl_2_data_3150[6];
extern MenuMapSpot lbl_2_data_3198[42];
extern MenuCaptionCue lbl_2_data_34E0[2][8];
extern s32 lbl_2_data_35A0[63];
extern MenuMapSpot lbl_2_data_369C[4];
extern s16 lbl_2_data_36EC[20];
extern s16 lbl_2_data_3714[20];
extern s16 lbl_2_data_373C[20];
extern s16 lbl_2_data_3764[20][4];
extern f32 lbl_2_data_3804[5][3];
extern s32 lbl_2_data_3840[5][3];
extern s32 lbl_2_data_387C[5][3];
extern s32 lbl_2_data_38B8;
extern s32 lbl_2_data_38BC[1];
extern s16 lbl_2_data_38C0[6];
extern s16 lbl_2_data_38CC[10];
extern s16 lbl_2_data_3C20[5];
extern s16* lbl_2_data_3C2C[5];
extern s32 lbl_2_data_3C40[7];
extern s32 lbl_2_data_3C5C[7];
extern AnimEntry0B08 lbl_2_data_3C84[10];
extern u8 lbl_2_data_3CC0[8];
extern u8 lbl_2_data_3CC8[8];
extern u8 lbl_2_data_3CD0[16];
extern u8 lbl_2_data_3CE0[8];
extern s16 lbl_2_data_3CE8[6][6];
extern s16 lbl_2_data_3D30[51][4];
extern s16 lbl_2_data_3EC8[6];
extern s16 lbl_2_data_3ED4[6];
extern s16 lbl_2_data_3EE0[6];
extern s16 lbl_2_data_3EEC[2];
extern s16 lbl_2_data_3EF0[2];
extern f32 lbl_2_data_3EF4[6];
extern f32 lbl_2_data_3F0C[8];
extern f32 lbl_2_data_3F2C[6];
extern f32 lbl_2_data_3F44[6];
extern f32 lbl_2_data_3F5C;
extern u8 lbl_2_data_3F60[6][9];
extern MenuSlot0788 lbl_2_data_3F98[6][51];

#endif
