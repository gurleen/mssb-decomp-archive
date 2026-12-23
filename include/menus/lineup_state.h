#ifndef MENUS_LINEUP_STATE_H
#define MENUS_LINEUP_STATE_H

#include "mssbTypes.h"

typedef struct MenuLineupState {
    // The cursor renderer indexes the previous selections as slots 2 and 3.
    union {
        /* 0x000 */ s32 _00[4];
        struct {
            /* 0x000 */ s32 _current[2];
            /* 0x008 */ s32 _08[2];
        };
    };
    /* 0x010 */ s32 _10[2];
    /* 0x018 */ u8 _18[0x20 - 0x18];
    /* 0x020 */ s32 _20[2];
    /* 0x028 */ u8 _28[5];
    /* 0x02D */ u8 _2D;
    /* 0x02E */ u8 _2E;
    /* 0x02F */ s8 _2F[2];
    /* 0x031 */ u8 _31[0x33 - 0x31];
    /* 0x033 */ u8 _33;
    /* 0x034 */ u8 _34;
    /* 0x035 */ u8 _35;
    /* 0x036 */ s8 _36;
    /* 0x037 */ u8 _37[2];
    /* 0x039 */ u8 _39[2];
    /* 0x03B */ u8 _3B[2];
    /* 0x03D */ u8 _3D[2];
    /* 0x03F */ u8 _3F[0x41 - 0x3F];
    /* 0x041 */ u8 _41[2];
    /* 0x043 */ u8 _43[2];
    /* 0x045 */ u8 _45[2];
    /* 0x047 */ u8 _47[2];
    /* 0x049 */ u8 _49[2];
    /* 0x04B */ u8 _4B[2];
    /* 0x04D */ u8 _4D[0x4F - 0x4D];
    /* 0x04F */ u8 _4F;
    /* 0x050 */ u8 _50[2];
    /* 0x052 */ u8 _52[2];
    /* 0x054 */ u8 _54[0x56 - 0x54];
    /* 0x056 */ u8 _56;
    /* 0x057 */ u8 _57;
    /* 0x058 */ u8 _58;
    /* 0x059 */ u8 _59[2];
    /* 0x05B */ u8 _5B[0x5F - 0x5B];
    /* 0x05F */ u8 _5F[2];
    /* 0x061 */ s8 _61[2];
    /* 0x063 */ u8 _63[0x65 - 0x63];
    /* 0x065 */ u8 _65[2];
    /* 0x067 */ u8 _67;
} MenuLineupState; // size: 0x68

extern MenuLineupState gTeamSelectMenu;
extern u8 lbl_2_bss_100B4[2];

#endif
