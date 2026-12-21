#ifndef __CHALLENGE_SCENE_H_
#define __CHALLENGE_SCENE_H_

#include "mssbTypes.h"
#include "Dolphin/gd.h"
#include "Dolphin/mtx.h"

typedef struct Draw0138 {
    /* 0x00 */ u8 _00[0x4];
    /* 0x04 */ void (*_04)(void* arg0);
    /* 0x08 */ Mtx _08;
    /* 0x38 */ Mtx _38;
    /* 0x68 */ struct Layout0138* _68;
} Draw0138; // size: 0x6C

typedef struct Scene0138 {
    /* 0x000 */ Mtx _000;
    /* 0x030 */ u16 _030;
    /* 0x032 */ u16 _032;
    /* 0x034 */ f32 _034;
    /* 0x038 */ f32 _038;
    /* 0x03C */ Vec _03C;
    /* 0x048 */ Vec _048;
    /* 0x054 */ f32 _054;
    /* 0x058 */ void* _058;
    /* 0x05C */ Draw0138 _05C[4];
    /* 0x20C */ GDCurrentDL _20C;
    /* 0x21C */ void* _21C;
    /* 0x220 */ u32 _220;
    /* 0x224 */ void** _224;
    /* 0x228 */ s16 _228;
    /* 0x22A */ s16 _22A;
    /* 0x22C */ s16 _22C;
    /* 0x22E */ s16 _22E;
    /* 0x230 */ s8 _230;
    /* 0x231 */ s8 _231;
    /* 0x232 */ u8 _232;
    /* 0x233 */ s8 _233;
    /* 0x234 */ u8 _234;
    /* 0x235 */ s8 _235;
    /* 0x236 */ u8 _236[0x238 - 0x236];
    /* 0x238 */ s8 _238;
    /* 0x239 */ s8 _239;
    /* 0x23A */ u16 _23A;
    /* 0x23C */ s8 _23C;
} Scene0138; // size: 0x240

extern Scene0138 lbl_1_common_bss_472B4;

#endif // !__CHALLENGE_SCENE_H_
