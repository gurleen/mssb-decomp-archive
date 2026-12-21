#ifndef MENUS_CURSORS_H
#define MENUS_CURSORS_H

#include "mssbTypes.h"

typedef struct MenuCursors {
    union {
        /* 0x00 */ s32 words[0x58 / 4];
        struct {
            /* 0x00 */ s32 _00;
            /* 0x04 */ s32 _04;
            /* 0x08 */ s32 _08;
            /* 0x0C */ s32 _0C;
            /* 0x10 */ s32 _10[2];
            union {
                // The four-player selector reads players 2 and 3 from the team cursors.
                /* 0x18 */ s32 _18[4];
                struct {
                    /* 0x18 */ s32 _pad18[2];
                    /* 0x20 */ s32 _20[2];
                };
            };
            /* 0x28 */ u8 _28[0x30 - 0x28];
            /* 0x30 */ s32 _30[2];
            /* 0x38 */ u8 _38[0x44 - 0x38];
            /* 0x44 */ s32 _44;
            /* 0x48 */ u8 _48[0x4C - 0x48];
            /* 0x4C */ s32 _4C;
            /* 0x50 */ s32 _50;
            /* 0x54 */ s32 _54;
        };
    };
} MenuCursors; // size: 0x58

extern MenuCursors lbl_2_bss_F410;

#endif
