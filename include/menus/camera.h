#ifndef MENUS_CAMERA_H
#define MENUS_CAMERA_H

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

typedef struct CameraPreset10C0 {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec target;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ f32 _20;
} CameraPreset10C0; // size: 0x24

typedef struct CameraBlend10C0 {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
} CameraBlend10C0; // size: 0x18

extern CameraPreset10C0 lbl_2_data_38E0[20];
extern CameraBlend10C0 lbl_2_data_3BB0[3];

typedef struct Light04B0 {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ Mtx _14;
    /* 0x44 */ u8 _44[0x48 - 0x44];
} Light04B0; // size: 0x48

typedef struct MenuView {
    /* 0x00 */ Mtx mtx;
    /* 0x30 */ u16 _30;
    /* 0x32 */ u16 _32;
    /* 0x34 */ f32 _34;
    /* 0x38 */ f32 _38;
    /* 0x3C */ Vec target;
    /* 0x48 */ Vec pos;
    /* 0x54 */ s32 _54;
} MenuView; // size: 0x58

typedef struct MenuZoomView {
    /* 0x00 */ Mtx mtx;
    /* 0x30 */ u16 _30;
    /* 0x32 */ u16 _32;
    /* 0x34 */ f32 _34;
    /* 0x38 */ f32 _38;
    /* 0x3C */ f32 zoom;
    /* 0x40 */ Vec target;
    /* 0x4C */ Vec pos;
    /* 0x58 */ s32 _58;
} MenuZoomView; // size: 0x5C

// Both cameras start with a view matrix. In menu_camera the zoom at 0x3C
// moves the target and position vectors four bytes later than in menu_view.
typedef union MenuCamera {
    Mtx mtx;
    MenuView compact;
    MenuZoomView withZoom;
} MenuCamera;

extern MenuView lbl_2_bss_1010C;
extern Light04B0 lbl_2_bss_10164;
extern MenuCamera lbl_2_bss_1A81D4;

#endif // MENUS_CAMERA_H
