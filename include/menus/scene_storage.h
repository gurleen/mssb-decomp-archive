#ifndef MENUS_SCENE_STORAGE_H
#define MENUS_SCENE_STORAGE_H

#include "mssbTypes.h"

extern u8 lbl_2_bss_33FBF0[5];
extern s8 lbl_2_bss_33FBF5;

typedef struct MenuSceneAnimations {
    /* 0x00 */ u8 _00[0xC];
    union {
        /* 0x0C */ s32 _0C[17];
        struct {
            /* 0x0C */ u8 _pad0C[4];
            /* 0x10 */ struct ANIMBank* _10[7];
            /* 0x2C */ struct ANIMBank* _2C[2];
            /* 0x34 */ struct ANIMBank* _34[7];
        };
    };
    /* 0x50 */ u8 _50[0x74 - 0x50];
} MenuSceneAnimations;

extern MenuSceneAnimations* lbl_2_bss_3401BC;
extern MenuSceneAnimations lbl_2_bss_3401C0;

typedef struct MenuSceneTextures {
    /* 0x00 */ u8 _00[0x64];
    /* 0x64 */ void* _64;
    /* 0x68 */ void* _68;
} MenuSceneTextures;

extern MenuSceneTextures lbl_2_bss_34009C;

typedef struct MenuCardState {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ u16 _10;
    /* 0x12 */ u8 _12[0x18 - 0x12];
    /* 0x18 */ u16 _18;
} MenuCardState;

extern MenuCardState lbl_2_bss_340234;

#endif
